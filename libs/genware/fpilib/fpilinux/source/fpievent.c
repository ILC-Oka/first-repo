/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"
#include "rdevent.h"
#include "fpievent.h"
#include "fpierror.h"
#include "fpidefine.h"



/*
 * 機能:
 *          イベント関連初期化処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIInitEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - 初期化するイベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :初期化成功
 *          RDST_NO_ERROR以外   :初期化失敗
 *
 * 機能説明:
 *          本関数は、RDSTInitEvent内で呼び出される関数である。
 *          イベントシステム用として初期化が必要な場合、この
 *          関数内で行う。
 *          サンプル版では、イベント待ちで使用するハンドルと
 *          イベント登録/取得関数で使用する排他処理用のハンドル
 *          を生成している。
 *
 */
RDST_RESULT FPIInitEvent( HRDEVENT hEvent )
{
	GInt32	nResult;
	if (hEvent == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}
	if (hEvent->hEventWait == NULL) {
		hEvent->hEventWait = malloc( sizeof(FPITaskInfo) );
		memset(hEvent->hEventWait, 0, sizeof(FPITaskInfo));
	} 
	if (hEvent->hEventWait == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}

	/* イベントキュー操作時の排他用ミューテックスを生成 */
	nResult = pthread_mutex_init(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventQueue, NULL);
	if(nResult != 0) {
		fprintf(stderr, "mutexEventQueue initialize failed. [%d]\n", errno);
		return RDST_ERROR_INVALID_ARG;
	}

	/* GUIスレッドのイベント待ち条件(cond)用ミューテックスを作成 */
	nResult = pthread_mutex_init(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag, NULL);
	if(nResult != 0) {
		fprintf(stderr, "mutexEventFlag initialize failed. [%d]\n", errno);
		(void)pthread_mutex_destroy(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);
		return RDST_ERROR_INVALID_ARG;
	}

	/* GUIスレッドのイベント待ち条件(cond)を作成 */
	nResult = pthread_cond_init(&((FPITaskInfo*)hEvent->hEventWait)->condEventFlag, NULL);
	if(nResult != 0) {
		fprintf(stderr, "condEventFlag initialize failed. [%d]\n", errno);
		(void)pthread_mutex_destroy(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventQueue);
		(void)pthread_mutex_destroy(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);
		return RDST_ERROR_INVALID_ARG;
	}

	/* 正常終了 */
	return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント関連終了処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIQuitEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - 終了するイベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTQuitEvent内で呼び出される関数である。
 *          本関数では、イベントシステム用として使用した変数
 *          などの終了処理を行う。
 *          サンプル版では、ハンドルの解放を行っている。
 *
 */
RDST_RESULT FPIQuitEvent( HRDEVENT hEvent )
{
	if (hEvent == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	} else if(hEvent->hEventWait == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}

	/* OSリソース(mutex,cond)を破棄 */
	(void)pthread_mutex_destroy(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventQueue);
	(void)pthread_mutex_destroy(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);
	(void)pthread_cond_destroy (&((FPITaskInfo*)hEvent->hEventWait)->condEventFlag);

	free(hEvent->hEventWait);
	hEvent->hEventWait = NULL;
    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント登録付加処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIOnSetEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTSetEvent内で呼び出される関数である。
 *          本関数では、イベントシステムにイベントが登録された
 *          時に呼び出される関数である。
 *          サンプル版では、イベントハンドルをシグナル状態にしている。
 *
 */
RDST_RESULT FPIOnSetEvent( HRDEVENT hEvent )
{
	GInt32	nResult;
	RDST_RESULT	fRetVal = RDST_NO_ERROR;

	if (hEvent == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	} else if( ((FPITaskInfo*)hEvent->hEventWait) == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}	

	/* イベントカウンタをインクリメント */
	((FPITaskInfo*)hEvent->hEventWait)->nEventCount++;

	(void)pthread_mutex_lock(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);

	/* condを待っているGUIスレッドの実行を再開させる */
	nResult = pthread_cond_broadcast(&((FPITaskInfo*)hEvent->hEventWait)->condEventFlag);
	if(nResult != 0) {
		/* 状態設定失敗 */
		fRetVal = RDST_ERROR_INVALID_ARG;
	}

	(void)pthread_mutex_unlock(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);

    return fRetVal;
}

/*
 * 機能:
 *          イベント取得付加処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIOnGetEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTGetEvent内で呼び出される関数である。
 *          イベントシステムからイベントが取得された時に呼び出される
 *          関数であり、イベント取得時に付加処理が必要であれば
 *          本関数内に記述する。
 *          サンプル版では、nEventCountから取得されたイベント数を
 *          減らし、イベント数が0になった場合にイベントハンドルを
 *          非シグナル状態にしている。
 *
 */
RDST_RESULT FPIOnGetEvent( HRDEVENT hEvent )
{
	if (hEvent == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	} else if( ((FPITaskInfo*)hEvent->hEventWait) == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}	
	/* イベントカウンタをデクリメントする */
	((FPITaskInfo*)hEvent->hEventWait)->nEventCount--;

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント待ち処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIWaitEvent( HRDEVENT hEvent, INT32 lTimeOut );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *          (i) INT32    lTimeOut;  - タイムアウト時間[ms]
 *                                      >= 0 : 指定時間待つ
 *                                        -1 : 無限時間待つ
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTGetEvent内で呼び出される関数である。
 *          本関数では、RDSTGetEvent呼び出した場合必ず呼び出され、
 *          登録されているイベントが0の場合、lTimeOut時間イベント
 *          発生を待つ。
 *          サンプル版では、MsgWaitForMultipleObjectsを用い、イベント
 *          ハンドルとWindowsメッセージでどちらかが発生するまでイベント
 *          待ちを行う。
 *
 */
RDST_RESULT FPIWaitEvent( HRDEVENT hEvent, INT32 lTimeOut )
{
	struct timeval	now;		/* 時間間隔       */
	struct timespec	timeout;	/* タイマスペック */
	GInt32 nResult = 0;			/* 戻り値         */
	RDST_RESULT nRetVal = RDST_NO_ERROR;	/* 戻りのフラグ   */

	if (hEvent == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	} else if( ((FPITaskInfo*)hEvent->hEventWait) == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}	

	/* イベントカウンタが１以上＝イベント有りなら待たない */
	if(((FPITaskInfo*)hEvent->hEventWait)->nEventCount <= 0) {
		
		/* イベント待ち条件(cond)用ミューテックスをロック */
		(void)pthread_mutex_lock(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);

        if(lTimeOut != -1) {
			/* タイムアウトあり */
			gettimeofday(&now, NULL);
            timeout.tv_sec = now.tv_sec + lTimeOut / 1000;
            timeout.tv_nsec = now.tv_usec * 1000 + (lTimeOut - (lTimeOut / 1000)) * 1000;
			nResult = pthread_cond_timedwait(&((FPITaskInfo*)hEvent->hEventWait)->condEventFlag, &((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag, &timeout);
		}
		else {
			/* タイムアウトなし */
			nResult = pthread_cond_wait(&((FPITaskInfo*)hEvent->hEventWait)->condEventFlag, &((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);
		}

		if(nResult != 0){
			if(nResult != ETIMEDOUT) {
				/* タイムアウト以外のエラーが発生した場合はアボート関数をコール */
				FABORTERROR( RDST_ERROR_WAIT_EVENT );
			}
			nRetVal = RDST_ERROR_WAIT_EVENT;
		}

		/* イベント待ち条件(cond)用ミューテックスをアンロック */
		(void)pthread_mutex_unlock(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventFlag);

	}
	
	return nRetVal;
}

/*
 * 機能:
 *          イベントセマフォ取得処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIGetEventSemaphore( HRDEVENT hEvent, INT32 lTimeOut );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *          (i) INT32    lTimeOut;  - タイムアウト時間[ms]
 *                                      >= 0 : 指定時間待つ
 *                                        -1 : 無限時間待つ
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTSetEvent、RDSTGetEvent内で呼び出される関数
 *          である。本関数は、セマフォの取得を行う。
 *          サンプル版では、WaitForSingleObjectを用い、セマフォ用イベント
 *          ハンドル待ちを行う。
 *
 */
RDST_RESULT FPIGetEventSemaphore( HRDEVENT hEvent, INT32 lTimeOut )
{
	GInt32		nResult;
	if (hEvent == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	} else if( ((FPITaskInfo*)hEvent->hEventWait) == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}	

	/* イベントキュー用のmutexをロック */
	nResult = pthread_mutex_lock(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventQueue);
	if(nResult != 0) {
		/* タイムアウト以外のエラーが発生した場合はアボート関数をコール */
		FABORTERROR( RDST_ERROR_GET_EVENT_SEMAPHORE );
		return RDST_ERROR_GET_EVENT_SEMAPHORE;
	}

	return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベントセマフォ解放処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIReleaseEventSemaphore( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTSetEvent、RDSTGetEvent内で呼び出される関数
 *          である。本関数は、セマフォの解放を行う。
 *          サンプル版では、セマフォの解放をしている。
 *
 */
RDST_RESULT FPIReleaseEventSemaphore( HRDEVENT hEvent )
{
	GInt32		nResult;
	if (hEvent == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	} else if( ((FPITaskInfo*)hEvent->hEventWait) == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}	

	/* イベントキュー用のmutexをアンロック */
	nResult = pthread_mutex_unlock(&((FPITaskInfo*)hEvent->hEventWait)->mutexEventQueue);
	if(nResult != 0) {
		FABORTERROR( RDST_ERROR_RESET_EVENT_SEMAPHORE );
		return RDST_ERROR_RESET_EVENT_SEMAPHORE;
	}
	
	
	return RDST_NO_ERROR;
}
