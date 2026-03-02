//
//	PnlAlarm.h
//		Include file for INTAPANEL alarm functions
//
#ifndef __PNLALARM__
#define __PNLALARM__

#define ALARM_VERSION_5		0x500	// 2003.04.13 add NS-D Version 5
#define ALARM_VERSION_660	0x660	// 2005.07.14 add NS-D Version 7 by cuidong
#define ALARM_VERSION_700	0x700	// 2005.07.14 add NS-D Version 7 by cuidong
#define ALARM_VERSION_710	0x710	/*[NSV710]2007.12.19 日本電産キョーリ対応*/

//2004-02-17	アラーム5000点テスト
#define MAX_ALARM_ITEM_V4		500
#define MAX_ALARM_ITEM_V5		3000
#define MAX_ALARM_ITEM		5000	// [NSv6]3000→5000点に拡張

// NS Ver62004/5/11アイコンのユーザ編集
#define ICON_ALM_NEW		0
#define ICON_ALM_OLD		1
#define ICON_ALM_HIGHP		2
#define ICON_ALM_LOWP		3
#define ICON_ALM_HIGHT		4
#define ICON_ALM_LOWT		5
#define ICON_ALM_DEL		6
#define ICON_ALM_CONF		7
#define ICON_ALM_ACONF		8
#define ICON_ALM_ADEL		9
#define ICON_ALM_TYPE		10
// NS Ver62004/5/11アイコンのユーザ編集

///[NSV620] アラームメッセージ文字数拡張
//#define ALARM_LEN			80	//	アラーム文字列長(Ver6.2以降)
//#define ALARM_LEN_V6		63	//	アラーム文字列長(Ver6.2より前)

#pragma pack(2)

// Alarm file 構造
typedef struct _PANEL_ALARM_ITEM {
	ADDRESS_NUM adrressAlarm;	//アラームアドレス
	WORD wPriority;				//優先順位0～9999
	WORD wPage;					//ページ切換えページ
	WORD wColor;				//アラーム文字色
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nAutoChg:1;	//自動ページ切換
	unsigned short nAutoDel:1;	//自動削除
// VER3 -->
	unsigned short nSave:1;		//履歴保存
	unsigned short nClass:3;	//表示種別(0:重 1:中 2:軽 3:ｲﾍﾞﾝﾄ)
	unsigned short nGroup:10;	//ｸﾞﾙｰﾌﾟ(0-999)
// VER3 <--
#else /* SH系 (上位から)*/
	unsigned short nGroup:10;	//ｸﾞﾙｰﾌﾟ(0-999)
	unsigned short nClass:3;	//表示種別(0:重 1:中 2:軽 3:ｲﾍﾞﾝﾄ)
	unsigned short nSave:1;		//履歴保存
	unsigned short nAutoDel:1;	//自動削除
	unsigned short nAutoChg:1;	//自動ページ切換
#endif /* CPU_BIGEND */
#ifdef UNICODE
	_TCHAR szAlarm[16][64];		//アラーム文字列
#else
	_TCHAR szAlarm[16][64*2];	//アラーム文字列
#endif
} PANEL_ALARM_ITEM,*PPANEL_ALARM_ITEM;

// 2003-04-03	Start	H.Ishii
// アラーム改善対応(NS-D)
typedef struct _PANEL_ALARM_ITEM_V5 {
	ADDRESS_NUM adrressAlarm;	//アラームアドレス
	WORD wPriority;				//優先順位0～9999
	WORD wPage;					//ページ切換えページ
	WORD wColor;				//アラーム文字色
	unsigned short nAutoChg:1;	//自動ページ切換
	unsigned short nAutoDel:1;	//自動削除
	unsigned short nSave:1;		//履歴保存
	unsigned short nClass:3;	//表示種別(0:重 1:中 2:軽 3:ｲﾍﾞﾝﾄ)
	unsigned short nGroup:10;	//ｸﾞﾙｰﾌﾟ(0-999)
#ifdef UNICODE
	_TCHAR szAlarm[16][64];		//アラーム文字列
#else
	_TCHAR szAlarm[16][64*2];	//アラーム文字列
#endif
	short nMode;				// 接点モード
	WORD wCancelColor;			// アラーム解除時文字色
	short nStringCnt[16];		// アラーム文字列の銘板別サイズ(単位：バイト)
} PANEL_ALARM_ITEM_V5, *PPANEL_ALARM_ITEM_V5;

// NS-D/RUN共通
#if defined(_PNLCOMM_INC)
typedef struct _PANEL_ALARM_V5 {
	WORD wVersion;				///< バージョン (=0x500)
	int lItemNum;				///< 登録点数(0-500)
	int lang;					///< 言語数 1～16
	PANEL_FONT pFont[16];		///< 言語数分確保
	long lIndex[MAX_ALARM_ITEM];///< インデックス
} PANEL_ALARM_V5,*PPANEL_ALARM_V5;
#else
typedef struct _PANEL_ALARM_V5 {
	WORD wVersion;				///< バージョン (=0x500)
	int lItemNum;				///< 登録点数(0-500)
	int lang;					///< 言語数 1～16
	IPSS_FONT pFont[16];		///< 言語数分確保
	long lIndex[MAX_ALARM_ITEM];///< インデックス
} PANEL_ALARM_V5,*PPANEL_ALARM_V5;
#endif
// 2003-04-03	End

#if defined(_PNLCOMM_INC)
typedef struct _PANEL_ALARM {
	WORD wVersion;				//バージョン
	int lItemNum;				//登録点数(0-5000)
	int lang;					//言語数 1～16
	PANEL_FONT pFont[16];		//言語数分確保
} PANEL_ALARM,*PPANEL_ALARM;
#else
typedef struct _PANEL_ALARM {
	WORD wVersion;				//バージョン
	int lItemNum;				//登録点数(0-5000)
	int lang;					//言語数 1～16
	IPSS_FONT pFont[16];		//言語数分確保
} PANEL_ALARM,*PPANEL_ALARM;
#endif

#define ALARM_VERSION	0x300	// Version3

#define MAX_ALARM_GROUP	100		// アラームグループ数	1000->100
#define ALARM_GROUP_NAMELEN	32	// アラームグループ名称の長さ
#define MAX_ALARM_SAVE	1000	// アラーム履歴保存数最大個数

#define MAX_ALARM_CLASS	4		// 0:重 1:中 2:軽 3:イベント
#define MAX_ALARM_FSIZE	5000	// ファイルにとっておくアラームの最大個数
// APT20CB-054 不具合対応 最大個数が足りない 2002.04.05 mod by S.Nakata
#define MAX_ALARMSIZE	1024	// メモリ上にとっておくアラームの最大個数
#define EVENT_CLASS_NO	3		// Event class no.

#define ALARM_DATA_RINGED	1		// Alarm dataがリングしているか
#define EVENT_DATA_RINGED	0x100	// event dataがリングしているか
#define ALARM_RING			2		// Alarm ring設定がされているか
#define ALARMS_CHANGED		4		// Alarm summary dataが変化したか
#define ALARMS_PARTS_GET	8		// Alarm summary dataを部品が受け取ったか
#define ALARMH_CHANGED		0x10	// Alarm history dataが変化したか
#define ALARMH_PARTS_GET	0x20	// Alarm hisotry dataを部品が受け取ったか
#define EVENTH_CHANGED		0x40	// event history dataが変化したか
#define EVENTH_PARTS_GET	0x80	// event hisotry dataを部品が受け取ったか
/* todo 2. [APT16-018]MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
#define ALARMS_CHANGED_DELAY		0x200	// Alarm summary dataが変化したか(Delay対策)
#define ALARMH_CHANGED_DELAY		0x400	// Alarm history dataが変化したか(Delay対策)
#define EVENTH_CHANGED_DELAY		0x800	// event history dataが変化したか(Delay対策)

// Alarm 保管データ構造体
typedef struct _PANEL_ALARM_DATA {
	WORD wID;							// 何番目のアラームか
#ifdef FILETIME_VERSTION
	FILETIME fTimeOn;					// 発生時刻			(8bytes)
	FILETIME fTimeOff;					// 解除時刻			(8bytes)
	FILETIME fTimeConfirm;				// 確認時刻			(8bytes)
#else
	time_t fTimeOn;						// 発生時刻			(4bytes)
	time_t fTimeOff;					// 解除時刻			(4bytes)
	time_t fTimeConfirm;				// 確認時刻			(4bytes)
#endif
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nOnOff:1;			// ON or OFF
	unsigned short nConfirmed:1;		// 確認有り無し
	unsigned short nDeleted:1;			// 削除されたかどうか
	unsigned short nDelItem:1;			// 表示中アラームが削除された場合ON
	// todo 1.	2016.12.08 APT16-007 アラーム履歴の頻度順表示で削除後発生回数がリセットされない。
	unsigned short nDelSelect:1;		// 作業用削除対象フラグ
	unsigned short xxx:11;				// 予備
#else /* SH系 (上位から)*/
	// todo 1.	2016.12.08 APT16-007 アラーム履歴の頻度順表示で削除後発生回数がリセットされない。
	unsigned short xxx:11;				// 予備
	unsigned short nDelSelect:1;		// 作業用削除対象フラグ
	unsigned short nDelItem:1;			// 表示中アラームが削除された場合ON
	unsigned short nDeleted:1;			// 削除されたかどうか
	unsigned short nConfirmed:1;		// 確認有り無し
	unsigned short nOnOff:1;			// ON or OFF
#endif /* CPU_BIGEND */
	unsigned long ulOnCnt;				// ON 回数
	NUM_NUM dOpt[3];					// 付属情報値(設定されていなければfileには保存しない)
} PANEL_ALARM_DATA,*PPANEL_ALARM_DATA;

// Alarm RUN用データ
typedef struct _PANEL_ALARM_ITEM_RUN {
	ADDRESS_NUM addressAlarm;	// アラームアドレス
	WORD wPriority;				//優先順位0～9999
	WORD wPage;					//ページ切換えページ
	WORD wColor;				//アラーム文字色
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nAutoChg:1;	//自動ページ切換
	unsigned short nAutoDel:1;	//自動削除
// VER3 -->
	unsigned short nSave:1;		// 履歴保存
	unsigned short nClass:3;	// 表示種別(0:重 1:中 2:軽 3:ｲﾍﾞﾝﾄ)
	unsigned short nGroup:10;	// ｸﾞﾙｰﾌﾟ(0-999)
	unsigned short nFirst:1;	// データロード時にON
	unsigned short nLast:1;		// 前回のON/OFF
	unsigned short nConfirmed:1;// 確認有り無し
	unsigned short nDeleted:1;	// 削除されたかどうか
	unsigned short nClear:1;	// [NSV8002]ｸﾘｱﾌﾗｸﾞ（$W40=4でのｸﾘｱ時=1)
	unsigned short xxx:12;		// 予約
#else /* SH系 (上位から)*/
	unsigned short nGroup:10;	// ｸﾞﾙｰﾌﾟ(0-999)
	unsigned short nClass:3;	// 表示種別(0:重 1:中 2:軽 3:ｲﾍﾞﾝﾄ)
	unsigned short nSave:1;		// 履歴保存
	unsigned short nAutoDel:1;	//自動削除
	unsigned short nAutoChg:1;	//自動ページ切換
	unsigned short nClear:1;	// [NSV8002]ｸﾘｱﾌﾗｸﾞ（$W40=4でのｸﾘｱ時=1)
	unsigned short xxx:12;		// 予約
	unsigned short nDeleted:1;	// 削除されたかどうか
	unsigned short nConfirmed:1;// 確認有り無し
	unsigned short nLast:1;		// 前回のON/OFF
	unsigned short nFirst:1;	// データロード時にON
#endif /* CPU_BIGEND */
	unsigned long ulOnCnt;		// ON 回数
#ifdef FILETIME_VERSTION
	FILETIME fTimeOn;			// ON時刻			(8bytes)
	FILETIME fTimeOff;			// OFF時刻			(8bytes)
	FILETIME fTimeConfirm;		// 確認時刻			(8bytes)
#else
	time_t fTimeOn;				// 発生時刻			(4bytes)
	time_t fTimeOff;			// 解除時刻			(4bytes)
	time_t fTimeConfirm;		// 確認時刻			(4bytes)
#endif
// VER3 <--
	NUM_NUM_RUN numrAlarm;		// アラームデータ
	NUM_NUM dOpt[3];			// 付属情報値
} PANEL_ALARM_ITEM_RUN,*PPANEL_ALARM_ITEM_RUN;

// 2003-04-11	add by S.Nakata (S)
// アラーム改善対応
typedef struct _PANEL_ALARM_ITEM_FILE_V5 {
	ADDRESS_NUM adrressAlarm;	//アラームアドレス
	WORD wPriority;				//優先順位0～9999
	WORD wPage;					//ページ切換えページ
	WORD wColor;				//アラーム文字色
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nAutoChg:1;	//自動ページ切換
	unsigned short nAutoDel:1;	//自動削除
	unsigned short nSave:1;		//履歴保存
	unsigned short nClass:3;	//表示種別(0:重 1:中 2:軽 3:ｲﾍﾞﾝﾄ)
	unsigned short nGroup:10;	//ｸﾞﾙｰﾌﾟ(0-999)
#else /* SH系 (上位から)*/
	unsigned short nGroup:10;	//ｸﾞﾙｰﾌﾟ(0-999)
	unsigned short nClass:3;	//表示種別(0:重 1:中 2:軽 3:ｲﾍﾞﾝﾄ)
	unsigned short nSave:1;		//履歴保存
	unsigned short nAutoDel:1;	//自動削除
	unsigned short nAutoChg:1;	//自動ページ切換
#endif /* CPU_BIGEND */
	short nMode;				///< 接点モード(0:A接/1:B接)
	WORD wCancelColor;			///< アラーム解除時文字色
	short nStringCnt[16];		///< アラーム文字列の銘板別サイズ(単位：バイト)
} PANEL_ALARM_ITEM_FILE_V5, *PPANEL_ALARM_ITEM_FILE_V5;

typedef struct _PANEL_ALARM_ITEM_RUN_V5 {
	short nMode;				///< 接点モード(0:A接/1:B接)
	WORD wCancelColor;			///< アラーム解除時文字色
	short nStringCnt[16];		///< アラーム文字列の銘板別サイズ(単位：バイト)
} PANEL_ALARM_ITEM_RUN_V5, *PPANEL_ALARM_ITEM_RUN_V5;
// NS Ver5 	2003.04.14 add (E)

// 2005.07.13	add by CUIDONG (S)
typedef struct _PANEL_ALARM_ITEM_RUN_V660 {
	WORD nDocDisp;		//ドキュメント表示設定の有無
	WORD nDocNo;		//ドキュメント番号
} PANEL_ALARM_ITEM_RUN_V660, *PPANEL_ALARM_ITEM_RUN_V660;

// 2005.07.13	add by CUIDONG (S)
typedef struct _PANEL_ALARM_ITEM_RUN_V700 {
/*[NSV710]2007.12.19 日本電産キョーリ対応*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nAutoContents:1;	// 発生時コンテンツIDを切り換える
	unsigned short	nTxtTable:1;		//[NSV710]文字列テーブル参照フラグ
	unsigned short	nSetTxtTable:1;		//[NSV710]文字列番号指定フラグ
	unsigned short	xxx:13;				// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:13;				// 予約
	unsigned short	nSetTxtTable:1;		//[NSV710]文字列番号指定フラグ
	unsigned short	nTxtTable:1;		//[NSV710]文字列テーブル参照フラグ
	unsigned short	nAutoContents:1;	// 発生時コンテンツIDを切り換える
#endif /* CPU_BIGEND */
	WORD			wContents;			// 切換コンテンツ番号
} PANEL_ALARM_ITEM_RUN_V700, *PPANEL_ALARM_ITEM_RUN_V700;

/*[NSV710]2007.12.20 日本電産キョーリ対応*/
typedef struct _PANEL_ALARM_ITEM_RUN_V710 {
	WORD			wTxtIndex;			//[NSV710]表示文字列番号
	WORD			wDummy;				//[NSV710]WORDのみだと不正ｱｸｾｽとなるためﾀﾞﾐｰを入れる
} PANEL_ALARM_ITEM_RUN_V710, *PPANEL_ALARM_ITEM_RUN_V710;
/*[NSV710]2007.12.20 日本電産キョーリ対応*/
/************************************************************/
/*ﾌｧｲﾙのV710追加項目は1WORDだが、ﾒﾓﾘ上は2WORDとするため注意	*/
/************************************************************/
typedef struct _PANEL_ALARM_ITEM_FILE_V710 {
	WORD			wTxtIndex;			//[NSV710]表示文字列番号
} PANEL_ALARM_ITEM_FILE_V710, *PPANEL_ALARM_ITEM_FILE_V710;

// NS Ver62004/5/11アイコンのユーザ編集
typedef struct ALM_ICON_INFO {
	WORD wIconStatus;								///アイコンユーザ編集フラグ
	WCHAR szIconFileName[11][12+1];		///アイコンイメージファイル名
} ALM_ICON_INFO, *PALM_ICON_INFO;

typedef struct _PANEL_ALARM_RUN {
	WORD wVersion;					// バージョン
	int lItemNum;					// 登録点数(0-5000)
	int lang;						// 言語数 1～16
	PANEL_FONT pFont[16];			// 言語数分確保
	long lIndex[MAX_ALARM_ITEM];		///< アラーム/イベント設定データインデックス（バージョン=0x0500以降追加された設定)
	PPANEL_ALARM_ITEM_RUN 	pItem;		///< アラーム/イベント設定データ
	PPANEL_ALARM_ITEM_RUN_V5 pItemV5;	///< アラーム/イベント設定データ（バージョン=0x0500以降追加された設定項目)
	PPANEL_ALARM_ITEM_RUN_V660 pItemV660;	///< アラーム/イベント設定データ（バージョン=0x0660以降追加された設定項目)add by CUIDONG
	PPANEL_ALARM_ITEM_RUN_V700 pItemV700;	///< アラーム/イベント設定データ（バージョン=0x0700以降追加された設定項目)
	/*[NSV710]2007.12.20 日本電産キョーリ対応*/
	PPANEL_ALARM_ITEM_RUN_V710 pItemV710;	///< アラーム/イベント設定データ（バージョン=0x0710以降追加された設定項目)
	short nHeadAlarm[2];			// もっとも新しいアラームの位置 (<0 : データ無し) [0]:Alarm [1]:Event
	short nMaxAlarm[2];				// 最大何個までアラーム履歴をメモリ上にとってあるか(Parameterによる)
	short nAlarmCnt[2];				// アラーム発生件数
	WORD wFlag;						// B0: 0=データは折り返してない 1=折り返している
									// B1: 0=リング無 1:リング有り
									// B2: 0=変化無 1:変化有り
	ADDRESS_NUM addrOpt[3];			// 付属情報
	NUM_NUM_RUN numrOpt[3];			// 付属情報
	PPANEL_ALARM_DATA pData[2];		// アラーム履歴データ [0]:Alarm [1]:Event
	ADDRESS_NUM addressSaveCtrl;
	NUM_NUM_RUN numrSaveCtrl;
	PALM_ICON_INFO pIconInfo;			//	アイコンユーザ編集イメージファイル情報
//==============================================================================
//NSV3 porting : changes made for alaram monitor registration method planio 453
//==============================================================================
#ifdef _LINUX
	int offset_pItem;
#endif/* _LINUX */
} PANEL_ALARM_RUN,*PPANEL_ALARM_RUN;

typedef struct _PANEL_ALARM_PARAMETER {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nPageChangeType:1;		// ページ切り換え方式 0:レベル監視 1:エッジ監視
	unsigned short nFileSave:1;				// MAX_SIZE毎にセーブする
	unsigned short nReserved:14;			// 予約
#else /* SH系 (上位から)*/
	unsigned short nReserved:14;			// 予約
	unsigned short nFileSave:1;				// MAX_SIZE毎にセーブする
	unsigned short nPageChangeType:1;		// ページ切り換え方式 0:レベル監視 1:エッジ監視
#endif /* CPU_BIGEND */
} PANEL_ALARM_PARAMETER;

typedef struct _PANEL_ALARM_LOGHEADER {
	long wVersion;					// バージョン
	long lSize[2];					// 格納データ数/もっとも新しいアラームの位置
	long lOneRecordSize;			// 1 recordのバイト数
	long wFlag;						// B0: 0=データは折り返してない 1=折り返している
	WORD dummy[6];
} PANEL_ALARM_LOGHEADER,*PPANEL_ALARM_LOGHEADER;

/**********************************************************
     Alarm.log,Event.logファイル構造
	+------------------------+
	|PANEL_ALARM_LOGHEADER   |
	| (32bytes)              |
	+------------------------+
	| PANEL_ALARM_DATA		 |
	|(lSize * lOneRecordSize)|
	+------------------------+
************************************************************/

/*[NSV710]2007.12.27 日本電産キョーリ対応 AlarmDataR.cppから移動*/
typedef struct _PANEL_ALARM_LOAD {
	u_int32						uAlarmSize;		/* アラーム情報サイズ */
	u_int32						uItemSize;		/* アイテム情報のサイズ */
	u_int32						uItemV5Size;	/* アイテム情報(V5追加情報)サイズ */
	u_int32						uItemV660Size;	/* アイテム情報(V660追加情報)サイズ */
	u_int32						uItemV700Size;	/* アイテム情報(V700追加情報)サイズ */
	u_int32						uItemV710Size;	/* アイテム情報(V710追加情報)サイズ */
	u_int32						uDataSize[2];	/* データサイズ(0:alarm, 1:event) */
	u_int32						uIconSize;		/* アイコン情報サイズ */
	PPANEL_ALARM_RUN			pAlarm;			/* アラーム情報 */
	PPANEL_ALARM_ITEM_RUN		pItem;			/* アイテム情報 */
	PPANEL_ALARM_ITEM_RUN_V5 	pItemV5;		/* アイテム情報(V5追加情報) */
	PPANEL_ALARM_ITEM_RUN_V660 	pItemV660;		/* アイテム情報(V660追加情報) */
	PPANEL_ALARM_ITEM_RUN_V700 	pItemV700;		/* アイテム情報(V700追加情報) */
	PPANEL_ALARM_ITEM_RUN_V710 	pItemV710;		/* アイテム情報(V710追加情報) */
	PALM_ICON_INFO				pIconInfo;		/* アイコン情報 */
} PANEL_ALARM_LOAD, *PPANEL_ALARM_LOAD;

#pragma pack()
#ifdef _LINUX						// NSV3 Porting: USB support
#define MAKE_ALARM_PATH_SH4W_USB  TEXT("/uat0")
#endif
#define MAKE_ALARM_PATH_SH4W   TEXT("/at0")		/* CF Path 1 */
#define MAKE_ALARM_PATH_SH4W_FR1   TEXT("/fr1")		/* NS本体 */

#define SAVE_ALL_ALARM_FUNC	1000	/* SRAM($L)に全alarmレコードを保存するように要求 */
#define SAVE_ALL_EVENT_FUNC	1001	/* SRAM($L)に全eventレコードを保存するように要求 */
#define SAVE_ALL_ALARM_INFO	1002	/* SRAM($L)に全alarmレコードとHeadを保存するように要求 */
#define SAVE_ALL_EVENT_INFO	1003	/* SRAM($L)に全eventレコードとHeadを保存するように要求 */

//===============================================================
//[NSV3 Porting]:: Fine name changes
//===============================================================
#ifdef _LINUX
#define MAKE_ALARM_PATH_FNAME "pnlalarm.alm"	//	アラームファイルフルパス生成用			//[NSV3 Porting]: to match the filename in CXDdata
#else
#define MAKE_ALARM_PATH_FNAME "PnlAlarm.alm"	//	アラームファイルフルパス生成用
#endif
#ifdef _LINUX
#define ALARM_FDIR	TEXT("log")								//[NSV3 Porting]: to match directory name
#else
#define ALARM_FDIR	TEXT("Log")
#endif
#define MAKE_ALOG_PATH_FNAME TEXT("%s/%s/Alarm.log")		//	アラームログファイル生成用
#define MAKE_ALOGCSV_PATH_FNAME TEXT("%s/%s/Alarm.csv")	//	アラームログファイル生成用
#define MAKE_ALOGCSV_PATH_FNAME2 TEXT("%s/%s/%s.adt")			//	アラームログファイル生成用
#define MAKE_ELOG_PATH_FNAME TEXT("%s/%s/Event.log")		//	イベントログファイル生成用
#define MAKE_ELOGCSV_PATH_FNAME TEXT("%s/%s/Event.csv")	//	イベントログファイル生成用
#define PANEL_SYSCB_ALARM_PAGE 12			//	システムCBのオフセット
#define PANEL_SYSCB_SAVE_CSVFILE  28	    //	システムCBのオフセット
#define PANEL_SYSCW_ALARM_ON   22			//	システムCWのオフセット
#define PANEL_SYSCW_ALARM_OFF  23			//	システムCWのオフセット
#define PANEL_SYSCW_ALARM_ID   24			//	システムCWのオフセット

/*	00/04/28 OMRON専用 (S) naka */
#define PANEL_SYSCW_ALARM_CNT   7			//	システムCWのオフセット
/* 00/04/28 comment out (E) naka */
#define ALARM_LEN 63						//	アラーム文字列長

#define ALARM_ICON_NUM		11				//Ver5 アイコン数

//////////////////////////////////////////////////////////////////////////
/* [NSV820] 2008.11.17 日圧向けＤＴ１００置き換え対応専用定義 			*/
#define CF_ROOT 			"/h0"							// CFルートフォルダ
#define CF_DIR_FOR_ALARM 	"/h0/DTLGR/"					// CFに出力するフォルダ名
#define ALARM_FILE_NAME 	"Almlst%04d%02d%02d_%02d.csv"	// 履歴データ名のフォーマット形式定義
#define ALARM_NL_FILE_NAME 	"Almanl%04d%02d%02d_%02d.csv"	// 解析データ名のフォーマット形式定義
#define MAX_TIME_SPAN 		86400							// 累積データは、最大24時間分（秒）
#endif
