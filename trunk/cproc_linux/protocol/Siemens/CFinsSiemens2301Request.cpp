/** @file
	@brief プロトコルレイヤ・2301送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsSiemens2301Request.h"
#include "CFinsResponse.h"
#include "CFinsRequestManager.h"
#include "CFinsSiemens0104Response.h"


#define SIEMENS_ADDRESS_OFFSET	6

///@todo staticはやめたい
const BYTE HEAD[] = {0x23, 0x01, 0x00, 0x00};
const int COMMAND_OFFSET = 8;
const int COMMAND_HEAD_SIZE = 4;
const int WRITE_COUNT_POS_2301 = 2;

/** 
	@brief コンストラクタ
*/
CFinsSiemens2301Request::CFinsSiemens2301Request()
	: CFinsRequest(COMMAND_OFFSET),resObj(NULL)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFinsSiemens2301Request::CFinsSiemens2301Request(CNSPort *_port)
	: CFinsRequest(COMMAND_OFFSET, _port),resObj(NULL)
{
}

extern "C" {
	static int compare(const void *_src, const void *_dst)
	{
		const char *src = (const char *)_src;
		const char *dst = (const char *)_dst;
		return memcmp(src + 2, dst + 2, 6);
	}
}
/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool CFinsSiemens2301Request::call()
{
	//コマンド送信
	BYTE buf[64];  /// コマンドバッファ
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	bool ret = false;
	
	if(false != CFinsRequest::call(buf, sizeof(buf), &recSize)){
		if (CFinsRequest::setRespData(resObj, buf, recSize)){  //応答解析
			if (getCmdType() != SB_SW_WRITE){
				/// 書き込みデータを共有メモリに反映
				const BYTE *sendBuf = getCmd();
				WORD num = sendBuf[2] << 8 | sendBuf[3];
				sendBuf += COMMAND_HEAD_SIZE;
				BYTE *command = (BYTE *)malloc(COMMAND_OFFSET * num * 2);
				if (!command) return false;
				BYTE *tmpSendBuf = command + COMMAND_OFFSET * num;
				memcpy(tmpSendBuf, sendBuf, COMMAND_OFFSET * num);
				qsort(tmpSendBuf, num, COMMAND_OFFSET, compare);
				BYTE *tmpBuf = command;
				SHORT *data = (SHORT *)(command + (SIEMENS_ADDRESS_OFFSET * num));
				for (int i = 0; i < num; i++){
					data[i] = (SHORT)(tmpSendBuf[1] & 0x1);
					tmpBuf[0] = tmpSendBuf[2] + 0x80;
					memcpy(&tmpBuf[1], &tmpSendBuf[3], 5);
					tmpBuf += SIEMENS_ADDRESS_OFFSET;
					tmpSendBuf += COMMAND_OFFSET;
				}
				CFinsRequestManager mngr;
				ret = mngr.setWriteResponseBit(command, (const short *)data, num, getHostNo());
				free(command);
			} else {
				ret = true;
			}
		}
	}
	return ret;
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
*/
bool CFinsSiemens2301Request::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CFinsRequest::getFrameSize() <= 0) return false;
	CFinsRequest::set(HEAD, sizeof(HEAD));
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = 0;
	WORD setNum = 1;
	BYTE cmd[COMMAND_OFFSET];

	for( int i = 0; i < regData.getDataNum(); i++ )
	{
		cmd[0] = 0x40;
		cmd[1] = (0 == regData.getId(i)) ? 0x00 : 0x01;
		memcpy(&cmd[2], &_data[l_len], SIEMENS_ADDRESS_OFFSET );
		set(cmd);
		CFinsRequest::replaceBuf(WRITE_COUNT_POS_2301,  (const BYTE*)&setNum, sizeof(WORD));
		if(i < regData.getDataNum() - 1 && setNum >= getFrameSize() ){
			CFinsRequest::add(HEAD, sizeof(HEAD));
			setNum = 0;
		}
		l_len += SIEMENS_ADDRESS_OFFSET;
		setNum++;
	}
	return true;
}

/** 
	@brief データをクリアする
*/
void CFinsSiemens2301Request::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CFinsRequest::clear();
}
