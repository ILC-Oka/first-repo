/* ========================================================================= */
/*
// 	@(h) NS_StartPlcMon.c
//	Launcher for NS Series
//	Auther : S.Nakata (2005.09.28)
*/

/* Include File */
//#include <const.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
//#include <process.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "../commonLib/Include/maui_dummy.h"
#include "../commonLib/Include/Fgw/FgwProfile.h"
#include "./PROCESS.h"
//#include <events.h>
#include <signal.h>
#include <sys/types.h>
#include <memory.h>
#include <os9_modes.h>

#include "apt2api.h"
#include "ns_launch.h"

#define _DEBUG
#ifdef _DEBUG
#define LAUNCH_TRACE printf
#endif

/* 変数 */
/*
//////////////////////////////////////////////////////////////////////
(NSV7変更後）
＊内蔵は次の通り
ラダーモニタ
＜全て＞	plcmon
プロコン
＜全て＞	procon
＊外付けCFは次の通り
ラダーモニタ
＜日本語＞	plcmon_J
＜その他＞	plcmon_E	←英語のみに限定しないように
プロコン
＜日本語＞	procon_J
＜その他＞	procon_E	←英語のみに限定しないように
＜NS5専用＞ procon		←ロード名は、winmgr_NS5、procon_NS5でロードする
//////////////////////////////////////////////////////////////////////////
*/
extern char **_environ;
/* WinMgr用の起動名定義 */
static char *argv_winmgr[] = { "winmgr",0} ;

/* ラダーモニタ用の起動名定義 */
static char *argv_plcmon[] 		= { "",			"1",	0} ;	/* 起動用ワーク */

static char *argv_plcmon_J[] 	= { "plcmon",	"1",	0} ;	/* 内蔵用定義(NSV700より日英同じ) */
static char *argv_plcmon_E[] 	= { "plcmon",	"1",	0} ;	/* 内蔵用定義(NSV700より日英同じ) */

static char *argv_plcmon_J_CF[] = { "plcmon_J",	"0",	0} ;	/* CF用定義 */
static char *argv_plcmon_E_CF[] = { "plcmon_E",	"0",	0} ;	/* CF用定義 */

/* プロコン用の起動名定義 */
static char *argv_procon[] 			= { "",  	   "0","0","0",0} ;	/* 起動用ワーク */

static char *argv_procon_CS_J[] 	= { "procon",  "0","0","1",0} ;	/* 内蔵用定義(NSV700より日英同じ) */
static char *argv_procon_CS_E[] 	= { "procon",  "0","0","1",0} ;	/* 内蔵用定義(NSV700より日英同じ) */
static char *argv_procon_C_J[] 		= { "procon",  "1","0","1",0} ;	/* 内蔵用定義(NSV700より日英同じ) */
static char *argv_procon_C_E[] 		= { "procon",  "1","0","1",0} ;	/* 内蔵用定義(NSV700より日英同じ) */

static char *argv_procon_CS_J_CF[] 	= { "procon_J","0","0","0",0} ;	/* CF用 CS J定義 */
static char *argv_procon_CS_E_CF[] 	= { "procon_E","0","0","0",0} ;	/* CF用 C  J定義 */
static char *argv_procon_C_J_CF[] 	= { "procon_J","1","0","0",0} ;	/* CF用 CS E定義 */
static char *argv_procon_C_E_CF[] 	= { "procon_E","1","0","0",0} ;	/* CF用 CS E定義 */

static char *argv_procon_CS_CF_NS5[]= { "procon",  "0","0","0",0} ;	/* CF用NS5 CS定義 */
static char *argv_procon_C_CF_NS5[] = { "procon",  "1","0","0",0} ;	/* CF用NS5 C定義 */

/* ラダーモニタロード用名称定義 */
static char *load_plcmon[] 		= { "winmgr",  "plcmon",   "grep", "procs", "procon", 0};
static char *load_plcmon_J[] 	= { "winmgr",  "plcmon_J", "grep", "procs", "procon_J", 0};
static char *load_plcmon_E[] 	= { "winmgr",  "plcmon_E", "grep", "procs", "procon_E", 0};

/* プロコンロード用名称定義 */
static char *load_procon[] 		= { "winmgr",  "grep", "procs", "procon",    0};
static char *load_procon_J[] 	= { "winmgr",  "grep", "procs", "procon_J",	 0};
static char *load_procon_E[] 	= { "winmgr",  "grep", "procs", "procon_E",  0};

static char *load_procon_J_NS5[]= { "winmgr_NS5", "grep", "procs", "procon_NS5", 0};
static char *load_procon_E_NS5[]= { "winmgr_NS5", "grep", "procs", "procon_NS5", 0};

/* ========================================================================= */
/**
* ラダーモニタ起動処理 \n
* ラダーモニタ関連モジュール(winmgr,plcmon,procon)の起動する。
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(言語番号)
* @param	 int            nFunc	:関数ファンクション(起動ID 2,3,6,7)
*
* @return	  0   : 正常終了\n
* @return	114   : winmgrロード失敗\n
* @return	115   : plcmonロード失敗\n
* @return	 -1   : ﾊﾟﾗﾒｰﾀ異常
* @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化
*
*/
int NS_StartPlcMon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc )
{
	error_code	ec          = 0;			/* 戻り値 */
	void 		*mod_exec	= NULL;			/* モジュールロード用 */
	u_int32 	mode=0,color=0;
	u_int16 	type_lang=0, attr_rev=0;
	char		cHWver;						/* ﾊｰﾄﾞｳｪｱﾊﾞｰｼﾞｮﾝ	*/
	FILE 		*extprog_lst=NULL;			/* ファイルポインタ */
	int			i;
	char		szLoadPath[255]="";
	int			nService=0;
	int32 ret1 = 0, pid_child1 = 0;
	/****************************************************/
	/* 初期検査 										*/
	/****************************************************/
	if(!pHandle) {
		return -1;
	}
#ifndef _LINUX
	cHWver = getHWver();
	/****************************************************/
	/* ラダーモニタ＆プロコンモジュールロード			*/
	/****************************************************/
	for(i=0;i<PLCMON_MOD_NUM;i++){

		if( !load_plcmon_J[i] || !load_plcmon_E[i]) {
			break;
		}
		if ( cHWver == '1' ){			/* V1ハードの場合は、CFからV1パスのものを起動 */
			if( i<4 ) {
				strcpy(szLoadPath,LDRMT_CF_PATH_V1);	/* winmgr,ldrmt,procs,grepは、ldrmtﾌｫﾙﾀﾞ */
			} else {
				strcpy(szLoadPath,PROCON_CF_PATH_V1);	/* proconは、ﾌﾟﾛｺﾝﾌｫﾙﾀﾞ */
			}
			nService=1;
		} else {						/* V2ハードの場合、ﾗﾀﾞｰﾓﾆﾀ内臓とCFのものを区別して起動 */
			if( nFunc == FUNC_ID_CF_PLCMON || nFunc == FUNC_ID_CF_PLCMON_ENG ) {
				if( i<4 ) {
					strcpy(szLoadPath,LDRMT_CF_PATH_V2);	/* winmgr,ldrmt,procs,grepは、ldrmtﾌｫﾙﾀﾞ */
				} else {
					strcpy(szLoadPath,PROCON_CF_PATH_V2);	/* proconは、ﾌﾟﾛｺﾝﾌｫﾙﾀﾞ */
				}
				nService=1;
			} else {										/* 内蔵されたﾗﾀﾞｰﾓﾆﾀ起動 */
				strcpy(szLoadPath,LDRMT_SYS_PATH_V2);
				nService=2;
			}
		}
		if( nParam == LANG_JAPAN ) {		/* 日本語版ラダーモニタロード */
			if ( nService==1 ){			/* CF起動の場合は、_J付きファイル名で起動 */
				strcat(szLoadPath,load_plcmon_J[i]);
			} else {
				strcat(szLoadPath,load_plcmon[i]);
			}
		} else {					/* 英語版ラダーモニタ起動 */
			if ( nService==1 ){		/* CF起動の場合は、_E付きファイル名で起動 */
				strcat(szLoadPath,load_plcmon_E[i]);
			} else {
				strcat(szLoadPath,load_plcmon[i]);
			}
		}
		ec = _os_load(szLoadPath, &pHandle->mh_plcmon[i], &mod_exec,
		(S_IREAD), &type_lang, &attr_rev, color);
LAUNCH_TRACE("<<< NS_StartPlcMon _os_load szLoadPath[%s], ec=%d\n", szLoadPath,ec );
		if( ec != SUCCESS ){
			return (NS_WINMGR_LOAD_FAILURE+i);
		}
	}
#endif
	/****************************************************/
	/* winmgr,LadderMonitor起動 						*/
	/****************************************************/
#ifndef _LINUX
//	ec = _os_exec (_os_fork, 0, 3, argv_winmgr[0], argv_winmgr,
//					_environ, 0, &pHandle->pid_plcmon[0], 0, 0);
LAUNCH_TRACE("<<< NS_StartPlcMon _os_exec argv_winmgr[%s], ec=%d\n", argv_winmgr[0],ec );
	if( ec != SUCCESS ){
		return NS_WINMGR_START_FAILURE;
	}
	//tsleep( 100 );	/* Wait *///[NSV3 Porting] :: added usleep
	usleep(100);
	if( nParam == LANG_JAPAN ) {		/* 日本語版ラダーモニタ起動 */
		if( nService == 2 ) {		/* 内蔵起動 */
			argv_plcmon[0] = argv_plcmon_J[0];
			argv_plcmon[1] = argv_plcmon_J[1];
		} else {					/* CF起動 */
			argv_plcmon[0] = argv_plcmon_J_CF[0];
			argv_plcmon[1] = argv_plcmon_J_CF[1];
		}
	} else {						/* 英語版ラダーモニタ起動 */
		if( nService == 2 ) {		/* 内蔵起動 */
			argv_plcmon[0] = argv_plcmon_E[0];
			argv_plcmon[1] = argv_plcmon_E[1];
		} else {					/* CF起動 */
			argv_plcmon[0] = argv_plcmon_E_CF[0];
			argv_plcmon[1] = argv_plcmon_E_CF[1];
		}
	}
//	ec = _os_exec (_os_fork, 0, 3, argv_plcmon[0], argv_plcmon,
//					_environ, 0, &pHandle->pid_plcmon[1], 0, 0);
LAUNCH_TRACE("<<< NS_StartPlcMon _os_exec argv_plcmon[%s][%s], ec=%d\n", argv_plcmon[0],argv_plcmon[1],ec );
	if( ec != SUCCESS ){
		return NS_PLCMON_START_FAILURE;
	}
#else
	system("/fr0/run/Plcmon");
#ifndef _LINUX
    if((pid_child1 = fork()) == 0)
    {
    	pHandle->pid_plcmon[0] = getpid();
    	printf("\nIn plcmon process, id = %d\n", pHandle->pid_plcmon[0]);
    	ret1 = execl(/*argv_trend[0]*/"/fr0/run/Plcmon", NULL);
    	if(-1 == ret1)
    	{
    		printf("plcmon failed ------\n");
    		return NS_PLCMON_START_FAILURE;
    	}
    } else {
    }
#endif
#endif
	/* ラダーモニタ起動用ファイル作成 */
	extprog_lst=fopen(RESTART_START_FILE,"w");
	if( !extprog_lst ){
		return -1;
	}
	fclose(extprog_lst);
	if( nService==1 || nService==2 ) {
		if( nParam == LANG_JAPAN ) {							/* 起動するﾗﾀﾞｰﾓﾆﾀ名 */
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_SERVICES_KEY, LAUNCH_PLCMON_J, RESTART_START_FILE );
		} else {
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_SERVICES_KEY, LAUNCH_PLCMON_E, RESTART_START_FILE );
		}
		if( nService==1 ) {									/* 起動ﾊﾟｽ */
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_PATH_KEY, LDRMT_CF_PATH_V2, RESTART_START_FILE );
		} else {
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_PATH_KEY, LDRMT_SYS_PATH_V2, RESTART_START_FILE );
		}
	}

	return SUCCESS;
}

/* ========================================================================= */
/**
* ラダーモニタ終了処理 \n
* ラダーモニタ関連モジュール終了後の後処理を行う。\n
* ロードしたモジュール(winmgr,plcmon,procon)をアンロードする。
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(未使用)
* @param	 int            nFunc	:関数ファンクション(未使用)
*
* @return	 NONE
* @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化
*
*/
void NS_EndPlcMon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	error_code	ec          = 0;			/* 戻り値 */
	int i;
	int count=0;
	pr_desc	pppd_desc;

	/****************************************************/
	/* 初期検査 										*/
	/****************************************************/
	if(!pHandle) {
		return ;
	}
	//===============================================================
	//[NSV3 Porting]:: child termination will be taken care by wait()
	//===============================================================
#ifndef _LINUX //NSV3 Porting:: child termination will be taken care by wait() function in main()
	/* プロセスが残っていたらすべて終了させる */
//#if 0
	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_plcmon[0], &pppd_desc, &count );
//LAUNCH_TRACE("WinMgr _os_gprdsc ec=%d,id=%d,pHandle->p_pid=%d,%d\n",ec,pHandle->pid_plcmon[0],pppd_desc.p_pid,pHandle->p_pid);
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_plcmon[0],SIGQUIT);
//LAUNCH_TRACE("WinMgr kill id=%d,ec=%d\n",pHandle->pid_plcmon[0],ec);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}
	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_plcmon[1], &pppd_desc, &count );
//LAUNCH_TRACE("PlcMon _os_gprdsc ec=%d,id=%d,pHandle->p_pid=%d,%d\n",ec,pHandle->pid_plcmon[1],pppd_desc.p_pid,pHandle->p_pid);
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_plcmon[1],SIGQUIT);
//LAUNCH_TRACE("PlcMon kill id=%d,ec=%d\n",pHandle->pid_plcmon[1],ec);//[NSV3 Porting]
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}

	/****************************************************/
	/* モジュールをUNLINKする							*/
	/****************************************************/
	/* ラダーモニタ起動ファイル削除 */
	unlink(RESTART_START_FILE);
	/* ラダーモニタ関連モジュールアンロード */
	for(i=0;i<PLCMON_MOD_NUM;i++){
		if( pHandle->mh_plcmon[i] ) {
			ec=_os_unlink(pHandle->mh_plcmon[i]);
			pHandle->mh_plcmon[i]=NULL;
		}
	}
#endif
	pHandle->pid_plcmon[0]=0;		/* WinMgrのﾌﾟﾛｾｽID初期化 */
	pHandle->pid_plcmon[1]=0;		/* PlcMonのﾌﾟﾛｾｽID初期化 */
}

/* ========================================================================= */
/**
* プロコン起動処理 \n
* プロコン関連モジュール(winmgr,procon)の起動及び、必要なモジュールを\n
* (grep,procs)をロードする。
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(言語番号)
* @param	 int            nFunc	:関数ファンクション(起動ID 4,5,6,7,10,11,12,13)
*
* @return	  0   : 正常終了\n
* @return	114   : winmgrロード失敗\n
* @return	116   : proconロード失敗\n
* @return	210   : winmgr起動失敗\n
* @return	211   : procon起動失敗
* @return	 -1   : ﾊﾟﾗﾒｰﾀ異常
* @note 2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化
*/
int NS_StartProcon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc )
{
	error_code	ec          = 0;			/* 戻り値 */
	void 		*mod_exec	= NULL;			/* モジュールロード用 */
	u_int32 	mode=0,color=0;
	u_int16 	type_lang=0, attr_rev=0;
	char		cHWver;						/* ﾊｰﾄﾞｳｪｱﾊﾞｰｼﾞｮﾝ	*/
	FILE 		*extprog_lst=NULL;			/* ファイルポインタ */
	int			i;
	char		szLoadPath[255];
	int			nService=0;
	char		cResolution = 0;			/* 解像度(NS5とそれ以外の識別用) */

	/****************************************************/
	/* 初期検査 										*/
	/****************************************************/
	if(!pHandle) {
		return -1;
	}
	cHWver = getHWver();
	cResolution = getResolution();
	/****************************************************/
	/* ラダーモニタ＆プロコンモジュールロード			*/
	/****************************************************/
	for(i=0;i<PLCMON_MOD_NUM;i++){

		if( !load_procon_J[i] || !load_procon_E[i]) {
			break;
		}
		if ( cHWver == '1' ){			/* V1ハードの場合は、CFからV1パスのものを起動 */
			strcpy(szLoadPath,PROCON_CF_PATH_V1);	/* winmgr,ldrmt,procs,grep,proconは、proconﾌｫﾙﾀﾞ */
			nService=1;
		} else {
			if( (nFunc == FUNC_ID_CF_PROCON_CS) || (nFunc == FUNC_ID_CF_PROCON_CS_ENG) ||
				(nFunc == FUNC_ID_CF_PROCON_C)  || (nFunc == FUNC_ID_CF_PROCON_C_ENG) ) {
				strcpy(szLoadPath,PROCON_CF_PATH_V2);	/* CFﾌﾟﾛｺﾝ起動 */
				nService=1;
			} else {
				strcpy(szLoadPath,PROCON_SYS_PATH_V2);	/* 内蔵ﾌﾟﾛｺﾝ起動 */
				nService=2;
			}
		}
		if( nParam == LANG_JAPAN ) {	/* 日本語版ラダーモニタロード */
			if( cResolution == 'Q' ){		/* NS5専用ロード */
				strcat(szLoadPath,load_procon_J_NS5[i]);
			} else {
				if( nService==1 ) {			/* CF起動の場合 _J付きファイル名で起動 */
					strcat(szLoadPath,load_procon_J[i]);
				} else {					/* 内蔵起動の場合 ファイル名で起動 */
					strcat(szLoadPath,load_procon[i]);
				}
			}
		} else {							/* 英語版ラダーモニタ起動 */
			if( cResolution == 'Q' ){		/* NS5専用ロード */
				strcat(szLoadPath,load_procon_E_NS5[i]);
			} else {
				if( nService==1 ) {			/* CF起動の場合 _J付きファイル名で起動 */
					strcat(szLoadPath,load_procon_E[i]);
				} else {					/* 内蔵起動の場合 ファイル名で起動 */
					strcat(szLoadPath,load_procon[i]);
				}
			}
		}
		ec = _os_load(szLoadPath, &pHandle->mh_plcmon[i], &mod_exec,
						(S_IREAD), &type_lang, &attr_rev, color);
LAUNCH_TRACE("<<< NS_StartProcon _os_load szLoadPath[%s], ec=%d\n", szLoadPath,ec );
		if( ec != SUCCESS ){
			return (NS_WINMGR_LOAD_FAILURE+i);
		}
	}
	/****************************************************/
	/* winmgr,procon起動 								*/
	/****************************************************/
//	ec = _os_exec (_os_fork, 0, 3, argv_winmgr[0], argv_winmgr,
//					_environ, 0, &pHandle->pid_plcmon[0], 0, 0);
LAUNCH_TRACE("<<< NS_StartProcon _os_exec argv_winmgr[%s], ec=%d\n", argv_winmgr[0],ec );
	if( ec != SUCCESS ){
		return NS_WINMGR_START_FAILURE;
	}
	//tsleep( 100 );	/* Wait *///[NSV3 Porting] :: added usleep
	usleep(100);

	if( (nFunc == FUNC_ID_CF_PROCON_CS) || (nFunc == FUNC_ID_SYS_PROCON_CS) ){
		/* CSｼﾘｰｽﾞ用ﾌﾟﾛｺﾝ起動(日本語) */
		if( nService == 2 ) {			/* 内蔵 */
			argv_procon[0] = argv_procon_CS_J[0];
			argv_procon[1] = argv_procon_CS_J[1];
			argv_procon[3] = argv_procon_CS_J[3];
		} else {						/* CF */
			if( cResolution == 'Q' ){		/* NS5専用ロード */
				argv_procon[0] = argv_procon_CS_CF_NS5[0];
				argv_procon[1] = argv_procon_CS_CF_NS5[1];
				argv_procon[3] = argv_procon_CS_CF_NS5[3];
			} else {
				argv_procon[0] = argv_procon_CS_J_CF[0];
				argv_procon[1] = argv_procon_CS_J_CF[1];
				argv_procon[3] = argv_procon_CS_J_CF[3];
			}
		}
	} else if( (nFunc == FUNC_ID_CF_PROCON_C) || (nFunc == FUNC_ID_SYS_PROCON_C) ){
		/* Cｼﾘｰｽﾞ用ﾌﾟﾛｺﾝ起動(日本語) */
		if( nService == 2 ) {			/* 内蔵 */
			argv_procon[0] = argv_procon_C_J[0];
			argv_procon[1] = argv_procon_C_J[1];
			argv_procon[3] = argv_procon_C_J[3];
		} else {						/* CF */
			if( cResolution == 'Q' ){		/* NS5専用ロード */
				argv_procon[0] = argv_procon_C_CF_NS5[0];
				argv_procon[1] = argv_procon_C_CF_NS5[1];
				argv_procon[3] = argv_procon_C_CF_NS5[3];
			} else {
				argv_procon[0] = argv_procon_C_J_CF[0];
				argv_procon[1] = argv_procon_C_J_CF[1];
				argv_procon[3] = argv_procon_C_J_CF[3];
			}
		}
	} else if( (nFunc == FUNC_ID_CF_PROCON_CS_ENG) || (nFunc == FUNC_ID_SYS_PROCON_CS_ENG) ){
		/* CSｼﾘｰｽﾞ用ﾌﾟﾛｺﾝ起動(英語) */
		if( nService == 2 ) {			/* 内蔵 */
			argv_procon[0] = argv_procon_CS_E[0];
			argv_procon[1] = argv_procon_CS_E[1];
			argv_procon[3] = argv_procon_CS_E[3];
		} else {						/* CF */
			if( cResolution == 'Q' ){		/* NS5専用ロード */
				argv_procon[0] = argv_procon_CS_CF_NS5[0];
				argv_procon[1] = argv_procon_CS_CF_NS5[1];
				argv_procon[3] = argv_procon_CS_CF_NS5[3];
			} else {
				argv_procon[0] = argv_procon_CS_E_CF[0];
				argv_procon[1] = argv_procon_CS_E_CF[1];
				argv_procon[3] = argv_procon_CS_E_CF[3];
			}
		}
	} else {
		/* Cｼﾘｰｽﾞ用ﾌﾟﾛｺﾝ起動(英語) */
		if( nService == 2 ) {			/* 内蔵 */
			argv_procon[0] = argv_procon_C_E[0];
			argv_procon[1] = argv_procon_C_E[1];
			argv_procon[3] = argv_procon_C_E[3];
		} else {						/* CF */
			if( cResolution == 'Q' ){		/* NS5専用ロード */
				argv_procon[0] = argv_procon_C_CF_NS5[0];
				argv_procon[1] = argv_procon_C_CF_NS5[1];
				argv_procon[3] = argv_procon_C_CF_NS5[3];
			} else {
				argv_procon[0] = argv_procon_C_E_CF[0];
				argv_procon[1] = argv_procon_C_E_CF[1];
				argv_procon[3] = argv_procon_C_E_CF[3];
			}
		}
	}
//	ec = _os_exec (_os_fork, 0, 3, argv_procon[0], argv_procon,
//						_environ, 0, &pHandle->pid_plcmon[1], 0, 0);
LAUNCH_TRACE("<<< NS_StartProcon _os_exec argv_procon[%s][%s][%s], ec=%d\n", argv_procon[0],argv_procon[1],argv_procon[3],ec );
	if( ec != SUCCESS ){
		return NS_PLCMON_START_FAILURE;
	}
	/* ラダーモニタ起動用ファイル作成 */
	extprog_lst=fopen(RESTART_START_FILE,"w");
	if( !extprog_lst ){
		return -1;
	}
	if( nService==1 || nService==2 ) {
		if( (nFunc == FUNC_ID_CF_PROCON_CS) || (nFunc == FUNC_ID_SYS_PROCON_CS)) {
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_SERVICES_KEY, LAUNCH_PROCON_CS_J, RESTART_START_FILE );
		} else if( (nFunc == FUNC_ID_CF_PROCON_C) || (nFunc == FUNC_ID_SYS_PROCON_C)) {
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_SERVICES_KEY, LAUNCH_PROCON_C_J, RESTART_START_FILE );
		} else if( (nFunc == FUNC_ID_CF_PROCON_CS_ENG) || (nFunc == FUNC_ID_SYS_PROCON_CS_ENG)) {
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_SERVICES_KEY, LAUNCH_PROCON_CS_E, RESTART_START_FILE );
		} else {
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_SERVICES_KEY, LAUNCH_PROCON_C_E, RESTART_START_FILE );
		}
		if( nService==1 ) {									/* 起動ﾊﾟｽ */
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_PATH_KEY, PROCON_CF_PATH_V2, RESTART_START_FILE );
		} else {
			WritePrivateProfileString( LAUNCH_SERVICES_KEY,  LAUNCH_PATH_KEY, PROCON_SYS_PATH_V2, RESTART_START_FILE );
		}
	}
	fclose(extprog_lst);

	return SUCCESS;
}
/* ========================================================================= */
/**
* プロコン終了処理 \n
* プロコン関連モジュール終了後の後処理を行う。\n
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(言語番号)
* @param	 int            nFunc	:関数ファンクション(起動ID 4,5,8,9)
*
* @return	 NONE
* @note 2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化
*
*/
void NS_EndProcon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc  )
{
	error_code	ec          = 0;			/* 戻り値 */
	int i;
	int count=0;
	pr_desc	pppd_desc;

	/****************************************************/
	/* 初期検査 										*/
	/****************************************************/
	if(!pHandle) {
		return ;
	}

	/* プロセスが残っていたらすべて終了させる */

	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_plcmon[0], &pppd_desc, &count );
LAUNCH_TRACE("WinMgr _os_gprdsc ec=%d,id=%d,pHandle->p_pid=%d,%d\n",ec,pHandle->pid_plcmon[0],pppd_desc.p_pid,pHandle->p_pid);
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_plcmon[0],SIGQUIT);
LAUNCH_TRACE("WinMgr kill id=%d,ec=%d\n",pHandle->pid_plcmon[0],ec);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}
	count = sizeof(pr_desc);
	ec = _os_gprdsc( pHandle->pid_plcmon[1], &pppd_desc, &count );
LAUNCH_TRACE("PlcMon _os_gprdsc ec=%d,id=%d,pHandle->p_pid=%d,%d\n",ec,pHandle->pid_plcmon[1],pppd_desc.p_pid,pHandle->p_pid);
	if((ec==SUCCESS) && (pppd_desc.p_pid==pHandle->p_pid) ) {
		ec=kill(pHandle->pid_plcmon[1],SIGQUIT);
LAUNCH_TRACE("PlcMon kill id=%d,ec=%d\n",pHandle->pid_plcmon[1],ec);
		if(ec==SUCCESS) {
			/* プロセスの終了を待つ */
			_os_wait(&pHandle->pid_end,&pHandle->st_end);
		}
	}

	/****************************************************/
	/* モジュールをUNLINKする							*/
	/****************************************************/
	/* プロコン起動ファイル削除 */
	unlink(RESTART_START_FILE);
	/* プロコン関連モジュールアンロード */
	for(i=0;i<PLCMON_MOD_NUM;i++){
		if( pHandle->mh_plcmon[i] ) {
			ec=_os_unlink(pHandle->mh_plcmon[i]);
			pHandle->mh_plcmon[i]=NULL;
		}
	}
	pHandle->pid_plcmon[0]=0;		/* WinMgrのﾌﾟﾛｾｽID初期化 */
	pHandle->pid_plcmon[1]=0;		/* ProconのﾌﾟﾛｾｽID初期化 */
}
