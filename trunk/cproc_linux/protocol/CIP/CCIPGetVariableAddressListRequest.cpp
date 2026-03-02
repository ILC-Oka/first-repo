/** @file
	@brief プロトコルレイヤ・CCIPGetVariableAddressList送信要求コマンドクラス・実装部
*/

#include "CprocCommonInclude.h"

#include "ccipcommon.h"
#include "CCIPGetVariableAddressListRequest.h"
#include "CCIPGetVariableAddressListResponse.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"

/** 
	@brief コンストラクタ
*/
CCIPGetVariableAddressListRequest::CCIPGetVariableAddressListRequest()
	: CCIPRequest(CIP_ADDRESS_OFFSET), responseSize(RECEIVE_BUF_SIZE)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCIPGetVariableAddressListRequest::CCIPGetVariableAddressListRequest(CNSPort *_port)
	: CCIPRequest(CIP_ADDRESS_OFFSET, _port), responseSize(RECEIVE_BUF_SIZE) 
{
	nowCmdData.clear();
	reserveKeyData.clear();
	reserveKeyPos.clear();
	CCIPRequest::clear();
}

/** 
	@brief コマンドクリア
*/
void CCIPGetVariableAddressListRequest::clear()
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
bool CCIPGetVariableAddressListRequest::makeCmd( int nFrameMaxSize, int nFrameMaxNum )
{
	if( nFrameMaxSize <= 0 ){
		return true;
	}
	CIP_DEBUG_PRINT("CCIPGetVariableAddressListRequest::makeCmd (%d)\n", nFrameMaxSize );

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
	tagList.GetTagNum( nHostNo, nTagNum );	// タグテーブル読み込む関数
	tagList.ResetErrorTagNum( nHostNo );//タグ照合エラー件数をリセット
	for( dwKey = 0; dwKey < nTagNum; dwKey++ ){
		int    	nDataType = 0;
		int    	type = 0;
		DWORD	dwArrayElementNum = 0;
		if( dwKey == 0 ){
			pTag = tagList.GetFirstTag( nHostNo, nDataType, dwArrayElementNum, type );	// タグテーブル読み込む関数
		}else{
			pTag = tagList.GetNextTag( nDataType, dwArrayElementNum, type );	// タグテーブル読み込む関数
		}
		
		CIP_DEBUG_PRINT("CCIPGetVariableAddressListRequest::makeCmd tag(%s) type(%d)\n", pTag, type );
		if( type != 0 ){ 
  			CIP_DEBUG_PRINT("CCIPGetVariableAddressListRequest::makeCmd not tag(%s) type(%d)\n", pTag, type );
			continue;
		}

		//タグ番号を保存する。要求を保存する
		memcpy( tagNo, &dwKey, sizeof(DWORD) );
		reserveKeyData.append( tagNo, sizeof(DWORD) );

		SetVariableName( pTag, dwVariableSize, variableNames, dwTotalVariableSize );
		if( dwTotalVariableSize < nFrameMaxSize  &&  nFrameCnt < nFrameMaxNum ){
			wVariableCount++;
			nFrameCnt++;
			continue;
		}

		//--------------------------------------------------
		//サイズが超えたときの対応
		dwTotalVariableSize -= dwVariableSize;

		//CIPメッセージを登録する。
		add( GETVARIABLEADDRESSLIST_HEAD, sizeof(GETVARIABLEADDRESSLIST_HEAD));
		getWORD_ValueToBYTE_LH( wVariableCount, numBuf );
		set( numBuf, sizeof(numBuf) );
		set( variableNames, dwTotalVariableSize );

		reserveKeyPos.append( (DWORD)dwKey );//WORD単位で

		nFrameCnt = 1;
		wVariableCount = 1;
		dwTotalVariableSize = 0;
		SetVariableName( pTag, dwVariableSize, variableNames, dwTotalVariableSize );
	}

	add( GETVARIABLEADDRESSLIST_HEAD, sizeof(GETVARIABLEADDRESSLIST_HEAD) );
   	getWORD_ValueToBYTE_LH( wVariableCount, numBuf );
	set( numBuf, sizeof(numBuf) );
	set( variableNames, dwTotalVariableSize );

	reserveKeyPos.append( (DWORD)dwKey );//WORD単位で

	return true;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群      (使用しない)
	@param nomalInf [in] 優先処理対象以外のアドレス群    (使用しない)
	@param dwordInf [in]                                 (使用しない)
	@return 成功／失敗
*/
bool CCIPGetVariableAddressListRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	int nFrameSize = getCIPFrameDataAreaSize();
	if( nFrameSize <= 0 ) return false;	

	//送信可能なタグ数の計算
	int maxFlameNum = ( nFrameSize - GET_VAL_ADD_LIST_RSP_HEAD ) / GET_VAL_ADD_LIST_RSP_ADRESSINFO_SIZE;
	
	return makeCmd( nFrameSize, maxFlameNum );
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CCIPGetVariableAddressListRequest::call()
{
	BYTE buf[RECEIVE_BUF_SIZE]; ///< レスポンスバッファ
	int recSize;
	int nTagCmpNum = 0;

	memset(static_cast<void*>(buf), 0, sizeof(buf));
	if(false != call( nTagCmpNum, buf, responseSize, &recSize )){
		//取得データをセットする
		CCIPGetVariableAddressListResponse resObj(type, getProcessID(), getCommandID(), nTagCmpNum, &nowCmdData );
		return  CCIPRequest::setRespData(&resObj, buf, recSize );
	}
	return false;
}

/**
	@brief CCIPGetVariableAddressListRequestコマンド送受信実行
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@retval true 送受信をした
	@retval false 送受信中断
*/
bool CCIPGetVariableAddressListRequest::call( int &nTagCmpNum, BYTE *recBuf, size_t recBufSize, int *recSize )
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

int CCIPGetVariableAddressListRequest::GetTagCmpInfo( int nCmdNo, int &nStartNo, int &nTagCmpNum )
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
 
bool CCIPGetVariableAddressListRequest::SetVariableName( const char* pTagName, DWORD &dwVarSize, const BYTE* pVarsData, DWORD &dwVarsSize )
{
	if( pTagName == NULL || pVarsData == NULL || dwVarsSize < 0 ){
		return false;
	}

	dwVarSize = 0;

	BYTE	*writeData,*reserve_writeData;
	reserve_writeData = (BYTE*)pVarsData + dwVarsSize;//全体の変数長は先頭部分に格納する
	writeData = (reserve_writeData + 2);//全体の変数長は最後に計算・格納するため2バイトずらす
	
	int nTagNameSize = strlen( pTagName );				//NULL文字を含めない
	if( nTagNameSize == 0 ){
		return false;
	}
	CIPPORT_DEBUG_DUMP( (char*)pTagName, nTagNameSize );
	
	/*Segment Type*/
	*writeData++ = 0x91;			/* ANSI Extended Symbol Segment(0x91)	*/
	/*Lengthは後の処理で格納*/
	writeData++;

	BYTE	tempBuf[8] = {0};//配列の要素番号格納用
	int		tempBufCount = 0;
	int		tagNameCounter = 0;
	BYTE*	lengthPlaceIndex = ( reserve_writeData + 3 );//先頭からVariable Length + (0x91)分ずらす
	bool	ArrayF = false;
	int		total_cnt = 1;//全体 Variable Length
	int		array_cnt = 0;//Logical Segmentの文字数カウント

	for(int i=0; i<nTagNameSize; i++)
	{
		// 特別な文字（タグ名の区切りかどうか）を確認します。
		if(STRUCTURE_DOT == pTagName[i])
		{	// 文字がdotだった場合
			// ここまでのタグ名の文字数を送信用バッファのlengthPlaceIndexの位置にセットします。
			*lengthPlaceIndex = tagNameCounter;
			// タグ名の長さが奇数かどうか判断します。
			CIP_DEBUG_PRINT("Dot tagNameCounter=%d total_cnt=%d\n",tagNameCounter,total_cnt);
			CIPPORT_DEBUG_DUMP( (char*)pTagName, i );
			if( (tagNameCounter & 1) && (0 == array_cnt))//配列の場合はpaddingセット済みのため実行しない
			{	// 奇数の場合
				// padding分のデータを送信用バッファにセットします。
				*writeData++ = 0x00;		/* Pad */
				lengthPlaceIndex++;
				total_cnt++;
			}
			else{	// 偶数の場合 何もしません。
			}
			
			// 次のタグ名用に0x91を送信用バッファにセットします。
			*writeData++ = 0x91;		/* ANSI Extended Symbol Segment(0x91)	*/
			// lengthPlaceIndexを次のタグ名用にずらします。
			lengthPlaceIndex = writeData;
			writeData++;/*Lengthは後の処理で格納*/
			total_cnt += 2;
			// タグ名、Logical Segment分のカウンタをリセットします。
			tagNameCounter = 0;
			array_cnt = 0;
		}
		else if((i+1) == nTagNameSize)
		{	// 次の文字がなかった場合（今回の文字が最終文字の場合）
			//送信用バッファにタグ名の最終文字をコピーします。
			*writeData++ = pTagName[i];
			tagNameCounter++;
			// ここまでのタグ名の文字数を送信用バッファのlengthPlaceIndexの位置にセットします。
			*lengthPlaceIndex = tagNameCounter;
			total_cnt += 2;//Length と 最終文字分
			CIP_DEBUG_PRINT("End tagNameCounter=%d total_cnt=%d\n",tagNameCounter,total_cnt);
			// タグ名の長さが奇数かどうか判断します。
			if(tagNameCounter & 1)
			{	// 奇数の場合
				// padding分のデータを送信用バッファにセットします。
				*writeData++ = 0x00;		/* Pad */
				total_cnt++;
			}
			else{	// 偶数の場合 何もしません。
			}
		}
		else
		{	// それ以外の普通の文字の場合（タグ名が今回の文字で終了しない場合）
			// 文字が配列に関する文字か、確認します。
			if(L_BRACKET == pTagName[i])
			{	// 文字が'['だった場合
				ArrayF = true;// Flag set タグ名のコピーを中止し、配列要素数の格納処理をする
				CIP_DEBUG_PRINT("L_BRACKET i=%d total_cnt=%d\n",i,total_cnt);
			}
			else if(R_BRACKET == pTagName[i])
			{	// 文字が']'だった場合
				ArrayF = false;// Flag clear
				if( (tagNameCounter & 1) && (0 == array_cnt) )
				{	// 奇数の場合
					// padding分のデータを送信用バッファにセットします。
					*writeData++ = 0x00;		/* Pad */
					total_cnt++;
					array_cnt++;
				}
				else{	// 偶数の場合 何もしません。
				}
				int memListNo = atoi( (char*)tempBuf );// tempBufの中身を数値に変換します。
				CIP_DEBUG_PRINT("R_BRACKET i=%d total_cnt=%d memListNo=%d\n",i,total_cnt,memListNo);
				CIPPORT_DEBUG_DUMP( (char*)tempBuf, tempBufCount );
				// 変換した数値を送信用バッファにコピーします。
				*writeData++ = 0x29;//Logical Segment 
				*writeData++ = 0x00;//Pad
				getWORD_ValueToBYTE_LH( memListNo, writeData );//配列インデックス(0～65535)
				writeData+=2;//配列インデックス分
				total_cnt+=4;//Logical Segment 4バイト分
				array_cnt+=4;//Logical Segment 4バイト分
				memset( tempBuf, 0x00, sizeof(tempBuf) );//バッファのクリア
				tempBufCount=0;
			}
			else
			{
				// 配列Flagがtrueかどうか確認します。
				if(ArrayF == true)
				{	// Flag true
					//配列の要素番号が5ケタ以上あるならエラーにする。
					if(tempBufCount > 5){
						return false;
					}
					// 一旦、テンポラリバッファに配列の添え字を保存します。
					tempBuf[tempBufCount] = pTagName[i];
					tempBufCount++;
				}
				else
				{	// Flag false
					// 通常のデータなので、送信用バッファにタグ名をコピーします。
					*writeData++ = pTagName[i];
					tagNameCounter++;
					total_cnt++;
				}
			}
		}
	}

	getWORD_ValueToBYTE_LH( total_cnt, reserve_writeData );
	dwVarSize = ( writeData - pVarsData ) - dwVarsSize;
	dwVarsSize = ( writeData - pVarsData );
 
	CIPPORT_DEBUG_DUMP( (char*)reserve_writeData, dwVarSize );
	return true;
}
