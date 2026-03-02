/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsRequestBuf.h"

const int IO_KIND_PLACE = 0;
const int BIT_PLACE = 3;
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
bool CFinsRequestBuf::setData(unsigned short _id, const BYTE *_data, short typeLen)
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
	}else if( cmdType == configdata::FINS_2301 ){
		if( _id != 0 && _id != 1 ) return false;
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, ADDRESS_OFFSET);
	}else if( cmdType == configdata::FINS_0102 || cmdType == SHARED_MEM_WRITE ){
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, ADDRESS_OFFSET);
	}else if( cmdType == configdata::FINS_0102_BIT ){
		if( _id != 0 && _id != 1 ) return false;
		WORD bit = getBitValue(_data, typeLen);
		if( type.setWriteData(_id, bit) < 0 ) return false;
		regAddressData.append(_data, ADDRESS_OFFSET);
	}else{
		//ビット指定の時はビット位置保存
		WORD bit = getBitValue(_data, typeLen);
		if( type.setData(_id, bit) < 0 ) return false;
		regAddressData.append(_data, ADDRESS_OFFSET);
		nomalRegAddress.append(_data, ADDRESS_OFFSET);
	}
	return true;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsRequestBuf::getPriorAddressBuf()
{
	if( preRegAddress == NULL ) return NULL;
	if(false == preRegAddress->sort(ADDRESS_OFFSET)) return NULL;
	if(false == preRegAddress->optimize(ADDRESS_OFFSET)) return NULL;

	return preRegAddress;
}
/**
	@brief 2ワード扱いのデータバッファ取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsRequestBuf::getDwordAddressBuf()
{
	if( dwordAddress == NULL ) return NULL;
	if(false == dwordAddress->sort(ADDRESS_OFFSET)) return NULL;
	if(false == dwordAddress->optimize(ADDRESS_OFFSET)) return NULL;

	return dwordAddress;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsRequestBuf::getNomarlAddressBuf()
{
	if(false == nomalRegAddress.sort(ADDRESS_OFFSET)) return NULL;
	if(false == nomalRegAddress.optimize(ADDRESS_OFFSET)) return NULL;
	return &nomalRegAddress;
}


