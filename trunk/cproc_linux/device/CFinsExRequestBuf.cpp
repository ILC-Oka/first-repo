/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・実装部
*/
#include "CprocCommonInclude.h"
#include "CFinsExRequestBuf.h"

const int IO_KIND_PLACE = 0;
const int BIT_PLACE = 5;

inline WORD getBitValue(const BYTE* _data, short typeLen){
	return (typeLen == 0) ? (WORD)_data[BIT_PLACE] + 1 : 0;
}

/**	
	@brief データセット
	@param _id [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@param typeLen [in] 0: ビット指定 / 1: チャネル指定
	@return 成功／失敗
	
	@todo 1.	2007.11.09 [NSV700E] 2ワード単位でのビット書き込み対応 
*/
bool CFinsExRequestBuf::setData(unsigned short _id, const BYTE *_data, short typeLen)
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
	}else if( cmdType == configdata::FINS_EX2301 ){
		if( _id != 0 && _id != 1 ) return false;
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, EX_ADDRESS_OFFSET);
	}else if( cmdType == configdata::FINS_EX0102 || cmdType == SHARED_MEM_WRITE ){
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, EX_ADDRESS_OFFSET);
		
	// todo 1. 2ワードデバイス用ビット計算処理		
	}else if( cmdType == configdata::FINS_EX0102_BIT ||
			cmdType	== configdata::FINS_EX_DWORD_0102_BIT ){
		return setWrite0102BitData( _id, _data );
	}else{
		// アドレスをチャネルデータに補正
		BYTE tmp[EX_ADDRESS_OFFSET] = {0};
		WORD bit = getAddresType( _data, tmp );
		
		if( type.setData(_id, bit) < 0 ) return false;
		regAddressData.append(tmp, EX_ADDRESS_OFFSET);
		nomalRegAddress.append(tmp, EX_ADDRESS_OFFSET);
	}
	return true;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsExRequestBuf::getPriorAddressBuf()
{
	if( preRegAddress == NULL ) return NULL;
	if(false == preRegAddress->sort(EX_ADDRESS_OFFSET)) return NULL;
	if(false == preRegAddress->optimize(EX_ADDRESS_OFFSET)) return NULL;

	return preRegAddress;
}
/**
	@brief 2ワード扱いのデータバッファ取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsExRequestBuf::getDwordAddressBuf()
{
	if( dwordAddress == NULL ) return NULL;
	if(false == dwordAddress->sort(EX_ADDRESS_OFFSET)) return NULL;
	if(false == dwordAddress->optimize(EX_ADDRESS_OFFSET)) return NULL;

	return dwordAddress;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CFinsExRequestBuf::getNomarlAddressBuf()
{
	if(false == nomalRegAddress.sort(EX_ADDRESS_OFFSET)) return NULL;
	if(false == nomalRegAddress.optimize(EX_ADDRESS_OFFSET)) return NULL;
	return &nomalRegAddress;
}

/**
	@brief アドレス情報取得&変換
	読み出し時に使用
	@param data [in]  アドレス値
	@param trData[out] コマンド用アドレス
	@return ビット情報
*/
WORD CFinsExRequestBuf::getAddresType(const BYTE *data, BYTE *trData)
{
	if(data == NULL || trData == NULL ) return 0;
	memcpy(trData, data, EX_ADDRESS_OFFSET);
	
	WORD bit		 = 0;
	WORD nAddress	 = 0;
	
	//読み出し時は全てチャネル指定
	int ioKind = (int)data[IO_KIND_PLACE];
	if (ioKind < 0x80){
		trData[IO_KIND_PLACE] += (BYTE)0x80;
		bit = (WORD)data[BIT_PLACE] + 1;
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

bool CFinsExRequestBuf::setWrite0102BitData(unsigned short _id, const BYTE *_data)
{
	if( _data == NULL ) return false;
	if( _id != 0 && _id != 1 ) return false;
	
	BYTE tmp[EX_ADDRESS_OFFSET] = {0};
	WORD bit = getAddresType( _data, tmp );
	if( type.setWriteData(_id, bit) < 0 ) return false;
	regAddressData.append(tmp, EX_ADDRESS_OFFSET);
	return true;
}

