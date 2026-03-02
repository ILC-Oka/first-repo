/** @file
	@brief  マクロ用コマンド応答解析クラス・実装部
*/

//CIPでは、エンディアンを反転する必要があるため、ReadMacroResponseからコピペして作成
#include "CprocCommonInclude.h"

#include "CCIPMacroReadResponse.h"
#include "CNSCommon.h"
#define DEBUG_DP  0

/** 
	@brief 1チャネル分の受信データをWORD値に変換する
	@param buf [in] 受信データ
	@param cntSize [in] 受信データのサイズ(TU/CUなら1、他は2)
	@return 変換したデータ
*/
inline WORD getDataValue(BYTE* buf, int cntSize)
{
	WORD data = 0;
	for( int i = 0; i < cntSize; i++ )
	{
		data = data << 8;
		data += (buf[i] & 0xFF);
	}
	return data;
}


/** 
	@brief ビットデータ書き出し
	@param  buf  [in] 受信データ
	@param  size  [in] バッファサイズ(未使用)
	@return true/false
*/
bool  CCIPMacroReadResponse::setBitData(BYTE *buf, int size)
{
	CFINSCMD_DEBUG_PRINT("CCIPMacroReadResponse::setBitData#buf=%X, size=%d\n", buf, size );
	if( buf == NULL ) return false;
	int idid = 0;
	unsigned short *data = (unsigned short*)buf;
	bool result;
	WORD  val;

	areaLock();
	int id = 0;
	int setSize = 0;
	while( id < type.getDataNum())
	{
		for( unsigned short i = 0; i < 16; i++ )
		{
			// 2007.10.10	[NSV680]CIP対応:播戸: CMEMREAD($B)時のエンディアン補正
			unsigned short	word = (unsigned short)(*(BYTE*)data) | ((unsigned short)(((BYTE*)data)[1]) << 8);
			if( type.getBitPlace(id) == BIT(i) ){
				val = (( word & type.getBitPlace(id)) > 0) ? 1 : 0;
				if((result = setNext(id+1, val)) == false ) break;
				id++;
				if( id >= type.getDataNum()) break;
			}
		}
		data++;
		setSize += sizeof(short);
		if(setSize > size) break;
	}
	areaUnlock();
	return result;
}

/** 
	@brief  データ書き出し
	@param  buf  [in] 受信データ
	@param  size    [in] 受信データサイズ
	@param  cntSize [in] (TU/CUなら1、他は2)
	@return true/false
*/
bool  CCIPMacroReadResponse::setData(BYTE *buf, int size, int cntSize)
{
	CFINSCMD_DEBUG_PRINT("CCIPMacroReadResponse::setData\n");
	if( buf == NULL ) return false;

	bool result;
	int setSize = 0;

	areaLock();
	for(int i = 0; i < type.getDataNum(); i++)
	{
		// 2007.09.20	[NSV680]CIP対応:播戸: CMEMREAD($W)時のエンディアン補正
		WORD data = getDataValue(buf, cntSize);
		//ワードのバイトエンディアンを反転する
		data = (data >> 8) | (data & 0xFF)<< 8;
		if( (result = setNext(i+1, (BYTE*)&data)) == false ) break;
		buf+=cntSize;
		setSize += cntSize;
		if(setSize > size) break;
	}
	areaUnlock();
	return result;
}


/** 
	@brief 受信データ解析
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@param _cmdType [in] コマンド種別
	@param hostType [in] ホストタイプ
	@param finsAddr [in] コマンド送信時のFinsアドレス
	@return true/false
*/
bool CCIPMacroReadResponse::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	CFINSCMD_DEBUG_PRINT("CCIPMacroReadResponse::set#host=%d, buf=%X, size=%d, cmdType=%d, hostType=%d, finsAddr=%X\n", _host, buf, size, _cmdType, hostType, finsAddr );
	if(false == CCIPMacroResponse::set(_host, buf, size, _cmdType, hostType, finsAddr)) return false;

	//正常応答でデータが無い場合
	if(size == 4) return true;
	if( finsAddr == NULL ) return false;
	
	bool result = true;
	if(size > 0){
		if( hostType < MULTI_VENDOR_HOST_BIT && (finsAddr[0] == 0x01 || finsAddr[0] == 0x09)){
			result = setData(buf + 4, size - 4, sizeof(BYTE));
		}else if(0 == type.getBitPlace(0)){
			result = setData(buf + 4, size - 4, sizeof(WORD));
		}else{
			result = setBitData(buf + 4, size - 4);
		}
	}
	return result;
}

