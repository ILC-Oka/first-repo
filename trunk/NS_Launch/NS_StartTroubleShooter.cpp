/* ========================================================================= */
/*
// 	@(h) NS_StartTroubleShooter.c
//	Launcher for NS Series
//	Auther : M.Sato (2010.09.23)
*/

/* Include File */
//#include <const.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "../commonLib/Include/maui_dummy.h"
#include "../commonLib/Include/Fgw/FgwProfile.h"
#include "./PROCESS.h"
//#include <process.h>
//#include <events.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <memory.h>
#include <os9_modes.h>

#include "apt2api.h"	/* 解像度取得用 */
#include "ns_launch.h"

/* 変数 */
extern char **_environ;
static char *argv_ts[]    = { 0, 0 };

/* ========================================================================= */
/**
 NEXトラブルシュータ起動処理 \n
 NEXトラブルシュータ関連モジュール(TS_VGA)を起動する

 @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
 @param	 int            nParam	:関数パラメータ(未使用)
 @param	 int            nFunc	:関数ファンクション(未使用)

 @return	  0   : 正常終了\n
 @return	200   : TrendProc起動失敗\n

 @note 1.	2010.09.23 [NSV850] NEXトラブルシュータ対応
*/
int NS_StartNexTS( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	int32 		pid_child2 = 0;
	FILE* extprog_lst;						/* 電源断時ファイル */
	char		cResolution = 0;			/* 解像度(SVGAとそれ以外の識別用) */
	error_code	ec          = 0;			/* 戻り値 */
	char		szLoadName[64]="";			/* ﾛｰﾄﾞ名格納用ﾜｰｸ */

	if(!pHandle) {
		return -1;
	}
	/****************************************************/
	/* NEXトラブルシュータロード（GZ圧縮されていること考慮）	*/
	/****************************************************/
	/* SVGA画面の時はPDT_SVGA,それ以外は,PDT_VGAのモジュール名とする */
	cResolution = getResolution();
	if( cResolution == 'S' ){
		argv_ts[0] =LAUNCH_NEX_TS_VGA;	/* SVGAの場合はVGAと同じモジュールを起動する。 */
	} else if (cResolution == 'X') {
		argv_ts[0] =LAUNCH_NEX_TS_VGA;	/* XGAの場合はVGAと同じモジュールを起動する。 */
	} else if( cResolution == 'Q' ){
		argv_ts[0] =LAUNCH_NEX_TS_QVGA;
	}else{
		argv_ts[0] =LAUNCH_NEX_TS_VGA;
	}
	sprintf(szLoadName,"gzload %s%s.gz",DATATRACE_PATH,argv_ts[0]);

	system(szLoadName);

	/****************************************************/
	/* NEXトラブルシュータ起動 									*/
	/****************************************************/


	if((pid_child2 = fork()) == 0)
	    {
	    	int ret1 = 0, pid_child1 = 0;
			pHandle->pid_datatrace = getpid();
			printf("\n ------> In Start Data-trace process id = %d\n",/* pHandle->pid_run[1]*/getpid());
			ret1 = execl(/*argv_trace[0]*/"/fr0/run/PTS_VGA", NULL); //first argument is filename.
			if(-1 == ret1)
			{
				printf("execl failed------\n");
				return NS_DATATRACE_START_FAILURE;
			}
	    } else {
	        pHandle->pid_datatrace = getpid();
	        printf("\n ------> In NS_Launch process id = %d\n", pHandle->pid_datatrace);
	    }
	/*ec = _os_exec (	_os_fork,
					16,				 ﾌﾟﾗｲｵﾘﾃｨは16(転送などが回らなくなるため、低めに設定。)
					3,				 通常3
					argv_ts[0],		 ﾓｼﾞｭｰﾙ名
					argv_ts,		 起動引数
					_environ,		 環境ﾎﾟｲﾝﾀﾘｽﾄのﾎﾟｲﾝﾀ
					0,				 ｽﾀｯｸ割り当てｻｲｽﾞ(0=ﾃﾞﾌｫﾙﾄ)
					&pHandle->pid_nexTS,		 ﾌﾟﾛｾｽID
					0,				 0=言語無関係
					0);				 0=親ﾌﾟﾛｾｽ無し
	if( ec != SUCCESS ){
		return NS_NEXTS_START_FAILURE;
	}*/

	/* NEXトラブルシュータ起動用ファイル作成 */
	extprog_lst=fopen( TS_EXECFILE, "w" );
	if( !extprog_lst ){
		return -1;
	}
	fclose( extprog_lst );
	WritePrivateProfileString( LAUNCH_SERVICES_KEY, LAUNCH_SERVICES_KEY, LAUNCH_NEX_TS_VGA, TS_EXECFILE );

	return SUCCESS;
}

/* ========================================================================= */
/**
 NEXトラブルシュータ終了処理 \n
 NEXトラブルシュータ関連モジュール終了後の後処理を行う。(情報初期化)

 @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
 @param	 int            nParam	:関数パラメータ(未使用)
 @param	 int            nFunc	:関数ファンクション(未使用)

 @return	NONE
 @note 1.	2010.09.23 [NSV850] NEXトラブルシュータ対応
*/
void NS_EndNexTS( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	error_code	ec          = 0;			/* 戻り値 */
	u_int16 	type_lang	= 0;
	int 		count		= 0;
	//pr_desc	pppd_desc;
	char		cResolution = 0;			/* 解像度(SVGAとそれ以外の識別用) */
	int status = 0;
	if(!pHandle) {
		return ;
	}
	pHandle->pid_end = wait(&status);
	/* プロセスが残っていたらすべて終了させる */
#if 0
	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_nexTS, &pppd_desc, &count );
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_nexTS,SIGQUIT);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}
#endif
	/****************************************************/
	/* モジュールをUNLOADする							*/
	/****************************************************/
	unlink( TS_EXECFILE );
	if( getResolution() == 'Q' ){
		_os_unload( LAUNCH_NEX_TS_QVGA, type_lang );
	}else{
		_os_unload( LAUNCH_NEX_TS_VGA, type_lang );
	}
	pHandle->pid_nexTS=0;		/* ﾗﾝのﾌﾟﾛｾｽID初期化 */
}

