/** @file
	@brief プロトコルレイヤ・$SB/$SWデータ取得用クラス
*/
#include "CprocCommonInclude.h"

#include "SBSWNormalMonitorRequest.h"
#include "CFins0101Response.h"
#include "ReadMacroResponse.h"
#include "CNSPortPermit.h"

static const int RESPONSEDATA_OFFSET = 2; ///< 応答データのオフセット

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群(NULLの場合は優先処理ナシ)
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in]
	@return true/false
*/
bool SBSWNormalMonitorRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	if(priorInf != NULL) return false;
	if(nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	int len = nomalInf->getLen();
	int l_len = 0;
	const BYTE* bufP = nomalInf->getBuffer();
	while(l_len < len)
	{
		set(&bufP[l_len]);
		l_len += ADDRESS_OFFSET;
	}
	return true;
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool SBSWNormalMonitorRequest::call()
{
	int size;
	if (canRun() == false){
		return false;
	}
	const BYTE* buf = getNext(&size);
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}
	if( buf == NULL ){
		return false;
	}
	//破棄・停止モードの時は読出ししない。
	if(getComMode() == protocolstate::TRASH) return true;
	if(getComMode() == protocolstate::STOP) return true;
	CBinBuff nowCmdData(size+1);
	nowCmdData.append(buf, size);
	BYTE address[ADDRESS_OFFSET];
	memcpy(address, buf, ADDRESS_OFFSET);
	short hostId = getHostNo();
	int i = 0;
	int recSize = 4; //コマンドコード＋応答情報分
	BYTE getData[RECEIVE_BUF_SIZE] = {0}; ///< レスポンスバッファ
	{
		CNSPortPermit port;
		Thread_Unsuspendable lock;
		port.ev_prohibit();
		while( i < size ){
			WORD tmp;
			tmp = (buf[i+1] & 0xff) << 8;
			tmp += (buf[i+2] & 0xff);
			if( buf[i] == 0x84 || buf[i] == 0x04 ){
				SBDataGet  sbData;
				if(false == sbData.get(tmp, &getData[recSize])) return false;
			//SW読み出し指定
			}else if (buf[i] == 0x86 || buf[i] == 0x06){
				SWDataGet  swData;
				if(false == swData.get(tmp, &getData[recSize])) return false;
			}else{
				i += ADDRESS_OFFSET;
				continue;
			}
			recSize += RESPONSEDATA_OFFSET;
			i += ADDRESS_OFFSET;
		}
		port.ev_permit();
	}
	bool res;
	if( getCmdType() != MACRO_CMD){
		CFins0101Response resObj(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
		res = CFinsRequest::setRespData(&resObj, getData, recSize);
	}else{
		ReadMacroResponse resObj(type);
		res =  CFinsRequest::setRespData(&resObj, getData, recSize, address);
	}
	return res;
}

