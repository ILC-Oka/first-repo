/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsSiemensRequestBuf.h"

#define SIEMENS_ADDRESS_OFFSET	6

const int IO_KIND_PLACE = 0;
const int BIT_PLACE = 5;
const int ADDRESS_PLACE = 3;
inline WORD getBitValue(const BYTE* _data, short typeLen){
	return (typeLen == 0) ? (WORD)_data[BIT_PLACE] + 1 : 0;
}

/**	
	@brief データセット
	@param _id [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@param typeLen [in] 0: ビット指定 / 1: チャネル指定
	@return 成功／失敗
*/
bool CFinsSiemensRequestBuf::setData(unsigned short _id, const BYTE *_data, short typeLen)
{
	if( _data == NULL || false == type.isSet()){
		return false;
	}
	int cmdType = getCommandKind();
	if( cmdType == configdata::NO_SET ) return false;
	
	if( cmdType == configdata::FINS_FREE_FORMAT ){
		//フリースタイルコマンドのセットは１回
		if( regAddressData.getLen() > 0 ) return false;
		//_idにはデータ長が入る
		regAddressData.append(_data, _id);
// 2006.03.14	書き込みエラー対応
//	}else if( cmdType == configdata::FINS_2301 ){
	}else if( cmdType == configdata::FINS_SIEMENS_2301 ){
		if( _id != 0 && _id != 1 ) return false;
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, SIEMENS_ADDRESS_OFFSET);
// 2006.03.14	書き込みエラー対応
//	}else if( cmdType == configdata::FINS_0102 || cmdType == SHARED_MEM_WRITE ){
	}else if( cmdType == configdata::FINS_SIEMENS_0102 || cmdType == SHARED_MEM_WRITE ){
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, SIEMENS_ADDRESS_OFFSET);
// 2006.03.14	書き込みエラー対応
//	}else if( cmdType == configdata::FINS_0102_BIT ){
	}else if( cmdType == configdata::FINS_SIEMENS_0102_BIT ){
		return setWrite0102BitData( _id, _data );
	}else{
		// アドレスをチャネルデータに補正
		BYTE tmp[SIEMENS_ADDRESS_OFFSET];
		WORD bit = getAddresType( _data, tmp );
		if( type.setData(_id, bit) < 0 ) return false;
		regAddressData.append(tmp, SIEMENS_ADDRESS_OFFSET);
		nomalRegAddress.append(tmp, SIEMENS_ADDRESS_OFFSET);
	}
	return true;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsSiemensRequestBuf::getPriorAddressBuf()
{
	if( preRegAddress == NULL ) return NULL;
	if(false == preRegAddress->sort(SIEMENS_ADDRESS_OFFSET)) return NULL;
	if(false == preRegAddress->optimize(SIEMENS_ADDRESS_OFFSET)) return NULL;

	return preRegAddress;
}
/**
	@brief 2ワード扱いのデータバッファ取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsSiemensRequestBuf::getDwordAddressBuf()
{
	if( dwordAddress == NULL ) return NULL;
	if(false == dwordAddress->sort(SIEMENS_ADDRESS_OFFSET)) return NULL;
	if(false == dwordAddress->optimize(SIEMENS_ADDRESS_OFFSET)) return NULL;

	return dwordAddress;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsSiemensRequestBuf::getNomarlAddressBuf()
{
	if(false == nomalRegAddress.sort(SIEMENS_ADDRESS_OFFSET)) return NULL;
	if(false == nomalRegAddress.optimize(SIEMENS_ADDRESS_OFFSET)) return NULL;
	return &nomalRegAddress;
}

/**
	@brief アドレス情報取得&変換
	読み出し時に使用
	@param data [in]  アドレス値
	@param trData[out] コマンド用アドレス
	@return ビット情報
*/
WORD CFinsSiemensRequestBuf::getAddresType(const BYTE *data, BYTE *trData)
{
	if(data == NULL || trData == NULL ) return 0;
	memcpy(trData, data, SIEMENS_ADDRESS_OFFSET);
	
	WORD bit = 0;
	WORD nAddress;
	//読み出し時は全てチャネル指定
	int ioKind = (int)data[IO_KIND_PLACE];
	if (ioKind < 0x80){
		trData[IO_KIND_PLACE] += (BYTE)0x80;
		bit = (WORD)data[BIT_PLACE] + 1;
		// アドレスが奇数の時は偶数にし、ビット位置に8を足す
		nAddress = (WORD)(data[ADDRESS_PLACE] << 8 | data[ADDRESS_PLACE + 1]);
		if((nAddress % 2) == 1){
			nAddress -= 1;
			trData[ADDRESS_PLACE] = (BYTE)(nAddress >> 8);
			trData[ADDRESS_PLACE + 1] = (BYTE)(nAddress & 0xFF);
			bit += 8;
		}
	}
	trData[BIT_PLACE] = (BYTE)0x0;
	return bit;
}

/**	
	@brief 書き込みデータ用
	@param _id [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@return 成功／失敗
*/

bool CFinsSiemensRequestBuf::setWrite0102BitData(unsigned short _id, const BYTE *_data)
{
	if( _data == NULL ) return false;
	if( _id != 0 && _id != 1 ) return false;
	BYTE tmp[SIEMENS_ADDRESS_OFFSET];
	WORD bit = getAddresType( _data, tmp );
	if( type.setWriteData(_id, bit) < 0 ) return false;
	regAddressData.append(tmp, SIEMENS_ADDRESS_OFFSET);
	return true;
}

