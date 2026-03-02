/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2002								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: MultiVendor.h												*/
/* 処 理 概 要: マルチベンダ用定義ファイル									*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/19:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
#ifndef ___MULTIVENDOR_H___
#define ___MULTIVENDOR_H___
#include "host.h"
//#include "TCHAR.h"

#if !defined(_IPSS_RUN_H) && !defined(_PNLCOMM_INC)
	//  ローカルデバイス構造体
	typedef struct _LOCAL_DEVICE{
	#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	    unsigned short nNetworkFg:1;                //  1:ネットワーク指定あり
	    unsigned short nStationFg:1;                //  1:局番指定あり
	    unsigned short nCmNo:4;                     //  CM NO.(0:CM1 ～ 15:CM16)
	    unsigned short nDev:8;						//	デバイス種類
		unsigned short xxx:2;                       //  予約(0固定)
	#else /* SH系 (上位から)*/
		unsigned short xxx:2;                       //  予約(0固定)
	    unsigned short nDev:8;						//	デバイス種類
	    unsigned short nCmNo:4;                     //  CM NO.(0:CM1 ～ 15:CM16)
	    unsigned short nStationFg:1;                //  1:局番指定あり
	    unsigned short nNetworkFg:1;                //  1:ネットワーク指定あり
	#endif /* CPU_BIGEND */
		WORD wNetwork;								//	ネットワーク番号
		WORD wStation;								//	局番
	    long lAddress;                              //  アドレス
	}LOCAL_DEVICE, *PLOCAL_DEVICE;
#endif

/****************************************************************************/
/* 各種定義																	*/
/****************************************************************************/
#define AREA_LIST_FILE_FNAME	"Area_List.def"
#define AREA_FILE_VERSION		0x0100		/// ファイルバージョン

//////////////////////////////////////////////////////////////////////////////////////
/// ＰＴメモリの範囲
//////////////////////////////////////////////////////////////////////////////////////
/// ＄Ｂ、＄ＨＢの最小範囲の初期値を設定する
#define PT_B_MIN		(0)
#define PT_HB_MIN		(0)

/// ＄Ｂ、＄ＨＢの最大範囲の初期値を設定する
#define PT_B_MAX 		65535		/// システムとしてアクセス可能な$B最大Bit範囲値(65535)
#define PT_HB_MAX 		16383		/// システムとしてアクセス可能な$HB最大Bit範囲値(16381)

/// ＄Ｗ、＄ＴＲ、＄ＨＷの最小範囲の初期値を設定する
#define PT_W_MIN		(0)
#define PT_TR_MIN		(0)
#define PT_HW_MIN		(0)

/// ＄Ｗ、＄ＴＲ、＄ＨＷの最大範囲の初期値を設定する
#define PT_W_MAX 		65535		/// システムとしてアクセス可能な$W最大CH範囲値(65535)
#define PT_TR_MAX		(2047)		/// システムとしてアクセス可能な$TR最大CH範囲値(2047)
#define PT_HW_MAX 		16383		/// システムとしてアクセス可能な$HW最大CH範囲値(16383)

/// ＄ＳＢ、＄ＳＷの最小範囲の初期値を設定する
#define PT_SB_MIN		(0)
#define PT_SW_MIN		(0)
/// ＄ＳＢ、＄ＳＷの最大範囲の初期値を設定する
#define PT_SB_MAX		(63)		/// 2004.03.24	NSV6:SBを64CHに拡張
#define PT_SW_MAX		(38)		/// 2004.10.05	NSV620:SWを38に拡張

/// ＄Ｂ、＄ＨＢの最小範囲の初期値を設定する
#define AREA_NAME_SIZE			16
#define DATA_NAME_SIZE			16
#define AREA_SET_SIZE			40

/* NSV700E DF1対応で追加 */

/// DF1の最大アドレス（longの最大値）
#define ADDR_OFFSET_MAX		2147483647

/// AddrUnitの型定義
#define UNIT_TYPE_BYTE		1
#define UNIT_TYPE_WORD		2
#define UNIT_TYPE_DWORD		4

/// FINS種別のワード種別とビット種別の区切りの値
#define FINS_KIND_WORD_TYPE		0x80

/// OMRONも含め、通常のMAXパケットCH数(Hosttable.iniの0101MAX,0102MAXの数)
#define MAX_COMM_PACKET_NUM			127
/// DF1 MAXパケット数
#define DF1_MAX_COMM_PACKET_NUM		40
/// DF1 MAXパケット数(2ワードのビット指定の場合のみ)
#define DF1_MAX_DWORD_BIT_COMM_PACKET_NUM		( 127 + 16 )
/// Siemens バイトデバイスMAXパケット数
#define S7_BYTE_MAX_COMM_PACKET_NUM		63

/****************************************************************************/
/* 構造体定義																*/
/****************************************************************************/
/// todo 1. 2003.03.03 [NSV7] デコードデータ・ヘッダー用構造体
typedef struct _AREA_LIST_FILE_HEADER{
	WORD  wFileVersion;		///< ファイルバージョン=0x0100
	WORD  wTotalHost;		///< 登録数
}AREA_LIST_FILE_HEADER;

//	todo 1. 2003.03.03 [NSV7] デコードデータ情報用構造体
//	todo 2. 2007.09.26 [NSV800] 情報を拡張
/// エリアリスト用構造体
typedef struct _AREA_LIST_FILE_DATA{
	WORD	wPlcType;						///< PLCタイプを指定する。
											///< ・SYSMAC-PLC（ﾎｽﾄﾀｲﾌﾟ0～3)
											///< ・MELSEC-PLC（ﾎｽﾄﾀｲﾌﾟ4、5）
											///< ・E5ZN（ﾎｽﾄﾀｲﾌﾟ50),E5A/E/C/GN（ﾎｽﾄﾀｲﾌﾟ51),E5A/ER（ﾎｽﾄﾀｲﾌﾟ52
	WORD	wAreaTypeID;					///< エリア種別を識別する番号
	WCHAR	szAreaType[AREA_NAME_SIZE];		///< ラン内部で扱うエリア種別を指定する。
	WCHAR	szDataPoint[AREA_NAME_SIZE];	///< RUN通信処理で扱うエリア種別を指定する。
	WORD	wMin;							///< アドレス最小値（＝０固定）
	WORD	wMax;							///< アドレス最大値（＝32767固定）
	WORD	wDeviceType;					///< デバイスタイプの定義する。（0～4368(1000100010000)）
	WCHAR	szBitDataType[DATA_NAME_SIZE];	///< ポイントデータ作成用内部データ型定義(未使用)
	WCHAR	szWordDataType[DATA_NAME_SIZE];	///< ポイントデータ作成用内部データ型定義(未使用)
	WORD	wProtocol;						///< プロトコル定義この項目は未使用とする(HostTbale.iniのﾌﾟﾛﾄｺﾛ定義と同じ)
	// todo 2.
	WORD	FinsBitKind;					///< 対象のビットFINS種別
	WORD	FinsWordKind;					///< 対象のワードFINS種別
	WORD	AddrUnit;						///< アドレスの要素単位（1:バイト 2:ワード 4:2ワード）
	WORD	AddAdr;							///< 特殊アドレス（LR、CUなど）に対応したアドレスのオフセット
	WCHAR	SysAddr[AREA_NAME_SIZE];		///< デバイス文字列（システムメモリ用、CIOのときに使用）
	WCHAR	szWordFormat[AREA_SET_SIZE];	///< ワードアドレスの表示用書式
	WCHAR	szBitFormat[AREA_SET_SIZE];		///< ビットアドレスの表示用書式
}AREA_LIST_FILE_DATA, *PAREA_LIST_FILE_DATA;

/// エリアリストデータ構造体（総ホスト登録数が付いているだけ）
typedef struct _PLC_AREALIST_DATA{
	WORD  wTotalHost;		///< 登録数
	PAREA_LIST_FILE_DATA	pAreaList;
}PLC_AREALIST_DATA, *PPLC_AREALIST_DATA;


/// デバイスのビット区切り位置用テーブル用構造体
typedef struct _PNLLD_DEVICE_TABLE{
	WORD nDeviceType;			///< PNLLD_DEVICE_TYPEビットの区切り位置
	WORD nUnit;					///< ビットの基数
	char szBitFormat[10];		///< ビットフォーマット
}PNLLD_DEVICE_TABLE, *PPNLLD_DEVICE_TABLE;

/// PLC機種によるMAXパケット数のテーブル用構造体
typedef struct _HOST_PACKET_TABLE{
	WORD	nTarget;			///< PLC機種番号
	WORD	nMaxPacketNum;		///< MAXパケットCH数
}HOST_PACKET_TABLE, *PHOST_PACKET_TABLE;


/****************************************************************************/
/* 列挙型定義																*/
/****************************************************************************/
/// PNLLDStringFromLDStruc系の処理タイプ
enum PNLLD_CONV_TYPE{
	PNLLD_TYPE_COMM = 0,		///< 通信用の文字列
	PNLLD_USER_IMAGE,			///< 表示用の文字列
	PNLLD_DEVICE_KIND			///< デバイス文字列のみ
};

/// PNLLDMakeAddStrBitPosで使用 ビット位置区切りタイプ
enum PNLLD_DEVICE_TYPE{
	PNLLD_DEVICE_OMRON = 0,		///< ビット位置区切りピリオド
	PNLLD_DEVICE_MI,			///< ビット位置なし
	PNLLD_DEVICE_MEMOBUS_MP,	///< ビット位置区切りなし
	PNLLD_DEVICE_DF1			///< ビット位置区切りスラッシュ
};


/// IPSSGetAreaListPositonで使用 検索キーのタイプ
enum AREA_LIST_SEARCH_TYPE{
	KEY_TYPE_DEVICE_KIND = 0,	///< OMRON_DEVICEのnDevで検索
	KEY_TYPE_FINS_KIND			///< FINSアドレス種別で検索
};

/// ビット位置の基数タイプ
enum PNLLD_UNIT_TYPE{
	PNLLD_TYPE_DEC = 0,			///< 10進
	PNLLD_TYPE_HEX,				///< 16進
	PNLLD_TYPE_OCT				///< 8進
};

/// IPSSGetDF1DwordBit返り値定数
enum DWORD_BIT_RETURN{
	TYPE_ADDRESS_ERROR = 0,
	TYPE_EVEN_NUMBER,
	TYPE_ODD_NUMBER,
	TYPE_NORMAL_ADDRESS
};

/****************************************************************************/
/* テーブル定義																*/
/****************************************************************************/
/// (表示用) アドレス文字列 ビット位置フォーマットテーブル
static const PNLLD_DEVICE_TABLE PNLLDBitDispDevTable[] = 
{	{ PNLLD_DEVICE_OMRON,		PNLLD_TYPE_DEC,		".%02d" },
	{ PNLLD_DEVICE_OMRON,		PNLLD_TYPE_HEX,		".%01X" },
	{ PNLLD_DEVICE_OMRON,		PNLLD_TYPE_OCT,		".%02o" },
	{ PNLLD_DEVICE_MI,			PNLLD_TYPE_DEC,		"" },
	{ PNLLD_DEVICE_MI,			PNLLD_TYPE_HEX,		"" },
	{ PNLLD_DEVICE_MI,			PNLLD_TYPE_OCT,		"" },
	{ PNLLD_DEVICE_MEMOBUS_MP,	PNLLD_TYPE_DEC,		"%02d" },
	{ PNLLD_DEVICE_MEMOBUS_MP,	PNLLD_TYPE_HEX,		"%01X" },
	{ PNLLD_DEVICE_MEMOBUS_MP,	PNLLD_TYPE_OCT,		"%02o" },
	{ PNLLD_DEVICE_DF1,			PNLLD_TYPE_DEC,		"/%02d" },
	{ PNLLD_DEVICE_DF1,			PNLLD_TYPE_HEX,		"/%01X" },
	{ PNLLD_DEVICE_DF1,			PNLLD_TYPE_OCT,		"/%02o" },
	{ 0 }
};

/// (通信用) アドレス文字列 ビット位置フォーマットテーブル
static const PNLLD_DEVICE_TABLE PNLLDBitCommDevTable[] = 
{	{ PNLLD_DEVICE_OMRON,		PNLLD_TYPE_DEC,		".%02d" },
	{ PNLLD_DEVICE_OMRON,		PNLLD_TYPE_HEX,		".%01X" },
	{ PNLLD_DEVICE_OMRON,		PNLLD_TYPE_OCT,		".%02o" },
	{ PNLLD_DEVICE_MI,			PNLLD_TYPE_DEC,		"" },
	{ PNLLD_DEVICE_MI,			PNLLD_TYPE_HEX,		"" },
	{ PNLLD_DEVICE_MI,			PNLLD_TYPE_OCT,		"" },
	{ PNLLD_DEVICE_MEMOBUS_MP,	PNLLD_TYPE_DEC,		"%02d" },
	{ PNLLD_DEVICE_MEMOBUS_MP,	PNLLD_TYPE_HEX,		"%01X" },
	{ PNLLD_DEVICE_MEMOBUS_MP,	PNLLD_TYPE_OCT,		"%02o" },
	{ PNLLD_DEVICE_DF1,			PNLLD_TYPE_DEC,		".%02d" },
	{ PNLLD_DEVICE_DF1,			PNLLD_TYPE_HEX,		".%01X" },
	{ PNLLD_DEVICE_DF1,			PNLLD_TYPE_OCT,		".%02o" },
	{ 0 }
};

// 2007.10.19現状DF1以外ではMAX数変更の必要なし。
/// PLC機種によるMAXパケット数のテーブル用構造体
static const HOST_PACKET_TABLE HostPacketTable[] = {
	{ PLC_TYPE_DF1_SLC, 			DF1_MAX_COMM_PACKET_NUM },		// DF1 SLC/MicroLogix
	{ PLC_TYPE_DF1_PLC5, 			DF1_MAX_COMM_PACKET_NUM },		// DF1 PLC5
	{ PLC_TYPE_DF1_CTRL_COMPACT, 	DF1_MAX_COMM_PACKET_NUM }		// DF1 CompactLogix/ControlLogix
};

/// パケットテーブルの数
#define HOST_PACKET_TABLE_NUM sizeof( HostPacketTable )/sizeof( HOST_PACKET_TABLE )

/****************************************************************************/
/* 関数定義																	*/
/****************************************************************************/
/// 2007.09.25 ビット位置のアドレス文字列を作成する関数
int PNLLDMakeAddStrBitPos( POMRON_DEVICE pOmDev, PAREA_LIST_FILE_DATA pAreaList, WORD nType, _TCHAR* pszString );

/// 文字列作成前にデバイスの情報を取得する関数
int PNLLDPrepareDevice( PAREA_LIST_FILE_DATA pAreaList, int nType, TCHAR* pszString, int& nDeviceType );

/// ビット設定、インデックス設定がある場合に文字列を作成する関数
int PNLLDSetAdditionString( PAREA_LIST_FILE_DATA pAreaList, POMRON_DEVICE pOmDev, int nType, int nBitPos, TCHAR* pszString );

/****************************************************************************/
/* アドレス文字列作成用 関数定義											*/
/****************************************************************************/
int PNLLDStringFromLDStruct_PT (void *pHandle,PLOCAL_DEVICE pLocDev,_TCHAR *pszString);
int PNLLDStringFromLDStruct_PLC (void *pHandle,HOST *pHost,POMRON_DEVICE	pOmDev,_TCHAR *pszString,WORD nType);
int PNLLDStringFromLDStruct_Thermo (void *pHandle,HOST *pHost,POMRON_DEVICE pOmDev,_TCHAR *pszString,WORD nType);

// 2007.08.03 [NSV700] 三菱Qシリーズ（MCプロトコル対応）
int PNLLDStringFromLDStruct_MelsecQ_MC (void *pHandle,HOST *pHost,POMRON_DEVICE	pOmDev,_TCHAR *pszString,WORD nType);

// 2007.09.19 [NSV800] RockWell DF1対応 SLCおよびPLC5でのアドレス文字列作成
int PNLLDStringFromLDStruct_DF1_typeSLC( void *pHandle, HOST *pHost, POMRON_DEVICE pOmDev, _TCHAR *pszString, WORD nType );

// 2007.09.19 [NSV800] RockWell DF1対応 ControlLogix/CompactLogixでのアドレス文字列作成
int PNLLDStringFromLDStruct_DF1_typeCTRL( void *pHandle, HOST *pHost, POMRON_DEVICE pOmDev, _TCHAR *pszString, WORD nType );

// 2008.01.08 [NSV800] 通信用アドレスがオムロンPLCの場合の汎用アドレス文字列作成関数
int PNLLDGeneralStringFromLDStruct( void *pHandle, HOST *pHost, POMRON_DEVICE pOmDev, _TCHAR *pszString, WORD nType );

// 2008.01.08 [NSV800] 通信用アドレスがModbus機器の場合のアドレス文字列作成関数
int PNLLDStringFromLDStruct_Modbus( void *pHandle, HOST *pHost, POMRON_DEVICE pOmDev, _TCHAR *pszString, WORD nType );

// 2008.02.04 [NSV800] 通信用アドレスがCJ2機器の場合のアドレス文字列作成関数
int PNLLDStringFromLDStruct_CJ2 (void *pHandle,HOST *pHost,POMRON_DEVICE	pOmDev,_TCHAR *pszString,WORD nType);
int PNLLDStringFromLDStruct_TAG (void *pHandle,HOST *pHost,PTAG_DEVICE	pTagDev,_TCHAR *pszString,WORD nType);

// 2008.04.17 [NSV700] 通信用アドレスが横河FA-M3機器の場合のアドレス文字列作成関数
int PNLLDStringFromLDStruct_FA_M3( void *pHandle, HOST *pHost, POMRON_DEVICE pOmDev, _TCHAR *pszString, WORD nType );

#endif //___MULTIVENDOR_H___
