/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"
#include "fpisemaphore.h"
#include "fpierror.h"
#include "fpidefine.h"


/*
 * 機能:
 *          状態遷移用排他制御の初期化
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIInitHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の初期化を行う。
 *
 */
RDST_RESULT FPIInitHandlerSemaphore( HRDSTATE hState )
{
	GInt32	nResult;
    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    }
	if (hState->hHandlerSemaphore == NULL) {
		hState->hHandlerSemaphore = malloc( sizeof(FPITaskInfo) );
		memset(hState->hHandlerSemaphore, 0, sizeof(FPITaskInfo));
	} 
	if (hState->hHandlerSemaphore == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}

    /* ハンドラ実行排他制御用セマフォ生成 */
	/* イベントキュー操作時の排他用ミューテックスを生成 */
	nResult = pthread_mutex_init(&((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag, NULL);
	if(nResult != 0) {
        FABORTERROR( RDST_ERROR_INIT_HANDLER_SEMAPHORE );
		return RDST_ERROR_INIT_HANDLER_SEMAPHORE;
	}

	/* GUIスレッドのイベント待ち条件(cond)を作成 */
	nResult = pthread_cond_init(&((FPITaskInfo*)hState->hHandlerSemaphore)->condEventFlag, NULL);
	if(nResult != 0) {
		fprintf(stderr, "condEventFlag initialize failed. [%d]\n", errno);
		(void)pthread_mutex_destroy(&((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventQueue);
		(void)pthread_mutex_destroy(&((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag);
		return RDST_ERROR_INVALID_ARG;
	}

    return RDST_NO_ERROR;
}


/*
 * 機能:
 *          状態遷移用排他制御の終了
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIQuitHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;    - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の終了処理を行う。
 *
 */
RDST_RESULT FPIQuitHandlerSemaphore( HRDSTATE hState )
{
    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    } else if( hState->hHandlerSemaphore == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}

	/* OSリソース(mutex,cond)を破棄 */
	(void)pthread_mutex_destroy(&((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag);
	(void)pthread_cond_destroy (&((FPITaskInfo*)hState->hHandlerSemaphore)->condEventFlag);

	free( hState->hHandlerSemaphore );
	hState->hHandlerSemaphore = NULL;

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          状態遷移用排他取得処理
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIGetHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;    - 状態遷移ハンドル
 *          (i) INT32    lTimeOut;  - タイムアウト時間[ms]
 *                                      >= 0 : 指定時間待つ
 *                                        -1 : 無限時間待つ
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の取得処理を行う。
 *
 */
RDST_RESULT FPIGetHandlerSemaphore( HRDSTATE hState, INT32 lTimeOut )
{
	struct timeval	now;		/* 時間間隔       */
	struct timespec	timeout;	/* タイマスペック */
	GInt32 nResult = 0;			/* 戻り値         */
	RDST_RESULT nRetVal = RDST_NO_ERROR;	/* 戻りのフラグ   */

    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    } else if( hState->hHandlerSemaphore == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}

	/* イベント待ち条件(cond)用ミューテックスをロック */
	(void)pthread_mutex_lock(&((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag);

	if(lTimeOut != -1) {
		/* タイムアウトあり */
		gettimeofday(&now, NULL);
		timeout.tv_sec = now.tv_sec + lTimeOut / 1000;
		timeout.tv_nsec = now.tv_usec * 1000 + (lTimeOut - (lTimeOut / 1000)) * 1000;
		nResult = pthread_cond_timedwait(&((FPITaskInfo*)hState->hHandlerSemaphore)->condEventFlag, &((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag, &timeout);
	}
	else {
		/* タイムアウトなし */
		nResult = pthread_cond_wait(&((FPITaskInfo*)hState->hHandlerSemaphore)->condEventFlag, &((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag);
	}

	if(nResult != 0){
		if(nResult != ETIMEDOUT) {
			/* タイムアウト以外のエラーが発生した場合はアボート関数をコール */
			FABORTERROR( RDST_ERROR_GET_HANDLER_SEMAPHORE );
		}
		nRetVal = RDST_ERROR_GET_HANDLER_SEMAPHORE;
	}

	/* イベント待ち条件(cond)用ミューテックスをアンロック */
	(void)pthread_mutex_unlock(&((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag);

	return nRetVal;
}

/*
 * 機能:
 *          状態遷移用排他解放処理
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIReleaseHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の解放処理を行う。
 *
 */
RDST_RESULT FPIReleaseHandlerSemaphore( HRDSTATE hState )
{
	GInt32		nResult;
    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    } else if( hState->hHandlerSemaphore == NULL) {
		FABORTERROR( RDST_ERROR_INVALID_ARG );
		return RDST_ERROR_INVALID_ARG;
	}

	/* イベントキュー用のmutexをアンロック */
	nResult = pthread_mutex_unlock(&((FPITaskInfo*)hState->hHandlerSemaphore)->mutexEventFlag);
	if(nResult != 0) {
		FABORTERROR( RDST_ERROR_RESET_EVENT_SEMAPHORE );
		return RDST_ERROR_RESET_EVENT_SEMAPHORE;
	}
	
    return RDST_NO_ERROR;
}
