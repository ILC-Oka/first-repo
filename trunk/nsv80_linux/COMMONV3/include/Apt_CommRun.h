// ==========================================================================
// @(h) Apt_CommRun.h 			ver 01.01 ( 2000.09.05 上原　智良 )
// @(h) Apt_CommRun.h 			ver 01.00 ( 1999.11.24 上原　智良 )

// @(s)
// A-PT用共通Run用ヘッダー
// 本ファイルはユーザ関数／定義部品で共通的に
// 使用する定数や変数に関するヘッダーファイルである。
//				 
// ==========================================================================

// 2000.09.05	INI読み込みをバッファサイズを定義
// 2000.09.07	LocalNetworksの最大数を定義
// 2002.12.13	三菱用の定義を追加	*A*
// 2004.03.16	モデム用の定義を追加(NSV6)
// [NSV800] 20080324 デバイスモニタのCJ2対応
// ==========================================================================

#ifndef _APT_COMMRUN_H_INC
#define _APT_COMMRUN_H_INC 1

#include	<tchar.h>


// ==========================================================================
//	定数宣言
// ==========================================================================

#define TSW_MESH_X			16				///< TSWのメッシュサイズ（横）
#define TSW_MESH_Y			16				///< TSWのメッシュサイズ（縦）
#define SCRN_SIZE_X			800				///< 画面サイズ（横）
#define SCRN_SIZE_Y			600				///< 画面サイズ（縦）

/* ----- Ini file ----- */
#define INITYP_NON			0				///< 処理無し
#define INITYP_SHORT		1				///< 数値データ
#define INITYP_IP			2				///< IPアドレスタイプ(0.0.0.0)
#define INITYP_UNITEXT		3				///< UNICODE文字列
#define INITYP_TEXT			4				///< 文字列(数値変換用)
#define INITYP_TIMEOUT		5				///< タイムアウトデータ(値×1000-100)

#ifdef _LINUX
#define CMU_INI_FILENAME		_T("/ComuConfig.ini")
#else  /*LINUX*/
#define CMU_INI_FILENAME		_T("\\ComuConfig.ini")
#endif /*LINUX*/

/* システムメニューで汎用使用する$TRの先頭アドレスとサイズ 2000.09.05 */
#define ADR_SYSMENU_TR		30		///< $TR先頭
#define SZ_SYSMENU_TR		770		///< $TR最後
#define SZ_SYSMENU_XGA_TR	834		///< $TR最後(XGA:NS15)

/* INI読み込みサイズ 2000.09.05 */
#define SZ_INI_NORMAL		128		///< /* 通常のINI読み込みサイズ */
#define SZ_INI_IPTABLE		6144	///< /* IPTableの最大 */
#define SZ_INI_ROUTEPATH	260		///< /* ルートパスの読み込みサイズ */ /*NSV800*/

/*  FgwAPT.ini - RouteTable - LocalNetworks 最大値追加 2000.09.07 */
#define MAX_LOCALNETWORKS	20		///< /* LocalNetworks最大数 */

/* 通信方式定義 */
//#define NET_NTLINK			1		///< /* NT Link    */
//#define NET_ETN				2       ///< /* Ethernet   */

/* APT接続ﾈｯﾄﾜｰｸ番号 */
#define NETNO_SERIAL_A		111		///< シリアルAのネットワーク番号
#define NETNO_SERIAL_B		112		///< シリアルBのネットワーク番号
#define NETNO_SERIAL_RUTA	116		///< ？のネットワーク番号
#define NETNO_SERIAL_RUTB	117		///< ？のネットワーク番号


/* プロトコル種別 */
#define	FGW_SERVICE			11
#define HLK0				"HLK0"		///< 上位リンク ポートA
#define HLK1				"HLK1"		///< 上位リンク ポートB
#define NTLK0				"NTLK0"		///< NTリンク ポートA
#define NTLK1				"NTLK1"		///< NTリンク ポートB
#define BCR0				"BCR0"		///< バーコードリーダA
#define BCR1				"BCR1"		///< バーコードリーダB
#define FGWETN				"ETN"		///< Ethernet
#define CLK					"CLK"		///< Contoller Link
#define CS1INN0				"CS1INN0"	///< SYSMAC-CSボード(NSJ背面部のPLCボード)
#define MPRO0				"MPRO0"		/*A*/
#define MPRO1				"MPRO1"		/*A*/
#define THERMO0				"THERMO0"	/*B*/
#define THERMO1				"THERMO1"	/*B*/
#define MEMLINK0			"MEMLINK0"	/*B*/
#define MEMLINK1			"MEMLINK1"	/*B*/
#define HSVM0				"HSVM0"		/*NSV6*/
#define HSVM1				"HSVM1"		/*NSV6*/
#define MVEN0				"MVEN0"		/*NSV660*/
#define MVEN1				"MVEN1"		/*NSV660*/
#define CWAYF0				"CWAYF0"	/*NSV660*/
#define CWAYF1				"CWAYF1"	/*NSV660*/
#define ETN_CIP				"ETN_CIP"	/*NSV800*/
#define APETN               "APETN"     /*MODBUSTCP*/

/// プロトコル番号定義
typedef enum _PROTOCOL_NUMBER{
	PRT_NONE = 1,				/*A 1*/
	PRT_NTLK1,					/*A 2*/
	PRT_NTLKN,					/*A 3*/
	PRT_MPRO,					/*A 4*/
	PRT_BCR,					/*A 5*/
	PRT_THERMO,					/*B 6*/
	PRT_MEMLINK,				/*B 7*/
	PRT_HLK,					/*B 8*/
	PRT_HSVM,					/*NSV6 9*/
	PRT_SENSOR,					/*NSV6 10*/
	PRT_MVEN,					/*NSV660 11*/
	PRT_MVEN_SI = 11,			/*NSV660 11*/
	PRT_MVEN_FX,				/*NSV660 12*/
	PRT_MI_C24,					/*NSV660 13*/
	PRT_CWAYF,					/*NSV660 14*/
	PRT_MVEN_RTU,				/*NSV670 15*/
	PRT_MVEN_CWAY_XD,			/*NSV700 16*/
	PRT_MVEN_DF1_SLC,			/*NSV800 17*/
	PRT_MVEN_DF1_PLC5,			/*NSV800 18*/
	PRT_MVEN_DF1_CTRL_COMPACT,	/*NSV800 19*/
	PRT_MVEN_MIQ_QNA,			/*NSV700 20*/	
	PRT_MVEN_FA_M3,				/*NSV700 21*/
}PROTOCOL_NUMBER;

/// プロトコルMAX数
#define PRT_MAX_NUM			22

/// シリアルポートA,B定義
typedef enum _SERIAL_PORT_NAME{
	SERIAL_PORTA = 0,
	SERIAL_PORTB,
}SERIAL_PORT_NAME;

/// シリアルポート数
const WORD SERIAL_PORT_NUM = 2;

/// DF1ﾌﾟﾛﾄｺﾙ判定マクロ
#define IS_DF1_PROTOCOL( Protocol ) ( Protocol == PRT_MVEN_DF1_SLC || Protocol == PRT_MVEN_DF1_PLC5 || Protocol == PRT_MVEN_DF1_CTRL_COMPACT )

/* CPU_TYPE(FgeHlk.ini) */
const char CPU_TYPE_GEN_MEMOBUS[]			= "GEN_MEMOBUS";			///< MEMOBUSユニット
const char CPU_TYPE_GEN_CWAYF_XD[]			= "GEN_CWAYF_XD";			///< XtraDriveユニット
const char CPU_TYPE_GEN_MIQ_QNA[]			= "GEN_MIQ_QNA";			///< 三菱Qシリーズ（MCプロトコル）ユニット
const char CPU_TYPE_GEN_DF1[]				= "GEN_DF1";				///< Rockwell DF1のユニット
const char CPU_TYPE_GEN_DF1_SLC[]			= "GEN_DF1_SLC";			///< Rockwell DF1 SLCのユニット
const char CPU_TYPE_GEN_DF1_PLC5[]			= "GEN_DF1_PLC5";			///< Rockwell DF1 PLC-5のユニット
const char CPU_TYPE_GEN_DF1_CTRL_COMPACT[]	= "GEN_DF1_CTRL_COMPACT";	///< Rockwell DF1 ControlLogix/CompactLogixのユニット
const char CPU_TYPE_GEN_YOKOGAWA_CLINK[]	= "GEN_YOKOGAWA_CLINK";		///< 横河FA-M3ユニット

/* DF1の通信設定関連 */
/// エラーチェック CRC-16
const char ERR_CHK_CRC[] = "CRC-16";
/// エラーチェック BCC
const char ERR_CHK_BCC[] = "BCC";
/// 二重通信モード 全二重
const char DUPLEX_FULL[] = "FULL";
/// 二重通信モード 半二重マスタ
const char DUPLEX_HALF[] = "HALF";

/* 横河FA-M3の通信設定関連 */
/// サムチェック あり
const char SUM_CHK_BCC[] = "BCC";
/// サムチェック なし
const char SUM_CHK_NONE[] = "NONE";
/// 終端文字 あり
const char TERMINATOR_CR[] = "CR";
/// 終端文字 なし
const char TERMINATOR_NONE[] = "NONE";

/* マルチベンダプロトコル判定用マクロ */
/// mltSetProfieComuInfを使用する機種判定マクロ
/// ( Siemens,三菱FX,MELSEC-A計算機リンク,MEMOBUS,XtraDrive,三菱Qシリーズ（MCプロトコル）),DF1,横河FA-M3
#define IS_USE_MLTSETPROF( Protocol ) ( Protocol == PRT_MVEN_SI || Protocol == PRT_MVEN_FX \
									|| Protocol == PRT_MI_C24 || Protocol == PRT_MVEN_RTU \
									|| Protocol == PRT_MVEN_CWAY_XD || Protocol == PRT_MVEN_MIQ_QNA \
									|| IS_DF1_PROTOCOL( Protocol )	|| Protocol == PRT_MVEN_FA_M3 )
									
/// MVEN使用判定マクロ
///（Siemens,三菱FX,MELSEC-A計算機リンク,MEMOBUS,XtraDrive,三菱Qシリーズ（MCプロトコル））,DF1,横河FA-M3
#define IS_MVEN( Protocol ) ( Protocol == PRT_MVEN_SI || Protocol == PRT_MVEN_FX \
									|| Protocol == PRT_MI_C24 || Protocol == PRT_MVEN_RTU \
									|| Protocol  == PRT_MVEN_CWAY_XD || Protocol == PRT_MVEN_MIQ_QNA \
									|| IS_DF1_PROTOCOL( Protocol )	 || Protocol == PRT_MVEN_FA_M3 )
									
/// LOCALNET91番使用判定マクロ
/// (上位リンク,Siemens,三菱FX,MELSEC-A計算機リンク,MEMOBUS,XtraDrive,三菱Qシリーズ（MCプロトコル））,DF1
#define IS_LOCALNET_TYPE_HLK( Protocol ) ( Protocol == PRT_HLK || IS_MVEN( Protocol ) )





/* 設定数 */
#define CNT_HOSTNAME		18
#define CNT_HOSTDISP		8


/* メッセージ文字列 */
#define MBT_DEVMON			0x0100
#define MBT_PRCN			0x0200

#define MBM_TIMEOUT			0x0001

#define TIT_DEVMON			"デバイスモニタ"
#define TIT_PRCN			"プロコン"

#define MES_TIMEOUT			"通信タイムアウト"


// ==========================================================================
//	構造体宣言
// ==========================================================================

#pragma pack(2)

typedef struct _CPU_FX{
		short		nMcalNo;		///< 局ｱﾄﾞﾚｽ
		short		nMcpuNo;		///< PC番号
		short		nMessageWait;	///< 伝文ウェイト
}CPU_FX, *PCPU_FX;

typedef struct _CPU_SI{
		short		nMPIAddr_PT;	///< NS MPIｱﾄﾞﾚｽ
		short		nMPIAddr_PLC;	///< PLC MPIｱﾄﾞﾚｽ
		short		nMPIAddr_MAX;	///< 最大 MPIｱﾄﾞﾚｽ
		short		nSlotNo_CPU;	///< ｽﾛｯﾄ番号
		short		nRackNo_PLC;	///< ﾗｯｸ番号
}CPU_SI, *PCPU_SI;

typedef struct _CPU_FA_M3{
		short		nErrCheck;		///< サムチェック
		short		nTerminator;	///< 終端文字
}CPU_FA_M3, *PCPU_FA_M3;


typedef struct _MVEN_INF{
	short		nSp;				///< 通信速度
	short		nDat;				///< ﾃﾞｰﾀﾋﾞｯﾄ
	short		nStop;				///< ｽﾄｯﾌﾟﾋﾞｯﾄ
	short		nPrty;				///< ﾊﾟﾘﾃｨ
	short 		nCpuType;			///< CPU形式 11:Siemense/12:FX
	union _INFO{
		CPU_FX 		stCpu_FX;		///< 三菱FX
		CPU_SI 		stCpu_SI;		///< Siemense
        CPU_FA_M3 	stCpu_FA_M3;	///< 横河FA-M3
	} data;
}MVEN_INF, *PMVEN_INF;

typedef struct _FGW_INF {				///< FinsGateway情報
	short		nSrvCnt;				///< サービス数
	short		nSerialA;				///< シリアルＡ使用情報
	short		nSerialB;				///< シリアルＢ使用情報
	short		nEtn;					///< イーサネット情報
	short		nEtherNetIP;			///< EtherNet/IP情報
	short		nClk;					///< イーサネット情報
	short		nBarSet;				///< バーコード選択中

	short		nTimeOut;				///< タイムアウト
	short		nRetryCnt;				///< リトライ回数
	short		nAutoRevert;			///< 自動復帰

	short		nHlk0_Sp;				///< SerialA情報
	short		nNtlk0_Sp;
	short		nNtlk0_No;
	short		nMpro0_Sp;				/* 三菱プロコンポート通信速度 *A*/
	short		nMpro0_2pif;			/* 三菱プロコンポート2PIF	  *A*/
	short		nBar0_Dat;
	short		nBar0_Stop;
	short		nBar0_Prty;
	short		nBar0_Sp;
	short		nThermo0_Sp;			/* 温度調節器 通信速度		  *B*/
	short		nMem0_Dat;				/* メモリリンク				  *B*/
	short		nMem0_Stop;
	short		nMem0_Prty;
	short		nMem0_Sp;
	short		nMem0_Flow;
	short		nMem0_Res;
	short		nModem0_Sp;				/* NSV6:モデム */
	short		nModem0_Dat;
	short		nModem0_Stop;
	short		nModem0_Prty;
	MVEN_INF	stMven0;					/* NSV660:MVEN */

	short		nPLCboard;				/* NSV5:PLCボード使用有無 */

	short		nHlk1_Sp;				///< SerialB情報
	short		nNtlk1_Sp;
	short		nNtlk1_No;
	short		nMpro1_Sp;				/* 三菱プロコンポート通信速度 *A*/
	short		nMpro1_2pif;			/* 三菱プロコンポート2PIF	  *A*/
	short		nBar1_Dat;
	short		nBar1_Stop;
	short		nBar1_Prty;
	short		nBar1_Sp;
	short		nThermo1_Sp;			/* 温度調節器 通信速度		  *B*/
	short		nMem1_Dat;				/* メモリリンク				  *B*/
	short		nMem1_Stop;
	short		nMem1_Prty;
	short		nMem1_Sp;
	short		nMem1_Flow;
	short		nMem1_Res;
	short		nModem1_Sp;				/* NSV6:モデム */
	short		nModem1_Dat;
	short		nModem1_Stop;
	short		nModem1_Prty;
	MVEN_INF	stMven1;				/* NSV660:MVEN */

	short		nNet;					///<ETN情報
	short		nNode;
	short		nIP[4];
	short		nSub[4];
	short		nGW[4];
	char		cMac[16];
	short		nSpeed;
	u_int16		nFTP;					/* NSV5:FTP */

	short		nClkNet;				///<CLK情報
	short		nClkNode;
	short		nClkSp;
	short		nClkStart;
	short		nClkStat;
	short		nClkStatAdr;
} FGW_INF;

typedef struct _PROFILE_INF {			///<通信設定のini file情報
#ifdef _LINUX
	char		szIni[32];					///<ファイル名
	char		szSct[32];					///<セクション名
	char		szKey[32];					///<キー名
	char		szDef[32];					///<初期値
#else
	TCHAR		szIni[32];					///<ファイル名
	TCHAR		szSct[32];					///<セクション名
	TCHAR		szKey[32];					///<キー名
	TCHAR		szDef[32];					///<初期値
#endif
	short		nType;						///<処理種別
	long		lAddr;						///<格納アドレス
	long		lNum;						///<アドレス使用個数
} PROFILE_INF;

typedef struct _INI_INF {			///<通信設定のini file情報
	char		szIni[64];					///<ファイル名
	char		szSct[32];					///<セクション名
	char		szKey[32];					///<キー名
	char		szDef[40];					///<初期値
} INI_INF;
	
typedef struct _INI_TEXTNUM {		///<ＩＮＩ数値－文字対応情報
	char		szKey[16];					///<エントリー名
	char		szData[14];					///<INI設定名
	short		nData;						///<設定値
} INI_TEXTNUM;

typedef struct _IP_ADDR	{			///<部品情報用構造体
	short		nIpAddr[4];
} IP_ADDR;

typedef struct _IP_TABLE	{		///<部品情報用構造体
	short		nTop;
	short		nCnt;
	short		*Node;
	IP_ADDR		*IpAdr;
} IP_TABLE;
	
/// [NSV800] FB/16: 読出のみなので、/fr0ではなく/r0上のファイルを参照し、読出時間を半減する
// ==========================================================================
//	テーブル・列挙型宣言
// ==========================================================================
/// HostTable.iniの情報（定義参照用）
const INI_INF HostIni_Def[] = {		//r0 -> fr0
/* 0 */	{ "/fr0/etc/Hosttable.ini",	"HOST2",	"Protocol",		"2" },
/* 1 */	{ "/fr0/etc/Hosttable.ini",	"HOST3",	"Protocol",		"2" },
/* 2 */	{ "/fr0/etc/Hosttable.ini",	"Hosts",	"Hosts",		"3" },
/* 3 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"TimeOut",		"3000" },
/* 4 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"RetryCnt",		"5" },
/* 5 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"AutoRevert",	"1" },
/* 6 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"0111Max",		"127" },
/* 7 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"NetAddr",		"1" },				/* [NSV672] */
/* 8 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"NodeAddr",		"1" },				/* [NSV672] */
/* 9 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"HostType",		"1" },				/* [NSV672] */
/* 10 */{ "/fr0/etc/Hosttable.ini",	"Hosts",	"Hosts",		"2" },				/* [NSV700] ?z?X?g????? */
/* 11 */{ "/fr0/etc/Hosttable.ini",	"HOST%s",	"HostNumber",	"0" },				/* [NSV700] ?z?X?gID */
/* 12 */{ "/fr0/etc/Hosttable.ini",	"HOST%s",	"HostName",		"0" },				/* [NSV700] ?z?X?g??*/
/* 13 */{ "/fr0/etc/Hosttable.ini",	"HOST%d",	"WordEndianInDWord",	"0" },		/* [NSV800] ?_?u?????[?h??G???f?B?A??*/
/* 14 */{ "/fr0/etc/Hosttable.ini",	"HOST%d",	"MbCharOrderInWord",	"0" },		/* [NSV800] 1??????}???`?o?C?g??????????*/
/* 15 */{ "/fr0/etc/Hosttable.ini",	"HOST%d",	"0101Max",				"127" },	/* [NSV800] 0101???*/
};

#pragma pack()



#endif			// _APT_COMMRUN_H_INC
