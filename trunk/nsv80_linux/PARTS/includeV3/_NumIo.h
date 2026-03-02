#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#pragma pack(2)
#ifdef OLD
#define NUM_CMB_SEL_1				0			// 符号付きﾜｰﾄﾞ(10進数)
#define NUM_CMB_SEL_2				1			// 符号付き2ﾜｰﾄﾞ(10進数)
#define NUM_CMB_SEL_3				2			// 符号なしﾜｰﾄﾞ(10進数)
#define NUM_CMB_SEL_4				3			// 符号なし2ﾜｰﾄﾞ(10進数)
#define _NUM_CMB_SEL_REAL			4			// 実数
#define _NUM_CMB_SEL_BCD1			5			// BCD
#define _NUM_CMB_SEL_BCD2			6			// BCD2ﾜｰﾄﾞ
#define _NUM_CMB_SEL_BCD1S1			7			// 符号付きBCD(F)
#define _NUM_CMB_SEL_BCD2S1			8			// 符号付きBCD2ﾜｰﾄﾞ(F)
#define _NUM_CMB_SEL_BCD1S2			9			// 符号付きBCD(1)
#define _NUM_CMB_SEL_BCD2S2			10			// 符号付きBCD2ﾜｰﾄﾞ(1)
#define NUM_CMB_SEL_12				11			// ﾜｰﾄﾞ(8進数)
#define NUM_CMB_SEL_13				12			// 2ﾜｰﾄﾞ(8進数)
#define NUM_CMB_SEL_14				13			// ﾜｰﾄﾞ(2進数)
#define NUM_CMB_SEL_15				14			// 2ﾜｰﾄﾞ(2進数)
#else
#define _NUM_CMB_SEL_INT				0			// 符号付きﾜｰﾄﾞ
#define _NUM_CMB_SEL_UINT			1			// 符号なしﾜｰﾄﾞ
#define _NUM_CMB_SEL_DINT			2			// 符号付き2ﾜｰﾄﾞ
#define _NUM_CMB_SEL_UDINT			3			// 符号なし2ﾜｰﾄﾞ
#define _NUM_CMB_SEL_REAL			4			// 実数
#define _NUM_CMB_SEL_BCD1			5			// BCD
#define _NUM_CMB_SEL_BCD2			6			// BCD2???
#define _NUM_CMB_SEL_BCD1S1			7			// ?????t??BCD(F)
#define _NUM_CMB_SEL_BCD2S1			8			// ?????t??BCD2???(F)
#define _NUM_CMB_SEL_BCD1S2			9			// ?????t??BCD(1)
#define _NUM_CMB_SEL_BCD2S2			10			// ?????t??BCD2???(1)
#define _NUM_CMB_SEL_LINT			13			//符号付き8バイトワード
#define _NUM_CMB_SEL_ULINT			14			//符号なし8バイトワード
#endif

//  ==== ???l?????l?T?C?Y?^?C?v ====
#define NUM_SIZE_SHORT				0			//  ?P???[?h
#define NUM_SIZE_LONG				1			//  ?Q???[?h
#define NUM_SIZE_FLOAT				2			//  ????
#define NUM_SIZE_BCD_SHORT			3			//  ?a?b?c?P???[?h
#define NUM_SIZE_BCD_LONG			4			//  ?a?b?c?Q???[?h
#define NUM_SIZE_OB_SHORT			5			//  OCT/BIN ?P???[?h
#define NUM_SIZE_OB_LONG			6			//  OCT/BIN ?Q???[?h
//#define NUM_SIZE_MAX NUM_SIZE_BCD_LONG			//  
#define NUM_SIZE_DOUBLE				7			//  2003.07.30 DOUBLE?^
#define NUM_SIZE_BYTE				8			//  BYTE型(1バイト幅)
#define NUM_SIZE_OB_BYTE			9			//  OCT/BIN １バイト
#define NUM_SIZE_BCD_BYTE			10			//  BCD 	１バイト
#define NUM_SIZE_LLONG				11			//  ４ワード
#define NUM_SIZE_OB_LLONG			12			//  OCT/BIN ８バイト
#define NUM_SIZE_BCD_LLONG			13			//  BCD ４ワード

//  ==== ??^?C?v ====
#define CARDINAL_10					0			//  10?i?? 
#define CARDINAL_16					1			//  16?i?? 
#define CARDINAL_2					2			//  2?i??(Ver3) ??)?\??????i?[?????
#define CARDINAL_8					3			//  8?i??(Ver3) ??)?\??????i?[?????
//#define CARDINAL_MAX	CARDINAL_8				//  ??? 

// 入力許可
#define NUM_PERMIT					0			// 入力許可
#define NUM_FAILED					1			// 入力不可

// ?\???^??\??
#define UPPER_SEL					1			// 上限値フラグ
#define UNDER_SEL					2			// 下限値フラグ
#define NUM_VISIBLE					0			// ?\??
#define NUM_INVISIBLE				1			// ??\??

// 有効／無効
#define NUM_VALID					0			// 有効
#define NUM_INVALID					1			// 無効

#define NUM_ADDRESS					2			// 間接指定

// 値指定のタイプ
#define TYPE_FIX					0			// 固定値
#define TYPE_ADDRESS				1			// アドレス間接指定

// フォーカス移動時の処理タイプ
#define FOCUS_TYPE_DECISION			0			// 入力確定
#define FOCUS_TYPE_CANCEL			1			// 入力キャンセル

// 書き込みダイアログの表示タイプ
#define EXEC_DIALOG_STANDARD		0			// 標準ダイアログ
#define EXEC_DIALOG_APPOINT			1			// 指定ダイアログ

// 入力パッド位置
#define NUM_KEY_POS_B				0			//  下
#define NUM_KEY_POS_T				1			//  上
#define NUM_KEY_POS_LT				2			//  左上
#define NUM_KEY_POS_LB				3			//  左下
#define NUM_KEY_POS_RT				4			//  右上
#define NUM_KEY_POS_RB				5			//  右下
#define NUM_KEY_POS_C				6			//  中央
#define NUM_KEY_POS_XY				7			//  座標指定

#define NUM_MAX_KEY_X				2560		//  Ｘ座標最大値
#define NUM_MAX_KEY_Y				1920		//  Ｙ座標最大値
#define MAX_KEYPOS_CHAR				4			//  入力パッド座標位置最大桁数

// 符号付き
#define NUM_UNSIGNED				0			// 符号なし
#define NUM_SIGNED					1			// 符号あり

// 最大桁数
#define MAX_INT						15			// 整数部最大桁数
#define MAX_DEC						10			// 小数部最大桁数

// フリッカタイプ
#define FLICKER_CONST				0			// 常にフリッカ
#define FLICKER_ADDRESS				1			// 指定アドレスＯＮ時にフリッカ

// その他
#define LAMP_COLORS					2			//  色数 
#define LAMP_MAX_OUTLINE_SIZE		16			//  枠のサイズ

// フォントスタイル
#define FONT_STYLE_NORMAL			0x0000		//  標準 
#define FONT_STYLE_ITALIC			0x0001		//  斜体 
#define FONT_STYLE_BOLD				0x0002		//  太字 

// フリッカ
#define BLINK_NUM					10			//  フリッカ種類 
#define BLINK_SPEED_LEVEL			10			//  フリッカ速度の段階数 

#define IDS_FLICKER_0				 _T("(ﾌﾘｯｶなし)")
#define IDS_FLICKER_1				 _T("ﾌﾘｯｶNO.1")
#define IDS_FLICKER_2				 _T("ﾌﾘｯｶNO.2")
#define IDS_FLICKER_3				 _T("ﾌﾘｯｶNO.3")
#define IDS_FLICKER_4				 _T("ﾌﾘｯｶNO.4")
#define IDS_FLICKER_5				 _T("ﾌﾘｯｶNO.5")
#define IDS_FLICKER_6				 _T("ﾌﾘｯｶNO.6")
#define IDS_FLICKER_7				 _T("ﾌﾘｯｶNO.7")
#define IDS_FLICKER_8				 _T("ﾌﾘｯｶNO.8")
#define IDS_FLICKER_9				 _T("ﾌﾘｯｶNO.9")
#define IDS_FLICKER_10				 _T("ﾌﾘｯｶNO.10")

#define IDS_PASSWORD_0				_T("(ﾊﾟｽﾜｰﾄﾞなし)")
#define IDS_PASSWORD_1				_T("ﾚﾍﾞﾙ1")
#define IDS_PASSWORD_2				_T("ﾚﾍﾞﾙ2")
#define IDS_PASSWORD_3				_T("ﾚﾍﾞﾙ3")
#define IDS_PASSWORD_4				_T("ﾚﾍﾞﾙ4")
#define IDS_PASSWORD_5				_T("ﾚﾍﾞﾙ5")

// ---------------------------------------------------
// タブダイアログ共通
// ---------------------------------------------------
#define CTRL_ENABLED				1			//  コントロール有効
#define CTRL_DISABLED				2			//  コントロール無効

#define CTRL_CHECK_OFF				0			//  チェックなし
#define CTRL_CHECK_ON				1			//  チェックあり

// ---------------------------------------------------
// タブの種類（親）タブ整列左から
// ---------------------------------------------------
#define TAB_MAIN					0			// 一般
#define TAB_LANG					1			// 文字属性
#define TAB_BACKCOLOR				2			// 背景
#define TAB_PAD						3			// 入力パッド
#define TAB_OUTLINE					4			// 周辺枠
#define TAB_LIMIT					5			// 入力上下限
#define TAB_UD						6			// 上下限監視
#define TAB_FOCUS					7			// フォーカス
#define TAB_FLICKER					8			// フリッカ
#define TAB_EXEC					9			// 書き込み確認
#define TAB_PASSWORD				10			// パスワード
#define TAB_FLAG					11			// 制御フラグ
#define TAB_MACRO					12			// マクロ
#define TAB_SIZE					13			// 位置とサイズ
#define TAB_HOTKEY					14			// ホットキー

// ---------------------------------------------------
// タブの種類（高度な設定）
// ---------------------------------------------------
#if 0		// USR,ID以外はmain tabへ
#define TAB_SUB_STR					0			// 文字列情報
#define TAB_SUB_USR					1			// ユーザ情報
#define TAB_SUB_ID					2			// ＩＤ情報
#define TAB_SUB_OUTLINE				3			// 周辺枠
#define TAB_SUB_SET					4			// 設定通知
#endif
#define TAB_SUB_USR					0			// ユーザ情報
#define TAB_SUB_ID					1			// ＩＤ情報

// アドレス変換許可
#define CHECK_TYPE_1 (IPSSCHK_CB | IPSSCHK_CW | IPSSCHK_LD | IPSSCHK_SB | IPSSCHK_SW)
#define CHECK_TYPE_2 (IPSSCHK_CWL | IPSSCHK_SWL | IPSSCHK_LDL)
#define CHECK_TYPE_3 (IPSSCHK_CW | IPSSCHK_LD | IPSSCHK_SW)

#define IDS_ERROR_XXX				-1			// エラーなし

#define PANEL_MAX_ID				9999		// ＩＤ最大番号

#define NUM_STRING_MAX				32			// 数値文字列最大長

//#define MY_VERSION			201
#define MY_VERSION			301

// [NSV6.1]拡張情報用構造体
typedef struct _PANEL_NUM_OPTION {
	WORD	wStructSize;						// PANEL_LAMP_BIT_OPTION構造体のｻｲｽﾞ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nCompMacro		:1;			// 数値比較マクロ有無0:無し 1:有り
	unsigned short	nSameMacro		:1;			// 数値 = 設定値時マクロ有無0:無し 1:有り
	unsigned short	nUpMacro		:1;			// 数値 > 設定値時マクロ有無0:無し 1:有り
	unsigned short	nDownMacro		:1;			// 数値 < 設定値時マクロ有無0:無し 1:有り
	unsigned short	nSameMacroExec	:1;			// 数値 = 設定値時マクロ実行フラグ 0:無し 1:有り(RUN専用)
	unsigned short	nUpMacroExec	:1;			// 数値 > 設定値時マクロ実行フラグ 0:無し 1:有り(RUN専用)
	unsigned short	nDownMacroExec	:1;			// 数値 < 設定値時マクロ実行フラグ 0:無し 1:有り(RUN専用)
	unsigned short	xxx				:9;			// 予約領域
#else /* SH系 (上位から)*/
	unsigned short	xxx				:9;			// 予約領域
	unsigned short	nDownMacroExec	:1;			// 数値 < 設定値時マクロ実行フラグ 0:無し 1:有り(RUN専用)
	unsigned short	nUpMacroExec	:1;			// 数値 > 設定値時マクロ実行フラグ 0:無し 1:有り(RUN専用)
	unsigned short	nSameMacroExec	:1;			// 数値 = 設定値時マクロ実行フラグ 0:無し 1:有り(RUN専用)
	unsigned short	nDownMacro		:1;			// 数値 < 設定値時マクロ有無0:無し 1:有り
	unsigned short	nUpMacro		:1;			// 数値 > 設定値時マクロ有無0:無し 1:有り
	unsigned short	nSameMacro		:1;			// 数値 = 設定値時マクロ有無0:無し 1:有り
	unsigned short	nCompMacro		:1;			// 数値比較マクロ有無0:無し 1:有り
#endif /* CPU_BIGEND */
	ADDRESS_NUM	addressValue;					//	設定値
	IPSS_MACRO	dOptMacro[3][2];				// 数値 = 設定値時[1][]:数値 > 設定値時[2][]:数値 < 設定値時マクロ[][0]:Text、[][1]:Object
} PANEL_NUM_OPTION, *PPANEL_NUM_OPTION;

// ---------------------------------------------------
//  数値表示動画構造体(BLDR) 
// ---------------------------------------------------
typedef struct _PANEL_NUM {
	ADDRESS_NUM addressData;					//  表示データ用 
	ADDRESS_NUM addressCtrlInput;				//  制御：入力用 
	ADDRESS_NUM addressCtrlDisp;				//  制御：表示用 
	ADDRESS_NUM addressUnit;					//  単位データ用 
	ADDRESS_NUM addressUpper;					//  表示上限値 
	ADDRESS_NUM addressUnder;					//  表示下限値 
	ADDRESS_NUM addressInpUpper;				//  入力上限値 
	ADDRESS_NUM addressInpUnder;				//  入力下限値 
	NUM_NUM numProp;							//  倍率用 
	NUM_NUM numOfst;							//  オフセット用 
	BYTE bOverFoColor;							//  表示上限以上の文字色 
	BYTE bUnderFoColor;							//  表示下限以下の文字色 
	unsigned short nDraw		:1;				//  1:塗潰し 
	unsigned short nEdgef		:1;				//  1:枠表示 0:枠非表示 (Ver1 と逆にする) 
	unsigned short nBkColor		:8;				//  背景の色(塗潰し時) 
//	unsigned short yyy			:6;				//  予約（０固定）
	unsigned short nDataType	:5;				//  格納形式(RUNでは使用しなくてOK)
												//< 2003.02.25 mod by V4.0追加機能改善
    unsigned short nEchoBack	:1;             //< *エコバックフラグ(0:しない／1:する)
	unsigned short nUpperFg 	:1;				//  1:表示上限以上で色変更
	unsigned short nUnderFg 	:1;				//  1:表示下限以下で色変更
	unsigned short nCardinal	:4;				//  基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN BCDS1の時も1))
	unsigned short nInt			:4;				//  整数部桁数
	unsigned short nDec			:4;				//  小数部桁数
	unsigned short nConf		:1;				//  1:書込確認DIALOG表示 
	unsigned short nInpUpperFg	:1;				//  1:入力上限チェックする 
	unsigned short nInpUnderFg	:1;				//  1:入力下限チェックする 
	unsigned short nLang		:8;				//  言語数 
	unsigned short nSign		:1;				//  符号有無(0:無し 1:付き)
	unsigned short nType		:3;				//  数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
												//			(5:OCT/BIN(short) 6:OCT/BIN(long))
	unsigned short nComma		:1;				//  1:コンマ表記する
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDispAll	:1;			//  Ver5 表示/非表示(数値部品全体)B接点(0:ON時 1:OFF時)
	PPANEL_CAPTION2 pCaption;					//  銘板情報へのポインタ 
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//  ユーザ部品名称 
#else
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];	//  ユーザ部品名称 
#endif
	DWORD dwUserDataSize;						//  ユーザデータサイズ
    void *pvUserData;							//  ユーザデータポインタ

//	VER2	--->

	ADDRESS_NUM addressFlicker;					//  フリッカ開始タイミングﾞ 
	ADDRESS_NUM addressBkColor;					//  背景色
	ADDRESS_NUM addressCtrlValid;				//  有効／無効
	ADDRESS_NUM addressOutline;					//  周辺枠指定
	ADDRESS_NUM addressNotice;					//  設定通知
	ADDRESS_NUM addressNumCol;					//  文字色指定用アドレス
	WORD wXpos;									//  仮想キー表示位置X座標
	WORD wYpos;									//  仮想キー表示位置Y座標
	WORD wUnitNo;								//  単位とスケールＮｏ
	WORD wFlickerIndex;							//  フリッカ番号
	WORD wInputNo;								//  NSV5:入力ﾌｫｰｶｽ移動順序(キー番号から変更)
	WORD wMessageNo;							//  書き込み確認用メッセージＮｏ
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下 
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOverBkColor;							//  上限オーバ時の背景色
	BYTE bUnderBkColor;							//  下限オーバ時の背景色
	BYTE bPasswordNo;							//  パスワード番号
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	unsigned short nNumCol			:1;			//  1:文字色を間接指定する
	unsigned short nConfType		:1;			//  書き込み確認DIALOGのタイプ(0:standard,1:appoint)
	unsigned short nUnit			:1;			//  1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nLargePad		:1;			//  1:大きい入力パッド使用する
	unsigned short nBkColorInd		:1;			//  1:背景色アドレス間接指定する
	unsigned short nFocusType		:1;			//  1:フォーカス移動時に入力確定する
	unsigned short nOutline			:1;			//  1:指定アドレスON/OFFで周辺枠を凹凸させる
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
	unsigned short nFlickerType		:4;			//  フリッカタイプ
    unsigned short nOption			:1;			//  [NSV6.1]1:拡張情報有無フラグ
    unsigned short nDmy1			:3;

	unsigned short nKeyPos			:5;			//  仮想キー表示位置
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nUnitCheck		:1;			//  1 : 上下限範囲はスケール変換後の値に対して実施
	unsigned short nZeroSuppress	:1;			//	1 : 0を桁数までつける
	unsigned short nKetaMask		:1;			//  指定桁以上無視する(1:無視する)
//	VER2	<---
//  VER3 -->
	unsigned short nMacroClick		:1;			//  クリック時のマクロ有り無し
	unsigned short nMacroBeforeWrite:1;			//  数値書込み前のマクロ有り無し

	unsigned short nMacroAfterWrite :1;			//  数値書込み後のマクロ有り無し
	unsigned short nMacroChange		:1;			//  値変化時のマクロ有り無し
	unsigned short nOpenPopup		:1;			//  1:Popup Windowを開く
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nTempInput		:1;			//  NSV6 ﾃﾝﾎﾟﾗﾘ入力有無(0:無 1:有)
    unsigned short nDmy2:11;
	IPSS_MACRO dMacro[4][2];					// [0][*] Click  [1][*] before write [2][*] after write [3][*] change  [*][0] Text [*][1] Obj
	short nPopupPage;							// Popup Window No.
	ADDRESS_NUM addressCtrlDispNum;				// 数値部の表示非表示間接指定 V3.01
	PPANEL_NUM_OPTION pOption;					//  拡張情報ポインタ
												//	このポインタはVer6.1で追加した.バージョンの互換性を保つためにファイル保存は行わない.
												//　ファイル読み出し,書き出しは sizeof( PANEL_NUM ) - sizeof( PPANEL_NUM_OPTION ) で行うこと.
//  VER3 <--
} PANEL_NUM, *PPANEL_NUM;

typedef struct _PANEL_NUM_RUN {
	ADDRESS_NUM addressData;					//  表示データ用 
	ADDRESS_NUM addressCtrlInput;				//  制御：入力用 
	ADDRESS_NUM addressCtrlDisp;				//  制御：表示用 
	ADDRESS_NUM addressUnit;					//  単位データ用 
	ADDRESS_NUM addressUpper;					//  表示上限値 
	ADDRESS_NUM addressUnder;					//  表示下限値 
	ADDRESS_NUM addressInpUpper;				//  入力上限値 
	ADDRESS_NUM addressInpUnder;				//  入力下限値 
	NUM_NUM numProp;							//  倍率用 (未使用）
	NUM_NUM numOfst;							//  オフセット用 （未使用）
	BYTE bOverFoColor;							//  表示上限以上の文字色 
	BYTE bUnderFoColor;							//  表示下限以下の文字色 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDraw		:1;				//  1:塗潰し 
	unsigned short nEdgef		:1;				//  1:枠表示 0:枠非表示 (Ver1 と逆にする) 
	unsigned short nBkColor		:8;				//  背景の色(塗潰し時) 
//	unsigned short yyy			:6;				//  予約（０固定）
	unsigned short nDataType	:5;				//  格納形式(RUNでは使用しなくてOK)
												//< 2003.02.25 mod by V4.0追加機能改善
    unsigned short nEchoBack	:1;             //< *エコバックフラグ(0:しない／1:する)
	unsigned short nUpperFg 	:1;				//  1:表示上限以上で色変更
	unsigned short nUnderFg 	:1;				//  1:表示下限以下で色変更
	unsigned short nCardinal	:4;				//  基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN))
	unsigned short nInt			:4;				//  整数部桁数
	unsigned short nDec			:4;				//  小数部桁数
	unsigned short nConf		:1;				//  1:書込確認DIALOG表示 
	unsigned short nInpUpperFg	:1;				//  1:入力上限チェックする 
	unsigned short nInpUnderFg	:1;				//  1:入力下限チェックする 
	unsigned short nLang		:8;				//  言語数 
	unsigned short nSign		:1;				//  符号有無(0:無し 1:付き)
	unsigned short nType		:3;				//  数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
												//			(5:OCT/BIN(short) 6:OCT/BIN(long))
	unsigned short nComma		:1;				//  1:コンマ表記する
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDispAll	:1;			//  Ver5 表示/非表示(数値部品全体)B接点(0:ON時 1:OFF時)
#else /* SH系 (上位から)*/
												//< 2003.02.25 mod by V4.0追加機能改善
    unsigned short nEchoBack	:1;             //< *エコバックフラグ(0:しない／1:する)
	unsigned short nDataType	:5;				//  格納形式(RUNでは使用しなくてOK)
	unsigned short nBkColor		:8;				//  背景の色(塗潰し時) 
	unsigned short nEdgef		:1;				//  1:枠表示 0:枠非表示 (Ver1 と逆にする) 
	unsigned short nDraw		:1;				//  1:塗潰し 
	unsigned short nInpUpperFg	:1;				//  1:入力上限チェックする 
	unsigned short nConf		:1;				//  1:書込確認DIALOG表示 
	unsigned short nDec			:4;				//  小数部桁数
	unsigned short nInt			:4;				//  整数部桁数
	unsigned short nCardinal	:4;				//  基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN))
	unsigned short nUnderFg 	:1;				//  1:表示下限以下で色変更
	unsigned short nUpperFg 	:1;				//  1:表示上限以上で色変更
	unsigned short nIndirectDispAll	:1;			//  Ver5 表示/非表示(数値部品全体)B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nComma		:1;				//  1:コンマ表記する
	unsigned short nType		:3;				//  数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
	unsigned short nSign		:1;				//  符号有無(0:無し 1:付き)
	unsigned short nLang		:8;				//  言語数
	unsigned short nInpUnderFg	:1;				//  1:入力下限チェックする
#endif /* CPU_BIGEND */
	PPANEL_CAPTION2 pCaption;					//  銘板情報へのポインタ
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//  ユーザ部品名称
	DWORD dwUserDataSize;						//  ユーザデータサイズ
    void *pvUserData;							//  ユーザデータポインタ

	// ここからVER1のRUN情報
	NUM_NUM_RUN numrData;						//  表示データ用 
	NUM_NUM_RUN numrCtrlInput;					//  制御：入力用 
	NUM_NUM_RUN numrCtrlDisp;					//  制御：表示用 
	NUM_NUM_RUN numrUnit;						//  単位データ用 
	NUM_NUM_RUN numrUpper;						//  表示上限値 
	NUM_NUM_RUN numrUnder;						//  表示下限値 
	NUM_NUM_RUN numrInpUpper;					//  入力上限値 
	NUM_NUM_RUN numrInpUnder;					//  入力下限値 
	TCHAR *pszInput;							//  入力文字列
	struct _PANEL_UNIT *ppuUnit;				//	単位データ

	// ここからVER2のBLDR情報
	ADDRESS_NUM addressFlicker;					//  フリッカ開始タイミングﾞ 
	ADDRESS_NUM addressBkColor;					//  背景色
	ADDRESS_NUM addressCtrlValid;				//  有効／無効-> Ver3では数値部の表示非表示間接指定
	ADDRESS_NUM addressOutline;					//  周辺枠指定
	ADDRESS_NUM addressNotice;					//  設定通知
	ADDRESS_NUM addressNumCol;					//  文字色指定用アドレス
	WORD wXpos;									//  仮想キー表示位置X座標
	WORD wYpos;									//  仮想キー表示位置Y座標
	WORD wUnitNo;								//  単位とスケールＮｏ
	WORD wFlickerIndex;							//  フリッカ番号
	WORD wInputNo;								//  NSV5:入力ﾌｫｰｶｽ移動順序(キー番号から変更)
	WORD wMessageNo;							//  書き込み確認用メッセージＮｏ
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOverBkColor;							//  上限オーバ時の背景色
	BYTE bUnderBkColor;							//  下限オーバ時の背景色
	BYTE bPasswordNo;							//  パスワード番号
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nNumCol			:1;			//  1:文字色を間接指定する
	unsigned short nConfType		:1;			//  書き込み確認DIALOGのタイプ(0:standard,1:appoint)
	unsigned short nUnit			:1;			//  1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nLargePad		:1;			//  1:大きい入力パッド使用する
	unsigned short nBkColorInd		:1;			//  1:背景色アドレス間接指定する
	unsigned short nFocusType		:1;			//  1:フォーカス移動時に入力確定する
	unsigned short nOutline			:1;			//  1:指定アドレスON/OFFで周辺枠を凹凸させる
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
	unsigned short nFlickerType		:4;			//  フリッカタイプ
    unsigned short nOption			:1;			//  [NSV6.1]1:拡張情報あり
    unsigned short nDmy1			:3;			//  予約

	unsigned short nKeyPos			:5;			//  仮想キー表示位置
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nUnitCheck		:1;			//  1 : 上下限範囲はスケール変換後の値に対して実施
	unsigned short nZeroSuppress	:1;			//	1 : 0を桁数までつける
	unsigned short nKetaMask		:1;			//  指定桁以上無視する(1:無視する)
// VER3 -->
	unsigned short nMacroClick		:1;			//  クリック時のマクロ有り無し
	unsigned short nMacroBeforeWrite:1;			//  数値書込み前のマクロ有り無し

	unsigned short nMacroAfterWrite :1;			//  数値書込み後のマクロ有り無し
	unsigned short nMacroChange		:1;			//  値変化時のマクロ有り無し
	unsigned short nOpenPopup		:1;			//  1:Popup Windowを開く
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nTempInput		:1;			//  NSV6 ﾃﾝﾎﾟﾗﾘ入力有無(0:無 1:有)
	unsigned short nLimitOtherInput :4;			//	入力制限 0:制限しない, 1:機能部品からの入力禁止, 2:BCRからの入力禁止 [NSV830]
	unsigned short nType2:5;					//  <NSV8.4以降>数値の型(格納形式):nTypeが3ビット幅で不足するので拡張
	unsigned short nLimitType		:1; 		//	上下限値の種別(0:直値;1:現在値との差)[NS] 2014.09.18 入力上下限の改善対応
	unsigned short nDmy2			:1;			//  RUNと同じに設定 2004/04/12 ﾃﾝﾎﾟﾗﾘ入力部品使用の有無 2004/04/12
#else /* SH系 (上位から)*/
    unsigned short nDmy1			:3;			//  予約
    unsigned short nOption			:1;			//  [NSV6.1]1:拡張情報あり
	unsigned short nFlickerType		:4;			//  フリッカタイプ
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
	unsigned short nOutline			:1;			//  1:指定アドレスON/OFFで周辺枠を凹凸させる
	unsigned short nFocusType		:1;			//  1:フォーカス移動時に入力確定する
	unsigned short nBkColorInd		:1;			//  1:背景色アドレス間接指定する
	unsigned short nLargePad		:1;			//  1:大きい入力パッド使用する
	unsigned short nUnit			:1;			//  1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nConfType		:1;			//  書き込み確認DIALOGのタイプ(0:standard,1:appoint)
	unsigned short nNumCol			:1;			//  1:文字色を間接指定する

	unsigned short nMacroBeforeWrite:1;			//  数値書込み前のマクロ有り無し
	unsigned short nMacroClick		:1;			//  クリック時のマクロ有り無し
	unsigned short nKetaMask		:1;			//  指定桁以上無視する(1:無視する)
	unsigned short nZeroSuppress	:1;			//	1 : 0を桁数までつける
	unsigned short nUnitCheck		:1;			//  1 : 上下限範囲はスケール変換後の値に対して実施
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nKeyPos			:5;			//  仮想キー表示位置

	// nBitFld6
	unsigned short nDmy2			:1;			//  RUNと同じに設定 2004/04/12 ﾃﾝﾎﾟﾗﾘ入力部品使用の有無 2004/04/12
	unsigned short nLimitType		:1; 		//	上下限値の種別(0:直値;1:現在値との差)[NS] 2014.09.18 入力上下限の改善対応
	unsigned short nType2:5;					//  <NSV8.4以降>数値の型(格納形式):nTypeが3ビット幅で不足するので拡張
	unsigned short nLimitOtherInput :4;			//	入力制限 0:制限しない, 1:機能部品からの入力禁止, 2:BCRからの入力禁止 [NSV830]
	unsigned short nTempInput		:1;			//  NSV6 ﾃﾝﾎﾟﾗﾘ入力有無(0:無 1:有)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOpenPopup		:1;			//  1:Popup Windowを開く
	unsigned short nMacroChange		:1;			//  値変化時のマクロ有り無し
	unsigned short nMacroAfterWrite :1;			//  数値書込み後のマクロ有り無し
#endif /* CPU_BIGEND */
	IPSS_MACRO dMacro[4][2];					// [0][*] Click  [1][*] before write [2][*] after write [3][*] change  [*][0] Text [*][1] Obj
	short nPopupPage;							// Popup Window No.
	ADDRESS_NUM addressCtrlDispNum;				// 数値部の表示非表示間接指定 V3.01
// VER3 <--

	// ここからVER2のRUN情報
	NUM_NUM_RUN numrFlicker;					//  フリッカ開始タイミングﾞ 
	NUM_NUM_RUN numrBkColor;					//  背景色
	NUM_NUM_RUN numrCtrlValid;					//  有効／無効
	NUM_NUM_RUN numrCtrlDispNum;				//  数値部の表示非表示間接指定
	NUM_NUM_RUN numrOutline;					//  周辺枠指定
	NUM_NUM_RUN numrNotice;						//  設定通知
	NUM_NUM_RUN numrNumCol;						//  文字色指定用アドレス
    unsigned short nChanged	:1;					//  1:モニタ値が変更された
    unsigned short nOverlap	:2;					//  1:自分が消えたので再描画しない
												//    1=描画しない、2=重なり描画終了
    unsigned short nDisp	:1;					//  1:表示中
    unsigned short nBlink	:1;					//  1:
	unsigned short nNotDisped:1;				//  1:表示されなかった 0:表示された
	unsigned short nChangeFactor:2;
	unsigned short nValidInput:1;				//  [NSV6]1:値表示有効 0:無効
	unsigned short bFlickerIn:3;				//  [NSV700]フリッカタイプ
	unsigned short bNumDisp	:1;					//  [NSV810]数値表示描画有無フラグ(0:未表示/1:表示済み)
	unsigned short zzz1		:3;					//  予約
	short *nFontNum;
	short nBeforeColor;
#ifdef _LINUX
	unsigned short nStartInput	:1;				//  [NSV6]数値入力開始フラグ
	unsigned short NS_Dmy		:15;			//  [NSV6]予約
#endif

	// [NSV6.1]YKK対応向けに追加
	PPANEL_NUM_OPTION	pOption;					// 拡張情報

} PANEL_NUM_RUN, *PPANEL_NUM_RUN;

typedef struct _PANEL_NUM_V2 {
	ADDRESS_NUM addressData;					//  表示データ用 
	ADDRESS_NUM addressCtrlInput;				//  制御：入力用 
	ADDRESS_NUM addressCtrlDisp;				//  制御：表示用 
	ADDRESS_NUM addressUnit;					//  単位データ用 
	ADDRESS_NUM addressUpper;					//  表示上限値 
	ADDRESS_NUM addressUnder;					//  表示下限値 
	ADDRESS_NUM addressInpUpper;				//  入力上限値 
	ADDRESS_NUM addressInpUnder;				//  入力下限値 
	NUM_NUM numProp;							//  倍率用 
	NUM_NUM numOfst;							//  オフセット用 
	BYTE bOverFoColor;							//  表示上限以上の文字色 
	BYTE bUnderFoColor;							//  表示下限以下の文字色 
	unsigned short nDraw		:1;				//  1:塗潰し 
	unsigned short nEdgef		:1;				//  1:枠表示 0:枠非表示 (Ver1 と逆にする) 
	unsigned short nBkColor		:8;				//  背景の色(塗潰し時) 
//	unsigned short yyy			:6;				//  予約（０固定）
	unsigned short nDataType	:5;				//  格納形式(RUNでは使用しなくてOK)
	unsigned short yyy			:1;				//  予約（０固定）
	unsigned short nUpperFg 	:1;				//  1:表示上限以上で色変更
	unsigned short nUnderFg 	:1;				//  1:表示下限以下で色変更
	unsigned short nCardinal	:4;				//  基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN))
	unsigned short nInt			:4;				//  整数部桁数
	unsigned short nDec			:4;				//  小数部桁数
	unsigned short nConf		:1;				//  1:書込確認DIALOG表示 
	unsigned short nInpUpperFg	:1;				//  1:入力上限チェックする 
	unsigned short nInpUnderFg	:1;				//  1:入力下限チェックする 
	unsigned short nLang		:8;				//  言語数 
	unsigned short nSign		:1;				//  符号有無(0:無し 1:付き)
	unsigned short nType		:3;				//  数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
												//			(5:OCT/BIN(short) 6:OCT/BIN(long))
	unsigned short nComma		:1;				//  1:コンマ表記する
	unsigned short xxx			:2;				//  予約（０固定）
	PPANEL_CAPTION2 pCaption;					//  銘板情報へのポインタ 
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//  ユーザ部品名称 
#else
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];	//  ユーザ部品名称 
#endif
	DWORD dwUserDataSize;						//  ユーザデータサイズ
    void *pvUserData;							//  ユーザデータポインタ

//	VER2	--->

	ADDRESS_NUM addressFlicker;					//  フリッカ開始タイミングﾞ 
	ADDRESS_NUM addressBkColor;					//  背景色
	ADDRESS_NUM addressCtrlValid;				//  有効／無効
	ADDRESS_NUM addressOutline;					//  周辺枠指定
	ADDRESS_NUM addressNotice;					//  設定通知
	ADDRESS_NUM addressNumCol;					//  文字色指定用アドレス
	WORD wXpos;									//  仮想キー表示位置X座標
	WORD wYpos;									//  仮想キー表示位置Y座標
	WORD wUnitNo;								//  単位とスケールＮｏ
	WORD wFlickerIndex;							//  フリッカ番号
	WORD wKey;									//  キー番号
	WORD wMessageNo;							//  書き込み確認用メッセージＮｏ
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下 
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOverBkColor;							//  上限オーバ時の背景色
	BYTE bUnderBkColor;							//  下限オーバ時の背景色
	BYTE bPasswordNo;							//  パスワード番号
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	unsigned short nNumCol			:1;			//  1:文字色を間接指定する
	unsigned short nConfType		:1;			//  書き込み確認DIALOGのタイプ(0:standard,1:appoint)
	unsigned short nUnit			:1;			//  1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nLargePad		:1;			//  1:大きい入力パッド使用する
	unsigned short nBkColorInd		:1;			//  1:背景色アドレス間接指定する
	unsigned short nFocusType		:1;			//  1:フォーカス移動時に入力確定する
	unsigned short nOutline			:1;			//  1:指定アドレスON/OFFで周辺枠を凹凸させる
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
	unsigned short nFlickerType		:4;			//  フリッカタイプ
    unsigned short nDmy1:4;
	unsigned short nKeyPos			:5;			//  仮想キー表示位置
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nUnitCheck		:1;			//  1 : 上下限範囲はスケール変換後の値に対して実施
	unsigned short nZeroSuppress	:1;			//	1 : 0を桁数までつける
    unsigned short nDmy2:3;
	unsigned short nKetaMask		:1;			//  指定桁以上無視する(1:無視する)
	unsigned short zzz				:6;			//  予約（０固定）
    unsigned short nDmy3:9;
//	VER2	<---
} PANEL_NUM_V2, *PPANEL_NUM_V2;


/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_NUM_END {
	ADDRESS_NUM addressData;					//  表示データ用 
	ADDRESS_NUM addressCtrlInput;				//  制御：入力用 
	ADDRESS_NUM addressCtrlDisp;				//  制御：表示用 
	ADDRESS_NUM addressUnit;					//  単位データ用 
	ADDRESS_NUM addressUpper;					//  表示上限値 
	ADDRESS_NUM addressUnder;					//  表示下限値 
	ADDRESS_NUM addressInpUpper;				//  入力上限値 
	ADDRESS_NUM addressInpUnder;				//  入力下限値 
	NUM_NUM numProp;							//  倍率用 
	NUM_NUM numOfst;							//  オフセット用 
	BYTE bOverFoColor;							//  表示上限以上の文字色 
	BYTE bUnderFoColor;							//  表示下限以下の文字色 
	short	nBitFld1;
	short	nBitFld2;
	short	nBitFld3;
	PPANEL_CAPTION2 pCaption;					//  銘板情報へのポインタ 
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//  ユーザ部品名称 
#else
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];	//  ユーザ部品名称 
#endif
	DWORD dwUserDataSize;						//  ユーザデータサイズ
    void *pvUserData;							//  ユーザデータポインタ

//	VER2	--->

	ADDRESS_NUM addressFlicker;					//  フリッカ開始タイミングﾞ 
	ADDRESS_NUM addressBkColor;					//  背景色
	ADDRESS_NUM addressCtrlValid;				//  有効／無効
	ADDRESS_NUM addressOutline;					//  周辺枠指定
	ADDRESS_NUM addressNotice;					//  設定通知
	ADDRESS_NUM addressNumCol;					//  文字色指定用アドレス
	WORD wXpos;									//  仮想キー表示位置X座標
	WORD wYpos;									//  仮想キー表示位置Y座標
	WORD wUnitNo;								//  単位とスケールＮｏ
	WORD wFlickerIndex;							//  フリッカ番号
	WORD wInputNo;								//  NSV5:入力ﾌｫｰｶｽ移動順序(キー番号から変更)
	WORD wMessageNo;							//  書き込み確認用メッセージＮｏ
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下 
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOverBkColor;							//  上限オーバ時の背景色
	BYTE bUnderBkColor;							//  下限オーバ時の背景色
	BYTE bPasswordNo;							//  パスワード番号
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	short	nBitFld4;
	short	nBitFld5;
	short	nBitFld6;
//	VER2	<---
	IPSS_MACRO dMacro[4][2];					// [0][*] Click  [1][*] before write [2][*] after write [3][*] change  [*][0] Text [*][1] Obj
	short nPopupPage;							// Popup Window No.
	ADDRESS_NUM addressCtrlDispNum;				// 数値部の表示非表示間接指定 V3.01
//  VER3 <--
	// [NSV6.1]YKK対応向けに追加
	PPANEL_NUM_OPTION	pOption;					// 拡張情報
} PANEL_NUM_END, *PPANEL_NUM_END;

// NSV6.1:拡張情報用エンディアン変換
typedef struct _PANEL_NUM_OPTION_END {
	WORD	wStructSize;
	short	nBitFld1;
	ADDRESS_NUM addressValue;					//  設定値
	IPSS_MACRO dOptMacro[3][2];					// [0][*] ==  [1][*] > [2][*] < change  [*][0] Text [*][1] Obj
} PANEL_NUM_OPTION_END, *PPANEL_NUM_OPTION_END;

#define NUM_IS_BCD( type )   ( type == NUM_SIZE_BCD_BYTE || type == NUM_SIZE_BCD_SHORT || type == NUM_SIZE_BCD_LONG || type == NUM_SIZE_BCD_LLONG )
#define NUM_IS_OB( type )    ( type == NUM_SIZE_OB_BYTE  || type == NUM_SIZE_OB_SHORT  || type == NUM_SIZE_OB_LONG  || type == NUM_SIZE_OB_LLONG )
#define NUM_IS_BIN( type )   ( type == NUM_SIZE_BYTE     || type == NUM_SIZE_SHORT     || type == NUM_SIZE_LONG     || type == NUM_SIZE_LLONG )
#define NUM_IS_FLOAT( type ) ( type == NUM_SIZE_FLOAT    || type == NUM_SIZE_DOUBLE )

int NUM_NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal);
int NUM_NumNumberFromString(void *pHandle, PPANEL_NUM_RUN ppNR,_TCHAR *pszStringInp,PNUM_NUM numInp);
void GetRangeString(void *pHandle,int nSel,TCHAR *szBuf,PPANEL_NUM_RUN ppNR);
double DDataLimitChange ( void *pHandle, int nSel, double dVal );/* [NS] 2014.09.25 入力上下限の改善対応 */
unsigned short NUM_nType( void* pHandle, PPANEL_NUM_RUN ppNR );
#pragma pack()

