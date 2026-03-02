/*
	PnlDLog.h
		Include file for INTAPANEL data log functions
*/
#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif
#ifndef __PNLDLOG_H__
//////////////////////////////////////////////////////////////////////////////////////////////
#define __PNLDLOG_H__
///////////////////////////////////
enum e_OpeLogType {
		OPERATION_LOG_TYPE	=	0
	,	PAGECHANGE_LOG_TYPE
	,	MACROEXEC_LOG_TYPE
	,	ADDRESS_LOG_TYPE			// [NSV720]2008.2.8
	,	DEVTRANS_LOG_TYPE			// [NSV820] デバイスデータ用ログ追加
	,	LOG_ITEM_MAX
};

#define MACROERROR_LOG_TYPE	100

#define OPELOG_VERSION		0x300	// Version3
#define OPELOG_VERSION_V72	0x720	// [NSV720] /*2008.2.8*/
#define OPELOG_VERSION_V82	0x820	// [NSV820] デバイスデータ転送可能バージョン

#define MERRORLOG_VERSION	0x300	// Version3

#define LOG_DATA_RINGED		1		// log dataがリングしているか
#define LOG_RING			2		// log ring設定がされているか

//////////////////////////////////////////////////////////////////////////////////////////////
#pragma pack(2)

///////////////////////////////////
typedef struct _OPELOG_OPERATION {
	short nPage;
	short nID;
	// [APT15-021]操作ログシート対応（short nEventNo;を上位8ﾋﾞｯﾄシートNo格納用に使用する）
	unsigned short nSheetNo:8;					// シート番号（1～32）
	unsigned short nEventNo:8;					// イベント番号
} OPELOG_OPERATION,*POPELOG_OPERATION;

///////////////////////////////////
typedef struct _OPELOG_PAGE {
	short nOldPage;
	short nNewPage;
} OPELOG_PAGE,*POPELOG_PAGE;

///////////////////////////////////
typedef struct _OPELOG_MACRO {
	short nPage;
	short nID;
	// [APT15-021]操作ログシート対応（short nEventNo;を上位8ﾋﾞｯﾄシートNo格納用に使用する）
	unsigned short nSheetNo:8;					// シート番号（1～32）
	unsigned short nEventNo:8;					// イベント番号
} OPELOG_MACRO,*POPELOG_MACRO;

///////////////////////////////////
typedef struct _OPELOG_ADDRESS {
	short nID;
	short nEventNo;
} OPELOG_ADDRESS,*POPELOG_ADDRESS;//[NSV720]アドレスログ 2008.2.8

///////////////////////////////////
/// [NSV820] デバイスデータ転送用履歴データ構造体定義
typedef struct _OPELOG_DEVTRANS {
	short nGroupNo;				// グループ番号
	short nItemNo;				// アイテム番号
	short nCommErrorNo;			// エラー番号
} OPELOG_DEVTRANS,*POPELOG_DEVTRANS;

//////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////
typedef struct _PANEL_OPELOG_ITEM {
#ifdef FILETIME_VERSION
	FILETIME fTime;				/* 発生時刻			(8bytes) */
#else
	time_t fTime;				/* 発生時刻			(4bytes) */
#endif
	short nType;				/* ログタイプ(0:操作 1:画面遷移 2:マクロ 3:アドレス[NSV720]) */
	union {
		OPELOG_OPERATION operation;
		OPELOG_PAGE page;
		OPELOG_MACRO macro;
		OPELOG_ADDRESS address;		//[NSV720]アドレスログ 2008.2.8
		OPELOG_DEVTRANS transfer;	//[NSV820]デバイスデータ転送
	} data;
} PANEL_OPELOG_ITEM,*PPANEL_OPELOG_ITEM;

///////////////////////////////////
typedef struct _PANEL_MERROR_ITEM {
#ifdef FILETIME_VERSION
	FILETIME fTime;				/* 発生時刻			(8bytes) */
#else
	time_t fTime;				/* 発生時刻			(4bytes) */
#endif
	short nPage;				/* Page no. */
	short nID;					/* ID no. */
	// [APT15-021]操作ログシート対応（short nEventNo;を上位8ﾋﾞｯﾄシートNo格納用に使用する）
	unsigned short nSheetNo:8;	/* シート番号（1～32）*/
	unsigned short nEventNo:8;	/* Event No. */
	short nErrorNo;				/* Error No. */
} PANEL_MERROR_ITEM,*PPANEL_MERROR_ITEM;

///////////////////////////////////
typedef struct _PANEL_OPELOG_DATA {
	short nHead;			/* もっとも新しい操作ログの位置 (<0 : データ無し) */
	short nMax;				/* 最大何個まで履歴をメモリ上にとってあるか(Parameterによる) */
	WORD wFlag;				/* B0: 0=データは折り返してない 1=折り返している */
							/* B1: 0=リング無 1:リング有り */
//	Mh_com	head;			/* [NSV720]2008.3.14データモジュール*/
	short	nLock;			/* [NSV720]2008.3.14使用状態(0:未使用 1:使用中)*/
	short	nLog;			/* [NSV720]2008.3.14ロギング状態(0:ロギングしない 1:ロギングする)*/
	short	wVersion;		/* [NSV720]2008.3.17プロジェクトバージョン*/
	PPANEL_OPELOG_ITEM pItem;	/* 履歴データ */
	//===============================================================
	//[NSV3 Porting]:: operation log changes IPC shared memory
	//===============================================================
#ifdef _LINUX
	short offSetItem;		//[NSV3 Porting] for offset (operation log)
#endif
} PANEL_OPELOG_DATA,*PPANEL_OPELOG_DATA;

///////////////////////////////////
typedef struct _PANEL_MERROR_DATA {
	short nHead;			/* もっとも新しいマクロエラーの位置 (<0 : データ無し) */
	short nMax;				/* 最大何個まで履歴をメモリ上にとってあるか(Parameterによる) */
	WORD wFlag;				/* B0: 0=データは折り返してない 1=折り返している */
							/* B1: 0=リング無 1:リング有り */
	PPANEL_MERROR_ITEM pItem;	/* 履歴データ */
} PANEL_MERROR_DATA,*PPANEL_MERROR_DATA;

///////////////////////////////////
typedef struct _PANEL_OPELOG_LOGHEADER {
#ifdef _LINUX
	long wVersion;					// バージョン
	long lSize[2];					// 格納データ数/もっとも新しいアラームの位置
	long lOneRecordSize;			/* 1 recordのバイト数 */
	long wFlag;						// B0: 0=データは折り返してない 1=折り返している
	WORD dummy[6];
#else /*_LINUX*/
	WORD wVersion;					// バージョン
	long lSize;						/* 格納データ数 */
	long lOneRecordSize;			/* 1 recordのバイト数 */
	WORD dummy[11];
#endif /*_LINUX*/
} PANEL_OPELOG_LOGHEADER,*PPANEL_OPELOG_LOGHEADER;

///////////////////////////////////
typedef struct _PANEL_MERROR_LOGHEADER {
#ifdef _LINUX
	long wVersion;					// バージョン
	long lSize[2];					// 格納データ数/もっとも新しい位置
	long lOneRecordSize;			/* 1 recordのバイト数 */
	long wFlag;						// B0: 0=データは折り返してない 1=折り返している
	WORD dummy[6];
#else /*_LINUX*/
	WORD wVersion;					// バージョン
	long lSize;						/* 格納データ数 */
	long lOneRecordSize;			/* 1 recordのバイト数 */
	WORD dummy[11];
#endif /*_LINUX*/
} PANEL_MERROR_LOGHEADER,*PPANEL_MERROR_LOGHEADER;

#pragma pack()

//////////////////////////////////////////////////////////////////////////////////////////////
#ifdef _LINUX
short ClrLogHead( long );	/* 操作ログ、エラーログのヘッダークリア 2000.10.03 */
#define DATALOG_FDIR	"log"
#define MAKE_OPELOG_PATH_FNAME     "/r0/Operat.log"			/*	操作ログファイル生成用(BIN) */
#define MAKE_MERRORLOG_PATH_FNAME  "/r0/MacroErr.log"		/*	マクロエラーログファイル生成用(BIN) */
#define MAKE_CSVLOG_PATH		    "/at0/log"			/*	ログファイル生成ディレクトリ用(CSV) */
//===============================================================
//[NSV3 Porting]:: USB Support
//===============================================================
// NSV3 Porting: USB support
#define MAKE_CSVLOG_PATH_USB		    "/uat0/log"

#define MAKE_OPELOG_PATH_TFNAME    "/at0/log/Operat.csv"	/*	操作ログファイル生成用(CSV) */
// NSV3 Porting: USB support
#define MAKE_OPELOG_PATH_TFNAME_USB    "/uat0/log/Operat.csv"
#define MAKE_MERRORLOG_PATH_TFNAME "/at0/log/MacroErr.csv"	/*	マクロエラーログファイル生成用(CSV) */
// [NSV3 Porting]: USB support
#define MAKE_MERRORLOG_PATH_TFNAME_USB "/uat0/log/MacroErr.csv"

/*[NSV720] 操作ログ強化 2008.3.4 >>*/
#define MAKE_CSVLOG_PATH_V72	    "/at0/log/operat"				/*	ログファイル生成ディレクトリ用(CSV) */
// NSV3 Porting: USB support
#define MAKE_CSVLOG_PATH_V72_USB	    "/uat0/log/operat"
#define MAKE_OPELOG_PATH_TFNAME_V72 "/at0/log/operat/Operat_%02d%02d%02d_%02d%02d%02d.csv"
// NSV3 Porting: USB support
#define MAKE_OPELOG_PATH_TFNAME_V72_USB "/uat0/log/operat/Operat_%02d%02d%02d_%02d%02d%02d.csv"
/*[NSV720] 操作ログ強化 2008.3.4 <<*/
																	/*	操作ログファイル生成用(CSV) */

#define OPELOG_WKFILE0  "/r0/opelog0.lst"	/* 操作ログ（発生順）*/
#define OPELOG_WKFILE1  "/r0/opelog1.lst"	/* 操作ログ（頻度順）*/
/*[NSV720] 操作ログ強化 2008.3.4 >>*/
//===============================================================
//[NSV3 Porting]:: File name correction
//===============================================================
#define OPELOG_WKFILE00  "/r0/opelogf0.lst"	/* [NSV720]操作ログ（発生順）フレーム２ 2008.2.15 */			//[NSV3 Porting]: to match file name
#define OPELOG_WKFILE11  "/r0/opelogf1.lst"	/* [NSV720]操作ログ（頻度順）フレーム２ 2008.2.15 */			//[NSV3 Porting]: to match file name
/*[NSV720] 操作ログ強化 2008.3.4 <<*/
#define MERRLOG_WKFILE0 "/r0/errlog0.lst"	/* エラーログ（発生順）*/
#define MERRLOG_WKFILE1 "/r0/errlog1.lst"	/* エラーログ（頻度順）*/
#else /*_LINUX*/
#define MAKE_OPELOG_PATH_FNAME TEXT("%s\\%s\\Operat.log")		/*	操作ログファイル生成用(BIN) */
#define MAKE_MERRORLOG_PATH_FNAME TEXT("%s\\%s\\MacroErr.log")	/*	マクロエラーログファイル生成用(BIN) */
#define MAKE_OPELOG_PATH_TFNAME TEXT("%s\\%s\\Operat.csv")		/*	操作ログファイル生成用(CSV) */
#define MAKE_MERRORLOG_PATH_TFNAME TEXT("%s\\%s\\MacroErr.csv")	/*	マクロエラーログファイル生成用(CSV) */

/*[NSV720] 操作ログ強化 2008.3.4 >>*/
#define MAKE_OPELOG_PATH_TFNAME_V72 "%s\\%s\\Operat_%02d%02d%02d_%02d%02d%02d.csv"
/*[NSV720] 操作ログ強化 2008.3.4 <<*/

#endif /*_LINUX*/

#endif //__PNLDLOG_H__
