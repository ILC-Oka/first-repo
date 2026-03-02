/* ========================================================================= */
/*
// 	@(h) NS_StartSysTool.c
//	Launcher for NS Series
//	Auther : S.nakata (2008.08.19)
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

/* 変数 */
extern char **_environ;
static char *argv_systool[]  = { "calib_analog_tp", 0 };
static char *load_systool[]	= { "/fr0/run/calib_analog_tp", 0};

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
* @note. 2008.08.19 [NSV810]NS15対応時新規作成
*/
int NS_StartSysTool( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	error_code	ec          = 0;			/* 戻り値 */
	void 		*mod_exec	= NULL;			/* モジュールロード用 */
	u_int32 	mode=0,color=0;
	u_int16 	type_lang=0, attr_rev=0;
	char		cHWver;						/* ﾊｰﾄﾞｳｪｱﾊﾞｰｼﾞｮﾝ	*/
	FILE 		*extprog_lst=NULL;			/* ファイルポインタ */

	if(!pHandle) {
		return -1;
	}
	/****************************************************/
	/* データトレースロード（GZ圧縮されていること考慮）	*/
	/****************************************************/
	ec = _os_load(load_systool[0], &pHandle->mh_SysTool, &mod_exec,
						(S_IREAD), &type_lang, &attr_rev, color);
LAUNCH_TRACE("<<< NS_StartSysTool _os_load  ec=%d\n", ec );
	if( ec != SUCCESS ){
		return (NS_SYSTOOL_LOAD_FAILURE);
	}

	/****************************************************/
	/* ﾃﾞｰﾀﾄﾚｰｽ起動 									*/
	/****************************************************/
//	ec = _os_exec (	_os_fork,
//					128,			/* RUNﾌのﾌﾟﾗｲｵﾘﾃｨは128 */
//					3,				/* 通常3 */
//					argv_systool[0],	/* ﾓｼﾞｭｰﾙ名 */
//					argv_systool,		/* 起動引数 */
//					_environ,		/* 環境ﾎﾟｲﾝﾀﾘｽﾄのﾎﾟｲﾝﾀ */
//					0,				/* ｽﾀｯｸ割り当てｻｲｽﾞ(0=ﾃﾞﾌｫﾙﾄ) */
//					&pHandle->pid_SysTool,		/* ﾌﾟﾛｾｽID */
//					0,				/* 0=言語無関係 */
//					0);				/* 0=親ﾌﾟﾛｾｽ無し */
	if( ec != SUCCESS ){
		return NS_SYSTOOL_START_FAILURE;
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
* @note. 2008.08.19 [NSV810]NS15対応時新規作成
*/
void NS_EndSysTool( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	error_code	ec          = 0;			/* 戻り値 */
	u_int16 	type_lang	= 0;
	int 		count		= 0;
	pr_desc	pppd_desc;
	char		cResolution = 0;			/* 解像度(SVGAとそれ以外の識別用) */

	if(!pHandle) {
		return ;
	}
	/* プロセスが残っていたらすべて終了させる */

	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_SysTool, &pppd_desc, &count );
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_SysTool,SIGQUIT);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}

	/****************************************************/
	/* モジュールをUNLOADする							*/
	/****************************************************/
	ec=_os_unlink(pHandle->mh_SysTool);

	pHandle->pid_SysTool=0;		/* ﾗﾝのﾌﾟﾛｾｽID初期化 */
}

