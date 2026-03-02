/** @file
	@brief  マクロ用コマンド応答解析クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "ReadMacroResponse.h"
#define DEBUG_DP  0

#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)		//NSv3 porting: swap macro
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
bool  ReadMacroResponse::setBitData(BYTE *buf, int size)
{
	if( buf == NULL ) return false;
	int idid = 0;
	unsigned short *data = (unsigned short*)buf;
//==============================================================================================
//[NSV3 porting] : Swap required Change 10305 Scenario 5 (self-diagnosis button click getting error)
//[NSV3 porting] : Swap required to get proper bit execution(set/reset)
//==============================================================================================
#ifdef _LINUX
	for(int i=0;i<size;i++)
    	data[i] = SWAPWORD(data[i]);
#endif
	bool result;
	WORD  val;

	areaLock();
	int id = 0;
	int setSize = 0;
	while( id < type.getDataNum())
	{
		for( unsigned short i = 0; i < 16; i++ )
		{
			if( type.getBitPlace(id) == BIT(i) ){
				val = (( *data & type.getBitPlace(id)) > 0) ? 1 : 0;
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
bool  ReadMacroResponse::setData(BYTE *buf, int size, int cntSize)
{
	if( buf == NULL ) return false;

	bool result;
	int setSize = 0;

	areaLock();
	for(int i = 0; i < type.getDataNum(); i++)
	{
		WORD data = getDataValue(buf, cntSize);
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
bool ReadMacroResponse::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	if(false == MacroResponse::set(_host, buf, size, _cmdType, hostType, finsAddr)) return false;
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

