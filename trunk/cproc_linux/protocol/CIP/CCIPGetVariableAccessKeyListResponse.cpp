/** @file
	@brief プロトコルレイヤ・CCIPGetVariableAccessKeyListサービス受信要求実行のインターフェイス・実装部
*/

#include "ccipcommon.h"
#include "CCIPGetVariableAddressListResponse.h"
#include "CCIPGetVariableAccessKeyListResponse.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"
int IsArrayTag( int NS_nDataType, int NS_nDataTypeArray, int Target_nDataType, int Target_nDataTypeArray, int Target_nArrayElementNum );
int IsTag( int NS_nDataType, int Target_nDataType );
/**
	@brief 受信したレスポンスコードを共有メモリにセットする
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@param _cmdType [in] コマンド種別
	@param finsAddr [in] コマンド送信時のFinsアドレス
	@return 成功/失敗
*/
bool CCIPGetVariableAccessKeyListResponse::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr )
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
bool  CCIPGetVariableAccessKeyListResponse::setReadData( short _host, BYTE* buf, int bufSize)
{
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	if( tagKeyData == NULL )  return false;
	if( m_nTagCmpNum <= 0 )	return false;

	bool bCmpFlag = false;
	BYTE* pbuf = buf;
	if( !memcmp(&pbuf[0],GETVARIABLEACCESSKEYLIST_RES_HEAD, sizeof(GETVARIABLEACCESSKEYLIST_RES_HEAD)) ){
		//正常
		CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse OK\n");
		bCmpFlag = TagCheck( _host, &pbuf[GET_VAL_AKEY_LIST_RSP_RESPONSE_OFFSET] );
	}else if( !memcmp(&pbuf[0],GETVARIABLEACCESSKEYLIST_NOTAG_RES_HEAD, sizeof(GETVARIABLEACCESSKEYLIST_NOTAG_RES_HEAD))){
		//通信上のエラーでないため、エラーコードを正常コードに戻す。
		buf[GET_VAL_AKEY_LIST_RSP_GENERALSTATUS] = 0x00;		//照合エラーにする。
		buf[GET_VAL_AKEY_LIST_RSP_ADDITIONALSTATUS] = 0x00;	//照合エラーにする。
		
		if( !memcmp(&pbuf[sizeof(GETVARIABLEACCESSKEYLIST_NOTAG_RES_HEAD)+1],GETVARIABLEACCESSKEYLIST_NOTAG_RES_ADD, sizeof(GETVARIABLEACCESSKEYLIST_NOTAG_RES_ADD))){
			//PLC側にタグがないときのエラー
			CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse No Tag\n");
			NoTagCheck( _host, &pbuf[GET_VAL_AKEY_LIST_RSP_ERRORRESPONSE_OFFSET], bCmpFlag);
		}else{
			//パラメータ設定エラー
			CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse Parameter NG\n");
			return false;
		}
	}else if( !memcmp(&pbuf[0],GETVARIABLEACCESSKEYLIST_OBJECT_STATE_CONFLICT_HEAD, sizeof(GETVARIABLEACCESSKEYLIST_OBJECT_STATE_CONFLICT_HEAD))){
		//PLC側が変数ダウンロード中
		CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse NG PLC Downdoading\n");
		return false;
	}else if( !memcmp(&pbuf[0],GETVARIABLEACCESSKEYLIST_SERVICE_NOT_SUPPORTED_HEAD, sizeof(GETVARIABLEACCESSKEYLIST_SERVICE_NOT_SUPPORTED_HEAD))){
		//サポート外のサービス指定時のエラー_CJ2相手にコマンド送信した場合
		CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse NG SERVICE_NOT_SUPPORTED\n");
		//通信上のエラーでないため、エラーコードを正常コードに戻す。
		buf[GET_VAL_AKEY_LIST_RSP_GENERALSTATUS] = 0x00;		//照合エラーにする。
		buf[GET_VAL_AKEY_LIST_RSP_ADDITIONALSTATUS] = 0x00;	//照合エラーにする。
		return false;
	}else{
		//通信エラー
		CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse NG\n");
		CIPPORT_DEBUG_DUMP( (char*)pbuf, 6 );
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
bool  CCIPGetVariableAccessKeyListResponse::SetTagCmpData( int nHostNo, bool bCmpFlag )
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
	CIP_DEBUG_PRINT("AddTagCmpNum %d\n", m_nTagCmpNum );
	tagList.AddTagCmpNum( nHostNo, m_nTagCmpNum );

	return true;
}

/**
	@brief タグ解決のレスポンスデータの解析
	@param nHostNo [in] ホスト番号
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:NG
*/
bool  CCIPGetVariableAccessKeyListResponse::TagCheck( int nHostNo, const BYTE* resBuf )
{
	DWORD TagRevL = 0;
	DWORD TagRevH = 0;	
	
	//タグDBのRevision管理
	tagList.GetTagListRevision( nHostNo, m_TagRevH, m_TagRevL );

	memcpy( &TagRevL, &resBuf[GET_VAL_AKEY_LIST_RSP_TAGREVL_OFFSET], sizeof( DWORD) );
	memcpy( &TagRevH, &resBuf[GET_VAL_AKEY_LIST_RSP_TAGREVH_OFFSET], sizeof( DWORD) );
	WORD wTagSize = getWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_TAGNUM_OFFSET] );
	CIP_DEBUG_PRINT("TagRevL %08x\n", TagRevL );
	CIP_DEBUG_PRINT("TagRevH %08x\n", TagRevH );
	CIP_DEBUG_PRINT("nTagSize %d\n", wTagSize );

	bool bCmpFlag = true;
   	for( WORD i = 0; i < wTagSize; i++ ){
   		bool bRef;
		bRef = CheckAddress( nHostNo, i, &resBuf[GET_VAL_AKEY_LIST_RSP_ADRESSINFO_OFFSET + i*GET_VAL_AKEY_LIST_RSP_ADRESSINFO_SIZE] );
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
int CCIPGetVariableAccessKeyListResponse::IsTagComp( int nHostNo, DWORD dwKey, int Target_nDataType, int Target_nDataTypeArray, DWORD Target_nSize, DWORD Target_nArrayElementNum )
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

	//NEXのString型の確認（CJ2とサイズの仕様が異なる）
	if( NS_nDataType == CIP_DATATYPECODE_STRING ){
		return IsNEXStringTag( NS_nDataTypeArray, Target_nDataType, Target_nSize );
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
bool  CCIPGetVariableAccessKeyListResponse::CheckAddress( int nHostNo, WORD i, const BYTE* resBuf )
{
	const BYTE* keyData = tagKeyData->getBuffer();
	if( keyData == NULL ){
		return false;
	}

	DWORD tagListNo = getDWORD_BYTE_HLToValue( &keyData[i*GET_VAL_AKEY_LIST_RSP_KEY_SIZE] );	//Key
	DWORD	dwKey = 0;
	tagList.GetPosToKey( nHostNo, tagListNo, dwKey );

	BYTE	bDataType 			= resBuf[GET_VAL_AKEY_LIST_RSP_DATATYPE_OFFSET];
	BYTE	bDataTypeArray 		= resBuf[GET_VAL_AKEY_LIST_RSP_DATATYPE_ARRAY_OFFSET];
	DWORD	dwSize 				= getDWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_SIZE_OFFSET] );
	DWORD	dwArraySize 		= getDWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_ARRAY_SIZE_OFFSET] );

	CIP_DEBUG_PRINT("bDataType %x\n", bDataType );
	CIP_DEBUG_PRINT("bDataTypeArray %x\n", bDataTypeArray );
	CIP_DEBUG_PRINT("dwSize %d\n", dwSize );
	CIP_DEBUG_PRINT("dwArraySize %d\n", dwArraySize );

#if 0	//デバッグ用
	BYTE	bSpecifiedMethod	= resBuf[GET_VAL_AKEY_LIST_RSP_SPECIFIED_METHOD_OFFSET];
	CIP_DEBUG_PRINT("bSpecifiedMethod %x\n", bSpecifiedMethod );
	BYTE	bAreaType 		= resBuf[GET_VAL_AKEY_LIST_RSP_AREATYPE_OFFSET];
	CIP_DEBUG_PRINT("bAreaType %02x\n", bAreaType );
	DWORD	dwAdressValue 	= getDWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_ADRESSVALUE_OFFSET] );
	CIP_DEBUG_PRINT("dwAdressValue %04x\n", dwAdressValue );
	DWORD	dwBitOffset 		= getDWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_BIT_OFFSET] );
	CIP_DEBUG_PRINT("dwBitOffset %d\n", dwBitOffset );
#endif

	//照合OK
	int nErrorCode = IsTagComp( nHostNo, dwKey, (int)bDataType, (int)bDataTypeArray, dwSize, dwArraySize );
	if( nErrorCode == 0 ){
		//照合一致
		tagList.WriteAccessKey( nHostNo, dwKey, &resBuf[GET_VAL_AKEY_LIST_RSP_SPECIFIED_METHOD_OFFSET] );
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
	@brief IOMエリアのタグなしエラーの判定とタグ再照合処理
	@param nHostNo [in] ホスト番号
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:IOMエリアでない
*/
bool  CCIPGetVariableAccessKeyListResponse::isIOMTagCheck( int nHostNo, const BYTE* resBuf, int nErrorTagCount )
{
	const BYTE* keyData = tagKeyData->getBuffer();
	DWORD tagListNo = getDWORD_BYTE_HLToValue( &keyData[0] );
	DWORD	dwKey = 0;
	tagList.GetPosToKey( nHostNo, tagListNo, dwKey );
	CIP_DEBUG_PRINT("tagListNo %d nErrorTagCount %d\n" ,tagListNo ,nErrorTagCount );
	
	if( dwKey == ( 0xFFFF0000 + ((nHostNo - 1) * 0x00000080) ) ){//IOMエリアのタグ解決コマンド(dwKeyがCIOのVM値)
		CIP_DEBUG_PRINT("IOM hostNo %d, errorKey %d, tagListNo %d\n", nHostNo, dwKey, tagListNo );
		for(int i=0; i<nErrorTagCount; i++){
			int errorNo = (int)getWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_ERRORNUM_OFFSET+GET_VAL_AKEY_LIST_RSP_ERRORNO_SIZE*i] ) - 1;
			DWORD errorTagListNo = getDWORD_BYTE_HLToValue( &keyData[errorNo*GET_VAL_AKEY_LIST_RSP_KEY_SIZE] );
			CIP_DEBUG_PRINT("errorNo %d errorTagListNo %d\n", errorNo ,errorTagListNo );
			DWORD	errorKey = 0;
			tagList.GetPosToKey( nHostNo, errorTagListNo, errorKey );
			tagList.WriteAccessKey( nHostNo, errorKey, PARAMETER_ERROR_ACCESSKEY );//モニタリクエストがエラーになるアクセスキーをセット
		}
		return true;
	}else{
		return false;//IOMエリアのタグ解決でない
	}
}
	

/**
	@brief エラーログの書込み
	@param nHostNo [in] ホスト番号
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:NG
*/
void  CCIPGetVariableAccessKeyListResponse::NoTagCheck( int nHostNo, const BYTE* resBuf, bool& bCmpFlag )
{
	int nErrorTagSize = (int)getWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_ERRORNO_OFFSET] );
	bCmpFlag = false;
	
	if(isIOMTagCheck( nHostNo, resBuf, nErrorTagSize)){//IOMエリアのタグ照合でのエラーなら再照合する
		//IOMエリアのタグ再照合フラグを立てる
		tagList.SetIOMTagCmpErrFlag( nHostNo, true );
		bCmpFlag = true;//タグ照合エラー表示はしない
		return;
	}
	int nErrorTagLogNum = 0;
	tagList.GetErrorTagNum( nHostNo, nErrorTagLogNum );	//すでにエラー登録されているタグ数。
	tagList.AddErrorTagNum( nHostNo, nErrorTagSize);	//エラー登録として追加するタグ数。
	if( nErrorTagLogNum > ERRROTAGCOMP_LOGSIZE ){
		//ログの保存タグ数を制限するため
		return;
	}

	WriteNoTagErrorLog( nHostNo, nErrorTagSize, &resBuf[GET_VAL_AKEY_LIST_RSP_ERRORNUM_OFFSET] );
}

/**
	@brief エラーログの書込み(相手ホストにタグが存在しない場合)
	@param nHostNo [in] ホスト番号
	@param nErrorTagNum [in] エラー数
	@param resBuf [in] レスポンスデータ
	@return true/false true:OK false:NG
*/
void  CCIPGetVariableAccessKeyListResponse::WriteNoTagErrorLog( int nHostNo, int nErrorTagNum, const BYTE* resBuf )
{
	CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse::WriteErrorLog %d\n", nErrorTagNum );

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
		int errorNo = (int)getWORD_BYTE_LHToValue( &resBuf[GET_VAL_AKEY_LIST_RSP_ERRORNO_SIZE*i] ) - 1;
		DWORD tagListNo = getDWORD_BYTE_HLToValue( &keyData[errorNo*GET_VAL_AKEY_LIST_RSP_KEY_SIZE] );	//Key
		tagList.GetPosToKey( nHostNo, tagListNo, errorKey );
		CIP_DEBUG_PRINT("errorNo %d, tagListNo %d, errorKey %d\n", errorNo, tagListNo, errorKey );
		fprintf( fp, "%d,%d,%d,%d,%d\n", nHostNo, errorKey, NO_TAG, IGNORE_TAG, IGNORE_TAG );
	}
	fclose(fp);

	CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse::WriteErrorLog Save OK\n" );
}


/**
	@brief エラーログの書込み
	@param nHostNo [in] ホスト番号
	@param errorKey [in] 存在しないタグ変数番号
	@param nErrorCode [in] エラーコード
	@return true/false true:OK false:NG
*/
void  CCIPGetVariableAccessKeyListResponse::WriteErrorLog( int nHostNo, DWORD errorKey, int nErrorCode )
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
void  CCIPGetVariableAccessKeyListResponse::WriteCommErrorLog( int nHostNo, const BYTE* buf, int bufSize )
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

	CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse::WriteCommErrorLog#1 %02x %02x %02x %02x %02x %02x\n", temBuf[0], temBuf[1], temBuf[2], temBuf[3], temBuf[4], temBuf[5] );
	if( !memcmp(&temBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE2, sizeof(CIP_LOCALTIMEOUT_RESPCODE2) )
	 || !memcmp(&temBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE3, sizeof(CIP_LOCALTIMEOUT_RESPCODE3) ) ){
		//CIPCoreが返したエラーコードをタイムアウトエラーに変換する。
		temBuf[2] = 0x01;
		temBuf[3] = 0x01;
		temBuf[4] = 0x03;
		temBuf[5] = 0x02;
		CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListResponse::WriteCommErrorLog#2 %02x %02x %02x %02x %02x %02x\n", temBuf[0], temBuf[1], temBuf[2], temBuf[3], temBuf[4], temBuf[5] );
	 }
	
	unsigned long nGeneralCode = (unsigned long)temBuf[2];
	
	//nAdditionalCode は、 LHの順になっているので、RUNで表示するとき用に HLに入れ替え処理を行う。
	unsigned long nAdditionalCode = ((unsigned long) temBuf[3] << 16 ) | ( (unsigned long)temBuf[5] << 8 ) | (unsigned long)temBuf[4];
	fprintf( fp, "%d,%d,%d,%d,%d\n", nHostNo, IGNORE_TAG, TAG_COMM_ERROR, nGeneralCode, nAdditionalCode );
	fclose(fp);
}
