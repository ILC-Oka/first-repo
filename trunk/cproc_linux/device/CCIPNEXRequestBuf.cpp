/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・実装部
*/
#include "ccipcommon.h"
#include "CCIPNEXRequestBuf.h"
#include "CFinsRequestFactory.h"
#include "DeviceCommon.h"
#include "CIPCommonFunction.h"

/**	
	@brief データセット
	@param _index [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@param typeLen [in] 0: ビット指定 / 1: チャネル指定
	@return 成功／失敗
*/
bool CCIPNEXRequestBuf::setData(unsigned short _index, const BYTE *_data, short typeLen)
{
	if( _data == NULL || false == type.isSet()){
		return false;
	}
	int cmdType = getCommandKind();
	if( cmdType == configdata::NO_SET ) return false;
	
	switch( cmdType ){

	// 2008.02.18 [NSV800] CIP-FINSカプセル化対応
	case configdata::CIP_FINS_CAPSULE:
		/// CIP-FINSカプセル化
		CIP_DEBUG_PRINT("CCIPNEXRequestBuf::setData#CIP-FINS:size=%d\n", typeLen );
		regAddressData.append(_data, typeLen );
		type.setWriteData( 0, 0);
		break;
	case configdata::CIP_IDENTITY_NORMAL:
		CIP_DEBUG_PRINT("CIP_IDENTITY_NORMAL (id=%d)(typLen=%d)(cmd=%d)\n", _index, typeLen, cmdType );
		if( type.setData(_index, 0) < 0 ) return false;
		regAddressData.append( _data, CIP_ADDRESS_OFFSET);
		nomalRegAddress.append( _data, CIP_ADDRESS_OFFSET);
		break;
	case configdata::CIP_IDENTITY_PRIOR:
		CIP_DEBUG_PRINT("CIP_IDENTITY_PRIOR (id=%d)(typLen=%d)(cmd=%d)\n", _index, typeLen, cmdType );
		if( type.setWriteData( _index, 0) < 0 ) return false;
		regAddressData.append(_data, CIP_ADDRESS_OFFSET);
		break;

		// 2009.12.01 [NSV840] kajikawa NEX_NJ対応
	case configdata::CIP_GET_VARIABLE_ACCESS_KEY_LIST:
		CIP_DEBUG_PRINT("CIP_GET_VARIABLE_ACCESS_KEY_LIST (%d)(%d)(%d)\n", _index, typeLen, cmdType );
		//ビット指定の時はビット位置保存
		if( type.setWriteData( 0, 0) < 0 ) return false;
		regAddressData.append(_data, CIP_ADDRESS_OFFSET);
		break;
	case configdata::CIP_GETACCESSKEYMULTIPLE:
	case configdata::READ_MACRO_NEX_NJ:
		{
			CIP_DEBUG_PRINT("CIP_GETACCESSKEYMULTIPLE (id=%d)(typLen=%d)(cmd=%d)\n", _index, typeLen, cmdType );
			BYTE tmp[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
			memcpy( tmp, _data, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			BYTE bit = 0;
			if(typeLen == 0){//BOOL型の変数（VB）とCJ互換エリアのビット読出しの場合
				bit = _data[NJ_BIT_PLACE] & 0x0F;//ビット情報はLISTNOの最下位バイトの下位4ビットに含む
				bit++;
				if( !IsBOOLType(tmp[CIP_ACCESSKEY_SIZE]) ){//CJ互換エリアのビット読出しの場合
					tmp[NJ_BIT_PLACE] = _data[NJ_BIT_PLACE] & 0xF0;//ビット情報をクリア
				}
				CIPPORT_DEBUG_DUMP( (char*)&_data[NJ_BIT_PLACE], 1 );
			}
			if( type.setData(_index, bit) < 0 ) return false;//ビット位置情報を保存
			regAddressData.append(tmp, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			nomalRegAddress.append(tmp, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			CIP_DEBUG_DUMP( (char*)tmp, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
		}
		break;
	case configdata::CIP_SETACCESSKEYMULTIPLE:
	case configdata::SHARED_MEM_WRITE:
		{
			CIP_DEBUG_PRINT("CIP_SETACCESSKEYMULTIPLE(%d)(%d)(%d)\n", _index, typeLen, cmdType );
			BYTE tmp[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
			memcpy( tmp, _data, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			if( type.setWriteData( _index, 0) < 0 ) return false;
			/// Bufferの最後にデータを追加します。
			regAddressData.append(tmp, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			CIP_DEBUG_DUMP( (char*)tmp, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
		}
		break;
	case configdata::CIP_SETACCESSKEYMULTIPLE_BIT://BOOL型の変数（VB）とCJ互換エリアのビット読出しの場合
		{
			CIP_DEBUG_PRINT("CIP_SETACCESSKEYMULTIPLE_BIT(%d)(%d)(%d)\n", _index, typeLen, cmdType );
			BYTE tmp[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
			memcpy( tmp, _data, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			BYTE bit = _data[NJ_BIT_PLACE] & 0x0F;//ビット情報はLISTNOの最下位バイトの下位4ビットに含む
			bit++;
			CIP_DEBUG_DUMP( (char*)&_data[NJ_BIT_PLACE], 1 );
			if( type.setWriteData( _index, bit) < 0 ) return false;
			/// Bufferの最後にデータを追加します。
			regAddressData.append(tmp, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			CIP_DEBUG_DUMP( (char*)tmp, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
		}
		break;
	default:
		CIP_DEBUG_PRINT("no cmdType(CCIPNEXRequestBuf::setData)#cmdType=%d\n", cmdType );
		break;
	}
	return true;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CCIPNEXRequestBuf::getPriorAddressBuf()
{
	int cmdType = getCommandKind();
	
	if( cmdType == configdata::NO_SET ) return NULL;
	
	if( preRegAddress == NULL ) return NULL;
	if(false == preRegAddress->sort(CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE)) return NULL;
	if(false == preRegAddress->optimize(CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE)) return NULL;

	return preRegAddress;
}
/**
	@brief 2ワード扱いのデータバッファ取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CCIPNEXRequestBuf::getDwordAddressBuf()
{
	return NULL;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CCIPNEXRequestBuf::getNomarlAddressBuf()
{
	int cmdType = getCommandKind();
	
	if( cmdType == configdata::NO_SET ) return NULL;
	
	if(false == nomalRegAddress.sort(CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE)) return NULL;
	if(false == nomalRegAddress.optimize(CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE)) return NULL;
	return &nomalRegAddress;
}
