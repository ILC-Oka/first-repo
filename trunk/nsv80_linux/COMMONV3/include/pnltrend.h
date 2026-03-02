/// 	Include file for INTAPANEL trend data functions
/**
 * @file PnlTrend.h
 *	ﾃﾞｰﾀﾛｸﾞ関数用INCLUDEファイル
*/
#ifndef __PNLTREND_H__
#define __PNLTREND_H__


#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

//////////////////////////////////////////////////////////////////////////////////////////////
/// 定数定義
#define PANEL_DLOG_RUN_DATA_NAME 	"PANEL_DLOG_RUN"	// ﾃﾞｰﾀﾛｸﾞ専用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
#define PANEL_DLOG_RUN_VERSION_6	0x600				// NSV6対応ﾊﾞｰｼﾞｮﾝ
#define PANEL_NEX_TS_ERROR_DATA_NAME 	"PANEL_NEX_TS_ERROR"
//Ver4 データログ点数拡張 2002.12.09 >>
#define DLOG_GROUP_MAX			100				// データロググループ最大数(Ver4以降のデータの編集中)
#define DLOG_GROUP_MAX_V3		32				// データロググループ最大数(Ver3以前のデータの編集中)
#define DLOG_ALL_POINTS_MAX		160000			// 最大全ロギング点数(Ver4以降のデータの編集中)
#define DLOG_ALL_POINTS_MAX_V3	51200			// 最大全ロギング点数(Ver3以降のデータの編集中)
//Ver4 データログ点数拡張 2002.12.09 <<
#define DLOG_ALL_POINTS_MAX_NS5	140000			// 最大全ロギング点数(NS5のデータ編集中)
#define DLOG_GROUP_NAME_LEN		32				// データロググループ名長
#define DLOG_ADDRESS_MAX		16				// グループ当たりの最大登録数
#define DLOG_ALLWAYS_POINTS_MAX	50016			// データロググループ常時ログ最大点数 (NS Ver6より5000→50000)

#define DLOG_POINTS_MAX			32767			// データログの１ｸﾞﾙｰﾌﾟ当たりの最大点数
#define DLOG_POINTS_DEFAULT		100				// データログの１ｸﾞﾙｰﾌﾟ当たりのデフォルト点数

#define DLOG_START_MARK			253				// Data log ﾀｲﾐﾝｸﾞ入力開始マーク
#define DLOG_END_MARK			254				// Data log ﾀｲﾐﾝｸﾞ入力停止マーク
#define DLOG_STOP_MARK			255				// Data log 停止マーク
#define DLOG_TYPE_SHORT			3               //  short型
#define DLOG_TYPE_WORD			4               //  WORD(unsigned short)型
#define DLOG_TYPE_LONG			5               //  long型
#define DLOG_TYPE_ULONG			6               //  unsigned long型
#define DLOG_TYPE_FLOAT			7               //  float型 (2WORD)
#define DLOG_TYPE_DOUBLE		8               //  double型(4WORD)
#define DLOG_TYPE_TIME_D		11              //  日時型
#define DLOG_TYPE_TIME_T		12              //  時間型

#define DLOG_ACTIVE_END			0				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 0:停止/終了要求
#define DLOG_ACTIVE_INIT		1				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 1:初期化中
#define DLOG_ACTIVE_MONITOR		2				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 2:ﾓﾆﾀ中(無処理)
#define DLOG_ACTIVE_PROC		3				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 3:ﾃﾞｰﾀ更新中
#define DLOG_ACTIVE_ACCESS		4				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 4:ﾃﾞｰﾀ参照中(本体ﾗﾝ操作中)
#define DLOG_ACTIVE_DELETE_MON	5				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 5:モニタ一時停止中(モニタ登録削除)
#define DLOG_ACTIVE_REENT_MON	6				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 6:モニタ一時停止解除(モニタ再登録)
#define DLOG_ACTIVE_WAIT_RUN	7				///< ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 7:RUNの初期化待ち
#define DLOG_ACTIVE_STOP_MON	8
											// CSVデータ形式
#define DLOG_CSV_NORMAL			0				//   通常（周期orイベント）
#define DLOG_CSV_OFFSET			1				//   タイミング入力
#define DLOG_ICON_NUM			8				//Ver5 アイコン数

#define CSV_MODE_TIME			1				// 時間を表示（単独表示）
#define CSV_MODE_NOTIME			2				// 時間を非表示	（単独表示）
#define	CSV_MODE_SYNC			3				// 時間はログデータで表示（重ね表示）

#ifdef _LINUX
#define MAX_TREND_NO_V5			99				/* 最大番号=99	2001.09.14 */
#define MAX_TREND_NO			999				/* 最大番号=999	2004.02.04 */
#endif

#define CSV_NO_REQ				0				// CSV出力要求なし
#define CSV_WRITE_REQ			1				// CSV出力要求あり
#define CSV_COMPLETE			2				// CSV出力完了
#define CSV_NO_WRITE			3				// CSV出力禁止

#define CSV_PERIODICAL_SAVE_LCOUNT	3000		// 秒単位定期保存時点数
#define CSV_PERIODICAL_SAVE_COUNT	1000		// 0.5秒単位定期保存時点数

/* 2004/5/7アイコンのユーザ編集*/
#define ICON_DLOG_STOP		0
#define ICON_DLOG_START		1
#define ICON_DLOG_DEL		2
#define ICON_DLOG_PAUSE		3
#define ICON_DLOG_SAVE		4
#define ICON_DLOG_LOAD		5
#define ICON_DLOG_STON		6
#define ICON_DLOG_STOFF		7
/* 2004/5/7アイコンのユーザ編集*/

/* CSV読出し時の追い番桁数 */
#define SZ_TREND_NO			3					/* 保存ファイルの桁数 */
#define SZ_STDDATA_NO		1					/* 標準ファイルの桁数 */
#define MAX_STDDATA_NO		10					/* 標準ファイル最大数 */

#define MAX_INDIRECT_INTERVAL 9999				/// NSV620 最大ｻﾝﾌﾟﾘﾝｸﾞ周期

#define	TRENDPROC_INITIAL_TIMEOUT		30000		/* TrendProcとRUNが待ち合わせする場合のタイムアウト時間 */
#define	TRENDPROC_INITIAL_WAIT_INTERVAL	500		/* TrendProcとRUNが待ち合わせする場合のループインターバル時間 */
#define TRENDPROC_INITIAL_TIMEOUT_COUNT TRENDPROC_INITIAL_TIMEOUT/TRENDPROC_INITIAL_WAIT_INTERVAL

//////////////////////////////////////////////////////////////////////////////////////////////
// NSV626B 日阪向けSPUプロトタイプ版
typedef struct _PANEL_DLOG_SPU_DATA {
	WORD	nRecordSize;				///< ﾚｺｰﾄﾞｻｲｽﾞ
	WORD	nRecordCount;				///< ﾚｺｰﾄﾞ数
	WORD	nFirstRecordMemory;			///< 先頭ﾚｺｰﾄﾞのﾒﾓﾘｵﾌｾｯﾄ
	WORD	nFirstRecordOffset;			///< 先頭ﾚｺｰﾄﾞｵﾌｾｯﾄ
	WORD	nFinalRecordOffset;			///< 最終ﾚｺｰﾄﾞｵﾌｾｯﾄ
	WORD	nOverWrite;					///< ｵｰﾊﾞﾗｲﾄｶｳﾝﾀ(0-0xFFFF)
	WORD	*pData;						///< 収集ﾃﾞｰﾀのﾎﾟｲﾝﾀ(nRecordSize*nRecordCount分)
} PANEL_DLOG_SPU_DATA,*PPANEL_DLOG_SPU_DATA;

//////////////////////////////////////////////////////////////////////////////////////////////
///< データログアドレス設定用構造体定義
///< NS-Dのデータログ設定で保存されるデータ構造
#pragma pack(2)
typedef struct _PANEL_DLOG_SET {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nIndirectMax : 1;			///< 最大値間接指定
	unsigned short nIndirectMin : 1;			///< 最小値間接指定
	unsigned short nDataFormat:6;				///< Data形式
	unsigned short xxx : 8;						///< システム予約（０固定）
#else /* SH系 (上位から)*/
	unsigned short xxx : 8;						///< システム予約（０固定）
	unsigned short nDataFormat:6;				///< Data形式
	unsigned short nIndirectMin : 1;			///< 最小値間接指定
	unsigned short nIndirectMax : 1;			///< 最大値間接指定
#endif /* CPU_BIGEND */
	ADDRESS_NUM addressLog;						///< データログアドレス
	ADDRESS_NUM addressMax;						///< 最大値関値指定
	ADDRESS_NUM addressMin;						///< 最大値関値指定
} PANEL_DLOG_SET,*PPANEL_DLOG_SET;

///<	データロググループ毎設定用構造体定義
///< NS-Dのデータログ設定で保存されるデータ構造
typedef struct _PANEL_DLOG_ITEM {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nType : 1;					///< 0: 周期毎、1: イベント毎
	unsigned short nSave : 2;					///< 0: バックグラウンド、1: 画面表示中のみ
	unsigned short nNum : 5;					///< 設定個数(0-16)
	unsigned short nClear : 1;					///< 画面切換時にクリアする 1:Y  0:N
	unsigned short nTimingInput : 1;			// タイミング入力中　0:タイミングなし　1:アドレスがON中ロギングする(NSV6)
	unsigned short nLogMarkClear : 1;			// ログ点数に達したときにクリアし保存する 1:Y  0:N(NSV6)
	unsigned short nTimingInputClear : 1;		// タイミング入力時にクリアする 1:Y  0:N(NSV6)
	unsigned short nNoRing : 1;					// リングしない1:Y  0:N(NSV6)
	unsigned short nIndirectInterval : 1;		//< [NSV620]ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定する(1:Y 0:N)
	unsigned short nUnit : 1;						// システム予約(０固定）
	unsigned short nStopLogGraphOpt : 1;
#else /* SH系 (上位から)*/
	unsigned short nStopLogGraphOpt : 1;
	unsigned short nUnit : 1;						// システム予約(０固定）
	unsigned short nIndirectInterval : 1;		//< [NSV620]ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定する(1:Y 0:N)
	unsigned short nNoRing : 1;					// リングしない1:Y  0:N(NSV6)
	unsigned short nTimingInputClear : 1;		// タイミング入力時にクリアする 1:Y  0:N(NSV6)
	unsigned short nLogMarkClear : 1;			// ログ点数に達したときにクリアし保存する 1:Y  0:N(NSV6)
	unsigned short nTimingInput : 1;			// タイミング入力中　0:タイミングなし　1:アドレスがON中ロギングする(NSV6)
	unsigned short nClear : 1;					///< 画面切換時にクリアする 1:Y  0:N
	unsigned short nNum : 5;					///< 設定個数(0-16)
	unsigned short nSave : 2;					///< 0: バックグラウンド、1: 画面表示中のみ
	unsigned short nType : 1;					///< 0: 周期毎、1: イベント毎
#endif /* CPU_BIGEND */
	long lInterval;								///< サンプリング周期(秒）
	long lDispCnt;								///< 表示点数
	ADDRESS_NUM addressTrigger;					///< [NSV620]nIndirectInterval=0:ｲﾍﾞﾝﾄ毎ｱﾄﾞﾚｽ
												///< [NSV620]nIndirectInterval=1:ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定ｱﾄﾞﾚｽ
#ifndef _UNICODE
	TCHAR szTitle[(DLOG_GROUP_NAME_LEN+1)*2];
#else
	TCHAR szTitle[DLOG_GROUP_NAME_LEN+1];		///< グループ名
#endif
	PANEL_DLOG_SET data[DLOG_ADDRESS_MAX];		///< 設定データ
	ADDRESS_NUM addressTiming;					///< タイミング入力アドレス
	long lMonCnt;								///< モニタ点数
	short nFileNameSize;						///< CSV保存ファイル名のサイズ
#ifdef _LINUX
	WCHAR pFileName[12];							///< CSV保存ファイル名のポインタ				//Linux Porting: to store Trend filename
#else
	WCHAR *pFileName;							///< CSV保存ファイル名のポインタ
#endif
} PANEL_DLOG_ITEM, *PPANEL_DLOG_ITEM;

typedef struct _PANEL_DLOG_ITEM_V5 {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nType : 1;					///< 0: 周期毎、1: イベント毎
	unsigned short nSave : 2;					///< 0: バックグラウンド、1: 画面表示中のみ
	unsigned short nNum : 5;					///< 設定個数(0-16)
	unsigned short nClear : 1;					///< 画面切換時にクリアする 1:Y  0:N
	unsigned short xxx : 7;						///< システム予約(０固定）
#else /* SH系 (上位から)*/
	unsigned short xxx : 7;						///< システム予約(０固定）
	unsigned short nClear : 1;					///< 画面切換時にクリアする 1:Y  0:N
	unsigned short nNum : 5;					///< 設定個数(0-16)
	unsigned short nSave : 2;					///< 0: バックグラウンド、1: 画面表示中のみ
	unsigned short nType : 1;					///< 0: 周期毎、1: イベント毎
#endif /* CPU_BIGEND */
	long lInterval;								///< サンプリング周期(秒）
	long lDispCnt;								///< 表示点数
	ADDRESS_NUM addressTrigger;					///< イベントアドレス
#ifndef _UNICODE
	TCHAR szTitle[(DLOG_GROUP_NAME_LEN+1)*2];
#else
	TCHAR szTitle[DLOG_GROUP_NAME_LEN+1];		///< グループ名
#endif
	PANEL_DLOG_SET data[DLOG_ADDRESS_MAX];		///< 設定データ
} PANEL_DLOG_ITEM_V5, *PPANEL_DLOG_ITEM_V5;

typedef struct _PANEL_DLOG {
#ifdef _LINUX
	WORD wVersion;								///< バージョン
	long lItemNum;								///< 登録グループ数(0-99)
	long lLogAttr[(DLOG_ALLWAYS_POINTS_MAX/32)];///<[NSV6] ﾛｸﾞﾃﾞｰﾀ属性(80000点分)
	short nAllCsvNo;							///<[NSV6] 全体CSV出力用追い番(1-999)
	short nGroupCsvNo[DLOG_GROUP_MAX];			///<[NSV6] ｸﾞﾙｰﾌﾟ毎CSV出力用追い番(1-999)
#else /*OS9000*/
	WORD wVersion;								// バージョン
	long lItemNum;								// 登録グループ数(0-99)
#endif /*OS9000*/
} PANEL_DLOG, *PPANEL_DLOG;


///	ラン専用データログ設定用構造体定義
/// NS-Dのデータログ設定情報からラン専用に作成されるデータログ用データ構造
typedef struct _PANEL_DLOG_ITEM_RUN {
	long lHead;									///< もっとも新しいTrendの位置 (<0 : データ無し)
	short nCsvNo;								///< [NSV6]次回CSVファイルの追い番(-1:新規/0-999:追記)
	long lCsvHead;								///< [NSV6]次回CSV出力時開始位置(0-50000)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nFirst:1;					///< 0:既に登録済み
	unsigned short nLastEvent:1;				///< 前回のイベントデータ
	unsigned short nRinged:1;					///< 1:data は折り返している
	unsigned short nEntry:1;					///< 1:nSaveが1,2のData log parts有り
	unsigned short nChanged:1;					///< 1:data changed
	unsigned short nPartsAck:1;					///< 1:Trend 部品が変化を受け取った
	unsigned short nStop:1;						///< 1:Stop
	unsigned short nAccess:1;					///< 1:ﾃﾞｰﾀｱｸｾｽ中(NSV6で追加)
	unsigned short nLastTiming:1;				///< 1:ﾀｲﾐﾝｸﾞ入力開始中(NSV6で追加)
	unsigned short nCsvOut:2;					///< 1:CSV保存中(NSV6で追加)/2:保存後STARTﾏｰｸ追加
	unsigned short nCsvLock:1;					///< 1:CSV出力禁止(NSV6で追加)
	unsigned short nCsvAdd:1;					///< 1:CSV追加(NSV6で追加)
	unsigned short nDevAdr:1;					///< 1:表示中ﾛｸﾞのﾃﾞﾊﾞｲｽ登録が必要
	unsigned short nWinId:2;					///< 0-3:表示中ﾛｸﾞ表示WINID(NSV620で追加)
	unsigned short nCsvNoWrite:1;				///< [NSV6]CSVファイル未書き込みフラグ		(1:未書き込み発生　0:未書き込みなし)	2004-06-03
	unsigned short nForceCsvWrite:2;			///< [NSV6]CSVファイル強制書き込みフラグ	(1/2:強制書き込み実施　0:無処理)			2004-06-02
	unsigned short nCsvRinged:1;				///< [NSV6]CSVファイルリングフラグ			(1:未書き込み状態でリングした　0:リングしてない)	2004-06-03
	unsigned short nCsvErrCnt:6;				///< [NSV6]CSVﾌｧｲﾙ書き込みｴﾗｰ回数			(0-50)
	unsigned short yyy:6;						///< 予約
#else /* SH系 (上位から)*/
	unsigned short yyy:6;						///< 予約
	unsigned short nCsvErrCnt:6;				///< [NSV6]CSVﾌｧｲﾙ書き込みｴﾗｰ回数			(0-50)
	unsigned short nCsvRinged:1;				///< [NSV6]CSVファイルリングフラグ			(1:未書き込み状態でリングした　0:リングしてない)	2004-06-03
	unsigned short nForceCsvWrite:2;			///< [NSV6]CSVファイル強制書き込みフラグ	(1/2:強制書き込み実施　0:無処理)			2004-06-02
	unsigned short nCsvNoWrite:1;				///< [NSV6]CSVファイル未書き込みフラグ		(1:未書き込み発生　0:未書き込みなし)	2004-06-03
	unsigned short nWinId:2;					///< 0-3:表示中ﾛｸﾞ表示WINID(NSV620で追加)
	unsigned short nDevAdr:1;					///< 1:表示中ﾛｸﾞのﾃﾞﾊﾞｲｽ登録が必要
	unsigned short nCsvAdd:1;					///< 1:CSV追加(NSV6で追加)
	unsigned short nCsvLock:1;					///< 1:CSV出力禁止(NSV6で追加)
	unsigned short nCsvOut:2;					///< 1:CSV保存中(NSV6で追加)/2:保存後STARTﾏｰｸ追加
	unsigned short nLastTiming:1;				///< 1:ﾀｲﾐﾝｸﾞ入力開始中(NSV6で追加)
	unsigned short nAccess:1;					///< 1:ﾃﾞｰﾀｱｸｾｽ中(NSV6で追加)
	unsigned short nStop:1;						///< 1:Stop
	unsigned short nPartsAck:1;					///< 1:Trend 部品が変化を受け取った
	unsigned short nChanged:1;					///< 1:data changed
	unsigned short nEntry:1;					///< 1:nSaveが1,2のData log parts有り
	unsigned short nRinged:1;					///< 1:data は折り返している
	unsigned short nLastEvent:1;				///< 前回のイベントデータ
	unsigned short nFirst:1;					///< 0:既に登録済み
#endif /* CPU_BIGEND */
	WORD		wInterval;						///< [NSV620]ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定値保持用
	NUM_NUM_RUN numrTrigger;					///< イベントデータ
	NUM_NUM_RUN numrLog[DLOG_ADDRESS_MAX];		///< ログデータ
	NUM_NUM_RUN numrMax[DLOG_ADDRESS_MAX];		///< 最大値間接指定データ
	NUM_NUM_RUN numrMin[DLOG_ADDRESS_MAX];		///< 最大値間接指定データ
	NUM_NUM_RUN numrTiming;						///< タイミング入力アドレス(NSV6:追加)
	NUM_NUM *numrLogData;						///< Trend data
	//===============================================================
	//[NSV3 Porting]:: data log IPC shared memory data access changes
	//===============================================================
	UINT offsetNumrLogData;						//[NSV3 Porting]
	UINT offsetfTime;							//[NSV3 Porting]
	UINT offsetwTick;							//[NSV3 Porting]
#ifdef FILETIME_VERSION
	FILETIME *fTime;							///< time stamp
#else
	time_t	 *fTime;							///< time stamp
	WORD	 *wTick;							///< NSV6:time tick用追加(0.5秒単位設定時使用する)
#endif
} PANEL_DLOG_ITEM_RUN, *PPANEL_DLOG_ITEM_RUN;

/* 2004/5/7アイコンのユーザ編集*/
typedef struct _TREND_ICON_INFO {
	WORD wIconStatus;							//アイコンユーザ編集フラグ
	WCHAR szIconFileName[DLOG_ICON_NUM][12+1];				//アイコンファイル名
}TREND_ICON_INFO,*PTREND_ICON_INFO;
/* 2004/5/7アイコンのユーザ編集*/

/// 2004.01.30 NSV6:この構造体を共有ﾒﾓﾘ化する
typedef struct _PANEL_DLOG_RUN {
	PANEL_DLOG head;							///< trend data header
	PPANEL_DLOG_ITEM	pItem;					///< trend data item pointer
	PPANEL_DLOG_ITEM_RUN pItemR;				///< trend data pointer
	//===============================================================
	//[NSV3 Porting]::  offset for IPC access datalog
	//===============================================================
	UINT	offSetItem;							///[NSV3 Porting] a__
	UINT offSetItemR;							///[NSV3 Porting] a__
#ifndef _LINUX									///< NSV6
	ADDRESS_NUM addressSaveCtrl;				///< NS使用せず
	NUM_NUM_RUN numrSaveCtrl;					///< NS使用せず
#endif
	TREND_ICON_INFO IconInfo;					//アイコン情報
	BOOL		bSpuFlag;						///< [NSV626B] SPUﾌﾗｸﾞ
	long 		lSpuHead;						///< [NSV626B] SPUﾃﾞｰﾀ格納用Trendの先頭位置
	int			nSpuInterval;					///< [NSV626B] SPU収集周期(ﾐﾘ秒)
	PANEL_DLOG_SPU_DATA stSpuData;				///< [NSV626B] SPU情報
} PANEL_DLOG_RUN,*PPANEL_DLOG_RUN;

typedef struct _PANEL_DLOG_SUB_HEAD {
	long lSize;									// nGroupのLog data byte size(本header sizeは含まない)
	short nGroup;								// Group no.
	short nAddressCnt;							// 1Log当たりのAddress点数
	long lLogCnt;								// Log 点数
} PANEL_DLOG_SUB_HEAD,*PPANEL_DLOG_SUB_HEAD;

/* ＣＳＶ読み出しデータ保存領域 */
typedef struct _DLOG_CSV {
	long	lLogCnt;							///< ログデータ数
	char	*pcType;							///< ログデータ種別
	void	*pData[DLOG_ADDRESS_MAX];			///< ログデータ
	time_t	*pSaveTime;							///< ロギング時刻
	short	*pSaveTick;							///< ロギング時刻のTick
	short	nDataRead;							///< CSVデータ読み込み状態
	short	nFileLoadConfirm;					///< 読出し確認有無(0:無、1:有)
} DLOG_CSV,*PDLOG_CSV;

#ifdef _LINUX	// 00.9.29 K.Konomi SRAM save用に追加
typedef struct _PANEL_DLOG_SUB_HEAD4L {
	long lSize;									// nGroupのLog data byte size(本header sizeは含まない)
	short nGroup;								// Group no.
	short nAddressCnt;							// 1Log当たりのAddress点数
	long lDispCnt;								// Log データ最大数
	long lLogCnt;								// Log データ点数
	long lHead;									// 最新データの位置
	short nCsvNo;								// [NSV6]次回CSVファイルの追い番(-1:新規/0-999:追記)
	long lCsvHead;								// [NSV6]次回CSV出力時開始位置(0-50000)
} PANEL_DLOG_SUB_HEAD4L,*PPANEL_DLOG_SUB_HEAD4L;

#endif

#pragma pack()

//////////////////////////////////////////////////////////////////////////////////////////////
#ifdef _LINUX
#define MAKE_TREND_PATH_SH4W  TEXT("/at0")			//	Data log書込ファイルフルパス生成用
// NSV3 Porting: USB support
#define MAKE_TREND_PATH_USB	  TEXT("/uat0")
#ifdef _LINUX
#define MAKE_TREND_PATH_FNAME "datalog.cfg"		//	Data log設定ファイルフルパス生成用					//Linuc Porting: to match the file name in CXDdata
#else
#define MAKE_TREND_PATH_FNAME "DataLog.cfg"		//	Data log設定ファイルフルパス生成用
#endif
#define TREND_FDIR	TEXT("log")
#define TREND_FDIR_V6		TEXT("log/Trend")					//[NSV3 Porting]
#define MAKE_TRENDLOG_PATH_FNAME TEXT("%s/%s/Trend.log")		//	Trendログファイル生成用(All)
#define MAKE_TRENDCSV_PATH_FNAME TEXT("%s/%s/Trend.csv")		//	Trendログファイル生成用(All)
#define MAKE_TRENDCSV_PATH_FNAME2 TEXT("%s/%s/%s.ldt")		//	Trendログファイル生成用(All)
#define MAKE_TRENDLOGN_PATH_FNAME TEXT("%s/%s/Trend%d.log")	//	Trendログファイル生成用(Group別)
#define MAKE_TRENDCSVN_PATH_FNAME_V5 TEXT("%s/%s/Trend%02d.csv")	//	全体用(Ver6より前)
#define MAKE_TRENDCSVN_PATH_FNAME TEXT("%s/%s/Trend%03d.csv")		//	全体用
#define MAKE_TRENDCSVGN_PATH_FNAME TEXT("%s/%s/Trnd%02d%02d.csv")	//	Group別(Ver6より前)
#define MAKE_TRENDCSVGN_PATH_FUSER TEXT("%s/%s/%s/%s%03d.csv")			//	Group別名前指定
#define MAKE_TRENDSTD_PATH_FNAME TEXT("%s/%s/%s/StdData%d.csv")		//	標準ﾌｧｲﾙ名
// [NSV820]日圧向け個別対応
#define MAKE_TREND_PATH_V820 "/h0"					// Datalog書込ファイルフルパス生成用
#define TREND_FDIR_V820		"DTLGR"					// Datalog書込ファイルフルパス生成
#define MAKE_TRENDCSVN_PATH_FNAME_V820 "%s/%s/Trdlg%04d%02d%02d_%02d.csv" // 全パス
#else /*LINUX*/
#define MAKE_TREND_PATH_FNAME TEXT("%s\\DataLog.cfg")		//	Data log設定ファイルフルパス生成用 
#define TREND_FDIR	TEXT("Log")
#define MAKE_TRENDLOG_PATH_FNAME TEXT("%s\\%s\\Trend.log")		//	Trendログファイル生成用(All)
#define MAKE_TRENDCSV_PATH_FNAME TEXT("%s\\%s\\Trend.csv")		//	Trendログファイル生成用(All)
#define MAKE_TRENDCSV_PATH_FNAME2 TEXT("%s\\%s\\%s.ldt")		//	Trendログファイル生成用(All)
#define MAKE_TRENDLOGN_PATH_FNAME TEXT("%s\\%s\\Trend%d.log")	//	Trendログファイル生成用(Group別)
#define MAKE_TRENDCSVN_PATH_FNAME TEXT("%s\\%s\\Trend%d.csv")	//	Trendログファイル生成用(Group別)
#define MAKE_TRENDSTD_PATH_FNAME TEXT("%s\\%s\\%s\\StdData%d.csv")	//	標準ﾌｧｲﾙ名
#endif /*_LINUX*/
#define MAKE_TRENDSTD_FNAME TEXT("STDDATA")		//	Data log設定ファイルフルパス生成用
#define PANEL_SYSCB_SAVE_CSVFILE	28		//	システムCBのオフセット

// NS-D Ver3 ユーザ要望 >>
#define TREND_FNAME     TEXT("DataLog.cfg")		//	Data log設定ファイル名
#define TREND_FNAME_TMP TEXT("DataLog.tmp")		//	Data log設定のテンポラリファイル名
// NS-D Ver3 ユーザ要望 <<

//////////////////////////////////////////////////////////////////////////////////////////////
//	関数定義 NS Ver6.00用に追加						 					 	*/
PPANEL_DLOG_RUN DMLinkData2DataLog( void *pHandle, FILE *file,int *nRetCode, int nMode );
void TrendUnLinkData2DataLog( PPANEL_DLOG_RUN pDlog );
long TrendMemoryCapacity(void *pHandle,int nGroup, PPANEL_DLOG_RUN pData);
long TrendMemoryLogCount(void *pHandle,int nGroup, PPANEL_DLOG_RUN pData);
int TrendMemorySave(void *pHandle,int nGroup,long lRecord,int bHeaderSave,PPANEL_DLOG_RUN pData);
int TrendMemoryClear(void *pHandle,int nGroup,PPANEL_DLOG_RUN pData);
int TrendMemoryLoad(void *pHandle,PPANEL_DLOG_RUN pData);
long TrendMemoryPosLoad(void *pHandle,PPANEL_DLOG pHead, int nGroup, long lTop, long lHead,int nType,
						time_t *pfTime, WORD *pwTick, NUM_NUM *numrLogData );
int TrendMemorySubHeadLoad(void *pHandle, int nGroup, PPANEL_DLOG_RUN pData, PANEL_DLOG_SUB_HEAD4L *psHead);

//////////////////////////////////////////////////////////////////////////////////////////////
//	関数定義 [NSV626B] SPU対応用に追加						 					 	*/
int TrendSPUBatchReading( void *pHandle, 
						PPANEL_DLOG_RUN pData, 
						PPANEL_DLOG_ITEM pItem, 
						PPANEL_DLOG_ITEM_RUN pItemR );

#endif //__PNLTREND_H__
