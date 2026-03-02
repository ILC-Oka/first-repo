/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・実装部
	※現状OMRON／三菱／温調共通で使用可能
*/
#include "CprocCommonInclude.h"

#include "CFinsOmRequestBuf.h"
#include "DeviceCommon.h"

const int IO_KIND_PLACE = 0;
const int BIT_PLACE = 3;
const BYTE IOKIND_TU_CU1 = 0x01;
const BYTE IOKIND_TU_CU2 = 0x09;
const BYTE IOKIND_TIM_CNT1 = 0x81;
const BYTE IOKIND_TIM_CNT2 = 0x89;

/// ２ワード扱いのデータのチェック
inline int getWordSize(BYTE ioKind, short bSerialFlg)
{
	if(bSerialFlg != 0){ 
		return (ioKind == IOKIND_TIM_CNT1 || ioKind == IOKIND_TIM_CNT2 ) ? 2 : 1;
	}
	return 1;
}

/// 優先QQ登録のアドレスをチェックする
inline bool checkPriorQQReg(BYTE ioKind)
{
	return (ioKind == IOKIND_TU_CU1 || ioKind == IOKIND_TU_CU2 ) ? true : false;
}

/**	
	@brief 登録アドレス情報を振り分ける
	@param cmdType [in] 登録コマンド種別
	@param _data [in] 登録アドレス
	@return 成功／失敗
*/
bool CFinsOmRequestBuf::classifyData(int cmdType, BYTE* _data)
{
	bool res = false;
	if( _data == NULL ) return false;
	//QQ+0101の時はＴＵ/ＣＵが優先ＱＱ対象
	if( cmdType == configdata::FINS_0111_0101 ){
		if(checkPriorQQReg(_data[IO_KIND_PLACE])){
			if( preRegAddress == NULL ){
				preRegAddress = new CBinBuff();
				if( preRegAddress == NULL ) return false;
			}
			preRegAddress->append(_data, ADDRESS_OFFSET);
			res = true;
		}
	}
	//シリアル接続で、0111／0104の時はTIM／CNTが2ワード扱い
	if( cmdType == configdata::FINS_0111_0101 || cmdType == configdata::FINS_0104
	|| cmdType == configdata::FINS_0111 ){
		if(2 == getWordSize(_data[IO_KIND_PLACE],getSerialFlg())){
			if( dwordAddress == NULL ){
				dwordAddress = new CBinBuff();
				if( dwordAddress == NULL ) return false;
			}
			dwordAddress->append(_data, ADDRESS_OFFSET);
			res = true;
		}
	}
	return res;
}

/**
	@brief アドレス情報取得&変換
	読み出し時に使用
	@param data [in]  アドレス値
	@param trData[out] コマンド用アドレス
	@return ビット情報
*/
WORD CFinsOmRequestBuf::getAddresType(const BYTE *data, BYTE *trData)
{
	if(data == NULL || trData == NULL ) return 0;
	memcpy(trData, data, ADDRESS_OFFSET);

	WORD bit = 0;
	bool bBitFlg;
	bBitFlg = ChgIoKindOmAddressBitToChannel( data[IO_KIND_PLACE], trData[IO_KIND_PLACE] );
	if( bBitFlg ){
		bit = (WORD)data[BIT_PLACE] + 1;
	}
	trData[BIT_PLACE] = (BYTE)0x00;
	return bit;
}
/**	
	@brief 書き込みデータ用
	@param _id [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@return 成功／失敗
*/

bool CFinsOmRequestBuf::setWrite0102BitData(unsigned short _id, const BYTE *_data)
{
	if( _data == NULL ) return false;
	if( _id != 0 && _id != 1 ) return false;
	BYTE tmp[ADDRESS_OFFSET];
	WORD bit = getAddresType( _data, tmp );
	if( type.setWriteData(_id, bit) < 0 ) return false;
	regAddressData.append(tmp, ADDRESS_OFFSET);
	return true;
}
/**	
	@brief 書き込みデータ用(0102ビット連続書き込み用)
	@param _id [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@return 成功／失敗
	@note	2008.01.10 [NSV800] Modbus RTU対応 新規作成
*/

bool CFinsOmRequestBuf::setWrite0102BitSetData(unsigned short _id, const BYTE *_data)
{
	if( _data == NULL ) return false;
	if( _id != 0 && _id != 1 ) return false;
	BYTE tmp[ADDRESS_OFFSET] = {0};
	memcpy( tmp, _data, ADDRESS_OFFSET );
	
	// ビット位置を取得する（IO種別に0x80を足さない）
	WORD bit = (WORD)_data[BIT_PLACE] + 1;
	if( type.setWriteData(_id, bit) < 0 ) return false;
	
	regAddressData.append(tmp, ADDRESS_OFFSET);
	return true;
}

/**	
	@brief ビット読出し用(0101ビット読み込み用)
	@param _id [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@return 成功／失敗
	@note	2009.07.31 [NSV821C] Modbus0101ビット読み込み対応 新規作成 kajikawa
*/

bool CFinsOmRequestBuf::setRead0101BitSetData(unsigned short _id, const BYTE *_data)
{
	if( _data == NULL ) return false;
	
	WORD bit = (WORD)_data[BIT_PLACE] + 1;
	if( type.setData(_id, bit) < 0 ) return false;
	
	regAddressData.append(_data, ADDRESS_OFFSET);
	nomalRegAddress.append(_data, ADDRESS_OFFSET);
	return true;
}

/**	
	@brief		アドレスデータセット処理（書き込みの場合は書き込みデータもセット）
	@param		_id [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param		_data [in] 登録アドレス
	@return		成功／失敗
	
	@todo 1.	2008.01.10 [NSV800] Modbus RTU対応 0102ビット書き込みコマンド
*/
bool CFinsOmRequestBuf::setData(unsigned short _id, const BYTE *_data, short typeLen)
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
		
	// ビット書き込み（複数デバイス指定可）
	}else if( cmdType == configdata::FINS_2301 ){
		if( _id != 0 && _id != 1 ) return false;
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, ADDRESS_OFFSET);
		
	// 書き込みコマンド
	}else if( cmdType == configdata::FINS_0102 || cmdType == SHARED_MEM_WRITE ){
		if( type.setWriteData(_id, 0) < 0 ) return false;
		regAddressData.append(_data, ADDRESS_OFFSET);
		
	// 0101 + 0102ビット書き込み
	}else if( cmdType == configdata::FINS_0102_BIT ){
		return setWrite0102BitData( _id, _data );
		
	// todo 1. 0102ビット書き込み
	}else if( cmdType == configdata::FINS_0102_BIT_SET ){
		return setWrite0102BitSetData( _id, _data );
	
	// todo 2. Modbus0101ビット読み込み
	}else if( cmdType == configdata::FINS_0101_BIT || cmdType == READ_MACRO_0101_BIT ){
		return setRead0101BitSetData( _id, _data );
	
	}else{
		// アドレスをチャネルデータに補正
		BYTE tmp[ADDRESS_OFFSET] = {0};
		WORD bit = getAddresType( _data, tmp );
		if( type.setData(_id, bit) < 0 ) return false;
		regAddressData.append(tmp, ADDRESS_OFFSET);
		if( false == classifyData(cmdType, tmp )){
			nomalRegAddress.append(tmp, ADDRESS_OFFSET);
		}
	}
	return true;
}

