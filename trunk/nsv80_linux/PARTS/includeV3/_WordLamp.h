#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#pragma pack(2)

// ---------------------------------------------------
//  ランプ
// ---------------------------------------------------
// ランプタイプ
#define LAMP_TYPE_OVAL_1			0			//  丸形１重
#define LAMP_TYPE_RECT_1			1			//  矩形１重
#define LAMP_TYPE_OVAL_2			2			//  丸形２重
#define LAMP_TYPE_RECT_2			3			//  矩形２重
#define LAMP_TYPE_IMAGE				4			//  丸形２重

// ランプ色タイプ
#define LAMP_TYPE_NORMAL			0			//  通常色変更
#define LAMP_TYPE_ADDRESS			1			//  間接指定

// 表示／非表示
#define LAMP_VISIBLE				0			//  表示
#define LAMP_INVISIBLE				1			//  非表示
#define LAMP_ADDRESS				2			//  アドレス指定

// その他
#define LAMP_COLORS					10			//  色数
#define LAMP_MAX_OUTLINE_SIZE		16			//  枠のサイズ

// 色番号
#define LAMP_COLOR1					0x0001		//  色1
#define LAMP_COLOR2					0x0002		//  色2
#define LAMP_COLOR3					0x0004		//  色3
#define LAMP_COLOR4					0x0008		//  色4
#define LAMP_COLOR5					0x0016		//  色5
#define LAMP_COLOR6					0x0032		//  色6
#define LAMP_COLOR7					0x0064		//  色7
#define LAMP_COLOR8					0x0128		//  色8
#define LAMP_COLOR9					0x0256		//  色9
#define LAMP_COLOR10				0x0512		//  色10

#define STRING_MAX_FILE				256			//  ファイル最大文字数

//  ==== 銘板 ====
#define CAPTION_ATTR_CENTER			0			//  中央
#define CAPTION_ATTR_TOP			1			//  上寄せ
#define CAPTION_ATTR_BOTTOM			2			//  下
#define CAPTION_ATTR_LEFT			1			//  左
#define CAPTION_ATTR_RIGHT			2			//  右

// ---------------------------------------------------
// フォント
// ---------------------------------------------------
#define FONT_STYLE_NORMAL			0x0000		//  標準
#define FONT_STYLE_ITALIC			0x0001		//  斜体
#define FONT_STYLE_BOLD				0x0002		//  太字

// ---------------------------------------------------
// フリッカ
// ---------------------------------------------------
#define BLINK_NUM					10			//  フリッカ種類
#define BLINK_SPEED_LEVEL			10			//  フリッカ速度の段階数

#define IDS_FLICKER_0				_T("ﾌﾘｯｶなし")
#define IDS_FLICKER_1				_T("ﾌﾘｯｶNO.1")
#define IDS_FLICKER_2				_T("ﾌﾘｯｶNO.2")
#define IDS_FLICKER_3				_T("ﾌﾘｯｶNO.3")
#define IDS_FLICKER_4				_T("ﾌﾘｯｶNO.4")
#define IDS_FLICKER_5				_T("ﾌﾘｯｶNO.5")
#define IDS_FLICKER_6				_T("ﾌﾘｯｶNO.6")
#define IDS_FLICKER_7				_T("ﾌﾘｯｶNO.7")
#define IDS_FLICKER_8				_T("ﾌﾘｯｶNO.8")
#define IDS_FLICKER_9				_T("ﾌﾘｯｶNO.9")
#define IDS_FLICKER_10				_T("ﾌﾘｯｶNO.10")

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
#define TAB_COLOR		 			1			// 色
#define TAB_LABEL					2			// 銘板
#define TAB_FLICKER					3			// フリッカ
#define TAB_OUTLINE					4			// 周辺枠
#define TAB_FLAG					5			// 制御フラグ
#define TAB_MACRO					6
#define TAB_SIZE					7

// ---------------------------------------------------
// タブの種類（高度な設定）
// ---------------------------------------------------
#define TAB_SUB_STR					0			// 文字列情報
#define TAB_SUB_USR					1			// ユーザ情報
#define TAB_SUB_ID					2			// ＩＤ情報

// 文字タイプ
#define TYPE_UNICODE				0			// UNICODE
#define TYPE_MBYTE					1			// マルチバイト

#define CHECK_TYPE1 IPSSCHK_CB | IPSSCHK_CW | IPSSCHK_LD | IPSSCHK_SB | IPSSCHK_SW

#define IDS_ERROR_XXX				-1			// エラーなし

#define PANEL_MAX_ID				9999		// ＩＤ最大番号

#define MY_VERSION	300

#if 0
// 銘板間接指定用アドレス
typedef struct _PANEL_SUBCAPTION {
	unsigned short nString	:1;					// 文字列の間接指定
	unsigned short nColor	:1;					// 文字色の間接指定
	unsigned short nStrType	:1;					// 0:UNICODE,1:ﾏﾙﾁﾊﾞｲﾄ
	unsigned short xxx		:13;				// 予約(0固定)
	TCHAR *pszFileName;							// 文字列格納ファイル名
	WORD wStrlen;								// ファイル名文字列長
	ADDRESS_NUM addressFile;					// ファイル行指定用アドレス
	ADDRESS_NUM addressColor;					// 文字色指定用アドレス
} PANEL_SUBCAPTION, *PPANEL_SUBCAPTION;

typedef struct _PANEL_SUBCAPTION_RUN {
	NUM_NUM_RUN numrFile;					// ファイル行指定用アドレス
	NUM_NUM_RUN numrColor;					// 文字色指定用アドレス
} PANEL_SUBCAPTION_RUN, *PPANEL_SUBCAPTION_RUN;
#endif

/*** ワードランプ部品拡張情報構造体 [NSV700] ***/
typedef struct _PANEL_LAMP_WORD_OPTION{
	WORD			wStructSize;			// 本構造体のサイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTxtTable:1;			// 文字列テーブル使用有無
	unsigned short	xxx:15;					// 予約
#else /* CPU__BIGEND */
	unsigned short	xxx:15;					// 予約
	unsigned short	nTxtTable:1;			// 文字列テーブル使用有無
#endif /* CPU_BIGEND */
	WORD			wTxtIndex;				// テキストテーブルのインデックス
	ADDRESS_NUM		addrTxtChange;			// テキスト切換間接指定アドレス
} PANEL_LAMP_WORD_OPTION, *PPANEL_LAMP_WORD_OPTION;

/*** ワードランプ部品拡張情報エンディアン変換用構造体 [NSV700] ***/
typedef struct _PANEL_LAMP_WORD_OPTION_END{
	WORD			wStructSize;			// 本構造体のサイズ
	short 			nBitFld;
	WORD			wTxtIndex;				// テキストテーブルのインデックス
	ADDRESS_NUM		addrTxtChange;			// テキスト切換間接指定アドレス
} PANEL_LAMP_WORD_OPTION_END, *PPANEL_LAMP_WORD_OPTION_END;


// ---------------------------------------------------
//  ワードランプ動画構造体(BLDR)
// ---------------------------------------------------
typedef struct _PANEL_LAMP_WORD {
	unsigned short nType			:4;			//  ランプタイプ
	unsigned short nLang			:8;			//  言語数
	unsigned short nFlickerType		:4;			//  フリッカタイプ
	BYTE cColor[LAMP_COLORS];					//  0:値0,1:値1....9:値9
	ADDRESS_NUM addressDisp;					//  表示用
	ADDRESS_NUM addressCtrlDisp;				//  制御：表示用
	PPANEL_CAPTION1 pCaption;					//  銘板情報へのポインタ
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//  ユーザ部品名称
#else
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];	//  ユーザ部品名称
#endif
	DWORD dwUserDataSize;						//  ユーザデータサイズ
	void *pvUserData;							//  ユーザデータポインタ

	//  ここからVER2の追加情報
	ADDRESS_NUM addressColor[LAMP_COLORS];		//  色間接指定
	ADDRESS_NUM addressFlicker;					//  フリッカ開始ﾀｲﾐﾝｸﾞ
	ADDRESS_NUM addressLabelCol;				//  文字色間接指定用アドレス
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	WORD wFlickerIndex;							//  フリッカ番号
//	WORD wCurLangIndex;								//  現在の言語インデックス
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下
#ifdef _LINUX
	BYTE bDmy1;
#endif /* _LINUX */
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nEdge			:1;			//  1:縁取の色を描く
	unsigned short nLabelCol		:1;			//  1:文字色を間接指定する
	unsigned short nBmpData			:1;			//  1:Windowsフォント使用有
	unsigned short nFontFit			:1;			//  1:自動調整有
	unsigned short nStringFile		:1;			//  1:文字列格納ﾌｧｲﾙ有
	unsigned short nCCode			:1;			//  文字コード(0=Mul, 1=Uni)
	unsigned short nOption			:1;			//  拡張情報有無 [NSV700]
	unsigned short nDmy1			:3;			//  MS-Cとその他のコンパイル違い
	unsigned short nColor			:10;		//  色の間接指定(LAMP_COLORS分)
	unsigned short nMacroChange		:1;			//	値変化時のマクロ有無
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nDmy2			:4;			//  予約
	unsigned short yyy				:13;		//  予約
	unsigned short nDmy3			:3;			//  MS-Cとその他のコンパイル違い

	//	ここからVER3の追加情報
	IPSS_MACRO dMacro[1][2];						// [0] Text [1] Obj
//#ifdef _UNICODE
//	TCHAR szImageFile[LAMP_COLORS][13];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#else
//	TCHAR szImageFile[LAMP_COLORS][26];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#endif
	WORD wFileCount;
	PPANEL_FILE pImageFile;
} PANEL_LAMP_WORD, *PPANEL_LAMP_WORD;

// ---------------------------------------------------
//  ワードランプ動画構造体(RUN)
// ---------------------------------------------------
typedef struct _PANEL_LAMP_WORD_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nType			:4;			//  ランプタイプ
	unsigned short nLang			:8;			//  言語数
	unsigned short nFlickerType		:4;			//  フリッカタイプ
#else /* SH系 (上位から)*/
	unsigned short nFlickerType		:4;			//  フリッカタイプ
	unsigned short nLang			:8;			//  言語数
	unsigned short nType			:4;			//  ランプタイプ
#endif /* CPU_BIGEND */
	BYTE cColor[LAMP_COLORS];					//  0:値0,1:値1....9:値9
	ADDRESS_NUM addressDisp;					//  表示用
	ADDRESS_NUM addressCtrlDisp;				//  制御：表示用
	PPANEL_CAPTION1 pCaption;					//  銘板情報へのポインタ
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//  ユーザ部品名称
#else
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];	//  ユーザ部品名称
#endif
	DWORD dwUserDataSize;						//  ユーザデータサイズ
	void *pvUserData;							//  ユーザデータポインタ

	//  ここからVER1のRUN情報
	NUM_NUM_RUN numrDisp;					//  表示用
	NUM_NUM_RUN numrCtrlDisp;				//  制御：表示用

	//  ここからVER2の追加情報
	ADDRESS_NUM addressColor[LAMP_COLORS];		//  色間接指定
	ADDRESS_NUM addressFlicker;					//  フリッカ開始ﾀｲﾐﾝｸﾞ
	ADDRESS_NUM addressLabelCol;				//  文字色間接指定用アドレス
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	WORD wFlickerIndex;							//  フリッカ番号
//	WORD wCurLangIndex;								//  現在の言語インデックス
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下
#ifdef _LINUX
	BYTE bDmy1;
#endif /* _LINUX */
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nEdge			:1;			//  1:縁取の色を描く
	unsigned short nLabelCol		:1;			//  1:文字色を間接指定する
	unsigned short nBmpData			:1;			//  1:Windowsフォント使用有
	unsigned short nFontFit			:1;			//  1:自動調整有
	unsigned short nStringFile		:1;			//  1:文字列格納ﾌｧｲﾙ有
	unsigned short nCCode			:1;			//  文字コード(0=Mul, 1=Uni)
	unsigned short nOption			:1;			//  拡張情報有無 [NSV700]
	unsigned short nDmy1			:3;			//  MS-Cとその他のコンパイル違い
	unsigned short nColor			:10;		//  色の間接指定(LAMP_COLORS分)
	unsigned short nMacroChange		:1;			//	値変化時のマクロ有無
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nDmy2			:4;			//  予約
	unsigned short yyy				:13;		//  予約
	unsigned short nDmy3			:3;			//  MS-Cとその他のコンパイル違い
#else /* SH系 (上位から)*/
	unsigned short nDmy1			:3;			//  MS-Cとその他のコンパイル違い
	unsigned short nOption			:1;			//  拡張情報有無 [NSV700]
	unsigned short nCCode			:1;			//  文字コード(0=Mul, 1=Uni)
	unsigned short nStringFile		:1;			//  1:文字列格納ﾌｧｲﾙ有
	unsigned short nFontFit			:1;			//  1:自動調整有
	unsigned short nBmpData			:1;			//  1:Windowsフォント使用有
	unsigned short nLabelCol		:1;			//  1:文字色を間接指定する
	unsigned short nEdge			:1;			//  1:縁取の色を描く
	unsigned short nOutlineSize		:6;			//  枠のサイズ

	unsigned short nDmy2			:4;			//  予約
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nMacroChange		:1;			//	値変化時のマクロ有無
	unsigned short nColor			:10;		//  色の間接指定(LAMP_COLORS分)

	unsigned short nDmy3			:3;			//  MS-Cとその他のコンパイル違い
	unsigned short yyy				:13;		//  予約
#endif /* CPU_BIGEND */

	// ここからVER2のRUN情報
	NUM_NUM_RUN numrColor[LAMP_COLORS];			//  色間接指定
	NUM_NUM_RUN numrFlicker;					//  フリッカ開始ﾀｲﾐﾝｸﾞ
	NUM_NUM_RUN numrLabelCol;					//  文字色間接指定用アドレス
	unsigned short nChanged	:1;					//  1:モニタ値が変更された
	unsigned short nOverlap	:2;					//  1:自分が消えたので再描画しない
												//    1=描画しない、2=重なり描画終了
    unsigned short nDisp	:1;					//  1:表示中
    unsigned short nBlink	:1;					//  1:
	unsigned short nNotDisped:1;				//  1:表示されなかった 0:表示された
	unsigned short nChangeFactor:2;				
	unsigned short bFlickerIn:3;				// [NSV700]フリッカタイプ
	unsigned short nAutoDispClear:1;			///< [NSV820] 自動復帰ありモード消去フラグ 1:消去中, 0:通常
	unsigned short zzz		:4;				//  予約
	short *nFontNum;

	IPSS_MACRO dMacro[1][2];						// [0] Text [1] Obj
//#ifdef _UNICODE
//	TCHAR szImageFile[LAMP_COLORS][13];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#else
//	TCHAR szImageFile[LAMP_COLORS][26];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#endif
	WORD wFileCount;
	PPANEL_FILE pImageFile;
	unsigned short nSpare1;
	long lSize;									///< WindowsﾌｫﾝﾄのBMPｻｲｽﾞ
	void **pTTBitmap;							///< WindowsﾌｫﾝﾄのBMPﾃﾞｰﾀﾃｰﾌﾞﾙ
	WORD wFileLen[MAX_LANGUAGE];				///< 銘板毎のﾌｧｲﾙ名の長さ
	_TCHAR **pszDisp;							///< ﾌｧｲﾙ取得文字列ﾃｰﾌﾞﾙ

	PPANEL_LAMP_WORD_OPTION	pOption;			///< 拡張情報ポインタ [NSV700]
} PANEL_LAMP_WORD_RUN, *PPANEL_LAMP_WORD_RUN;

/*****************************************************************************/
/* Endian変換 */
#if (defined CPU_BIGEND) || (defined _LINUX)
typedef struct _PANEL_LAMP_WORD_END {
	short	nBitFld1;
	BYTE cColor[LAMP_COLORS];					//  0:値0,1:値1....9:値9
	ADDRESS_NUM addressDisp;					//  表示用
	ADDRESS_NUM addressCtrlDisp;				//  制御：表示用
	PPANEL_CAPTION1 pCaption;					//  銘板情報へのポインタ
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//  ユーザ部品名称
#else
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];	//  ユーザ部品名称
#endif
	DWORD dwUserDataSize;						//  ユーザデータサイズ
	void *pvUserData;							//  ユーザデータポインタ

	//  ここからVER2の追加情報
	ADDRESS_NUM addressColor[LAMP_COLORS];		//  色間接指定
	ADDRESS_NUM addressFlicker;					//  フリッカ開始ﾀｲﾐﾝｸﾞ
	ADDRESS_NUM addressLabelCol;				//  文字色間接指定用アドレス
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	WORD wFlickerIndex;							//  フリッカ番号
//	WORD wCurLangIndex;								//  現在の言語インデックス
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下
#ifdef _LINUX
	BYTE bDmy1;
#endif /* _LINUX */
	short	nBitFld2;
	short	nBitFld3;
	short	nBitFld4;

	IPSS_MACRO dMacro[1][2];						// [0] Text [1] Obj
	WORD wFileCount;
	PPANEL_FILE pImageFile;
} PANEL_LAMP_WORD_END, *PPANEL_LAMP_WORD_END;
#endif /* CPU_BIGEND */

#pragma pack()

