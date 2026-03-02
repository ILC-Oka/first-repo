/* ========================================================================= */
/*
// 	@(h) NS_StartDataTrace.c
//	Launcher for NS Series
//	Auther : S.nakata (2008.02.21)
*/

/* Include File */
//#include <const.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "../commonLib/Include/maui_dummy.h"
//#include "../commonLib/Include/process_os9.h"
#include "./PROCESS.h"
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
static char *argv_trace[]    = {"/fr0/run/PDT_VGA",NULL};

/* ========================================================================= */
/**
* データトレース起動処理 \n
* データトレース関連モジュール(PDT_SVGA/PDT_VGA)を起動する
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(未使用)
* @param	 int            nFunc	:関数ファンクション(未使用)
*
* @return	  0   : 正常終了\n
* @return	200   : TrendProc起動失敗\n
*
* @todo 1. 2008.06.24 [NS15]ﾃﾞｰﾀﾄﾚｰｽXGA化対応
*/
int NS_StartDataTrace( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	//sleep(10);
	char		cResolution = 0;			/* 解像度(SVGAとそれ以外の識別用) */
	error_code	ec          = 0;			/* 戻り値 */
	char		szLoadName[64]="";			/* ﾛｰﾄﾞ名格納用ﾜｰｸ */
	int32 		ret2 = 0;
	int32 		pid_child2 = 0;

	if(!pHandle) {
		return -1;
	}
	/****************************************************/
	/* データトレースロード（GZ圧縮されていること考慮）	*/
	/****************************************************/
	/* SVGA画面の時はPDT_SVGA,それ以外は,PDT_VGAのモジュール名とする */
	/*todo 1. [NS15]ﾃﾞｰﾀﾄﾚｰｽXGA化対応*/
#ifndef _LINUX /* we don't consider resolutions for now. */
	cResolution = getResolution();
	if( cResolution == 'S' ){
		argv_trace[0] =LAUNCH_DATATRACE_SVGA;
		sprintf(szLoadName,"gzload %s%s.gz",DATATRACE_PATH,LAUNCH_DATATRACE_SVGA);
	} else if (cResolution == 'X') {
		argv_trace[0] =LAUNCH_DATATRACE_XGA;
		sprintf(szLoadName,"gzload %s%s.gz",DATATRACE_PATH,LAUNCH_DATATRACE_XGA);
	}else{
		argv_trace[0] =LAUNCH_DATATRACE_VGA;
		sprintf(szLoadName,"gzload %s%s.gz",DATATRACE_PATH,LAUNCH_DATATRACE_VGA);
	}
	system(szLoadName);
#endif
	/****************************************************/
	/* ﾃﾞｰﾀﾄﾚｰｽ起動 									*/
	/****************************************************/

#ifdef _LINUX
	/* Fork PLC data trace process */
    if((pid_child2 = fork()) == 0)
    {
    	int ret1 = 0, pid_child1 = 0;
		pHandle->pid_datatrace = getpid();
		printf("\n ------> In Start Data-trace process id = %d\n",/* pHandle->pid_run[1]*/getpid());
		ret1 = execl(/*argv_trace[0]*/"/fr0/run/PDT_VGA", NULL); //first argument is filename.
		if(-1 == ret1)
		{
			printf("execl failed------\n");
			return NS_DATATRACE_START_FAILURE;
		}
    } else {
        pHandle->pid_datatrace = getpid();
        printf("\n ------> In NS_Launch process id = %d\n", pHandle->pid_datatrace);
    }
#else
	ec = _os_exec (	_os_fork,
					128,			/* RUNﾌのﾌﾟﾗｲｵﾘﾃｨは128 */
					3,				/* 通常3 */
					argv_trace[0],	/* ﾓｼﾞｭｰﾙ名 */
					argv_trace,		/* 起動引数 */
					_environ,		/* 環境ﾎﾟｲﾝﾀﾘｽﾄのﾎﾟｲﾝﾀ */
					0,				/* ｽﾀｯｸ割り当てｻｲｽﾞ(0=ﾃﾞﾌｫﾙﾄ) */
					&pHandle->pid_datatrace,		/* ﾌﾟﾛｾｽID */
					0,				/* 0=言語無関係 */
					0);				/* 0=親ﾌﾟﾛｾｽ無し */
	if( ec != SUCCESS ){
		return NS_DATATRACE_START_FAILURE;
	}
#endif

	return SUCCESS;
}

/* ========================================================================= */
/**
* データトレース終了処理 \n
* データトレース関連モジュール終了後の後処理を行う。(情報初期化)
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(未使用)
* @param	 int            nFunc	:関数ファンクション(未使用)
*
* @return	 NONE
*
*/
void NS_EndDataTrace( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	error_code	ec          = 0;			/* 戻り値 */
	u_int16 	type_lang	= 0;
	int 		count		= 0;
	pr_desc	pppd_desc;
	char		cResolution = 0;			/* 解像度(SVGAとそれ以外の識別用) */
	int status = 0;
	if(!pHandle) {
		return ;
	}
	/* プロセスが残っていたらすべて終了させる */

#ifdef _LINUX
	/* we're waiting for child termination through wait() function in main(). */

#else
	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_datatrace, &pppd_desc, &count );

	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_datatrace,SIGQUIT);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}

#endif
	/****************************************************/
	/* モジュールをUNLOADする							*/
	/****************************************************/



	cResolution = getResolution();
	if( cResolution == 'S' )
	{
#ifdef	 _LINUX
		//unlink(LAUNCH_DATATRACE_SVGA);
		/* unlink() is deleting the executable itself. So not a suitable alternative for os_unload().
		 * As of now the end of PDT_VGA process is being ensured using wait().
		 */
#else
		_os_unload(LAUNCH_DATATRACE_SVGA, type_lang);
#endif
	}else{
#ifdef	 _LINUX
		//unlink(LAUNCH_DATATRACE_VGA);
#else
		os_unload(LAUNCH_DATATRACE_VGA, type_lang);
#endif
	}


	pHandle->pid_datatrace=0;		/* ﾗﾝのﾌﾟﾛｾｽID初期化 */
}

