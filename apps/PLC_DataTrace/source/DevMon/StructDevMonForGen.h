// ==========================================================================
// @(h) StructDevMonForGen.h 			ver 01.00 ( 2008.07.30 K.Mukaiyama )

// @(s)
// GENWARE3対応デバイスモニタ機能用ヘッダー
// 本ファイルはGENWARE3対応のデバイスモニタ画面で使用する
// 構造体、定数、に関するヘッダーファイルである。
// NS本体ﾗﾝより流用
// ==========================================================================


#ifndef _STRUCTDEVMONCOMMFORGEN_H_INC
#define _STRUCTDEVMONCOMMFORGEN_H_INC 1

#ifdef _UNICODE
typedef	WCHAR		TCHAR;
#else	/*#ifdef _UNICODE*/
typedef	CHAR		TCHAR;
#endif	/*#ifdef _UNICODE*/

// ==========================================================================
//	Apt_CommRun.h	より抜粋
// ==========================================================================

/* APT接続ﾈｯﾄﾜｰｸ番号 */
#define NETNO_SERIAL_A		111		///< シリアルAのネットワーク番号
#define NETNO_SERIAL_B		112		///< シリアルBのネットワーク番号
#define NETNO_SERIAL_RUTA	116		///< ？のネットワーク番号
#define NETNO_SERIAL_RUTB	117		///< ？のネットワーク番号

/* INI読み込みサイズ 2000.09.05 */
#define SZ_INI_NORMAL		128		///< /* 通常のINI読み込みサイズ */
#define SZ_INI_IPTABLE		6144	///< /* IPTableの最大 */
#define SZ_INI_ROUTEPATH	260		///< /* ルートパスの読み込みサイズ */ /*NSV800*/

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
}PROTOCOL_NUMBER;

/* CPU_TYPE(FgeHlk.ini) */
const char CPU_TYPE_GEN_MEMOBUS[]			= "GEN_MEMOBUS";			///< MEMOBUSユニット
const char CPU_TYPE_GEN_CWAYF_XD[]			= "GEN_CWAYF_XD";			///< XtraDriveユニット
const char CPU_TYPE_GEN_MIQ_QNA[]			= "GEN_MIQ_QNA";			///< 三菱Qシリーズ（MCプロトコル）ユニット
const char CPU_TYPE_GEN_DF1[]				= "GEN_DF1";				///< Rockwell DF1のユニット
const char CPU_TYPE_GEN_DF1_SLC[]			= "GEN_DF1_SLC";			///< Rockwell DF1 SLCのユニット
const char CPU_TYPE_GEN_DF1_PLC5[]			= "GEN_DF1_PLC5";			///< Rockwell DF1 PLC-5のユニット
const char CPU_TYPE_GEN_DF1_CTRL_COMPACT[]	= "GEN_DF1_CTRL_COMPACT";	///< Rockwell DF1 ControlLogix/CompactLogixのユニット

/// プロトコルMAX数
#define PRT_MAX_NUM			21

/// シリアルポートA,B定義
typedef enum _SERIAL_PORT_NAME{
	SERIAL_PORTA = 0,
	SERIAL_PORTB,
}SERIAL_PORT_NAME;

/// シリアルポート数
const WORD SERIAL_PORT_NUM = 2;

#define CNT_HOSTNAME		18
#define CNT_HOSTDISP		8

typedef struct _INI_INF {			///<通信設定のini file情報
	char		szIni[32];					///<ファイル名
	char		szSct[32];					///<セクション名
	char		szKey[32];					///<キー名
	char		szDef[40];					///<初期値
} INI_INF;

// ==========================================================================
//	Host.h	より抜粋
// ==========================================================================

#define MAX_HOST_NAME 		16

/*ホスト情報構造体*/
typedef struct _HOST{
	WORD wHostID;
#ifdef _UNICODE
	TCHAR szHostName[MAX_HOST_NAME+1];
#else // _UNICODE
	TCHAR szHostName[(MAX_HOST_NAME+1)*2];
#endif // _UNICODE
	WORD wNetwork;					///< ネットワークID
	WORD wNode;						///< ノード
	WORD wTarget;					///< ホスト種別
#ifndef NB_V1
	_HOST *hNextHost;
#else
	struct _HOST *hNextHost;
#endif
}HOST,*PHOST;


// ==========================================================================
//	ProtUserFuncRun.h	より抜粋
// ==========================================================================
#define IPW_SPECIAL		4008	/* 特殊画面 */
#define IPW_DEVICEMON	4031	/* 登録モニタ */
#define IPW_SWITCHBOX	4035	/* SwitchBox  */

void Refresh_Sysmem();
void Refresh_Sysmem_Dm(short);

int GetIniData( INI_INF, char * );
int SetIniData( INI_INF, char * );

/* ----- GetComSetting.cpp ----- */
short GetSerialA( char * );
short GetSerialB( char * );
short GetEthernet( char * );
short GetClk( char * );
short GetEtherNetIP( char * );
void ChgIP_Str2Num( const char *, short * );
short ChgIP_Num2Str( char *, short * );
void GetProfieComuInf(void*);
void SetProfieComuInf(void*);

/* ----- CStrCom.cpp ----- */
long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg );
long ChgCsvDat( char *cSrc, char *cSet, short nNo );
long GetFgwDat( char *cSrc, char *cRcv, short nNo, short nflg );
long ChgFgwDat( char *cSrc, char *cSet, short nNo );
long DelFgwDat( char *cSrc, short nNo );


// ==========================================================================
//	StructUserFunc.h	より抜粋
// ==========================================================================
// --------------------------------------------------------------------------
// デバイスモニタの機能ID
// --------------------------------------------------------------------------
#define DMN_FUNC_ID			(3)			// ユーザ関数識別用ID
#define DMN_ITMNUM			(155)		// デバイスモニタの選択機能数
										// 29 + 60 + 22	+ 44
#define DMN_BASE_ID			(300)		// String table base ID

#define DMN_NOM				(0)			// (機能選択なし)
#define DMN_RGMN_END		(1)			// [登録モニタ] - 終了ボタン
#define DMN_RGMN_PCMOD		(2)			// [登録モニタ] - PLCモード

#define DMN_SQMN_END		(5)			// [連続モニタ] - 終了ボタン
#define DMN_SQMN_PCMOD		(6)			// [連続モニタ] - PLCモード
#define DMN_SQMN_PRVPG		(7)			// [連続モニタ] - ページ替え（前）
#define DMN_SQMN_NXTPG		(8)			// [連続モニタ] - ページ替え（次）
#define DMN_SQMN_JUMP		(9)			// [連続モニタ] - ジャンプ
#define DMN_SQMN_PCMOD2		(10)		// [連続モニタ] - PLCモード2
#define DMN_SQMN_PRVPG2		(11)		// [連続モニタ] - ページ替え（前）2
#define DMN_SQMN_NXTPG2		(12)		// [連続モニタ] - ページ替え（次）2
#define DMN_SQMN_JUMP2		(13)		// [連続モニタ] - ジャンプ2

#define DMN_FAIL_END		(20)		// [故障情報] - 終了ボタン
#define DMN_FAIL_PCMOD		(21)		// [故障情報] - PLCモード
#define DMN_FAIL_CANCEL		(22)		// [故障情報] - 故障解除

#define DMN_PCWN_BACK		(25)		// [PLC選択] - 戻るボタン
#define DMN_PCWN_LIST		(26)		// [PLC選択] - PLCリスト
#define DMN_PCWN_WRT		(27)		// [PLC選択] - 書込ボタン
#define DMN_PCWN_UP			(28)		// [PLC選択] - アップ
#define DMN_PCWN_DOWN		(29)		// [PLC選択] - ダウン

#define DMN_MDWN_BACK		(30)		// [モード選択] - 戻るボタン
#define DMN_MDWN_RUN		(31)		// [モード選択] - 運転ボタン
#define DMN_MBWM_MON		(32)		// [モード選択] - モニタボタン
#define DMN_MBWN_PRG		(33)		// [モード選択] - プログラムボタン

#define DMN_CHWN_BACK		(35)		// [チャネル選択] - 戻るボタン
#define DMN_CHWN_CHTYP		(36)		// [チャネル選択] - チャネル種別
#define DMN_CHWN_WRT		(37)		// [チャネル選択] - 書込
#define DMN_CHWN_UP			(38)		// [チャネル選択] - 前チャネル
#define DMN_CHWN_DOWN		(39)		// [チャネル選択] - 次チャネル

#define	DMN_SEL				(50)		// [モニタ登録] - ホスト選択
#define	DMN_SEL1			(51)		//
#define	DMN_SEL2			(52)		//
#define	DMN_SEL3			(53)		//
#define	DMN_SEL4			(54)		//
#define	DMN_SEL5			(55)		//
#define	DMN_SEL6			(56)		//
#define	DMN_SEL7			(57)		//
#define	DMN_SEL8			(58)		//
#define	DMN_SEL9			(59)		//
#define	DMN_SEL10			(60)		//
#define	DMN_SEL11			(61)		//
#define	DMN_SEL12			(62)		//
#define	DMN_SEL13			(63)		//
#define	DMN_SEL14			(64)		//
#define	DMN_SEL15			(65)		//
#define	DMN_SEL16			(66)		//
#define	DMN_SEL17			(67)		//
#define	DMN_SEL18			(68)		//
#define	DMN_SEL19			(69)		//
#define	DMN_SEL20			(70)		//
#define	DMN_CHG				(71)		// [モニタ登録] - 変更画面遷移
#define	DMN_CHG1			(72)		//
#define	DMN_CHG2			(73)		//
#define	DMN_CHG3			(74)		//
#define	DMN_CHG4			(75)		//
#define	DMN_CHG5			(76)		//
#define	DMN_CHG6			(77)		//
#define	DMN_CHG7			(78)		//
#define	DMN_CHG8			(79)		//
#define	DMN_CHG9			(80)		//
#define	DMN_CHG10			(81)		//
#define	DMN_CHG11			(82)		//
#define	DMN_CHG12			(83)		//
#define	DMN_CHG13			(84)		//
#define	DMN_CHG14			(85)		//
#define	DMN_CHG15			(86)		//
#define	DMN_CHG16			(87)		//
#define	DMN_CHG17			(88)		//
#define	DMN_CHG18			(89)		//
#define	DMN_CHG19			(90)		//
#define	DMN_CHG20			(91)		//
#define	DMN_MOD				(92)		// [モニタ登録] - モード変更
#define	DMN_MOD1			(93)		//
#define	DMN_MOD2			(94)		//
#define	DMN_MOD3			(95)		//
#define	DMN_MOD4			(96)		//
#define	DMN_MOD5			(97)		//
#define	DMN_MOD6			(98)		//
#define	DMN_MOD7			(99)		//
#define	DMN_MOD8			(100)		//
#define	DMN_MOD9			(101)		//
#define	DMN_MOD10			(102)		//
#define	DMN_MOD11			(103)		//
#define	DMN_MOD12			(104)		//
#define	DMN_MOD13			(105)		//
#define	DMN_MOD14			(106)		//
#define	DMN_MOD15			(107)		//
#define	DMN_MOD16			(108)		//
#define	DMN_MOD17			(109)		//
#define	DMN_MOD18			(110)		//
#define	DMN_MOD19			(111)		//
#define	DMN_MOD20			(112)		//
#define	DMN_DEV				(113)		// [モニタ登録] - デバイス選択
#define	DMN_DEV1			(114)		//
#define	DMN_DEV2			(115)		//
#define	DMN_DEV3			(116)		//
#define	DMN_DEV4			(117)		//
#define	DMN_DEV5			(118)		//
#define	DMN_DEV6			(119)		//
#define	DMN_DEV7			(120)		//
#define	DMN_DEV8			(121)		//
#define	DMN_DEV9			(122)		//
#define	DMN_DEV10			(123)		//
#define	DMN_DEV11			(124)		//
#define	DMN_DEV12			(125)		//
#define	DMN_DEV13			(126)		//
#define	DMN_DEV14			(127)		//
#define	DMN_DEV15			(128)		//
#define	DMN_DEV16			(129)		//
#define	DMN_DEV17			(130)		//
#define	DMN_DEV18			(131)		//
#define	DMN_DEV19			(132)		//
#define	DMN_DEV20			(133)		//

#define DMN_DCHG0			(200)		// [モニタ登録] - ビット値変更
#define DMN_DCHG1			(201)		//
#define DMN_DCHG2			(202)		//
#define DMN_DCHG3			(203)		//
#define DMN_DCHG4			(204)		//
#define DMN_DCHG5			(205)		//
#define DMN_DCHG6			(206)		//
#define DMN_DCHG7			(207)		//
#define DMN_DCHG8			(208)		//
#define DMN_DCHG9			(209)		//
#define DMN_DCHG10			(210)		//
#define DMN_DCHG11			(211)		//
#define DMN_DCHG12			(212)		//
#define DMN_DCHG13			(213)		//
#define DMN_DCHG14			(214)		//
#define DMN_DCHG15			(215)		//
#define DMN_DCHGWRT			(216)		//　書き込み
#define DMN_DCHGWM1			(217)		//　ワード書き込みモード
#define DMN_DCHGWM2			(218)		//　ビット書き込みモード
#define DMN_DCHGWM3			(219)		//　強制セット
#define DMN_DCHGWM4			(220)		//　強制リセット
#define DMN_DCHGWM5			(221)		//　強制解除

#define DMN_SBX_MAKELIST	(230)		//　[SwitchBox] SBTファイルリスト作成
#define DMN_SBX_SELSBT		(231)		//　[SwitchBox] SBTファイル選択
#define DMN_SBX_SELGROUP	(232)		//　[SwitchBox] グループ選択
#define DMN_SBX_CHGMONTYPE	(233)		//　[SwitchBox] モニタタイプ変更
#define DMN_SBX_CHGCH1		(234)		//　[SwitchBox] 値変更１
#define DMN_SBX_CHGCH2		(235)		//　[SwitchBox] 値変更２
#define DMN_SBX_SCRUP		(236)		//　[SwitchBox] スクロールアップ
#define DMN_SBX_SCRDOWN		(237)		//　[SwitchBox] スクロールダウン
#define DMN_SBX_STAT1_1		(238)		//　[SwitchBox] ステータス変更1
#define DMN_SBX_STAT1_2		(239)		//　
#define DMN_SBX_STAT1_3		(240)		//　
#define DMN_SBX_STAT1_4		(241)		//　
#define DMN_SBX_STAT1_5		(242)		//　
#define DMN_SBX_STAT1_6		(243)		//　
#define DMN_SBX_STAT1_7		(244)		//　
#define DMN_SBX_STAT1_8		(245)		//　
#define DMN_SBX_STAT1_9		(246)		//　
#define DMN_SBX_STAT1_10	(247)		//　
#define DMN_SBX_STAT1_11	(248)		//　
#define DMN_SBX_STAT1_12	(249)		//　
#define DMN_SBX_STAT1_13	(250)		//　
#define DMN_SBX_STAT1_14	(251)		//　
#define DMN_SBX_STAT1_15	(252)		//　
#define DMN_SBX_STAT1_16	(253)		//　
#define DMN_SBX_STAT2_1		(254)		//　[SwitchBox] ステータス変更2
#define DMN_SBX_STAT2_2		(255)		//　
#define DMN_SBX_STAT2_3		(256)		//　
#define DMN_SBX_STAT2_4		(257)		//　
#define DMN_SBX_STAT2_5		(258)		//　
#define DMN_SBX_STAT2_6		(259)		//　
#define DMN_SBX_STAT2_7		(260)		//　
#define DMN_SBX_STAT2_8		(261)		//　
#define DMN_SBX_STAT2_9		(262)		//　
#define DMN_SBX_STAT2_10	(263)		//　
#define DMN_SBX_STAT2_11	(264)		//　
#define DMN_SBX_STAT2_12	(265)		//　
#define DMN_SBX_STAT2_13	(266)		//　
#define DMN_SBX_STAT2_14	(267)		//　
#define DMN_SBX_STAT2_15	(268)		//　
#define DMN_SBX_STAT2_16	(269)		//　
#define DMN_SBX_POPGRP		(270)		//　グループ選択画面表示
#define DMN_SBX_COMMENT		(271)		//　グループコメント表示
#define DMN_SBX_END			(272)		//　NSV5:QVGA用SWBOX終了
#define DMN_END				(273)		//　NSV5:デバイスモニタ終了

/*故障情報ｴﾗｰｺｰﾄﾞ*/
#define	PLC_ERR_CODE0006	6
#define	PLC_ERR_CODE0008	8
#define	PLC_ERR_CODE0009	9
#define	PLC_ERR_CODE0010	10
#define	PLC_ERR_CODE0011	11
#define	PLC_ERR_CODE0012	12
#define	PLC_ERR_CODE0013	13
#define	PLC_ERR_CODE0014	14
#define	PLC_ERR_CODE0015	15
#define	PLC_ERR_CODE0052	52
#define	PLC_ERR_CODE0053	53
#define	PLC_ERR_CODE0054	54
#define	PLC_ERR_CODE0055	55
#define	PLC_ERR_CODE0056	56
#define	PLC_ERR_CODE0057	57
#define	PLC_ERR_CODE0058	58
#define	PLC_ERR_CODE0059	59
#define	PLC_ERR_CODE0060	60
#define	PLC_ERR_CODE0062	62
#define	PLC_ERR_CODE0064	64
#define	PLC_ERR_CODE0065	65
#define	PLC_ERR_CODE0101	101
#define	PLC_ERR_CODE0102	102
#define	PLC_ERR_CODE0103	103
#define	PLC_ERR_CODE0104	104
#define	PLC_ERR_CODE0105	105
#define	PLC_ERR_CODE0106	106
#define	PLC_ERR_CODE0107	107
#define	PLC_ERR_CODE0150	150
#define	PLC_ERR_CODE0151	151
#define	PLC_ERR_CODE0152	152
#define	PLC_ERR_CODE0153	153
#define	PLC_ERR_CODE0154	154
#define	PLC_ERR_CODE0155	155
#define	PLC_ERR_CODE0156	156
#define	PLC_ERR_CODE0157	157



// ==========================================================================
//	ComuConf.h	より抜粋
// ==========================================================================
/// 各種PLC機種・通信設定iniファイル情報
const INI_INF	CmuIni[] = {
/* 0 */	{ "/fr0/etc/FgwAPT.ini",	"Services",	"Services",		"RUT0,RUT1,CPU_UNIT,HSV0,HSV1" },

/* 1 */	{ "/fr0/etc/FgwHlk.ini",	"HLK0",		"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwNtlk.ini",	"NTLK0",	"ComSet",		"38400,8,2,0" },
		{ "/fr0/etc/NtlPrtTbl.ini",	"NTLK0",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/fr0/etc/Barcode.ini",	"Barcode",	"ComSet",		"9600,7,2,E" },

/* 5 */	{ "/fr0/etc/FgwHlk.ini",	"HLK1",		"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwNtlk.ini",	"NTLK1",	"ComSet",		"38400,8,2,O" },
		{ "/fr0/etc/NtlPrtTbl.ini",	"NTLK1",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/fr0/etc/Barcode.ini",	"Barcode",	"ComSet",		"9600,7,2,E" },

/* 9 */	{ "/fr0/etc/FgwApt.ini",	"RouteTable",	"LocalNetworks",	"(1,17)" },
		{ "/fr0/etc/ETN.ini",		"FINS",		"NodeID",		"1" },
		{ "/fr0/etc/ETN.ini",		"FINS",		"UdpPortNumber","0" },
		{ "/fr0/etc/System.ini",	"Ethernet",	"IPAddress",	"0.0.0.0" },
		{ "/fr0/etc/System.ini",	"Ethernet",	"SubnetMask",	"0.0.0.0" },
		{ "/fr0/etc/System.ini",	"Ethernet",	"IPRouter",		"0.0.0.0" },

/*15 */	{ "/fr0/etc/ETN.ini",		"IpTable",	"IpTable",		"(0,0.0.0.0)" },
		/* 2001.06.21 追加 読出し専用としてCheckNTLKInit(),ForOmronSystemCheck()関数で使用する(S) */
/*16 */	{ "/ro_fr0/etc/FgwAPT.ini",	"Services",	"Services",		"RUT0,RUT1,CPU_UNIT,HSV0,HSV1" },
		{ "/ro_fr0/etc/NtlPrtTbl.ini",	"NTLK0",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/ro_fr0/etc/NtlPrtTbl.ini",	"NTLK1",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		/* 2001.06.21 追加 CheckNTLKInit(),ForOmronSystemCheck()関数で使用する(E) */
		/* CLK設定追加 2001.08.01 */
/*19 */	{ "/fr0/etc/CLK.ini",		"CLK",		"NodeID",		"1" },
		{ "/fr0/etc/CLK.ini",		"CLK",		"Baudrate",		"0" },
/*21 */	{ "/fr0/etc/ETN.ini",		"LinkSpeed","SetID",		"0" },
		// 三菱プロコンポート用設定		*A*
/*22 */	{ "/fr0/etc/FgwHlk.ini",	"MPRO0",	"ComSet",	"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MPRO0",	"FX-2PIF",	"Disable"	  },
		{ "/fr0/etc/FgwHlk.ini",	"MPRO1",	"ComSet",	"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MPRO1",	"FX-2PIF",	"Disable"	  },
		// 温調ユニット用設定			*B*
/*26 */	{ "/fr0/etc/FgwHlk.ini",	"THERMO0",	"ComSet",	"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"THERMO1",	"ComSet",	"9600,7,2,E" },
		// メモリリンクユニット用設定	*B*
/*28 */	{ "/fr0/etc/FgwHlk.ini",	"MEMLINK0",	"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK0",	"FlowControl",	"None" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK0",	"Response",		"No" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK1",	"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK1",	"FlowControl",	"None" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK1",	"Response",		"No" },
/*34 */	{ "/fr0/etc/System.ini",	"PLCboard",	"PLCboard",		"0" },
		// モデム用設定 NSV6
/*35 */	{ "/fr0/etc/FgwAPTHsvM.ini","HSVM0",	"ComSet",		"38400,8,1,N" },
		{ "/fr0/etc/FgwAPTHsvM.ini","HSVM1",	"ComSet",		"38400,8,1,N" },
		// NSJ用設定 NSV7
/*37 */	{ "/fr0/etc/System.ini",	"NSJ",		"NSJ",		"0" },
/*38 */	{ "/fr0/etc/FgwAPT.ini",	"UnitID",	"ETN",		"17" },
/*39 */	{ "/fr0/etc/FgwAPT.ini",	"UnitID",	"RUN",		"51" },

		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(MVEN 共通)
/*40 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"ComSet",		"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"CpuType",		"FX" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"ComSet",		"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"CpuType",		"FX" },

		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(三菱ＦＸ)
/*44 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"McalNo",		"0" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"McpuNo",		"255" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"McalNo",		"0" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"McpuNo",		"255" },
		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(Siemens)
/*48 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"MPIAddr_PT",	"1" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"MPIAddr_PLC",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"MPIAddr_MAX",	"31" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"SlotNo_CPU",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"RackNo_PLC",	"0" },
/*53 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"MPIAddr_PT",	"1" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"MPIAddr_PLC",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"MPIAddr_MAX",	"31" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"SlotNo_CPU",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"RackNo_PLC",	"0" },
		// [NSV660]新温調ユニット用設定
/*58 */	{ "/fr0/etc/FgwHlk.ini",	"CWAYF0",	"ComSet",	"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"CWAYF1",	"ComSet",	"9600,7,2,E" },
		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(三菱ＦＸ)
/*60 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"WaitTime",		"7" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"WaitTime",		"7" },
		// [NSV700E] RockWell DF1
/*62 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"ErrorCheck",		"CRC-16" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"ErrorCheck",		"CRC-16" },
/*64 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"Duplex",			"FULL" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"Duplex",			"FULL" },
/*66 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"DF1MyNodeNo",		"0" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"DF1MyNodeNo",		"0" },
	
};

// ==========================================================================
//	以下、元定義
// ==========================================================================
// ==========================================================================
//	ユーザー定数定義
// ==========================================================================
//#define	PLC_CNT				8		///< ホスト選択１画面最大表示数
#define WAIT_DISP			2		///< 画面切り換え時タイマーパス回数

#define CNT_ERRTYPEMAX		36		///< 故障情報エラーメッセージ数

// 通信方式
//#define DMON_NTLINK			1		///< NT Link
//#define DMON_ETN			2		///< Ethernet

// 表示中のベース画面
#define MONDSP_ENTRY		1		///< 登録モニタ画面
#define MONDSP_MON100		2		///< 連続モニタ画面
#define MONDSP_ERROR		3		///< 故障情報画面
#define MONDSP_CHANGE		4		///< 値変更画面
#define MONDSP_SWBOX		5		///< スイッチボックス画面

// 画面内モニタ点数
#define DMON_ENTRYCNT_X		20		///< 登録モニタ (XGA)
#define DMON_ENTRYCNT_S		14		///< 登録モニタ (SVGA)
#define DMON_ENTRYCNT_V		12		///< 登録モニタ (VGA)
#define DMON_ENTRYCNT_Q		7		///< 登録モニタ (QVGA)
#define DMON_100CNT_X		150		///< 連続モニタ（XGA  : １項目モニタ数）
#define DMON_100CNT_S		100		///< 連続モニタ（SVGA : １項目モニタ数）
#define DMON_100CNT_V		50		///< 連続モニタ（VGA  : １項目モニタ数）
#define DMON_100CNT_Q		25		///< 連続モニタ（QVGA : １項目モニタ数）
#define DMON_100ADR			2		///< 連続モニタ（指定数）
#define DMON_100ADR_Q		1		///< 連続モニタ（QVGA : 指定アドレス数）
#define DMON_100_STEP_X		10		///< 連続モニタ（XGA      : ｱﾄﾞﾚｽ表示step）
#define DMON_100_STEP_S		10		///< 連続モニタ（SVGA,VGA : ｱﾄﾞﾚｽ表示step）
#define DMON_100_STEP_Q		5		///< 連続モニタ（SVGA : ｱﾄﾞﾚｽ表示step）
#define DMON_ERRCNT			1		///< 故障情報
#define DMON_SBOX_X			2		///< SwitchBox（XGA  : １画面モニタ数）
#define DMON_SBOX_S			2		///< SwitchBox（SVGA : １画面モニタ数）
#define DMON_SBOX_V			1		///< SwitchBox（VGA  : １画面モニタ数）
#define DMON_SBOX_Q			1		///< SwitchBox（QVGA : １画面モニタ数）

#define FINS_CMDMON_MAX_CNT	128		/*FINSｺﾏﾝﾄﾞで1回にﾓﾆﾀできる最大数*/
#define FINS_EMMON_MAX_CNT	50		/*EMで1回にﾓﾆﾀできる最大数*/

// 変更画面での書き込みモード
#define DMCHG_WORD			0		///< ワード
#define DMCHG_BIT			1		///< ビット
#define DMCHG_SET			2		///< 強制セット
#define DMCHG_RESET			3		///< 強制リセット
#define DMCHG_CANCEL		4		///< 強制解除

// エラー情報
#define DMERR_RETRYCNT		3		///< リトライ回数

#define DMERR_RETRY			0xFF	///< リトライ実施
#define DMERR_HOSTCLR		0xFE	///< ホスト設定クリア
#define DMERR_DEVCLR		0xF0	///< CH選択情報(ﾃﾞﾊﾞｲｽ)クリア
#define DMERR_HOSTCLR_CHECK	0xF8	///< ホスト設定クリア実施のチェック用

// SBTファイル 取得情報
#define MAX_GROUP_CNT		100
#define MAX_BITMON			6
#define MAX_WATCHMON		16
#define SBT_END				(-1)	///< ファイル終了
#define SBT_NOUSE			(0)		///< 無効情報（コメント行、空行)
#define SBT_STRING			(1)		///< 文字列情報（SBTファイルのデータ文字列）
#define SBT_GROUPCNT		(2)		///< グループ数セクション
#define SBT_GROUPNAME		(3)		///< グループ名称セクション
#define SBT_GROUPCMNT		(4)		///< グループコメント
#define SBT_GROUPSTART		(5)		///< グループ情報開始セクション
#define SBT_BITMON_CNT		(6)		///< ビットモニタ数セクション
#define SBT_BITMON_DATA		(7)		///< ビットモニタ情報セクション
#define SBT_WATCHBIT_CNT	(8)		///< ウォッチモニタBit数セクション
#define SBT_WATCHCH_CNT		(9)		///< ウォッチモニタCH数セクション
#define SBT_WATCHBIT_DATA	(10)	///< ウォッチモニタBit情報セクション
#define SBT_WATCHCH_DATA	(11)	///< ウォッチモニタCH情報セクション
#define SBT_BITMON			(12)	///< ビットモニタセクション
#define SBT_WATCHMON		(13)	///< ウォッチモニタセクション
#define SBT_CBEGIN			(14)	///< コメント開始
#define SBT_CEND			(15)	///< コメント終了
#define SBT_NO_NS 			(99)	///< NSには無関係のセクション

#define SBX_KEEP_NOT		0
#define SBX_KEEP_SBT		1
#define SBX_KEEP_GROUP		2

#define PATH_SBTLIST		"/r0/SBT.lst"
#define PATH_GRPLIST		"/r0/Group.lst"
#define PATH_CMNTLIST		"/r0/Comment.lst"

/* ＰＬＣモード */
#define PLCMODE_PRG			0x01	///< /* プログラム */
#define PLCMODE_MON			0x02	///< /* モニタ     */
#define PLCMODE_RUN			0x04	///< /* 運転       */

/* PLC種別 */
#define PLCTYPE_CS1			"CS1"		///< SYSMAC-CS
#define PLCTYPE_CV			"CV"		///< SYSMAC-CV
#define PLCTYPE_C200H		"C200H"		///< C200H
#define PLCTYPE_CQM1		"CQM1"		///< CQM1
#define PLCTYPE_CQM1H		"CQM1H"		///< CQM1H
#define PLCTYPE_CJ1			"CJ1"		///< SYSMAC-CJ			/* V1.1より */
#define PLCTYPE_CPM			"CPM"		///< CPM				/* V1.1より */
#define PLCTYPE_NSJ			"NSJ"		///< NSJ コントローラ	/* V6.5より */
#define PLCTYPE_CJ2			"CJ2"		///< CJ2				/* V8.0より */
#define PLCTYPE_CP1L		"CP1L"		///< CP1L				/* V8.0より */
#define PLCTYPE_CP1LL		"CP1L-L"	///< CP1L-L				/* V8.0より */
#define PLCTYPE_CP1H		"CP1H"		///< CP1H				/* V8.0より */
#define PLCTYPE_NJ1			"NJ"		///< NEX				/* V8.5より */

///< デバイスモニタでのＰＬＣ機種シリーズ群
///< デバイスモニタ非対応の機種群は、負の値とする
enum{
		OMPLC_CV		= -1			///< CV/CVM1シリーズ
	,	OMPLC_NOUSE		= -1			///< ホスト未設定
	,	OMPLC_CS1		= 1				///< SYSMAC-CS1/CJ1シリーズ/CP1L-M/CP1H
	,	OMPLC_C			= 3				///< SYSMAC-Cシリーズ(C200HX/HG/HE αシリーズを除く)
	,	OMPLC_CA		= 4				///< SYSMAC-C200HX/HG/HE αシリーズ
	,	OMPLC_CQM1		= 5				///< SYSMAC-CQM1(CQM1Hを除く)
	,	OMPLC_CQM1H		= 6				///< SYSMAC-CQM1H
	,	OMPLC_CP1LL		= 7				///< SYSMAC-CP1L-L(CS1共通だが,DM10000～DM31999が無い)
	,	OMPLC_CJ2		= 8				///< SYSMAC-CJ2/CS2シリーズ
	,	OMPLC_NJ1		= 9				///< SYSMAC-NJシリーズ

};

/* デバイスモニタでのデバイス種別 */
enum{
		LDEV_NON			//	0
	,	LDEV_DM				//	1
	,	LDEV_CH				//	2
	,	LDEV_TIM			//	3
	,	LDEV_CNT			//	4
	,	LDEV_HR				//	5
	,	LDEV_AR				//	6
	,	LDEV_LR				//	7	**** C200Cα以外のＣｼﾘｰｽﾞはここまで
	,	LDEV_WR				//	8
	,	LDEV_EM				//	9
	,	LDEV_EM0			//	10
	,	LDEV_EM1			//	11
	,	LDEV_EM2			//	12
	,	LDEV_EM3			//	13
	,	LDEV_EM4			//	14
	,	LDEV_EM5			//	15
	,	LDEV_EM6			//	16
	,	LDEV_EM7			//	17
	,	LDEV_EM8			//	18
	,	LDEV_EM9			//	19
	,	LDEV_EMA			//	20
	,	LDEV_EMB			//	21
	,	LDEV_EMC			//	22
	,	LDEV_EMD			//	23
	,	LDEV_EME			//	24
	,	LDEV_EMF			//	25	**** CS1/CJ1/CP1L, C200αはここまで
	,	LDEV_EM10			//	26
	,	LDEV_EM11			//	27
	,	LDEV_EM12			//	28
	,	LDEV_EM13			//	29
	,	LDEV_EM14			//	30
	,	LDEV_EM15			//	31
	,	LDEV_EM16			//	32
	,	LDEV_EM17			//	33
	,	LDEV_EM18			//	34	**** CJ2/CS2はここまで

	,	LDEV_TU				//	35	///< SwitchBox用 TU		元は26
	,	LDEV_CU				//	36	///< SwtichBox用 CU		元は27

	
//	,	LDEV_EMCNT	=		LDEV_EM0	// デバイスMAXのEMバンク数
};

/* PLC　接続形態／プロトコル */
// 　１の位	 ： 0=Ethernet/CLK/CIP-FINSカプセル, 1=NTLink1:1, 2=NTLink1:N, 3=C200HX/HG/HEのNTLink1:1, 4=C200HX/HG/HEのNTLink1:N
// 　１０の位：	1=MailBox,NTLKの非CSモード  2=FINS,NTLKのCSモード
// 動作上は、これらの実際の値のルールは意味を持たないが、SRAMに保存されているため、継承する
enum {
		PLC_NO_SELECT	= 0
	,	PLC_MBOX_NT11	= 11	//	PLC_C_NT11	// αシリーズ以外のＣシリーズで、NTLK1:1接続
	,	PLC_MBOX_NT1N	= 12	//	PLC_C_NT1N	// αシリーズ以外のＣシリーズで、NTLK1:N接続
	,	PLC_MBOX_NTA1	= 13	//	PLC_C_NTA1	// αシリーズで、NTLK1:1接続
	,	PLC_MBOX_NTAN	= 14	//	PLC_C_NTAN	// αシリーズで、NTLK1:N接続
	,	PLC_FINS_ETN	= 20	//	PLC_CS1_ETN	// CS1/CJ1/CP1L/CJ2で、NTLK以外で接続(Ethernet/CLK/CIP-FINSカプセル化など、FINS直接実行可能な環境), αシリーズのCLKも含む
	,	PLC_FINS_NT1N	= 21	//	PLC_CS1_NT1N// CS1/CJ1/CP1L/CJ2で、NTLK1:N接続(一部FINSコマンドのみ透過で、それ以外のFINSコマンドはNTLK-FINSカプセル化が必要)
	,	PLC_FINS_NT11	= 22	//	PLC_CS1_NT11// CS1/CJ1/CP1L/CJ2で、NTLK1:1接続(プロコン機能の場合のみ使用)
//	,	PLC_CV_ETN
//	,	PLC_CV_NT11
//	,	PLC_CV_NT1N
};

// nPlcType が SYSMAC-C seriesであればtrueを返す
// PLC_MBOX_NT11, PLC_MBOX_NT1N, PLC_MBOX_NTA1, or PLC_MBOX_NTAN
static inline bool isPLC_C_series( int nPLC ){
	return	(nPLC < PLC_FINS_ETN);
}

// デバイスモニタのモニタ対象アドレスで、途中に飛びがある部分の境界値
enum{
		/// CP1L-LのDM10000-31999
		RANGE_PLC_CP1LL_DM_L0		=     0
	,	RANGE_PLC_CP1LL_DM_H0		=  9999
	,	RANGE_PLC_CP1LL_DM_L1		= 32000
	,	RANGE_PLC_CP1LL_DM_H1		= 32767

		/// CJ2のAR1472-9999
	,	RANGE_PLC_CJ2_AR_L0			=     0
	,	RANGE_PLC_CJ2_AR_H0			=  1471
	,	RANGE_PLC_CJ2_AR_L1			= 10000
	,	RANGE_PLC_CJ2_AR_H1			= 11535

		/// [NSV800] CB/195: CJ2のHR上限は511→1535
	,	RANGE_PLC_CJ2_HR_H0			=  1535
};

/// 強制SET/強制RESET/強制解除
enum {
		bBitForceSet      = 0x05
	,	bBitForceReset    = 0x04
	,	bBitForceCancel   = 0x08
};

/*todo 1. [NSV810]CJ2機種判別対応*/
/*CPU機種(CJ2のみ)*/
enum {
	CJ2_PLC_MODEL_68 = 0,
	CJ2_PLC_MODEL_67,
	CJ2_PLC_MODEL_66,
	CJ2_PLC_MODEL_65,
	CJ2_PLC_MODEL_64,
	CJ2_PLC_MODEL_MAX
};
#define	SEARCH_PLCMODEL_MAX			8	///< /* プログラム */

// ==========================================================================
//	構造体定義
// ==========================================================================
/// ホスト情報（ホスト名とFinsアドレス情報）
typedef struct _UF_DMON_ADR {		// ＰＬＣ名称登録情報
	char			cHostName[CNT_HOSTNAME];	///< ホスト名称
	short			nNet;						///< ネットワーク番号
	short			nNode;						///< ノード番号
	short			nUnit;						///< ユニット番号
} UF_DMON_ADR, *PUF_DMON_ADR;

/*todo 1. [NSV810]CJ2機種判別対応*/
/*PLC機種取得用*/
typedef struct tagHOST_CL2_PLC_MOEL{
	WORD				wModel;
	char				szModel[8];
} HOST_CL2_PLC_MOEL;

// <<<<<<<<<<<<<<<<<<<<< SwitchBox 用構造体 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>↓
/// ビットモニタ情報（全アドレス分のデータを保持する）
/**
* SBTファイルの仕様としては、ビットモニタの登録数がMAX６アドレスであるたえめ、\n
* 選択したグループの全ての情報をこの構造体に保持しておく。\n
* この構造体はSwitchBox画面が表示している間のみ保持する\n
*
*/
typedef struct _SWBOX_BIT {
	short			nKeepTopNo;						///< 読込み済みデータ先頭番号
	short			nDispTopNo;						///< CH連続情報テーブル内の表示データ番号
	BYTE			bComuFlg[MAX_BITMON];			///< モニタ済みフラグ\n
													///< 0=モニタ未，1=モニタ済\n
													//   --- Addr ---------------
	WORD			wDev[MAX_BITMON];				///< デバイス種別
	WORD			wAddrIOM[MAX_BITMON];			///< 通信用アドレス
	char			cDispAddr[MAX_BITMON][18];		///< CH用表示アドレス文字列
	TCHAR			szCommentAddr[MAX_BITMON][23];	///< CH用表示コメント文字列
	WORD			wData[MAX_BITMON];				///< モニタ結果
	BYTE			bTUCU[MAX_BITMON];				///< TUCU情報
													//   --- Bit ----------------
	char			cDispBit[MAX_BITMON*16][18];	///< 各ビット用アドレス文字列
	TCHAR			szCommentBit[MAX_BITMON*16][23];///< 各ビット用コメント文字列
} SWBOX_BIT, *PSWBOX_BIT;

/// ウォッチモニタ情報（全アドレス分のデータを保持する）
/**
* SBTファイルの仕様としては、グループ毎にビットアドレス、チャネルアドレスの\n
* MAX数が各々１６アドレスであるため、選択したグループの全ての情報をこの\n
* 構造体に保持しておく。\n
* この構造体はSwitchBox画面が表示している間のみ保持する\n
*
*/
typedef struct _SWBOX_WATCH {
	short			nDispTopNo;						///< ウォッチモニタの表示データ番号
	BYTE			bComuFlg[2];					///< モニタ済みフラグ\n
													///< 0=モニタ未，1=モニタ済\n
													///< [0]:ビットモニタ用\n
													///< [1]:ウォッチモニタ用
													//   --- Bit ----------------
	WORD			wDevBit[MAX_WATCHMON];			///< ビット用デバイス種別
	WORD			wAddrIOMBit[MAX_WATCHMON];		///< ビット用通信アドレス
	short			nDispBitNo[MAX_WATCHMON];		///< ビット用表示ビットNo
	char			cDispAddrBit[MAX_WATCHMON][18];	///< ビット用表示アドレス文字列
	TCHAR			szCommentBit[MAX_WATCHMON][23];	///< ビット用コメント文字列
	WORD			wDataBit[MAX_WATCHMON];			///< ビット用モニタ結果
													//   --- CH -----------------
	WORD			wDevCH[MAX_WATCHMON];			///< ＣＨ用デバイス種別
	WORD			wAddrIOMCH[MAX_WATCHMON];		///< ＣＨ用通信アドレス
	char			cDispAddrCH[MAX_WATCHMON][18];	///< ＣＨ用アドレス文字列
	TCHAR			szCommentCH[MAX_WATCHMON][23];	///< ＣＨ用コメント文字列
	WORD			wDataCH[MAX_WATCHMON];			///< ＣＨ用モニタ結果
} SWBOX_WATCH, *PSWBOX_WATCH;

/// スイッチボックス用情報
/**
* SwtichBox画面を再表示した時に必要な情報を保持する。\n
* 但し、/at0のファイル数についてはCFの抜き差しにより変化している場合がある。\n
* 各項目はファイル選択、グループ選択、スクロールといった作業を行なうことで\n
* 更新される。\n
* この構造体はRUN起動中保持され続ける。\n
*
*/
typedef struct _SWBOX_INFO {
	short			nFrom1Cnt;					///< /fr1のSBTファイル数
	short			nFrom2Cnt;					///< /fr2のSBTファイル数
	short			nMemCardCnt;				///< /at0のSBTファイル数
	char			cSbtFilePath[52];			///< 選択したSBTファイルのパス
	short			nSbtNo;						///< 選択したSBTファイル番号
	short			nGroupCnt;					///< 選択したSBTファイル内のグループ数
	short			nGroupNo;					///< 選択したグループ番号
	TCHAR			szGroup[65];				///< 選択したグループ名称
	short			nMonitorType;				///< 表示中のモニタタイプ\n
												///< 0:ビットモニタ  
												///< 1:ウォッチモニタ
	short			nBitCnt;					///< ビットモニタ　のデータ数
	short			nWatchBCnt;					///< ウォッチモニタのデータ数
	short			nWatchCCnt;					///< ウォッチモニタのデータ数
	short			nPageBit;					///< ビットモニタ　の表示中ページ番号
	short			nPageWatch;					///< ウォッチモニタの表示中ページ番号
	short			nPageBitMax;				///< ビットモニタ　の最大ページ番号
	short			nPageWatchMax;				///< ウォッチモニタの最大ページ番号
	SWBOX_BIT		*pBit_Monitor;				///< ビットモニタ情報
	SWBOX_WATCH		*pWatch_Monitor;			///< ウォッチモニタ情報
} SWBOX_INFO, *PSWBOX_INFO;
// <<<<<<<<<<<<<<<<<<<<< SwitchBox 用構造体 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>↑

/// 選択したモニタ対象の情報
/**
* モニタを行なう対象として選択したホストのPLC種別、モード、通信方法 \n
* デバイス種別、アドレス、ステータス情報を保持する
* （UF_DMON_CONFの一部として、$Lに保持される）
*/
typedef struct _UF_DMON_INFO {		///< モニタ表示用情報
	short			nFlg;			///< 機種読み出し済みフラグ
	short			nPlcType;		///< PLC種別 ( OMPLC_*** ) : デバイスネット使用不可機種は負値
	short			nPlcMode;		///< PLCステータスモード ( PLCMODE_*** )
	UF_DMON_ADR		uf_Adr;			///< ホスト情報
	short			nComu;			///< プロトコル種別 ( PRT_*** )
	short			nPrtType;		///< 通信プロトコル種別(FINS/MailBox) + 通信経路情報 ( PLC_X_YYY )
	short			nRetry;			///< リトライカウンタ
	short			nErr;			///< エラー発生中フラグ
	short			nDevType;		///< デバイスタイプ ( DEV_*** )
	WORD			wDevAdr;		///< モニタアドレス（通信用 IOM）
	WORD			wMonAdr;		///< モニタアドレス（表示用 Fins）
	short			nErrCnt;		///< 故障情報数
	WORD			wHostTblID;		///< wErr1: 故障情報１(未使用)  → wHostTblIDとして転用(S-RAM保存のため位置/サイズ変更不可のため)
	WORD			wErr2;			///< 故障情報２(未使用)
/* エラー時の戻り用種別とアドレスを追加 2000.09.20 */
	short			nDevKeep;		///< 保存用デバイスタイプ ( DEV_XXX ) (nDevTypeと同じ形式)
	WORD			wAdrKeep;		///< 保存用モニタアドレス（通信）
	WORD			wMonKeep;		///< 保存用モニタアドレス（表示）
/* BIN表示で[S][R]表示情報保持領域を追加 2000.09.20 */
	BYTE			bBitData[16];	///< ビット状態保持用文字列
	BYTE			bFlgData[2];	///< TU/CU用状態フラグ
/* ホスト番号保持 2000.10.04 */
	WORD			wDevMax[10];	///< デバイスＭＡＸ値データ
	WORD			wDevMaxEmBankCnt;	///< ＥＭ最大バンク数
	short			nHostID;		///< ホストＩＤ
	unsigned short	nStatRead:1;	///< ステータス読み出し済み
	unsigned short	nDataRead:1;	///< データ読み出し済み
	unsigned short	nSwBoxMes:1;	///< スイッチボックス用メッセージ表示
	unsigned short	nPlcModel:8;	///< todo 1. [NSV810]CJ2機種判別用
	unsigned short	nDmy:5;		///< 予約
} UF_DMON_INFO, *PUF_DMON_INFO;

/// デバイスモニタ用管理情報（外部変数として常時保持する）（$Lに保持される）
typedef struct _UF_DMON_CONF {		///< デバイスモニタ共通情報
	HOST			HostInf[CNT_HOSTDISP];		///< ホスト情報テーブル

	UF_DMON_INFO	uf_DmEntry[DMON_ENTRYCNT_X];///< 登録モニタのモニタ情報
	UF_DMON_INFO	uf_DmMon100[DMON_100ADR];	///< 連続モニタのモニタ情報
	UF_DMON_INFO	uf_DmErrInf;				///< 故障情報モニタのモニタ情報
	UF_DMON_INFO	uf_DmSwitchBox;				///< スイッチボックスのモニタ情報

	UF_DMON_INFO*	uf_wk;						///< 選択中モニタ情報: 上の４つのモニタ情報のいずれかのポインタを格納

	short			nDmonCnt;					///< 現在のモニタ数
	short			nDmonDisp;					///< 表示中画面種別
	short			nDispTopNo;					///< 選択画面で表示中のPLCの先頭番号
	short			nEndNo;						///< 選択可能PLC最終番号（登録数）
	short			nSelectNo;					///< 選択画面で選択したPLC番号
	short			nEntryNo;					///< 各画面でのデータ番号
	short			nChgMode;					///< 変更画面での変更モード
	BYTE			bBitData[32];				///< ビット単位での状態
	WORD			wChgData;					///< 変更用データ
	short			nPrtType;					///< デバイス選択画面でのPLC+プロトコル種別
	short			nDevType;					///< デバイス選択画面でのデバイス番号

	short			nSrvCnt;					///< サービス数
	short			nSerialA;					///< シリアルＡ使用有無: enum値 PRT_HLK,PRT_NTLK,PRT_*** を返す
	short			nSerialB;					///< シリアルＢ使用有無: enum値 PRT_HLK,PRT_NTLK,PRT_*** を返す
	short			nEtn;						///< イーサネット使用有無： 0:未使用, 1:使用中

	short			nPLCA;						///< 1:n時優先登録PLC種別＜未使用＞
	short			nPLCB;						///< 1:n時優先登録PLC種別＜未使用＞
	short			nRcvWait;					///< 受信待ちフラグ (モニタコマンド発行中は[1])
	WORD			nCntWait;					///< モニタパス回数 (モニタタイマを無視する回数)
	short			nDlgOpen;					///< 設定ダイアログオープン中＜未使用＞

	short			nRetryFlg;					///< リトライ有無フラグ： 0:リトライ無し, 1:リトライ有り
	short			nStartMon;					///< リトライ用先頭位置

	short			nEntMonCnt;					///< 登録モニタのモニタ数
	short			n100MonCnt;					///< 連続モニタのアドレス毎のCH数
	short			n100MonAdr;					///< 連続モニタの設定可能アドレス数
	short			nSboxCnt;					///< SwitchBoxの１画面表示情報数
	SWBOX_INFO		SboxInfo;					///< SwitchBox専用情報

	short			nRetPage;					///< デバイスモニタの戻り先ページ番号
	short			nMonitorOnly;				///< モニタオンリーモード（1=ﾓﾆﾀｵﾝﾘｰ）
	short			nQVGAindex;					///< QVGA用ｳｫｯﾁﾓﾆﾀﾍﾟｰｼﾞ位置
} UF_DMON_CONF, *PUF_DMON_CONF;					// (2498Byte)

/// 故障情報の種別用構造体
typedef struct _EERINFO {						///< Finsエラーメッセージ
	short			nErrNo;						///< エラー番号
} DMONERRINFO, *PDMONERRINFO;


#ifdef NB_V1
void	Dm_round_unlinearAddr( short nPlc, short nDevNo, WORD &nStart, WORD &nRangeMax, bool sw );
#else
void	Dm_round_unlinearAddr( short nPlc, short nDevNo, WORD& nStart, WORD& nRangeMax, bool sw );
#endif
short	Dm_modeMon_Disp(PUF_DMON_INFO, BYTE*, BYTE*, short, char* );
short	Dm_SetPlcType( PUF_DMON_INFO, short );
void	Dm_ChgAdrCol( PUF_DMON_INFO, short );
short	FinsSndRcv( PUF_DMON_INFO, BYTE *, short, BYTE * );
WORD	Dm_GetDevMax( PUF_DMON_INFO, short );
WORD	Fs_MboxAddr( short nPrtType, short nDevType, short nDevAdr );
short	Dm_ModeName( char *, char *, PUF_DMON_INFO );	//[V850] NEX対応

/* ----- Fins3225.cpp ----- */
short Fr_3225Stat( char * );
unsigned long Fs_FinsAddr( short, short, WORD, BYTE );
short Fs_CS1Reset( char *, short );
short Fs_PlcEntry( char *, short );
short Fs_PlcRelease( char *, short );
short Fs_StatRead( char *, short );
short Fr_StatRead( char *, short *, short );
void  Fr_ErrData( char *, WORD *, WORD *, short );
short Fs_StatChange( char *, short, short );
short Fs_GetPlcInfo( BYTE *, short );
void  Fr_GetPlcInfo( BYTE *, WORD *, WORD *, short );
short Fs_SetReset( char *, PUF_DMON_INFO, BYTE*, BYTE );
short Fs_ErrCancel( char *, short );
short Fs_TUCUSetReset( BYTE *, short, short, WORD, BYTE );
short Fs_TUCUMonitor( BYTE *, short, short, WORD );
short Fr_TUCUMonitor( BYTE *, short, WORD *, BYTE * );
short Fs_EmMonitor( BYTE *, short, short, WORD, WORD );
short Fr_EmMonitor( BYTE *, short, WORD *, WORD );
short Fs_EmWrite( BYTE *, short, short, WORD, WORD );
short Fs_0104Monitor( BYTE *, short, WORD *, WORD *, short );
short Fr_0104Monitor( BYTE *, short, WORD *, WORD *, short );

short Fs_RUT_ConnectF( char *, short, short, short );
short Fs_RUT_DisconnectF( char * );
short Fs_RUT_ChgPrcnbus( char *, short );
short Fs_EndPrcnbus( char * );
short Fs_ChgPrcnbus( char * );
short Fr_ChgPrcnbus( char *, short );
short Fs_RUT_Connect( char * );
short Fs_RUT_SendModeChg( char *, short );
short Fs_PrcnCmd( char *, BYTE, char *, short );
short Fs_RUT_Disconnect( char * );

/* ----- FinsMes.cpp ----- */
short GetFinsMessageDm( PUF_DMON_INFO pDmon, char *pRcvData, TCHAR *pFinsMes, short nBytes, short nSize, short nErrCancel );

/* ----- DmonMain.cpp ----- */
UF_DMON_CONF*	getDmonConf();
bool Dm_selectDmonInfo(int i);

BOOL	Dm_MemInit();
void	Dm_MemTerm();

void  Dm_Save();
int   Dm_Init( short, short );
int   Dm_Term();
void  Dm_SetDmonDisp( short );
int   Dm_InitHostInfo( short );
int   Dm_GetHostInfo();
//int   Dm_SetHostInfo();
int   Dm_SelectHost( void * );
short Dm_ScrHost( short );
short Dm_ModeName( char *, char *, short );
//WORD  CalDevReadSize( void * );

//int   Dm_MonEntry( void * );
int   Dm_Mon100( void * );
short Dm_Mon100Scr( short, short );
short Dm_Mon100JumpS( short );
short Dm_Mon100JumpE( short );
//int   Dm_ErrInfo( void * );
int   Dm_ErrCancel( void * );
short Dm_SetDevInfo( short );
short Dm_ScrDevInfo( short );
short Dm_SelectDev( short );
short Dm_ClearHost( short );
short Dm_MonChgCheck( void *, short );
short Dm_MonChangeInit( void *, short );
short Dm_MonChangeMode( void *, short );
short Dm_MonChangeBit( short );
short Dm_MonChangeWrite( void * );
short Dm_ModeChangeInit( short );
short Dm_ModeChange( short );

/* ----- DmonMonitor.cpp ----- */
//int   Dm_SwitchBox( void * );
int Dm_Monitor();

/* ----- DmonFunc.cpp ----- */
short DMONFUNCInit(unsigned long ulFunc);
short DMONFUNCQuit(unsigned long ulFunc);
short DMONFUNCOnEvent(unsigned long ulFunc);
short DMONFUNCOffEvent(unsigned long ulFunc);

/* ----- SbxMain.cpp ----- */
short SBX_Init();
void  SBX_Quit();
short SBX_Check();
short SBX_MakeSBTList();
short SBX_SelectSBT();
short SBX_SelectGroup();
BOOL  SBX_Scroll( short );
short SBX_ChangeInit( short, short );
BOOL  SBX_ChgStat( short );
void  SBX_ChgMonitorType();

/* ----- SbxSub.cpp ----- */
short SBX_ChkInfoType( FILE *, short, short, short );
short SBX_GetInfoType( FILE	*, char	* );
short SBX_MakeGroupList( FILE *, short );
short SBX_MakeGroupComment( FILE *, short );
void  SBX_ClrMonitorInfo( void * );
void  SBX_ClrRcvData( void * );
short SBX_GetMonitorInfo( void *, FILE *, short );
void  SBX_DispMonitorInfo( void * );
//short SBX_SetBit_Addr( void *, short, char * );
//short SBX_SetBit_Info( void *, short, short, char * );
//short SBX_SetWatch_Bit( void *, short, char * );
//short SBX_SetWatch_CH( void *, short, char * );
//BOOL  SBX_ChkSection( FILE *, short );
//short SBX_GetPage( void * );
//short SBX_GetCount(	FILE *, short, short );

/* ----- SbxString.cpp ----- */
BOOL  SBX_StrToAddr( char *, WORD *, WORD *, short * );
void  SBX_AddrToStr( char *, WORD, WORD wAddr, short );
BOOL GetCsvStr( short, char *, char * );
BOOL AddrStrToNum( char *, WORD *, short * );


#pragma pack(2)

#pragma pack()

#endif								// _STRUCTDEVMONCOMMFORGEN_H_INC
