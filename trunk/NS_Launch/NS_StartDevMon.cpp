/* ========================================================================= */
/*
// 	@(h) NS_StartDevMon.c
//	Launcher for NS Series
//	Auther : K.Mukaiyama (2008.07.18)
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
#include <memory.h>
#include <os9_modes.h>

#include "apt2api.h"	/* 解像度取得用 */
#include "ns_launch.h"

#ifdef NB_V1//暫定対応
#include <unistd.h>
#endif

/* 変数 */
extern char **_environ;
static char *argv_trace[]    = {0, 0, 0};

/* ========================================================================= */
/**
* ﾃﾞﾊﾞｲｽﾓﾆﾀ起動処理 \n
* ﾃﾞﾊﾞｲｽﾓﾆﾀ関連モジュール(PDT_XGA)を起動する
* ﾓｼﾞｭｰﾙはXGA版ﾃﾞｰﾀﾄﾚｰｽと共同
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(未使用)
* @param	 int            nFunc	:関数ファンクション(未使用)
*
* @return	  0   : 正常終了\n
* @return	200   : TrendProc起動失敗\n
*/
int NS_StartDevMon(PLAUNCH_HANDLE pHandle, int nParam, int nFunc)
{
	char		cResolution = 0;			/* 解像度(SVGAとそれ以外の識別用) */
	error_code	ec          = 0;			/* 戻り値 */
	char		szLoadName[64]="";			/* ﾛｰﾄﾞ名格納用ﾜｰｸ */

	if(!pHandle) {
		return -1;
	}
	/****************************************************/
	/*ﾃﾞﾊﾞｲｽﾓﾆﾀﾓｼﾞｭｰﾙ（GZ圧縮されていること考慮）		*/
	/****************************************************/
	/*ﾃﾞﾊﾞｲｽﾓﾆﾀはﾃﾞｰﾀﾄﾚｰｽと共同なので、ﾓｼﾞｭｰﾙ名はPDT_XGAとする*/
	cResolution = getResolution();
	if (cResolution == 'X') {
		argv_trace[0] = LAUNCH_DATATRACE_XGA;
		sprintf(szLoadName, "gzload %s%s.gz", DATATRACE_PATH, LAUNCH_DATATRACE_XGA);
	}
	else {
		/*XGA以外はｼｽﾃﾑﾒﾆｭｰのままなのでｴﾗｰを返す*/
		return NS_DEVICEMONITOR_START_FAILURE;
	}
	system(szLoadName);
	/****************************************************/
	/*起動引数編集										*/
	/****************************************************/
	/*起動引数 pdt_xga Kind No	*/
	/*		Kind:	0:ﾃﾞｰﾀﾄﾚｰｽ	*/
	/*				1:ﾃﾞﾊﾞｲｽﾓﾆﾀ	*/
	/*		No:	 	0:登録ﾓﾆﾀ	*/
	/*				1:連続ﾓﾆﾀ	*/
	/*				2:故障情報	*/
	/*				3:ｽｲｯﾁﾎﾞｯｸｽ	*/
	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ起動*/
	argv_trace[1] = LAUNCH_START_DEVICEMONITOR;
	/*表示画面設定*/
	if (FUNC_ID_SYS_SWITCHBOX == nFunc) {	/*ｽｲｯﾁﾎﾞｯｸｽ*/
		argv_trace[2] = LAUNCH_DEVMON_SCR_SWITCHBOX;
	}
	else {									/*登録ﾓﾆﾀ*/
		argv_trace[2] = LAUNCH_DEVMON_SCR_REGISTERED;
	}

#ifdef NB_V1//暫定対応:PDT_VGAの起動
	int32 		pid_child2 = 0;

	/* Fork PLC data trace process */
    if((pid_child2 = fork()) == 0)
    {
    	int ret1 = 0, pid_child1 = 0;
		pHandle->pid_datatrace = getpid();
		printf("\n ------> In Start Device-Monitor process id = %d\n",/* pHandle->pid_run[1]*/getpid());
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

#endif /* NB_V1(暫定対応) */

	/****************************************************/
	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ起動 									*/
	/****************************************************/
//	ec = _os_exec (	_os_fork,
//					128,			/* RUNﾌのﾌﾟﾗｲｵﾘﾃｨは128 */
//					3,				/* 通常3 */
//					argv_trace[0],	/* ﾓｼﾞｭｰﾙ名 */
//					argv_trace,		/* 起動引数 */
//					_environ,		/* 環境ﾎﾟｲﾝﾀﾘｽﾄのﾎﾟｲﾝﾀ */
//					0,				/* ｽﾀｯｸ割り当てｻｲｽﾞ(0=ﾃﾞﾌｫﾙﾄ) */
//					&pHandle->pid_datatrace,		/* ﾌﾟﾛｾｽID */
//					0,				/* 0=言語無関係 */
//					0);				/* 0=親ﾌﾟﾛｾｽ無し */
	if( ec != SUCCESS ){
		return NS_DEVICEMONITOR_START_FAILURE;
	}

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
void NS_EndDevMon(PLAUNCH_HANDLE pHandle, int nParam, int nFunc)
{
	error_code	ec          = 0;			/* 戻り値 */
	u_int16 	type_lang	= 0;
	int 		count		= 0;
	pr_desc		pppd_desc;
	char		cResolution = 0;			/* 解像度(SVGAとそれ以外の識別用) */

	if(!pHandle) {
		return ;
	}
	/* プロセスが残っていたらすべて終了させる */

	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_datatrace, &pppd_desc, &count );
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_datatrace,SIGQUIT);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}

	/****************************************************/
	/* モジュールをUNLOADする							*/
	/****************************************************/
	cResolution = getResolution();
	_os_unload(LAUNCH_DATATRACE_XGA, type_lang);

	pHandle->pid_datatrace=0;		/* ﾗﾝのﾌﾟﾛｾｽID初期化 */
}

