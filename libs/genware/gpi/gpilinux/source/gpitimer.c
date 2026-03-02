/******************************************************************************/
/*! 
 *	@mainpage
 *		GPI for Armadillo-840 <BR>
 */
/******************************************************************************/
/*! 
 * @file		gpitimer.c
 * @brief		タイマ系に関連するGPI関数群
 * @author		ILC
 * @date		2014/04/22
 * @copyright	(c) 2014 International Laboratory Corporation.
*******************************************************************************
 *	@par		History
 *				- 2014/04/22
 *					-# 新規作成
*******************************************************************************
 *	@par		主関数
 *				- GPIInitTimer()				タイマ関連初期化処理
 *				- GPIQuitTimer()				タイマ関係情報の終了処理
 *				- GPIGetTimerSemaphore()		タイマ操作用セマフォ取得
 *				- GPIReleaseTimerSemaphore()	タイマ操作用セマフォ解除
 *				- GPISetSystemTime()			システム時間設定
 *				- GPIGetSystemTime()			システム時間取得
 */
/*****************************************************************************/
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <errno.h>

#include "genifa.h"
#include "gevent.h"
#include "gwin.h"

typedef unsigned long GUInt32;
typedef unsigned short GUInt16;
typedef unsigned char GUInt8;

typedef signed long GInt32;
typedef signed short GInt16;
typedef signed char GInt8;
	
#define G_TRUE 1
#define G_FALSE 0

/* -------------------------------- */
/* プロセス同期用変数               */
/* -------------------------------- */
static pthread_mutex_t	mutexTimer;

/* -------------------------------- */
/* タイマー発生用スレッド変数       */
/* -------------------------------- */
static pthread_t	checkTimerThread;

/* -------------------------------- */
/* シグナルハンドラ用セマフォ       */
/* -------------------------------- */
static sem_t		checkTimerSync;

/*---------------------------------------------------------------------------
     TimerSigHandler
---------------------------------------------------------------------------*/
/*!
 *	@brief			タイマのシグナルハンドラ
 *	@param			signo		int		シグナル番号
 *	@return			なし
 *	@par			description
 *					本関数はsigactionで登録された割込みハンドラである
 */
static void TimerSigHandler(int signo)
{
	/* 割込みごとにタイマチェック用のスレッドを起床する */
	sem_post(&checkTimerSync);

	return;
}

/*---------------------------------------------------------------------------
     CheckTimerProc
---------------------------------------------------------------------------*/
/*!
 *	@brief			genifaのタイマー処理用スレッド
 *	@param			なし
 *	@return			なし
 *	@par			description
 *					一定周期でGenifaのチェックタイマーを実行する
 */
static void* CheckTimerProc( void* args )
{
	/* 割込みごとにgenifaのタイマチェック関数を呼ぶ */
	while(1){
		sem_wait(&checkTimerSync);
		GECheckTimer();
	}

	return NULL;
}

/*---------------------------------------------------------------------------
     CheckTimerProc
---------------------------------------------------------------------------*/
/*!
 *	@brief			genifaのタイマー処理用スレッド
 *	@param			なし
 *	@return			なし
 *	@par			description
 *					一定周期でGenifaのチェックタイマーを実行する
 */
void GPICheckTimer(void)
{
	
}

/*---------------------------------------------------------------------------
     GPIInitTimer
---------------------------------------------------------------------------*/
/*!
 *	@brief			タイマ初期化処理
 *	@param			なし
 *	@return			G_TRUE(1):	初期化処理成功
 *	@return			G_FALSE(0):	初期化処理失敗
 *	@par			description
 *					本関数は、GEInitEvent内で呼び出される。タイマイベントを
 *					を発行するために必要な初期化処理をここで行う。
 *					Windows版では、ウィンドウ生成時にWM_TIMERタイマイベント
 *					を発行しているため、ここでは無処理としている。
 */
GInt16	GPIInitTimer(void)
{
	GInt32 nResult;					/* タイマ設定戻り値	*/
	struct sigaction	act;		/* シグナル			*/
	struct itimerval	value;		/* タイマ			*/

	/* シグナルハンドラでスレッドを起床するためのセマフォを初期化 */
	nResult = sem_init( &checkTimerSync, 0, 0 );
	if(nResult != 0) {
		perror("sem_init(checkTimerSync)");
		return G_FALSE;
	}

	/* Genifaのタイマーチェック用スレッド作成 */
	nResult = pthread_create(&checkTimerThread, NULL, CheckTimerProc, NULL);
	if(nResult != 0) {
		perror("pthread_create(CheckTimerProc)");
	}

	/* シグナルハンドラの初期化 */
	act.sa_handler = TimerSigHandler;
	act.sa_flags = 0;
	sigemptyset(&act.sa_mask);
	nResult = sigaction(SIGALRM, &act, NULL);	/* SIGALRM=タイマーシグナル */
	if(nResult != 0) {
		perror("sigaction(SIGALRM)");
		return G_FALSE;
	}

	/* タイマの初期化 */
	value.it_value.tv_sec = 0;
	value.it_value.tv_usec = 10 * 1000;		/* ★割り込み周期は10ms間隔★ */
	value.it_interval = value.it_value;
	nResult = setitimer(ITIMER_REAL, &value, NULL);
	if(nResult != 0) {
		perror("setitimer(ITIMER_REAL)");
		return G_FALSE;
	}

	/* タイマー設定用ミューテックスを生成 */
	nResult = pthread_mutex_init(&mutexTimer, NULL);
	if(nResult != 0) {
		perror("pthread_mutex_init(mutexTimer)");
		return G_FALSE;
	}

	/* 正常終了 */
	return G_TRUE;
}

/*---------------------------------------------------------------------------
     GPIQuitTimer
---------------------------------------------------------------------------*/
/*!
 *	@brief			タイマ関係終了処理
 *	@param			なし
 *	@return			G_FALSE(0):	終了処理
 *	@par			description
 *					本関数は、GEQuitEvent内で呼び出される関数である。
 */
GInt16	GPIQuitTimer(void)
{
	/* OSリソース(mutex)を破棄 */
	(void)pthread_mutex_destroy(&mutexTimer);
	(void)sem_destroy(&checkTimerSync);
	
	return G_FALSE;
}


/*---------------------------------------------------------------------------
      GPIGetTimerSemaphore
---------------------------------------------------------------------------*/
/*!
 *	@brief			タイマ操作用セマフォ(ミューテックス)を取得
 *	@param[in]		lTimeOut	GInt32	タイムアウト時間[ms](-1:タイムアウト無し)
 *	@return			G_TRUE(1):	取得成功
 *	@par			description
 *					本関数は、GENIFA内部に持つタイマイベント管理テーブルに
 *					アクセスする前に呼び出される
 */
GInt16 GPIGetTimerSemaphore( GInt32 lTimeOut )
{
	GInt32 nResult;

	/* タイマー用のmutexをロック */
	nResult = pthread_mutex_lock(&mutexTimer);
	if(nResult != 0) {
		/* タイムアウト以外のエラーが発生した場合はアボート関数をコール */
		GABORTERROR(1,GERROR_BAD_WAIT_EVENT_SEM);
		return G_FALSE;
	}
	
	/* 正常終了 */
	return G_TRUE;
}

/*---------------------------------------------------------------------------
      GPIReleaseTimerSemaphore
---------------------------------------------------------------------------*/
/*!
 *	@brief			タイマ操作用セマフォ(ミューテックス)を解放
 *	@param			なし
 *	@return			G_TRUE(1):	解放成功
 *	@par			description
 *					本関数は、GENIFA内部に持つタイマイベント管理テーブル
 *					にアクセスした後に呼び出される。
 */
GInt16 GPIReleaseTimerSemaphore( void )
{
	GInt32 nResult;

	/* イベントキュー用のmutexをアンロック */
	nResult = pthread_mutex_unlock(&mutexTimer);
	if(nResult != 0) {
		GABORTERROR(1,GERROR_BAD_DELETE_EVENT_SEM);
		return G_FALSE;
	}
	
	/* 正常終了 */
	return G_TRUE;
}


/*---------------------------------------------------------------------------
     GPISetSystemTime
---------------------------------------------------------------------------*/
/*!
 *	@brief			システム時間設定処理
 *	@param[in]		pSystemTime		GSysTemTime		システム時刻構造体へのポインタ
 *	@return			G_TRUE(1):	処理成功
 *	@par			description
 *					本関数は、GESetSystemTimet内で呼び出される。
 *					通常はシステム時刻を登録する時に使用されるが
 *					Linux版でシステム時刻の書き換えは行わない。
 */
GInt16	GPISetSystemTime(GSystemTime *pSystemTime)
{
	/* 	正常終了 */
	return G_TRUE;
}

/*---------------------------------------------------------------------------
     GPIGetSystemTime
---------------------------------------------------------------------------*/
/*!
 *	@brief			システム時間取得処理
 *	@param[out]		pSystemTime		GSysTemTime		システム時刻構造体へのポインタ
 *	@return			G_TRUE(1):	処理成功
 *	@return			G_FALSE(0):	処理失敗
 *	@par			description
 *					本関数は、GEGetSystemTimet内で呼び出される。
 *					システム時刻を取得する時に使用される。
 *					GENIFA内部でタイマイベントを発行する時の経過時間を
 *					確認するときに使用する。
 */
GInt16	GPIGetSystemTime(GSystemTime *pSystemTime)
{
	struct timeval tNow;
	long long msec;
	GInt32 nResult;

	/* システム時間を取得 */
	nResult = gettimeofday(&tNow, NULL);
	if(nResult != 0) {
		return G_FALSE;
	}

	/* 秒とμ秒で帰ってくるのでそれをmsecに換算 */
	msec = (tNow.tv_sec * 1000) + (tNow.tv_usec / 1000);

	/* システム時刻を戻り値に設定 */
	memcpy(pSystemTime, &msec, sizeof(GSystemTime));

	/* 	正常終了 */
	return G_TRUE;
}

