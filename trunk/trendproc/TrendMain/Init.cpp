// ============================================================================
// @(h) Init.cpp 	2004.01.26

//	
// @(s) データログタスク・初期化処理
//	

// 修正履歴: 2004/01/26 新規
#define	_OPT_PROTOS
/*
#include "TrendCommonInclude.h"
#include "TagCheck.h"
*/
#include "runv3commoninclude.h"
#include "dlogrun.h"
#include "TagCheck.h"
#include "TagUtl.h"
#include "os9_modes.h"
//#include "TagUtl.h"
/*
#include <modes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory.h>
#include <signal.h>
#include <module.h>
#include <modes.h>
#include <cglob.h>
#include <events.h>
#include <alarm.h>
#include <types.h>
#include <errno.h>

#include "nsbs.h"
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#include <memory.h>
#include <types.h>

#include <dir.h>
#undef DM_COPY					 //windef.hで定義されている
#include <sg_codes.h>
#include <srvcb.h>	 
#include <ctype.h>	 
#include "unix\stat.h"

#include <io.h>
#include <time.h>

#include <dlogrun.h>
#include <PnlAlarm.h>
#include <PnlTrend.h>
#include <PnlShare.h>
#include <PnlOpelog.h>[NSV720]2008.3.18
#include "pnlld.h"

#include "TagCheck.h"		// タグ照合用 NSV8
#include "TagListUse.h"		// タグ照合用 NSV8
#include "TagUtl.h"
*/

#define SCREEN_CHANGE_NONE 		0
#define SCREEN_CHANGE_NORMAL 	1
#define SCREEN_CHANGE_HIGH 		2
extern void PNLSetScreenChgMode( void* pData );


static void TraceLog(PPANEL_RUN_GLOBAL pp, char *st)
{
	if( pp->getdebugmode() ){
		printf("%s\n",st);
	}
}

/* Global variables for the receiver application:*/
alarm_id alm_id;
u_int8	timer_flag, exit_flag;


alarm_id getAlarmID(){
	return (alm_id);
}

u_int8 getTimerFlag() {
	return(timer_flag);
}

void setTimerFlag(u_int8 flag) {
	_os_sigmask(1);									/* シグナルコードをインクリメントする */
	timer_flag = flag;
	_os_sigmask(0);									/* シグナルコードをクリアする */
}

u_int8 getExtFlag() {
	return(exit_flag);
}

COMMON_DATA 		*wincmn=NULL;						// OS-9専用共通データモジュール
PPANEL_RUN_GLOBAL	pprgGlobalData=NULL;					// ラン共通外部変数
	

/**
 * 起動パラメータの確認を行う関数です。\n
 * 実行時指定されたパラメータを検査する
 * @param int argc \n
 *         I: パラメータ個数
 * @param char **argv \n
 *         I: パラメータ
 * @param char *pPath \n
 *         O: パス(FR1,AT0)
 * @param long *pInterval \n
 *         O: モニタ周期(1-500)
 * @param int *pOption \n
 *         O: デバッグオプション(0/1)
 * @return 0:OK/1:NG
 * @see ()
 * @note 
*/
static void print_usage(void)
{
	printf ( "Description: TrendProc routine. \n");
	printf ( "<opts>: -h or -?       ヘルプ表示\n");
	printf ( "        -p             ﾊﾟｽ           -p=FR1\n");
	printf ( "        -m             ﾓﾆﾀｻｲｸﾙ       -m=1-500\n");
	printf ( "        -d             ﾃﾞﾊﾞｯｸﾞOption -d=0/1\n");
}
//----------------------------------------------------------------------
static	int parse_options(int argc, char **argv, char *pPath, long *pInterval, int *pOption )
{
  	char *modname = *argv;
  	char *ptr;
	int	 nVal;

	/* parse the command line parameters */
	pPath[0]=NULL;
	*pInterval = DLOG_COMM_INTERVAL;
	*pOption = 0;
	while (--argc) {
		if (*(ptr = *++argv) == '-') {
			while(*++ptr) {
				switch(*ptr|0x20) { /* to lower */
				case 'p':			/* ﾊﾟｽ名 */
					if (*++ptr == '=') ptr++;   /* optional '=' */
					strcpy(pPath,ptr) ;
					while (*ptr != NULL) ptr++;
					ptr--;
					break;
				case 'm':			/* ﾓﾆﾀ周期指定 */
					if (*++ptr == '=') ptr++;   /* optional '=' */
					*pInterval = atoi(ptr) ;
					while (*ptr >= '0' && *ptr <= '9') ptr++;
					ptr--;
					if(*pInterval<1) { *pInterval=1;}
					break;
				case 'd':			/* ﾃﾞﾊﾞｯｸﾞｵﾌﾟｼｮﾝ */
					if (*++ptr == '=') ptr++;   /* optional '=' */
					*pOption = atoi(ptr) ;
					while (*ptr >= '0' && *ptr <= '9') ptr++;
					ptr--;
					break;
				case 'h':
				case '?':   		/* help message */
					print_usage();
					return 1;
				default:    /* illegal option */
					print_usage();
					return 1;
				}   /* end of switch */
			}   /* end of while */
		} /* end of if */
		else{
			print_usage();
			return 1;
		}
	} /* end of while */
	return 0;
}


/**
 * RUN専用シグナルハンドラー処理を行う関数です。\n
 * @param signal_code sigcode \n
 *         I: シグナルコード(=260:ﾃﾞｰﾀﾛｸﾞ監視ﾀｲﾏ/SIGQUIT:ﾀｽｸ終了)
 * @return none
 * @see ()
 * @note 
*/
#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */
void sighand_dlogrun(signal_code rcvd_signal)
{
	switch ( rcvd_signal ) {
	case DLOG_TIMER_SIG:	/* =260 DLOG_TIMER		*/
		timer_flag = 1;
		break;
	case SIGINT:
	case SIGQUIT:
		exit_flag = 1;
		break;
	default:
		break;
	}

	_os_rte();
}
#if defined(__cplusplus)
}
#endif /* __cplusplus */

/**
 * データログタスクで使用するイベントＩＤを取得する関数です。\n
 * イベントIDは、Initで作成し、pprgGlobalData内に保持しているIDを返す。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @return event_id  ID番号
 * @see 
 * @note 
*/
event_id getEventHandle(void *pHandle)
{
	if( !pHandle ) {
		return (-1);
	}
	PPANEL_USER_DLL		ppudData=NULL;
	PPANEL_RUN_GLOBAL	pprgGlobalData=ppudData->getprgGlobal();
	return (pprgGlobalData->getevent_id());
}


/**
 * データログタスク・初期化処理関数です。\n
 * 通信接続処理、データログ設定ファイル読出し、データモジュールの作成を行う。
 * @param int argc \n
 *         I: パラメータ個数
 * @param char **argv \n
 *         I: パラメータ
 * @param int *pRetCode \n
 *         I: リターンコード（0:正常終了/-1:設定ﾌｧｲﾙなし/-2:ﾒﾓﾘ不足/-3:ｼｽﾃﾑ異常)
 * @return int  ≠NULL:ハンドル（PPANEL_USER_DLL構造体のポインタを指す)\n
 *              ＝NULL:起動しない
 * @see main()
 * @note 
 * @todo 1. 2005.02.14:APT04-165不具合修正(常時ﾛｸﾞが0件のときは、接続要求を出さない)
 * @todo 2. 2005.07.20:Connecting状態から通常画面に戻ったとき、ﾊﾝﾄﾞﾙにｺﾞﾐが残りｸﾞﾗﾌが表示されない不具合修正
 * @todo 3. 2006.09.11[NSV66]画面切換高速化対応 アラーム情報をロードしデータモジュールに保持する \n
 * @todo 4. 2006.12.05[CB/8]モニタ点数0の場合、タスクを正常終了させる \n
 * @todo 5. 2006.07.03 [NSV670]多言語対応 PPANEL_RUN_GLOBALをLoadStringW.cで使用するためグローバル変数に変更\n
 * @todo 6. 2010.10.15 [NSV850]NEXトラブルシュータ対応
*/
void *Init(int argc, char **argv, int *pRetCode )
{
	PPANEL_USER_DLL		ppudData=NULL;
	PPANEL_RUN_WINDOW	pprwGlobal=NULL;
	PPANEL_SHARE_DATA 	pShareData=NULL;
	PPANEL_DLOG_RUN 	pDlogData=NULL;
	int					nPC,nCM,nlink;
	event_id			ev_id;
	error_code 			err=0;
	char 	szPath[MAX_PATH+1]="";
	long	lInterval=0;
	int		nOption=0;
	TCHAR 	stPath[MAX_PATH+1];
	CHAR 	szFullpath[_MAX_PATH+1]={0};
	BOOL	bUseDlog = TRUE;
	BOOL	bUseAlarm = TRUE;
	BOOL	bUseOpelog = TRUE;
	BOOL	bUseNexTS = TRUE;
	FILE *fp;
#ifdef NB_V1
	PNLLDSTRUCT2STRING		procStruct2String;
	PNLLDSTRUCT2STRINGINDEX	procStruct2StringIndex;
	PNLLDSTRING2STRUCT		procString2Struct;
	PNLLDSTARTCM			procStartCm;
#endif

	*pRetCode = 0;
	nPC = nCM = 0;
	/// 起動パラメータを調べる
	if ( argc <= 1 ) {
		/* デファルト */
		lInterval=DLOG_COMM_INTERVAL;				// ﾃﾞﾌｫﾙﾄ500msec周期
		nOption=0;
		szPath[0]=NULL;
	} else {
		/* ユーザ指定 */
		if( 0 != parse_options(argc, argv, szPath, &lInterval, &nOption ) )
		{
			return NULL;
		}
	}
	
	// トレンドファイル確認
	sprintf(szFullpath, "%s", FromPathCheck(MAKE_TREND_PATH_FNAME,0));
	if (access(szFullpath, 00) != 0) {
		bUseDlog = FALSE;
	}

	// アラームファイル確認 todo 3.
	sprintf(szFullpath, "%s", FromPathCheck(MAKE_ALARM_PATH_FNAME,0));
	printf("Alarm file path: %s ", szFullpath);
	if (access(szFullpath, 00) != 0) {
		bUseAlarm = FALSE;
	}


	// [NSV720]ユーザ操作ログ設定ファイル確認　2008.2.28
	sprintf(szFullpath, "%s", FromPathCheck(MAKE_USEROPELOG_PATH_FNAME,0));
	if (access(szFullpath, 00) != 0) {
		bUseOpelog = FALSE;
	}
	
	// todo 6. NEXトラブルシュータファイル確認
	strcpy( szFullpath, TBSHOOT_CFG_FILE );
	if( access( szFullpath, 00 ) != 0 ){
		bUseNexTS = FALSE;
	}
	// TrendProcでモニタしなければ無処理
	if( !bUseDlog && !bUseAlarm && !bUseOpelog && !bUseNexTS ){
		return NULL;
	}
	
	/// シグナルハンドラーを登録する
	///ｼｸﾞﾅﾙｷｭｰﾌﾞﾛｯｸ最大ｻｲｽﾞをｼｸﾞﾅﾙ数=100に変更する
	if ((_os_intercept(sighand_dlogrun, /*_glob_data*/NULL)) != SUCCESS) {
		*pRetCode = -2;
		goto ERROR_EXIT;
	}
	
	timer_flag = exit_flag = 0;
	
	/// win commonのデータモジュールをリンクする
	wincmn = (COMMON_DATA *)malloc( sizeof(COMMON_DATA) );
	if(wincmn ==NULL) {
		*pRetCode = -2;
		goto ERROR_EXIT;
	}
	memset(wincmn, 0x00, sizeof(COMMON_DATA));
	/// グローバル領域アロケート(PPANEL_RUN_GLOBAL)
	pprgGlobalData = (PPANEL_RUN_GLOBAL)malloc(sizeof(PANEL_RUN_GLOBAL));
	if(pprgGlobalData ==NULL) {
		*pRetCode = -2;
		goto ERROR_EXIT;
	}
	memset(pprgGlobalData,0,sizeof(PANEL_RUN_GLOBAL));
	/// 起動パラメータをGLOBAL構造体に保管
	if(nOption&0x0001) {							// Debugｵﾌﾟｼｮﾝ有り？
		pprgGlobalData->setdebugmode(1);
	}
	if(strlen(szPath)>0) {							// ﾊﾟｽ指定
		MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,szPath,-1,stPath,sizeof(stPath)/sizeof(WCHAR));
		pprgGlobalData->setprojectdatapath(stPath);
	}
	
	/// グローバル領域アロケート(PANEL_RUN_WINDOW)
	pprwGlobal = (PPANEL_RUN_WINDOW)malloc(sizeof(PANEL_RUN_WINDOW));
	if(pprgGlobalData ==NULL) {
		*pRetCode = -2;
		goto ERROR_EXIT;
	}
	memset(pprwGlobal,0,sizeof(PANEL_RUN_WINDOW));
	pprgGlobalData->setrunwindow(pprwGlobal);
	pprwGlobal->setrunglobal(pprgGlobalData);
	
TraceLog(pprgGlobalData, "データログタスク用イベント作成");
	/// データログタスク用イベント作成
	if ((_os_ev_creat(1, -1, (S_IREAD+S_IWRITE+S_IOREAD+S_IOWRITE),
							&ev_id, DATALOGTASK_NAME, 1, MEM_ANY)) != SUCCESS) {
		*pRetCode = -2;
		goto ERROR_EXIT;
	}
	pprgGlobalData->setevent_id(ev_id);					// ｲﾍﾞﾝﾄ番号を保存

	/// PTメモリのOPEN
TraceLog(pprgGlobalData, "PNLOpenVlinks");
	if ( PNLOpenVlinks(pprgGlobalData, 0, 0, 0) != NO_ERROR ) {
		*pRetCode = -3;
		goto ERROR_EXIT;
	}

#ifdef NB_V1
	//	使用しているCM(通信)のサポートDLLをロード(現在は0のみ)
	procStruct2String		= PNLLDStringFromLDStruct;
	procStruct2StringIndex	= PNLLDStringFromLDStructIndex;
	procString2Struct		= NULL;
	procStartCm				= PNLLDStartCM;
#else
	//	使用しているCM(通信)のサポートDLLをロード(現在は0のみ)
	PNLLDSTRUCT2STRING		procStruct2String		= PNLLDStringFromLDStruct;
	PNLLDSTRUCT2STRINGINDEX	procStruct2StringIndex	= PNLLDStringFromLDStructIndex;
	PNLLDSTRING2STRUCT		procString2Struct		= NULL;
	PNLLDSTARTCM			procStartCm				= PNLLDStartCM;
#endif
	
	pprgGlobalData->setstruct2string(nCM, procStruct2String);
	pprgGlobalData->setstruct2stringindex(nCM, procStruct2StringIndex);
	pprgGlobalData->setstring2struct(nCM, procString2Struct);
	pprgGlobalData->setstartcommand(nCM, procStartCm);

	///	Trend実行関数エントリポイントを取得する
	pprgGlobalData->settrendcall(
		(TRENDINITPROC)TrendInit,
		(TRENDQUITPROC)TrendQuit,
		(TRENDCHECKPROC)TrendCheck,
		(TRENDSETPROC)TrendSetAddress,
		(TRENDACCESSPROC)TrendDataAccess);

	/// Alarm実行関数エントリポイントを取得する todo 3
	pprgGlobalData->setalarmcall(
		(ALARMINITPROC)AlmInit,
		(ALARMQUITPROC)AlmQuit,
		(ALARMCHECKPROC)AlmCheck,
		(ALARMSAVEPROC)AlmSave,
		(ALARMSETPROC)AlmSetAddress,
		(ALARMMSGPROC)AlmGetMessage,
		(ALARMCLEARPROC)AlmClear);

	/// [NSV720]Opelog実行関数エントリポイントを取得する 2008.2.18
	pprgGlobalData->setopelogcall(
		(OPELOGINITPROC)OpelogInit,
		(OPELOGCHECKPROC)OpelogCheck,
		(OPELOGSETPROC)OpelogSetAddress,
		(OPELOGQUITPROC)OpelogQuit );

	// [NSV850] NEX Trouble Shooter 実行関数エントリポイントを取得する
	pprgGlobalData->setnextscall(
		( NEXTSINITPROC )NexTSInit,
		( NEXTSCHECKPROC )NexTSCheck,
		( NEXTSSETPROC )NexTSSetAddress,
		( NEXTSQUITPROC )NexTSQuit );

	/// プロジェクトを読出しアラーム設定読出し($Lの格納場所設定するのみ)
TraceLog(pprgGlobalData, "PNLGetOpenProject");
	if( PNLGetOpenProject(NULL,pprgGlobalData, NULL) == 0 ) {
		*pRetCode = -1;							// IPPファイルなし
		goto ERROR_EXIT;
	}

	/// ユーザDLLインタフェース領域アロケート(PANEL_USER_DLL)
	ppudData=(PPANEL_USER_DLL)malloc(sizeof(PANEL_USER_DLL));
	if(!ppudData) {
		*pRetCode = -2;
		goto ERROR_EXIT;
	}
	memset(ppudData,0,sizeof(PANEL_USER_DLL));		// todo 2. 2005.07.20 ｻｲｽﾞ分初期化するように修正
	ppudData->setprwGlobal(pprwGlobal);
	ppudData->setprgGlobal(pprwGlobal->getrunglobal());

	// todo 3. データモジュールにアクセス
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobalData->getShareData();

	if( !pShareData ){
		*pRetCode = -1;							// IPPファイルなし
		goto ERROR_EXIT;
	}

	pShareData->nInActive = DLOG_ACTIVE_WAIT_RUN;	// RUNとの同期が取れるまで待つフェーズに入る

	//2006.9.26 K.Itakura 高速化設定の有無を確認後、セット
	PNLSetScreenChgMode( pprgGlobalData );
	/// 通信接続処理開始
	pprwGlobal->setpvmmsg((PPANEL_VLK_MSG)malloc(sizeof(PANEL_VLK_MSG)));
	if(pprwGlobal->getpvmmsg() == NULL){
		*pRetCode = -1;
		goto ERROR_EXIT;
	}
	pprwGlobal->setpvmmsgdata(0);
	
	/// todo 1. APT04-165不具合対応（SetDeviceへ場所移動）

	/// モニタ監視タイマー開始
TraceLog(pprgGlobalData, "_os_alarm_cycle");
	pprgGlobalData->setcomminterval(lInterval);
	if ((err = _os_alarm_cycle(&alm_id,DLOG_TIMER_SIG,
						(pprgGlobalData->getcomminterval()*CLOCKS_PER_SEC/1000))) != SUCCESS) {
		*pRetCode = -2;
		goto ERROR_EXIT;
	}
	
	/// SetDeviceは必ずタグ解決の後に呼ばれる必要があるため、ここで呼んではいけません。
	/// Monitor処理に既に存在しているので、そちらに任せます。2008.04.25 N.Ii

	/// タグ照合同期フラグがDead状態になっていたら、初期状態に戻します。
	//  このチェックはInitの最後でかつOKの場合のみ、行ってください。
	if((int)TGCHK_STATE_TREND_IS_DEAD == GetTrendSyncStatus())
	{
		SetTrendSyncStatus((int)TGCHK_STATE_NOCHECK);
	}

TraceLog(pprgGlobalData, "Init End!!!");
	return((void*)ppudData);

	/// 異常処理
ERROR_EXIT:
	if(ppudData){
		free(ppudData);
	}
	if(pprgGlobalData){
		_os_alarm_delete(alm_id);					// ｱﾗｰﾑｼｸﾞﾅﾙ削除
		do {										// ｲﾍﾞﾝﾄ削除
			_os_ev_unlink(pprgGlobalData->getevent_id());
		} while (_os_ev_delete(DATALOGTASK_NAME) != SUCCESS);
		PNLCloseVlinks(pprgGlobalData, 0);				// PTﾒﾓﾘCLOSE
		if(pprwGlobal){
			if(pprwGlobal->getpvmmsg()){
				free(pprwGlobal->getpvmmsg());
			}
			free(pprwGlobal);
		}
		free(pprgGlobalData);
	}
	UnLinkData2Common();
	return(NULL);
}

void DlogRunSigQuit()
{
  //_os_alarm_set(&alm_id, SIGQUIT, (0x80000000 | 256));
	signal(SIGQUIT,sighand_dlogrun);
}


/**
 * TagList内のタグ解決状態Statusの値を取得します。
 * RUNがタグ照合を行う場合、このStatusでRUNとTrendProc間の同期をとります。
 * @param void \n
 * @return int status		TGCHK_STATE_STARTUP			// 起動時のタグ照合時
 							TGCHK_STATE_NOCHECK			// 通常運転時（タグ照合無し）
 							TGCHK_STATE_CHECKING		// 通常タグ照合時
 							TGCHK_STATE_WAITING_TREND	// タグ照合終了してTrendProcのモニタ再登録終了を待つ時
 							TGCHK_STATE_TREND_IS_DEAD	// 何らかの原因でTrendProcが終了してしまった時
 * @see
 * @note
*/
int GetTrendSyncStatus()
{
//	CTagListUse 	tagList;

//	return (int)(tagList.GetSyncStatus());
	return (int)(g_TagListUse.GetSyncStatus());
}

/**
 * TagList内のタグ解決状態Statusに値を書き込みます。
 * RUNがタグ照合を行う場合、このStatusでRUNとTrendProc間の同期をとります。
 * @param int status		TGCHK_STATE_STARTUP			// 起動時のタグ照合時
 							TGCHK_STATE_NOCHECK			// 通常運転時（タグ照合無し）
 							TGCHK_STATE_CHECKING		// 通常タグ照合時
 							TGCHK_STATE_WAITING_TREND	// タグ照合終了してTrendProcのモニタ再登録終了を待つ時
 							TGCHK_STATE_TREND_IS_DEAD	// 何らかの原因でTrendProcが終了してしまった時
 * @return void
 * @see
 * @note
*/
void SetTrendSyncStatus(int status)
{
//	CTagListUse 	tagList;

//	tagList.SetSyncStatus(status);
	g_TagListUse.SetSyncStatus(status);
}
