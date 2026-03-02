/* ========================================================================= */
/*
// 	@(h) NS_Launch.h
//	Launcher for NS Series
//	Auther : T.Shimizu (2005.09.08)

 @note \n
 LauncherによるNS用モジュールの切り替えを行うためのヘッダファイル	\n
 [NS_Launcher]はプロセス起動後にイベント待ち状態となっているため	\n
 次に起動したいプロセスの起動要求イベントをセットしてから終了する	\n
 ことでLauncherにより指定のプロセスが起動される						\n
 [例]																\n
	event_id  ev_id = 0;											\n
	int32 nEvValue  = EVENT_ID_XXX;									\n
	ec = _os_ev_link( NS_LAUNCH_EVENT, &ev_id );					\n
	if( ec == SUCCESS ){											\n
		_os_ev_set( ev_id, &nEvValue, 0 );							\n
		_os_ev_unlink( ev_id );										\n
	}																\n
*/
/* ========================================================================= */


#ifndef __NS_LAUNCH__
#define __NS_LAUNCH__

#define LAUNCH_PRINT   0  ///< エラー情報出力用
#ifdef LAUNCH_PRINT
#define LAUNCH_TRACE printf
#else
#define LAUNCH_TRACE noFunc(...){}
#endif

typedef enum {
	LANG_JAPAN	= 0,	/* 言語番号 - 日本語 */
	LANG_ENGLISH,		/* 言語番号 - 英語 */
	LANG_ITALIAN,		/* 言語番号 - イタリア語*/
	LANG_SPANISH,		/* 言語番号 - スペイン語*/
	LANG_GERMAN,		/* 言語番号 - ドイツ語*/
	LANG_FRENCH,		/* 言語番号 - フランス語*/
	LANG_CHINESE,		/* 言語番号 - 中国語（簡体字）*/
	LANG_TAIWAN,		/* 言語番号 - 中国語（繁体字）*/
	MAX_LANG,			/* 言語最大個数 */
} LAUNCH_LANG_NO;

/* Launcherの要求イベント番号 */
typedef enum {
	EVENT_ID_END = 100,					/* 終了要求 */
	EVENT_ID_SYS_RUN,					/* NS本体起動要求 */
	EVENT_ID_CF_PLCMON,					/* CFﾗﾀﾞｰﾓﾆﾀ起動要求(日本語) */
	EVENT_ID_CF_PLCMON_ENG,				/* CFﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	EVENT_ID_CF_PROCON_CS,	 			/* CFﾌﾟﾛｺﾝ起動要求(日本語) */
	EVENT_ID_CF_PROCON_CS_ENG, 			/* CFﾌﾟﾛｺﾝ起動要求(英語) */
	EVENT_ID_CF_PROCON_C,	 			/* CFﾌﾟﾛｺﾝ起動要求(日本語) */
	EVENT_ID_CF_PROCON_C_ENG, 			/* CFﾌﾟﾛｺﾝ起動要求(英語) */
	EVENT_ID_SYS_PLCMON,				/* SYSﾗﾀﾞｰﾓﾆﾀ起動要求(日本語) */
	EVENT_ID_SYS_PLCMON_ENG,			/* SYSﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	EVENT_ID_SYS_PROCON_CS,				/* SYSﾌﾟﾛｺﾝ起動要求(日本語) */
	EVENT_ID_SYS_PROCON_CS_ENG,			/* SYSﾌﾟﾛｺﾝ起動要求(英語) */
	EVENT_ID_SYS_PROCON_C,				/* SYSﾌﾟﾛｺﾝ起動要求(日本語) */
	EVENT_ID_SYS_PROCON_C_ENG,			/* SYSﾌﾟﾛｺﾝ起動要求(英語) */
	EVENT_ID_SYS_DATATRACE,				/* todo 2008/02/21 [NSV800] ﾃﾞｰﾀﾄﾚｰｽ起動要求 */
	EVENT_ID_SYS_DEVICEMONITOR,			/* todo 2008.07.18 [NSV810] ﾃﾞﾊﾞｲｽﾓﾆﾀ起動要求 */
	EVENT_ID_SYS_SWITCHBOX,				/* todo 2008.07.18 [NSV810] ｽｲｯﾁﾎﾞｯｸｽ起動要求 */
	EVENT_ID_SYS_SYSTOOL,				/* todo 2008/08/19 [NSV810] ｷｬﾘﾌﾞﾚｰｼｮﾝ起動要求 */
	EVENT_ID_SYS_NEX_TROUBLESHOOTER,	/* todo 2010/09/21 [NSV850] NEXトラブルシュータ起動要求 */
	EVENT_ID_MAX,						/* Launcherの要求イベント最大値 */
} LAUNCH_EVENT_ID;


/* 起動プログラムID番号 */
typedef enum {
	FUNC_ID_RUN	=	1,					/* NS本体起動要求 */
	FUNC_ID_CF_PLCMON,					/* CFﾗﾀﾞｰﾓﾆﾀ起動要求(日本語) */
	FUNC_ID_CF_PLCMON_ENG,				/* CFﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	FUNC_ID_CF_PROCON_CS,				/* CFﾌﾟﾛｺﾝ起動要求(日本語) */
	FUNC_ID_CF_PROCON_CS_ENG,			/* CFﾌﾟﾛｺﾝ起動要求(英語) */
	FUNC_ID_CF_PROCON_C,				/* CFﾌﾟﾛｺﾝ起動要求(日本語) */
	FUNC_ID_CF_PROCON_C_ENG,			/* CFﾌﾟﾛｺﾝ起動要求(英語) */
	FUNC_ID_SYS_PLCMON,					/* SYSﾗﾀﾞｰﾓﾆﾀ起動要求(日本語) */
	FUNC_ID_SYS_PLCMON_ENG,				/* SYSﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	FUNC_ID_SYS_PROCON_CS,				/* SYSﾌﾟﾛｺﾝ起動要求(日本語) */
	FUNC_ID_SYS_PROCON_CS_ENG,			/* SYSﾌﾟﾛｺﾝ起動要求(英語) */
	FUNC_ID_SYS_PROCON_C,				/* SYSﾌﾟﾛｺﾝ起動要求(日本語) */
	FUNC_ID_SYS_PROCON_C_ENG,			/* SYSﾌﾟﾛｺﾝ起動要求(英語) */
	FUNC_ID_SYS_DATATRACE,				/* todo 2008/02/21 [NSV800] ﾃﾞｰﾀﾄﾚｰｽ起動要求 */
	FUNC_ID_SYS_DEVICEMONITOR,			/* todo 2008.07.18 [NSV810] ﾃﾞﾊﾞｲｽﾓﾆﾀ起動要求 */
	FUNC_ID_SYS_SWITCHBOX,				/* todo 2008.07.18 [NSV810] ｽｲｯﾁﾎﾞｯｸｽ起動要求 */
	FUNC_ID_SYS_SYSTOOL,				/* todo 2008/08/19 [NSV810] ｷｬﾘﾌﾞﾚｰｼｮﾝ起動要求 */
	FUNC_ID_SYS_NEX_TROUBLESHOOTER,		/* todo 2010/09/21 [NSV850] NEXトラブルシュータ起動要求 */
	FUNC_ID_MAX,						/* Launcherの起動要求番号最大値 */
};

#define FUNC_ID_OFFSET				(100)		/* ｲﾍﾞﾝﾄIDからﾌﾟﾛｸﾞﾗﾑID変換用OFFSET */

/* Launcherのイベント名 */
#define NS_LAUNCH_EVENT		"NS_Launcher"

/* ラダーモニタ／プロコン格納場所 */
#define LDRMT_CF_PATH_V1		"/h0/ldrmt/ldrmt_v1/"		/* V1ハード用ラダーモニタ用フォルダパス(CF)	*/
#define LDRMT_CF_PATH_V2		"/h0/ldrmt/ldrmt_v1/"		/* V2ハード用ラダーモニタ用フォルダパス(CF) */

#define PROCON_CF_PATH_V1		"/h0/procon/procon_v1/"		/* V1ハード用プロコン用フォルダパス(CF) */
#define PROCON_CF_PATH_V2		"/h0/procon/procon_v1/"		/* V2ハード用プロコン用フォルダパス(CF) */

#define LDRMT_SYS_PATH_V2		"/fr0/tool/ldrmt/"			/* V2ハード用ラダーモニタ用フォルダパス(SYSTEM) */
#define PROCON_SYS_PATH_V2		"/fr0/tool/ldrmt/"			/* V2ハード用プロコン用フォルダパス(SYSTEM) */

#define DATATRACE_PATH			"/fr0/run/"					/* ﾃﾞｰﾀﾄﾚｰｽﾓｼﾞｭｰﾙ格納場所ﾌｫﾙﾀﾞﾊﾟｽ todo 2008/02/21 [NSV800]	*/

/* NS本体ラン次回起動時の起動画面番号保存ファイル名 */
#define RESTART_PAGE_FILE	"/r0/etc/Launcher.dat"

#define	LAUNCH_SERVICES_KEY		"Services"
#define	LAUNCH_PATH_KEY			"Path"
#define	LAUNCH_PLCMON_J			"PLCMON_J"
#define	LAUNCH_PLCMON_E			"PLCMON_E"
#define	LAUNCH_PROCON_CS_J		"PROCON_CS_J"
#define	LAUNCH_PROCON_CS_E		"PROCON_CS_E"
#define	LAUNCH_PROCON_C_J		"PROCON_C_J"
#define	LAUNCH_PROCON_C_E		"PROCON_C_E"

#define	LAUNCH_DATATRACE_XGA	"PDT_XGA"
#define	LAUNCH_DATATRACE_SVGA	"PDT_SVGA"
#define	LAUNCH_DATATRACE_VGA	"PDT_VGA"

#define	LAUNCH_NEX_TS_XGA	"PTS_XGA"
#define	LAUNCH_NEX_TS_SVGA	"PTS_SVGA"
#define	LAUNCH_NEX_TS_VGA	"PTS_VGA"
#define	LAUNCH_NEX_TS_QVGA	"PTS_QVGA"

/*todo 2008.07.18 [NSV810] ﾃﾞﾊﾞｲｽﾓﾆﾀ起動引数*/
#define	LAUNCH_START_DATATRACE		"0"		/*ﾃﾞｰﾀﾄﾚｰｽ起動*/
#define	LAUNCH_START_DEVICEMONITOR	"1"		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ起動*/

#define	LAUNCH_DEVMON_SCR_REGISTERED	"0"		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：登録ﾓﾆﾀ画面*/
#define	LAUNCH_DEVMON_SCR_CONTINUOUS	"1"		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：連続ﾓﾆﾀ画面*/
#define	LAUNCH_DEVMON_SCR_ERRINFO		"2"		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：故障情報画面*/
#define	LAUNCH_DEVMON_SCR_SWITCHBOX		"3"		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：ｽｲｯﾁﾎﾞｯｸｽ*/

/* 電断時の起動モジュールファイル名 */
#define RESTART_START_FILE	"/fr0/sys/aptextexecldrmt"
#define RESTART_CF_PROCON_FILE		"/h0/procon/Connect.tmp"
#define RESTART_SYS_PROCON_FILE		"/fr0/tool/procon/Connect.tmp"

/* [NSV700] CFプロコン、再起動用定義 */
#define PROGEXECFILE	"/fr0/sys/aptextprog"
#define PROG_PROCON_CS	"/at0/procon/aptextexecprocon.sh\n"
#define PROG_PROCON_C	"/at0/proconC/aptextexecprocon.sh\n"

/* NSV850 NEXトラブルシュータ */
#define TS_EXECFILE		"/fr0/sys/aptextexects"

/* ランチャー用共通ハンドル定義 */
#define PLCMON_MOD_NUM		(5)			/* ﾗﾀﾞｰﾓﾆﾀ関連ﾓｼﾞｭｰﾙ数 */
#define PLCFONT_MOD_NUM		(42)		/* ﾗﾀﾞｰﾓﾆﾀ関連ﾌｫﾝﾄﾓｼﾞｭｰﾙ数 */

typedef struct _PLAUNCH_HANDLE {
	mh_com *mh_Run[2];					/* Run/TrendProcのﾓｼﾞｭｰﾙﾍｯﾀﾞ(未使用) */
	process_id  pid_run[2];				/* Run/TrendProcのプロセスID */
	mh_com *mh_plcmon[PLCMON_MOD_NUM];	/* plcmon/ploconのﾓｼﾞｭｰﾙﾍｯﾀﾞ*/
	mh_com *mh_fnt[PLCFONT_MOD_NUM];	/* ﾌﾟﾛｺﾝ用ﾌｫﾝﾄのﾓｼﾞｭｰﾙﾍｯﾀﾞ*/
	process_id  pid_plcmon[2];			/* ラダーモニタのプロセスID */
	mh_com *mh_dataTrace;				/* データトレースのﾓｼﾞｭｰﾙﾍｯﾀﾞ(未使用)	todo [NSV800] 2008/02/21 */
	process_id  pid_datatrace;			/* データトレースのプロセスID			todo [NSV800] 2008/02/21  */
	mh_com *mh_SysTool;					/* ｷｬﾘﾌﾞﾚｰｼｮﾝのﾓｼﾞｭｰﾙﾍｯﾀﾞ(未使用)	todo [NSV810] 2008/08/19 */
	process_id  pid_SysTool;			/* ｷｬﾘﾌﾞﾚｰｼｮﾝのプロセスID			todo [NSV810] 2008/08/19  */
	mh_com *mh_NexTS;					/* NEXﾄﾗﾌﾞﾙｼｭｰﾀのﾓｼﾞｭｰﾙﾍｯﾀﾞ(未使用)	todo [NSV850] 2010/09/27 */
	process_id  pid_nexTS;				/* NEXﾄﾗﾌﾞﾙｼｭｰﾀのプロセスID			todo [NSV850] 2010/09/27  */
	process_id  pid_end;				/* 終了したプロセスID取得用 */
	status_code	st_end;					/* 終了したプロセスのステータス */
	process_id	p_pid;					/* NS_Launcherの process id */
} LAUNCH_HANDLE,*PLAUNCH_HANDLE;

/* 起動処理関数定義 */
typedef struct _START_FUNC_LIST {
	int (*func)(PLAUNCH_HANDLE pHandle, int nParam, int nFunc);
} START_FUNC_LIST,*PSTART_FUNC_LIST;

/* 終了処理関数定義 */
typedef struct _END_FUNC_LIST {
	int (*func)(PLAUNCH_HANDLE pHandle, int nParam, int nFunc);
} END_FUNC_LIST,*PEND_FUNC_LIST;

/* 処理関数定義 */
int NS_StartMain( PLAUNCH_HANDLE pHandle,int nCode );
void NS_EndMain( PLAUNCH_HANDLE pHandle,int nCode );
int NS_StartRun( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
void NS_EndRun( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
int NS_StartPlcMon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
void NS_EndPlcMon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
int NS_StartProcon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
void NS_EndProcon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
/* todo . 2008/02/21 [NSV800] ﾃﾞｰﾀﾄﾚｰｽ強化 */
int NS_StartDataTrace( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
void NS_EndDataTrace( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
/*todo . 2008.07.18 [NSV810]ﾃﾞﾊﾞｲｽﾓﾆﾀXGA化*/
int NS_StartDevMon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
void NS_EndDevMon( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
/* todo . 2008/08/19 [NSV810] ｷｬﾘﾌﾞﾚｰｼｮﾝ設定 */
int NS_StartSysTool( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
void NS_EndSysTool( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
/* todo . 2010.09.24 [NSV850] NEXトラブルシュータ */
int NS_StartNexTS( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );
void NS_EndNexTS( PLAUNCH_HANDLE pHandle, int nParam, int nFunc );


/* エラー定義 */
#define NS_TRENDPROC_START_FAILURE		200
#define NS_RUN_START_FAILURE			201
#define NS_WINMGR_START_FAILURE			210
#define NS_PLCMON_START_FAILURE			211
#define NS_DATATRACE_START_FAILURE		212			/* todo 2008/02/21 [NSV800] ﾃﾞｰﾀﾄﾚｰｽ起動失敗 */
#define NS_DEVICEMONITOR_START_FAILURE	213			/* todo 2008.07.18 [NSV810] ﾃﾞﾊﾞｲｽﾓﾆﾀ起動失敗 */
#define NS_SYSTOOL_START_FAILURE	214			/* todo 2008.07.18 [NSV810] ﾃﾞﾊﾞｲｽﾓﾆﾀ起動失敗 */
#define NS_NEXTS_START_FAILURE			215			/* todo 2011.01.29 [NSV850] トラブルシュータ起動失敗 */

#define NS_FONT_PBTC_4832_0101_LOAD_FAILURE	110
#define NS_FONT_PBTS_4832_0101_LOAD_FAILURE	111
#define NS_FONT_PLCD_1616_0102_LOAD_FAILURE	112
#define NS_FONT_PLCD_1616_0202_LOAD_FAILURE	112
#define NS_WINMGR_LOAD_FAILURE				114
#define NS_PLCMON_LOAD_FAILURE				115
#define NS_PLOCON_LOAD_FAILURE				116
#define NS_SYSTOOL_LOAD_FAILURE				117

#endif /* __NS_LAUNCH__ */
