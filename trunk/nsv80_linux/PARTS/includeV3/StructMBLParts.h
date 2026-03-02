// ==========================================================================
// @(h) StructMBLParts.h 

// @(s)
// マルチボタンランプ部品用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

// macro
#define MBL_MEM_FREE( p ) if( p ){ free( p ); p = NULL;}
#define MBL_IS_ADDRESS( type )	( type > TYPE_DOUBLE )

// 正常終了の場合
#define MBL_MULTIFUNC_RESULT( type, action, data )		( type << 24 | action << 16 | data )
// エラー発生の場合
#define MBL_MULTIFUNC_ERROR( type, action, error_code )	MBL_MULTIFUNC_RESULT( type, action, error_code ) | ( 1 << 31 )

// 結果からゲット
//エラー発生確認
#define MBL_MULTIFUNC_ISERROR( result )					result & ( 1 << 31 )
// 正常終了確認
#define MBL_MULTIFUNC_ISSUCCESS( result )				!( MBL_MULTIFUNC_ISERROR( result ) )
// 機能種別取得
#define MBL_MULTIFUNC_GETFUNC( result )					( WORD )( result >> 24 & 0x00ff )
// 動作種別取得
#define MBL_MULTIFUNC_GETACTION( result )				( WORD )( result >> 16 & 0x00ff )
// 固有値取得
#define MBL_MUTLIFUNC_GETDATA( result )					( WORD )( result & 0x0000ffff )
//エラーコード取得
#define MBL_MULTIFUNC_GETERROR( result )				MBL_MUTLIFUNC_GETDATA( result )

// define 
typedef DWORD MBLDATA;
typedef DWORD MBLRESULT;


#define MBL_LAMP_COLORS				15
#define MAX_CAPFILE_NAME			32			// キャプチャーファイル名
#define MAX_POPUP_MENU				32			// ポップアップ項目最大数
#define PANEL_MAXLANGUAGE_NUM		16			// MAX板数

#define	MY_VERSION_MULTIFUNCTION	000					
#define NAM_DEFFILE					_T("MBLParts.Def")

#define ACT_RECT	100									// 矩形
#define ACT_OVAL	101									// 円・楕円
#define ACT_LINE	102									// 直線
#define ACT_ARC		103									// 円弧
#define ACT_POLY	104									// 多角形
#define ACT_PIE		105									// 扇形
#define ACT_LINES	106									// 連続直線
#define ACT_ALLOW	107									// 矢印 [NSV620] 2004.10.21

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

enum PANEL_FUNCTION{
	PANEL_FUNCTION_MACRO = 0,									// 0:マクロ機能
	PANEL_FUNCTION_BITSET,										// 1:ビットセット機能
	PANEL_FUNCTION_WORDSET,										// 2:ワードセット機能
	PANEL_FUNCTION_SCREEN,										// 3:画面切り換え機能
	PANEL_FUNCTION_HARDCOPY,									// 4:ハードコピー（NS未使用）
	PANEL_FUNCTION_EXIT,										// 5:終了(NS未使用)
	PANEL_FUNCTION_KEYBTN,										// 6:キーボタン
	PANEL_FUNCTION_POPUPCTRL,									// 7:ポップアップ画面制御
	PANEL_FUNCTION_NONE,										// 8.無処理
	PANEL_FUNCTION_STRINGSET,									// 9:文字列セット
	PANEL_FUNCTION_RESCTRL,										// 10:リソース制御
	PANEL_FUNCTION_ALARMCTRL,									// 11:アラーム／イベント制御
	PANEL_FUNCTION_DATALOG,										// 12:データログ制御
	PANEL_FUNCTION_BUZZER,										// 13:ブザー停止
	PANEL_FUNCTION_VIDEOCTRL,									// 14:Video制御
	PANEL_FUNCTION_DBLKCTRL,									// 15:データブロック制御
	PANEL_FUNCTION_LOGOUT,										// 16:ログアウト
	PANEL_FUNCTION_PASSWORD,									// 17:パスワード機能
	PANEL_FUNCTION_CONFIRM,										// 18:確認ダイアログ機能
	PANEL_FUNCTION_SYSTEMMENU,									// 19:システムメニュー表示機能
	PANEL_FUNCTION_SCROLL,										// 20:スクロール機能
	PANEL_FUNCTION_OPELOGCLEAR,									// 21:操作ログクリア        [NSV720] 2008.2.13
	PANEL_FUNCTION_OPELOGSAVE,									// 22:操作ログ保存          [NSV720] 2008.2.13
	PANEL_FUNCTION_SYS_OPELOG1,									// 23:操作ログ画面（発生順）[NSV720] 2008.1.29
	PANEL_FUNCTION_SYS_OPELOG2,									// 24:操作ログ画面（頻度順）[NSV720] 2008.1.29
	PANE_FUNCTION_SYS_TS,										// 25:NEXトラブルシュータ[NSV850]

	PANEL_FUNCTION_NUM,
};

enum MBL_COMMAND_ID{
	MBL_COMMAND_SETACTION = 0,
	MBL_COMMAND_GETACTION,
};

enum MULTIFUNC_CATEGORY{
	MULTIFUNC_CATEGORY_VALUECHANGE = 0,
	MULTIFUNC_CATEGORY_TOUCHON,
	MULTIFUNC_CATEGORY_TOUCHOFF,
};

enum TOUCH_TYPE {
	TOUCH_TYPE_NONE = 0,										//  0:使用しない
	TOUCH_TYPE_ONE_PUSH,										//  1:1度押し
	TOUCH_TYPE_TWO_PUSH											//  2:2度押し
};

enum VALUECHANGE_TYPE {
	VALUECHANGE_TYPE_BIT_ADDRESS = 0,							//  1:ビットアドレス
	VALUECHANGE_TYPE_WORD_ADDRESS								//  2:ワードアドレス
};

enum VALUECHANGE_WORDACTION_TYPE {
	BEHAVIOR_TYPE_EQUAL = 0,									//  0:値と一致する時に実行[=]
	BEHAVIOR_TYPE_NOTEQUAL,										//  1:値と異なる時に実行[!=]
	BEHAVIOR_TYPE_GREATER,										//  2:値より大きい時に実行する[<]
	BEHAVIOR_TYPE_GREATEREQUAL,									//  3:値以上の時に実行する[<=]
	BEHAVIOR_TYPE_LESS,											//  4:値より小さい時に実行[>]
	BEHAVIOR_TYPE_LESSEQUAL,									//  5:値以下の時に実行する[>=]
	BEHAVIOR_TYPE_CHANGE										//  6:値が変化した時に実行
};

enum VALUECHANGE_BITACTION_TYPE {
	BITACTION_TYPE_ONOFF = 0,									//  0:ON時/OFF時に実行
	BITACTION_TYPE_ON,											//  1:ON時に実行
	BITACTION_TYPE_OFF											//  2:OFF時に実行
};

enum CHANGE_CAPTION_WAY {
	CHANGE_CAPTION_WAY_NONE = 0,								//  0:切換無し
	CHANGE_CAPTION_WAY_TOUCH,									//  1:タッチON/OFFに連動
	CHANGE_CAPTION_WAY_BIT,										//  2:ビットアドレスのON/OFFに連動
	CHANGE_CAPTION_WAY_WORD,									//  3:ワードアドレスの値に連動
	CHANGE_CAPTION_WAY_CAPTIONFILE,								//  4:ファイル参照
	CHANGE_CAPTION_WAY_TOUCH_AND_BIT,							//  5:タッチON/OFF/アドレスに連動
};

enum DISP_TYPE{
	DISP_TYPE_SIMPLE = 0,										//  0:単色表示
	DISP_TYPE_TOUCH,											//  1:ボタン押下で点灯／消灯
	DISP_TYPE_BITADDRESS,										//  2:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯
	DISP_TYPE_BITADDRESS_TOUCHON,								//  3:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯、タッチON時にON色で表示
	DISP_TYPE_BITADDRESS_COMBAINE,								//  4:通信アドレス１，２（ビットアドレス）の組合せで色選択
	DISP_TYPE_WORDADDRESS_SAME,									//  5:ワードセットの書込アドレス（ワードアドレス）の設定値で一致／不一致
	DISP_TYPE_WORDADDRESS_VALUE,								//  6:通信アドレス（ワードアドレス）の設定値で色設定
	DISP_TYPE_BITADDRESS_DIVISION1,								//  7:上段は通信アドレス1、下段は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
	DISP_TYPE_BITADDRESS_DIVISION2,								//  8:全体は通信アドレス1、○内は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
};

/*** 数値の仕様 ***/
enum MBL_FORMAT_ID{
	MBL_FORMAT_INT = 0,											//  0:INT
	MBL_FORMAT_UINT,											//  1:UINT
	MBL_FORMAT_DINT,											//  2:DINT
	MBL_FORMAT_UDINT,											//  3:UDINT
	MBL_FORMAT_REAL,											//  4:FLOAT
	MBL_BCD_1WORD,												//  5:BCD符号無し1ワード
	MBL_BCD_2WORD,												//  6:BCD符号無し2ワード
	MBL_BCD_F_1WORD,											//  7:BCD符号上位F付き1ワード
	MBL_BCD_F_2WORD,											//  8:BCD符号上位F付き2ワード
	MBL_BCD_MSB_1WORD,											//  9:BCD符号上位1ビット付き1ワード
	MBL_BCD_MSB_2WORD,											//  10:BCD符号上位1ビット付き2ワード
	MBL_FORMAT_SINT,											//  11:符号付き1バイトワード */
	MBL_FORMAT_USINT,											//  12:符号なし1バイトワード */
	MBL_FORMAT_LINT,											//  13:符号付き8バイトワード */
	MBL_FORMAT_ULINT,											//  14:符号なし8バイトワード */
	MBL_FORMAT_LREAL											//  15:符号付き8バイト実数 */
};

// 2007.06.19 2度押しﾌﾘｯｶ中ｽﾃｰﾀｽ定義
enum MBL_TOUCH_AGAIN_FLICKER_STATE {
	MBL_TOUCH_AGAIN_FLICKER_NORMAL = 0,
	MBL_TOUCH_AGAIN_FLICKER_XOR,
	MBL_TOUCH_AGAIN_FLICKER_REP
};

#define MBL_TOUCH_AGAIN_FLICKER_RELAY	2					/// 2度押しﾌrｯｶ間隔：0.2秒周期


#define MBL_USE_ADDRESS1( wDispType )	( wDispType == DISP_TYPE_BITADDRESS				|| \
										  wDispType == DISP_TYPE_BITADDRESS_TOUCHON		|| \
										  wDispType == DISP_TYPE_BITADDRESS_COMBAINE	|| \
										  wDispType == DISP_TYPE_WORDADDRESS_SAME		|| \
										  wDispType == DISP_TYPE_WORDADDRESS_VALUE		|| \
										  wDispType == DISP_TYPE_BITADDRESS_DIVISION1	|| \
										  wDispType == DISP_TYPE_BITADDRESS_DIVISION2	)

#define MBL_USE_ADDRESS2( wDispType )	( wDispType == DISP_TYPE_BITADDRESS_COMBAINE	|| \
										  wDispType == DISP_TYPE_BITADDRESS_DIVISION1	|| \
										  wDispType == DISP_TYPE_BITADDRESS_DIVISION2	)

#define MBL_IS_BCD(	wType )				( wType == MBL_BCD_1WORD		|| \
										  wType == MBL_BCD_2WORD		|| \
										  wType == MBL_BCD_F_1WORD		|| \
										  wType == MBL_BCD_F_2WORD		|| \
										  wType == MBL_BCD_MSB_1WORD	|| \
										  wType == MBL_BCD_MSB_2WORD	)

#define MBL_IS_BYTE( wType )			( wType == MBL_FORMAT_SINT		|| \
										  wType == MBL_FORMAT_USINT		)

#define MBL_IS_WORD( wType )			( wType == MBL_FORMAT_INT		|| \
										  wType == MBL_FORMAT_UINT		|| \
										  wType == MBL_FORMAT_SINT		|| \
										  wType == MBL_FORMAT_USINT		|| \
										  wType == MBL_BCD_1WORD		|| \
										  wType == MBL_BCD_F_1WORD		|| \
										  wType == MBL_BCD_MSB_1WORD	)

#define MBL_IS_2WORD( wType )			( wType == MBL_FORMAT_DINT		|| \
										  wType == MBL_FORMAT_UDINT		|| \
										  wType == MBL_FORMAT_REAL		|| \
										  wType == MBL_BCD_2WORD		|| \
										  wType == MBL_BCD_F_2WORD		|| \
										  wType == MBL_BCD_MSB_2WORD	)

#define MBL_IS_SIGN( wType )			( wType == MBL_FORMAT_INT		|| \
										  wType == MBL_FORMAT_DINT		|| \
										  wType == MBL_FORMAT_SINT		|| \
										  wType == MBL_BCD_F_1WORD		|| \
										  wType == MBL_BCD_F_2WORD		|| \
										  wType == MBL_BCD_MSB_1WORD	|| \
										  wType == MBL_BCD_MSB_2WORD	)

// func error
enum PANEL_MULTI_FUNC_ERROR{
	PANEL_ERROR_MACRO = 0,
	PANEL_ERROR_CANCEL,
	PANEL_ERROR_WRITE,
	PANEL_ERROR_READ,
	PANEL_ERROR_NOPARTS,
	PANEL_ERROR_HIGHRANGE,
	PANEL_ERROR_LOWRANGE,
	PANEL_ERROR_SCREENCHANGE,
	PANEL_ERROR_VIDEO,
	PANEL_ERROR_DATABLOCK,
	PANEL_ERROR_ALARM,
	PANEL_ERROR_DATALOG,
	PANEL_ERROR_SCROLL,
	PANEL_ERROR_BUG = 0xFF
};

// draw
enum PANEL_SHAPETYPE_ID{
	PANEL_SHAPETYPE_OVAL1 = 0,					///< 丸型一重線
	PANEL_SHAPETYPE_RECT1,						///< 矩形一重線
	PANEL_SHAPETYPE_OVAL2,						///< 丸型二重線
	PANEL_SHAPETYPE_RECT2,						///< 矩形二重線
	PANEL_SHAPETYPE_FILE,						///< 形状指定
	PANEL_SHAPETYPE_COMBINE1,					///< 矩形型二昭光(上段／下段)
	PANEL_SHAPETYPE_COMBINE2,					///< 矩形型二昭光(○／全体)
	PANEL_SHAPETYPE_POLY,						///< 多角形
	PANEL_SHAPETYPE_PIE,						///< 扇形
};

enum PANEL_DRAWBASE_ID{
	PANEL_DRAWBASE_RECT = 0,					///< 矩形型
	PANEL_DRAWBASE_OVAL,						///< 丸型
	PANEL_DRAWBASE_FILE,						///< ファイル指定
	PANEL_DRAWBASE_SHAPE,						///< 多角形，扇形
};

enum PANEL_DRAWCAPTION_ID{
	PANEL_DRAWCAPTION_RASTER = 0,				///< ラスタフォント
	PANEL_DRAWCAPTION_TRUE,						///< Windowsフォント
};

enum MBL_SAFETY_STATUS{
	MBL_SAFETY_NONE = 0,		// 通常状態
	MBL_SAFETY_ONSTART,			// ONディレイ開始状態
	MBL_SAFETY_ONEND,			// ONディレイ完了状態
	MBL_SAFETY_OFFSTART,		// OFFディレイ開始状態
	MBL_SAFETY_OFFEND,			// OFFディレイ完了状態
	MBL_SAFETY_TOUCHAGAINSTART,	// 二度押し開始状態
	MBL_SAFETY_TOUCHAGAINEND,	// 二度押し完了状態
	MBL_SAFETY_TOUCHAGAINCANCEL,// 二度押しキャンセル状態
};

/*** NS本体用経過時間保持情報用構造体 (6byte) ***/
typedef struct _MBL_TIMESTAMP{
	time_t			time;				//  開始時間
	WORD			tick;				//  開始時間(tick値)
}MBL_TIMESTAMP, *PMBL_TIMESTAMP;

/*** タッチ基本情報構造体 (14byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_TOUCH{
	WORD			wStructSize;								// 本構造体の使用バイト数
	unsigned short	nIndirect:1;								// 入力制御の間接指定有無
	unsigned short	nIndirectAction:1;							// 間接指定の動作
	unsigned short	nNoWithTouch:1;								// 同時押し禁止
	unsigned short	nLog:1;										// 操作ログ有無
	unsigned short	nTouchBeepOff:1;							// タッチスイッチ入力音の個別OFF
	unsigned short	nTouchAgain:1;								// 二度押し有無
	unsigned short	xxx:10;										// 予約
	unsigned long	ulTimeTouchAgainStart;						// 二度押し受付開始時間
	unsigned long	ulTimeTouchAgainEnd;						// 二度押し受付終了時間
}PANEL_MULTIFUNC_TOUCH, *PPANEL_MULTIFUNC_TOUCH;

/* endian */
typedef struct _PANEL_MULTIFUNC_TOUCH_END{
	WORD			wStructSize;								// 本構造体の使用バイト数
	short			nBitFld;
	unsigned long	ulTimeTouchAgainStart;						// 二度押し受付開始時間
	unsigned long	ulTimeTouchAgainEnd;						// 二度押し受付終了時間
}PANEL_MULTIFUNC_TOUCH_END, *PPANEL_MULTIFUNC_TOUCH_END;

/* run */
typedef struct _PANEL_MULTIFUNC_TOUCH_RUN{
	WORD			wStructSize;								// 本構造体の使用バイト数
#ifndef CPU_BIGEND /* Intel系 (下位から)*/ 
	unsigned short	nIndirect:1;								// 入力制御の間接指定有無
	unsigned short	nIndirectAction:1;							// 間接指定の動作
	unsigned short	nNoWithTouch:1;								// 同時押し禁止
	unsigned short	nLog:1;										// 操作ログ有無
	unsigned short	nTouchBeepOff:1;							// タッチスイッチ入力音の個別OFF
	unsigned short	nTouchAgain:1;								// 二度押し有無
	unsigned short	xxx:10;										// 予約
#else /* CPU_BIGEND */
	unsigned short	xxx:10;										// 予約
	unsigned short	nTouchAgain:1;								// 二度押し有無
	unsigned short	nTouchBeepOff:1;							// タッチスイッチ入力音の個別OFF
	unsigned short	nLog:1;										// 操作ログ有無
	unsigned short	nNoWithTouch:1;								// 同時押し禁止
	unsigned short	nIndirectAction:1;							// 間接指定の動作
	unsigned short	nIndirect:1;								// 入力制御の間接指定有無
#endif /* CPU_BIGEND */
	unsigned long	ulTimeTouchAgainStart;						// 二度押し受付開始時間
	unsigned long	ulTimeTouchAgainEnd;						// 二度押し受付終了時間	

	time_t			tmTouchAgain;				//  二度押開始時間
	WORD			wTouchAgain;				//  二度押開始時間(tick値)
}PANEL_MULTIFUNC_TOUCH_RUN, *PPANEL_MULTIFUNC_TOUCH_RUN;


/*** タッチON情報構造体 (18byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_TOUCHON{
	WORD			wStructSize;								// 本構造体の使用バイト数
	unsigned short	nOnDelay:1;									// ONディレイ有無
	unsigned short	xxx:15;										// 予約
	unsigned long	ulTimeOnDelay;								// ディレイ時間
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ
}PANEL_MULTIFUNC_TOUCHON, *PPANEL_MULTIFUNC_TOUCHON;

/* endian */
typedef struct _PANEL_MULTIFUNC_TOUCHON_END{
	WORD			wStructSize;								// 本構造体の使用バイト数
	short			nBitFld;
	unsigned long	ulTimeOnDelay;								// ディレイ時間
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ
}PANEL_MULTIFUNC_TOUCHON_END, *PPANEL_MULTIFUNC_TOUCHON_END;

/* run */
typedef struct _PANEL_MULTIFUNC_TOUCHON_RUN{
	WORD			wStructSize;								// 本構造体の使用バイト数
#ifndef CPU_BIGEND /* Intel系 (下位から)*/ 
	unsigned short	nOnDelay:1;									// ONディレイ有無
	unsigned short	xxx:15;										// 予約
#else /* CPU_BIGEND */
	unsigned short	xxx:15;										// 予約
	unsigned short	nOnDelay:1;									// ONディレイ有無
#endif
	unsigned long	ulTimeOnDelay;								// ディレイ時間
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ

	time_t			tmOnDelay;					//  ONディレイ開始時間
	WORD			wTickOnDelay;				//  ONディレイ開始時間(tick値)		
}PANEL_MULTIFUNC_TOUCHON_RUN, *PPANEL_MULTIFUNC_TOUCHON_RUN;

/*** タッチOFF情報構造体 (18byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_TOUCHOFF{
	WORD			wStructSize;								// 本構造体の使用バイト数
	unsigned short	nOffDelay:1;								// OFFディレイ有無
	unsigned short	xxx:15;										// 予約
	unsigned long	ulTimeOffDelay;								// ディレイ時間
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ
}PANEL_MULTIFUNC_TOUCHOFF, *PPANEL_MULTIFUNC_TOUCHOFF;

/* endian */
typedef struct _PANEL_MULTIFUNC_TOUCHOFF_END{
	WORD			wStructSize;								// 本構造体の使用バイト数
	short			nBitFld;
	unsigned long	ulTimeOffDelay;								// ディレイ時間
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ
}PANEL_MULTIFUNC_TOUCHOFF_END, *PPANEL_MULTIFUNC_TOUCHOFF_END;

/* run */
typedef struct _PANEL_MULTIFUNC_TOUCHOFF_RUN{
	WORD			wStructSize;								// 本構造体の使用バイト数
#ifndef CPU_BIGEND /* Intel系 (下位から)*/ 
	unsigned short	nOffDelay:1;								// OFFディレイ有無
	unsigned short	xxx:15;										// 予約
#else /* CPU_BIGEND */
	unsigned short	xxx:15;										// 予約
	unsigned short	nOffDelay:1;								// OFFディレイ有無	
#endif /* CPU_BIGEND */
	unsigned long	ulTimeOffDelay;								// ディレイ時間
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ

	time_t			tmOffDelay;					//  OFFディレイ開始時間
	WORD			wTickOffDelay;				//  OFFディレイ開始時間(tick値)
}PANEL_MULTIFUNC_TOUCHOFF_RUN, *PPANEL_MULTIFUNC_TOUCHOFF_RUN;


/*** 値変化時情報構造体 (42byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_VALUECHANGE{
	WORD			wStructSize;								// 本構造体の使用バイト数
	WORD			wType;										// 動作タイプ
																//  0:使用しない
																//  1:ビットアドレス
																//  2:ワードアドレス
	ADDRESS_NUM		addrTrigger;								// トリガアドレス
	unsigned short	nBitAction:2;								// ビットアドレス指定時の動作
																//  0:ON/OFF時に実行
																//  1:ON時に実行
																//  2:OFF時に実行
	unsigned short	nWordAction:4;								// ワードアドレス指定時の動作
																//  0:値==設定値時
																//  1:値!=設定値時
																//  2:値>=設定値時
																//  3:値> 設定値時
																//  4:値<=設定値時
																//  5:値< 設定値時
	unsigned short	xxx:10;										// 予約
	ADDRESS_NUM		addrValue;									// 設定値
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ
}PANEL_MULTIFUNC_VALUECHANGE, *PPANEL_MULTIFUNC_VALUECHANGE;

/* endian */
typedef struct _PANEL_MULTIFUNC_VALUECHANGE_END{
	WORD			wStructSize;								// 本構造体の使用バイト数
	WORD			wType;										// 動作タイプ
																//  0:使用しない
																//  1:ビットアドレス
																//  2:ワードアドレス
	ADDRESS_NUM		addrTrigger;								// トリガアドレス
	short			nBitFld;
	ADDRESS_NUM		addrValue;									// 設定値
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ
}PANEL_MULTIFUNC_VALUECHANGE_END, *PPANEL_MULTIFUNC_VALUECHANGE_END;

/* run */
typedef struct _PANEL_MULTIFUNC_VALUECHANGE_RUN{
	WORD			wStructSize;								// 本構造体の使用バイト数
	WORD			wType;										// 動作タイプ
																//  0:使用しない
																//  1:ビットアドレス
																//  2:ワードアドレス
	ADDRESS_NUM		addrTrigger;								// トリガアドレス
#ifndef CPU_BIGEND /* Intel系 (下位から)*/ 
	unsigned short	nBitAction:2;								// ビットアドレス指定時の動作
																//  0:ON/OFF時に実行
																//  1:ON時に実行
																//  2:OFF時に実行
	unsigned short	nWordAction:4;								// ワードアドレス指定時の動作
																//  0:値==設定値時
																//  1:値!=設定値時
																//  2:値>=設定値時
																//  3:値> 設定値時
																//  4:値<=設定値時
																//  5:値< 設定値時
	unsigned short	xxx:10;										// 予約
#else /* CPU_BIGEND */
	unsigned short	xxx:10;										// 予約
	unsigned short	nWordAction:4;								// ワードアドレス指定時の動作
																//  0:値==設定値時
																//  1:値!=設定値時
																//  2:値>=設定値時
																//  3:値> 設定値時
																//  4:値<=設定値時
																//  5:値< 設定値時
	unsigned short	nBitAction:2;								// ビットアドレス指定時の動作
																//  0:ON/OFF時に実行
																//  1:ON時に実行
																//  2:OFF時に実行

#endif /* CPU_BIGEND */
	ADDRESS_NUM		addrValue;									// 設定値
	WORD			wNum;										// マルチファンクション数
	WORD*			pwFuncID;									// ファンクションIDテーブルのポインタ
	void**			pppnlFunc;									// ファンクション情報テーブルのポインタ

	NUM_NUM_RUN		numrTrigger;								// トリガアドレス(モニタ用)
	NUM_NUM_RUN		numrValue;									// 設定値(モニタ用)
}PANEL_MULTIFUNC_VALUECHANGE_RUN, *PPANEL_MULTIFUNC_VALUECHANGE_RUN;

/*** 色情報構造体 (14byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_COLOR{
	WORD			wIndex;										// インデックス
	ADDRESS_NUM		addrColor;									// 色情報
}PANEL_MULTIFUNC_COLOR, *PPANEL_MULTIFUNC_COLOR;

/* endian */
typedef struct _PANEL_MULTIFUNC_COLOR_END{
	WORD			wIndex;										// インデックス
	ADDRESS_NUM		addrColor;									// 色情報
}PANEL_MULTIFUNC_COLOR_END, *PPANEL_MULTIFUNC_COLOR_END;

/* run */
typedef struct _PANEL_MULTIFUNC_COLOR_RUN{
	WORD			wIndex;										// インデックス
	ADDRESS_NUM		addrColor;									// 色情報
	NUM_NUM_RUN		numrColor;									// 色情報(モニタ用)
}PANEL_MULTIFUNC_COLOR_RUN, *PPANEL_MULTIFUNC_COLOR_RUN;

/*** ファイル情報構造体 (8byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_FILE{
	WORD			wIndex;										// インデックス
	PANEL_FILE		pnlFile;									// ファイル情報
}PANEL_MULTIFUNC_FILE, *PPANEL_MULTIFUNC_FILE;

/* endian */
typedef struct _PANEL_MULTIFUNC_FILE_END{
	WORD			wIndex;										// インデックス
	PANEL_FILE		pnlFile;									// ファイル情報
}PANEL_MULTIFUNC_FILE_END, *PPANEL_MULTIFUNC_FILE_END;

/*** 図形情報構造体 (58byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_SHAPE{
	WORD			wIndex;										// インデックス
	PANEL_SHAPE		pnlShape;									// 図形情報
}PANEL_MULTIFUNC_SHAPE, *PPANEL_MULTIFUNC_SHAPE;

/* endian */
typedef struct _PANEL_MULTIFUNC_SHAPE_END{
	WORD			wIndex;										// インデックス
	PANEL_SHAPE		pnlShape;									// 図形情報
}PANEL_MULTIFUNC_SHAPE_END, *PPANEL_MULTIFUNC_SHAPE_END;

/*** インデックス付WORD情報構造体 (4byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_WORDDATA{
	WORD			wIndex;										// インデックス
	WORD			wData;										// WORD値
}PANEL_MULTIFUNC_WORDDATA, *PPANEL_MULTIFUNC_WORDDATA;

/* endian */
typedef struct _PANEL_MULTIFUNC_WORDDATA_END{
	WORD			wIndex;										// インデックス
	WORD			wData;										// WORD値
}PANEL_MULTIFUNC_WORDDATA_END, *PPANEL_MULTIFUNC_WORDDATA_END;


/*** マルチファンクション部品情報構造体 (314byte) ***/
/* file */
typedef struct _PANEL_MULTIFUNC_PARTS{
	WORD			wStructSize;								// 本構造体の使用バイト数
	WCHAR			szLibName[( BUTTON_LIBNAME_LENGTH + 1 ) ];	// ライブラリ名
	DWORD			dwUserDataSize;								// ユーザデータサイズ
	void*			pvUserData;									// ユーザデータポインタ
	WCHAR			szComment[( MAX_COMMENT + 1 )];				// 部品コメント
	unsigned short	nLang:8;									// 言語数
	unsigned short	nTouch:1;									// タッチ操作有無
	unsigned short	nValueChange:1;								// 値変化時有無
	unsigned short	nIndirectCaptionColor:1;					// 文字色間接指定有無
	unsigned short	nChangeCaptionWay:4;						// 銘板切換方法
																//  0:切換無し
																//  1:タッチON/OFFに連動
																//  2:ビットアドレスのON/OFFに連動
																//  3:ワードアドレスの値に連動
																//  4:ファイル参照
	unsigned short	nKeepOn:1;									// エラー発生後も継続して実行する
	unsigned short	nSynchronized:1;							// 書込方法
																//  0:非同期
																//  1:同期
	unsigned short	nIndirectDisp:1;							// 表示／非表示の間接指定時の動作
	unsigned short	nOutlineSize:6;								// 枠の太さ
	unsigned short	nOutline:1;									// 枠の縁取り線有無
	unsigned short	nFrameOnOff:1;								// 枠凹凸切換間接指定有無
	unsigned short	nBmpData:1;									// Windowsフォント使用有無
	unsigned short	nFontFit:1;									// フォント自動調整有無
	unsigned short	nFlickerOnOff:1;							// ON/OFF色フリッカ有無
	unsigned short	nTouchMode:1;								// タッチ操作拡張有無
	unsigned short  nTxtTable:1;								// 文字列テーブル使用有無
	unsigned short	yyy:1;										// 予約
	WORD			wShapeType;									// 形状タイプ
																//  0:丸型一重線
																//  1:矩形一重線
																//  2:丸型二重線
																//  3:矩形二重線
																//  4:形状指定
																//  5:矩形型2昭光(上段／下段)
																//  6:矩形型2昭光(○／全体)
																//  7:多角形形状
																//  8:扇形形状
	WORD			wDispType;									// 表示方法
																//  0:単色表示
																//  1:ボタン押下で点灯／消灯
																//  2:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯
																//  3:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯、タッチON時にON色で表示
																//  4:通信アドレス１，２（ビットアドレス）の組合せで色選択
																//  5:ワードセットの書込アドレス（ワードアドレス）の設定値で一致／不一致
																//  6:通信アドレス（ワードアドレス）の設定値で色設定
																//  7:上段は通信アドレス1、下段は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
																//  8:全体は通信アドレス1、○内は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
	WORD			wColorNum;									// 色設定数
	WORD			wShapeNum;									// 多角形／扇形形状数
	WORD			wLabelNum;									// 銘板設定数
	WORD			wLabelFileNum;								// 銘板間接指定ファイル数
	WORD			wShapeFileNum;								// 形状ファイル数
	WORD			wTxtIndexNum;								// 文字列テーブル番号数
	WORD			wKey;										// キー番号
	WORD			wFlickerIndex;								// フリッカ番号
	WORD			wOutlineCol[3];								// 周辺枠の色設定
																//  [0]:左上
																//  [1]:右下
																//  [2]:縁取り線
	WORD			wType;										// 数値の仕様
	WORD			wGroupIndex;								// グループ番号
	ADDRESS_NUM		addrDisp1;									// 表示アドレス1
	ADDRESS_NUM		addrDisp2;									// 表示アドレス2
	ADDRESS_NUM		addrCompare;								// ワードアドレスの設定値
	ADDRESS_NUM		addrChangeCaption;							// 銘板切換アドレス
	ADDRESS_NUM		addrCaptionColor;							// 文字色間接指定アドレス
	ADDRESS_NUM		addrFlicker;								// フリッカタイミング情報
	ADDRESS_NUM		addrInput;									// 入力許可/不可
	ADDRESS_NUM		addrDisp;									// 表示／非表示情報
	ADDRESS_NUM		addrFrame;									// 周辺枠のON/OFF連動アドレス

	PPANEL_MULTIFUNC_TOUCH			ppnlTouch;					// タッチ基本情報のポインタ
	PPANEL_MULTIFUNC_TOUCHON		ppnlTouchOn;				// タッチON情報のポインタ
	PPANEL_MULTIFUNC_TOUCHOFF		ppnlTouchOff;				// タッチOFF情報のポインタ
	PPANEL_MULTIFUNC_VALUECHANGE	ppnlValueChange;			// 値変化時情報のポインタ
	PPANEL_MULTIFUNC_COLOR			ppnlColor;					// 色情報のポインタ
	PPANEL_MULTIFUNC_FILE			ppnlShapeFile;				// 形状ファイル情報のポインタ
	PPANEL_MULTIFUNC_SHAPE			ppnlShape;					// 多角形／扇形情報のポインタ
	PPANEL_CAPTION1					ppnlCaption;				// 銘板情報のポインタ
	PPANEL_MULTIFUNC_FILE			ppnlCaptionFile;			// 銘板間接指定ファイル情報のポインタ
	PPANEL_MULTIFUNC_WORDDATA		ppnlTxtIndex;				// 文字列番号情報のポインタ
	long							xxx;						// 予約
	
}PANEL_MULTIFUNC_PARTS, *PPANEL_MULTIFUNC_PARTS;

/* endian */
typedef struct _PANEL_MULTIFUNC_PARTS_END{
	WORD			wStructSize;								// 本構造体の使用バイト数
	WCHAR			szLibName[( BUTTON_LIBNAME_LENGTH + 1 ) ];	// ライブラリ名
	DWORD			dwUserDataSize;								// ユーザデータサイズ
	void*			pvUserData;									// ユーザデータポインタ
	WCHAR			szComment[( MAX_COMMENT + 1 )];				// 部品コメント
	short			nBitFld1;
	short			nBitFld2;
	WORD			wShapeType;									// 形状タイプ
																//  0:丸型一重線
																//  1:矩形一重線
																//  2:丸型二重線
																//  3:矩形二重線
																//  4:形状指定
																//  5:矩形型2昭光(上段／下段)
																//  6:矩形型2昭光(○／全体)
																//  7:多角形形状
																//  8:扇形形状
	WORD			wDispType;									// 表示方法
																//  0:単色表示
																//  1:ボタン押下で点灯／消灯
																//  2:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯
																//  3:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯、タッチON時にON色で表示
																//  4:通信アドレス１，２（ビットアドレス）の組合せで色選択
																//  5:ワードセットの書込アドレス（ワードアドレス）の設定値で一致／不一致
																//  6:通信アドレス（ワードアドレス）の設定値で色設定
																//  7:上段は通信アドレス1、下段は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
																//  8:全体は通信アドレス1、○内は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
	WORD			wColorNum;									// 色設定数
	WORD			wShapeNum;									// 多角形／扇形形状数
	WORD			wLabelNum;									// 銘板設定数
	WORD			wLabelFileNum;								// 銘板間接指定ファイル数
	WORD			wShapeFileNum;								// 形状ファイル数
	WORD			wTxtIndexNum;								// 文字列テーブル番号数
	WORD			wKey;										// キー番号
	WORD			wFlickerIndex;								// フリッカ番号
	WORD			wOutlineCol[3];								// 周辺枠の色設定
																//  [0]:左上
																//  [1]:右下
																//  [2]:縁取り線
	WORD			wType;										// 数値の仕様
	WORD			wGroupIndex;								// グループ番号
	ADDRESS_NUM		addrDisp1;									// 表示アドレス1
	ADDRESS_NUM		addrDisp2;									// 表示アドレス2
	ADDRESS_NUM		addrCompare;								// ワードアドレスの設定値
	ADDRESS_NUM		addrChangeCaption;							// 銘板切換アドレス
	ADDRESS_NUM		addrCaptionColor;							// 文字色間接指定アドレス
	ADDRESS_NUM		addrFlicker;								// フリッカタイミング情報
	ADDRESS_NUM		addrInput;									// 入力許可/不可
	ADDRESS_NUM		addrDisp;									// 表示／非表示情報
	ADDRESS_NUM		addrFrame;									// 周辺枠のON/OFF連動アドレス

	PPANEL_MULTIFUNC_TOUCH			ppnlTouch;					// タッチ基本情報のポインタ
	PPANEL_MULTIFUNC_TOUCHON		ppnlTouchOn;				// タッチON情報のポインタ
	PPANEL_MULTIFUNC_TOUCHOFF		ppnlTouchOff;				// タッチOFF情報のポインタ
	PPANEL_MULTIFUNC_VALUECHANGE	ppnlValueChange;			// 値変化時情報のポインタ
	PPANEL_MULTIFUNC_COLOR			ppnlColor;					// 色情報のポインタ
	PPANEL_MULTIFUNC_FILE			ppnlShapeFile;				// 形状ファイル情報のポインタ
	PPANEL_MULTIFUNC_SHAPE			ppnlShape;					// 多角形／扇形情報のポインタ
	PPANEL_CAPTION1					ppnlCaption;				// 銘板情報のポインタ
	PPANEL_MULTIFUNC_FILE			ppnlCaptionFile;			// 銘板間接指定ファイル情報のポインタ
	PPANEL_MULTIFUNC_WORDDATA		ppnlTxtIndex;				// 文字列番号情報のポインタ
	long							xxx;						// 予約
	
}PANEL_MULTIFUNC_PARTS_END, *PPANEL_MULTIFUNC_PARTS_END;

/* run */
typedef struct _PANEL_MULTIFUNC_PARTS_RUN{
	WORD			wStructSize;								// 本構造体の使用バイト数
#ifdef _UNICODE
	WCHAR			szLibName[( BUTTON_LIBNAME_LENGTH + 1 ) ];	// ライブラリ名
#else
	char			szLibName[( BUTTON_LIBNAME_LENGTH + 1 ) * 2 ];// ライブラリ名
#endif
	DWORD			dwUserDataSize;								// ユーザデータサイズ
	void*			pvUserData;									// ユーザデータポインタ
	WCHAR			szComment[( MAX_COMMENT + 1 )];				// 部品コメント
#ifndef CPU_BIGEND /* Intel系 (下位から)*/ 
	unsigned short	nLang:8;									// 言語数
	unsigned short	nTouch:1;									// タッチ操作有無
	unsigned short	nValueChange:1;								// 値変化時有無
	unsigned short	nIndirectCaptionColor:1;					// 文字色間接指定有無
	unsigned short	nChangeCaptionWay:4;						// 銘板切換方法
																//  0:切換無し
																//  1:タッチON/OFFに連動
																//  2:ビットアドレスのON/OFFに連動
																//  3:ワードアドレスの値に連動
																//  4:ファイル参照
	unsigned short	nKeepOn:1;									// エラー発生後も継続して実行する
#else /* CPU_BIGEND */
	unsigned short	nKeepOn:1;									// エラー発生後も継続して実行する
	unsigned short	nChangeCaptionWay:4;						// 銘板切換方法
																//  0:切換無し
																//  1:タッチON/OFFに連動
																//  2:ビットアドレスのON/OFFに連動
																//  3:ワードアドレスの値に連動
																//  4:ファイル参照
	unsigned short	nIndirectCaptionColor:1;					// 文字色間接指定有無
	unsigned short	nValueChange:1;								// 値変化時有無
	unsigned short	nTouch:1;									// タッチ操作有無
	unsigned short	nLang:8;									// 言語数
#endif /* CPU_BIGEND */

#ifndef CPU_BIGEND /* Intel系 (下位から)*/ 
	unsigned short	nSynchronized:1;							// 書込方法
																//  0:非同期
																//  1:同期
	unsigned short	nIndirectDisp:1;							// 表示／非表示の間接指定時の動作
	unsigned short	nOutlineSize:6;								// 枠の太さ
	unsigned short	nOutline:1;									// 枠の縁取り線有無
	unsigned short	nFrameOnOff:1;								// 枠凹凸切換間接指定有無
	unsigned short	nBmpData:1;									// Windowsフォント使用有無
	unsigned short	nFontFit:1;									// フォント自動調整有無
	unsigned short	nFlickerOnOff:1;							// ON/OFF色フリッカ有無
	unsigned short	nTouchMode:1;								// タッチ操作拡張有無
	unsigned short  nTxtTable:1;								// 文字列テーブル使用有無
	unsigned short	yyy:1;										// 予約
#else /* CPU_BIGEND */
	unsigned short	yyy:1;										// 予約
	unsigned short  nTxtTable:1;								// 文字列テーブル使用有無
	unsigned short	nTouchMode:1;								// タッチ操作拡張有無
	unsigned short	nFlickerOnOff:1;							// ON/OFF色フリッカ有無
	unsigned short	nFontFit:1;									// フォント自動調整有無
	unsigned short	nBmpData:1;									// Windowsフォント使用有無
	unsigned short	nFrameOnOff:1;								// 枠凹凸切換間接指定有無
	unsigned short	nOutline:1;									// 枠の縁取り線有無
	unsigned short	nOutlineSize:6;								// 枠の太さ	
	unsigned short	nIndirectDisp:1;							// 表示／非表示の間接指定時の動作	
	unsigned short	nSynchronized:1;							// 書込方法
																//  0:非同期
																//  1:同期
#endif /* CPU_BIGEND */
	WORD			wShapeType;									// 形状タイプ
																//  0:丸型一重線
																//  1:矩形一重線
																//  2:丸型二重線
																//  3:矩形二重線
																//  4:形状指定
																//  5:矩形型2昭光(上段／下段)
																//  6:矩形型2昭光(○／全体)
																//  7:多角形形状
																//  8:扇形形状
	WORD			wDispType;									// 表示方法
																//  0:単色表示
																//  1:ボタン押下で点灯／消灯
																//  2:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯
																//  3:通信アドレス（ビットアドレス）のON/OFFで点灯／消灯、タッチON時にON色で表示
																//  4:通信アドレス１，２（ビットアドレス）の組合せで色選択
																//  5:ワードセットの書込アドレス（ワードアドレス）の設定値で一致／不一致
																//  6:通信アドレス（ワードアドレス）の設定値で色設定
																//  7:上段は通信アドレス1、下段は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
																//  8:全体は通信アドレス1、○内は通信アドレス2(ビットアドレス)のON/OFFで点灯/消灯
	WORD			wColorNum;									// 色設定数
	WORD			wShapeNum;									// 多角形／扇形形状数
	WORD			wLabelNum;									// 銘板設定数
	WORD			wLabelFileNum;								// 銘板間接指定ファイル数
	WORD			wShapeFileNum;								// 形状ファイル数
	WORD			wTxtIndexNum;								// 文字列テーブル番号数
	WORD			wKey;										// キー番号
	WORD			wFlickerIndex;								// フリッカ番号
	WORD			wOutlineCol[3];								// 周辺枠の色設定
																//  [0]:左上
																//  [1]:右下
																//  [2]:縁取り線
	WORD			wType;										// 数値の仕様
	WORD			wGroupIndex;								// グループ番号
	ADDRESS_NUM		addrDisp1;									// 表示アドレス1
	ADDRESS_NUM		addrDisp2;									// 表示アドレス2
	ADDRESS_NUM		addrCompare;								// ワードアドレスの設定値
	ADDRESS_NUM		addrChangeCaption;							// 銘板切換アドレス
	ADDRESS_NUM		addrCaptionColor;							// 文字色間接指定アドレス
	ADDRESS_NUM		addrFlicker;								// フリッカタイミング情報
	ADDRESS_NUM		addrInput;									// 入力許可/不可
	ADDRESS_NUM		addrDisp;									// 表示／非表示情報
	ADDRESS_NUM		addrFrame;									// 周辺枠のON/OFF連動アドレス
	
	PPANEL_MULTIFUNC_TOUCH_RUN			ppnlTouch;				// タッチ基本情報のポインタ
	PPANEL_MULTIFUNC_TOUCHON_RUN		ppnlTouchOn;			// タッチON情報のポインタ
	PPANEL_MULTIFUNC_TOUCHOFF_RUN		ppnlTouchOff;			// タッチOFF情報のポインタ
	PPANEL_MULTIFUNC_VALUECHANGE_RUN	ppnlValueChange;		// 値変化時情報のポインタ
	PPANEL_MULTIFUNC_COLOR_RUN			ppnlColor;				// 色情報のポインタ
	PPANEL_MULTIFUNC_FILE				ppnlShapeFile;			// 形状ファイル情報のポインタ
	PPANEL_MULTIFUNC_SHAPE				ppnlShape;				// 多角形／扇形情報のポインタ
	PPANEL_CAPTION1						ppnlCaption;			// 銘板情報のポインタ
	PPANEL_MULTIFUNC_FILE				ppnlCaptionFile;		// 銘板間接指定ファイル情報のポインタ
	PPANEL_MULTIFUNC_WORDDATA			ppnlTxtIndex;			// 文字列番号情報のポインタ

	long			xxx;										// 予約

	/* 以下RUN用情報  */

	WORD			wStateNum;									// 状態数
	long lSize;													// WindowsﾌｫﾝﾄのBMPｻｲｽﾞ
	void**			pTTBitmap;									// Windowsフォントビットマップデータ情報のポインタ
	NUM_NUM_RUN     numrWrite;
	NUM_NUM_RUN		numrCaptionColor;					//	文字色間接指定アドレス
	NUM_NUM_RUN		numrFlicker;				//	フリッカ開始タイミング
	NUM_NUM_RUN		numrValue;					//	設定値間接指定アドレス
	NUM_NUM_RUN		numrDisp1;					//	表示アドレス１
	NUM_NUM_RUN		numrDisp2;					//	表示アドレス2
	NUM_NUM_RUN		numrCompare;				//	ワードアドレスの設定値
	NUM_NUM_RUN		numrInput;					//	入力許可
	NUM_NUM_RUN		numrDisp;					//	表示／非表示
	NUM_NUM_RUN		numrEnable;					//	有効／無効
	NUM_NUM_RUN		numrChangeCaption;			//	指定の通信アドレスのON/OFFで切り換える
	NUM_NUM_RUN		numrFrame;					//	周辺枠を指定の通信アドレスのON/OFFに連動
	
	unsigned short	nTouchOn;
	unsigned short	nOverlap;
	unsigned short	nState;						//	ON/OFF状態(0:OFF,1:ON)
	unsigned short	nBlink;						//	フリッカ中フラグ
	unsigned short	nChanged;					//	更新フラグ
	TCHAR**			pszDisp;					//	銘板間接指定文字列テーブル
	short*			pnFontNum;					//	フォント情報インデックス
	short			nOnEvent;					//	モーメンタリ書き込み中
	short			bFlickerIn;					//  フリッカ状態
	short			nInit;						//  初期化フラグ

	short			nDelayStatus;				//  セーフティ状態

	// 2007.06.19 2度押し中フリッカ対応
	unsigned short  nTouchAgainFlicker;			// 2度押し中のフリッカ状態を制御するフラグ。
#ifdef _LINUX
	MBL_TIMESTAMP 	tsBlink;  					 ///< 前回のフリッカ時間
#else //_LINUX
	FILETIME 		ftBlink;   					///< 前回のフリッカ時間
#endif //_LINUX

	unsigned short nCommOK:1;					// 通信後にイベントを有効にするフラグ
	unsigned short nAutoDispClear:1;			// [NSV820] 自動復帰ありモード消去フラグ 1:消去中, 0:通常
	unsigned short zzzz:14;						///<  予約

	BOOL g_bMsgDisp;							// [APT08-035] マルチファンクション機能実行中フラグ（TRUE:処理中/FALSE:未処理)
												// 部品毎に実行中フラグを持たせるように変更


#ifdef _SAFETY_DEBUG_
	TCHAR			szDebug[256];
	short			nDebug;
#endif /* _SAFETY_DEBUG_ */
	
}PANEL_MULTIFUNC_PARTS_RUN, *PPANEL_MULTIFUNC_PARTS_RUN;

typedef struct _MBL_RESULT_INFO {
	MBLRESULT	multiResult;					///< マルチ実行機能実行結果	エラーが発生しなければ｢0｣
	MBLRESULT	mainResult;						///< メイン機能実行結果	メイン機能がない場合は｢0｣
}MBL_RESULT_INFO, *PMBL_RESULT_INFO;

typedef struct _PANEL_MULTI_DRAWBASEINFO{
	unsigned short	nState;						///< フラグ
	short			nType;						///< 描画タイプ
	short			nMainColor;					///< メインカラー
	short			nSubColor;					///< サブカラー
	short			nFrameSize;					///< 枠の幅
	short			nUpperLeftColor;			///< 左上描画色
	short			nLowewRightColor;			///< 右下描画色
	short			nEdgeColor;					///< 縁描画色
	TCHAR*			pszFileName;				///< 形状指定ファイル
	PANEL_SHAPE*	pShape;						///< 図形情報
	short			nShapeColor;				///< 図形色
}PANEL_MULTI_DRAWBASEINFO, *PPANEL_MULTI_DRAWBASEINFO;

typedef struct _PANEL_MULTI_DRAWCAPTIONINFO{
	unsigned short	nState;						///< フラグ
	IPSS_CAPTION	stCaption;					///< 銘板属性
	short			nIndex;						///< フォント属性インデックス
	TCHAR*			pszCaption;					///< 銘板
	void*			pBitmap;					///< Windowsフォントビットマップデータ
}PANEL_MULTI_DRAWCAPTIONINFO, *PPANEL_MULTI_DRAWCAPTIONINFO;

/////////////////////////////////////////////////////////////////////////
#ifdef _LINUX
typedef void*( __stdcall *MBLALLOCPROC )( void* pHandle );
typedef long( __stdcall *MBLLOADPROC )( void* pHandle, void* pDest, FILE* fp );
typedef void( __stdcall *MBLSETADDRPROC )( void* pHandle, void* pData, short nSynchronized, short nType );
typedef MBLRESULT( __stdcall *MBLFUNCPROC )( void* pHandle, WORD wType, void* pData, short nSynchronized );
typedef void( __stdcall *MBLFREEPROC )( void* pHandle, void* pData );
typedef MBLRESULT( __stdcall *MBLCOMMANDPROC )( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized  );
#else	/* _LINUX */
typedef void*( __cdecl *MBLALLOCPROC )( void* pHandle );
typedef long( __cdecl *MBLLOADPROC )( void* pHandle, void* pDest, FILE* fp );
typedef void( __cdecl *MBLSETADDRPROC )( void* pHandle, void* pData, short nSynchronized, short nType );
typedef MBLRESULT( __cdecl *MBLFUNCPROC )( void* pHandle, WORD wType, void* pData, short nSynchronized );
typedef void( __cdecl *MBLFREEPROC )( void* pHandle, void* pData );
typedef MBLRESULT( __cdecl *MBLCOMMANDPROC )( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized  );
#endif	/* _LINUX */

/*** base ***/
long MBLPartsInit( void* pHandle );
long MBLPartsQuit( void* pHandle );

/*** load ***/
long MBLLoadStruct( void* pMem, WORD wMemSize, FILE* fp );
long MBLLoad( void* pHandle, FILE* fp );
long MBLLoadUser( void* pHandle, TCHAR* szLibName, DWORD dwUserDataSize, void** ppvUserData, FILE* fp );
long MBLLoadTouch( void* pHandle, PPANEL_MULTIFUNC_TOUCH_RUN* pppnlTouch, FILE* fp );
long MBLLoadTouchOn( void* pHandle, PPANEL_MULTIFUNC_TOUCHON_RUN* pppnlTouchOn, FILE* fp );
long MBLLoadTouchOff( void* pHandle, PPANEL_MULTIFUNC_TOUCHOFF_RUN* pppnlTouchOff, FILE* fp );
long MBLLoadValueChange( void* pHandle, PPANEL_MULTIFUNC_VALUECHANGE_RUN* pppnlValueChange, FILE* fp );
long MBLLoadColor( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_COLOR_RUN* pppnlColor, FILE* fp );
long MBLLoadFile( void* pHandle, WORD wNum,  PPANEL_MULTIFUNC_FILE* pppnlFile, FILE* fp );
long MBLLoadShape( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_SHAPE* pppnlShape, FILE* fp );
long MBLLoadCaption( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, FILE* fp );
long MBLLoadBitmapFont( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1 ppnlCaption, short nBmpData, void*** ppTTBitmap, FILE* fp );
long MBLLoadCaptionDirect( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, short nBmpData, void*** ppTTBitmap, FILE* fp );
long MBLLoadCaptionTxtTable( void* pHandle, WORD wLangNum, WORD wStateNum, WORD wTxtIndexNum, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_WORDDATA* pppnlTxtIndex, FILE* fp );
long MBLLoadCaptionTxtFile( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_FILE* pppnlFile, FILE* fp );
long MBLLoadMultiFunction( void* pHandle, WORD wNum, WORD** ppwFuncID, void*** ppppnlFunc, FILE* fp );

/*** delete ***/
void MBLDelete( void* pHandle );
void MBLDeleteUser( void* pHandle, TCHAR* szLibName, DWORD dwUserDataSize, void** ppvUserData );
void MBLDeleteTouch( void* pHandle, PPANEL_MULTIFUNC_TOUCH_RUN* pppnlTouch );
void MBLDeleteTouchOn( void* pHandle, PPANEL_MULTIFUNC_TOUCHON_RUN* pppnlTouchOn );
void MBLDeleteTouchOff( void* pHandle, PPANEL_MULTIFUNC_TOUCHOFF_RUN* pppnlTouchOff );
void MBLDeleteValueChange( void* pHandle, PPANEL_MULTIFUNC_VALUECHANGE_RUN* pppnlValueChange );
void MBLDeleteColor( void* pHandle, PPANEL_MULTIFUNC_COLOR_RUN* pppnlColor );
void MBLDeleteFile( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_FILE* pppnlFile );
void MBLDeleteShape( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_SHAPE* pppnlShape );
void MBLDeleteCaption( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption );
void MBLDeleteBitmapFont( void* pHandle, WORD wLangNum, WORD wStateNum, void*** ppTTBitmap );
void MBLDeleteCaptionDirect( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, short nBmpData, void*** ppTTBitmap );
void MBLDeleteCaptionTxtTable( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_WORDDATA* ppnlTxtIndex );
void MBLDeleteCaptionTxtFile( void* pHandle, WORD wLangNum, WORD ppwFuncID, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_FILE* pppnlFile );
void MBLDeleteMultiFunction( void* pHandle, WORD wNum, WORD** pwFuncID, void*** ppppnlFunc );

/*** cmd ***/
BOOL MBLDeviceInit( void* pHandle );
BOOL MBLLocalInit( void* pHandle );
BOOL MBLDataGet( void* pHandle );

/*** draw ***/
//BOOL MBLDrawGetCaptionInfo( void* pHandle, PPANEL_MULTI_DRAWCAPTIONINFO pInfo );
BOOL MBLDrawNormal( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLDrawChange( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLDrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLDrawFlicker( void* pHandle,	int wParam,	void* lParam, void* pResult );
BOOL MBLFlickerReverseColor( void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn, RECT* rectFrame, int nType );
BOOL MBLFlickerSpecifyColor( void* pHandle, void* lParam, void* pResult, AGSWINDOW_SYS *agsGS, RECT* rectFrame );
BOOL MBLFlickerDisplayParts( void* pHandle, void* lParam, void* pResult, AGSWINDOW_SYS *agsGS, RECT* rBounds, RECT* rIn, RECT* rectFrame, int nType );
BOOL MBLDrawParts( void* pHandle, void* lParam, PPANEL_MULTIFUNC_PARTS_RUN pData );
BOOL MBLDrawGetBaseInfo( void* pHandle, PPANEL_MULTI_DRAWBASEINFO pInfo );
BOOL MBLDrawCheckBack( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData );
BOOL MBLDrawGetIndex( void* pHandle, short* pnMainIndex, short* pnSubIndex );
BOOL MBLDrawGetCaptionInfo( void* pHandle, PPANEL_MULTI_DRAWCAPTIONINFO pInfo );

/*** event ***/
BOOL MBLEventOn( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventOff( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventKey( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventRadioOff( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventPrecheck( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventPrecheckOnDelay( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventPrecheckOffDelay( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventChkWithTouchOut( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL MBLEventForceOff( void* pHandle, int wParam, void* lParam, void* pResult );

/*** func ***/
BOOL MBLSetupMultiFunction( void* pHandle );
BOOL MBLDoMultiFunction( void* pHandle, short nKeepOn, short nSynchronized, WORD wType, WORD wNum, WORD* pwFuncIndex, void** pppnlFunc );
BOOL MBLCanMultiFunctionBitChange( void* pHandle, ADDRESS_NUM* addrTrigger, NUM_NUM_RUN* numrTrigger, short nBitAction );
BOOL MBLCanMultiFunctionWordChange( void* pHandle, ADDRESS_NUM* addrTrigger, NUM_NUM_RUN* numrTrigger, short nWordAction, ADDRESS_NUM* addrValue );
BOOL MBLDoMultiFunctionMomentaryOff( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData, short nSynchronized );
BOOL MBLDoMultiFunctionGroupOff( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData, short nSynchronized );

/*2008.09.09 [NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 SHIFT設定のｵﾙﾀﾈｰﾄ化対応*/
BOOL MBLIsVideoShiftFunction(void* pHandle, WORD wNum, WORD* pwFuncIndex, void** pppnlFunc);

/*** util ***/
void MBLGetTime( time_t* pfTime, WORD* pwTick );
BOOL MBLCheckSpendTime( time_t fTime, WORD wTick, long lCheckTime );
int MBLGetMemData( void* pHandle, PADDRESS_NUM addrData, PNUM_NUM_RUN numrData, short nSynchronized, int nDataType );
int MBLSetMemData( void* pHandle, PADDRESS_NUM addrData, PNUM_NUM_RUN numrData, short nSynchronized, int nDataType );
long MBLBcdGetNumLong( int nType, WORD nDataType, NUM_NUM nnrVal, SHORT *fErr );
long MBLBcdGetNumrLong( int nType, WORD nDataType, NUM_NUM_RUN nnrVal, SHORT *fErr );
void MBLGenRect2Rect( rect *r1, RECT *r2 );
void MBLRect2GenRect( RECT *r2, rect *r1 );
BOOL MBLW2T( WCHAR* src, TCHAR** dest );
void MBLLoadIndirectString( void *pHandle, WORD wMonitor );

typedef struct _PANEL_MULTI_FUNC_PROC{
	MBLALLOCPROC	procAlloc;
	MBLLOADPROC		procLoad;
	MBLSETADDRPROC	procSetAddress;
	MBLFUNCPROC		procFunc;
	MBLFREEPROC		procFree;
	MBLCOMMANDPROC	procCommand;
} PANEL_MULTI_FUNC_PROC, *PPANEL_MULTI_FUNC_PROC;

#ifdef _LINUX
int  Dm_Init( short, short );
short VideoCap_Init( void* pHandle, short nPage );
short VideoCap_Quit( void* pHandle );
#endif

/////////////////////////////////////////////////////////////////////////

#include "mblfunc/StructMBLpopupmenu.h"
#include "mblfunc/StructMBLmacro.h"
#include "mblfunc/StructMBLbitset.h"
#include "mblfunc/StructMBLwordset.h"
#include "mblfunc/StructMBLscreenchange.h"
#include "mblfunc/StructMBLstring.h"
#include "mblfunc/StructMBLkey.h"
#include "mblfunc/StructMBLpopup.h"
#include "mblfunc/StructMBLnone.h"
#include "mblfunc/StructMBLshutdown.h"
#include "mblfunc/StructMBLbuzzer.h"
#include "mblfunc/StructMBLvideo.h"
#include "mblfunc/StructMBLdatablock.h"
#include "mblfunc/StructMBLseculity.h"
#include "mblfunc/StructMBLalarm.h"
#include "mblfunc/StructMBLdatalog.h"
#include "mblfunc/StructMBLresource.h"
#include "mblfunc/StructMBLpassword.h"
#include "mblfunc/StructMBLconfirm.h"
#include "mblfunc/StructMBLscroll.h"
#include "mblfunc/StructMBLOpelog.h"	/*[NSV720]2008.2.14*/

#pragma pack()

