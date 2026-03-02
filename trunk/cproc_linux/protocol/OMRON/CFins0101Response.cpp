/** @file
	@brief プロトコルレイヤ・0101コマンド受信要求実行
*/

#include "CprocCommonInclude.h"

#include "CFins0101Response.h"
//SBSWデータセット用
#include "SbConfig.h"
#include "SwConfig.h"
#include "SeConfig.h"
#include "SBSWDataMemory.h"
#include "SBSWNTCompatible.h"

static const int READDATA_CHANNEL_OFFSET = 2; ///< 応答用データオフセットサイズ
static const int READDATA_BYTE_OFFSET = 1; ///< 応答用データオフセットサイズ

// 2007.02.02	[NSV671] 0101のレスポンスバッファに対応したものに変更
inline WORD getDataValue( BYTE* buf )
{
	WORD data = ( WORD )( *buf ) << 8 | ( WORD )( * ( buf + 1 ) );
	return data;
}

/**
	@brief レスポンスデータ(チャネル)を共有メモリ用データに変換する
*/
static bool makeResponseFromChannel(BYTE* buf, int place, WORD bitPlace, int bufSize, WORD& data)
{
	if( place* READDATA_CHANNEL_OFFSET >= bufSize ) return false;
	memcpy(&data, &buf[place * READDATA_CHANNEL_OFFSET], sizeof(WORD));
	if (0 != bitPlace){
		data = ((data & bitPlace) == 0) ? 0 : 1;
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
bool CFins0101Response::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	if(false == CFinsResponse::set(_host, buf, size, _cmdType, hostType, finsAddr)){
		return false;
	}
	if(0 == ( size - 4 )) return true;
	if( cmdData == NULL )  return false;
	const BYTE* baseCmdData = cmdData->getBuffer();

	if (hostType < MULTI_VENDOR_HOST_BIT && (baseCmdData[0] == 0x01 || baseCmdData[0] == 0x09)){
		makeResponse = makeResponseFromByte;  ///< TU/CUはバイトオーダーで返ってくる
	} else {
		makeResponse = makeResponseFromChannel;
	}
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
bool  CFins0101Response::setReadData(BYTE* buf, int bufSize)
{
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	if( chnlData == NULL || cmdData== NULL || makeResponse == NULL)  return false;

	const BYTE* baseCmdData = chnlData->getBuffer();

	for (int i = 0; i < type.getDataNum(); i++){
		int place = cmdData->search(&baseCmdData[i*ADDRESS_OFFSET], ADDRESS_OFFSET);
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

	@todo1.	2006.09.16 [NSV670] NT互換標準化対応 \n
	@todo2.	2007.01.23 [NSV671] NT30/620とNT31/631では参照先CHオフセットが違う。\n
*/

bool  CFins0101Response::setSBSWData(BYTE* buf, int bufSize, short _host)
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
	SeConfig seDataConfig;	///<todo1.	2006.09.16 ウインドウ制御エリア設定情報追加
	SBDataMemory sbMemory;
	SWDataMemory swMemory;
	
	SbSwConfig* sbswConfig[3]={ &sbDataConfig, &swDataConfig, &seDataConfig };///<todo1.	2006.09.16 ウインドウ制御エリア設定情報追加
	SBSWDataMemory* sbswDataMemory[2] = {&sbMemory, &swMemory};

	bool res = false;

	///todo1.	2006.09.16 [NSV670] NT互換標準化対応 
	if(sbswConfig[0]->getNTCompatible() > 0){	// NT互換
		if(sbswConfig[0]->getHostNo() == 0) return res;	// $SBの割付先がPTメモリの場合NG
		if(!sbswConfig[0]->isInit()) return res;
		if( _host == sbswConfig[0]->getHostNo() ){
			BOOL bSBCheck = TRUE;
			const SHORT *extSBFlg = sbswConfig[0]->getExtFlag();
			// 全SBにチェックが入っているかチェック
			for(int j = 0; j < 4; j++){
				if(( extSBFlg[j] != 0xFFFF) == 0 ){
					bSBCheck = FALSE;
					break;
				}
			}
			///$SW0～$SW9の割付アドレス連動チェック
			BOOL bSWCheck = TRUE;
			BOOL bSW0Check = TRUE;
			const SHORT *extSWFlg = sbswConfig[1]->getExtFlag();
			///画面番号
			if( ( extSWFlg[0] != 0xFFFF ) == 0 ){
				bSW0Check = FALSE;
			}
			///ポップアップ
			if( ( extSWFlg[1] != 0xFFFF ) == 0 ){
				bSWCheck = FALSE;	
			}
			
				int nOffset = 0;
				BYTE nDataWork;
			///todo1.	2006.09.16 ウインドウ制御エリア対応
			for( int i = 0; i < 3; i++ ){
				/// ウインドウ制御エリア設定なしのとき
				if( i == 2 && sbswConfig[1]->GetWindowControlArea( ) == 0 ) continue;

				// 全SBにチェックが入っている場合のみ
				if( bSBCheck ){
					if(i == 1){
						/// todo2.	2007.01.23 取得先のアドレスオフセットをセット
						nOffset = NT_CONTROL_AREA_CH_OFFSET;
					}
					const BYTE* sbswAreaData = sbswConfig[0]->getChannelData();
					int place = cmdData->search(&sbswAreaData[nOffset*ADDRESS_OFFSET], ADDRESS_OFFSET);
					if(-1 == place) continue;
					if(place * READDATA_CHANNEL_OFFSET >= bufSize) continue;
					WORD data = getDataValue(&buf[place*READDATA_CHANNEL_OFFSET]);
					
					if(i == 0){
						if( bSW0Check ){
						// $SW0へ画面番号書き込み
							sbswDataMemory[1]->setReadData(0, &data, 1, sbswConfig[0]->getNTCompatible() );
						res = true;
						}
					}
					if( i == 1 ){
					/// $SBへ各項目を書き込み
						for(int j = 0; j < NT_TABLE_NUM; j++){
							nDataWork = 0;
							if((data & BIT((unsigned short)NT_CompatibleTable[sbswConfig[0]->getNTCompatible()][j].nBit)) != 0){
								nDataWork = 1;
							}
							((SBDataMemory *)sbswDataMemory[0])->setReadDataBit(NT_CompatibleTable[sbswConfig[0]->getNTCompatible()][j].nNo, nDataWork);
							res = true;
						}
					}
				}
				///todo1. 2006.09.16 ウインドウ制御エリアの処理（$SW1～$SW9）
				if( i == 2 && sbswConfig[0]->GetWindowControlArea() > 0 ){
					if( bSWCheck ){
						nOffset = 0;
						const BYTE* sbswAreaData = sbswConfig[2]->getChannelData();
						
						for( int k = 0; k <= 9; k++ ){
							int place = cmdData->search( &sbswAreaData[k*ADDRESS_OFFSET], ADDRESS_OFFSET );
							if( -1 == place ) continue;
							if( place >= bufSize ) continue;
							
							WORD data = getDataValue( &buf[place*READDATA_CHANNEL_OFFSET] );
							sbswDataMemory[1]->setReadData( 1 + k, &data, 1, sbswConfig[0]->getNTCompatible() ); ///< +1は$SW1に対応
						}	
					}
				}
			}
		}
		///通常処理（NT互換以外の処理）
	}else{
	    for( int i = 0; i < 2; i++ ){
		if(!sbswConfig[i]->isInit()) continue;
		    if( _host == sbswConfig[i]->getHostNo() ){
			    const BYTE* sbswAreaData = sbswConfig[i]->getChannelData();
			    const SHORT* extFlg = sbswConfig[i]->getExtFlag();
			    for( unsigned short j = 0; j < sbswConfig[i]->getAreaLen(); j++ ){
				    if(( extFlg[j] & 0xFFFF) == 0 ) continue;
				    int place = cmdData->search(&sbswAreaData[j*ADDRESS_OFFSET], ADDRESS_OFFSET);
				    if( -1 == place ) continue;
				    WORD data;
				    if(makeResponse(buf,place,0,bufSize,data)){
					    sbswDataMemory[i]->setReadData(j, &data, 1);
					    res = true;
				    }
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

