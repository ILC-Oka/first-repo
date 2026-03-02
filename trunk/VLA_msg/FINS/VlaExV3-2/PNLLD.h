// ==========================================================================
// @(h) PNLLD.H

// @(s)
// オムロン NSシリーズ専用
// メッセージ通信用ヘッダーファイル
//				 
// 作成     2002.08.21 (RUNﾊﾞｰｼﾞｮﾝ V3.0 S.Nakata)

// 修正履歴
// 2002.08.21 S.Nakata	FINSコマンド送受信用定義追加
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
#ifndef ___PNLLD_H___
#define ___PNLLD_H___

/****************************************************************************/
/*	定義																	*/
/****************************************************************************/

#if 0
#define NETWORK_NO	0
#define STATION_NO	1
#define DEVICE_X	3
#define DEVICE_Y	4
#define DEVICE_M	5
#define DEVICE_L	6
#define DEVICE_B	7
#define DEVICE_F	8
#define DEVICE_D	9
#define DEVICE_W	10
#define DEVICE_R	11
#define DEVICE_TS	12
#define DEVICE_TC	13
#define DEVICE_TN	14
#define DEVICE_CS	15
#define DEVICE_CC	16
#define DEVICE_CN	17
#define DEVICE_SPM	18
#define DEVICE_SPD	19
#define DEVICE_PCPU	20

#define DEVICE_NUMBER	20

/* $SWアドレス用インデックスオフセット */
#define SW_INDEX_I0_OFF 43


#define FLG 0
#define MIN 1
#define MAX 2
#endif

#define NORMAL_CHECK 0
#define OFFSET_CHECK 1

#define MAKEDEVICETYPE(vendor,device,input) \
		((vendor) << 12 | (device) << 8 | (input) << 4)

#define DEVICE_MAX		33

/* 三菱アドレス 拡張ファイルレジスタ バンク番号 */
const WORD MI_ZR_START_ADDRESS = 64;
const WORD MI_ZR_DEST_ADDRESS = 129;

enum VENDOR_TYPE_ENUMS
{
	// ベンダ 0bXXXX------------
	VENDOR_OMRON = 0,
	VENDOR_MITSUBISHI,
	VENDOR_MEMLINK_A,
	VENDOR_MEMLINK_B,

	// デバイス 0b----XXXX--------
	DEVICE_WORD = 0,
	DEVICE_BIT,

	// 数値入力形式 0b--------XXXX----
	TYPE_IN_DEC = 0,
	TYPE_IN_HEX,
	TYPE_IN_OCT,		// 2006.05.08	CB233

//	TYPE_IN_A_B,

		// ベンダ・デバイス識別子
		DEV_WORD		= MAKEDEVICETYPE (VENDOR_OMRON, DEVICE_WORD, TYPE_IN_DEC),
		DEV_BIT			= MAKEDEVICETYPE (VENDOR_OMRON, DEVICE_BIT, TYPE_IN_DEC),
		DEV_MPRO_WORD	= MAKEDEVICETYPE (VENDOR_MITSUBISHI, DEVICE_WORD, TYPE_IN_DEC),
		DEV_MPRO_WORD_X	= MAKEDEVICETYPE (VENDOR_MITSUBISHI, DEVICE_WORD, TYPE_IN_HEX),
		DEV_MPRO_BIT	= MAKEDEVICETYPE (VENDOR_MITSUBISHI, DEVICE_BIT, TYPE_IN_DEC),
		DEV_MPRO_BIT_X	= MAKEDEVICETYPE (VENDOR_MITSUBISHI, DEVICE_BIT, TYPE_IN_HEX),
};

/****************************************************************************/
/*	構造体定義																*/
/****************************************************************************/
typedef struct stCHANNEL_LIST {
	WORD wID;
	CHAR szName[10];
	int iLen;
	UINT uiMin;
	UINT uiMax;
	ULONG nDeviceType;		// デバイス型 (ベンダ:4, デバイス型:4, 入力形式:4)	*A*
} CHANNEL_LIST;

/// System.iniのセクションおよびキー
typedef struct _SYSINI_KEY_LIST {
	CHAR szFileName[60];		//[NSV3 Porting]
	CHAR szKey1[14];
	CHAR szKey2[16];
	CHAR szDefault[8];
}SYSINI_KEY_LIST, *PSYSINI_KEY_LIST;

static SYSINI_KEY_LIST SysIni_key[] = {
	/* 通信設定 0-5 */
	/* 0 */	{ "/fr0/etc/System.ini",	"Com",	"MessageInterval",	"20" },		//[NSV3 Porting]
	/* 1 */	{ "/fr0/etc/System.ini",	"Com",	"TimeOut",			"3" },
	/* 2 */	{ "/fr0/etc/System.ini",	"Com",	"RetryCnt",			"5" },
	/* 3 */	{ "/fr0/etc/System.ini",	"Com",	"AutoRevert",		"False" },
	/* 4 */	{ "/fr0/etc/System.ini",	"Com",	"SBSW_cycle",		"1" },
	/* 5 */	{ "/fr0/etc/System.ini",	"Com",	"PulseInterval",	"5" },
	
	/* SB/SW 6-14 */
	/* 6 */	{ "/fr0/etc/System.ini",	"EmMemory_$SB",	"NSBBasic",	"False" },
	/* 7 */	{ "/fr0/etc/System.ini",	"EmMemory_$SB",	"NSBExt",	"False" },
	/* 8 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWDisp",	"False" },
	/* 9 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWPopup",	"False" },
	/*10 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWPt",	"False" },
	/*11 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWDate",	"False" },
	/*12 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWAlarm",	"False" },
	/*13 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWMacro",	"False" },
	/*14 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWIndex",	"False" },
	
};

/// System.iniのセクションおよびキー
// Ver6では、SB/SW設定のみ確認、その他はHostTabl.iniを参照する
typedef struct _SYSINI_KEY_LIST_V6 {
	CHAR szFileName[60];		//[NSV3 Porting]
	CHAR szKey1[13];
	CHAR szKey2[16];
	CHAR szDefault[8];
}SYSINI_KEY_LIST_V6, *PSYSINI_KEY_LIST_V6;

static SYSINI_KEY_LIST_V6 SysIniV6_key[] = {
	/* SB/SW 6-14 */
	/* 0 */	{ "/fr0/etc/System.ini",	"EmMemory_$SB",	"NSBDrive",	"False" },		//[NSV3 Porting]
	/* 1 */	{ "/fr0/etc/System.ini",	"EmMemory_$SB",	"NSBBasic",	"False" },
	/* 2 */	{ "/fr0/etc/System.ini",	"EmMemory_$SB",	"NSBExt",	"False" },
	/* 3 */	{ "/fr0/etc/System.ini",	"EmMemory_$SB",	"NSBExt2",	"False" },
	
	/* 4 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWDisp",	"False" },
	/* 5 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWPopup",	"False" },
	/* 6 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWPt",	"False" },
	/* 7 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWDate",	"False" },
	/* 8 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWAlarm",	"False" },
	/* 9 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWMacro",	"False" },
	/*10 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWIndex",	"False" },
	/*11 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWTrend",	"False" },
	/*12 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWDblk",	"False" },
	/*13 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWLogin",	"False" },			// [NSV660] ﾛｸﾞｲﾝ情報追加
	/*14 */	{ "/fr0/etc/System.ini",	"EmMemory_$SW",	"NSWAlarmOption",	"False" },	// [NSV700] ｱﾗｰﾑｵﾌﾟｼｮﾝ情報追加
	
};

/// FGWAPT.iniのセクションおよびキー
typedef struct _FGWAPT_KEY_LIST {
	CHAR szFileName[45]; //[NSV3 Porting] ::defect #117:: changed size as per file path
	CHAR szKey1[13];
	CHAR szKey2[20];
	CHAR szDefault[30];
}FGWAPT_KEY_LIST, *PFGWAPT_KEY_LIST;

static FGWAPT_KEY_LIST FgwApt_key[] = {			//[NSV3 Porting]
	///  PTメモリ設定
	/* 0 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$B",	"NumChannels",		"2048" },
	/* 1 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$W",	"NumChannels",		"2048" },
	
	/* 2 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SB",	"NumChannels",		"50" },
	/* 3 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SB",	"FinsAddress",		"1.122.0" },
	/* 4 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SB",	"VariableType",		"02" },
	/* 5 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SB",	"VariableOffset",	"0" },
	/* 6 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SW",	"NumChannels",		"50" },
	/* 7 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SW",	"FinsAddress",		"1.122.0" },
	/* 8 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SW",	"VariableType",		"02" },
	/* 9 */	{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SW",	"VariableOffset",	"650" },
	
	/// 三菱設定
	/*10 */	{ "/fr0/etc/FgwHlk.Ini",	"MPRO0",		"FX-2PIF",			"Disable" },	/*A*/
	/*11 */	{ "/fr0/etc//FgwHlk.Ini",	"MPRO1",		"FX-2PIF",			"Disable" },	/*A*/
	
	/// メモリリンクユニット設定
	/*12 */	{ "/fr0/etc/FgwAPT.ini",	"Services",		"Services",		"RUT0,RUT1,CPU_UNIT,HSV0,HSV1"},
	
	/// NT互換ウインドウ制御エリア  2006.9.15
	/* 13 */{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SE",	"NumChannels",		"" },
	/* 14 */{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SE",	"FinsAddress",		"" },
	/* 15 */{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SE",	"VariableType",		"" },
	/* 16 */{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SE",	"VariableOffset",	"" },
	
	///NSJチェック
	/* 17 */{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SB",	"NSJ",	"0" },

	///配列要素番号(タグ変数配列)
	/* 18 */{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SB",	"VariableArrayNo",	"0" },		//NSでは、IPPファイルから読み込むので利用しない。
	/* 19 */{ "/fr0/etc/FgwAPT.ini",	"EmMemory_$SW",	"VariableArrayNo",	"0" },		//NSでは、IPPファイルから読み込むので利用しない。
};


/// OMRON システムメモリ用フラグ構造体
typedef struct _OMRON_OEM_SBSW{
#ifndef _OS9000/*CPU_BIGEND Intel系 (下位から)*/
	unsigned short nSBBasic:1;		// 基本動作(0: OFF, 1: ON)
	unsigned short nSBExt:1;		// 拡張(0: OFF, 1: ON)
	unsigned short nSWDisp:1;		// 画面(0: OFF, 1: ON)
	unsigned short nSWPopup:1;		// ﾎﾟｯﾌﾟｱｯﾌﾟ画面(0: OFF, 1: ON)
	unsigned short nSWPt:1;			// PT動作制御(0: OFF, 1: ON)
	unsigned short nSWDate:1;		// 日付・時間(0: OFF, 1: ON)
	unsigned short nSWAlarm:1;		// アラーム(0: OFF, 1: ON)
	unsigned short nSWMacro:1;		// マクロ(0: OFF, 1: ON)
	unsigned short nSWIndex:1;		// ｱﾄﾞﾚｽｲﾝﾃﾞｯｸｽ(0: OFF, 1: ON)
	unsigned short nSWDataLog:1;	// データログ(0: OFF, 1: ON)
	unsigned short	nSBDrive	:1;		//	0: OFF, 1: ON
	unsigned short	nSBExt2		:1;		//	0: OFF, 1: ON
	// 2006.06.22	[NSV6268]イビデン対応
	unsigned short	nSWDblk		:1;		// データブロック
	// 2006.09.05	[NSV660A]イビデン対応
	unsigned short	nSWPW		:1;		// パスワード
	unsigned short  nSWAlarmOption:1;// アラームオプション(0: OFF, 1: ON) [NSV700]
	unsigned short zzz:1;				// 予約
#else /* SH系 (上位から)*/
	unsigned short zzz:1;				// 予約
	unsigned short  nSWAlarmOption:1;// アラームオプション(0: OFF, 1: ON) [NSV700]
	// 2006.09.05	[NSV660A]イビデン対応
	unsigned short	nSWPW		:1;		// パスワード
	// 2006.06.22	[NSV6268]イビデン対応
	unsigned short	nSWDblk		:1;		// データブロック
	unsigned short	nSBExt2		:1;		//	0: OFF, 1: ON
	unsigned short	nSBDrive	:1;		//	0: OFF, 1: ON
	unsigned short	nSWDataLog	:1;		//	0: OFF, 1: ON
	unsigned short	nSWIndex	:1;		//	0: OFF, 1: ON
	unsigned short	nSWMacro	:1;		//	0: OFF, 1: ON
	unsigned short	nSWAlarm	:1;		//	0: OFF, 1: ON
	unsigned short	nSWDate		:1;		//	0: OFF, 1: ON
	unsigned short	nSWPt		:1;		//	0: OFF, 1: ON
	unsigned short	nSWPopup	:1;		//	0: OFF, 1: ON
	unsigned short	nSWDisp		:1;		//	0: OFF, 1: ON
	unsigned short	nSBExt		:1;		//	0: OFF, 1: ON
	unsigned short	nSBBasic	:1;		//	0: OFF, 1: ON
#endif /* CPU_BIGEND */
}OMRON_OEMSBSW,*POMRON_OEMSBSW;

/****************************************************************************/
/*	関数定義																	*/
/****************************************************************************/
int PNLLDInfo(void *pHandle, short nDeviceNum, void *nPlcType, _TCHAR *pszString);
int PNLLDStructFromLDStrings(void *pHandle, _TCHAR *pszString, PLOCAL_DEVICE pLocDev, void *nPlcType);
int PNLLDOffset(void *pHandle, PLOCAL_DEVICE pLocDev, void *nPlcType,long lOfst );
int	PNLLDStringFromLDStruct(void *pHandle,	PLOCAL_DEVICE pLocDev, 	_TCHAR *pszString,	WORD nType );
int PNLLDStringFromLDStructIndex(void *pHandle, PLOCAL_DEVICE pLocDev, _TCHAR *pszString ,long sIndex,	WORD nType);
int PNLLDStringFromLDStructAddressIndex(void *pHandle, PLOCAL_DEVICE pLocDev, _TCHAR *pszString ,long sIndex,	WORD nType);
int PNLLDStringFromLDStructTagIndex(void *pHandle, PLOCAL_DEVICE pLocDev, _TCHAR *pszString ,long sIndex,	WORD nType);
int PNLLDIsWordOrBit(void *pHandle, PLOCAL_DEVICE pLocDev);
int PNLLDCompareDevice(void *pHandle, PLOCAL_DEVICE pLocDev1, PLOCAL_DEVICE pLocDev2);
int PNLLDErrorFunc(void *pHandle, ULONG rc, ULONG ulCmd, ULONG ulFunc, ULONG ulRet, ULONG ulProc);
int PNLLDStartCM(void *pHandle, short sCmNo, short Func);
int PNLLDSetCommunicationConfigurationCM(void *pHandle,short sCmNo, short Func);
int PNLLDRegisterSBSWConfigurationCM(void *pHandle,short sCmNo, short Func);
BOOL PNLCheckHostID( void* pHandle, WORD wHostID );
WORD PNLCheckHostNo( void* pHandle, WORD wHostNo );

/// 2006.01.20 [NSV660]マルチベンダ(Siemens)対応
short DevTypeToChannel( unsigned short *uDevType, short nType, int nHostType = 0 );
/// 2007.08.03 [NSV700D] 三菱Qシリーズ（MCプロトコル対応）
short DevTypeToChannel_MelsecQ_MC( unsigned short *uDevType, short nType, int nHostType = 0 );
/// 2008.04.17 [NSV700] 横河FA-M3対応
short DevTypeToChannel_FA_M3( unsigned short *uDevType, short nType, int nHostType = 0 );

#endif //___PNLLD_H___
