/*
 * $(s)
 * ファイル名
 *			gpidbsemaphore.c
 *
 * 機能
 *			GUIデータベース用セマフォに関連するGPI関数群
 *
 * 主関数
 *			GPIInitDBSemaphore()	- GUIデータベース用セマフォ関連初期化処理
 *			GPIQuitDBSemaphore()	- GUIデータベース用セマフォ関連終了処理
 *			GPIGetDBSemaphore()		- GUIデータベース用セマフォ取得
 *			GPIReleaseDBSemaphore()	- GUIデータベース用セマフォ解除
 *
 * 著作権
 *			Copyright(c) 2007 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.00  ( '07.06.15   高橋          )
 *				- 新規作成
 *
 */
#include <windows.h>

#include <genifa.h>
#include <gevent.h>

//------------------------------------------------
// 静的変数
static HANDLE	s_hDBSem = NULL;		// GUIデータベース用(ミューテックス)セマフォハンドル

/*
 *	<summary>	:	GUIデータベース用セマフォ関連初期化処理
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	FALSE	:初期化失敗
 *					TRUE	:初期化成功
 *
 *	<description>
 *					GUIデータベースの排他処理用のハンドルを生成している。
 */
short	GPIInitDBSemaphore( void )
{
	// GUIデータベース用(ミューテックス)セマフォ生成
	s_hDBSem = CreateMutex(NULL, FALSE, NULL);
	if(s_hDBSem == NULL) {
		// 削除エラー
		GABORTERROR( TRUE,GERROR_BAD_CREATE_GUIDB_SEM );
		return FALSE;
	}
	
	// 正常終了
	return TRUE;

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
short	GPIQuitDBSemaphore(void)
{
	BOOL	bRet = FALSE;

	// タイマ操作用ミューテックスセマフォ破棄
	if(s_hDBSem != NULL) {
		bRet = CloseHandle(s_hDBSem);
	}
	if( !bRet ){
		// 削除エラー
		GABORTERROR( TRUE, GERROR_BAD_DELETE_GUIDB_SEM );
		return FALSE;
	}

	// 正常終了
	return TRUE;
}


/*
 *	<summary>:	GUIデータベース用セマフォ取得
 *
 *	<parameter>:long lTimeout;		：タイムアウト時間[ms]
 *									　(-1ならばタイムアウトなし)
 *
 *	<return>:	FALSE	: 取得失敗
 *				TRUE	: 取得成功
 */
short 	GPIGetDBSemaphore(long lTimeOut)
{
	DWORD	dwTimeOut;

	if(s_hDBSem == NULL) {
		GABORTERROR( TRUE, GERROR_BAD_SIG_EVENT_SEM );
		return FALSE;
	}

	if(lTimeOut == -1) {
		dwTimeOut = INFINITE;
	}
	else {
		dwTimeOut = lTimeOut;
	}

	// GUIデータベース用(ミューテックス)セマフォを取得
	if(WaitForSingleObject(s_hDBSem, dwTimeOut ) != WAIT_OBJECT_0) {
		GABORTERROR( TRUE, GERROR_BAD_WAIT_GUIDB_SEM );
		return FALSE;
	}
	
	return TRUE;
}

/*
 *	<summary>	:	GUIデータベース用セマフォ解除
 *
 *	<parameter>	:なし
 *
 *	<return>	:	FALSE	: 解放失敗
 *					TRUE	: 解放成功
 */
short 	GPIReleaseDBSemaphore(void)
{
	if(s_hDBSem == NULL) {
		GABORTERROR( TRUE, GERROR_BAD_SIG_EVENT_SEM );
		return FALSE;
	}
	
	// GUIデータベース用(ミューテックス)セマフォを解放
	if(ReleaseMutex(s_hDBSem) == 0) {
		GABORTERROR( TRUE, GERROR_BAD_SIG_GUIDB_SEM );
		return FALSE;
	}

	return TRUE;
}

