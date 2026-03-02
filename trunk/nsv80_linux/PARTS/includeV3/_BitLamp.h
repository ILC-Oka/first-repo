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
#define LAMP_TYPE_IMAGE				4			//  矩形２重 

// ランプ色タイプ
#define LAMP_TYPE_NORMAL			0			//  通常色変更
#define LAMP_TYPE_ADDRESS			1			//  間接指定

// 表示／非表示
#define LAMP_VISIBLE				0			//  表示
#define LAMP_INVISIBLE				1			//  非表示
#define LAMP_ADDRESS				2			//  アドレス指定

// フリッカタイプ
#define FLICKER_CONST				0			// 常にフリッカ
#define FLICKER_ADDRESS				1			// 指定アドレスＯＮ時にフリッカ

// その他
#define LAMP_COLORS					2			//  色数 
#define LAMP_MAX_OUTLINE_SIZE		16			//  枠のサイズ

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
#define TAB_FLICKER					4			// フリッカ
#define TAB_OUTLINE					3			// 周辺枠
#define TAB_FLAG					5			// 制御フラグ
#define TAB_MACRO					6			// 制御フラグ
#define TAB_SIZE					7			// 制御フラグ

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
//  銘板指定構造体(文字列あり) 
typedef struct _PANEL_CAPTION1 {
    WORD nStrlen;                               //  銘板文字列長 
    WCHAR *pszCaption;                          //  銘板文字列へのポインタ 
    unsigned short nCaptionAttrH : 4;           //  銘板の位置 横 
    unsigned short nCaptionOfstH : 8;           //  銘板の位置 横オフセット 
    unsigned short xxx : 4;                     //  予約(0固定)
    unsigned short nCaptionAttrV : 4;           //  銘板の位置 縦 
    unsigned short nCaptionOfstV : 8;           //  銘板の位置 縦オフセット 
    unsigned short yyy : 4;                     //  予約(0固定)
    PANEL_FONT font;                            //  フォント情報 
} PANEL_CAPTION1, *PPANEL_CAPTION1;

// 銘板間接指定用アドレス
typedef struct _PANEL_SUBCAPTION {
	unsigned short nString	:1;					// 文字列の間接指定
	unsigned short nColor	:1;					// 文字色の間接指定
	unsigned short nStrType	:1;					// 0:UNICODE,1:ﾏﾙﾁﾊﾞｲﾄ
	unsigned short xxx		:13;				// 予約(0固定)
	WCHAR *pszFileName;							// 文字列格納ファイル名
	WORD wStrlen;								// ファイル名文字列長
	ADDRESS_NUM addressFile;					// ファイル行指定用アドレス
	ADDRESS_NUM addressColor;					// 文字色指定用アドレス
} PANEL_SUBCAPTION, *PPANEL_SUBCAPTION;

// 銘板間接指定用アドレス(RUN)
typedef struct _PANEL_SUBCAPTION_RUN {
	NUM_NUM_RUN numrFile;						// ファイル行指定用アドレス
	NUM_NUM_RUN numrColor;						// 文字色指定用アドレス
} PANEL_SUBCAPTION_RUN, *PPANEL_SUBCAPTION_RUN;

#endif

// [NSV6.1]ビットランプデータの拡張情報用構造体
typedef struct _PANEL_LAMP_BIT_OPTION {
	WORD	wStructSize;						// PANEL_LAMP_BIT_OPTION構造体のｻｲｽﾞ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nTriggerOn		:1;			//  値変化時マクロON時動作(0:実行しない 1:実行する) 
	unsigned short nTriggerOff		:1;			//  値変化時マクロOFF時動作(0:実行しない 1:実行する)
	unsigned short nCapChange		:1;			// [NSV620]銘板をON/OFFで切替える(1:切替/0:切替なし)
	unsigned short nTxtTableOff		:1;			// [NSV700]文字列テーブル使用有無(OFF時)
	unsigned short nTxtTableOn		:1;			// [NSV700]文字列テーブル使用有無(ON時)
	unsigned short nSetTxtTableOff  :1;			// 文字列番号設定済みフラグ0:未設定 1:設定済み
	unsigned short nSetTxtTableOn   :1;			// 文字列番号設定済みフラグ(ON時)0:未設定 1:設定済み
	unsigned short xxx				:9;			//  予約
#else /* SH系 (上位から)*/
	unsigned short xxx				:9;			//  予約
	unsigned short nSetTxtTableOn   :1;			// 文字列番号設定済みフラグ(ON時)0:未設定 1:設定済み
	unsigned short nSetTxtTableOff  :1;			// 文字列番号設定済みフラグ0:未設定 1:設定済み
	unsigned short nTxtTableOn		:1;			// [NSV700]文字列テーブル使用有無(ON時)
	unsigned short nTxtTableOff		:1;			// [NSV700]文字列テーブル使用有無(OFF時)
	unsigned short nCapChange		:1;			// [NSV620]銘板をON/OFFで切替える(1:切替/0:切替なし)
	unsigned short nTriggerOff		:1;			//  値変化時マクロON時動作(0:実行しない 1:実行する)
	unsigned short nTriggerOn		:1;			//  値変化時マクロOFF時動作(0:実行しない 1:実行する) 
#endif /* CPU_BIGEND */
	PPANEL_CAPTION1	pCaptionOn;					// [NSV620]ON時銘板情報のポインタ
	WORD wTxtIndexOn;							// [NSV700]テキストテーブルのインデックス(ON時)
	WORD wTxtIndexOff;							// [NSV700]テキストテーブルのインデックス(OFF時)
	ADDRESS_NUM	addrTxtChangeOff;				// [NSV700]テキスト切換間接指定アドレス(OFF時)
	ADDRESS_NUM	addrTxtChangeOn;				// [NSV700]テキスト切換間接指定アドレス(ON時)
} PANEL_LAMP_BIT_OPTION, *PPANEL_LAMP_BIT_OPTION;

// ---------------------------------------------------
//  ビットランプ動画構造体(BLDR) 
// ---------------------------------------------------
typedef struct _PANEL_LAMP_BIT {
	unsigned short nType			:4;			//  ランプタイプ 
	unsigned short nLang			:8;			//  言語数 
	unsigned short nFlickerType		:4;			//  フリッカタイプ
	BYTE cColor[LAMP_COLORS];					//  0:色指定 ON 
                                                //  1:色指定 OFF 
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
	ADDRESS_NUM addressColorOn;					//  色ＯＮ間接指定
	ADDRESS_NUM addressColorOff;				//  色ＯＦＦ間接指定
	ADDRESS_NUM addressFlicker;					//  フリッカ開始タイミング
	ADDRESS_NUM addressLabelCol;				//  文字色間接指定用アドレス
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	WORD wFlickerIndex;							//  フリッカ番号
//	WORD wCurLangIndex;							//  現在の言語インデックス
//	WORD wCurLangIndexSub;						//  現在の言語インデックス(高度な設定用)
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下 
#ifdef _LINUX
	BYTE bDmy1;
#endif
	unsigned short nOnType			:1;			//  1:色ＯＮを間接指定
	unsigned short nOffType			:1;			//  1:色ＯＦＦを間接指定
	unsigned short nEdge			:1;			//  1:縁取の色を描く
	unsigned short nLabelCol		:1;			//  1:文字色を間接指定する
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nMacroChange		:1;			//  1:値変化時マクロ有
	unsigned short nBmpData			:1;			//  Ver5 1:Windowsフォント使用有
	unsigned short nFontFit			:1;			//  Ver5 1:フォント自動調整有無
	unsigned short nOnOffFlicker	:1;			//  Ver5 フリッカ動作(0:通常のフリッカ動作　1:ON/OFF反転のフリッカ動作)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOption			:1;			//  [NSV6.1]拡張情報有無ﾌﾗｸﾞ(0:なし 1:有り)

	IPSS_MACRO dMacro[1][2];					// [0] Text [1] Obj
//#ifdef _UNICODE
//	TCHAR szImageFile[LAMP_COLORS][13];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#else
//	TCHAR szImageFile[LAMP_COLORS][26];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#endif
	WORD wFileCount;
	PPANEL_FILE pImageFile;
	PPANEL_LAMP_BIT_OPTION pOption;				//  拡張情報ポインタ
												//	このポインタはVer6.1で追加した.バージョンの互換性を保つためにファイル保存は行わない.
												//　ファイル読み出し,書き出しは sizeof( PANEL_LAMP_BIT_OPTION ) - sizeof( PPANEL_LAMP_BIT_OPTION ) で行うこと.

} PANEL_LAMP_BIT, *PPANEL_LAMP_BIT;


typedef struct _PANEL_LAMP_BIT_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nType			:4;			//  ランプタイプ 
	unsigned short nLang			:8;			//  言語数 
	unsigned short nFlickerType		:4;			//  フリッカタイプ
#else /* SH系 (上位から)*/
	unsigned short nFlickerType		:4;			//  フリッカタイプ
	unsigned short nLang			:8;			//  言語数 
	unsigned short nType			:4;			//  ランプタイプ 
#endif /* CPU_BIGEND */
	BYTE cColor[LAMP_COLORS];					//  0:色指定 ON 
                                                //  1:色指定 OFF 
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
	NUM_NUM_RUN numrDisp;						//  表示用
	NUM_NUM_RUN numrCtrlDisp; 	 				//  制御：表示用 

	//  ここからVER2の追加情報
	ADDRESS_NUM addressColorOn;					//  色ＯＮ間接指定
	ADDRESS_NUM addressColorOff;				//  色ＯＦＦ間接指定
	ADDRESS_NUM addressFlicker;					//  フリッカ開始タイミング
	ADDRESS_NUM addressLabelCol;				//  文字色間接指定用アドレス
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	WORD wFlickerIndex;							//  フリッカ番号
//	WORD wCurLangIndex;							//  現在の言語インデックス
//	WORD wCurLangIndexSub;						//  現在の言語インデックス(高度な設定用)
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下 
#ifdef _LINUX
	BYTE bDmy1;
#endif
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nOnType			:1;			//  1:色ＯＮを間接指定
	unsigned short nOffType			:1;			//  1:色ＯＦＦを間接指定
	unsigned short nEdge			:1;			//  1:縁取の色を描く
	unsigned short nLabelCol		:1;			//  1:文字色を間接指定する
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nMacroChange		:1;
	unsigned short nBmpData			:1;			//  Ver5 1:Windowsフォント使用有
	unsigned short nFontFit			:1;			//  Ver5 1:フォント自動調整有無
	unsigned short nOnOffFlicker	:1;			//  Ver5 フリッカ動作(0:通常のフリッカ動作　1:ON/OFF反転のフリッカ動作)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOption			:1;			//  [NSV6.1]拡張情報有無ﾌﾗｸﾞ(0:なし 1:有り)
#else /* SH系 (上位から)*/
	unsigned short nOption			:1;			//  [NSV6.1]拡張情報有無ﾌﾗｸﾞ(0:なし 1:有り)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOnOffFlicker	:1;			//  Ver5 フリッカ動作(0:通常のフリッカ動作　1:ON/OFF反転のフリッカ動作)
	unsigned short nFontFit			:1;			//  Ver5 1:フォント自動調整有無
	unsigned short nBmpData			:1;			//  Ver5 1:Windowsフォント使用有
	unsigned short nMacroChange		:1;
	unsigned short nOutlineSize		:6;			//  枠のサイズ
	unsigned short nLabelCol		:1;			//  1:文字色を間接指定する
	unsigned short nEdge			:1;			//  1:縁取の色を描く
	unsigned short nOffType			:1;			//  1:色ＯＦＦを間接指定
	unsigned short nOnType			:1;			//  1:色ＯＮを間接指定
#endif /* CPU_BIGEND */

	//  ここからVER2のRUN情報
	NUM_NUM_RUN numrColorOn;					//  色間接指定ON
	NUM_NUM_RUN numrColorOff;					//  色間接指定OFF
	NUM_NUM_RUN numrFlicker;					//  フリッカ開始ﾀｲﾐﾝｸﾞ 
	NUM_NUM_RUN numrLabelCol;					//  フリッカ開始ﾀｲﾐﾝｸﾞ 
    unsigned short nChanged	:1;					//  1:モニタ値が変更された
    unsigned short nOverlap	:2;					//  1:自分が消えたので再描画しない
												//    1=描画しない、2=重なり描画終了
    unsigned short nDisp	:1;					//  1:表示中
    unsigned short nBlink	:1;					//  1:Flicker ON 0:Flicker OFF
	unsigned short nNotDisped:1;				//  1:表示されなかった 0:表示された
    unsigned short nChangeFactor:2;					//  1:モニタ値が変更された
	unsigned short bFlickerIn:3;				//  [NSV700]フリッカタイプ
	unsigned short nAutoDispClear:1;			///< [NSV820] 自動復帰ありモード消去フラグ 1:消去中, 0:通常
	unsigned short zzz		:4;					//  予約
	short *nFontNum;

	//	ここからVER3の情報
	IPSS_MACRO dMacro[1][2];					// [0] Text [1] Obj
//#ifdef _UNICODE
//	TCHAR szImageFile[LAMP_COLORS][13];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#else
//	TCHAR szImageFile[LAMP_COLORS][26];			// ｲﾒｰｼﾞﾌｧｲﾙ表示
//#endif
	WORD wFileCount;
	PPANEL_FILE pImageFile;
	unsigned short nSpare1;						//	予約
	long lSize;									///< WindowsﾌｫﾝﾄのBMPｻｲｽﾞ
	void **pTTBitmap;							///< WindowsﾌｫﾝﾄのBMPﾃﾞｰﾀﾃｰﾌﾞﾙ

	// NSV6.1 YKK対応用に追加
	PPANEL_LAMP_BIT_OPTION	pOption;			///< 拡張情報
	PPANEL_CAPTION1 pCaptionOn;					///< NSV62:ON時銘板情報へのポインタ 

} PANEL_LAMP_BIT_RUN, *PPANEL_LAMP_BIT_RUN;

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_LAMP_BIT_END {
	short	nBitFld1;
	BYTE cColor[LAMP_COLORS];					//  0:色指定 ON 
                                                //  1:色指定 OFF 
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
	ADDRESS_NUM addressColorOn;					//  色ＯＮ間接指定
	ADDRESS_NUM addressColorOff;				//  色ＯＦＦ間接指定
	ADDRESS_NUM addressFlicker;					//  フリッカ開始タイミング
	ADDRESS_NUM addressLabelCol;				//  文字色間接指定用アドレス
#ifdef _UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//  コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//  コメント
#endif
	WORD wFlickerIndex;							//  フリッカ番号
//	WORD wCurLangIndex;							//  現在の言語インデックス
//	WORD wCurLangIndexSub;						//  現在の言語インデックス(高度な設定用)
	BYTE bEdgeColor;							//  縁取の色
	BYTE bOutlineCol[2];						//  0:左と上 1:右と下 
	BYTE bDmy1;
	short	nBitFld2;
	IPSS_MACRO dMacro[1][2];					// [0] Text [1] Obj
	WORD wFileCount;
	PPANEL_FILE pImageFile;
	PPANEL_LAMP_BIT_OPTION pOption;				//  [NSV6.1] 拡張情報ポインタ
} PANEL_LAMP_BIT_END, *PPANEL_LAMP_BIT_END;

typedef struct _PANEL_LAMP_BIT_OPTION_END {
	WORD	wStructSize;						// PANEL_LAMP_BIT_OPTION構造体のｻｲｽﾞ
	short	nBitFld1;
	PPANEL_CAPTION1	pCaptionOn;					// [NSV620]ON時銘板情報のポインタ
	WORD wTxtIndexOn;							// [NSV700]テキストテーブルのインデックス(ON時)
	WORD wTxtIndexOff;							// [NSV700]テキストテーブルのインデックス(OFF時)
	ADDRESS_NUM	addrTxtChangeOff;				// [NSV700]テキスト切換間接指定アドレス(OFF時)
	ADDRESS_NUM	addrTxtChangeOn;				// [NSV700]テキスト切換間接指定アドレス(ON時)
} PANEL_LAMP_BIT_OPTION_END, *PPANEL_LAMP_BIT_OPTION_END;

#pragma pack()
