/// 	Communication Managerヘッダファイル(C24依存部->NS専用に定義追加)
/**
 * @file c200com.h
 *	C24用のﾍｯﾀﾞﾌｧｲﾙをNS用に構造体および定義を追加 \n
 *	作成者 H.Fuke '95.08.23～
*/
#ifndef ___C200COM_H___
#define ___C200COM_H___

// 変更履歴 02/12/19 一部の関数のI/Fを変更	*A*

#include <tchar.h>

/********************************************************************
*																	*
*	グローバル定義													*
*																	*
********************************************************************/
#ifndef NO_ERROR
#define NO_ERROR	0
#endif
#ifndef INCL_DOSDATETIME
#define INCL_DOSDATETIME
#endif

#define C200H_CONFIG_FILE 		"C200H%02d.CFG"
#define C200H_CONFIG_FILE_ENG 	"C200H%02dE.CFG"
#define FGWAPT_INI_FILE 		"/fr0/etc/FgwAPT.ini"
#define SYSTEM_INI_FILE 		"/fr0/etc/System.ini"
#define HOSTTABLE_INI_FILE		"/fr0/etc/Hosttable.ini"

#define MAX_HOST_NUM		255			/* 最大ホスト登録数 (NSJ対応:100→255) */

/****************************************************************************/
/* ネットワーク定義															*/
/****************************************************************************/
#define UNIT_ADDR_RUN	51				/*  FGWに接続するﾕﾆｯﾄ号機ｱﾄﾞﾚｽRUN用 */
#define UNIT_ADDR_MCP	52				/*  FGWに接続するﾕﾆｯﾄ号機ｱﾄﾞﾚｽﾏｸﾛ用 */
#define UNIT_NAME_RUN 	"HMI_RUN1"		/*  FGWに接続するﾕﾆｯﾄ名称RUN用 		*/
#define UNIT_NAME_MCP 	"HMI_RUN2"		/*  FGWに接続するﾕﾆｯﾄ名称ﾏｸﾛ用 		*/

#define EVENT_UNIT_ADDR		0			/*  FGW ｲﾍﾞﾝﾄﾒﾓﾘ のUNIT番号			*/
#define EVENT_NODE_ADDR		0			/*  FGW ｲﾍﾞﾝﾄﾒﾓﾘ のNODE番号			*/
#define EVENT_NET_ADDR		0			/*  FGW ｲﾍﾞﾝﾄﾒﾓﾘ のNET番号			*/
#define NTLK0_NET_ADDR		111			/*  FGW NTLK0 のNET番号				*/
#define NTLK0_NODE_ADDR		1			/*									*/
#define NTLK0_UNIT_ADDR		0/*111*/	/*  								*/
#define NTLK1_NET_ADDR		112			/*  FGW NTLK1 のNET番号				*/
#define NTLK1_NODE_ADDR		1			/*									*/
#define NTLK1_UNIT_ADDR		0/*112*/	/*  								*/

/****************************************************************************/
/* 各種最大定義																*/
/****************************************************************************/

/****************************************************************************/
/* 各種通信処理定義															*/
/****************************************************************************/
#define BIN     			1			/* ﾃﾞｰﾀ型定義(BIN)					*/
#define HEX     			2			/* ﾃﾞｰﾀ型定義(HEX)					*/
#define OCT     			3			/* ﾃﾞｰﾀ型定義(OCT)					*/
#define DEC2    			4			/* ﾃﾞｰﾀ型定義(DEC２バイト)			*/
#define DEC3    			5			/* ﾃﾞｰﾀ型定義(DEC３バイト)			*/
#define DEC4    			6			/* ﾃﾞｰﾀ型定義(DEC４バイト)			*/

#define DATA_BIT			0						/* ﾃﾞｰﾀﾋﾞｯﾄ処理			*/
#define DATA_SHORT			1						/* ﾃﾞｰﾀﾜｰﾄﾞ処理			*/

/// 2002.12.07 add by S.Nakata
#define MULTIWRITE_TYPE			0		/// 通常書き込み処理
#define WRITEREQ_TYPE			1		/// マクロ要求書込み処理


/* 00/09/26  $SB/$SWﾀｲﾌﾟ追加 */
#define DATA_SB				10						/* $SBタイプ			*/
#define DATA_SW				11						/* $SWタイプ			*/
#define DATA_WRITE			20						/* 書き込みタイプ		*/

#define QQPORT_NUM 			2						/* QQするポート数		*/

#define COMM_BUF_SIZ		1024	/* 書き込み送信用ﾊﾞｯﾌｧｻｲｽﾞ 00/10/10 300->1024 */
#define MAX_PLCS			32						/* PLC最大接続数(未使用	*/
#define OFFLINE				0

#define	NONE				0
#define	SEND_RCV			1			/* 現在、書込み受信待機中を示す		*/
#define	RCV_RCV				2			/* 現在、読出し受信待機中を示す		*/

/****************************************************************************/
/*	CIO/TIM/CNT	ｱﾄﾞﾚｽ種別対応												*/
/****************************************************************************/
#define CIO_BOUND	2555
#define CIO_BOUND_1	2592	/* 96*27		*/
#define TIM_BOUND	2047	
#define TIM_BOUND_1	2112	/* 96*22 		*/
#define CNT_BOUND	4095	/* 2047+2048 	*/
#define CNT_BOUND_1 4160	/* 2047+96*22 	*/

#define CIO_C_BOUND			255				/* CIO Cｼﾘｰｽﾞの切れ目 		*/
#define CIO_C_BOUND_1		256				/* CIO Cｼﾘｰｽﾞの切れ目＋１	*/
#define CIO_C_MAP_BOUND		(96*3)			/* CIO Cｼﾘｰｽﾞﾏｯﾌﾟの切れ目(288)*/

#define PRIO_CLASS_NUM 3					/* 優先レベル数 					*/

#define PORT_NO_USE		-1					/* ポート使用可能フラグ				*/
#define PORT_EVT_NUM	0					/* ＰＴメモリ用ポート番号＆ＳＩＤ	*/
#define PORT_A_NUM		1					/* ポートＡ用ポート番号＆ＳＩＤ		*/
#define PORT_B_NUM		2					/* ポートＢ用ポート番号＆ＳＩＤ		*/
#define PORT_ETN_NUM	3					/* イーサネット用ポート番号＆ＳＩＤ	*/

#define WRITE_RETRY_RESET 		0
#define WRITE_RETRY_ALL_RESET 	1
#define SET_RETRY_MODE_APPEND 	0			/* append to the end of retry table */
#define SET_RETRY_MODE_INSERT	1			/* insert to the beginging of the retry table */

#define DLG_SHOW		1	  				/* 自動復帰ありの場合でも異常ﾀﾞｲｱﾛｸﾞ表示する */
#define DLG_NOT_SHOW	0	  				/* 自動復帰ありの場合は異常ﾀﾞｲｱﾛｸﾞを表示しない */

// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
//#define AD_SYSRCV	 	899					/* システム設定で受信フラグとして使用 */
#define FINS_EV_NAME 	"FINS_SEND_RECV"	/* 送受信完結型用イベント名           */

/// システムメモリタイプ
typedef enum _SYSTEM_MEMORY_TYPE{
	SB_TYPE = 0,		/*	$SB通信処理中				*/
	SW_TYPE,			/*	$SW通信処理中				*/
	SE_TYPE,			/*	$SW通信処理中				*/
	NOT_SBSW_TYPE = -1	/*	ﾓﾆﾀ通信処理中				*/
};

#define FINS_SID_REQ_VAL    255				/* 一括読み出し用 				*/

/********************************************************************************
*																				*
*	構造体																		*
*																				*
*********************************************************************************/

/* メモリリンクアクセス用テーブル情報 */
typedef struct _MEMLINK_TBL {

	short sComNum;					/*	==0:PORTA	==1:PORTB				*/

	short sMLK_NetAddr;				/* ﾒﾓﾘﾘﾝｸﾕﾆｯﾄﾈｯﾄﾜｰｸｱﾄﾞﾚｽ(=0) 	*/
	short sMLK_NodeAddr;			/* ﾒﾓﾘﾘﾝｸﾕﾆｯﾄﾉｰﾄﾞ番号 (=0)		*/
	short sMLK_UnitAddr;			/* ﾒﾓﾘﾘﾝｸﾕﾆｯﾄﾕﾆｯﾄ番号 (=43,48)	*/

	BYTE ucBType;					/* $B用ｱﾄﾞﾚｽ種別(=0x00) */
	BYTE ucWType;					/* $W用ｱﾄﾞﾚｽ種別(=0x02) */
	
}MEMLINK_TBL, *PMEMLINK_TBL;


///< 通信処理用外部変数構造体定義（C200H用CMのものを流用）
///< 通信処理でモニタ制御するために必用なデータを集めた構造体として使用する
typedef struct _C200HCM_GLOBALS {

	///	通信パラメータ用領域
	short sRetry;					///< 通信リトライ（0-255）
	long lTimeOut;					///< 通信タイムアウトmsec(0-10秒)
	HANDLE hfCom;					///< 通信ポートのファイルハンドル(起動時に呼び出されるFins_new関数からの戻り値がｾｯﾄされる)

	MEMLINK_TBL	MemLinkTbl;			/* メモリリンク用情報テーブル */

	short hostCount;  				/// @todo 登録ホスト数 (通信処理改善STEP2暫定処置・URL対応後消去予定 2003/07/18 m.abe)
	HANDLE	hfCproc;				///< CPROC用ハンドル[NSV6]

} C200HCM_GLOBALS;



/*****	ホストIDデコード用構造体	*****/
struct comms_data_type {
        char    dev;
        char    dev2;
        short   low;
        short   high;
        char    add_type;
        char    device_type;
};

// Finsコマンドヘッダー(99/06/18)
typedef struct _FCMDHED{
		BYTE		ucCmd1;
		BYTE		ucCmd2;
		BYTE		ucType;
		WORD		wAddr;
		BYTE		ucBit;
		WORD		wCnt;
} FCMDHED;
	
/// iniファイル用セクション、キー構造体
typedef struct _SYSTEM_KEY_LIST{
	CHAR szKey1[32];
	CHAR szKey2[32];
	CHAR szDefault[32];
}SYSTEM_KEY_LIST, *PSYSTEM_KEY_LIST;

/// System.ini用キーリストテーブル
const SYSTEM_KEY_LIST sys_key[] = {

	/* 初期設定 0-2 */
	{"Initial", "TouchSound", 	"OFF" },		/*  */
	{"Initial", "Buzzer", 		"ERRON" },		/* ON/OFF/ERRON */
	{"Initial", "BackLight", 	"High"},		/* NS-Dの設定なし(Hight/Mid/Low) */
	/* ｽｸﾘｰﾝｾｰﾊﾞ 3-4 */
	{"ScreenSaver", "Mode",		"None"},		/*  */
	{"ScreenSaver", "Time",		"255"},			/*  */
	/* 通信  5*/
	{"Com", "AutoRevert",		"False"},		// 未使用

	/* EmMemory 6-14 */
	{"EmMemory_$SB", "NSBBasic",	"True"},	// 未使用
	{"EmMemory_$SB", "NSBExt", 		"False"},	// 未使用
	{"EmMemory_$SW", "NSWDisp", 	"True"},	// 未使用
	{"EmMemory_$SW", "NSWPopup", 	"False"},	// 未使用
	{"EmMemory_$SW", "NSWPt", 		"False"},	// 未使用
	{"EmMemory_$SW", "NSWDate", 	"False"},	// 未使用
	{"EmMemory_$SW", "NSWAlarm", 	"False"},	// 未使用
	{"EmMemory_$SW", "NSWMacro", 	"False"},	// 未使用
	{"EmMemory_$SW", "NSWIndex", 	"False"},	// 未使用

	/* 通信  15-23 */
	{"Com", "CommInterval",			"50"},		// 2004.05.24 [NSV6]ﾗﾝ独自のﾒｯｾｰｼﾞ通信ﾀｲﾏ定義とする
	{"Com", "ScreenTimeOut",        "3"},
	{"Com", "TimeOut",              "3" },
	{"Com", "RetryCnt",				"3"},
	{"Com", "VsmemInterval",		"99"},		// 2004.05.24 [NSV6]SB/SW監視用ﾒｯｾｰｼﾞ通信ﾀｲﾏ定義
	{"Com", "SBSW_cycle",			"1"},		// 未使用
	{"Com", "UserInterval",  		"400"},		// 未使用
	{"Com", "MsgLog",  				"False"},	// ﾃﾞﾊﾞｯｸﾞ用
	{"Com", "MaxRetryBuffer", 		"16"},		// 2003.04.09 add by ON残り対策 書き込みリトライバッファの最大を定義（ON/OFFのみ有効)
												// [NSV6]CPROC化に伴いﾃﾞﾌｫﾙﾄ46→16に変更

	/* 初期設定 24 */
	{"Initial", "CyclicConst", 	"5"},			// [NSV6]2004.04.26 周期定数 
	{"Initial", "CFWarningSize",	"1024"},	// [NSV6]2004.05.06 ﾒﾓﾘｶｰﾄﾞ残容量警告ｻｲｽﾞ

	/* $SWのBCD／バイナリフラグ 26-33 */		// 2004-04-27	NSV6 BCD／バイナリフラグ追加
	{"EmMemory_$SW", "NSWDispBIN",	"0"},
	{"EmMemory_$SW", "NSWPopupBIN",	"0"},
	{"EmMemory_$SW", "NSWPtBIN",	"0"},
	{"EmMemory_$SW", "NSWDateBIN",	"0"},
	{"EmMemory_$SW", "NSWAlarmBIN",	"0"},
	{"EmMemory_$SW", "NSWMacroBIN",	"0"},
	{"EmMemory_$SW", "NSWIndexBIN",	"0"},
	{"EmMemory_$SW", "NSWTrendBIN",	"0"},
	/* $SWのBCD／バイナリフラグ 34 */			// NSV62:BCD／バイナリフラグ追加
	{"EmMemory_$SW", "NSWDblkBIN",	"0"},
	{"Language",	 "LangNum",		"0"},
	// [NSV660]$SWのBCD／バイナリフラグ 36
	{"EmMemory_$SW", "NSWLOGINBIN","0"},	//　$SW39ﾛｸﾞｲﾝ/ﾛｸﾞｱｳﾄ　BCD/ﾊﾞｲﾅﾘ
	// [NSV660]ログイン機能定義 37-41
	{"Password", "PasswordMode","0"},		// 機能選択情報（0:ﾊﾟｽﾜｰﾄﾞ/1:ﾛｸﾞｲﾝ機能）
	{"Password", "TimeOutCheck","0"},		// ﾀｲﾑｱｳﾄ時間設定有無（0:なし/1:あり）
	{"Password", "TimeOut","0"},			// ﾀｲﾑｱｳﾄ時間（分）
	{"Password", "ChangeScreen","0"},		// ﾛｸﾞｱｳﾄ時画面切替有無（0：なし/1:あり）
	{"Password", "LogoutScreen","0"},		// ﾛｸﾞｱｳﾄ時画面切替番号
/// 2006.09.13	[NSV670] NT互換標準化対応
/// Ver6.606ではNT互換は対応していないが、インデックスがずれるのでいれておく
	/* NT互換フラグ 42 */
	{"Initial", "NT_Compatible","0"},
/// 2006.09.27	[NSV670]シリアル起動改善
	/* 排他制御なしフラグ 43 */
	{"Com", "SerialInclusive", "0"},
	// 2007.04.13 /* CJK統合優先順位 44 */
	{"Font", "CJKPriority", "0"},
	// 2007.04.21 [NSV700]$SWのBCD／バイナリフラグ 45
	{"EmMemory_$SW", "NSWAlarmClearBIN",	"0"},	//　$SW40ｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ　BCD/ﾊﾞｲﾅﾘ

	{"Tag","TagCompMessage","1"},			// タグ照合時にメッセージ表示する／しないフラグ（0以外(1):する/0:しない）[46]

	{"Initial","Brightness","0"},			// LEDバックライト輝度(32段階) : 0=3段階/ 1～32:32段階 [47]
	// 間接指定パスワードのレベル[NS] 2014.09.16 パスワードの間接指定対応
	{"Password", "Level", "0"},				//間接指定パスワードのレベル
	{"Password", "AddrDump", "0"},			//パスワード間接指定アドレス
};

typedef enum {
	ConfigInf_LadrMon = 0,		//ﾗﾀﾞｰﾓﾆﾀ起動確認ﾒｯｾｰｼﾞ表示ﾌﾗｸﾞ
	ConfigInf_Max
} COONFIGINFO_SETTING;

/********************************************************************
*																	*
*	関数定義														*
*																	*
********************************************************************/
short FinsRetryConfirm( SHORT sStn,BYTE ucCmd1,BYTE ucCmd2,SHORT nErr1,SHORT nErr2,PCHAR pcAddr,SHORT nMode);
short EipRetryConfirm( SHORT sStn,BYTE* pResp,PCHAR pcAddr,SHORT nMode);
//unsigned long FinsTimeMinus(TIMESTAMP *ptsOne1, TIMESTAMP *ptsOne2);

void  unexpected( char *str, long l );

/// V3.0 2002.08.26 add by S.Nakata
ULONG SendFinsCommand( ULONG ulRNum, char *szBuf,int *sBatchRetry);
ULONG ReadFinsCmmmand(void *pHandle, ULONG ulRNum, char *szBuf,int *sBatchRetry);
ULONG WriteResponseData(void);
// 文字列共通関数(99/06/20)
// CStrCom.cpp
long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg=0 );
short BcdToNum( char *cBcd, short nSize );
short WBcdToNum( WORD wBcd, short nFlg );
void strupr( char *buf );

#endif //___C200COM_H___
