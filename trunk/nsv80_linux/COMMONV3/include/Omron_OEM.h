
#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif


#pragma pack(2)

/////////////////////////////////////////////////////////////////////////
//	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION					300			// Ver3.00（モニタ対応）
#define MAX_SRNSAVER				64			// Maximum Screen Saver String Length
#define MAX_NODE_NUM				254
#define MAX_REAL_NODE_NUM			32

#define NS_D_VER					0x0200		// 01.8.21 T.Shimizu V2.00
#define NS_D_LANG_TYPE				0x0000		/* 0:日本語/1:英語 */

// 01.3.13 K.Konomi 機種タイプ追加
#define NS12_TYPE	0
#define NS10_TYPE	1
#define NS7_TYPE	2
#define MAX_TYPE_NAME	16

typedef struct tagIPA_ADDR {
	unsigned char	nAddr1;	// The four bytes of the IP address
	unsigned char	nAddr2;
	unsigned char	nAddr3;
	unsigned char	nAddr4;
	UINT	nInError;		// Address byte with erroroneous/missing data (1..4)
} IPA_ADDR;

typedef struct _ADDR_STRUCT{
	unsigned short	nNodeNo;
	IPA_ADDR		ipaAddr;
}ADDR_STRUCT;

typedef struct _TABLE_STRUCT{
	unsigned short	nNum;
	ADDR_STRUCT		addrTable[MAX_NODE_NUM];
}TABLE_STRUCT;

// 2001-09-05	Start	H.Ishii
// 自ネットワークアドレス格納用構造体定義
typedef struct _NETWORK_TABLE{
	BOOL bEnabled;		// 使用している:TRUE 使用していない:FALSE
	short nUnit;		// ユニット番号
	short nAddress;		// ネットワークアドレス
}NETWORK_TABLE, *PNETWORK_TABLE;
// ルーチングテーブル格納用構造体定義
typedef struct _ROUTING_TABLE{
	short nLastNetwork;
	short nRelayNetwork;
	short nRelayNode;
}ROUTING_TABLE, *PROUTING_TABLE;
// 2001-09-05	End

//2004.3.23 add by m.baba ﾓﾃﾞﾑ接続対応
typedef struct _MODEM_STRUCT
{
	unsigned short nTransSpeed :4;				//通信速度
	unsigned short nDataBit    :1;				//ﾃﾞｰﾀﾋﾞｯﾄ
	unsigned short nStopBit    :1;				//ｽﾄｯﾌﾟﾋﾞｯﾄ
	unsigned short nParity     :2;				//ﾊﾟﾘﾃｨ
	unsigned short nReserve    :8;				//予約
}MODEM_STRUCT, *PMODEM_STRUCT;


/////////////////////////////////////////////////////////////////////////
//	OMRON_OEM構造体（PROJECT_FILE構造体のcOemPara[4096]に対応）
/////////////////////////////////////////////////////////////////////////
typedef struct _OMRON_OEM{
	//	PT動作
	unsigned short	nSysWaitTime;			//	ｼｽﾃﾑ起動待ち時間
	unsigned short	nTouchSound		:1;		//	ﾀｯﾁｽｲｯﾁ入力音(1:ON 0:OFF)
	unsigned short	nBuzzer			:2;		//	ﾌﾞｻﾞｰ音	(0:ON, 1:OFF, 2:Error On)
	unsigned short	nSrnSaverAct	:2;		//	ｽｸﾘｰﾝｾｰﾊﾞ動作( 0:画面消去 1:文字列表示 2:なし)
	unsigned short	nExtMem			:3;		//	ﾘｿｰｽﾒｰﾀ拡張ﾒﾓﾘ(0:無し 1:14366KB)
	unsigned short	xxx				:8;	// dumy
	unsigned short	nSrnSaverTime;			//	ｽｸﾘｰﾝｾｰﾊﾞ起動時間
#ifndef _UNICODE
	_TCHAR			szSrnSaverStr[(MAX_SRNSAVER+1)*2];	//	ｽｸﾘｰﾝｾｰﾊﾞ文字列
#else
	TCHAR			szSrnSaverStr[MAX_SRNSAVER+1];
#endif
/////////////////////////////////////////////////////////////////////////////////////

	ADDRESS_NUM		addrCB;				//	$B	
	ADDRESS_NUM		addrCW;				//	$W
	ADDRESS_NUM		addrSB;				//	$SB
	ADDRESS_NUM		addrSW;				//	$SW
	unsigned short	nFileType		:1;		//形式	(0:1ﾌｧｲﾙ 1:複数ﾌｧｲﾙ)
	unsigned short	nSerialA		:2;		// 0:使用しない 1: 使用する 2: ﾊﾞｰｺｰﾄﾞ (Serial PortA)
	unsigned short	nSerialB		:2;		// 0:使用しない 1: 使用する 2: ﾊﾞｰｺｰﾄﾞ (Serial PortB)
	unsigned short	nCtrlLink		:1;		// 0:使用しない 1: 使用する (Controller Link) 
	unsigned short	nEthernet		:1;		// 0:使用しない 1: 使用する 
//////////////////////////////////////////////////////////////////////////////////////

//	履歴
	unsigned short	nMaxFileNum;	// ﾊｰﾄﾞｺﾋﾟｰ ﾌｧｲﾙ数
//////////////////////////////////////////////////////////////////////////////////////

//	通信全体
	unsigned short	nRefreshTime;	//$SB.$SW更新周期
///////////////////////////////////////////////////////////////////////////////////////

//	シリアルポート
	unsigned short	nProtolA		:4;		//	ﾌﾟﾛﾄｺﾙ(1:上位ﾘﾝｸ 2:NTﾘﾝｸ(1:1) 3:NTﾘﾝｸ(1:n) 4:高速NTﾘﾝｸ)
	unsigned short	nTransSpeedA	:2;	//	転送速度	(0:9600 1:19200)
	unsigned short	nProtolB		:4;		//	ﾌﾟﾛﾄｺﾙ(1:上位ﾘﾝｸ 2:NTﾘﾝｸ(1:1) 3:NTﾘﾝｸ(1:n) 4:高速NTﾘﾝｸ)
	unsigned short	nTransSpeedB	:2;	//	転送速度	(0:9600 1:19200)
	unsigned short	aaa				:4;
	unsigned short	nDeviceNoA;			//	NTﾘﾝｸ(1:N)号機番号
	unsigned short	bAutoResetA;		//	
	unsigned short	nTimeOutMonTimeA;
	unsigned short	nRetryA;
	unsigned short	nDeviceNoB;		//	NTﾘﾝｸ(1:N)号機番号
	unsigned short	bAutoResetB;
	unsigned short	nTimeOutMonTimeB;
	unsigned short	nRetryB;
////////////////////////////////////////////////////////////////////////////////////////

//	バーコード
	unsigned short	nDataBit	:1;		//	0: 7 bits, 1: 8bits
	unsigned short  nStopBit	:1;		//	0: 1bit,	1:2bits
	unsigned short	nParity		:2;		//	0: 無し	1:奇数 2:偶数
	unsigned short	nCommSpeed	:2;		//	0:4800 1:9600 2:19200
	unsigned short	nInputType	:2;		//	0:手動	1:自動
	unsigned short	yyy			:8;
//////////////////////////////////////////////////////////////////////////////////////////

//	Controller Link
	unsigned short	nNetworkNo;
	unsigned short	nNodeNo;
/*KIMURA 2001/08/22 コントローラリンク復活＆追加 start */
	unsigned short nTransSpeed;		// 0:250K 1:500K 2:1M 3:2M
/*KIMURA 2001/08/22 コントローラリンク復活＆追加 end */
///////////////////////////////////////////////////////////////////////////////////////////

//	Ethernet
	unsigned short	nNetworkNoE;
	unsigned short	nNodeNoE;
	unsigned short	nUDPNo;
	unsigned short	nChange;		//	0:IPｱﾄﾞﾚｽﾃｰﾌﾞﾙ 1:自動 2: IPｱﾄﾞﾚｽﾃｰﾌﾞﾙ+自動
	IPA_ADDR		ipaIPAddr;
	IPA_ADDR		ipaSubAddr;
	IPA_ADDR		ipaGatewayAddr;
	IPA_ADDR		ipaProxyAddr;
	TABLE_STRUCT	tabChangeTable;
	unsigned short	nTabSize;

//2000/02/07 仕様変更に伴う追加 Add by Y.Tsuji
	unsigned short	nRetryCount;
	unsigned short	bAutoReset;
//2000/02/07 仕様変更に伴う追加 End;

//2000/04/04 システムメモリの割付設定を追加 Add by Y.Tsuji.
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nSBBasic	:1;		//	0: OFF, 1: ON
	unsigned short	nSBExt		:1;		//	0: OFF, 1: ON
	unsigned short	nSWDisp		:1;		//	0: OFF, 1: ON
	unsigned short	nSWPopup	:1;		//	0: OFF, 1: ON
	unsigned short	nSWPt		:1;		//	0: OFF, 1: ON
	unsigned short	nSWDate		:1;		//	0: OFF, 1: ON
	unsigned short	nSWAlarm	:1;		//	0: OFF, 1: ON
	unsigned short	nSWMacro	:1;		//	0: OFF, 1: ON
	unsigned short	nSWIndex	:1;		//	0: OFF, 1: ON

	unsigned short	nSWDataLog	:1;		//	0: OFF, 1: ON
	unsigned short	nSBDrive	:1;		//	0: OFF, 1: ON
	unsigned short	nSBExt2		:1;		//	0: OFF, 1: ON
	unsigned short	nSWDblk		:1;		//  0: OFF, 1: ON [NSV620]
	unsigned short	nSWLogin	:1;		//  0: OFF, 1: ON [NSV660]
	unsigned short	nDmy2		:2;		//	１６ビット単位補正
#else /* SH系 (上位から)*/
	unsigned short	nDmy2		:2;		//	１６ビット単位補正
	unsigned short	nSWLogin	:1;		//  0: OFF, 1: ON [NSV660]
	unsigned short	nSWDblk		:1;		//  0: OFF, 1: ON [NSV620]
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
//2000/04/04 システムメモリの割付設定を追加 Add by Y.Tsuji.

//2001/02/16 add by Nakata : NS-Designerﾊﾞｰｼﾞｮﾝ情報追加 (S)
	unsigned short nNSDVer;			// NS-Designerバージョン
	unsigned short nNSDLang;		// NS-Designer言語モード
//2001/02/16 add by Nakata : NS-Designerﾊﾞｰｼﾞｮﾝ情報追加 (E)

// 01.3.13 K.Konomi 機種タイプ追加
	short nNStype;					// 0:NS12 1:NS10 1:NS7
#ifndef _UNICODE
	_TCHAR szNStype[(MAX_TYPE_NAME + 1) * 2];	//  機種名
#else
	TCHAR szNStype[MAX_TYPE_NAME + 1];			//  機種名
#endif

// 2001-05-17	Start	H.Ishii
// 運転中信号間隔追加
	unsigned short	iOnOffInterval;		// 回数:1-256
// 2001-05-17	End

/*KIMURA 2001/08/22 コントローラリンク復活＆追加 start */
	unsigned short nStartDataLink;		// データリンク起動 0:自動 1:手動
/*KIMURA 2001/08/22 コントローラリンク復活＆追加 end */

// V2.00追加情報 2001.08.21 T.Shimizu↓
	short nVideoInput;				// 0:NTSC, 1:PAL, 2～:未定
// V2.00追加情報 2001.08.21 T.Shimizu↑

// 2001-09-06	Start	H.Ishii
// ルーチングテーブルを追加
	ROUTING_TABLE stRoute[20];
// 2001-09-06	End

// 2001-12-04	Start	H.Ishii
// 言語切り換え対応
// 言語情報保持変数追加
	short nLang;
// 2001-12-04	End

// 2002/09/06 s.okui メモリリンク予約領域追加 >>
// 2002-05-01	Start	H.Ishii
// メモリリンク対応
	unsigned short nMLSpeed:2;			// 通信速度(0:9600bps/1:19200bps/2:38400bps)
	unsigned short nMLDataBit:1;		// データビット(0:7bit/1:8bit)
	unsigned short nMLStopBit:1;		// ストップビット(0:1bit/1:2bit)
	unsigned short nMLParity:2;			// パリティ(0:なし/1:奇数/2:偶数)
	unsigned short nMLFlowCtrl:1;		// フロー制御(0:なし/1:あり)
	unsigned short nMLResponse:1;		// レスポンス(0:なし/1:あり)
	unsigned short nMLxxx;				// 予約
	unsigned short nMLCommBit;			// 通信開始$B(0～32767)
	unsigned short nMLCommWord;			// 通信開始$W(0～32767)
// 2002-05-01	End
// 2002/09/06 s.okui メモリリンク予約領域追加 <<

// 2002/09/09 s.okui ユーザ要望 銘板切換保持 >>
	short nLangStart;

// 2002/09/11 s.okui ユーザ要望 ビデオキャプチャ >>
	short nSystemVideCap;

// 2002/09/05 s.okui ユーザ要望 CLKステータス >>
	short nClkStatus;
	short nClkOffset;

	/* Ver4 LAN速度設定 */
	short	nLanSpeed;					///< LAN速度設定(0:自動切換え, 1:10BASE-T固定)
	/* Ver4 プリンタ設定 */
	short	nPrintCtrl;					///< プリンタ制御方式
	short	nPrintType;					///< 印刷方法

	/****************************************
		V4.1
	****************************************/
	// ｼﾘｱﾙﾎﾟｰﾄ設定(拡張)	nSerialA/Bが0以外の時に有効
	// (0:なし) 1:PLC, 2:ﾊﾞｰｺｰﾄﾞﾘｰﾀﾞ 3:温調ﾕﾆｯﾄ 4:ﾒﾓﾘﾘﾝｸ
	// uenishi++, 2003/04/11, 2bitじゃ全然足りません…
	unsigned short	nExSerialA;
	unsigned short	nExSerialB;

	// 各ベンダ用シリアルポート設定 ///////////////////////////////////////////
	/// 三菱 A シリーズPLC用設定データ
	struct MPROA_STRUCT
	{
		unsigned short	bFX2PIF		: 1;
		unsigned short	nReserve	: 15;
	} MPROA_PortA, MPROA_PortB;

	/// 三菱 Q シリーズPLC用設定データ
	struct MPROQ_STRUCT
	{
		// 通信速度 - 0:9600, 1:19200, 2:38400, 3:57600, 4:115200
			unsigned short	nTransSpeed	: 4;
		// 予約
			unsigned short	nReserve	: 12;
	} MPROQ_PortA, MPROQ_PortB;

	/// 温調用設定データ
	struct THERMO_STRUCT
	{
		// 通信速度 - 0:2400, 1:4800, [2:9600], 3:19200, 4:38400, 5:56200, 6:115200
		unsigned short	nTransSpeed	: 4;
		// 予約
		unsigned short	nReserve	: 12;
		char			nReserve2 [6];
	} Thermo_PortA, Thermo_PortB;
	///////////////////////////////////////////////////////////////////////////

// 2003-06-06	Start	H.Ishii
// NSV5:ポップアップメニュー改善
	short nPopMenuColor;				///< 文字色(0～253)
	short nPopMenuSize;					///< サイズ
										///< 1x1=0x8101
										///< 1x2=0x8102
										///< 2x1=0x8201
										///< 2x2=0x8202
										///< 3x3=0x8303
										///< 4x4=0x8404
										///< 8x8=0x8808
	short nPopMenuBack;					///< 背景色(0～253)
	short nPopMenuSeparate;				///< 区切り(0:表示しない　1:表示する)
// 2003-06-06	End

	short nDevMonitorMode;				///< Ver5 ﾃﾞﾊﾞｲｽﾓﾆﾀのﾓﾆﾀｵﾝﾘﾓｰﾄﾞ(0:OFF 1:ON)
	short nPLCboard;					///< Ver5 PLCﾎﾞｰﾄﾞ使用有無(0:使用しない 1:使用する)

// NSV51:新ビデオボード対応
	short nVideoBoard;					///< Ver51 ビデオボード種別
	short nVideoColor;					///< Ver51 ビデオ表示色

	short nMBOption;		///Ver5.10 MSGBOXﾏｸﾛ改行ｵﾌﾟｼｮﾝ

//2004-02-19	フォント自動調整の倍率設定対応
	short nFontFitMagnification;	// フォントの自動調整の倍率(50-100)

//2004.3.23 add by m.baba ﾓﾃﾞﾑ接続対応
	MODEM_STRUCT m_Modem_PortA;			//SerialAﾓﾃﾞﾑﾃﾞｰﾀの格納用
	MODEM_STRUCT m_Modem_PortB;			//SerialBﾓﾃﾞﾑﾃﾞｰﾀの格納用

// 2004-03-24	BCD/BIN切り換え対応
	unsigned short nSWDispBIN:1;
	unsigned short nSWPopupBIN:1;
	unsigned short nSWPtBIN:1;
	unsigned short nSWDateBIN:1;
	unsigned short nSWAlarmBIN:1;
	unsigned short nSWMacroBIN:1;
	unsigned short nSWIndexBIN:1;
	unsigned short nSWTrendBIN:1;
	unsigned short nSWDblkBIN:1;	//[NSV620] ﾃﾞｰﾀﾌﾞﾛｯｸ
	unsigned short NSWLoginBIN:1;	//[NSV660] ﾛｸﾞｲﾝ
	unsigned short nReserve:6;

// 2004-03-24	CF残容量警告対応
	unsigned short nCFRemainingCapacity;

// 2004.4.5 add by m.baba
// 数値入力&表示強化対応
	short nNumInputMode;		//現在値表示選択　0:入力欄をｸﾘｱする　1:現在値を表示する
// 2004.4.5 end
// 2004.4.5 add by m.baba
// 文字列入力&表示強化対応
	short nInputStringColor;	//入力文字色(0～255)
	short nInputBackColor;		//入力欄背景色(0～255)
// 2004.4.5 end
// NCDV6 INC3 機能強化 間接指定BCD/BIN設定 2004/04/21 >>
	short nPageSelectBCD;
	short nFileLineSelBCD;
	short nAlarmIDWriteBCD;
	short nAlarmInfoWriteBCD;
// NCDV6 INC3 機能強化 間接指定BCD/BIN設定 2004/04/21 <<
//2004.6.1 add by m.baba [s] ﾃﾞｰﾀﾛｸﾞ時間軸BCD/BIN設定
	short nDataLogCursorBCD;	//データログ時間軸用 BCD/ﾊﾞｲﾅﾘ設定 0:バイナリ 1:BCD

	PROJECT_TRIGER_INFO	ProjTrigerInfo;	// [NSV6.1]プロジェクトトリガマクロ設定情報
	short nMacroIndirectBCD;			// マクロ間接指定BCD/BIN設定

	short nLandScape;					///[NSV620] 画面ランドスケープ印刷 0:なし 1:あり
	unsigned short nMLCommHBit;			// [NSV620]通信開始$HB(0～8191)
	unsigned short nMLCommHWord;		// [NSV620]通信開始$HW(0～8191)
	short nLineDrawBCD;					// [NSV630]連続線描画部品BCD/ﾊﾞｲﾅﾘ設定 0:バイナリ 1:BCD

	short nHexEdit;						// [NSV603A専用]ﾘﾚｰｱﾄﾞﾚｽ 16進入力設定

	unsigned short nSRAM;				///<[NSV640]$Lへ保存するデータ種別0: データログ 1:折れ線グラフ

	///[NSV650] ﾊﾝﾃﾞｨ対応 2005.06.06
	///		0 : ｷｰ状態ﾓﾆﾀｱﾄﾞﾚｽ(非常停止)
	///		1 : ｷｰ状態ﾓﾆﾀｱﾄﾞﾚｽ(F3)
	///		2 : ｷｰ状態ﾓﾆﾀｱﾄﾞﾚｽ(F4)
	///		3 : ｷｰ状態ﾓﾆﾀｱﾄﾞﾚｽ(F5)
	///		4 : ｷｰ状態ﾓﾆﾀｱﾄﾞﾚｽ(F8)
	///		5 : ｷｰ状態ﾓﾆﾀｱﾄﾞﾚｽ(F9)
	///		6 : ｷｰ状態ﾓﾆﾀｱﾄﾞﾚｽ(F10)
	///		7 : ｽﾃｰｼｮﾝ状態ﾓﾆﾀｱﾄﾞﾚｽ
	unsigned short nHandySetting;		///<[NSV650]ハンディ設定有無
	ADDRESS_NUM	   addrHandy[8];		///<[NSV650]ハンディ設定アドレス

	///[NSV660]ｾｷｭﾘﾃｨ対応
	short	nLoginOption;				///< [NSV660]ﾛｸﾞｲﾝ設定有無（0:なし/1:あり）
	short	nLogoutTime;				///< [NSV660]ﾀｲﾑｱｳﾄ時間（0-60分）
	short	nLogoutChangeScreen;		///< [NSV660]ﾛｸﾞｱｳﾄ時画面切替有無（0：なし/1:あり）
	short	nLogoutChangeScreenNo;		///< [NSV660]ﾛｸﾞｱｳﾄ時画面切替番号(0-3999)

	ADDRESS_NUM		addrSE;				///< [NSV670]NT互換対応 $SE(ウインドウ制御エリア割付先頭アドレス)

}OMRON_OEM,*POMRON_OEM;

/*****************************************************************************/
/* Endian変換 */
typedef struct _OMRON_OEM_END{
	//	PT動作
	unsigned short	nSysWaitTime;			//	ｼｽﾃﾑ起動待ち時間
	short	nBitFld1;
	unsigned short	nSrnSaverTime;			//	ｽｸﾘｰﾝｾｰﾊﾞ起動時間
	TCHAR			szSrnSaverStr[MAX_SRNSAVER+1];
/////////////////////////////////////////////////////////////////////////////////////

	ADDRESS_NUM		addrCB;				//	$B	
	ADDRESS_NUM		addrCW;				//	$W
	ADDRESS_NUM		addrSB;				//	$SB
	ADDRESS_NUM		addrSW;				//	$SW
	short	nBitFld2;
//////////////////////////////////////////////////////////////////////////////////////

//	履歴
	unsigned short	nMaxFileNum;	// ﾊｰﾄﾞｺﾋﾟｰ ﾌｧｲﾙ数
//////////////////////////////////////////////////////////////////////////////////////

//	通信全体
	unsigned short	nRefreshTime;	//$SB.$SW更新周期
///////////////////////////////////////////////////////////////////////////////////////

//	シリアルポート
	short	nBitFld3;
	unsigned short	nDeviceNoA;			//	NTﾘﾝｸ(1:N)号機番号
	unsigned short	bAutoResetA;		//	
	unsigned short	nTimeOutMonTimeA;
	unsigned short	nRetryA;
	unsigned short	nDeviceNoB;		//	NTﾘﾝｸ(1:N)号機番号
	unsigned short	bAutoResetB;
	unsigned short	nTimeOutMonTimeB;
	unsigned short	nRetryB;
////////////////////////////////////////////////////////////////////////////////////////

//	バーコード
	short	nBitFld4;
	short	nBitFld5;
//////////////////////////////////////////////////////////////////////////////////////////

//	Controller Link
	unsigned short	nNetworkNo;
	unsigned short	nNodeNo;
	unsigned short	nTransSpeed;	//	0:2M 1:1M 2:500K
///////////////////////////////////////////////////////////////////////////////////////////

//	Ethernet
	unsigned short	nNetworkNoE;
	unsigned short	nNodeNoE;
	unsigned short	nUDPNo;
	unsigned short	nChange;		//	0:IPｱﾄﾞﾚｽﾃｰﾌﾞﾙ 1:自動 2: IPｱﾄﾞﾚｽﾃｰﾌﾞﾙ+自動
	IPA_ADDR		ipaIPAddr;
	IPA_ADDR		ipaSubAddr;
	IPA_ADDR		ipaGatewayAddr;
	IPA_ADDR		ipaProxyAddr;
	TABLE_STRUCT	tabChangeTable;
	unsigned short	nTabSize;

//2000/02/07 仕様変更に伴う追加 Add by Y.Tsuji
	unsigned short	nRetryCount;
	unsigned short	bAutoReset;
//2000/02/07 仕様変更に伴う追加 End;

//2000/04/04 システムメモリの割付設定を追加 Add by Y.Tsuji.
	short	nBitFld6;
//2000/04/04 システムメモリの割付設定を追加 Add by Y.Tsuji.

//2001/02/16 add by Nakata : NS-Designerﾊﾞｰｼﾞｮﾝ情報追加 (S)
	unsigned short nNSDVer;			// NS-Designerバージョン
	unsigned short nNSDLang;		// NS-Designer言語モード
//2001/02/16 add by Nakata : NS-Designerﾊﾞｰｼﾞｮﾝ情報追加 (E)

// 01.3.13 K.Konomi 機種タイプ追加
	short nNStype;					// 0:NS12 1:NS10 1:NS7
#ifndef _UNICODE
	_TCHAR szNStype[(MAX_TYPE_NAME + 1) * 2];	//  機種名
#else
	TCHAR szNStype[MAX_TYPE_NAME + 1];			//  機種名
#endif
// 2001-05-17	Start	H.Ishii
// 運転中信号間隔追加
	unsigned short	iOnOffInterval;		// 回数:1-256
// 2001-05-17	End

/*KIMURA 2001/08/22 コントローラリンク復活＆追加 start */
	unsigned short nStartDataLink;		// データリンク起動 0:自動 1:手動
/*KIMURA 2001/08/22 コントローラリンク復活＆追加 end */

// V2.00追加情報 2001.08.21 T.Shimizu↓
	short nVideoInput;				// 0:NTSC, 1:PAL, 2～:未定
// V2.00追加情報 2001.08.21 T.Shimizu↑

}OMRON_OEM_END,*POMRON_OEM_END;

// 00/04/22 add Nakata(S)
#ifdef _OS9000
/* Initial 0-4 */
#define  INITIAL_INI_OFFSET		0
#define  INITIAL_INI_COUNT		5
	/* ScreenSaver 5-6 */
#define  SCREENSAVER_INI_OFFSET 5
#define  SCREENSAVER_INI_COUNT 	2
	/* EmMemory 7-15 */
#define  EMMEMORY_INI_OFFSET	7
#define  EMMEMORY_INI_COUNT		9
typedef struct _Omron_oem_System {
	SHORT	nSB_Sid;			// $SB用SID(3ch:251)
	BYTE	SBUpBit[3];			// 更新フラグ
	SHORT 	NSBBasic;			// $SB基本動作
	SHORT	NSBExt;				// $SB拡張
	SHORT	nSW_Sid;			// $SW用SID(36ch:252)
	BYTE	SWUpBit[37];		// 更新フラグ
	SHORT  	NSWDisp;			// $SW画面
	SHORT	NSWPopup;			// $SWﾎﾟｯﾌﾟｱｯﾌﾟ画面
	SHORT	NSWPt;				// $SWPT動作
	SHORT	NSWDate;			// $SW日付・時間
	SHORT	NSWAlarm;			// $SWアラーム
	SHORT	NSWMacro;			// $SWマクロ
	SHORT	NSWIndex;			// $SWアドレスインッデックス
} OMRON_OEM_SYSMEM;
typedef OMRON_OEM_SYSMEM * POMRON_OEM_SYSMEM;


#define	SYSTEM_INI_FNAME	"/fr0/etc/SYSTEM.INI"

/* $SBオフセット定義 */
#define PANEL_SYSSB_OFFSET		3
#define PANEL_SYSSB_ALIVE 	    0			//	生存信号●
#define PANEL_SYSSB_ALIVE2 	    1			//	稼動状況
#define PANEL_SYSSB_PAGECHANGE  2			//	画面切り替えストローブ
#define PANEL_SYSSB_PAGEDISABLE 3			//	画面切り換え許可
#define PANEL_SYSSB_POPPAGE	    4			//	ポップアップ画面オープン許可
#define PANEL_SYSSB_KEYDISP	    5			//	数値入力パッド表示状態
#define PANEL_SYSSB_LIGHT1		6			//  バックライト高輝度
#define PANEL_SYSSB_LIGHT2		7			//  バックライト中輝度
#define PANEL_SYSSB_LIGHT3		8			//  バックライト低輝度
#define PANEL_SYSSB_LIGHTOFF	9			//  バックライトOFF
#define PANEL_SYSSB_LIGHTMODE	10			//  バックライトMODE
#define PANEL_SYSSB_LIGHTINF	11			//  バックライト状況
#define PANEL_SYSSB_BUZZER1		12			//  連続ブザー
#define PANEL_SYSSB_BUZZER2		13			//  連続ブザー短音
#define PANEL_SYSSB_BUZZER3		14			//  連続ブザー長音

#define PANEL_SYSSB_NTLKA		16			//  ポートA NTリンク優先登録(1:N)
#define PANEL_SYSSB_NTLKB		17			//  ポートB NTリンク優先登録(1:N)
#define PANEL_SYSSB_NOOPE	    18			//	タッチ操作なし検知
#define PANEL_SYSSB_DISABLE     19			//	入力禁止
#define PANEL_SYSSB_NUMDISABLE  20			//	数値文字列入力禁止
#define PANEL_SYSSB_SHAPE_FLICKER0    21	//	図形フリッカ（低速）
#define PANEL_SYSSB_SHAPE_FLICKER1    22	//	図形フリッカ（中速）
#define PANEL_SYSSB_SHAPE_FLICKER2    23	//	図形フリッカ（高速）

#define PANEL_SYSSB_ALARM_INIT 		  32	//	アラーム履歴初期化
#define PANEL_SYSSB_SAVE_ALARMLOG     33	//	アラーム履歴保存
#define PANEL_SYSSB_ALARM_PAGE 		  34	//	アラーム発生時自動画面切り変え

#define PANEL_SYSSB_INIT_DATALOG      35	//	データログ初期化
#define PANEL_SYSSB_SAVE_DATALOG      36	//	データログ保存

#define PANEL_SYSSB_INIT_OPELOG		  37	//	操作ログ初期化
#define PANEL_SYSSB_SAVE_OPELOG		  38	//	操作ログ保存
#define PANEL_SYSSB_OPELOG0	   39			//	機能部品操作ログ実行
#define PANEL_SYSSB_OPELOG1	   40			//	画面切り替え操作ログ実行
#define PANEL_SYSSB_OPELOG2    41			//	マクロ実行操作ログ実行

#define PANEL_SYSSB_INIT_ERRLOG       42	//	エラーログ初期化
#define PANEL_SYSSB_SAVE_ERRLOG       43	//	エラーログ保存
#define PANEL_SYSSB_MACRO_CYCLIC	  44	//	低周期マクロ停止
#define PANEL_SYSSB_MACRO_ERR_ACTION  45	//	マクロ実行時エラー処理
#define PANEL_SYSSB_MACRO_ERR_FLAG 	  46	//	マクロ実行エラー通知

/* $SWオフセット定義 */
#define PANEL_SYSSW_OFFSET		32
#define PANEL_SYSSW_PAGE	    0			//	画面ページ番号
#define PANEL_SYSSW_POPPAGE0    1			//	ポップアップウィンドウ１画面番号
#define PANEL_SYSSW_POPPAGE0_X  2			//	ポップアップウィンドウ１画面X座標
#define PANEL_SYSSW_POPPAGE0_Y  3			//	ポップアップウィンドウ１画面Y座標
#define PANEL_SYSSW_POPPAGE1    4			//	ポップアップウィンドウ２画面番号
#define PANEL_SYSSW_POPPAGE1_X  5			//	ポップアップウィンドウ２画面X座標
#define PANEL_SYSSW_POPPAGE1_Y  6			//	ポップアップウィンドウ２画面Y座標
#define PANEL_SYSSW_POPPAGE2    7			//	ポップアップウィンドウ３画面番号
#define PANEL_SYSSW_POPPAGE2_X  8			//	ポップアップウィンドウ３画面X座標
#define PANEL_SYSSW_POPPAGE2_Y  9			//	ポップアップウィンドウ３画面Y座標
#define PANEL_SYSSW_LANG	   10			//	現在表示中の銘板切り換え番号
#define PANEL_SYSSW_ALIVE      11			//	生存信号間隔
#define PANEL_SYSSW_DISABLE    12			//	タッチ操作なし検知時間
#define PANEL_SYSSW_NOOPE	   13			//	入力禁止解除パスワード

#define PANEL_SYSSW_DATETIMEM   14			//	現在日付
#define PANEL_SYSSW_DATETIMED   15			//	現在日付
#define PANEL_SYSSW_DATETIMEY   16			//	現在日付
#define PANEL_SYSSW_DATETIMEW   17			//	現在日付

#define PANEL_SYSSW_ALARM_CNT   18			//	発生アラーム数
#define PANEL_SYSSW_ALARM_ON    19			//	アラーム・イベントON時のアラームID番号
#define PANEL_SYSSW_ALARM_OFF   20			//	アラーム・イベントOFF時のアラームID番号
#define PANEL_SYSSW_ALARM_ID    21			//	アラーム・イベント部品押下時のアラームID番号
#define PANEL_SYSSW_OPELOG2     22			//	操作ログ
#define PANEL_SYSSW_MACRO_ERR_NO	   23	//	マクロエラー番号
#define PANEL_SYSSW_MACRO_ERR_PAGE	   24	//	マクロ発生ページ番号
#define PANEL_SYSSW_MACRO_ERR_ID	   25	//	マクロエラー発生機能部品ID
#define PANEL_SYSSW_MACRO_ERR_EVENT	   26	//	マクロエラー実行タイミング

#define PANEL_SYSSW_INDEX0	   27	//	アドレスインデックス(I0)
#define PANEL_SYSSW_INDEX1	   28	//	アドレスインデックス(I1)
#define PANEL_SYSSW_INDEX2	   29	//	アドレスインデックス(I2)
#define PANEL_SYSSW_INDEX3	   30	//	アドレスインデックス(I3)
#define PANEL_SYSSW_INDEX4	   31	//	アドレスインデックス(I4)
#define PANEL_SYSSW_INDEX5	   32	//	アドレスインデックス(I5)
#define PANEL_SYSSW_INDEX6	   33	//	アドレスインデックス(I6)
#define PANEL_SYSSW_INDEX7	   34	//	アドレスインデックス(I7)
#define PANEL_SYSSW_INDEX8	   35	//	アドレスインデックス(I8)
#define PANEL_SYSSW_INDEX9	   36	//	アドレスインデックス(I9)

#endif /* _OS9000 */


// 00/04/22 add Nakata(E)

#pragma pack()

