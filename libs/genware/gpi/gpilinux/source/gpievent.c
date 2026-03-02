/******************************************************************************/
/*! 
 *	@mainpage
 *		GPI for Armadillo-840 <BR>
 */
/******************************************************************************/
/*! 
 *	@file		gpievent.c
 *	@brief		(GPIポーティング時に必須 - プラットフォーム依存)
 *				イベント系関連するGPI関数群
 *	@author		ILC
 *	@data		2014/04/22
 *	@par		Copyright(c) 2014 
 *				International Laboratory Corporation. All rights reserved.
*******************************************************************************
 *	@par		History
 *				- 2014/04/22
 *					-# linux版
*******************************************************************************
 *	@par		主関数
 *				- GPIInitEvent()				: イベント関係情報の初期化処理
 *				- GPIQuitEvent()				: イベント関係情報の終了処理
 *				- GPIOnSetEvent()				: イベント発生設定
 *				- GPIOnGetEvent()				: イベント発生解除
 *				- GPIWaitEvent()				: イベント発生待ち
 *				- GPIGetEventSemaphore()		: イベント操作用セマフォ取得
 *				- GPIReleaseEventSemaphore()	: イベント操作用セマフォ解除
 */
/*****************************************************************************/
#if 1
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <signal.h>
#include <pthread.h>
#include <errno.h>
#endif
#include "genifa.h"
#include "gevent.h"
#include<X11/Xlib.h>
#include<X11/Xutil.h>
	
typedef unsigned long GUInt32;
typedef unsigned short GUInt16;
typedef unsigned char GUInt8;

typedef signed long GInt32;
typedef signed short GInt16;
typedef signed char GInt8;
	
#define G_TRUE 1
#define G_FALSE 0

#if 1
/* -------------------------------- */
/* プロセス同期用変数郡             */
/* -------------------------------- */
typedef struct tagGPITaskInfo {
    GInt16			nEventCount;		/*!< キューに格納されているイベント数 */ 
	pthread_mutex_t	mutexEventQueue;	/*!<  */
	pthread_mutex_t	mutexEventFlag;		/*!< イベントキュー操作用ミューテックスフラグ*/
	pthread_cond_t	condEventFlag;		/*!< */
} GPITaskInfo;

static GPITaskInfo	gpiTaskInfo = {
	0,
};
#endif

/*---------------------------------------------------------------------------
     GPIInitEvent
---------------------------------------------------------------------------*/
/*!
 *	@brief			イベント関係初期化
 *	@param			なし
 *	@return			G_TRUE(1):	初期化処理成功
 *	@return			G_FALSE(0):	初期化処理失敗
 *	@par			description
 *					本関数は、GEInitEvent内で呼び出される関数である。
 *					イベントシステム用として初期化が必要な場合、この
 *					関数内で行う。
 *					サンプル版では、イベント待ちで使用するハンドルと
 *					イベント登録/取得関数で使用する排他処理用のハンドル
 *					を生成している。
 */
GInt16 GPIInitEvent( void )
{
#if 1
	GInt32	nResult;

	/* イベントキュー操作時の排他用ミューテックスを生成 */
	nResult = pthread_mutex_init(&gpiTaskInfo.mutexEventQueue, NULL);
	if(nResult != 0) {
		fprintf(stderr, "mutexEventQueue initialize failed. [%d]\n", errno);
		return G_FALSE;
	}

	/* GUIスレッドのイベント待ち条件(cond)用ミューテックスを作成 */
	nResult = pthread_mutex_init(&gpiTaskInfo.mutexEventFlag, NULL);
	if(nResult != 0) {
		fprintf(stderr, "mutexEventFlag initialize failed. [%d]\n", errno);
		(void)pthread_mutex_destroy(&gpiTaskInfo.mutexEventFlag);
		return G_FALSE;
	}

	/* GUIスレッドのイベント待ち条件(cond)を作成 */
	nResult = pthread_cond_init(&gpiTaskInfo.condEventFlag, NULL);
	if(nResult != 0) {
		fprintf(stderr, "condEventFlag initialize failed. [%d]\n", errno);
		(void)pthread_mutex_destroy(&gpiTaskInfo.mutexEventQueue);
		(void)pthread_mutex_destroy(&gpiTaskInfo.mutexEventFlag);
		return G_FALSE;
	}
#endif
	/* 正常終了 */
	return G_TRUE;
}

/*---------------------------------------------------------------------------
     GPIQuitEvent
---------------------------------------------------------------------------*/
/*!
 *	@brief			イベント関係終了処理
 *	@param			なし
 *	@return			G_TRUE(1):	終了処理成功
 *	@return			G_FALSE(0):	終了処理失敗
 *	@par			description
 *					本関数は、GEQuitEvent内で呼び出される関数である。
 *					本関数では、イベントシステム用として使用した変数
 *					などの終了処理を行う。
 *					サンプル版では、イベントハンドルの解放を行っている。
 */
GInt16	GPIQuitEvent(void)
{
#if 1
	/* OSリソース(mutex,cond)を破棄 */
	(void)pthread_mutex_destroy(&gpiTaskInfo.mutexEventQueue);
	(void)pthread_mutex_destroy(&gpiTaskInfo.mutexEventFlag);
	(void)pthread_cond_destroy (&gpiTaskInfo.condEventFlag);
#endif
	return G_TRUE;
}

/*---------------------------------------------------------------------------
     GPIOnSetEvent
---------------------------------------------------------------------------*/
/*!
 *	@brief			イベント登録付加処理
 *	@param			なし
 *	@return			G_TRUE(1):	処理成功
 *	@return			G_FALSE(0):	処理失敗
 *	@par			description
 *					本関数は、GESetEvent内で呼び出される関数である。
 *					本関数では、イベントシステムにイベントが登録された
 *					時に呼び出される関数である。
 *					サンプル版では、nEventCountに登録されたイベント数を
 *					の保持し、イベントハンドルをシグナル状態にしている。
 */
GInt16	GPIOnSetEvent(void)
{
#if 1
	GInt32	nResult;
	GInt16	fRetVal = G_TRUE;

	/* イベントカウンタをインクリメント */
	gpiTaskInfo.nEventCount++;

	(void)pthread_mutex_lock(&gpiTaskInfo.mutexEventFlag);

	/* condを待っているGUIスレッドの実行を再開させる */
	nResult = pthread_cond_broadcast(&gpiTaskInfo.condEventFlag);
	if(nResult != 0) {
		/* 状態設定失敗 */
		GABORTERROR(1,GERROR_BAD_SET_EVENT_FLAG);
		fRetVal = G_FALSE;
	}

	(void)pthread_mutex_unlock(&gpiTaskInfo.mutexEventFlag);

	return fRetVal;
#else
	return G_FALSE;
#endif
}

/*---------------------------------------------------------------------------
     GPIOnGetEvent
---------------------------------------------------------------------------*/
/*!
 *	@brief			イベント取得付加処理
 *	@param			なし
 *	@return			G_TRUE(1):	処理成功
 *	@return			G_FALSE(0):	処理失敗
 *	@par			description
 *					本関数は、GEGetEvent内で呼び出される関数である。
 *					本関数では、イベントシステムからイベントが取得された
 *					時に呼び出される関数である。
 *					サンプル版では、nEventCountから取得されたイベント数を
 *					減らし、イベント数が0になった場合にイベントハンドルを
 *					非シグナル状態にしている。
 */
GInt16	GPIOnGetEvent(void)
{
#if 1
	/* イベントカウンタをデクリメントする */
	gpiTaskInfo.nEventCount--;
#endif
	return G_TRUE;
}

/*---------------------------------------------------------------------------
     GPIWaitEvent
---------------------------------------------------------------------------*/
/*!
 *	@brief			イベント待ち処理
 *	@param[in]		lTimeOut		GInt32		タイムアウト時間[ms](-1:タイムアウト無し)
 *	@return			G_TRUE(1):	処理成功
 *	@return			G_FALSE(0):	処理失敗
 *	@par			description
 *					本関数は、GEGetEvent内で呼び出される関数である。
 *					本関数では、GEGetEvent呼び出した場合必ず呼び出され、
 *					登録されているイベントが0の場合、lTimeOut時間イベント
 *					発生を待つ。
 *					サンプル版では、MsgWaitForMultipleObjectsを用い、イベント
 *					ハンドルとWindowsメッセージでどちらかが発生するまでイベント
 *					待ちを行う。
 */
GInt16	GPIWaitEvent( GInt32 lTimeOut )
{
#if 1
	struct timeval	now;		/* 時間間隔       */
	struct timespec	timeout;	/* タイマスペック */
	GInt32 nResult = 0;			/* 戻り値         */
	GInt16 nRetVal = G_TRUE;	/* 戻りのフラグ   */

	/* イベントカウンタが１以上＝イベント有りなら待たない */
	if(gpiTaskInfo.nEventCount <= 0) {

		/* イベント待ち条件(cond)用ミューテックスをロック */
		(void)pthread_mutex_lock(&gpiTaskInfo.mutexEventFlag);

        if(lTimeOut != -1) {
			/* タイムアウトあり */
			gettimeofday(&now, NULL);
            timeout.tv_sec = now.tv_sec + lTimeOut / 1000;
            timeout.tv_nsec = now.tv_usec * 1000 + (lTimeOut - (lTimeOut / 1000)) * 1000;
			nResult = pthread_cond_timedwait(&gpiTaskInfo.condEventFlag, &gpiTaskInfo.mutexEventFlag, &timeout);
		}
		else {
			/* タイムアウトなし */
			nResult = pthread_cond_wait(&gpiTaskInfo.condEventFlag, &gpiTaskInfo.mutexEventFlag);
		}

		if(nResult != 0){
			if(nResult != ETIMEDOUT) {
				/* タイムアウト以外のエラーが発生した場合はアボート関数をコール */
				GABORTERROR(1,GERROR_BAD_WAIT_EVENT_FLAG);
			}
			nRetVal = G_FALSE;
		}

		/* イベント待ち条件(cond)用ミューテックスをアンロック */
		(void)pthread_mutex_unlock(&gpiTaskInfo.mutexEventFlag);

	}
	
	return nRetVal;
#else
	return G_FALSE;
#endif
}

/*---------------------------------------------------------------------------
      GPIGetEventSemaphore
---------------------------------------------------------------------------*/
/*!
 *	@brief			イベントセマフォ取得処理
 *	@param[in]		lTimeOut		GInt32		タイムアウト時間[ms]
 *													(->=0	:	指定時間待つ)
 *													-1	    :	無限時間待つ
 *	@return			G_TRUE(1):	処理成功
 *	@return			G_FALSE(0):	処理失敗
 *	@par			description
 *					本関数は、GESetEvent、GEGetEvent内で呼び出される関数
 *					である。本関数は、GENIFA内部に持つイベント変数にアク
 *					セスする前に呼び出され、セマフォの取得を行う。
 *					サンプル版では、WaitForSingleObjectを用い、セマフォ用
 *					イベントハンドル待ちを行う。
 */
GInt16 GPIGetEventSemaphore( GInt32 lTimeOut )
{
#if 1
	GInt32		nResult;

	/* イベントキュー用のmutexをロック */
	nResult = pthread_mutex_lock(&gpiTaskInfo.mutexEventQueue);
	if(nResult != 0) {
		/* タイムアウト以外のエラーが発生した場合はアボート関数をコール */
		GABORTERROR(1,GERROR_BAD_WAIT_EVENT_SEM);
		return G_FALSE;
	}
#endif
	return G_TRUE;
}

/*---------------------------------------------------------------------------
      GPIReleaseEventSemaphore
---------------------------------------------------------------------------*/
/*!
 *	@brief			イベントセマフォ解放処理
 *	@param			なし
 *	@return			G_TRUE(1):	処理成功
 *	@return			G_FALSE(0):	処理失敗
 *	@par			description
 *					本関数は、GESetEvent、GEGetEvent内で呼び出される関数
 *					である。本関数は、GENIFA内部に持つイベント変数にアク
 *					セスした後に呼び出され、セマフォの解放を行う。
 *					サンプル版では、イベントハンドルをシグナル状態にしている。
 */
GInt16 GPIReleaseEventSemaphore(void)
{
#if 1
	GInt32		nResult;

	/* イベントキュー用のmutexをアンロック */
	nResult = pthread_mutex_unlock(&gpiTaskInfo.mutexEventQueue);
	if(nResult != 0) {
		GABORTERROR(1,GERROR_BAD_DELETE_EVENT_SEM);
		return G_FALSE;
	}
#endif
	return G_TRUE;
}


