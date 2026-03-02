/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "ccipcommon.h"
#include "CCIPRequestBuf.h"
#include "CFinsRequestFactory.h"
#include "DeviceCommon.h"

const int IO_KIND_PLACE = 0;
const int BIT_PLACE = 3;

/**
	@brief アドレス情報変換（bitをchannelに変換)
	(注意)
	 regAddressData/nomalRegAddressには、FINSアドレスフォーマット(4Byte)で保存している。
	 CIPアドレスフォーマットに変換しているのは、リクエストを作成する直前で行っているため、
	 FINSアドレスフォーマットのみ考慮して実装を行う。
	
	読み出し時に使用
	@param data [in]  アドレス値
	@param trData[out] コマンド用アドレス
	@return ビット情報
*/
WORD CCIPRequestBuf::getAddresType(const BYTE *data, BYTE *trData)
{
	if(data == NULL || trData == NULL ) return 0;
	memcpy( trData, data, ADDRESS_OFFSET);

	WORD bit = 0;
	bool bBitFlg;
	bBitFlg = ChgIoKindOmAddressBitToChannel( data[IO_KIND_PLACE], trData[IO_KIND_PLACE] );
	if( bBitFlg ){
		bit = getAddresTypeBit( data );
	}
	trData[BIT_PLACE] = (BYTE)0x00;
	return bit;
}

WORD CCIPRequestBuf::getAddresTypeBit(const BYTE *data)
{
	if(data == NULL) return 0;
	//読み出し時は全てチャネル指定
	return (WORD)data[BIT_PLACE] + 1;
}

/**	
	@brief データセット
	@param _index [in] アドレスID(登録データの何番目か？／書き込みの時は書き込みデータ)
	@param _data [in] 登録アドレス
	@param typeLen [in] 0: ビット指定 / 1: チャネル指定
	@return 成功／失敗
*/
bool CCIPRequestBuf::setData(unsigned short _index, const BYTE *_data, short typeLen)
{
	if( _data == NULL || false == type.isSet()){
		return false;
	}
	int cmdType = getCommandKind();
	if( cmdType == configdata::NO_SET ) return false;
	
	switch( cmdType ){
	case configdata::CIP_GETADDRESSMULTIPLE:
	case configdata::READ_MACRO_CJ2EIP:
		{
			CIP_DEBUG_PRINT("CIP_GETADDRESSMULTIPLE (id=%d)(typLen=%d)(cmd=%d)\n", _index, typeLen, cmdType );
			BYTE tmp[ADDRESS_OFFSET];
			WORD bit = getAddresType( _data, tmp );
			if( type.setData(_index, bit) < 0 ) return false;
			regAddressData.append(tmp, CIP_ADDRESS_OFFSET);
			nomalRegAddress.append(tmp, CIP_ADDRESS_OFFSET);
		}
		break;
	case configdata::CIP_SETADDRESS:
	case configdata::SHARED_MEM_WRITE:
		/// BlockStringNWriteの場合は、Area Classificationは不要です。
		CIP_DEBUG_PRINT("CIP_SETADDRESS(%d)(%d)(%d)\n", _index, typeLen, cmdType );
		if( type.setWriteData( _index, 0) < 0 ) return false;
		/// Bufferの最後にデータを追加します。
		regAddressData.append(_data, CIP_ADDRESS_OFFSET);
		break;
	case configdata::CIP_SETADDRESS_BIT:
		{
			CIP_DEBUG_PRINT("CIP_SETADDRESS_BIT(%d)(%d)(%d)\n", _index, typeLen, cmdType );
			WORD bit = getAddresTypeBit( _data );
			if( type.setWriteData(_index, bit) < 0 ) return false;
			regAddressData.append(_data, CIP_ADDRESS_OFFSET);
		}
		break;
	case configdata::CIP_SETADDRESS_BITRMW:
		{
			CIP_DEBUG_PRINT("CIP_SETADDRESS_BITRMW(%d)(%d)(%d)\n", _index, typeLen, cmdType );
			BYTE tmp[ADDRESS_OFFSET];
			WORD bit = getAddresType( _data, tmp );
			if( type.setWriteData(_index, bit) < 0 ) return false;
			regAddressData.append(tmp, CIP_ADDRESS_OFFSET);
		}
		break;
	case configdata::CIP_GET_VARIABLE_ADDRESS_LIST:
		CIP_DEBUG_PRINT("CIP_GET_VARIABLE_ADDRESS_LIST (%d)(%d)(%d)\n", _index, typeLen, cmdType );
		//ビット指定の時はビット位置保存
		if( type.setWriteData( 0, 0) < 0 ) return false;
		regAddressData.append(_data, CIP_ADDRESS_OFFSET);
		break;
	// 2008.02.18 [NSV800] CIP-FINSカプセル化対応
	case configdata::CIP_FINS_CAPSULE:
		/// CIP-FINSカプセル化
		CIP_DEBUG_PRINT("CCIPRequestBuf::setData#CIP-FINS:size=%d\n", typeLen );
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
	default:
		CIP_DEBUG_PRINT("no cmdType(CCIPRequestBuf::setData)#cmdType=%d\n", cmdType );
		break;
	}
	return true;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CCIPRequestBuf::getPriorAddressBuf()
{
	int cmdType = getCommandKind();
	if( cmdType == configdata::NO_SET ) return NULL;
	if( preRegAddress == NULL ) return NULL;
	if(false == preRegAddress->sort(CIP_ADDRESS_OFFSET)) return NULL;
	if(false == preRegAddress->optimize(CIP_ADDRESS_OFFSET)) return NULL;

	return preRegAddress;
}
/**
	@brief 2ワード扱いのデータバッファ取得
	ソートとOptimizeを行っておく
*/
//[確認]
CBinBuff* CCIPRequestBuf::getDwordAddressBuf()
{
	return NULL;
}

/**
	@brief 優先処理対象用バッファの取得
	ソートとOptimizeを行っておく
*/
CBinBuff* CCIPRequestBuf::getNomarlAddressBuf()
{
	int cmdType = getCommandKind();
	if( cmdType == configdata::NO_SET ) return NULL;
	if(false == nomalRegAddress.sort(CIP_ADDRESS_OFFSET)) return NULL;
	if(false == nomalRegAddress.optimize(CIP_ADDRESS_OFFSET)) return NULL;
	return &nomalRegAddress;
}
