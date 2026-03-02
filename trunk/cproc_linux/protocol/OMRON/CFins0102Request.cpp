/** @file
	@brief プロトコルレイヤ・0102送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsRequestManager.h"
#include "CFins0102Request.h"
#include "CFinsResponse.h"

#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00) // [NSV3 Porting]
static const BYTE HEAD[] = {0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,};

static const int COMMAND_OFFSET = 2;

/** 
	@brief コンストラクタ
*/
CFins0102Request::CFins0102Request()
	: CFinsRequest(COMMAND_OFFSET),resObj(NULL)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFins0102Request::CFins0102Request(CNSPort *_port)
	: CFinsRequest(COMMAND_OFFSET, _port),resObj(NULL)
{

}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool CFins0102Request::call()
{
	int recSize;
	BYTE addrInfo[6];
	bool ret = false;
	BYTE buf[64];  ///< レスポンスバッファ

	memset(static_cast<void*>(buf), 0, sizeof(buf));
	if(false != CFinsRequest::call(buf, sizeof(buf), &recSize, addrInfo)){
		//コマンド応答解析
		if( CFinsRequest::setRespData(resObj, buf, recSize, addrInfo)){
			if (getCmdType() != SB_SW_WRITE){
				/// 書き込みデータを共有メモリに反映
				const BYTE *sendBuf = getCmd();
				WORD num = sendBuf[6] << 8 | sendBuf[7];
				BYTE *command = (BYTE *)malloc(ADDRESS_OFFSET * num);
				if (!command) return false;
				BYTE *tmpBuf = command;
				WORD addr = sendBuf[3] << 8 | sendBuf[4];
				for (int i = 0; i < num; i++, addr++){
					tmpBuf[0] = sendBuf[2];
					memcpy(&tmpBuf[1], &addr, 2);
					tmpBuf[3] = 0;
					tmpBuf += ADDRESS_OFFSET;
				}
				CFinsRequestManager mngr;
				ret = mngr.setWriteResponseData(command, (const short *)&sendBuf[8], num, getHostNo());
				free(command);
			} else {
				ret = true;
			}
		}
	}
	return ret;
}

/** 
	@brief 0102書き出しアドレスを設定
	@param address [in] 書き込み開始アドレス
	@param wData [in] 書き込みデータ
	@return true/false
*/
bool CFins0102Request::setStartData(BYTE *address, unsigned short wData)
{
	if(CFinsRequest::getFrameSize() <= 0 || address == NULL) return false;
	
	BYTE head0102[sizeof(HEAD)];
	memcpy(head0102, HEAD, sizeof(HEAD));
	//開始アドレスはあらかじめセットしておく
	memcpy(&head0102[2], address, ADDRESS_OFFSET);
	//既にコマンドがある場合はコマンド行を追加する
	if(getCmdCount() > 0){
		if( false == add(head0102, sizeof(HEAD))) return false;
	}else{
		set(head0102, sizeof(HEAD));
	}
//==================================================
//NSV3 porting : Swap required because of endianess 
//==================================================
#ifdef _LINUX
	wData = SWAPWORD(wData); 
#endif
	return set((const BYTE*)&wData);
}



/**	
	@brief 0102コマンドの作成
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
	隣り合っているデータについては連続書き込み発行
*/
bool CFins0102Request::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CFinsRequest::getFrameSize() <= 0) return false;
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = ADDRESS_OFFSET;
	WORD setNum = 1;
	//開始アドレスをセット
	setStartData(&dataBuf[0], regData.getId(0));
	for( int i = 1; i < regData.getDataNum(); i++ )
	{
		if( dataBuf[l_len - ADDRESS_OFFSET] == dataBuf[l_len] ){
			unsigned short gap = getGap( &dataBuf[l_len - ADDRESS_OFFSET], &dataBuf[l_len] );
			if(( gap == 1 ) && (setNum < getFrameSize())){
				setNum++;
				WORD wData = regData.getId(i);
//=======================================================
//NSV3 porting : Swap required Change to Little Endian
//=======================================================
#ifdef _LINUX
				wData = SWAPWORD(wData); 
#endif
				set((const BYTE*)&wData);
				CFinsRequest::replaceBuf(WRITE_COUNT_POS_0102,  (const BYTE*)&setNum, sizeof(WORD));
			}else{
				setStartData(&dataBuf[l_len], regData.getId(i));
				setNum = 1;
			}
		}else{
			setStartData(&dataBuf[l_len], regData.getId(i));
			setNum = 1;
		}
		l_len += ADDRESS_OFFSET;
	}
//=======================================================
//NSV3 porting : Swap required Change to Little Endian
//=======================================================
#ifdef _LINUX
	setNum = SWAPWORD(setNum);
#endif
	CFinsRequest::replaceBuf(WRITE_COUNT_POS_0102,  (const BYTE*)&(setNum), sizeof(WORD));
	return true;
}


/** 
	@brief データをクリアする
*/
void CFins0102Request::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CFinsRequest::clear();
}

