// @(h) OnEvent.cpp

#include "partscommoninclude.h"
#include "StrStruct.h"
#include "RCDLLH.h"
#include "PartsCommon.h"
#include "TagUtl.h"
#include "TagListCommon.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static BOOL EventParts(void*,int,void*,void*);

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
static	int	StringDispCheckTagSize( void* pHandle, void* addrStart, int& lLen, int nullAddSizeByte, int nUnicode, WORD* pTempWord );
static	int	StringDispCheckAdditionalNullNecessity(int nUnicode, int stringSizeByte, int nullAddSizeByte, int lLen, int tagByteSize, int tagType, WORD* pTempWord);
static	int	StringDispFillBufferBySpecifiedChar(char* szBuf, int startIndex, int endIndex, char specifiedChar);
static	int	StringDispFillBufferBySpecifiedUniChar(WCHAR* szBuf, int startIndex, int endIndex, WCHAR specifiedChar);
static	int	StringDispConvertStringToMultiByte(PRUNPARTSSTRUCT pMem, char* szBuf, int& nullAddSizeByte);
static	int	StringDispConvertStringToUTF16(PRUNPARTSSTRUCT pMem, int& nullAddSizeByte);
static	int	StringDispConvertStringToUTF8(void* pHandle, void* addressData, PRUNPARTSSTRUCT pMem, char* szBuf, int& nullAddSizeByte);
extern	int StringDispGetUTF8StringMonitorSize(void* pHandle, void* addrStart, int stringLength);
extern	int StringDispGetUTF16StringMonitorSize(void* pHandle, void* addrStart, int stringLength);
extern	int StringDispGetMultiByteStringMonitorSize(void* pHandle, void* addrStart, int stringLength);
//[NSV3 Porting]
extern COMMON_DATA *wincmn;

#ifdef _LINUX
BOOL STR_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 1;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
		case IPPI_EVENT_INPUT_END:
		case IPPI_EVENT_NEXTCELL:				// 表の次セル選択
		case IPPI_EVENT_CURSOR:					// 表の次セル選択
		case IPPI_EVENT_INPUT_CANCEL:
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			break;
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 文字列表示＆入力部品で必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*   NSV6:テンポラリ入力設定時はテンポラリ入力開始処理を実行する\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  0:イベント処理しない\n
*								  1:イベント処理する\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了\n
*								 -1:パスワードNG\n
*								 -2:書き込み確認で「いいえ」選択\n
*
* @return	BOOL : 常にTRUE
*
* @see	STR_IPPIOnEvent
* @todo 1. 2006.03.16 [NSV660] 不足文字分NULL埋め機能追加 \n
* @todo 2. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合ﾓﾆﾀの先頭は文字列長が入るため考慮する
* @todo 3. 2008.12.04 [NSV9.0]文字列入力改善
*/
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	long *lRet;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	int		nUnicode=PARTS_GET_CHARCODE_TYPE(pMem);	// ユニコード設定
#ifdef	NB_V1
	BOOL bChanged = TRUE;	/* 入力による変化フラグON */
#endif

	ASSERT(pResult != NULL);

	lRet = (long *)pResult;
	*lRet = 0;

	if ( wParam == IPPI_EVENT_MOUSE_OFF){
		return TRUE;						//	OFFイベントはなし
	}

	if( (wParam != IPPI_EVENT_INPUT_CANCEL) && (wParam != IPPI_EVENT_INPUT_END) ){	// 00.11.25 K.Konomi 途中で入力禁止になったとき
		if ( IPSSIsNumrDisp(&pMem->numrCtrlParts) == 0){
				return TRUE;									//	無効時
		}
			//  入力禁止中・非表示中は入力禁止, NSV5:制御フラグＢ接対応
		if ( IPSSIsCtrlFlag(&pMem->numrCtrlInput,pMem->nIndirectInput) == 0 ){
				return TRUE;									//	入力禁止中
		}
		if ( IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
				return TRUE;									//	非表示中
		}
	}

	//[NSV820] パスワードキーボード改善
	if ( IPSSPnlisUsingPWD_POP(pHandle) && ! IPSSPnlisPartsPWD_DLG(pHandle) ){
		return TRUE;
	}

	if(wParam == IPPI_EVENT_PRECHECK){
#ifdef _LINUX
		int rc = IPSSCheckTenkeyInput(pHandle);
		if(rc > 0){				// 00.11.4 K.Konomi 入力可能状態ではない or 2点押しされている
			return TRUE;
		}
		if(rc==0 && pMem->nValidStrings == 0 ){			// 00.10.16 K.Konomi まだデータが確定してない時は入力させない
			return TRUE;								// 00.11.4 K.Konomi Password,date,timeの時はいつでもOK
		}
#endif
		*lRet = 3;			// キー入力する
		return TRUE;
	}

	if(wParam == IPPI_EVENT_INPUT_CANCEL){
		pMem->nInputChanged = 1;
		if ( pMem->nFocus ){		//	nFocus: フォーカス移動時の処理 0:ｷｬﾝｾﾙ 1:確定 ←フラグ反転しているかも？
			return	TRUE;
		}

		// キャンセル時に確定させる
		wParam = IPPI_EVENT_INPUT_END;
	}

	_TCHAR szText[STRING_MAX_CHAR*UNIT_SIZE_OF_UTF8]={0};	// UTF8の場合、1文字3byteの場合があるため、単位を3とする。

	// 入力開始判断
	if ( wParam == IPPI_EVENT_MOUSE_ON
	||   wParam == IPPI_EVENT_HOT_KEY
	||   wParam == IPPI_EVENT_NEXTCELL
	||   wParam == IPPI_EVENT_CURSOR
	){
		RECT rectFrame;
		RECT rBounds;

		#ifdef _LINUX		// 00.10.2 K.Konomi パスワード入力後文字列入力初期値を記憶しておくため
		_TCHAR szwTextWork[STRING_MAX_CHAR+1];
		char szTextWork[(STRING_MAX_CHAR+1)*UNIT_SIZE_OF_UTF8];	//UTF8の場合、1文字3byteの場合があるので、単位を3とする。

		szwTextWork[0]=0;
		szTextWork[0]=0;
		#endif

		// パスワードダイアログ上の文字列表示部品の場合を除き、他ウィンドウで入力中は入力禁止
		if( IPSSisInputingOtherWin(pHandle) && ! IPSSPnlisPartsPWD_DLG(pHandle) ){
			return TRUE;	// 他ウィンドウで入力中は入力禁止
		}

		//	パスワード確認
		short nPassword = pMem->nPassword;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	有効なパスワードが設定されている
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
#ifdef _LINUX		// 00.10.2 K.Konomi パスワード入力後文字列入力初期値を記憶しておくため
			switch(nUnicode)
			{
				case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				case PARTS_CHARCODE_UTF8:		// UTF8
					// マルチバイトの場合も、UTF8の場合も、文字列の終わりまで0x00がくることは無いので、strlenでデータをコピー可能。
					strcpy(szTextWork,(char*)pMem->pszDisp);
					break;
				default:
				case PARTS_CHARCODE_UTF16:		// UTF16
					_tcscpy(szwTextWork,pMem->pszDisp);
					break;
			}
#endif
			int iRet = IPSSInputPassword(pHandle,	nPassword, &rBounds, &rectFrame);
			IPSSDrawNotInputArea(pHandle);
			if ( iRet != 1 ){
				*lRet = -1;
				return 0;						//	パスワード間違え
			}
		}

		// ユーザDLL
		if(pMem->szLibName[0]){
			int iRet = 1;
			IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
			switch(wParam){
			case IPPI_EVENT_MOUSE_ON:
				iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(LPTSTR)pMem->szLibName,0);
				break;
			case IPPI_EVENT_MOUSE_OFF:
				iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_OFF_EVENT,(LPTSTR)pMem->szLibName,0);
				break;
			case IPPI_EVENT_HOT_KEY:
				iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_KEY_EVENT,(LPTSTR)pMem->szLibName,0);
				break;
			}
			if(iRet != 1){
				return TRUE;
			}
		}

		// 入力開始前マクロ
		if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
			if(pMem->nMacroInput && pMem->dMacro[0][1].ulByteSize > 0){
				int iRet = IPSSCallMacroProgram(pHandle,&pMem->dMacro[0][1],0,0,IPSS_MACRO_BEFORE_INPUT,NULL);
				if(iRet != 0){
					return TRUE;
				}
			}
		}

		// [NSV830A] 入力方法制限(BCR/機能部品)
		// pMem->nLimitOtherInput の値
		// 0:	システム標準の入力パッド		⇒あとで「2:バーコードからの入力を禁止」に振替
		// 		ポップアップ画面を開いて入力	⇒あとで「2:バーコードからの入力を禁止」に振替
		// 		他の入力方法(V8.3未満)
		// 		他の入力方法(V8.3以降)：制限なし
		// 1:	他の入力方法(V8.3以降)：機能部品からの入力を禁止
		// 2:	他の入力方法(V8.3以降)：バーコードからの入力を禁止
		// 入力パッド使用時は、ここで一旦0をセットするが、入力パッド使用条件確定後に「2:バーコードからの入力を禁止」に振替
		IPSSSetLimitOtherInput( pHandle, pMem->nLimitOtherInput );

		// ポップアップメニュー
		if( (wParam == IPPI_EVENT_MOUSE_ON) && pMem->nPopup ){
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			rBounds.right = rBounds.right - (pMem->nFrameSize + (1 -pMem->nNoEdge)*2) + rectFrame.left;
			rBounds.left = rBounds.right - pMem->wPopupWidth;
			rBounds.top = rBounds.top + (pMem->nFrameSize + (1 - pMem->nNoEdge)*2) + rectFrame.top;
			rBounds.bottom = rBounds.bottom - (pMem->nFrameSize + (1 - pMem->nNoEdge)*2)+ rectFrame.top;

			LPCTSTR szItem[32];

			WORD wX, wY;
			int i;
			int nMenuCnt = pMem->pPopupNum[IPSSGetCurrentLanguage(pHandle)]; 
			int nMenuTop = 0;
			int nSelect = 0;
			int nCnt;

			for( i = 0; i < IPSSGetCurrentLanguage(pHandle); i++ ){
				nMenuTop += pMem->pPopupNum[i];
			}

			for(i=0,nCnt=0;i<nMenuCnt;i++){
				szItem[nCnt++]=(LPCTSTR)&pMem->pppmMenu[nMenuTop+i].szItem[0];
			}

			IPSSGetMousePosition(pHandle,&wX,&wY);
			if( wX >= rBounds.left && wX <= rBounds.right && wY  >= rBounds.top && wY <= rBounds.bottom ){
				/* V200-106 メニューアイテムが無ければ処理しない 2002.01.18 T.Shimizu */
				if ( nMenuCnt == 0 ){
					return TRUE;
				}
				IPSSGetMyRect( pHandle, &rBounds );
				IPSSGetMyFrame( pHandle, &rectFrame );
				nSelect = IPSSPopUpMenu(pHandle, nMenuCnt, 0, (LPCTSTR*)szItem, &rBounds, &rectFrame);
				if( nSelect < 0 ){
					return TRUE;
				}

				// ポップアップメニューの文字列はツールから来る文字列なので、UTF16固定。そのため、ここでは文字コード判断は必要なし。
				memcpy(pMem->pszInput, pMem->pppmMenu[nMenuTop+nSelect].szItem, pMem->nLen*sizeof(TCHAR));
				goto do_write;
			}
		}

		// 入力中文字列を準備
		//========================================================================================
		//  [NSV3 Porting] :String input display
		//========================================================================================
	// NSV3 Porting: string display input handling
#ifdef _LINUX
		_TCHAR temp_pszDisp[258*UNIT_SIZE_OF_UTF8]={0x00};
#endif
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
#ifdef _LINUX		// 00.10.2 K.Konomi パスワード入力後文字列入力初期値を記憶しておくため。
				if(szTextWork[0] && *((char*)pMem->pszDisp)==0){		// 00.10.2 K.Konomi まだデータが読み込まれてないのでセット
					strcpy((char*)pMem->pszDisp,szTextWork);
				}
#endif
//=====================================================================================
// [NSV3 Porting] <SWAP required for string display input handling (reading on focus)>
//=====================================================================================
#ifdef _LINUX
				if(!IPSSIsSystemMenu(pHandle,-1) ){				//Don't swap if in system menu
					for (int i=0; ; i+=2) {
						char temp = ((char *)pMem->pszDisp)[i];
						((char *)temp_pszDisp)[i] = ((char *)pMem->pszDisp)[i+1];
						((char *)temp_pszDisp)[i+1] = temp;
						if (temp == 0)
							break;
					}
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char *)temp_pszDisp, sizeof(BYTE)*pMem->nLen, szText, sizeof(szText) );
				}
				else
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char *)pMem->pszDisp, sizeof(BYTE)*pMem->nLen, szText, sizeof(szText) );
#else
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char *)pMem->pszDisp, sizeof(BYTE)*pMem->nLen, szText, sizeof(szText) );
#endif
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
#ifdef _LINUX		// 00.10.2 K.Konomi パスワード入力後文字列入力初期値を記憶しておくため
				if(szwTextWork[0] && *((WCHAR*)pMem->pszDisp)==0){		// 00.10.2 K.Konomi まだデータが読み込まれてないのでセット
					_tcscpy((WCHAR*)pMem->pszDisp,szwTextWork);
				}
#endif
				_tcscpy(szText,pMem->pszDisp);
				break;
			case PARTS_CHARCODE_UTF8:		// UTF8
#ifdef _LINUX		// 00.10.2 K.Konomi パスワード入力後文字列入力初期値を記憶しておくため。
				if(szTextWork[0] && *((char*)pMem->pszDisp)==0){		// 00.10.2 K.Konomi まだデータが読み込まれてないのでセット
					strcpy((char*)pMem->pszDisp,szTextWork);
				}
#endif
//=====================================================================================
// [NSV3 Porting] <SWAP required for string display input handling (reading on focus)>
//=====================================================================================
#ifdef _LINUX
				for (int i=0; ; i+=2) {
					char temp = ((char *)pMem->pszDisp)[i];
					((char *)temp_pszDisp)[i] = ((char *)pMem->pszDisp)[i+1];
					((char *)temp_pszDisp)[i+1] = temp;
					if (temp == 0)
						break;
				}
				MultiByteToWideChar( CP_UTF8, 0, (char *)temp_pszDisp, UNIT_SIZE_OF_UTF8*pMem->nLen, szText, sizeof(szText) );
#else
				MultiByteToWideChar( CP_UTF8, 0, (char *)pMem->pszDisp, UNIT_SIZE_OF_UTF8*pMem->nLen, szText, sizeof(szText) );
#endif
				// ごみデータが入らないようにnLen文字数で制限します。
				szText[pMem->nLen]=0;
				break;
		}

		/* NSV6:入力ﾊﾞｯﾌｧの初期化(入力開始時ｸﾘｱ対応) */
		_TCHAR szTemp[(STRING_MAX_CHAR+2)*2]={0};
		if( (pMem->nInputClear == 1) ||
			(pMem->nInputClear == 2) ){
			_stprintf(szTemp,_T(""));
		}else{
			_tcscpy(szTemp,szText);
		}
		_tcscpy( pMem->pszInput, szText );			/* 入力領域は必ず初期化する */

		// テンポラリ入力欄の設定
		//[NSV820] パスワードキーボード改善: パスワードダイアログ上の文字入力についてテンポラリ入力欄を適用する
		/* NSV6:テンポラリ入力有りの場合は初期処理を行う */
		if( pMem->nTempInput || IPSSPnlisUsingPWD_DLG(pHandle) ){
			IPSSSetTempInput( pHandle, TMPTYPE_INPUT, TMPIN_SET );
			IPSSSetTempInput( pHandle, TMPTYPE_MAX,   TMPIN_SET );
			IPSSSetTempInput( pHandle, TMPTYPE_MIN,   TMPIN_SET );
			IPSSSerchTempInput( pHandle );			/* 表示中のテンポラリ入力部品を検索する */
			IPSSSetTempStr( pHandle, szText, NULL, NULL, pMem->nEchoBack );
			IPSSSetTempChange( pHandle, TMPCHG_INIT );
		}

		// 入力パッドの呼出
		/* IPSSStartInputModeの戻り値をチェックするように修正 2002.10.14 T.Shimizu */
		// 2009.11.18 UTF8対応 N.II
		int iRet = IPSSStartInputMode(pHandle,1,((int)(pMem->nUnicode) | ((int)(pMem->nUnicodeType) << 5)),pMem->nLen);
		/* todo 3. [NSV9.0]文字列入力改善 */
		if (pMem->nInputClear == 3) {
			IPSSSetStrIOInput(pHandle, 1);	// 文字列表示&入力部品からの入力通知フラグON
		}else{
			IPSSSetStrIOInput(pHandle, 0);
		}
		if( iRet==-1 ){
			return TRUE;
		}

		if( iRet==0 ){
			// システムキーボード
			pMem->nChanged = 1;
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSInitInputStrings(pHandle,szTemp);	/* NSV6:初期化済み文字列をｾｯﾄ */
			IPSSDrawInputArea(pHandle, 1);		// input area 表示
			ASSERT(lParam != NULL);
			IPSSKeyboard(
					((PIPPI_DRAW_PARTS)lParam)->hWnd,
					pHandle,
					pMem->nKeyType + pMem->nBigSize*100,				// キーボードタイプ
					pMem->wKeyPosX,			// X座標
					pMem->wKeyPosY,			// Y座標
					pMem->nKeyPlace,		// キーボード表示位置
					&rBounds,				// 表示／非表示領域
					&rectFrame);			// フレーム/表領域
			/*todo 3. [NSV9.0]文字列入力改善*/
			if (pMem->nInputClear == 3) {
				IPSSSetInputCurPos(pHandle, 0);				/*ｶｰｿﾙ位置を先頭に設定*/
			}

			// [NSV830A] システムキーボード使用時は「バーコードからの入力を禁止」に振替
			if (PARTSCMN_isEnableBCRInput(pHandle) == false)
			{
				IPSSSetLimitOtherInput( pHandle, LMT_OTHER_INP_ONLY_TSW );
			}

		} else {
			// ユーザキーパッド
			IPSSInitInputStrings(pHandle,szTemp);	/* NSV6:初期化済み文字列をｾｯﾄ */
			/*todo 3. [NSV9.0]文字列入力改善*/
			if (pMem->nInputClear == 3) {
				IPSSSetInputCurPos(pHandle, 0);				/*ｶｰｿﾙ位置を先頭に設定*/
			}
			if(pMem->nInputType==2){			// Open Popup window	2000.2.11
				// Popup windowを開く位置を登録しておく
				IPSSSetInputPopwPosition(pHandle,
									pMem->nKeyPlace,			// キーボード表示位置
									pMem->wKeyPosX,			// X座標
									pMem->wKeyPosY);			// Y座標
				IPSSPnlCommandButton(pHandle, 0, pMem->wPage);
//===============================================================
// [NSV3 Porting] as per comment of toyota masaaki on planio 339
//===============================================================
#ifndef _LINUX
				// [NSV830A] ユーザキーパッド使用時は「バーコードからの入力を禁止」に振替
				IPSSSetLimitOtherInput( pHandle, LMT_OTHER_INP_ONLY_TSW );
#endif
			}
		}

		pMem->nChanged = 1;				//	変化フラグOFF
		IPSSDispAllPage( pHandle, IPPI_REFRESH_CHANGED, NULL);	//	再描画
		return TRUE;
	}

	if(wParam != IPPI_EVENT_INPUT_END){
		return	TRUE;
	}



	// データ書込

	// ポップメニュー入力以外の書込前準備

	// 入力文字列を取得
#ifdef	NB_V1
	bChanged = TRUE;	/* 入力による変化フラグON */
#else
	BOOL bChanged = TRUE;	/* 入力による変化フラグON */
#endif
	WORD wCursorPos;

	IPSSGetInputData(pHandle,szText,&wCursorPos);

	/*todo 3. [NSV9.0]文字列入力改善*/
	if (pMem->nInputClear == 3) {
		IPSSSetStrIOInput(pHandle, 0);		// 文字列表示&入力部品からの入力通知フラグOFF
	}
	/* NSV6:入力なしの場合、現在値そのままで、書込しない */
	if(	(IPSSGetNoInputFlag(pHandle,pMem->nInputClear) == 1) ){
		IPSSEndInputMode(pHandle);		// 入力モード終わり		2000.2.9 先にコール
		IPSSDrawInputArea(pHandle, 0);	// input area 非表示
		*lRet = 1;			// lRetに1を入れないとｷｬﾝｾﾙ扱いになりﾊﾞｰｺｰﾄﾞでﾌｫｰｶｽ移動しない
		return TRUE;		// nothing
	}

	/* NSV6:入力値に変更が無い場合、文字表示を空白にしないで書込のみ行う */
	if( (_tcscmp( szText, pMem->pszInput ) == 0) ){
		bChanged=FALSE;
	}
	_tcscpy( pMem->pszInput, szText );

// ポップメニュー入力時の書込処理はここから実行
do_write:
	IPSSEndInputMode(pHandle);		// 入力モード終わり

// 書込前マクロ
	if(pMem->nMacroBWrite && pMem->dMacro[1][1].ulByteSize > 0){
		int iRet = IPSSCallMacroProgram(pHandle,&pMem->dMacro[1][1],0,0,IPSS_MACRO_BEFORE_WRITE, NULL);
		if(iRet != 0){
			return TRUE;
		}
	}

// 2006.02.23	APT04-115対応
	pMem->nInputChanged = 0;

	//	確認ダイアログ
	if ( pMem->nConf ){                 //  1:書込確認DIALOG表示 
		int iRet = 1;
		//	ユーザ確認をコール
		if(pMem->szLibName[0]){
			IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_CONFIRM,(LPTSTR)pMem->szLibName,0);
		}

		if ( iRet == 1 ){
			if(pMem->wMessageNo != 0 ){
				if ( IPSSMsbConfirmID(pHandle, pMem->wMessageNo - 1) != 1 ){
					*lRet = -2;
					return TRUE;
				}
			} else {
				//	デフォルトの確認
				if ( IPSSMsbYesNoID1String(pHandle, IDS_DO_WRITE2, pMem->pszInput) != 1 ){
					*lRet = -2;
					return TRUE;
				}
			}
		}else if ( iRet != 0 ){
			return TRUE;		//	処理終了
		}
	}

	//	書込実施
	char szBuf[(STRING_MAX_CHAR+2)*UNIT_SIZE_OF_UTF8] = {0};	// ﾏﾙﾁﾊﾞｲﾄｺｰﾄﾞ用ﾜｰｸﾊﾞｯﾌｧ	UTF8の場合、1文字が3byteの場合があるので、単位を3にする。
	char dstStrings[(STRING_MAX_CHAR+2)*UNIT_SIZE_OF_UTF8] = {0};
	char *pc=NULL;
 	PPANEL_CAPTION5	pCaption = &pMem->pCaption[IPSSGetCurrentLanguage(pHandle)];
	size_t	sizeLen;			// 書き込む文字数(MB:1byte/文字、UTF16:2byte/文字、UTF8:1～3byte/文字)
	int		sizeLenChannel;		// 書き込む文字列（NULL含む）のサイズ（channel）
	int		nullAddSizeByte=0;	// 付加したNULLのbyte数
//===================================================
// [NSV3 Porting]
// changes made to hanlde SAP endianess issue 
// while inputing to stringIO and numIO through SAP keyboard
//===================================================	
	switch(nUnicode)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			// 文字列（UTF16）をMultiByteに変換します。必要に応じてNULL埋め等を実施します。
			sizeLen=StringDispConvertStringToMultiByte(pMem, szBuf, nullAddSizeByte);
			// データサイズを丸める前にテンポラリに保持します。
			// 文字列数をチャネル単位に丸めます。
			if ( ( sizeLen & 1 ) != 0 ){
				// 00.9.20 K.Konomi 奇数の時はワードHighを０ｸﾘｱしておく
				szBuf[sizeLen] = 0;
				sizeLen++;
				nullAddSizeByte++;
			}

			sizeLenChannel= sizeLen / sizeof(WORD);

			// Fix Task765
			if(IPSSIsCpuLittleEnd(pHandle, &pCaption->addressData))
			{
				pc = (char *)szBuf;
			}
			else
			{
				// Before writing shared memory, we must refill channel below.
				// <-- Lower address Higher address -->
				// | 'A' 'B' | 'C' 'D' | 'E' 'F' | NULL NULL | (First char lower byte in little endian) -> | 'B' 'A' | 'D' 'C' | 'F' 'E' | NULL NULL | (First char higher byte in little endian)
				// | 'A' 'B' | 'C' 'D' | 'E' NULL | (First char lower byte in little endian) -> | 'B' 'A' | 'D' 'C' | NULL 'E' | (First char higher byte in little endian)
#ifndef NB_V1
                PARTSCMN_SwapStringByteOrder_ASCII(szBuf, dstStrings);
                pc = (char *)dstStrings;
#else
                // HMIIMP-2409 システムメニュー対応
                pc = (char *)szBuf;
#endif
			}

			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			// 必要に応じてNULL埋め等を実施します。
			sizeLenChannel=StringDispConvertStringToUTF16(pMem, nullAddSizeByte);
			pc = (char*)pMem->pszInput;
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
		{
			// 文字列（UTF16）をUTF8に変換します。必要に応じてNULL埋め等を実施します。
			sizeLen=StringDispConvertStringToUTF8( pHandle, (void*)(&pCaption->addressData), pMem, szBuf, nullAddSizeByte);
			// 文字列数をチャネル単位に丸めます。
			if ( ( sizeLen & 1 ) != 0 ){
				// 00.9.20 K.Konomi 奇数の時はワードHighを０ｸﾘｱしておく
				szBuf[sizeLen] = 0;
				sizeLen++;
				nullAddSizeByte++;
			}

			sizeLenChannel = sizeLen/sizeof(WORD);

			// Fix Task765
			// Before writing shared memory, we must refill channel below.
			// <-- Lower address Higher address -->
			// | 'A' 'B' | 'C' 'D' | 'E' 'F' | NULL NULL | (First char lower byte in little endian) -> | 'B' 'A' | 'D' 'C' | 'F' 'E' | NULL NULL | (First char higher byte in little endian)
			// | 'A' 'B' | 'C' 'D' | 'E' NULL | (First char lower byte in little endian) -> | 'B' 'A' | 'D' 'C' | NULL 'E' | (First char higher byte in little endian)
			PARTSCMN_SwapStringByteOrder_UTF8(szBuf, dstStrings);
			pc = (char *)dstStrings;
			break;
		}
	}

	/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
	char szStBuf[(STRING_MAX_CHAR+2)*UNIT_SIZE_OF_UTF8] = {0};	// todo 2. DF1 ST対応(ﾕﾆｺｰﾄﾞ/ﾏﾙﾁﾊﾞｲﾄ共用)
	if( IPSSCheckExistenceSTAdreess( pHandle, &pCaption->addressData ) ) {
		/// SF1且つSTｱﾄﾞﾚｽの場合は、先頭にﾊﾞｲﾄ数を格納する
		WORD	nByte = 0;

		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				nByte = strlen(szBuf);
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
				nByte = (wcslen(pMem->pszInput)*2);
				break;
			case PARTS_CHARCODE_UTF8:		// UTF8
				nByte = strlen(szBuf);
				break;
		}
		memcpy(szStBuf,&nByte,sizeof(WORD));
		memcpy(&szStBuf[2],pc,nByte);
		pc = (char*)szStBuf;
		sizeLenChannel += 1;
	}
	else
	{
		// タグを使用している場合、データを書き込むことが出来るかどうか確認する。
		// なお、オーバーする場合、NULLを外せば書込み可能となるのであれば、NULLを外したサイズをsizeLenChannelに入れて返す。
		int	result = StringDispCheckTagSize(pHandle,&pCaption->addressData,sizeLenChannel,nullAddSizeByte,nUnicode,(WORD*)pc);
		if(FALSE != result)
		{	// タグで、かつ、タグサイズが書き込むデータより小さい場合
			// 書き込みを行わずに返ります。その場合、上位で再度エラーを表示してしまうと困るので、特にエラー扱いはしません。
			return TRUE;
		}
		else
		{	// タグでない場合、もしくはタグであってもサイズ的に問題ない場合
			// 何もしません。
		}
	}

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

	//	指定アドレスに書き込む
	IPSSSetMemData(pHandle,&pCaption->addressData, (void*)pc,sizeLenChannel,0,CHECK_BYTE_CHANNEL, false);

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

	if( pMem->nSetReady ){	///<	[NSV6]送受信ﾃﾞｰﾀ同期用ﾌﾗｸﾞ
		ULONG ulData = 0x01;
		IPSSDeviceWriteAddress( pHandle, &pMem->addressWrite, ulData, pMem->numrWrite.wLocalNum);
	}
	
// 書込後マクロ
	if(pMem->nMacroAWrite && pMem->dMacro[2][1].ulByteSize > 0){
		IPSSCallMacroProgram(pHandle,&pMem->dMacro[2][1],0,0,IPSS_MACRO_AFTER_WRITE,NULL);
	}

	*lRet = 1;

	////////////////////////////////////////////////////////////////////////////////////////
	#ifdef _CLEAR_DISP_ /* Ver6.0変更を戻す(空白表示を行わない場合は以下の処理を通さない) */
	// 2004.06.01 [NSv6]送受信同期用ﾌﾗｸﾞをｾｯﾄする
	if( bChanged && IPSSIsLocalDevice( pHandle, &pCaption->addressData ) ){
		NUM_NUM_RUN numr;
		for( int ii=0;ii<sizeLenChannel; ii++ ) {
			memcpy(&numr,&pMem->numrStrTop,sizeof(numr));
			numr.wLocalNum += ii;
			numr.nType = TYPE_WORD;
			memcpy( &numr.data.wData, pc, sizeof(WORD));
			IPSSSetReadyWriteAddress(pHandle, &numr);
			pc+=2;
		}
		pMem->nValidStrings=0;		// 2004.07.15 変化時ﾏｸﾛ動作しないため、初期化する値変更
		pMem->nDispAfterKeyin=0;	// 2004.08.06 文字入力した場合のみ表示しない対象にする
		return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
	}
	#endif /* _CLEAR_DISP_ */
	////////////////////////////////////////////////////////////////////////////////////////

	//	書込結果を読み出す
	IPSSReadAndDraw(pHandle);

	/*todo 3. [NSV9.0]文字列入力改善 書込みが終了したら入力値を表示に反映する*/
	if (pMem->nInputClear == 3) {
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pMem->pszInput, -1, (char*)pMem->pszDisp, sizeof(WCHAR) * pMem->nLen,  NULL, NULL);
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
				_tcscpy(pMem->pszDisp, pMem->pszInput);
				break;
			case PARTS_CHARCODE_UTF8:		// UTF8
				WideCharToMultiByte(CP_UTF8, 0, pMem->pszInput, -1, (char*)pMem->pszDisp, UNIT_SIZE_OF_UTF8 * pMem->nLen,  NULL, NULL);
				break;
		}
		pMem->nDispAfterKeyin = 1;
	}

	return TRUE;
}

/**
 * StringDispCheckTagSizeの説明 \n
 * 書き込み先がタグかどうかを確認し、タグならばサイズをチェックする。\n
 * また、Stringタグだった場合はNULLを付加できるか確認し、付加できる余裕があるなら付加します。\n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * 			void*	addrStart \n
 *				I : ADDRESS_NUM情報へのポインタ \n
 * 			long&	lLen \n
 *				IO : 書き込むデータのサイズ（チャネル） \n
 *					NULLを外せば書き込みできる場合、NULLを外したチャネルサイズを返す。\n
 * 			int		nullAddSizeByte \n
 *				I : 追加されたNULLのバイト数 \n
 * 			int		nUnicode \n
 *				I : 文字コードID（MB, UTF16, UTF8） \n
 * 			WORD*	pTempWord \n
 *				IO : 書込みデータの先頭アドレス \n
 *					バッファサイズのチェックは行っていないため、要注意。\n
 * @return	int	タグでない場合、もしくはタグでも問題なく書き込める場合、0を返す。 \n
 *						タグの場合で、かつ、タグサイズが書き込むデータのサイズより小さい場合、\n
 *						TRUEを返す。\n
 */
static	int	StringDispCheckTagSize( void* pHandle, void* addrStart, int& lLen, int nullAddSizeByte, int nUnicode, WORD* pTempWord)
{
	// タグを使用している場合、lLen分、データを書き込むことが出来るかどうか確認する。
	char	tagName[MAX_CONTENTS_BYTE_SIZE]={0};		// タグ名用テンポラリバッファ
	int		tagUnitSize=0;								// タグのデータサイズ
	int		tagType=0;									// タグのデータ型
	DWORD	dwArrayElementNum=0;						// タグが配列の場合の要素数
	int		tagByteSize=0;								// タグのサイズ（byte）
	int		lLenByte=lLen*sizeof(WORD);					// 文字列（NULL含む）のサイズ（byte）
	int		stringSizeByte=lLenByte-nullAddSizeByte;	// 文字列（NULL含まない）のサイズ（byte）

	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle, (ADDRESS_NUM*)addrStart,tagType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、そのまま次の処理に行きます。
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		tagUnitSize=IPSSChangeDataTypeToDataSize( pHandle, tagType );
		// データを書き込むことが可能かどうか、確認します。
		tagByteSize=tagUnitSize*dwArrayElementNum;
		if(lLenByte>tagByteSize)
		{	// 書き込み先のサイズより、書き込むデータが大きい場合
			// 付加したNULLを抜いたら書き込みできるかどうかを確認します。
			lLenByte-=nullAddSizeByte;
			// 引いた結果が奇数バイトなら、結局、丸められるので、丸めたサイズで確認を行う。
			if(lLenByte&1)
			{
				lLenByte++;
			}
			if(lLenByte>tagByteSize)
			{	// 付加したNULLを引いても書き込みできない場合は、そのままエラーを表示します。
				// 変換用バッファをクリアします。
				WCHAR	numBuff=0;
				WCHAR	tagNameWide[TGCHK_TAGNAMESIZE+1]={0};	// +1はNULL分

				IPSSGetTagName(pHandle, (ADDRESS_NUM*)addrStart,tagName,MAX_CONTENTS_BYTE_SIZE);
				// ここに来たときはタグ確定なので、返り値は見ません。
				// エラーメッセージ用にタグ名を変換します。タグ名は他のタグエラーにあわせて20文字に制限します。
				MultiByteToWideChar( CP_UTF8, 0, (char*)tagName,-1,(WCHAR*)tagNameWide, (TGCHK_TAGNAMESIZE+1));
				// タグ名は他のタグエラーにあわせて20文字に制限します。
				tagNameWide[TGCHK_TAGNAMESIZE]=0;

				// エラーメッセージを表示し、戻ります。
				IPSSMsbContinueID2String(pHandle, IDS_STRING_TAG_IS_SMALL,(_TCHAR*)tagNameWide, (_TCHAR*)&numBuff);
				return TRUE;
			}
			else
			{	// 付加したNULLを引いたら書き込める場合は、書込みサイズ（チャネル）を上に返します。
				lLen=lLenByte/2;
			}
		}
		else
		{	// 書き込み先のサイズより、書き込むデータが同じか小さい場合。
			lLen=StringDispCheckAdditionalNullNecessity(nUnicode,stringSizeByte,nullAddSizeByte,lLen,tagByteSize,tagType,pTempWord);
		}
	}
	return 0;
}


/**
 * StringDispCheckAdditionalNullNecessityの説明 \n
 * 書き込み先がStringタグかどうかを確認し、StringタグならばNULLを付加します。\n
 * ただし、まだNULLがついていない場合で、かつ、バッファにNULLを書き込む余裕がある場合に限ります。\n
 * @param	int		nUnicode	\n
 *				I : 文字コード \n
 * 			int		stringSizeByte \n
 *				I : 書き込むデータサイズ（NULL含まず）（byte） \n
 * 			int		nullAddSizeByte \n
 *				I : 書き込むデータのうちNULLサイズ（byte） \n
 * 			int		lLen \n
 *				I : 書き込むデータサイズ（NULL含む）（チャネル） \n
 * 			int		tagByteSize \n
 *				I : 書き込み先エリアのサイズ（byte） \n
 * 			int		tagType \n
 *				I : 書き込み先エリアのタグ型 \n
 * 			WORD*	pTempWord \n
 *				I : 書込みデータのバッファアドレス \n
 * @return	int		書き込みデータのサイズ（チャネル） \n
 */
static	int	StringDispCheckAdditionalNullNecessity(int nUnicode, int stringSizeByte, int nullAddSizeByte, int lLen, int tagByteSize, int tagType, WORD* pTempWord)
{
	// Stringタグかどうかを確認します。
	if(IsStringType(tagType))
	{	// Stringタグだった場合
		// NULLが既に付加されていないか確認します。
		if(0 == nullAddSizeByte)
		{	// NULLが付加されていない場合
			switch(nUnicode)
			{
				default:
				case PARTS_CHARCODE_UTF16:
					// NULLを付加してもバッファオーバーしないか確認。
					if((stringSizeByte+sizeof(WCHAR)) <= tagByteSize)
					{	// 2byte以上余裕がある場合
						// NULLを付加してデータを書き込みます。書き込みはチャネル単位で行います。
						lLen=stringSizeByte/2;
						pTempWord[lLen]=(WORD)0;
						lLen++;
						// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
					}
					break;
				case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				case PARTS_CHARCODE_UTF8:		// UTF8
					// NULLを付加してもバッファオーバーしないか確認します。
					if((stringSizeByte+1) <= tagByteSize)
					{	// オーバーしない場合
						// NULLを付加して奇数バイトになったか確認します。
						if(0 != ((stringSizeByte+1)&1))
						{	// 奇数バイトの場合
							// チャネルに丸めてもオーバーしないか確認します。
							if((stringSizeByte+2) <= tagByteSize)
							{	// オーバーしない場合
								lLen=stringSizeByte/2;
								pTempWord[lLen]=(WORD)0;
								lLen++;
								// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
							}
							else
							{	// オーバーする場合
								// NULLは付加できないということなので、なにもしません。
							}
						}
						else
						{	// 偶数バイトの場合
							// NULLを付加します。
							stringSizeByte++;
							// 上位に返すためにチャネルサイズに丸めてセットします。
							lLen=stringSizeByte/2;
							// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
						}
					}
					else
					{	// オーバーする場合
						// NULLは付加しません。
					}
					break;
			}
		}
		else
		{	// NULLが付加されている場合
			// 何もしません。
		}
	}
	else
	{	// Stringタグでない場合
		// 何もせず、必要なデータのみ書き込む。
		// ホスト上に、ごみデータが残る場合があるが、モニタ後、文字コード変換時に捨てられるため、表示はされない。（データとして読み出しは行う。）
	}
	return lLen;
}


/**
 * StringDispFillBufferBySpecifiedCharの説明 \n
 * 指定されたbufferを指定された文字（char）で埋めます。\n
 * 指定サイズ分埋め終わったら、最後にNULLを付加します。\n
 * bufferのサイズチェックは行わないので、必ず上位層でサイズチェックを行ってから埋めてください。\n
 * bufferサイズより書込み指定サイズの方が大きい場合、メモリを破壊します。\n
 * @param	char*	szBuf	\n
 *				O : 書込み先buffer \n
 * 			int		startIndex \n
 *				I : 指定文字書き込み開始位置（index） \n
 * 			int		endIndex \n
 *				I : 指定文字書込み終了位置（index）（付加したNULL含む） \n
 * 			char		specifiedChar \n
 *				I : 埋め指定文字 \n
 * @return	int		書き込みデータのサイズ(byte) \n
 */
static	int	StringDispFillBufferBySpecifiedChar(char* szBuf, int startIndex, int endIndex, char specifiedChar)
{
	int	i;

	// 指定サイズ分のメモリを指定文字で埋める。
	for(i=startIndex; i<endIndex; i++)
	{
		szBuf[i]=specifiedChar;
	}
	szBuf[i]=(char)NULL;
	return endIndex;
}

/**
 * StringDispFillBufferBySpecifiedCharの説明 \n
 * 指定されたbufferを指定された文字(WCHAR)で埋めます。\n
 * 指定サイズ分埋め終わったら、最後にNULLを付加します。\n
 * bufferのサイズチェックは行わないので、必ず上位層でサイズチェックを行ってから埋めてください。\n
 * bufferサイズより書込み指定サイズの方が大きい場合、メモリを破壊します。\n
 * @param	WCHAR*	szBuf	\n
 *				O : 書込み先buffer \n
 * 			int		startIndex \n
 *				I : 指定文字書き込み開始位置（index） \n
 * 			int		endIndex \n
 *				I : 指定文字書込み終了位置（index）（付加したNULL含む） \n
 * 			WCHAR	specifiedChar \n
 *				I : 埋め指定文字 \n
 * @return	int		書き込みデータのサイズ(チャネル) \n
 */
static	int	StringDispFillBufferBySpecifiedUniChar(WCHAR* szBuf, int startIndex, int endIndex, WCHAR specifiedChar)
{
	int	i;

	// 指定サイズ分のメモリを指定文字で埋める。
	for(i=startIndex; i<endIndex; i++)
	{
		szBuf[i]=specifiedChar;
	}
	szBuf[i]=(WCHAR)NULL;
	return endIndex;
}


/**
 * StringDispConvertStringToMultiByteの説明 \n
 * 上位から受けた文字列をMultiByteに変換して返す。\n
 * 文字列が部品に設定可能な最大文字数を超えていたら、最大文字数で切る。\n
 * 文字数に余裕があるなら、指定文字埋めを必要に応じて行う。\n
 * 指定文字埋めは最大文字数分を指定文字で埋める。（文字数×2byteを埋めるわけではない。）
 * 文字数に余裕があり、指定文字埋めが必要ないならNULLをつけて文字列とする。\n
 * @param	PRUNPARTSSTRUCT		pMem \n
 *				I : 部品のパラメータ保持変数 \n
 * 			char*	szBuf \n
 *				O : 変換後のデータを返すbuffer \n
 *					bufferはNULLでクリアされていること。\n
 * 			int&	nullAddSizeByte \n
 *				O : NULLを付加したbyte数 \n
 * @return	int		書き込みデータのサイズ（byte） \n
 */
static	int	StringDispConvertStringToMultiByte(PRUNPARTSSTRUCT pMem, char* szBuf, int& nullAddSizeByte)
{
	int	sizeLen=0;
	int	stringMaxLength = pMem->nLen;	// 最大書込み可能文字数

	// 付加NULL数を念のために0クリアします。
	nullAddSizeByte=0;

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pMem->pszInput, -1, szBuf, STRING_MAX_CHAR+1,  NULL, NULL);
	sizeLen = strlen(szBuf);
	// 文字列長が最大長を超えているか確認します。
	if ( sizeLen >= stringMaxLength )
	{	// 最大文字数(byte)を超えている場合
		// 指定文字埋めすることなく、文字を切ります。
		sizeLen = stringMaxLength;
	}
	else
	{	// 最大文字数（byte）を超えてない場合
		if( pMem->nNull )
		{	// NULLで埋める場合
			nullAddSizeByte=stringMaxLength-sizeLen;
			sizeLen = stringMaxLength ;
			// bufferの初期化時にmemset 0を行っているので、データを埋める必要はなし。
		}
		else if( pMem->nSpace )
		{	// SPACEで埋める場合
			sizeLen = StringDispFillBufferBySpecifiedChar(szBuf, (int)sizeLen, stringMaxLength, (char)' ');
		}
		else
		{	// 指定文字で埋めない場合
			// NULL分を+1します。
			sizeLen++;
			nullAddSizeByte++;
		}
	}
	return sizeLen;
}


/**
 * StringDispConvertStringToUTF16の説明 \n
 * 上位から受けた文字列をUTF16に変換して返す。\n
 * 実際には上位からUTF16で、データを受けるので、変換は行わない。\n
 * 文字列が部品に設定可能な最大文字数を超えていたら、最大文字数で切る。\n
 * 文字数に余裕があるなら、指定文字埋めを必要に応じて行う。\n
 * 文字数に余裕があり、指定文字埋めが必要ないならNULLをつけて文字列とする。\n
 * @param	PRUNPARTSSTRUCT		pMem \n
 *				I : 部品のパラメータ保持変数 \n
 * 			int&	nullAddSizeByte \n
 *				O : NULLを付加したbyte数 \n
 * @return	int		書き込みデータのサイズ（単位Channelなので注意） \n
 */
static	int	StringDispConvertStringToUTF16(PRUNPARTSSTRUCT pMem, int& nullAddSizeByte)
{
	int	sizeLen = lstrlen(pMem->pszInput);
	int	stringMaxLength = pMem->nLen;	// 最大書込み可能文字数

	// 付加NULL数を念のために0クリアします。
	nullAddSizeByte=0;

	// 文字列長が最大長を超えているか確認します。
	if ( sizeLen >= stringMaxLength )
	{	// 最大文字数(WORD)を超えている場合
		// 指定文字埋めすることなく、文字を切ります。
		sizeLen = stringMaxLength;
	}
	else
	{	// 最大文字数(WORD)を超えてない場合
		if( pMem->nNull )
		{	// NULLで埋める場合
			// 付加するNULLの個数を求める。
			nullAddSizeByte=(stringMaxLength-sizeLen)*sizeof(WCHAR);
			// UTF16の場合、pszInputを直接参照するので、bufferを初期化していません。なのでNULLで埋める必要があります。
			sizeLen = StringDispFillBufferBySpecifiedUniChar((WCHAR*)pMem->pszInput, sizeLen, stringMaxLength, (WCHAR)NULL);
		}
		else if( pMem->nSpace )
		{	// SPACEで埋める場合
			sizeLen = StringDispFillBufferBySpecifiedUniChar((WCHAR*)pMem->pszInput, sizeLen, stringMaxLength, (WCHAR)TEXT(' '));
		}
		else
		{
			// NULL分を+1
			sizeLen++;
			nullAddSizeByte+=sizeof(WCHAR);
		}
	}
	return sizeLen;
}


/**
 * StringDispConvertStringToUTF8の説明 \n
 * 上位から受けた文字列をUTF8に変換して返す。\n
 * 文字列が部品に設定可能な最大文字数を超えていたら、最大文字数で切る。\n
 * 文字数に余裕があるなら、指定文字埋めを必要に応じて行う。\n
 * 指定文字埋めは最大文字数分を指定文字で埋める。（文字数×3byteを埋めるわけではない。）
 * 文字数に余裕があり、指定文字埋めが必要ないならNULLをつけて文字列とする。\n
 * @param	void*	pHandle\n
 *				I :	IPSSを使用するために必要なhandle\n
 *			void*	addressData\n
 *				I :	IPSSを使用するために必要なaddressData\n
 *			PRUNPARTSSTRUCT		pMem \n
 *				I : 部品のパラメータ保持変数 \n
 * 			char*	szBuf \n
 *				O : 変換後のデータを返すbuffer \n
 *					bufferはNULLでクリアされていること。\n
 * 			int&	nullAddSizeByte \n
 *				O : NULLを付加したbyte数 \n
 * @return	int		書き込みデータのサイズ（byte） \n
 */
static	int	StringDispConvertStringToUTF8(void* pHandle, void* addressData, PRUNPARTSSTRUCT pMem, char* szBuf, int& nullAddSizeByte)
{
	int	sizeLen=0;
	// 書き込み先のバッファの最大値を求める。
	int	stringMaxLength = StringDispGetUTF8StringMonitorSize( pHandle, addressData, pMem->nLen );

	// 付加NULL数を念のために0クリアします。
	nullAddSizeByte=0;

	// 文字列（UTF16）をUTF8に変換します。
	WideCharToMultiByte(CP_UTF8, 0, pMem->pszInput, -1, szBuf, (STRING_MAX_CHAR+2)*UNIT_SIZE_OF_UTF8,  NULL, NULL);

	// 書き込むデータサイズ(byte)がバッファをオーバーしていないか、確認する。
	sizeLen = strlen(szBuf);
	if ( sizeLen >= stringMaxLength )
	{	// サイズ(byte)がオーバーしているなら、そのままオーバーした値で書き込みに行く。その結果、書き込み前チェックにてエラーになる。
		// ただし、サイズはStringDispGetUTF8StringMonitorSizeでチェックされているので文字数×3をオーバーすることはない。
		// サイズが最大値と同じなら、そのまま最大値のサイズで書き込みを行う。NULLは書き込まない。
		// つまり、ここでは何もしない。
		// UTF8だけ他と処理が異なるのは、UTF8だけが、変換してみないと文字サイズ(byte)が確定しないためである。
	}else
	{	// サイズに余裕がある場合
		// 指定文字で埋める場合、確保したメモリをNULLやSPACE等の1byte文字で、全て埋めようとすると、文字数がオーバーする。
		// そのため、メモリを全て埋めるのではなく、文字数で制限をかけて、必要な分だけを埋める。
		if( pMem->nNull
		||  pMem->nSpace )
		{	// NULL埋めかSPACE埋めの場合
			// サイズに余裕があるということは書き込み文字数分は全て書込み可能だということなので、そこから何文字書き込めばいいのか、計算する。
			// 最大文字数（pMem->nLen）から、今回書き込む文字数（lstrlen(pMem->pszInput)）を引けば、追加する指定文字数がわかる。
			int	specifiedCharLen = pMem->nLen-lstrlen(pMem->pszInput);

			// 書き込むデータサイズに指定文字数を追加して、ループをまわす回数を求める。
			specifiedCharLen += sizeLen;

			// ループを回す前に、指定文字数を付加したらバッファをオーバーしてないか、再度確認し、オーバーしているならバッファ内に丸める。
			// なお、ループの回数はstringMaxLength変数を使用するので、処理としては、stringMaxLengthよりspecifiedCharLenが小さければ、そちらに丸めるという手法をとる。
			if(stringMaxLength > specifiedCharLen)
			{
				stringMaxLength = specifiedCharLen;
			}
			else
			{
				// stringMaxLengthサイズ分を書き込む。
			}
			// NULLで埋めるのかSPACEで埋めるのか判別する
			if(pMem->nNull)
			{
				// 付加するNULLの個数を求める。
				nullAddSizeByte=stringMaxLength-sizeLen;
				// 指定サイズ分のメモリをNULLで埋める。(NULL/SPACE両方立っている場合は悪影響の少ないNULLを優先して実行する。)
				sizeLen = StringDispFillBufferBySpecifiedChar(szBuf, (int)sizeLen, stringMaxLength, (char)NULL);
			}
			else
			{
				// 指定サイズ分のメモリをSPACEで埋める。
				sizeLen = StringDispFillBufferBySpecifiedChar(szBuf, (int)sizeLen, stringMaxLength, (char)' ');
			}

		}
		else
		{	// それ以外の場合
			// NULLの分を+1する。
			sizeLen++;
			nullAddSizeByte++;
		}
	}
	return sizeLen;
}
