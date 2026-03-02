/** @file
	@brief プロトコルレイヤ・0102送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsRequestManager.h"
#include "CFinsSiemens0102Request.h"
#include "CFinsResponse.h"
#include "CFinsSiemens0104Response.h"


static const BYTE HEAD[] = {0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,};

static const int COMMAND_OFFSET = 2;
const int RESPONSEDATA_OFFSET = 3;
const int RESPONSE_HEAD_SIZE = 4;


#define SIEMENS_ADDRESS_OFFSET	6

/** 
	@brief コンストラクタ
*/
CFinsSiemens0102Request::CFinsSiemens0102Request()
	: CFinsRequest(COMMAND_OFFSET),resObj(NULL)
{

}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFinsSiemens0102Request::CFinsSiemens0102Request(CNSPort *_port)
	: CFinsRequest(COMMAND_OFFSET, _port),resObj(NULL)
{

}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool CFinsSiemens0102Request::call()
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
				WORD num = sendBuf[8] << 8 | sendBuf[9];
				BYTE *command = (BYTE *)malloc(SIEMENS_ADDRESS_OFFSET * num);
				if (!command) return false;
				BYTE *tmpBuf = command;
				WORD addr = sendBuf[5] << 8 | sendBuf[6];
				for (int i = 0; i < num; i++, addr++){
					tmpBuf[0] = sendBuf[2];

// 2006.04.04	[NSV660]書き込み時の共有メモリへの反映がおかしい件対応
//					memcpy(&tmpBuf[1], &addr, 2);
//					memcpy(&tmpBuf[3], &sendBuf[5], 2);	// ブロック番号転送
					memcpy(&tmpBuf[3], &addr, 2);
					memcpy(&tmpBuf[1], &sendBuf[3], 2);	// ブロック番号転送

					tmpBuf[5] = 0;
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
	@brief 0102書き出しアドレスを設定
	@param address [in] 書き込み開始アドレス
	@param wData [in] 書き込みデータ
	@return true/false
*/
bool CFinsSiemens0102Request::setStartData(BYTE *address, unsigned short wData)
{
	if(CFinsRequest::getFrameSize() <= 0 || address == NULL) return false;
	
	BYTE head0102[sizeof(HEAD)];
	memcpy(head0102, HEAD, sizeof(HEAD));
	//開始アドレスはあらかじめセットしておく
	memcpy(&head0102[2], address, SIEMENS_ADDRESS_OFFSET);
	//既にコマンドがある場合はコマンド行を追加する
	if(getCmdCount() > 0){
		if( false == add(head0102, sizeof(HEAD))) return false;
	}else{
		set(head0102, sizeof(HEAD));
	}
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
bool CFinsSiemens0102Request::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CFinsRequest::getFrameSize() <= 0) return false;
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = SIEMENS_ADDRESS_OFFSET;
	WORD setNum = 1;

	unsigned short nSrcBlockNo;
	unsigned short nDstBlockNo;

// 2006.05.17	CB163対応
	WORD nAddressStart;
	nAddressStart = (dataBuf[3] << 8) | dataBuf[4];

	//開始アドレスをセット
	setStartData(&dataBuf[0], regData.getId(0));
	for( int i = 1; i < regData.getDataNum(); i++ )
	{
		nSrcBlockNo = (dataBuf[l_len-SIEMENS_ADDRESS_OFFSET + 1] << 8 | dataBuf[l_len-SIEMENS_ADDRESS_OFFSET + 2]);
		nDstBlockNo = (dataBuf[l_len + 1] << 8 | dataBuf[l_len + 2]);
		if( dataBuf[l_len - SIEMENS_ADDRESS_OFFSET] == dataBuf[l_len] && (nSrcBlockNo == nDstBlockNo)){
			unsigned short gap = getGap( &dataBuf[l_len - SIEMENS_ADDRESS_OFFSET], &dataBuf[l_len] );
			if(( gap == 1 ) && (setNum < getFrameSize())){
				setNum++;
				WORD wData = regData.getId(i);
				set((const BYTE*)&wData);
				CFinsRequest::replaceBuf(WRITE_COUNT_POS_0102 + 2,  (const BYTE*)&setNum, sizeof(WORD));
			}else{
// 2006.05.17	CB163対応
// ここの修正方法は間違い
//				setStartData(&dataBuf[l_len], regData.getId(i));
				if(setNum >= getFrameSize() && (dataBuf[l_len] == 0xA0 || dataBuf[l_len] == 0x98)){	// MWとDB
					BYTE command[6];
					WORD nAddressCurrent;
					WORD nSub;
					memcpy(command, &dataBuf[l_len], 6);
					if(dataBuf[l_len] == 0xA0 || dataBuf[l_len] == 0x98){	// MWとDB
						nAddressCurrent = (dataBuf[l_len + 3] << 8) | dataBuf[l_len + 4];
						nSub = nAddressCurrent - nAddressStart;

// 2006.05.17	debug
printf("i=[%d] start=[%d] vur=[%d]\n", i, nAddressStart, nAddressCurrent);

						nAddressCurrent = nAddressStart + nSub * 2;
						command[3] = (nAddressCurrent & 0xFF00) >> 8;
						command[4] = nAddressCurrent & 0xFF;
					}
					setStartData(command, regData.getId(i));
				}else{
					setStartData(&dataBuf[l_len], regData.getId(i));
					nAddressStart = (dataBuf[l_len + 3] << 8) | dataBuf[l_len + 4];
				}

				setNum = 1;
			}
		}else{
			setStartData(&dataBuf[l_len], regData.getId(i));
			setNum = 1;

// 2006.05.17	CB163対応
			nAddressStart = (dataBuf[l_len + 3] << 8) | dataBuf[l_len + 4];

		}
		l_len += SIEMENS_ADDRESS_OFFSET;
	}
	return true;
}


/** 
	@brief データをクリアする
*/
void CFinsSiemens0102Request::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CFinsRequest::clear();
}

