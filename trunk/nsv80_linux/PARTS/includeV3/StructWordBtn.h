#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#pragma pack(2)

//  ==== ボタン動作 ====
#define BUTTON_ACTION_MOMENTARY     0           //  モーメンタリ 
#define BUTTON_ACTION_ALTERNATE     1           //  オルタネート 
#define BUTTON_ACTION_SET           2           //  セット 
#define BUTTON_ACTION_RESET         3           //  リセット 
//#define BUTTON_ACTION_MAX BUTTON_ACTION_RESET   //  ﾀｲﾌﾟ数 

//  ==== ボタンタイプ ====
#define BUTTON_TYPE_SIMPLE          0           //  矩形シンプル(Type1)
#define BUTTON_TYPE_TYPE1           1           //  2照光(Type1) 
#define BUTTON_TYPE_TYPE2           2           //  2照光(Type2) 
//	VER2	--->
#define BUTTON_TYPE_SIMPLE2         3           //  矩形シンプル(Type2)
#define BUTTON_TYPE_SIMPLE3         6           //  矩形シンプル(Type3)
#define BUTTON_TYPE_TYPE3           4           //  2照光(Type3) 
#define BUTTON_TYPE_TYPE4           5           //  2照光(Type4) 
#define BUTTON_TYPE_SIMPLEO1        7           //  丸型シンプル(Type1)
#define BUTTON_TYPE_SIMPLEO2        8           //  丸型シンプル(Type2)
#define BUTTON_TYPE_SIMPLEO3        9           //  丸型シンプル(Type3)
#define BUTTON_TYPE_MAX 10                      //  ﾀｲﾌﾟ数
//	VER2	<---
#define BUTTON_SHAPE_RECT			0
#define BUTTON_SHAPE_IMAGE			1


#define BUTTON_COLORS               4           //  色数 

#define MAX_POPUP_MENU 32						//	ポップアップ項目最大数

//#define MY_VERSION	200
//#define MY_VERSION	201
#define MY_VERSION	300

// Popup menu構造体
typedef struct _PANEL_POPUP_MENU {
#ifdef _UNICODE
	TCHAR szItem[PAGE_COMMENT_SIZE+1];			//	表示項目名
#else
	TCHAR szItem[(PAGE_COMMENT_SIZE+1)*2];			//	表示項目名
#endif
	NUM_NUM nVal;								//  書き込み値
} PANEL_POPUP_MENU, *PPANEL_POPUP_MENU;

/*** ワードボタン部品拡張情報構造体 [NSV700] ***/
typedef struct _PANEL_BUTTON2_OPTION{
	WORD			wStructSize;				// 本構造体のサイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTxtTable:1;				// 文字列テーブル使用有無	
	unsigned short	xxx:15;						// 予約
#else /* CPU_BIGEND */
	unsigned short	xxx:15;						// 予約
	unsigned short	nTxtTable:1;				// 文字列テーブル使用有無	
#endif /* CPU_BIGEND */
	WORD			wTxtIndex;					// テキストテーブルのインデックス
	ADDRESS_NUM		addrTxtChange;				// テキスト切換間接指定アドレス
} PANEL_BUTTON2_OPTION, *PPANEL_BUTTON2_OPTION;

/*** ワードボタン部品拡張情報エンディアン変換用構造体 [NSV700] ***/
typedef struct _PANEL_BUTTON2_OPTION_END{
	WORD			wStructSize;				// 本構造体のサイズ
	short			nBitFld;
	WORD			wTxtIndex;					// テキストテーブルのインデックス
	ADDRESS_NUM		addrTxtChange;				// テキスト切換間接指定アドレス
} PANEL_BUTTON2_OPTION_END, *PPANEL_BUTTON2_OPTION_END;

//  ワードボタン動画構造体(BLDR用) <NEW VER2>
typedef struct _PANEL_BUTTON2 {
    unsigned short nAction  :3;                 ///<  数値の仕様 
	unsigned short nSign	:1;					///<  符号有り無し
    unsigned short nType    :4;                 ///<  スイッチ動作 (0:直値 1:INC/DEC 2:POP UP)
    unsigned short nLang    :8;                 ///<  言語数 
	unsigned short nUwrap	:1;					///<  上限値折り返し
	unsigned short nLwrap	:1;					///<  下限値折り返し
	unsigned short nBcdData:1;					///< BCD有無 (0:Ver4以前のデータ 1:Ver5以降のデータ)
	unsigned short nDataType:5;					///< 数値仕様
												///< 0:INT
												///< 1:UINT
												///< 2:DINT
												///< 3:UDINT
												///< 4:REAL
												///< 5:BCD符号無し１ワード
												///< 6:BCD符号無し２ワード
												///< 7:BCD符号上位Ｆ付き１ワード
												///< 8:BCD符号上位Ｆ付き２ワード
												///< 9:BCD符号上位１ビット付き１ワード
												///< 10:BCD符号上位１ビット付き２ワード
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
	unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short xxx      :5;                 ///<  未使用
	WORD wConfID;								///<	確認メッセージID

    BYTE bColor[BUTTON_COLORS];                 ///<  0:ﾎﾞﾀﾝ色 
                                                ///<  1:書き込み値と一致したときの色 
                                                ///<  2:未使用 
                                                ///<  3:未使用 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressVal;                     ///<  設定値用 or 増減用 
    ADDRESS_NUM addressUVal;                    ///<  上限値用 
    ADDRESS_NUM addressLVal;                    ///<  下限値用 
    ADDRESS_NUM addressCtrlInput;               ///<  制御：入力可/不可 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：表示/非表示 
    PPANEL_CAPTION1 pCaption;                   ///<  銘板情報へのポインタ 
    
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   ///<  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   ///<  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       ///<  ユーザデータサイズ
    void *pvUserData;                           ///<  ユーザデータポインタ

    ADDRESS_NUM addressCtrlParts;               ///<  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    ///<  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];             ///<  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];             ///<  コメント 
#endif
    BYTE bOutlineCol[3];                        ///<  0:左と上 1:右と下 2:枠の縁取り色
#ifdef _LINUX
	BYTE bDmy;
#endif
    WORD wKey;                                  ///<  キー番号 
	WORD wFlickerIndex;							///<  フリッカ番号
    ADDRESS_NUM addressFlicker;                 ///<  フリッカ開始ﾀｲﾐﾝｸﾞ 
    unsigned short wGroupIndex:8;               ///<  ラジオグループ番号 
    unsigned short nPassword:5;                 ///<  パスワード番号
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 銘板切換え間接指定有無
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short nNotice:1;	                ///<  高度な設定 設定通知(V2.01)
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
	unsigned short nFontFit :1;					///<  1:自動調整有
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)	
	unsigned short xxxxx:5;		                ///<  予約(0固定)
    ADDRESS_NUM addressCol;                     ///<  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   ///<  高度な設定 銘板切換え間接指定
	unsigned short nPopUpListNum:8;				///<	ポップアップリスト数
	unsigned short nDirection:1;				///<  ﾒﾆｭｰの方向
	unsigned short zzzz:7;						///<  予約
	PPANEL_POPUP_MENU pPopMenu;					///<	ポップアップメニュー項目名
	// V2.01のデータ追加
    ADDRESS_NUM addressNotice;                   ///<  高度な設定 設定通知

	// V3
	IPSS_MACRO dMacro[2][2];					///<	マクロ
	unsigned short nShape:4;					///<	形状
	unsigned short nLog:1;
	unsigned short nMacroOn:1;					
	unsigned short nMacroOff:1;
	unsigned short nWriteDelayTime:8;			///< 書込みディレイ時間
	unsigned short nOption:1;					///< 拡張情報有無 [NSV700]
	
//	TCHAR szImageFile[3][13];					
	WORD wFileCount;
	PPANEL_FILE pImageFile;
    ADDRESS_NUM addressCol2;                    ///<  色2用(間接指定でない場合は未使用)
} PANEL_BUTTON2, *PPANEL_BUTTON2;

typedef struct _PANEL_BUTTON2_V2 {
    unsigned short nAction  :3;                 //  数値の仕様 
	unsigned short nSign	:1;					//  符号有り無し
    unsigned short nType    :4;                 //  スイッチ動作 (0:直値 1:INC/DEC 2:POP UP)
    unsigned short nLang    :8;                 //  言語数 
	unsigned short nUwrap	:1;					//  上限値折り返し
	unsigned short nLwrap	:1;					//  下限値折り返し
    unsigned short zzz      :6;                 //  予約(0固定)
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
    unsigned short xxx      :6;                 //  未使用
	WORD wConfID;								//	確認メッセージID

    BYTE bColor[BUTTON_COLORS];                 //  0:ﾎﾞﾀﾝ色 
                                                //  1:書き込み値と一致したときの色 
                                                //  2:未使用 
                                                //  3:未使用 
    ADDRESS_NUM addressWrite;                   //  書込み用 
    ADDRESS_NUM addressVal;                     //  設定値用 or 増減用 
    ADDRESS_NUM addressUVal;                    //  上限値用 
    ADDRESS_NUM addressLVal;                    //  下限値用 
    ADDRESS_NUM addressCtrlInput;               //  制御：入力可/不可 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示/非表示 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

    ADDRESS_NUM addressCtrlParts;               //  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    //  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];             //  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];             //  コメント 
#endif
    BYTE bOutlineCol[3];                        //  0:左と上 1:右と下 2:枠の縁取り色
    WORD wKey;                                  //  キー番号 
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ 
    unsigned short wGroupIndex:8;               //  ラジオグループ番号 
    unsigned short nPassword:5;                 //  パスワード番号
    unsigned short nFrameOnOff:1;		        //  高度な設定 銘板切換え間接指定有無
    unsigned short bIndirectFCol:1;	            //  高度な設定 文字色
    unsigned short nNotice:1;	                //  高度な設定 設定通知(V2.01)
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short xxxxx:9;		                //  予約(0固定)
    ADDRESS_NUM addressCol;                     //  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   //  高度な設定 銘板切換え間接指定
	unsigned short nPopUpListNum:8;				//	ポップアップリスト数
	unsigned short nDirection:1;				//  ﾒﾆｭｰの方向
	unsigned short zzzz:7;						//  予約
	PPANEL_POPUP_MENU pPopMenu;					//	ポップアップメニュー項目名
	// V2.01のデータ追加
    ADDRESS_NUM addressNotice;                   //  高度な設定 設定通知
} PANEL_BUTTON2_V2, *PPANEL_BUTTON2_V2;

//  ワードボタン動画構造体(RUN用)  <NEW VER2>
typedef struct _PANEL_BUTTON2_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nAction  :3;                 //  数値の仕様 
	unsigned short nSign	:1;					//  符号有り無し
    unsigned short nType    :4;                 //  スイッチ動作 (0:直値 1:INC/DEC 2:POP UP)
    unsigned short nLang    :8;                 //  言語数 
	unsigned short nUwrap	:1;					//  上限値折り返し
	unsigned short nLwrap	:1;					//  下限値折り返し
	unsigned short nBcdData:1;					///< BCD有無 (0:Ver4以前のデータ 1:Ver5以降のデータ)
	unsigned short nDataType:5;					///< 数値仕様
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
	unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short xxx      :5;                 //  未使用
#else /* SH系 (上位から)*/
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nType    :4;                 //  スイッチ動作 (0:直値 1:INC/DEC 2:POP UP)
	unsigned short nSign	:1;					//  符号有り無し
    unsigned short nAction  :3;                 //  数値の仕様 
    unsigned short xxx      :5;                 //  未使用
	unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
	unsigned short nDataType:5;					///< 数値仕様
	unsigned short nBcdData:1;					///< BCD有無 (0:Ver4以前のデータ 1:Ver5以降のデータ)
	unsigned short nLwrap	:1;					//  下限値折り返し
	unsigned short nUwrap	:1;					//  上限値折り返し
#endif /* CPU_BIGEND */
	WORD wConfID;								//	確認メッセージID

    BYTE bColor[BUTTON_COLORS];                 //  0:ﾎﾞﾀﾝ色 
                                                //  1:書き込み値と一致したときの色 
                                                //  2:未使用 
                                                //  3:未使用 
    ADDRESS_NUM addressWrite;                   //  書込み用 
    ADDRESS_NUM addressVal;                     //  設定値用 or 増減用 
    ADDRESS_NUM addressUVal;                    //  上限値用 
    ADDRESS_NUM addressLVal;                    //  下限値用 
    ADDRESS_NUM addressCtrlInput;               //  制御：入力可/不可 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示/非表示 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

    ADDRESS_NUM addressCtrlParts;               //  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    //  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];              //  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];              //  コメント 
#endif
    BYTE bOutlineCol[3];                        //  0:左と上 1:右と下 2:枠の縁取り色
#ifdef _LINUX
	BYTE bDmy;
#endif
    WORD wKey;                                  //  キー番号 
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short wGroupIndex:8;               //  ラジオグループ番号 
    unsigned short nPassword:5;                 //  パスワード番号
    unsigned short nFrameOnOff:1;		        //  高度な設定 銘板切換え間接指定有無
    unsigned short bIndirectFCol:1;	            //  高度な設定 文字色
    unsigned short nNotice:1;	                //  高度な設定 設定通知(V2.01)
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short nOutline     :1;             //  枠の縁取り有無
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
	unsigned short nFontFit :1;					///<  1:自動調整有
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)	
	unsigned short bFlickerIn :3;               ///<  [NSV700]フリッカタイプ  
	unsigned short xxxxx:2;		                ///<  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short nNotice:1;	                //  高度な設定 設定通知(V2.01)
    unsigned short bIndirectFCol:1;	            //  高度な設定 文字色
    unsigned short nFrameOnOff:1;		        //  高度な設定 銘板切換え間接指定有無
    unsigned short nPassword:5;                 //  パスワード番号
    unsigned short wGroupIndex:8;               //  ラジオグループ番号 
	//Added by langxj 2006.12.28 --->
	unsigned short xxxxx:2;		                ///<  予約(0固定)
	unsigned short bFlickerIn :3;               ///<  フリッカタイプ  
	//Added by langxj 2006.12.28 <---
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)	
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nFontFit :1;					///<  1:自動調整有
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short nOutlineSize :6;             //  枠の太さ
#endif /* CPU_BIGEND */
    ADDRESS_NUM addressCol;                     //  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   //  高度な設定 銘板切換え間接指定
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nPopUpListNum:8;				//	ポップアップリスト数
	unsigned short nDirection:1;				//  ﾒﾆｭｰの方向
	unsigned short zzzz:7;						//  予約
#else /* SH系 (上位から)*/
	unsigned short zzzz:7;						//  予約
	unsigned short nDirection:1;				//  ﾒﾆｭｰの方向
	unsigned short nPopUpListNum:8;				//	ポップアップリスト数
#endif /* CPU_BIGEND */
	PPANEL_POPUP_MENU pPopMenu;					//	ポップアップメニュー項目名
	// V2.01のデータ追加
    ADDRESS_NUM addressNotice;                   //  高度な設定 設定通知

    //  ここから RUNの情報
    NUM_NUM_RUN numrWrite;	                    //  書込み用 
    NUM_NUM_RUN numrVal;		                //  設定値用 or 増減用 
    NUM_NUM_RUN numrUVal;		                //  上限値用 
    NUM_NUM_RUN numrLVal;		                //  下限値用 
    NUM_NUM_RUN numrCtrlInput;					//  制御：入力可/不可 
    NUM_NUM_RUN numrCtrlDisp;					//  制御：表示/非表示 
    NUM_NUM_RUN numrCtrlParts;                 	//  制御：動作有効/無効 
    NUM_NUM_RUN numrCol1; 	 				    //  色1用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrFlicker; 	 				//  フリッカ開始ﾀｲﾐﾝｸﾞ
    NUM_NUM_RUN numrFrame; 	 					//  高度な設定 銘板切換え間接指定
    NUM_NUM_RUN numrCol;                        //  高度な設定 文字色
    NUM_NUM_RUN numrNotice;                     //  高度な設定 設定通知
    unsigned short nChanged:1;	                //  
    unsigned short nOverlap:2;	                //  
												//    1=描画しない、2=重なり描画終了
    unsigned short nDisp:1;	                //  
    unsigned short nBlink:1;	                //  
	unsigned short nCommOK:1;					// 00.8.10 追加
	unsigned short nAutoDispClear:1;			///< [NSV820] 自動復帰ありモード消去フラグ 1:消去中, 0:通常
	unsigned short zzz:9;
	short *nFontNum;

	IPSS_MACRO dMacro[2][2];					//	マクロ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nShape:4;					//	形状
	unsigned short nLog:1;
	unsigned short nMacroOn:1;					
	unsigned short nMacroOff:1;
	unsigned short nWriteDelayTime:8;			///< 書込みディレイ時間
	unsigned short nOption:1;					///< 拡張情報有無 [NSV700]
#else /* SH系 (上位から)*/
	unsigned short nOption:1;					///< 拡張情報有無 [NSV700]
	unsigned short nWriteDelayTime:8;			///< 書込みディレイ時間
	unsigned short nMacroOff:1;
	unsigned short nMacroOn:1;					
	unsigned short nLog:1;
	unsigned short nShape:4;					//	形状
#endif /* CPU_BIGEND */
//#ifdef _UNICODE
//	TCHAR szImageFile[3][13];
//#else
//	TCHAR szImageFile[3][26];
//#endif
	WORD wFileCount;
	PPANEL_FILE pImageFile;
    ADDRESS_NUM addressCol2;                    //  色2用(間接指定でない場合は未使用)

	unsigned short nSpare2;
	NUM_NUM_RUN numrCol2;
	long lSize;									///< WindowsﾌｫﾝﾄのBMPｻｲｽﾞ
	void **pTTBitmap;							///< WindowsﾌｫﾝﾄのBMPﾃﾞｰﾀﾃｰﾌﾞﾙ

	PPANEL_BUTTON2_OPTION	pOption;			///< 拡張情報ポインタ [NSV700]
} PANEL_BUTTON2_RUN, *PPANEL_BUTTON2_RUN;

/*****************************************************************************/
/* Endian変換 */
//  ワードボタン動画構造体(BLDR用) <NEW VER2>
typedef struct _PANEL_BUTTON2_END {
	short	nBitFld1;
	short	nBitFld2;
	WORD wConfID;								//	確認メッセージID

    BYTE bColor[BUTTON_COLORS];                 //  0:ﾎﾞﾀﾝ色 
                                                //  1:書き込み値と一致したときの色 
                                                //  2:未使用 
                                                //  3:未使用 
    ADDRESS_NUM addressWrite;                   //  書込み用 
    ADDRESS_NUM addressVal;                     //  設定値用 or 増減用 
    ADDRESS_NUM addressUVal;                    //  上限値用 
    ADDRESS_NUM addressLVal;                    //  下限値用 
    ADDRESS_NUM addressCtrlInput;               //  制御：入力可/不可 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示/非表示 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

    ADDRESS_NUM addressCtrlParts;               //  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    //  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];             //  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];             //  コメント 
#endif
    BYTE bOutlineCol[3];                        //  0:左と上 1:右と下 2:枠の縁取り色
	BYTE bDmy;
    WORD wKey;                                  //  キー番号 
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ 
	short	nBitFld3;
	short	nBitFld4;
    ADDRESS_NUM addressCol;                     //  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   //  高度な設定 銘板切換え間接指定
	short	nBitFld5;
	PPANEL_POPUP_MENU pPopMenu;					//	ポップアップメニュー項目名
	// V2.01のデータ追加
    ADDRESS_NUM addressNotice;                   //  高度な設定 設定通知
	IPSS_MACRO dMacro[2][2];					//	マクロ
	short	nBitFld6;
	WORD wFileCount;
	PPANEL_FILE pImageFile;
    ADDRESS_NUM addressCol2;                    //  色2用(間接指定でない場合は未使用)
} PANEL_BUTTON2_END, *PPANEL_BUTTON2_END;

#pragma pack()
