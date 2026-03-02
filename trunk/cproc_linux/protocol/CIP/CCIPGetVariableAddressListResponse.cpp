/** @file
	@brief プロトコルレイヤ・CCIPGetVariableAddressListサービス受信要求実行のインターフェイス・実装部
*/

#include "CprocCommonInclude.h"

#include "TagCheckCommon.h"
#include "ccipcommon.h"
#include "CCIPGetVariableAddressListResponse.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"

//CJ2�p(CIP��FINS)�A�h���X�����p
//CIP(InstanceObjectNo)
//FINS(CS���[�h)
inline void ConvCIPtoFINS( const BYTE* pCIPdev, BYTE bitOffset, int _nDataType, int bDataTypeArray, BYTE* pFinsDev )
{
	if( pCIPdev == NULL || pFinsDev == NULL ){
		return;
	}
	
	int nDataType = 0;
	if( _nDataType == CIP_DATATYPECODE_ARRAY ){
		nDataType = bDataTypeArray;
	}else{
		nDataType = _nDataType;
	}
	
	BYTE bIOKind = 0x00;
	BYTE bOffset = 0;
	switch(  pCIPdev[0] ){
	case 0x01:	//CIO
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x30;
		else										bIOKind = 0xB0;
		break;
	case 0x03:	//DM
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x02;
		else										bIOKind = 0x82;
		break;
	case 0x04:	//WR
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x31;
		else										bIOKind = 0xB1;
		break;
	case 0x05:	//HR
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x32;
		else										bIOKind = 0xB2;
		break;
	case 0x06:	//AR
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x33;
		else										bIOKind = 0xB3;
		break;
	case 0x07:	//TIM
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x00;	//�s���ȃG���A
		else										bIOKind = 0x89;
		break;
	case 0x08:	//TU
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x09;
		else										bIOKind = 0x00;	//�s���ȃG���A
		break;
	case 0x09:	//CNT
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x00;	//�s���ȃG���A
		else										bIOKind = 0x89;
		bOffset = 0x80;
		break;
	case 0x0A:	//CU
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x09;
		else										bIOKind = 0x00;	//�s���ȃG���A
		bOffset = 0x80;
		break;
	case 0x10:	//EM_0
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x20;
		else										bIOKind = 0xA0;
		break;
	case 0x11:	//EM_1
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x21;
		else										bIOKind = 0xA1;
		break;
	case 0x12:	//EM_2
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x22;
		else										bIOKind = 0xA2;
		break;
	case 0x13:	//EM_3
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x23;
		else										bIOKind = 0xA3;
		break;
	case 0x14:	//EM_4
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x24;
		else										bIOKind = 0xA4;
		break;
	case 0x15:	//EM_5
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x25;
		else										bIOKind = 0xA5;
		break;
	case 0x16:	//EM_6
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x26;
		else										bIOKind = 0xA6;
		break;
	case 0x17:	//EM_7
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x27;
		else										bIOKind = 0xA7;
		break;
	case 0x18:	//EM_8
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x28;
		else										bIOKind = 0xA8;
		break;
	case 0x19:	//EM_9
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x29;
		else										bIOKind = 0xA9;
		break;
	case 0x1A:	//EM_A
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x2A;
		else										bIOKind = 0xAA;
		break;
	case 0x1B:	//EM_B
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x2B;
		else										bIOKind = 0xAB;
		break;
	case 0x1C:	//EM_C
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x2C;
		else										bIOKind = 0xAC;
		break;
	case 0x1D:	//EM_D
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x2D;
		else										bIOKind = 0xAD;
		break;
	case 0x1E:	//EM_E
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x2E;
		else										bIOKind = 0xAE;
		break;
	case 0x1F:	//EM_F
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x2F;
		else										bIOKind = 0xAF;
		break;
	case 0x20:	//EM_10
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE0;
		else										bIOKind = 0x60;
		break;
	case 0x21:	//EM_11
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE1;
		else										bIOKind = 0x61;
		break;
	case 0x22:	//EM_12
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE2;
		else										bIOKind = 0x62;
		break;
	case 0x23:	//EM_13
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE3;
		else										bIOKind = 0x63;
		break;
	case 0x24:	//EM_14
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE4;
		else										bIOKind = 0x64;
		break;
	case 0x25:	//EM_15
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE5;
		else										bIOKind = 0x65;
		break;
	case 0x26:	//EM_16
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE6;
		else										bIOKind = 0x66;
		break;
	case 0x27:	//EM_17
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE7;
		else										bIOKind = 0x67;
		break;
	case 0x28:	//EM_18
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0xE8;
		else										bIOKind = 0x68;
		break;
	case 0x3E:	//EM
		if( nDataType == CIP_DATATYPECODE_BOOL )	bIOKind = 0x0A;
		else										bIOKind = 0x98;
		break;
	default:
		bIOKind = 0x00;	//�s���Ȓl
	}

	DWORD addr = (DWORD)pCIPdev[2] + ( (DWORD)(pCIPdev[3]) << 8 ) + ( (DWORD)(pCIPdev[4]) << 16 );
	addr /= 2;
	pFinsDev[0] = bIOKind;										//Area
	pFinsDev[1] = (BYTE)(( addr >> 8 )&0x000000FF) + bOffset;	//(LH)
	pFinsDev[2] = addr&0x0000FFFF;								//(LL)
	pFinsDev[3] = bitOffset;									//bit
}

/**
	@brief �z��^�̊m�F
	@param NS_nDataType 			[in] NS���̃f�[�^�^ID
	@param NS_nDataTypeArray		[in] NS���̔z��T�C�Y
	@param Target_nDataType			[in] ����z�X�g�̃f�[�^�^ID
	@param Target_nDataTypeArray	[in] ����z�X�g�̃T�C�Y
	@param Target_nArrayElementNum 	[in] ����z�X�g�̔z��T�C�Y
	@return true:�ƍ���v����/false:�ƍ��s��v
*/
int IsArrayTag( int NS_nDataType, int NS_nDataTypeArray, int Target_nDataType, int Target_nDataTypeArray, int Target_nArrayElementNum )
{
	if( Target_nDataType != CIP_DATATYPECODE_ARRAY ){
		//�z��łȂ�
		CIP_DEBUG_PRINT("IsArrayTag1 %d %d\n", Target_nDataTypeArray, CIP_DATATYPECODE_ARRAY );
		return DIFF_DATA_TYPE;
	}

	if( NS_nDataType != Target_nDataTypeArray ){
		//�f�[�^�^�C�v�Ⴂ
		CIP_DEBUG_PRINT("IsArrayTag2 %d %d\n", NS_nDataType, Target_nDataTypeArray );
		return DIFF_DATA_TYPE;
	}

	if( NS_nDataTypeArray != Target_nArrayElementNum ){
		//�T�C�Y�Ⴂ
		CIP_DEBUG_PRINT("IsArrayTag3 %d %d\n", NS_nDataTypeArray, Target_nArrayElementNum );
		return DIFF_ARRAY_SIZE;
	}

	return TAG_CMP_SUCCESS;	
}

/**
	@brief String�^�̊m�F
	@param NS_nDataTypeArray		[in] NS���̔z��T�C�Y
	@param Target_nDataType			[in] ����z�X�g�̃f�[�^�^ID
	@param Target_nSize				[in] ����z�X�g�̃T�C�Y
	@return true:�ƍ���v����/false:�ƍ��s��v
*/
int IsStringTag( int NS_nDataTypeArray, int Target_nDataType, int Target_nSize )
{
	if( Target_nDataType != CIP_DATATYPECODE_STRING ){
		//�f�[�^�^�Ⴂ
		CIP_DEBUG_PRINT("IsStringTag1 %d %d\n", Target_nDataType, CIP_DATATYPECODE_STRING );
		return DIFF_DATA_TYPE;
	}

	//PLC��STRING�̃T�C�Y�́ACX-P�Őݒ肵���l+1�ƂȂ�B
	if( ( NS_nDataTypeArray+1 ) != Target_nSize ){
		//�T�C�Y�Ⴂ
		CIP_DEBUG_PRINT("IsStringTag2 %d %d\n", NS_nDataTypeArray, Target_nSize );
		return DIFF_STRING_SIZE;
	}

	return TAG_CMP_SUCCESS;	
}

/**
	@brief �^�O�ϐ��̃f�[�^�^�̊m�F
	@param NS_nDataType				[in] NS���̃f�[�^�^ID
	@param Target_nDataType			[in] ����z�X�g�̃f�[�^�^ID
	@return true:�ƍ���v����/false:�ƍ��s��v
*/
int IsTag( int NS_nDataType, int Target_nDataType )
{
	if( NS_nDataType != Target_nDataType ){
		//�f�[�^�^�C�v�Ⴂ
		CIP_DEBUG_PRINT("IsTag %d %d\n", NS_nDataType, Target_nDataType );
		return DIFF_DATA_TYPE;
	}

	return TAG_CMP_SUCCESS;	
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
bool CCIPGetVariableAddressListResponse::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr )
{
	setReadData( _host, buf, size );
	if(false == CCIPResponse::set(_host, buf, size, _cmdType, hostType, finsAddr )){
		return false;
	}

	return true;
}

/**
	@brief 読み出したデータを共有メモリに書き込む
	@param buf [in] 書き込みデータ
	@param bufSize [in] 書込み用情報を取得するID
	@return true/false
*/
bool  CCIPGetVariableAddressListResponse::setReadData( short _host, BYTE* buf, int bufSize)
{
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	if( tagKeyData == NULL )  return false;
	if( m_nTagCmpNum <= 0 )	return false;

	bool bCmpFlag = false;
	BYTE* pbuf = buf;
	if( !memcmp(&pbuf[0],GETVARIABLEADDRESSLIST_RES_HEAD, sizeof(GETVARIABLEADDRESSLIST_RES_HEAD)) ){
		//正常
		CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse OK\n");
		bCmpFlag = TagCheck( _host, &pbuf[GET_VAL_ADD_LIST_RSP_RESPONSE_OFFSET] );
	}else if( !memcmp(&pbuf[0],GETVARIABLEADDRESSLIST_NOTAG_RES_HEAD, sizeof(GETVARIABLEADDRESSLIST_NOTAG_RES_HEAD))){
		//通信上のエラーでないため、エラーコードを正常コードに戻す。
		buf[GET_VAL_ADD_LIST_RSP_GENERALSTATUS] = 0x00;		//照合エラーにする。
		buf[GET_VAL_ADD_LIST_RSP_ADDITIONALSTATUS] = 0x00;	//照合エラーにする。
		if( !memcmp(&pbuf[sizeof(GETVARIABLEADDRESSLIST_NOTAG_RES_HEAD)+1],GETVARIABLEADDRESSLIST_NOTAG_RES_ADD, sizeof(GETVARIABLEADDRESSLIST_NOTAG_RES_ADD))){
			//PLC側にタグがないときのエラー
			CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse No Tag\n");
			NoTagCheck( _host, &pbuf[GET_VAL_ADD_LIST_RSP_ERRORRESPONSE_OFFSET] );
			bCmpFlag = false;
		}else{
			//パラメータ設定エラー
			CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse Parameter NG\n");
			return false;
		}
	}else if( !memcmp(&pbuf[0],GETVARIABLEADDRESSLIST_OBJECT_STATE_CONFLICT_HEAD, sizeof(GETVARIABLEADDRESSLIST_OBJECT_STATE_CONFLICT_HEAD))){
		//PLC側が変数ダウンロード中
		CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse NG PLC Downdoading\n");
		return false;
	}else{
		//通信エラー
		CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse NG\n");
		WriteCommErrorLog( _host,  buf, bufSize );
		return false;
	}

	SetTagCmpData( _host, bCmpFlag );

	return true;
}

/**
	@brief タグ照合の完了データの設定
	@param nHostNo [in] ホスト番号
	@param bCmpFlag [in] 照合結果フラグ
	@return true
*/
bool  CCIPGetVariableAddressListResponse::SetTagCmpData( int nHostNo, bool bCmpFlag )
{
	//ローカルの照合結果を保存する。
	if( !bCmpFlag ){
		//照合エラー
		tagList.SetTagCmpErrFlg( nHostNo, true );
	}
	
	//タグ照合のレスポンスを受けたフラグを立てる
	tagList.SetTagCmpResponseFlag( nHostNo, true );

	int wTagNum = 0;
	int wUpdateTagNum = 0;
	tagList.GetTagCmpNum( nHostNo, wUpdateTagNum );
	tagList.GetTagNum( nHostNo, wTagNum );
	CIP_DEBUG_PRINT("SetTagCmpData wTagNum(%d) wUpdateTagNum(%d)\n", wTagNum, wUpdateTagNum + m_nTagCmpNum );
	if( ( wUpdateTagNum + m_nTagCmpNum ) >= wTagNum ){
		bool bTagCmpErr = 0;
		tagList.GetTagCmpErrFlg( nHostNo, bTagCmpErr );
		CIP_DEBUG_PRINT("SetTagCmpData End (%d)\n", bTagCmpErr );
		if( !bTagCmpErr ){
			//全てのタグ照合が完了してOKのときにフラグを立てる
			tagList.SetTagChangeCompleteFlg( nHostNo, true );
		}
	}

	//タグ照合が完了した個数をセットする。
	CIP_DEBUG_PRINT("AddUpdateTagNum %d\n", m_nTagCmpNum );
	tagList.AddTagCmpNum( nHostNo, m_nTagCmpNum );

	return true;
}

/**
	@brief タグ解決のレスポンスデータの解析
	@param nHostNo [in] ホスト番号
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:NG
*/
bool  CCIPGetVariableAddressListResponse::TagCheck( int nHostNo, const BYTE* resBuf )
{
	DWORD TagRevL = 0;
	DWORD TagRevH = 0;	
	
	//タグDBのRevision管理
	tagList.GetTagListRevision( nHostNo, m_TagRevH, m_TagRevL );

	memcpy( &TagRevL, &resBuf[GET_VAL_ADD_LIST_RSP_TAGREVL_OFFSET], sizeof( DWORD) );
	memcpy( &TagRevH, &resBuf[GET_VAL_ADD_LIST_RSP_TAGREVH_OFFSET], sizeof( DWORD) );
	WORD wTagSize = getWORD_BYTE_LHToValue( &resBuf[GET_VAL_ADD_LIST_RSP_TAGNUM_OFFSET] );
	CIP_DEBUG_PRINT("TagRevL %08x\n", TagRevL );
	CIP_DEBUG_PRINT("TagRevH %08x\n", TagRevH );
	CIP_DEBUG_PRINT("nTagSize %d\n", wTagSize );

	bool bCmpFlag = true;
   	for( WORD i = 0; i < wTagSize; i++ ){
   		bool bRef;
		bRef = CheckAddress( nHostNo, i, &resBuf[GET_VAL_ADD_LIST_RSP_ADRESSINFO_OFFSET + i*GET_VAL_ADD_LIST_RSP_ADRESSINFO_SIZE] );
   		bCmpFlag &= bRef;	//照合結果フラグ OKのときtrue
 	}

	if( m_TagRevH == 0x0 && m_TagRevL == 0x0 ){
		//Tag Data Revision Updata
		tagList.SetTagListRevision( nHostNo, TagRevH, TagRevL );
	}
//	tagList.DebugTagList();	//デバッグ用
   	return bCmpFlag;
}

/**
	@brief タグ変数の照合を行う
	@param nHostNo					[in] ホスト番号
	@param dwKey					[in] タグ変数番号
	@param Target_nDataType			[in] データ型ID
	@param Target_nDataTypeArray	[in] 配列のデータ型ID
	@param Target_nSize 			[in] タグ変数のサイズ
	@param Target_nArrayElementNum	[in] 配列のサイズ
	@return 照合のエラーコード( 0:成功 1以上は、エラーコード)
*/
int CCIPGetVariableAddressListResponse::IsTagComp( int nHostNo, DWORD dwKey, int Target_nDataType, int Target_nDataTypeArray, DWORD Target_nSize, DWORD Target_nArrayElementNum )
{
	int NS_nDataType = 0;
	DWORD NS_nDataTypeArray = 0;
	int nType = 0;

	tagList.FindTag( nHostNo, dwKey, NS_nDataType, NS_nDataTypeArray, nType );
	CIP_DEBUG_PRINT("Tag NS_nDataType %d\n", NS_nDataType );
	CIP_DEBUG_PRINT("Tag NS_nDataTypeArray %d\n", NS_nDataTypeArray );
	CIP_DEBUG_PRINT("Tag type %d\n", nType );

	//Array
	if( NS_nDataType != CIP_DATATYPECODE_STRING && NS_nDataTypeArray > 0 ){
		return IsArrayTag( NS_nDataType, NS_nDataTypeArray, Target_nDataType, Target_nDataTypeArray, Target_nArrayElementNum );
	}  

	//String型の確認
	if( NS_nDataType == CIP_DATATYPECODE_STRING ){
		return IsStringTag( NS_nDataTypeArray, Target_nDataType, Target_nSize );
	}

	//タグ変数の確認
	return IsTag( NS_nDataType, Target_nDataType );
}

/**
	@brief タグ解決のレスポンスデータの解析
	@param nHostNo [in] ホスト番号
	@param i [in] レスポンスデータのブロック番号
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:NG
*/
bool  CCIPGetVariableAddressListResponse::CheckAddress( int nHostNo, WORD i, const BYTE* resBuf )
{
	const BYTE* keyData = tagKeyData->getBuffer();
	if( keyData == NULL ){
		return false;
	}

	DWORD tagListNo = getDWORD_BYTE_HLToValue( &keyData[i*GET_VAL_ADD_LIST_RSP_KEY_SIZE] );	//Key
	DWORD	dwKey = 0;
	tagList.GetPosToKey( nHostNo, tagListNo, dwKey );

	BYTE	bDataType 		= resBuf[GET_VAL_ADD_LIST_RSP_DATATYPE_OFFSET];
	BYTE	bDataTypeArray 	= resBuf[GET_VAL_ADD_LIST_RSP_DATATYPE_ARRAY_OFFSET];
	DWORD	dwSize 			= getDWORD_BYTE_LHToValue( &resBuf[GET_VAL_ADD_LIST_RSP_SIZE_OFFSET] );
	DWORD	dwArraySize 	= getDWORD_BYTE_LHToValue( &resBuf[GET_VAL_ADD_LIST_RSP_ARRAY_SIZE_OFFSET] );
	BYTE	bBitOffset		= resBuf[GET_VAL_ADD_LIST_RSP_BIT_OFFSET];

	CIP_DEBUG_PRINT("bDataType %x\n", bDataType );
	CIP_DEBUG_PRINT("bDataTypeArray %x\n", bDataTypeArray );
	CIP_DEBUG_PRINT("dwSize %d\n", dwSize );
	CIP_DEBUG_PRINT("dwArraySize %d\n", dwArraySize );
	CIP_DEBUG_PRINT("bBit %02x\n", bBitOffset );

#if 1	//デバッグ用
	BYTE	bAreaType 		= resBuf[GET_VAL_ADD_LIST_RSP_AREATYPE_OFFSET];
	CIP_DEBUG_PRINT("bAreaType %02x\n", bAreaType );
	DWORD	dwAdressValue 	= getDWORD_BYTE_LHToValue( &resBuf[GET_VAL_ADD_LIST_RSP_ADRESSVALUE_OFFSET] );
	CIP_DEBUG_PRINT("dwAdressValue %04x\n", dwAdressValue );
#endif

	//照合OK
	int nErrorCode = IsTagComp( nHostNo, dwKey, (int)bDataType, (int)bDataTypeArray, dwSize, dwArraySize );
	if( nErrorCode == 0 ){
		//照合一致
		BYTE FinsDev[4];
		ConvCIPtoFINS( &resBuf[GET_VAL_ADD_LIST_RSP_AREATYPE_OFFSET], bBitOffset, bDataType, bDataTypeArray, FinsDev );
		CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse %02x %02x %02x %02x\n", FinsDev[0], FinsDev[1], FinsDev[2], FinsDev[3] );
		tagList.WriteAddress( nHostNo, dwKey, FinsDev );
		return true;
	}else{
		//ファイルに書き込む
		CIP_DEBUG_PRINT("hostNo %d, errorKey %d, nErrorCode %d\n", nHostNo, dwKey, nErrorCode );
		int nErrorTagLogNum = 0;
		tagList.GetErrorTagNum( nHostNo, nErrorTagLogNum);
		if( nErrorTagLogNum > ERRROTAGCOMP_LOGSIZE ){
			//ログの保存タグ数を制限するため
			return false;
		}

		tagList.AddErrorTagNum( nHostNo, 1 );
		WriteErrorLog( nHostNo, dwKey, nErrorCode );
		return false;
	}
}

/**
	@brief エラーログの書込み
	@param nHostNo [in] ホスト番号
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:NG
*/
void  CCIPGetVariableAddressListResponse::NoTagCheck( int nHostNo, const BYTE* resBuf )
{
	int nErrorTagSize = (int)getWORD_BYTE_LHToValue( &resBuf[GET_VAL_ADD_LIST_RSP_ERRORNO_OFFSET] );

	int nErrorTagLogNum = 0;
	tagList.GetErrorTagNum( nHostNo, nErrorTagLogNum );	//すでにエラー登録されているタグ数。
	tagList.AddErrorTagNum( nHostNo, nErrorTagSize);	//エラー登録として追加するタグ数。
	if( nErrorTagLogNum > ERRROTAGCOMP_LOGSIZE ){
		//ログの保存タグ数を制限するため
		return;
	}

	WriteNoTagErrorLog( nHostNo, nErrorTagSize, &resBuf[GET_VAL_ADD_LIST_RSP_ERRORNUM_OFFSET] );
}

/**
	@brief エラーログの書込み(相手ホストにタグが存在しない場合)
	@param nHostNo [in] ホスト番号
	@param nErrorTagNum [in] エラー数
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:NG
*/
void  CCIPGetVariableAddressListResponse::WriteNoTagErrorLog( int nHostNo, int nErrorTagNum, const BYTE* resBuf )
{
	CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse::WriteErrorLog %d\n", nErrorTagNum );

	int 	nErrorTagNo;
	DWORD	errorKey;

	const BYTE* keyData = tagKeyData->getBuffer();

	FILE *fp;
	fp = fopen( MAKE_TAGCOMP_PATH_TFNAME, "a");
	if( fp ==NULL ){
		return;
	}
	
	int nMaxWriteErrorTag = 0;
	if( nErrorTagNum < ERRROTAGCOMP_LOGSIZE ){
		nMaxWriteErrorTag = nErrorTagNum;
	}else{
		nMaxWriteErrorTag = ERRROTAGCOMP_LOGSIZE;
	}
	for( int i = 0; i < nMaxWriteErrorTag; i++ ){
		int errorNo = (int)getWORD_BYTE_LHToValue( &resBuf[GET_VAL_ADD_LIST_RSP_ERRORNO_SIZE*i] ) - 1;
		DWORD tagListNo = getDWORD_BYTE_HLToValue( &keyData[errorNo*GET_VAL_ADD_LIST_RSP_KEY_SIZE] );	//Key

		tagList.GetPosToKey( nHostNo, tagListNo, errorKey );
		CIP_DEBUG_PRINT("errorNo %d, tagListNo %d, errorKey %d\n", errorNo, tagListNo, errorKey );
		fprintf( fp, "%d,%d,%d,%d,%d\n", nHostNo, errorKey, NO_TAG, IGNORE_TAG, IGNORE_TAG );
	}
	fclose(fp);

	CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse::WriteErrorLog Save OK\n" );
}


/**
	@brief エラーログの書込み
	@param nHostNo [in] ホスト番号
	@param errorKey [in] 存在しないタグ変数番号
	@param nErrorCode [in] エラーコード
	@return true/false true:OK false:NG
*/
void  CCIPGetVariableAddressListResponse::WriteErrorLog( int nHostNo, DWORD errorKey, int nErrorCode )
{
	FILE *fp;
	fp = fopen( MAKE_TAGCOMP_PATH_TFNAME, "a");
	if( fp ==NULL ){
		return;
	}
	fprintf( fp, "%d,%d,%d,%d,%d\n", nHostNo, errorKey, nErrorCode, IGNORE_TAG, IGNORE_TAG );
	fclose(fp);
}

#define WRITE_ERRORBUFFER	6
/**
	@brief エラーログの書込み(通信エラー)
	@param nHostNo [in] ホスト番号
	@return true/false true:OK false:NG
*/
void  CCIPGetVariableAddressListResponse::WriteCommErrorLog( int nHostNo, const BYTE* buf, int bufSize )
{
	FILE *fp;
	fp = fopen( MAKE_TAGCOMP_PATH_TFNAME, "a");
	if( fp ==NULL ){
		return;
	}

	BYTE temBuf[WRITE_ERRORBUFFER];
	memset( temBuf, 0x00, sizeof(temBuf) );
	
	if( bufSize > WRITE_ERRORBUFFER ){
		memcpy( temBuf, buf, WRITE_ERRORBUFFER );
	}else{
		memcpy( temBuf, buf, bufSize );
	}

	CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse::WriteCommErrorLog#1 %02x %02x %02x %02x %02x %02x\n", temBuf[0], temBuf[1], temBuf[2], temBuf[3], temBuf[4], temBuf[5] );
	if( !memcmp(&temBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE2, sizeof(CIP_LOCALTIMEOUT_RESPCODE2) )
	 || !memcmp(&temBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE3, sizeof(CIP_LOCALTIMEOUT_RESPCODE3) ) ){
		//CIPCoreが返したエラーコードをタイムアウトエラーに変換する。
		temBuf[2] = 0x01;
		temBuf[3] = 0x01;
		temBuf[4] = 0x03;
		temBuf[5] = 0x02;
		CIP_DEBUG_PRINT("CCIPGetVariableAddressListResponse::WriteCommErrorLog#2 %02x %02x %02x %02x %02x %02x\n", temBuf[0], temBuf[1], temBuf[2], temBuf[3], temBuf[4], temBuf[5] );
	 }
	
	unsigned long nGeneralCode = (unsigned long)temBuf[2];
	
	//nAdditionalCode は、 LHの順になっているので、RUNで表示するとき用に HLに入れ替え処理を行う。
	unsigned long nAdditionalCode = ((unsigned long) temBuf[3] << 16 ) | ( (unsigned long)temBuf[5] << 8 ) | (unsigned long)temBuf[4];
	fprintf( fp, "%d,%d,%d,%d,%d\n", nHostNo, IGNORE_TAG, TAG_COMM_ERROR, nGeneralCode, nAdditionalCode );
	fclose(fp);
}
