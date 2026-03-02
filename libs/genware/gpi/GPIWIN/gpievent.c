/*
 * $(s)
 * ファイル名
 *			gpievent.c
 *
 * 機能
 *			イベント系/タイマ系に関連するGPI関数群
 *
 * 主関数
 *			GPIInitEvent()			- イベント関係情報の初期化処理
 *			GPIQuitEvent()			- イベント関係情報の終了処理
 *			GPIOnSetEvent()			- イベント発生設定
 *			GPIOnGetEvent()			- イベント発生解除
 *			GPIWaitEvent()			- イベント発生待ち
 *			GPIGetEventSemaphore()	- イベント操作用セマフォ取得
 *			GPIReleaseEventSemaphore()
 *									- イベント操作用セマフォ解除
 *			GPIGetTimerSemaphore()	- タイマ操作用セマフォ取得
 *			GPIReleaseTimerSemaphore()
 *									- タイマ操作用セマフォ解除
 *			GPIInitTimer()			- タイマ関連初期化処理
 *			GPIQuitTimer()			- タイマ関係情報の終了処理
 *			GPISetSystemTime()		- システム時間設定
 *			GPIGetSystemTime()		- システム時間取得
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- イベント系/タイマ系のGPI関数をディスプレイ系からgpievent.cに分割
 *
 */
#include <windows.h>

#include <genifa.h>
#include <gevent.h>

//------------------------------------------------
// 静的変数
static short	s_nEventCount = 0;		// イベント数
static HANDLE	s_hEvent  = NULL;		// イベントハンドル
static HANDLE	s_hSEvent = NULL;		// イベントセマフォハンドル
static HANDLE	s_hTimerSem = NULL;		// タイマ用(ミューテックス)セマフォハンドル

#ifdef  __GPI_USE_EVENT__

extern HWND g_GUICtrlWnd;

#endif/*__GPI_USE_EVENT__*/

/*
 *	<summary>	:	イベント関係初期化
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	FALSE	:初期化失敗
 *					TRUE	:初期化成功
 *
 *	<description>
 *				:	本関数は、GEInitEvent内で呼び出される関数である。
 *					イベントシステム用として初期化が必要な場合、この
 *					関数内で行う。
 *					サンプル版では、イベント待ちで使用するハンドルと
 *					イベント登録/取得関数で使用する排他処理用のハンドル
 *					を生成している。
 */
short	GPIInitEvent(void)
{
	// イベントカウンタをゼロクリア
	s_nEventCount = 0;
	
	// イベント発生待ち用イベントセマフォ生成
	s_hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if(s_hEvent == NULL) {
		GABORTERROR( TRUE, GERROR_BAD_EVENT_FLAG );
		goto MY_ERROR_PROC;
	}

	// イベントキュー操作用イベントセマフォ生成
	s_hSEvent = CreateEvent(NULL, FALSE, TRUE, NULL);
	if(s_hSEvent == NULL) {
		GABORTERROR( TRUE, GERROR_BAD_CREATE_EVENT_SEM );
		goto MY_ERROR_PROC;
	}
	
	// タイマ操作用ミューテックスセマフォ生成
	s_hTimerSem = CreateMutex(NULL, FALSE, NULL);
	if(s_hTimerSem == NULL) {
		GABORTERROR( TRUE, GERROR_BAD_CREATE_TIMER_SEM );
		goto MY_ERROR_PROC;
	}
	
	// 正常終了
	return TRUE;

MY_ERROR_PROC:
	// 全てのセマフォオブジェクトを破棄する
	if(s_hEvent != NULL) {
		CloseHandle(s_hEvent);
	}
	if(s_hSEvent != NULL ){
		CloseHandle(s_hSEvent);
	}
	if(s_hTimerSem != NULL) {
		CloseHandle(s_hTimerSem);
	}

	// 異常終了
	return FALSE;
}

/*
 *	<summary>		:	イベント関係終了処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:終了処理失敗
 *						TRUE	:終了処理成功
 *
 *	<description>	:	本関数は、GEQuitEvent内で呼び出される関数である。
 *						本関数では、イベントシステム用として使用した変数
 *						などの終了処理を行う。
 *						サンプル版では、イベントハンドルの解放を行っている。
 */
short	GPIQuitEvent(void)
{
	BOOL	bRet = FALSE;

	// イベント発生待ち用イベントセマフォ破棄
	if(s_hEvent != NULL) {
		bRet = CloseHandle(s_hEvent);
		if( !bRet ){
			GABORTERROR( TRUE, GERROR_BAD_DELETE_EVENT_FLAG );
		}
	}

	// イベントキュー操作用イベントセマフォ破棄
	if(s_hSEvent != NULL) {
		bRet = CloseHandle(s_hSEvent);
		if( !bRet ){
			GABORTERROR( TRUE, GERROR_BAD_DELETE_EVENT_SEM );
		}
	}

	// タイマ操作用ミューテックスセマフォ破棄
	if(s_hTimerSem != NULL) {
		bRet = CloseHandle(s_hTimerSem);
		if( !bRet ){
			GABORTERROR( TRUE, GERROR_BAD_DELETE_TIMER_SEM );
		}
	}
	
	return TRUE;
}


/*
 *	<summary>	:	イベント登録付加処理
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	FALSE	:処理失敗
 *					TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GESetEvent内で呼び出される関数である。
 *					本関数では、イベントシステムにイベントが登録された
 *					時に呼び出される関数である。
 *					サンプル版では、nEventCountに登録されたイベント数を
 *					の保持し、イベントハンドルをシグナル状態にしている。
 */
short	GPIOnSetEvent(void)
{
	// イベントカウンタをインクリメント
	s_nEventCount++;
	
	// イベント待ち用セマフォをシグナル状態にする
	if(SetEvent(s_hEvent) == 0) {
		GABORTERROR( TRUE, GERROR_BAD_SET_EVENT_FLAG );
		return FALSE;
	}
	
	return TRUE;
}

/*
 *	<summary>	:	イベント取得付加処理
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GEGetEvent内で呼び出される関数である。
 *					本関数では、イベントシステムからイベントが取得された
 *					時に呼び出される関数である。
 *					サンプル版では、nEventCountから取得されたイベント数を
 *					減らし、イベント数が0になった場合にイベントハンドルを
 *					非シグナル状態にしている。
 */
short	GPIOnGetEvent(void)
{
	// イベントカウンタをデクリメントする
	s_nEventCount--;
	
	// イベントカウンタが0になったらイベント待ち用セマフォのシグナル状態を解除する
	// (複数のイベントが同時に発生した場合、全てのイベント処理を完了して初めて
	//	セマフォがシグナル解除になるようにする)
	if(s_nEventCount == 0 ) {
		if(ResetEvent(s_hEvent) == 0){
			GABORTERROR( TRUE, GERROR_BAD_CLR_EVENT_FLAG );
			return FALSE;
		}
	}
	
	return TRUE;
}

/*
 *	<summary>	:	イベント待ち処理
 *
 *	<parameter>	:	long lTimeOut;	:タイムアウト時間(ms)
 *											>=0	:	指定時間待つ
 *											-1	:	無限時間待つ
 *
 *	<return>	:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GEGetEvent内で呼び出される関数である。
 *					本関数では、GEGetEvent呼び出した場合必ず呼び出され、
 *					登録されているイベントが0の場合、lTimeOut時間イベント
 *					発生を待つ。
 *					サンプル版では、MsgWaitForMultipleObjectsを用い、イベント
 *					ハンドルとWindowsメッセージでどちらかが発生するまでイベント
 *					待ちを行う。
 */
short	GPIWaitEvent( long lTimeOut )
{
	DWORD dwRet;
	DWORD dwTimeOut;
#ifdef __GPI_USE_EVENT__
	MSG msg;
#endif
	
	if( s_hEvent == NULL ){
		GABORTERROR( TRUE, GERROR_BAD_WAIT_EVENT_FLAG );
		return FALSE;
	}
	
	if( lTimeOut == -1 ){
		dwTimeOut = INFINITE;
	}else{
		dwTimeOut = lTimeOut;
	} 

	dwRet = MsgWaitForMultipleObjects( 1, &s_hEvent, FALSE, dwTimeOut, QS_ALLEVENTS );
	if( dwRet != WAIT_OBJECT_0 && dwRet != WAIT_OBJECT_0 + 1 ){
		GABORTERROR( TRUE, GERROR_BAD_WAIT_EVENT_FLAG );
		return FALSE;
	}
	
#ifdef __GPI_USE_EVENT__
	/* メッセージループ */
	while( PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) ){
		if( msg.message == WM_QUIT ){
			GESetEvent( GECreateEventMessage( GM_QUIT, NULL, 0, 0 ), FALSE );
			return TRUE;
		}
 
		if(!IsDialogMessage(g_GUICtrlWnd,&msg))
		{
			TranslateMessage( &msg );
			DispatchMessage( &msg );
		}
	}
#endif
	
	return TRUE;
}

/*
 *	<summary>	:	イベントセマフォ取得処理
 *
 *	<parameter>	:	long lTimeOut;	:タイムアウト時間(ms)
 *										>=0	:	指定時間待つ
 *										-1	:	無限時間待つ
 *
 *	<return>	:	FALSE	:処理失敗
 *					TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GESetEvent、GEGetEvent内で呼び出される関数
 *					である。本関数は、GENIFA2内部に持つイベント変数にアク
 *					セスする前に呼び出され、セマフォの取得を行う。
 *					サンプル版では、WaitForSingleObjectを用い、セマフォ用イベント
 *					ハンドル待ちを行う。
 */
short 	GPIGetEventSemaphore( long lTimeOut )
{
	DWORD dwTimeOut;

	if( lTimeOut == -1 ){
		dwTimeOut = INFINITE;
	}else{
		dwTimeOut = lTimeOut;
	} 

	if( WaitForSingleObject( s_hSEvent, dwTimeOut ) != WAIT_OBJECT_0 ){
		GABORTERROR( TRUE, GERROR_BAD_WAIT_EVENT_SEM );
		return FALSE;
	}
	
	return TRUE;
}

/*
 *	<summary>	:	イベントセマフォ解放処理
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	FALSE	:処理失敗
 *					TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GESetEvent、GEGetEvent内で呼び出される関数
 *					である。本関数は、GENIFA2内部に持つイベント変数にアク
 *					セスした後に呼び出され、セマフォの解放を行う。
 *					サンプル版では、イベントハンドルをシグナル状態にしている。
 */
short 	GPIReleaseEventSemaphore()
{
	if( SetEvent( s_hSEvent ) == 0 ){
		GABORTERROR( TRUE, GERROR_BAD_SIG_EVENT_SEM );
		return FALSE;
	}
	return TRUE;
}

/*
 *	<summary>:	タイマ操作用(ミューテックス)セマフォを取得
 *
 *	<parameter>:long lTimeout;		：タイムアウト時間[ms]
 *									　(-1ならばタイムアウトなし)
 *
 *	<return>:	FALSE	: 取得失敗
 *				TRUE	: 取得成功
 */
short 	GPIGetTimerSemaphore(long lTimeOut)
{
	DWORD	dwTimeOut;

	if(s_hTimerSem == NULL) {
		GABORTERROR( TRUE, GERROR_BAD_WAIT_TIMER_SEM );
		return FALSE;
	}

	if(lTimeOut == -1) {
		dwTimeOut = INFINITE;
	}
	else {
		dwTimeOut = lTimeOut;
	}

	// タイマ操作用(ミューテックス)セマフォを取得
	if(WaitForSingleObject(s_hTimerSem, dwTimeOut ) != WAIT_OBJECT_0) {
		GABORTERROR( TRUE, GERROR_BAD_WAIT_TIMER_SEM );
		return FALSE;
	}
	
	return TRUE;
}

/*
 *	<summary>	:	タイマ操作用(ミューテックス)セマフォを解放
 *
 *	<parameter>	:なし
 *
 *	<return>	:	FALSE	: 解放失敗
 *					TRUE	: 解放成功
 */
short 	GPIReleaseTimerSemaphore()
{
	if(s_hTimerSem == NULL) {
		GABORTERROR( TRUE, GERROR_BAD_SIG_TIMER_SEM );
		return FALSE;
	}
	
	// タイマ操作用(ミューテックス)セマフォを解放
	if(ReleaseMutex(s_hTimerSem) == 0) {
		GABORTERROR( TRUE, GERROR_BAD_SIG_TIMER_SEM );
		return FALSE;
	}

	return TRUE;
}

/*
 *	<summary>	:	タイマ初期化処理
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	FALSE	:処理失敗
 *					TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GEInitEvent内で呼び出される。タイマイベントを
 *					を発行するために必要な初期化処理をここで行う。
 *					サンプル版では、ウィンドウ生成時にWM_TIMERタイマイベント
 *					を発行しているため、ここでは無処理としている。
 */
short GPIInitTimer()
{
	return TRUE;
}

/*
 *	<summary>	:	システム時間設定処理
 *
 *	<parameter>	:	GSystemTime *pSystemTime;	:システム時刻構造体へのポインタ
 *
 *	<return>	:	FALSE	:処理失敗
 *					TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GESetSystemTimet内で呼び出される。
 *					システム時刻を登録する時に使用される。
 *					ユーザがGESetSystemTimetをする時にしか呼び出され
 *					ない。
 */
short GPISetSystemTime( GSystemTime *pSystemTime )
{
	SYSTEMTIME st;

	// msのオーダに補正
	(*(unsigned __int64*)pSystemTime) *= 10000;

	FileTimeToSystemTime( (FILETIME*)pSystemTime,&st );
	SetSystemTime( &st );
	return TRUE;
}

/*
 *	<summary>	:	システム時間取得処理
 *
 *	<parameter>	:	GSystemTime *pSystemTime;	:システム時刻構造体へのポインタ
 *
 *	<return>	:	FALSE	:処理失敗
 *					TRUE	:処理成功
 *
 *	<description>
 *				:	本関数は、GEGetSystemTimet内で呼び出される。
 *					システム時刻を取得する時に使用される。
 *					GENIFA2内部でタイマイベントを発行する時の経過時間を
 *					確認するときに使用する。
 */
short GPIGetSystemTime( GSystemTime *pSystemTime )
{
	SYSTEMTIME st;

	GetSystemTime( &st );
	SystemTimeToFileTime( &st, (FILETIME*)pSystemTime );

	// msのオーダに補正
	(*(unsigned __int64*)pSystemTime) /= 10000;

	return TRUE;
}

/*
 *	<summary>		:	タイマ関係終了処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:終了処理失敗
 *						TRUE	:終了処理成功
 *
 *	<description>	:	本関数は、GEQuitEvent内で呼び出される関数である。
 *						本関数では、タイマシステム用として使用した変数
 *						などの終了処理を行う。
 *						本バージョンでは何も処理しない。
 */
short	GPIQuitTimer(void)
{
	return TRUE;
}
