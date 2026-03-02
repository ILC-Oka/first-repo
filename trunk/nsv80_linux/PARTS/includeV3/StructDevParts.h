// ==========================================================================
// @(h) StructDevParts.h 

// @(s)
// オムロン NSシリーズ専用
// デバイスライブラリ部品用ヘッダーファイル
//				 
// 作成     2002.09.09 (RUNﾊﾞｰｼﾞｮﾝ V3.0 S.Nakata)

// 修正履歴
// 2002.09.09 S.Nakata	新規作成

#pragma pack(2)

/////////////////////////////////////////////////////////////////////////
///	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION			300					///< NS Ver3.00
#define NAM_DEFFILE			_T("DevParts.Def")
#define MACRO_NUM			10					///< トリガマクロ登録数

// 2004-02-20	コメントを64文字まで入力可能とする
#define MAX_COMMENT_64		64

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

#define NS_PORT_A_NUM		1				///< ポートＡ用ポート番号
#define NS_PORT_B_NUM		2				///< ポートＢ用ポート番号
#define NS_PORT_ETN_NUM		3				///< イーサネット/CLK用ポート番号

#define DEVPARTSSIZE_BLD	sizeof(PANEL_DEVPARTS_OM_BLD) - (((MAX_COMMENT_64 + 1) * 2) * 10)

//////////////////////////////////////////////////////////////////////////////
///  コメント構造体(共通)
typedef struct _PANEL_COMMENT_OM {
ULONG	ulByteSize;					///<コメントデータサイズ
void  	*pBuf;						///<コメントデータ格納エリアのポインタ
} PANEL_COMMENT_OM, *PPANEL_COMMENT_OM;

//////////////////////////////////////////////////////////////////////////////
///  デバイスライブラリ部品構造体(共通)
typedef struct _PANEL_DEVPARTS_OM {
/// === 通信設定用 ===
	BYTE	cPortNo			;		///< ｺﾏﾝﾄﾞ送信先ﾎﾟｰﾄ番号
	BYTE	cNetAddr		;		///< 送信先ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	
	BYTE	cNodeAddr		;		///< 送信先ﾉｰﾄﾞｱﾄﾞﾚｽ	
	BYTE	cUnitAddr		;		///< 送信先ユニットＮｏ	
	BYTE	bSlaveFlag		;		///< DeviceNetｽﾚｰﾌﾞﾌﾗｸﾞ	
	BYTE 	nSlaveNodeAddr;			///< デバイスネットスレーブノードアドレス（０～６３）
	BYTE	nOldSlaveNodeAddr;		///< 前回設定したスレーブノードアドレス（－１：初期化時、０～６３）
	BYTE	bInitialFlag	;		///< 初期フラグ（0=置換処理未実行／1=置換処理実行済み）
	ADDRESS_NUM	addrStart	;		///< 前回置換したアドレス構造体

/// === トリガタブ ===
	unsigned short	nTrigger1On:1;	///<トリガ１ＯＮ時の実行マクロ有無(data1[0][])
	unsigned short	nTrigger2On:1;	///<トリガ２ＯＮ時の実行マクロ有無(data1[1][])
	unsigned short	nTrigger3On:1;	///<トリガ３ＯＮ時の実行マクロ有無(data1[2][])
	unsigned short	nTrigger4On:1;	///<トリガ４ＯＮ時の実行マクロ有無(data1[3][])
	unsigned short	nTrigger5On:1;	///<トリガ５ＯＮ時の実行マクロ有無(data1[4][])
	unsigned short	nTrigger6On:1;	///<トリガ６ＯＮ時の実行マクロ有無(data2[0][])
	unsigned short	nTrigger7On:1;	///<トリガ７ＯＮ時の実行マクロ有無(data2[1][])
	unsigned short	nTrigger8On:1;	///<トリガ８ＯＮ時の実行マクロ有無(data2[2][])
	unsigned short	nTrigger9On:1;	///<トリガ９ＯＮ時の実行マクロ有無(data2[3][])
	unsigned short	nTrigger10On:1;	///<トリガ１０ＯＮ時の実行マクロ有無(data2[4][])
	unsigned short	xxxx:6;			///< 予約(0固定)

	ADDRESS_NUM	addressTrigger1;	///<トリガ１用アドレス構造体
	ADDRESS_NUM	addressTrigger2;	///<トリガ２用アドレス構造体
	ADDRESS_NUM	addressTrigger3;	///<トリガ３用アドレス構造体
	ADDRESS_NUM	addressTrigger4;	///<トリガ４用アドレス構造体
	ADDRESS_NUM	addressTrigger5;	///<トリガ５用アドレス構造体
	ADDRESS_NUM	addressTrigger6;	///<トリガ６用アドレス構造体
	ADDRESS_NUM	addressTrigger7;	///<トリガ７用アドレス構造体
	ADDRESS_NUM	addressTrigger8;	///<トリガ８用アドレス構造体
	ADDRESS_NUM	addressTrigger9;	///<トリガ９用アドレス構造体
	ADDRESS_NUM	addressTrigger10;	///<トリガ１０用アドレス構造体

	unsigned short nCycleExecute:2;	///<[NSV6]周期実行(0:なし　1:定期実行　２:１ショット実行)
	unsigned short XXX:14;			///<[NSV6]予約
	unsigned short nSlaveSelect;	///< 0	: 過去互換ﾓｰﾄﾞ
									///< 1	: DeviceNet
									///< 2	: ｲﾝﾊﾞｰﾀ
									///< 3	: ｻｰﾎﾞﾄﾞﾗｲﾊﾞ
									///< 255: 割付なし

	long lSpareCycle[2];			///<[NSV6]予約
	long	lSpare1[3][5];			///<予約(0固定)

/// === オフセット割付タブ ===
	short	nOffsetNo;				///<割付方法(0-11) RUNでは使用しない

	IPSS_MACRO dMacro[MACRO_NUM][2];///<トリガマクロ[][0]:Text、[][1]:Object

	PANEL_COMMENT_OM Comment[MACRO_NUM];	///<トリガ毎コメント

} PANEL_DEVPARTS_OM, *PPANEL_DEVPARTS_OM;


//////////////////////////////////////////////////////////////////////////////
///  デバイスライブラリ部品構造体(BLDR)
typedef struct _PANEL_DEVPARTS_OM_BLD {
/// === 通信設定用 ===
	BYTE	cPortNo			;		///< ｺﾏﾝﾄﾞ送信先ﾎﾟｰﾄ番号
	BYTE	cNetAddr		;		///< 送信先ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	
	BYTE	cNodeAddr		;		///< 送信先ﾉｰﾄﾞｱﾄﾞﾚｽ	
	BYTE	cUnitAddr		;		///< 送信先ユニットＮｏ	
	BYTE	bSlaveFlag		;		///< DeviceNetｽﾚｰﾌﾞﾌﾗｸﾞ	
	BYTE 	nSlaveNodeAddr;			///< デバイスネットスレーブノードアドレス（０～６３）
	BYTE	nOldSlaveNodeAddr;		///< 前回設定したスレーブノードアドレス（－１：初期化時、０～６３）
	BYTE	bInitialFlag	;		///< 初期フラグ（0=置換処理未実行／1=置換処理実行済み）
	ADDRESS_NUM	addrStart	;		///< 前回置換したアドレス構造体

/// === トリガタブ ===
	unsigned short	nTrigger1On:1;	///<トリガ１ＯＮ時の実行マクロ有無(data1[0][])
	unsigned short	nTrigger2On:1;	///<トリガ２ＯＮ時の実行マクロ有無(data1[1][])
	unsigned short	nTrigger3On:1;	///<トリガ３ＯＮ時の実行マクロ有無(data1[2][])
	unsigned short	nTrigger4On:1;	///<トリガ４ＯＮ時の実行マクロ有無(data1[3][])
	unsigned short	nTrigger5On:1;	///<トリガ５ＯＮ時の実行マクロ有無(data1[4][])
	unsigned short	nTrigger6On:1;	///<トリガ６ＯＮ時の実行マクロ有無(data2[0][])
	unsigned short	nTrigger7On:1;	///<トリガ７ＯＮ時の実行マクロ有無(data2[1][])
	unsigned short	nTrigger8On:1;	///<トリガ８ＯＮ時の実行マクロ有無(data2[2][])
	unsigned short	nTrigger9On:1;	///<トリガ９ＯＮ時の実行マクロ有無(data2[3][])
	unsigned short	nTrigger10On:1;	///<トリガ１０ＯＮ時の実行マクロ有無(data2[4][])
	unsigned short	xxxx:6;			///< 予約(0固定)

	ADDRESS_NUM	addressTrigger1;	///<トリガ１用アドレス構造体
	ADDRESS_NUM	addressTrigger2;	///<トリガ２用アドレス構造体
	ADDRESS_NUM	addressTrigger3;	///<トリガ３用アドレス構造体
	ADDRESS_NUM	addressTrigger4;	///<トリガ４用アドレス構造体
	ADDRESS_NUM	addressTrigger5;	///<トリガ５用アドレス構造体
	ADDRESS_NUM	addressTrigger6;	///<トリガ６用アドレス構造体
	ADDRESS_NUM	addressTrigger7;	///<トリガ７用アドレス構造体
	ADDRESS_NUM	addressTrigger8;	///<トリガ８用アドレス構造体
	ADDRESS_NUM	addressTrigger9;	///<トリガ９用アドレス構造体
	ADDRESS_NUM	addressTrigger10;	///<トリガ１０用アドレス構造体

	unsigned short nCycleExecute:2;	///<[NSV6]周期実行(0:なし　1:定期実行　２:１ショット実行)
	unsigned short XXX:14;			///<[NSV6]予約
	unsigned short nSlaveSelect;	///< 0	: 過去互換ﾓｰﾄﾞ
									///< 1	: DeviceNet
									///< 2	: ｲﾝﾊﾞｰﾀ
									///< 3	: ｻｰﾎﾞﾄﾞﾗｲﾊﾞ
									///< 255: 割付なし

	long lSpareCycle[2];			///<[NSV6]予約
	long	lSpare1[3][5];			///<予約(0固定)

/// === オフセット割付タブ ===
	short	nOffsetNo;				///<割付方法(0-11) RUNでは使用しない

	IPSS_MACRO dMacro[MACRO_NUM][2];///<トリガマクロ[][0]:Text、[][1]:Object

	PANEL_COMMENT_OM	Comment[10];///<トリガ毎コメント

// ビルダ保持用コメント領域
	TCHAR szComment1[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ１のコメント
	TCHAR szComment2[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ２のコメント
	TCHAR szComment3[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ３のコメント
	TCHAR szComment4[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ４のコメント
	TCHAR szComment5[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ５のコメント
	TCHAR szComment6[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ６のコメント
	TCHAR szComment7[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ７のコメント
	TCHAR szComment8[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ８のコメント
	TCHAR szComment9[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ９のコメント
	TCHAR szComment10[(MAX_COMMENT_64 + 1) * CHAR_SIZE];	// トリガ１０のコメント

} PANEL_DEVPARTS_OM_BLD, *PPANEL_DEVPARTS_OM_BLD;


//////////////////////////////////////////////////////////////////////////////
//  デバイスライブラリ部品構造体(RUN)
typedef struct _PANEL_DEVPARTS_OM_RUN {
												// === 一般タブ ===
/// === 通信設定用（RUN未使用） ===
	BYTE	cPortNo			;		///< ｺﾏﾝﾄﾞ送信先ﾎﾟｰﾄ番号
	BYTE	cNetAddr		;		///< 送信先ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	
	BYTE	cNodeAddr		;		///< 送信先ﾉｰﾄﾞｱﾄﾞﾚｽ	
	BYTE	cUnitAddr		;		///< 送信先ユニットＮｏ	
	BYTE	bSlaveFlag		;		///< DeviceNetｽﾚｰﾌﾞﾌﾗｸﾞ	
	BYTE 	nSlaveNodeAddr;			///< デバイスネットスレーブノードアドレス（０～６３）
	BYTE	nOldSlaveNodeAddr;		///< 前回設定したスレーブノードアドレス（－１：初期化時、０～６３）
	BYTE	bInitialFlag	;		///< 初期フラグ（0=置換処理未実行／1=置換処理実行済み）
	ADDRESS_NUM	addrStart	;		///< 前回置換したアドレス構造体

/// === トリガタブ ===
	/// Bit ：0 1 2 3 4 5 6 7 8  9  A B C D E F
	/// ﾄﾘｶﾞ：1 2 3 4 5 6 7 8 9 10  - - - - - - 
	unsigned short	nTriggerOn;	///<トリガビットがマクロ有無を示す(dMacro[0][])

	ADDRESS_NUM	addressTrigger[MACRO_NUM];	///<トリガn用アドレス構造体(nTriggerOnﾋﾞｯﾄ1で設定あり）

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nCycleExecute:2;	///<[NSV6]周期実行(0:なし　1:定期実行　２:１ショット実行)
	unsigned short XXX:14;			///<[NSV6]予約
#else /* SH系 (上位から)*/
	unsigned short XXX:14;			///<[NSV6]予約
	unsigned short nCycleExecute:2;	///<[NSV6]周期実行(0:なし　1:定期実行　２:１ショット実行)
#endif /* CPU_BIGEND */
	unsigned short nSpareCycle;		///<[NSV6]予約
	long lSpareCycle[2];			///<[NSV6]予約
	ADDRESS_NUM	addrSpare[5];		///<予約(0固定)

/// === オフセット割付タブ ===
	short	nOffsetNo;				///<割付方法(0-11) RUNでは使用しない

/// === マクロ設定情報（10個） ===
	IPSS_MACRO dMacro[MACRO_NUM][2];///<トリガマクロ[][0]:Text、[][1]:Object

/// === コメント情報（最大10個） ===
	PANEL_COMMENT_OM Comment[MACRO_NUM];///<トリガ毎コメント


	// === 以下RUN用情報 ======================================================
    NUM_NUM_RUN numrTrigger[MACRO_NUM];		///<  制御：トリガnマクロ動作用 （nTrigger1On=1時監視）
	unsigned short nOneShotExecute:1;		///<[NSV6](0:未実行 1:実行済み)
    unsigned short bReDraw		: 1;        ///<[NSV7]再描画フラグ(0:描画未実施 1:再描画実施)
	unsigned short XXXXX:14;				///<[NSV6]予約


} PANEL_DEVPARTS_OM_RUN, *PPANEL_DEVPARTS_OM_RUN;


// =========================  RUN  ↓====================================== //

/////////////////////////////////////////////////////////////////////////
//	ラン用関数宣言
long DEV_PartsInfoSet( LPVOID pHandle, FILE *fp );
long DEV_PartsDataInit( LPVOID pHandle );
long DEV_PartsDataQuit( LPVOID pHandle );
long DEV_PartsDeviceInit( LPVOID pHandle );
long DEV_PartsLocalInit( LPVOID pHandle );
long DEV_PartsDataGet( LPVOID pHandle );
long DEV_PartsMacroCheck( LPVOID pHandle,int *OneShotReset  );
long DEV_PartsMacroExec( LPVOID pHandle );


/*****************************************************************************/
/* Endian変換用構造体定義 													*/
/*****************************************************************************/
typedef struct _PANEL_DEVPARTS_OM_END {
	BYTE	cPortNo			;		///< ｺﾏﾝﾄﾞ送信先ﾎﾟｰﾄ番号
	BYTE	cNetAddr		;		///< 送信先ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	
	BYTE	cNodeAddr		;		///< 送信先ﾉｰﾄﾞｱﾄﾞﾚｽ	
	BYTE	cUnitAddr		;		///< 送信先ユニットＮｏ	
	BYTE	bSlaveFlag		;		///< DeviceNetｽﾚｰﾌﾞﾌﾗｸﾞ	
	BYTE	cDevNode		;		///< DeviceNetｽﾚｰﾌﾞﾉｰﾄﾞｱﾄﾞﾚｽ
	BYTE	nOldSlaveNodeAddr;		///< 前回設定したスレーブノードアドレス（－１：初期化時、０～６３）
	BYTE	bInitialFlag	;		///< 初期フラグ（0=置換処理未実行／1=置換処理実行済み）
	ADDRESS_NUM	addrStart	;		///< 前回置換したアドレス構造体

	short	nBitFld1;				///<トリガ１-10ＯＮ時の実行マクロ有無

	ADDRESS_NUM	addressTrigger[MACRO_NUM];	///<トリガ用アドレス構造体

	short	nBitFld2;				///<[NSV6]周期実行
	short   nSpareCycle;			///<[NSV6]予約(0固定)
	long	lSpareCycle[2];			///<[NSV6]予約(0固定)
	ADDRESS_NUM	addrSpare[5];		///<予約(0固定)

	short	nOffsetNo;				///<割付方法(0-11) RUNでは使用しない

	IPSS_MACRO	dMacro[MACRO_NUM][2];		///<トリガ１マクロ[][0]:Text、[][1]:Object

	PANEL_COMMENT_OM Comment[MACRO_NUM];	///<トリガ毎コメント

} PANEL_DEVPARTS_OM_END, *PPANEL_DEVPARTS_OM_END;

// =========================  RUN  ↑====================================== //

#pragma pack()
