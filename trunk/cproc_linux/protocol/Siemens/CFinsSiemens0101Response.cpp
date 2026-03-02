/** @file
	@brief プロトコルレイヤ・0101コマンド受信要求実行
*/
#include "CprocCommonInclude.h"

#include "CFinsSiemens0101Response.h"
//SBSWデータセット用
#include "SbConfig.h"
#include "SwConfig.h"
#include "SBSWDataMemory.h"

#define SIEMENS_ADDRESS_OFFSET	6

static const int READDATA_CHANNEL_OFFSET = 2; ///< 応答用データオフセットサイズ
static const int READDATA_BYTE_OFFSET = 1; ///< 応答用データオフセットサイズ

/**
	@brief レスポンスデータ(チャネル)を共有メモリ用データに変換する
*/
static bool makeResponseFromChannel(BYTE* buf, int place, WORD bitPlace, int bufSize, WORD& data)
{
	WORD nLittle;
	if( place* READDATA_CHANNEL_OFFSET >= bufSize ) return false;
	memcpy(&data, &buf[place * READDATA_CHANNEL_OFFSET], sizeof(WORD));
	if (0 != bitPlace){
//		data = ((data & bitPlace) == 0) ? 0 : 1;
//		nLittle = ((data & 0xF000) >> 12) | ((data & 0x0F00) >> 4) | ((data & 0x00F0) << 4) | ((data & 0x000F) << 12);
		nLittle = ((data & 0xFF00) >> 8) | ((data & 0xFF) << 8);
		data = ((nLittle & bitPlace) == 0) ? 0 : 1;
	}
	return true;
}

/**
	@brief レスポンスデータ(バイト)を共有メモリ用データに変換する
*/
static bool makeResponseFromByte(BYTE* buf, int place, WORD bitPlace, int bufSize, WORD& data)
{
	if( place* READDATA_BYTE_OFFSET >= bufSize ) return false;
	data = static_cast<WORD>(buf[place]);
	return true;
}

/**
	@brief 受信したレスポンスコードを共有メモリにセットする
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@param _cmdType [in] コマンド種別
	@param finsAddr [in] コマンド送信時のFinsアドレス
	@return 成功/失敗
*/
bool CFinsSiemens0101Response::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	if(false == CFinsResponse::set(_host, buf, size, _cmdType, hostType, finsAddr)){
		return false;
	}
	if(0 == ( size - 4 )) return true;
	if( cmdData == NULL )  return false;
	const BYTE* baseCmdData = cmdData->getBuffer();

// 2006.01.31	[NSV660]バイトのデバイスもワード値を取得する
//	if(baseCmdData[0] == 0xB1 || baseCmdData[0] == 0x82){
		makeResponse = makeResponseFromChannel;	// T/CはWORD
//	} else {
//		makeResponse = makeResponseFromByte;	// T/C以外はBYTE
//	}
	if( true ==  setReadData(buf+4, size-4) )
	{
		setSBSWData(buf+4, size-4,_host);
		return true;
	}
	return false;
}

/**
	@brief  受信したレスポンスコードを共有メモリにセットする
	@param buf [in] レスポンスコードのバッファ
	@param bufSize [in] レスポンスバッファのサイズ
	@return 成功/失敗
*/
bool  CFinsSiemens0101Response::setReadData(BYTE* buf, int bufSize)
{
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	if( chnlData == NULL || cmdData== NULL || makeResponse == NULL)  return false;

	const BYTE* baseCmdData = chnlData->getBuffer();
	for (int i = 0; i < type.getDataNum(); i++){
		int place = cmdData->search(&baseCmdData[i*SIEMENS_ADDRESS_OFFSET], SIEMENS_ADDRESS_OFFSET);
		if( -1 != place ){
			WORD data;
			if (makeResponse(buf, place, type.getBitPlace(i), bufSize, data)){
				if (false ==setNext(type.getId(i), data)) break;
			}
		}
	}
	return true;
}

/**
	@brief 最適化されたコマンド応答を共有メモリに書き込む
	@param BYTE* buf 応答バッファ
	@param bufSize 応答バッファ長
	@param _host ホストID
	@return true/false
*/

bool  CFinsSiemens0101Response::setSBSWData(BYTE* buf, int bufSize, short _host)
{
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	if( chnlData == NULL || cmdData== NULL || makeResponse == NULL)  return false;
	const BYTE* baseCmdData = chnlData->getBuffer();

	//SBSWの情報をセットする
	SbConfig sbDataConfig;
	SwConfig swDataConfig;
	SBDataMemory sbMemory;
	SWDataMemory swMemory;
	
	SbSwConfig* sbswConfig[2]={&sbDataConfig, &swDataConfig};
	SBSWDataMemory* sbswDataMemory[2] = {&sbMemory, &swMemory};

	bool res = false;
	for( int i = 0; i < 2; i++ )
	{
		if(!sbswConfig[i]->isInit()) continue;
		if( _host == sbswConfig[i]->getHostNo() ){
			const BYTE* sbswAreaData = sbswConfig[i]->getChannelData();
			const SHORT* extFlg = sbswConfig[i]->getExtFlag();
			for( unsigned short j = 0; j < sbswConfig[i]->getAreaLen(); j++ )
			{
				if(( extFlg[j] & 0xFFFF) == 0 ) continue;
				int place = cmdData->search(&sbswAreaData[j*SIEMENS_ADDRESS_OFFSET], SIEMENS_ADDRESS_OFFSET);
				if( -1 == place ) continue;
				WORD data;
				if(makeResponse(buf,place,0,bufSize,data)){

// 2006.01.31	[NSV660]マルチベンダ(Siemens)対応　不具合No.8対応
					if(i == 0){
						WORD nLittle;
						nLittle = ((data & 0xFF00) >> 8) | ((data & 0xFF) << 8);
						data = nLittle;
					}

					sbswDataMemory[i]->setReadData(j, &data, 1);
					res = true;
				}
			}
		}
	}

// 2006.09.23	[NSV660B]
	if(sbswConfig[0]->getInitialFlag() == FALSE){
		for(int k = 0;k < 2; k++){
			sbswDataMemory[k]->setControlData();
			sbswConfig[k]->setInitialFlag(TRUE);
		}
	}

	return res;
}

