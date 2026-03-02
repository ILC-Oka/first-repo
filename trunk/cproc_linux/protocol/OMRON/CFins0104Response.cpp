/** @file
	@brief プロトコルレイヤ・0104コマンド受信要求実行のインターフェイス・実装部
*/

#include "CprocCommonInclude.h"

#include "CFins0104Response.h"
//SBSWデータセット用
#include "SbConfig.h"
#include "SwConfig.h"
#include "SeConfig.h"
#include "SBSWDataMemory.h"
#include "nsconst.h"
#include "SBSWNTCompatible.h"

using namespace nsconst;
const int READDATA_OFFSET = 3; ///< 応答用データオフセットサイズ
const int RES_HEAD_SIZE = 4; ///< 応答バッファのヘッダサイズ(コマンドコード+レスポンスコード)
const int BUF_REVISE_OFFSET = 2; ///< TU/CUが含まれている時のバッファ補正時に必要なオフセットサイズ(IO＋余白用)
const int RES_DATA_SIZE = 3; ///< 応答データのサイズ(IO種別＋データ(2バイト))

///2006.09.20 [NSV670] NT互換標準化対応 制御エリアからよみだした値を保存
static WORD nReadScreenNo = 0xFFFF;

inline WORD getDataValue( BYTE* buf )
{
	WORD data = (WORD)(*(buf + 1)) << 8 | (WORD)(*(buf + 2));
	return data;
}

/**
	@brief TU/CUデータ長補正
	@param size [in] size バッファ長
	@param buf [in] 受信バッファ
	@param dataSize [in] 受信データ長
	@return TU/CU分を補正した後のデータ長
*/
inline int measureTU_CU(int size, BYTE *buf, int dataSize)
{
	buf += RES_HEAD_SIZE;  //コマンドコード、レスポンスコードを除外
	int dataCount = RES_HEAD_SIZE;
	int count = (size - RES_HEAD_SIZE) / RES_DATA_SIZE;
	for (int i = 0; i < count; i++){
		if (buf[0] == 0x01 || buf[0] == 0x09){
			memmove(&buf[2], &buf[1], (size - RES_HEAD_SIZE) - (RES_DATA_SIZE * i) - BUF_REVISE_OFFSET);
			buf[1] = 0;
			dataCount += 2;
			dataSize++;
		}else{
			dataCount += RES_DATA_SIZE;
		}
		if( dataCount >= dataSize ) break;
		buf += RES_DATA_SIZE;
		if (buf[0] == 0x00) break;
	}
	return dataSize;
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
bool CFins0104Response::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	if(false == CFinsResponse::set(_host, buf, size, _cmdType, hostType,finsAddr)){
		return false;
	}
	if(0 == ( size - 4 )) return true;
	if( hostType < MULTI_VENDOR_HOST_BIT ){
		///@todo MaxSize暫定
		size = measureTU_CU(RECEIVE_BUF_SIZE, buf, size);
	}
	if( chnlData == NULL || cmdData == NULL ){
		return setReadData(buf+4, size-4);
	}
	if( true ==  setOptData(buf+4, size-4) ){
		setSBSWData(buf+4, size-4,_host);
		return true;
	}
	return false;
}

/**
	@brief 読み出したデータを共有メモリに書き込む
	@param buf [in] 書き込みデータ
	@param id  [in] 書込み用情報を取得するID
	@return true/false
*/
bool  CFins0104Response::setData(BYTE* buf, int id)
{
	WORD data = getDataValue(buf);
	if (0 != type.getBitPlace(id)){
		data = ((data & type.getBitPlace(id)) == 0) ? 0 : 1;
	}
	return  setNext(type.getId(id), data);
}

/**
	@brief 読み出したデータを共有メモリに書き込む
	@param buf [in] 書き込みデータ
	@param bufSize [in] 書込み用情報を取得するID
	@return true/false
*/
bool  CFins0104Response::setReadData(BYTE* buf, int bufSize)
{
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	BYTE* pbuf = buf;
	for (int i = type.getWriteCount(); i < type.getDataNum(); i++)
	{
		if(false == setData(buf, i)) break;
		
		type.setWriteCount();
		buf += READDATA_OFFSET;
		//応答の終端
		if(buf == pbuf+bufSize){
			return true;
		}
	}
	return true;
}

/**
	@brief 最適化されたレスポンスコードを共有メモリに書き込む
	@param BYTE* buf [in] レスポンスバッファ
	@param bufSize [in] レスポンスバッファ長
	@param _host [in] ホストID
	@return true/false

  	@todo1.	2006.09.16 [NSV670] NT互換標準化対応 \n
*/

bool  CFins0104Response::setSBSWData(BYTE* buf, int bufSize, short _host)
{
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	if( cmdData == NULL ) return false;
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
						nOffset = NT_CONTROL_AREA_CH_OFFSET;
					}
					const BYTE* sbswAreaData = sbswConfig[0]->getChannelData();
					int place = cmdData->search(&sbswAreaData[nOffset*ADDRESS_OFFSET], ADDRESS_OFFSET);
					if(-1 == place) continue;
					if(place * READDATA_OFFSET >= bufSize) continue;
					WORD data = getDataValue(&buf[place*READDATA_OFFSET]);
					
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
				if( i == 2 && sbswConfig[0]->GetWindowControlArea() > 0){
					if( bSWCheck ){
						nOffset = 0;
						const BYTE* sbswAreaData = sbswConfig[2]->getChannelData();
						
						for( int k = 0; k <= 9; k++ ){
							int place = cmdData->search( &sbswAreaData[k*ADDRESS_OFFSET], ADDRESS_OFFSET );
							if( -1 == place ) continue;
							if( place >= bufSize ) continue;
							
							WORD data = getDataValue( &buf[place*READDATA_OFFSET] );	
							sbswDataMemory[1]->setReadData( 1 + k, &data, 1, sbswConfig[0]->getNTCompatible() ); ///<+1は$SW1に対応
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
			    const SHORT *extFlg = sbswConfig[i]->getExtFlag();
			    for( unsigned short j = 0; j < sbswConfig[i]->getAreaLen(); j++ )
			    {
				    if(( extFlg[j] & 0xFFFF) == 0 ) continue;
				    int place = cmdData->search(&sbswAreaData[j*ADDRESS_OFFSET], ADDRESS_OFFSET);
				    if( -1 == place ) continue;
				    if( place*READDATA_OFFSET >= bufSize ) continue;
				    WORD data = getDataValue(&buf[place*READDATA_OFFSET]);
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

/**
	@brief 最適化されたコマンド応答を共有メモリに書き込む
	@param buf [] 応答バッファ
	@param bufSize 応答バッファ長
	@return true/false
*/
bool  CFins0104Response::setOptData(BYTE* buf, int bufSize)
{
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	
	const BYTE* baseCmdData = chnlData->getBuffer();
	
	for( int i = 0; i < type.getDataNum(); i++)
	{
		int place = cmdData->search(&baseCmdData[i*ADDRESS_OFFSET], ADDRESS_OFFSET);
		if( -1 == place ) continue;
		if( false == setData(&buf[place*READDATA_OFFSET], i)) break;
	}
	return true;
}

/**
	@brief ビット値を共有メモリに複合セット
	ビット書き込み成功時に書き込み値を共有メモリにセットする処理
	@param cmd 送信したFINSコマンド
	@param num FINSコマンドの要素数
	@param data セットするデータ(チャネル値)
	@return true/false
*/
bool CFins0104Response::set(BYTE cmd[], int num, const short data[])
{
	if (NULL == cmd || NULL == data || 0 >= num) return false;
	short *bit = (short *)malloc(num * sizeof(short));
	if (NULL == bit) return false;
	
	for (int i = 0; i < num; i++){
		bit[i] = (short)cmd[ADDRESS_OFFSET * i + 3];
		cmd[ADDRESS_OFFSET * i + 3] = 0;
	}

	int len = ADDRESS_OFFSET * num;
	CBinBuff binbuf(len);
	binbuf.append(cmd, len);

	const BYTE* baseCmdData = chnlData->getBuffer();
	bool check = true;
	for (int i = 0; i < type.getDataNum(); i++){
		int place = binbuf.search(&baseCmdData[i*ADDRESS_OFFSET], ADDRESS_OFFSET);
		if( -1 != place ) {
			if (0 != type.getBitPlace(i)){
				if (BIT((WORD)bit[place]) == type.getBitPlace(i)){
					check = setNext(type.getId(i), data[place]);
				}
			} else {
				check = setBit(type.getId(i), BIT((WORD)bit[place]), data[place]);
			}
			if (check == false) break;
		}
	}
	free(bit);
	return true;
}
