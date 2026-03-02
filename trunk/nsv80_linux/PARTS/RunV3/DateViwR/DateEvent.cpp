// @(h) DateEvent.cpp
// @(s) 
//		日付表示部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		日付表示部品に関するイベント関数群を集めたものである。
//
// 作成     1999.02.11 (清水剛)

#include "partscommoninclude.h"
#include "StructDate.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
/* スクリーンセーバのチェック時間更新用に必要 2000.11.17 */
extern COMMON_DATA *wincmn;
static BOOL EventParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL EventCheck( void* pHandle, int wParam, void* lParam, void* pResult);
#endif /* _OS9000 */
//====================================================
// [NSV3 Porting] flag to check if date has been changed by event on date parts
//====================================================
#ifdef _LINUX
bool bTimeSet =0;
#endif /* _LINUX */
//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン全般
//
// 機能		:	ランからのイベント要求処理
//
// 返り値	:	処理   : FALSE
//				未処理 : TRUE
//
// 機能説明	:	ランから送られた各種イベント要求の処理を行う。
//
#ifdef _LINUX
BOOL DAT_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = FALSE;

	switch( wParam ){
		// 入力可能かチェック
		case IPPI_EVENT_PRECHECK:
			bFlag = EventCheck( pHandle, wParam, lParam, pResult );
			if ( bFlag == 0 ) *((long*)pResult)=1;
			else			  *((long*)pResult)=0;
			break;
		// マウスＯＮ
		case IPPI_EVENT_MOUSE_ON:
            // 入力ダイアログ表示
			EventParts( pHandle, wParam, lParam, pResult );
            break;
		case IPPI_EVENT_MOUSE_OFF:
			bFlag = TRUE;
            break;
		case IPPI_EVENT_HOT_KEY:
			bFlag = TRUE;
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return( bFlag );
}

//////////////////////////////////////////////////////////////////////////////
/**
* 日付表示部品のイベント処理可／不可チェック\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*
* @return	BOOL : 日付変更可能 : FALSE\n
*				   日付変更禁止 : TRUE\n
*
* @see	DAT_IPPIOnEvent
*/
static BOOL EventCheck(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_DATE_RUN		pData;

	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );

	/// 無効チェック
	if ( IPSSIsNumrDisp(&pData->numrCtrlAll) == 0 ){
		return( TRUE );
	}

	/// 入力禁止or非表示ならダイアログ表示を行わない
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pData->numrCtrlInput,pData->nIndirectInput) == 0 ){
		return( TRUE );
	}

	//[NSV820] パスワードキーボード改善
	if ( IPSSPnlisUsingPWD_POP(pHandle) ){
		return TRUE;
	}

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * 日付表示部品のイベント処理実施\n
 *   NSV5:制御フラグのA/B接点対応\n
 *
 * @param	void	*pHandle	I : 部品ハンドル
 * @param	int		wParam		I : IPPIメッセージ番号
 * @param	void	*lParam		I : メッセージのパラメータ格納エリア
 * @param	void	*pResult	O : 結果格納エリア\n
 *
 * @return	BOOL : 日付変更実施   : FALSE
 *				   日付変更未実施 : TRUE
 *
 * @see	DAT_IPPIOnEvent
 * @note 	2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
* @todo 1. 2006.04.03 [NSJ655] NSJの場合時刻設定成功後、CPUﾕﾆｯﾄ宛に0702ｺﾏﾝﾄﾞ発行する。
* @todo 2. 2011.01.08 [APT10-015] パスワード入力後に入力ダイアログがでない件を修正
*/
static BOOL EventParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_DATE_RUN		pData;
	SYSTEMTIME			stNow;
	RECT				rBounds, rFrame;
	int					nret;

	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );

	/// 無効チェック
	if ( IPSSIsNumrDisp(&pData->numrCtrlAll) == 0 ){
		return( TRUE );
	}

	/// 入力禁止or非表示ならダイアログ表示を行わない
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pData->numrCtrlInput,pData->nIndirectInput) == 0 ){
		return( TRUE );
	}

	//[NSV820] CB60
	if( IPSSisInputingOtherWin(pHandle) ){
		return TRUE;	// 他ウィンドウで入力中は入力禁止
	}

	// フレーム、矩形範囲取得
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rFrame );

	/// パスワード確認
	if( IPSSPasswordStringCheck( pHandle, pData->nPassWord ) == 1 ){
		//	パスワードも登録がある
		if ( IPSSInputPassword( pHandle, pData->nPassWord,
								&rBounds, &rFrame      ) != 1 ){
			return( TRUE );						//	パスワード間違え
		}
		// todo 2. 
		IPSSSetTimeflag( pHandle, TRUE );
	}
// Y.Tsuji 95対応 >>
	if(pData->szLibName[0]){
		int iRet = 1;
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		switch(wParam){
		case IPPI_EVENT_MOUSE_ON:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(LPTSTR)pData->szLibName,0);
			break;
		case IPPI_EVENT_MOUSE_OFF:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_OFF_EVENT,(LPTSTR)pData->szLibName,0);
			break;
		case IPPI_EVENT_HOT_KEY:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_KEY_EVENT,(LPTSTR)pData->szLibName,0);
			break;
		}
// << Y.Tsuji 95対応
		if(iRet != 1){
			return TRUE;
		}
	}

	/// 日付入力ダイアログ表示
	nret = IPSSInputTime( pHandle, 1, pData->bBigKeypad, &pData->systemtimeInput,
						  &rBounds, &rFrame );

	// todo 2. 
	IPSSSetTimeflag( pHandle, FALSE );

	if ( nret == 0 ) return( TRUE );

	/// 入力時の書き込み確認
	if ( nret == 1 && pData->nConf ){
		_TCHAR	szRes[MAX_MESSAGE*2];// Y.Tsuji 95対応
		_TCHAR	szMes[MAX_MESSAGE*2];// Y.Tsuji 95対応
		// 標準のメッセージを表示する場合
		int iRet = 1;
		if(pData->szLibName[0]){
			IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );// Y.Tsuji 95対応
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_CONFIRM,(LPTSTR)pData->szLibName,0);// Y.Tsuji 95対応
		}
		if ( iRet == 1 ){
			if ( pData->bMessage == 0 ){
				IPSSLoadString( pHandle, IDS_NEW_DATE, szRes );
#ifdef _LINUX	// 00.10.10 K.Konomi MessageをMultibyteに変換する
				char szBuffer[MAX_MESSAGE+1];
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szRes,
						-1, (LPSTR)szBuffer, MAX_MESSAGE + 1, NULL, NULL);
				_stprintf( szMes, szBuffer,
							pData->systemtimeInput.wYear,
							pData->systemtimeInput.wMonth, 
							pData->systemtimeInput.wDay);
#else
				wsprintf( szMes, szRes,
							pData->systemtimeInput.wYear,
							pData->systemtimeInput.wMonth, 
							pData->systemtimeInput.wDay);
#endif
				nret = IPSSMsbYesNoString( pHandle, szMes );
			}
			// ユーザー定義のメッセージを表示する場合
			else{
				nret = IPSSMsbConfirmID( pHandle, pData->wConfID );
			}
		}else if( iRet < 0 || iRet >= 2 )
			return (TRUE);
		if ( nret == 0 ) return( TRUE );
	}
	if(IPSSIsTestMode(pHandle)){		// テストモードでは実行しない
		IPSSMsbContinueID( pHandle, IDS_TEST_NOTSUPPORT );
		return FALSE;
	}

	// 時刻は現在にあわせる
	GetLocalTime(&stNow);
	stNow.wYear  = pData->systemtimeInput.wYear;
	stNow.wMonth = pData->systemtimeInput.wMonth;
	stNow.wDay   = pData->systemtimeInput.wDay;

	/// 日付を設定する
	if ( SetLocalTime(&stNow) == FALSE ){
		IPSSMsbContinueID( pHandle, IDS_DATE_ERR2 );
		return( TRUE );
	} else {
//====================================================
// [NSV3 Porting] set flag if date has been changed by event on date parts
//====================================================
#ifdef _LINUX
		bTimeSet =1;
#endif /* _LINUX */
		/// todo 1. [NSJ654] NSJの場合、CPUﾕﾆｯﾄに更新時刻を通知する。
		if( getNSJ() ) {
			///  cmd="0,0,0,0702YYMMDDhhmmssww,0,0,0,0,$TR0,0" 
			SYSTEMTIME	dt;
			char 	cmd[128];
			GetLocalTime(&dt);
			sprintf(cmd,"0,0,0,0702%02d%02d%02d%02d%02d%02d%02d,0,0,0,0,$TR30,0",
				(dt.wYear-2000),dt.wMonth,dt.wDay,dt.wHour,dt.wMinute,dt.wSecond,dt.wDayOfWeek);
			if( IPSSSendReciveCommand(pHandle, cmd) < 0 ) {
				IPSSMsbContinueID( pHandle, IDS_DATE_ERR2 );
				return( TRUE );
			}
		}
	}

	/* スクリーンセーバのチェック開始時間更新 2000.11.17 */
	time(wincmn->getpStartTime());
	/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
	IPSSSetLogoutLastTime(pHandle);

	return( FALSE );
}
