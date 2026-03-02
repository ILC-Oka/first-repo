/* ========================================================================= */
/*
// 	@(h) NS_StartRun.c
//	Launcher for NS Series
//	Auther : S.nakata (2005.09.28)
*/

/* Include File */
//#include <const.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "../commonLib/Include/maui_dummy.h"
#include "./PROCESS.h"
//#include <process.h>
//#include <events.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <memory.h>
#include <os9_modes.h>

#include "apt2api.h"	/* 解像度取得用 */
#include "ns_launch.h"

/* 変数 */
extern char **_environ;
#ifdef _LINUX
static char *argv_run[]    = {"/fr0/run/nsv80_linux", NULL};
static char *argv_trend[]  = {"/fr0/run/trendproc", NULL};
#else
static char *argv_run[]    = { 0, 0 };
static char *argv_trend[]  = { "trendproc", 0 };
#endif

/*[NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応 2008.04.25*/
static	short	gsFirstRunStart = 1;
short	getFirstRunStart()				{return(gsFirstRunStart);}
void	setFirstRunStart(short sVal)	{gsFirstRunStart = sVal;}

/**
 * SetEventMemory_TR関数の説明 \n
 * TR_Writeﾓｼﾞｭ-ﾙを使用して$TRに値を書き込む
 * @return	short	0		- 成功
 *					0以外	- エラー \n
 * @note	2008.04.25	新規作成	[NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応
 */

static	short	SetEventMemory_TR(void)
{
	int		ret = 0;
	char	workBuf[256] = {0};
	/*定数設定	AreaCheck.cより*/
	const	short	cntsSetAddrA	= 1950;		/*ｱﾄﾞﾚｽ-1	ﾎﾟｰﾄA接続状態*/
	const	short	cntsSetAddrB	= 1951;		/*ｱﾄﾞﾚｽ-2	ﾎﾟｰﾄB接続状態*/
	const	short	cntsSetValue	= 3;		/*設定値	ﾎﾟｰﾄ未接続状態*/
	/*ｱﾄﾞﾚｽ-1への書き込みｺﾏﾝﾄﾞ編集*/
//==================================================
//NSV3 porting : path correction for TR_Write
//==================================================
#ifndef _LINUX		
	sprintf(workBuf, "TR_Write %d %d", cntsSetAddrA, cntsSetValue);
#else
	sprintf(workBuf, "/fr0/fgw/TR_Write %d %d", cntsSetAddrA, cntsSetValue);
#endif
	/*ｱﾄﾞﾚｽ-1への書き込み実行*/
	if (0 != (ret = system(workBuf))) {
		return(-1);
	}
	/*ｱﾄﾞﾚｽ-2への書き込みｺﾏﾝﾄﾞ編集*/
//==================================================
//NSV3 porting : path correction for TR_Write
//================================================== 
#ifndef _LINUX		
	sprintf(workBuf, "TR_Write %d %d", cntsSetAddrB, cntsSetValue);
#else
	sprintf(workBuf, "/fr0/fgw/TR_Write %d %d", cntsSetAddrB, cntsSetValue);
#endif
	/*ｱﾄﾞﾚｽ-2への書き込み実行*/
	if (0 != (ret = system(workBuf))) {
		return(-2);
	}
	return(0);
}

/* ========================================================================= */
/**
* NS本体ラン起動処理 \n
* NS本体ラン関連モジュール(TrendProc,Run/Run_ns5)を起動する
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(未使用)
* @param	 int            nFunc	:関数ファンクション(未使用)
*
* @return	  0   : 正常終了\n
* @return	200   : TrendProc起動失敗\n
* @return	201   : NS本体ラン起動失敗
* @todo 1.	2008.04.25	[NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応	ﾗﾝ初回起動時に$TR1902,1903に値を書き込む
*
*/
int NS_StartRun( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	char		cResolution = 0;			/* 解像度(NS5とそれ以外の識別用) */
	error_code	ec          = 0;			/* 戻り値 */
	int32 ret1 = 0, pid_child1 = 0;
	int32 ret2 = 0, pid_child2 = 0;

	if(!pHandle) {
		return -1;
	}
	/* QVGA画面の時はNS5、それ以外はNS12,10,8のﾓｼﾞｭｰﾙ名を設定する */
	cResolution = getResolution();
	if( cResolution == 'Q' ){
#ifdef _LINUX
		/* Unchanged */
#else
		argv_run[0] ="run_ns5";
#endif
	}else{
#ifdef _LINUX
		/* Unchanged */
#else
		argv_run[0] ="run";
#endif
	}
	/*todo 1. [NSV700M] 2008.04.25*/
	/*ﾗﾝ初回起動ﾁｪｯｸ*/
	if (getFirstRunStart()) {
		/*初回起動時に、$TR1950,1951に値(3)設定*/
		SetEventMemory_TR();
		/*初回起動ﾌﾗｸﾞOFF*/
		setFirstRunStart(0);
	}

#ifdef _LINUX
	/* Before we could start RUN process, kill and restart makedatamod and crpoc.
	 * Run the shell script which does this job. */

	//sleep(3); //Give time for the shell script commands to execute.TBD

	/* Invoke trendproc. */
    if((pid_child1 = fork()) == 0)
    {
    	pHandle->pid_run[0] = getpid();
    	printf("\nIn trendproc process, id = %d\n", pHandle->pid_run[0]);
#ifdef NB_V1
    	ret1 = execl(/*argv_trend[0]*/"/fr0/run/trendproc", "trendproc", NULL);
#else
		ret1 = execl(/*argv_trend[0]*/"/fr0/run/trendproc", NULL);
#endif
    	if(-1 == ret1)
    	{
    		printf("trendproc failed ------\n");
    		return NS_TRENDPROC_START_FAILURE;
    	}

    } else {
    }
    usleep(100*1000);
	/* Invoke RUN process */
    if((pid_child2 = fork()) == 0)
    {
    	int ret1 = 0, pid_child1 = 0;
		pHandle->pid_run[1] = getpid();
		printf("\nIn nvs process id = %d\n", pHandle->pid_run[1]);
#ifdef NB_V1
		ret1 = execl(/*argv_run[0]*/"/fr0/run/nsv80_linux", "nsv80_linux", NULL); //first argument is filename.
#else
		ret1 = execl(/*argv_run[0]*/"/fr0/run/nsv80_linux", NULL); //first argument is filename.
#endif
		if(-1 == ret1)
		{
			printf("execl failed------\n");
			return NS_RUN_START_FAILURE;
		}
    } else {
        printf("\nIn NS_Launch process id = %d\n", getpid());
    }


#else
	/****************************************************/
	/* TrendProc起動 									*/
	/****************************************************/
	ec = _os_exec (	_os_fork,
					32,				/* TrendProcのﾌﾟﾗｲｵﾘﾃｨは32 */
					3,				/* 通常3 */
					argv_trend[0],	/* TrendPorcのﾓｼﾞｭｰﾙ名 */
					argv_trend,		/* TrendPorcの起動引数 */
					_environ,		/* 環境ﾎﾟｲﾝﾀﾘｽﾄのﾎﾟｲﾝﾀ */
					0,				/* ｽﾀｯｸ割り当てｻｲｽﾞ(0=ﾃﾞﾌｫﾙﾄ) */
					&pHandle->pid_run[0],		/* ﾌﾟﾛｾｽID */
					0,				/* 0=言語無関係 */
					0);				/* 0=親ﾌﾟﾛｾｽ無し */
	if( ec != SUCCESS ){
		return NS_TRENDPROC_START_FAILURE;
	}

	/****************************************************/
	/* RUN起動 											*/
	/****************************************************/

	ec = _os_exec (	_os_fork,
					128,			/* RUNﾌのﾌﾟﾗｲｵﾘﾃｨは128 */
					3,				/* 通常3 */
					argv_run[0],	/* ランのﾓｼﾞｭｰﾙ名 */
					argv_run,		/* ランの起動引数 */
					_environ,		/* 環境ﾎﾟｲﾝﾀﾘｽﾄのﾎﾟｲﾝﾀ */
					0,				/* ｽﾀｯｸ割り当てｻｲｽﾞ(0=ﾃﾞﾌｫﾙﾄ) */
					&pHandle->pid_run[1],		/* ﾌﾟﾛｾｽID */
					0,				/* 0=言語無関係 */
					0);				/* 0=親ﾌﾟﾛｾｽ無し */
	if( ec != SUCCESS ){
		return NS_RUN_START_FAILURE;
	}
#endif

	return SUCCESS;
}

/* ========================================================================= */
/**
* NS本体ラン終了処理 \n
* NS本体ラン関連モジュール終了後の後処理を行う。(情報初期化)
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(未使用)
* @param	 int            nFunc	:関数ファンクション(未使用)
*
* @return	 NONE
*
*/
void NS_EndRun( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	error_code	ec          = 0;			/* 戻り値 */
	int count=0;
	pr_desc	pppd_desc;
	int status = 0;

	if(!pHandle) {
		return ;
	}
	/* プロセスが残っていたらすべて終了させる */

#ifdef _LINUX

/* We're waiting for child termination through wait() in main(). */
	system("kill -QUIT `ps -eaf | grep -w trendproc | grep -v grep | awk '{print $2}' | xargs`");
	pHandle->pid_end = wait(&status);

#else
	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_run[0], &pppd_desc, &count );
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_run[0],SIGQUIT);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}
	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_run[1], &pppd_desc, &count );
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_run[1],SIGQUIT);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}
#endif
	pHandle->pid_run[0]=0;		/* ﾗﾝのﾌﾟﾛｾｽID初期化 */
	pHandle->pid_run[1]=0;		/* ﾗﾝのﾌﾟﾛｾｽID初期化 */
}

