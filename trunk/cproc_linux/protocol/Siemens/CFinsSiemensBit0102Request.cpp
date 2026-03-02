/** @file
	@brief プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsSiemensBit0102Request.h"
#include "CFinsResponse.h"
#include "CFinsRequestManager.h"
#include "CFinsSiemens0104Response.h"


static const BYTE HEAD[] = {0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,};
static const int COMMAND_OFFSET = 2;
static const BYTE READ_HEAD[] = {0x01, 0x01};
const int ADDRESS_POS_0102 = 2;
const int RESPONSEDATA_OFFSET = 3;
const int RESPONSE_HEAD_SIZE = 4;

#define SIEMENS_ADDRESS_OFFSET 6

/** 
	@brief コンストラクタ
*/
CFinsSiemensBit0102Request::CFinsSiemensBit0102Request()
	: CFinsRequest(COMMAND_OFFSET),resObj(NULL)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFinsSiemensBit0102Request::CFinsSiemensBit0102Request(CNSPort *_port)
	: CFinsRequest(COMMAND_OFFSET, _port),resObj(NULL)
{
}

/** 
	@brief  送信コマンド組み立て
	@param _buf [out] 送信コマンド文字列
	@return  コマンドサイズ
*/

int  CFinsSiemensBit0102Request::getCmdBuf( BYTE* _buf )
{
	int bufSize;
	const BYTE* setBuf;
	setBuf = getNext(&bufSize);
	if((bufSize <= 0) && ( getCmdCount() > 0 )){
		setBuf = getBegin(&bufSize);
	}
	//0101コマンドに置き換えて送信
	memcpy(_buf, setBuf, sizeof(HEAD));
	memcpy(_buf, READ_HEAD, sizeof(READ_HEAD));

	if(false == canRun()) return -1;
	
	int _size;
	BYTE buf[64];  ///< 受信バッファ
	if((_size = CFinsRequest::sendCommandBuf(_buf, 10, buf, sizeof(buf))) <= 4){
		//エラー処理(通知)？
		memcpy(buf, HEAD, 2);
		CFinsRequest::setRespData(resObj, buf, _size, (BYTE*)&setBuf[2]);
		return -1;
	}
	//書き込み値を取得
	WORD   val0, val1, wVal;

// 2006.02.16	不具合No.2対応
	val0 = (setBuf[11] << 8) + (setBuf[10] & 0xFF);
	val1 = (setBuf[13] << 8) + (setBuf[12] & 0xFF);

	wVal = (buf[4] << 8) + (buf[5] & 0xFF);
	wVal &= val0;
	wVal |= val1;
	memcpy(_buf, setBuf, sizeof(HEAD));
	_buf[7] = 0;
	memcpy(&_buf[sizeof(HEAD)], static_cast<void*>(&wVal), 2);
	return sizeof(HEAD) + 2; //送信サイズになる！
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool CFinsSiemensBit0102Request::call()
{
	if (canRun() == false){
		return false;
	}

	BYTE buf[64];  ///< 受信バッファ
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	//送信直前でコマンド文字列を解析して、データを取得する
	BYTE cmdBuf[48]={0};
	int  bufSize;
	if(( bufSize = getCmdBuf(cmdBuf)) <= 0) return false;
	int recSize;
	BYTE  address[6];

	bool ret = false;
	memcpy(address, &cmdBuf[2], 6);
	recSize = CFinsRequest::sendCommandBuf(cmdBuf, bufSize, buf, sizeof(buf));
	if ((recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP)){
		//コマンド応答解析
		if (CFinsRequest::setRespData(resObj, buf, recSize, address)){
			if (getCmdType() != SB_SW_WRITE){
				/// 書き込みデータを共有メモリに反映
				const BYTE *sendBuf = cmdBuf;
				WORD num = sendBuf[8] << 8 | sendBuf[9];
				BYTE *command = (BYTE *)malloc(SIEMENS_ADDRESS_OFFSET * num);
				if (!command) return false;
				BYTE *tmpBuf = command;
				WORD addr = sendBuf[5] << 8 | sendBuf[6];
				for (int i = 0; i < num; i++, addr++){
					tmpBuf[0] = sendBuf[2]; // I/O Kind
					memcpy(&tmpBuf[1], &sendBuf[3], 2);	// ブロック番号転送
					memcpy(&tmpBuf[3], &addr, 2);
					tmpBuf[5] = 0; ///bit=0
					tmpBuf += SIEMENS_ADDRESS_OFFSET;
				}
				CFinsRequestManager mngr;
				ret = mngr.setWriteResponseData(command, (const short *)&sendBuf[10], num, getHostNo());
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
	@param _address [in] コマンド開始アドレス
	@return true/false
*/
bool CFinsSiemensBit0102Request::setStartAddress(const BYTE* _address)
{
	if( _address == NULL ) return false;

	BYTE head0102[sizeof(HEAD)];
	memcpy(head0102, HEAD, sizeof(HEAD));
	//開始アドレスはあらかじめセットしておく
	memcpy(&head0102[ADDRESS_POS_0102],_address,SIEMENS_ADDRESS_OFFSET);
	bool res;
	if( getCmdCount() > 0 ){
		res = add(head0102, sizeof(HEAD));
	}else{
		res = set(head0102, sizeof(HEAD));
	}
	return res;
}


/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
*/
bool CFinsSiemensBit0102Request::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CFinsRequest::getFrameSize() <= 0) return false;
	BYTE* dataBuf = (BYTE*)_data;

	unsigned short nSrcBlockNo;
	unsigned short nDstBlockNo;

	int l_len = 0;
	for( int i = 0; i < regData.getDataNum(); i++ )
	{
		if( false == setStartAddress(&dataBuf[l_len]) ) return false;
		WORD wData[2] = {0xFFFF, 0x0000};
		if( regData.getId(i) == 0 ) wData[0] &= ~(regData.getBitPlace(i));
		else wData[1] |= regData.getBitPlace(i);
		while( (l_len +SIEMENS_ADDRESS_OFFSET) < len )
		{
			nSrcBlockNo = (dataBuf[l_len-SIEMENS_ADDRESS_OFFSET + 1] << 8 | dataBuf[l_len-SIEMENS_ADDRESS_OFFSET + 2]);
			nDstBlockNo = (dataBuf[l_len + 1] << 8 | dataBuf[l_len + 2]);
			if( dataBuf[l_len] == dataBuf[l_len + SIEMENS_ADDRESS_OFFSET] && (nSrcBlockNo == nDstBlockNo)){
				unsigned short gap = getGap( &dataBuf[l_len], &dataBuf[l_len + SIEMENS_ADDRESS_OFFSET] );
				if(gap == 0){
					i++;
					if( regData.getId(i) == 0 ) wData[0] &= ~(regData.getBitPlace(i));
					else wData[1] |= regData.getBitPlace(i);
					
					l_len += SIEMENS_ADDRESS_OFFSET;
					continue;
				}
			}
			break;
		}
		set((const BYTE*) &wData[0] );
		set((const BYTE*) &wData[1] );
		l_len += SIEMENS_ADDRESS_OFFSET;
	}
	return true;
}
/** 
	@brief データをクリアする
*/
void CFinsSiemensBit0102Request::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CFinsRequest::clear();
}

