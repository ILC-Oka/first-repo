/** @file
	@brief プロトコルレイヤ・CCIPGetVariableAccessKeysList送信要求コマンドクラス・実装部
*/

#include "ccipcommon.h"
#include "CCIPGetVariableAccessKeyListRequest.h"
#include "CCIPGetVariableAccessKeyListResponse.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"


/** 
	@brief コンストラクタ
*/
CCIPGetVariableAccessKeyListRequest::CCIPGetVariableAccessKeyListRequest()
	: CCIPRequest(CIP_ADDRESS_OFFSET), responseSize(RECEIVE_BUF_SIZE)
{
	cVarString = VARIABLE_PREFIX_VAR;
	cIomString = VARIABLE_PREFIX_IOM;
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCIPGetVariableAccessKeyListRequest::CCIPGetVariableAccessKeyListRequest(CNSPort *_port)
	: CCIPRequest(CIP_ADDRESS_OFFSET, _port), responseSize(RECEIVE_BUF_SIZE) 
{
	cVarString = VARIABLE_PREFIX_VAR;
	cIomString = VARIABLE_PREFIX_IOM;
	nowCmdData.clear();
	reserveKeyData.clear();
	reserveKeyPos.clear();
	CCIPRequest::clear();
}


/** 
	CJ互換エリアのアドレス解決時、エリアを判別しTIM,CNT,TU,CUをスキップする
	NSV8.50では対応しない
*/
bool IsTIM_CNT_Area( const char* pTagName )
{
	if(memcmp( "IOM://T0", pTagName, 8 ) == 0 
		|| memcmp( "IOM://C0", pTagName, 8 ) == 0
		|| memcmp( "IOM://TU0", pTagName, 8 ) == 0
		|| memcmp( "IOM://CU0", pTagName, 8 ) == 0 ){
		
		return true;
	}
	return false;
}

/** 
	@brief コマンドクリア
*/
void CCIPGetVariableAccessKeyListRequest::clear()
{
	//コマンドデータをクリアする
	CCIPRequest::clear();
}

/**
	@brief 1コマンド作成
	@param nFrameMaxSize [in] 送信可能メッセージサイズ
	@param nFrameMaxNum [in] 送信可能タグ数	
	@return true/false
*/
bool CCIPGetVariableAccessKeyListRequest::makeCmd( int nFrameMaxSize, int nFrameMaxNum )
{
	if( nFrameMaxSize <= 0 ){
		return true;
	}
	CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListRequest::makeCmd (%d)\n", nFrameMaxSize );

	BYTE	variableNames[3000];//通信の最大メッセージ長+255(タグの最大長)は最低でも必要となる。
	BYTE 	numBuf[2] = {0};
	BYTE	tagNo[4] = {0};
	DWORD	dwVariableSize = 0;
	DWORD	dwTotalVariableSize = 0;
	WORD	wVariableCount = 0;
	DWORD		dwKey;
	const char	*pTag;

	/// 新しくコマンドを作成するので、これまでためてきたデータは全てクリアします。
	reserveKeyPos.clear();
	reserveKeyData.clear();

	reserveKeyPos.append( (DWORD)0 );//WORD単位で

	int nHostNo = getHostInfo().getHostNo();
	int	nTagNum = 0;
	int nFrameCnt = 0;
	int skipNum = 0;
	tagList.GetTagNum( nHostNo, nTagNum );	// タグテーブル読み込む関数
	tagList.ResetErrorTagNum( nHostNo );	//タグ照合エラー件数をリセット
	BOOL IOM_CommandDivision = false;	//IOMエリアのタグ解決コマンド分割実行済みフラグ
	for( dwKey = 0; dwKey < nTagNum; dwKey++ ){
		int    	nDataType = 0;
		int    	type = 0;
		DWORD	dwArrayElementNum = 0;
		if( dwKey == 0 ){
			pTag = tagList.GetFirstTag( nHostNo, nDataType, dwArrayElementNum, type );	// タグテーブル読み込む関数
			if( memcmp( cIomString, pTag, BINDING_VAR_STRING_SIZE ) == 0 ){	//登録タグがIOMエリアのみ
				IOM_CommandDivision = true;	//IOMエリアのタグ解決コマンド分割実行済みにする
			}
		}else{
			pTag = tagList.GetNextTag( nDataType, dwArrayElementNum, type );	// タグテーブル読み込む関数
		}
		
		CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListRequest::makeCmd tag(%s) type(%d)\n", pTag, type );
		if( type != 0 ){ 
  			CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListRequest::makeCmd not tag(%s) type(%d)\n", pTag, type );
			//タグ解決を2周実行する場合、IOMエリア以外にエラーがなかった場合は既にアドレスがセットされている
			IOM_CommandDivision = true;	//IOMエリアのタグ解決コマンド分割実行済みにする
			skipNum++;
			continue;
		}

		/* TIM,CNT,TU,CUのアドレス解決はスキップする */
		if( IsTIM_CNT_Area( pTag ) == true ){
			skipNum++;
			continue;
		}
		
		//タグ番号を保存する。要求を保存する
		memcpy( tagNo, &dwKey, sizeof(DWORD) );
		reserveKeyData.append( tagNo, sizeof(DWORD) );
		
		//IOMエリアのタグ解決の場合、コマンドを分割する
		if( ( IOM_CommandDivision == false ) && ( memcmp( cIomString, pTag, BINDING_VAR_STRING_SIZE ) == 0 )){
			nFrameCnt = nFrameMaxNum;//フレーム数をMAX値にしてコマンド分割させる
			IOM_CommandDivision = true;//IOMエリアのタグ解決コマンド分割実行済みにする
		}
		
		SetVariableName( pTag, dwVariableSize, variableNames, dwTotalVariableSize );//タグ名のセット
		if( dwTotalVariableSize < nFrameMaxSize  &&  nFrameCnt < nFrameMaxNum ){//作成したコマンドのフレームサイズ確認
			wVariableCount++;
			nFrameCnt++;
			continue;
		}

		//--------------------------------------------------
		//サイズが超えたときの対応
		CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListRequest::DivCmd (%d)\n", nFrameCnt );
		dwTotalVariableSize -= dwVariableSize;

		//CIPメッセージを登録する。
		add( GETVARIABLEACCESSKEYLIST_HEAD, sizeof(GETVARIABLEACCESSKEYLIST_HEAD));
		getWORD_ValueToBYTE_LH( wVariableCount, numBuf );
		set( numBuf, sizeof(numBuf) );
		set( variableNames, dwTotalVariableSize );

		reserveKeyPos.append( (DWORD)(dwKey-skipNum) );//WORD単位で

		nFrameCnt = 1;
		wVariableCount = 1;
		dwTotalVariableSize = 0;
		SetVariableName( pTag, dwVariableSize, variableNames, dwTotalVariableSize );
	}
	
	if(skipNum >= nTagNum){		//IOMエリアがホストに存在しない場合は、タグ解決2周目でskipNumがタグ総数（nTagNum）と等しくなる
		tagList.AddTagCmpNum( nHostNo, nTagNum );	//すべてのタグ照合が完了したとみなす
		return true;	//コマンドをセットしない
	}
	
	//CIPメッセージを登録する。
	add( GETVARIABLEACCESSKEYLIST_HEAD, sizeof(GETVARIABLEACCESSKEYLIST_HEAD) );
   	getWORD_ValueToBYTE_LH( wVariableCount, numBuf );
	set( numBuf, sizeof(numBuf) );
	set( variableNames, dwTotalVariableSize );

	reserveKeyPos.append( (DWORD)(dwKey-skipNum) );//WORD単位で
	
	tagList.AddTagCmpNum( nHostNo, skipNum );	//スキップした個数分だけタグ解決済み数を増分しておく

	return true;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群      (使用しない)
	@param nomalInf [in] 優先処理対象以外のアドレス群    (使用しない)
	@param dwordInf [in]                                 (使用しない)
	@return 成功／失敗
*/
bool CCIPGetVariableAccessKeyListRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	int nFrameSize = getCIPFrameDataAreaSize();
	if( nFrameSize <= 0 ) return false;	

	//送信可能なタグ数の計算
	int maxFlameNum = ( nFrameSize - GET_VAL_AKEY_LIST_RSP_HEAD ) / GET_VAL_AKEY_LIST_RSP_ADRESSINFO_SIZE;
	
	return makeCmd( nFrameSize, maxFlameNum );
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CCIPGetVariableAccessKeyListRequest::call()
{
	BYTE buf[RECEIVE_BUF_SIZE]; ///< レスポンスバッファ
	int recSize;
	int nTagCmpNum = 0;

	memset(static_cast<void*>(buf), 0, sizeof(buf));
	if(false != call( nTagCmpNum, buf, responseSize, &recSize )){
		//取得データをセットする
		CCIPGetVariableAccessKeyListResponse resObj(type, getProcessID(), getCommandID(), nTagCmpNum, &nowCmdData );
		return  CCIPRequest::setRespData(&resObj, buf, recSize );
	}
	return false;
}

/**
	@brief CCIPGetVariableAccessKeyListRequestコマンド送受信実行
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@retval true 送受信をした
	@retval false 送受信中断
*/
bool CCIPGetVariableAccessKeyListRequest::call( int &nTagCmpNum, BYTE *recBuf, size_t recBufSize, int *recSize )
{
	if (canRun() == false){
		recSize = 0;
		return false;
	}

	int size;
	const BYTE* buf = getNext(&size);
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}

	const BYTE* baseCmdData = reserveKeyData.getBuffer();

	int nCmdNo = getCmdNo();
	int nStartNo = 0;
	GetTagCmpInfo( nCmdNo, nStartNo, nTagCmpNum );
	
	nowCmdData.clear();
	nowCmdData.append( baseCmdData + nStartNo*sizeof(DWORD), nTagCmpNum* sizeof(DWORD) );
	*recSize = sendCommandBuf( buf, size, recBuf, recBufSize);
	
	return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
}

int CCIPGetVariableAccessKeyListRequest::GetTagCmpInfo( int nCmdNo, int &nStartNo, int &nTagCmpNum )
{
	const BYTE* lengthBuf = reserveKeyPos.getBuffer();
	if( lengthBuf == NULL ){
		return false;
	}

	nStartNo = getDWORD_BYTE_HLToValue( &lengthBuf[nCmdNo * sizeof(DWORD)] );
	int nEndNo = getDWORD_BYTE_HLToValue( &lengthBuf[(nCmdNo +1) * sizeof(DWORD)] );
	nTagCmpNum = nEndNo - nStartNo;

	CIP_DEBUG_PRINT("GetTagCmpInfo %d %d size(%d)\n", nStartNo, nEndNo, nTagCmpNum );

	return true;
}
 
bool CCIPGetVariableAccessKeyListRequest::SetVariableName( const char* pTagName, DWORD &dwVarSize, const BYTE* pVarsData, DWORD &dwVarsSize )
{
	if( pTagName == NULL || pVarsData == NULL || dwVarsSize < 0 ){
		return false;
	}

	dwVarSize = 0;

	BYTE	*writeData;
	BYTE 	numBuf[2] = {0};
	writeData = (BYTE*)pVarsData + dwVarsSize;
	
	int nTagNameSize = strlen( pTagName );				//NULL文字を含めない
	if( nTagNameSize == 0 ){
		return false;
	}
	
	char temp_TagName[MAX_TAG_STRING_SIZE];	//加工後のタグ名
	
	CIP_DEBUG_PRINT("CCIPGetVariableAccessKeyListRequest::SetVariableName (%s)\n", pTagName );
	
	if( memcmp( cIomString, pTagName, BINDING_VAR_STRING_SIZE ) != 0 ){		//CJ互換エリアではない場合
		strncpy( temp_TagName, cVarString, BINDING_VAR_STRING_SIZE );/* "VAR://" をコピー */
		strncpy( &temp_TagName[BINDING_VAR_STRING_SIZE], pTagName, nTagNameSize );/* "VAR://" 以降にタグ名をコピー */
		nTagNameSize += BINDING_VAR_STRING_SIZE;	// "VAR://"の長さを増分
	}
	else{//CJ互換エリアの場合
		strncpy( (char*)temp_TagName, pTagName, nTagNameSize );/* タグ名をコピー */
	}
	
	/*Variable Length*/
	if( nTagNameSize % 2 == 0 ){
		getWORD_ValueToBYTE_LH( nTagNameSize+4, numBuf );	/* 4:(Segment Type)+(Padding)+(Length)(L)(H)*/
	}else{
		getWORD_ValueToBYTE_LH( nTagNameSize+4+1, numBuf );	/* 4:(Segment Type)+(Padding)+(Length)(L)(H) 1:Padding*/
	}
	*writeData++ = numBuf[0];			/*(L)*/
	*writeData++ = numBuf[1];			/*(H)*/

	/*Segment Type*/
	*writeData++ = 0x92;			/* ANSI Extended Symbol Segment(0x92)	*/
	*writeData++ = 0x00;			/* Pad */

	/*Length*/
	getWORD_ValueToBYTE_LH( nTagNameSize, numBuf );
	*writeData++ = numBuf[0];			/*(L)*/
	*writeData++ = numBuf[1];			/*(H)*/
	
	/* NULL文字前までコピー */
	strncpy( (char*)writeData, temp_TagName, nTagNameSize );
	writeData += nTagNameSize;
	
	/* ワードアライメントにする */
	if( nTagNameSize % 2 ){
		*writeData++ = 0x00;		/* Pad */
	}

	dwVarSize = ( writeData - pVarsData ) - dwVarsSize;
	dwVarsSize = ( writeData - pVarsData );
 
	return true;
}
