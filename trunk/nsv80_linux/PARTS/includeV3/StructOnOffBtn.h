/// ON/OFFボタンの部品に関する定義


#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#pragma pack(2)

///  ==== ボタン動作 ====
#define BUTTON_ACTION_MOMENTARY     0           ///<  モーメンタリ 
#define BUTTON_ACTION_ALTERNATE     1           ///<  オルタネート 
#define BUTTON_ACTION_SET           2           ///<  セット 
#define BUTTON_ACTION_RESET         3           ///<  リセット 
//#define BUTTON_ACTION_MAX BUTTON_ACTION_RESET   ///<  ﾀｲﾌﾟ数 

///  ==== ボタンタイプ ====
#define BUTTON_TYPE_SIMPLE          0           ///<  矩形シンプル(Type1)
#define BUTTON_TYPE_TYPE1           1           ///<  2照光(Type1) 
#define BUTTON_TYPE_TYPE2           2           ///<  2照光(Type2) 
//	VER2	--->
#define BUTTON_TYPE_SIMPLE2         3           ///<  矩形シンプル(Type2)
#define BUTTON_TYPE_SIMPLE2_2		13			//  矩形シンプル(Type2-2)
#define BUTTON_TYPE_SIMPLE3         6           ///<  矩形シンプル(Type3)
#define BUTTON_TYPE_TYPE3           4           ///<  2照光(Type3) 
#define BUTTON_TYPE_TYPE4           5           ///<  2照光(Type4) 
#define BUTTON_TYPE_SIMPLEO1        7           ///<  丸型シンプル(Type1)
#define BUTTON_TYPE_SIMPLEO2        8           ///<  丸型シンプル(Type2)
#define BUTTON_TYPE_SIMPLEO2_2		14			//	丸型シンプル(Type2-2)
#define BUTTON_TYPE_SIMPLEO3        9           ///<  丸型シンプル(Type3)
#define BUTTON_TYPE_IMAGE1          10           ///<  形状指定(Type1)
#define BUTTON_TYPE_IMAGE2          11           ///<  形状指定(Type2) 
#define BUTTON_TYPE_IMAGE3          12           ///<  形状指定(Type3) 
#define BUTTON_TYPE_MAX 15                      //  ﾀｲﾌﾟ数 ※VER.6対応のため、矩形型2-2、丸型2-2用に13→15に変更
//	VER2	<---

#define BUTTON_COLORS               4           ///<  色数 

#define MY_VERSION	300


/*** ON/OFFボタン拡張情報構造体 [NSV700] ***/
typedef struct _PANEL_BUTTON1_OPTION{
	WORD			wStructSize;				/// 本構造体のサイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTxtTableOff:1;				/// 文字列テーブル使用有無(OFF時)
	unsigned short	nTxtTableOn:1;				/// 文字列テーブル使用有無(ON時)
	unsigned short	nSetTxtTableOff:1;			/// 文字列番号設定済み使用有無(OFF時)
	unsigned short	nSetTxtTableOn:1;			/// 文字列番号設定済み使用有無(ON時)
	unsigned short	xxx:12;
#else /* CPU_BUGEND */
	unsigned short	xxx:12;
	unsigned short	nSetTxtTableOn:1;			/// 文字列番号設定済み使用有無(ON時)
	unsigned short	nSetTxtTableOff:1;			/// 文字列番号設定済み使用有無(OFF時)
	unsigned short	nTxtTableOn:1;				/// 文字列テーブル使用有無(ON時)
	unsigned short	nTxtTableOff:1;				/// 文字列テーブル使用有無(OFF時)
#endif /* CPU_BUGEND */
	WORD			wTxtIndexOn;				/// テキストテーブルのインデックス(ON時用)
	WORD			wTxtIndexOff;				/// テキストテーブルのインデックス(OFF時用)
	ADDRESS_NUM		addrTxtChangeOff;			/// テキスト切換間接指定アドレス(OFF時)
	ADDRESS_NUM		addrTxtChangeOn;			/// テキスト切換間接指定アドレス(ON時)
} PANEL_BUTTON1_OPTION, *PPANEL_BUTTON1_OPTION;

/*** ON/OFFボタン拡張情報エンディアン変換用構造体 [NSV700] ***/
typedef struct _PANEL_BUTTON1_OPTION_END{
	WORD			wStructSize;				/// 本構造体のサイズ
	short			nBitFld;
	WORD			wTxtIndexOn;				/// テキストテーブルのインデックス(ON時用)
	WORD			wTxtIndexOff;				/// テキストテーブルのインデックス(OFF時用)
	ADDRESS_NUM		addrTxtChangeOff;			/// テキスト切換間接指定アドレス(OFF時)
	ADDRESS_NUM		addrTxtChangeOn;			/// テキスト切換間接指定アドレス(ON時)
} PANEL_BUTTON1_OPTION_END, *PPANEL_BUTTON1_OPTION_END;


///  標準ボタン動画構造体(BLDR用) 
typedef struct _PANEL_BUTTON1 {
    unsigned short nAction  :4;                 ///<  ボタン動作 (BUTTON_ACTION_XXX)
    unsigned short nType    :4;                 ///<  ボタンタイプ (BUTTON_TYPE_XXX)
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short zzz      :8;                 ///<  予約(0固定)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short xxx      :4;                 ///<  予約(0固定)
//	VER2	--->
//  WORD yyy;                                   ///<  予約(0固定) 
	WORD wConfID;								///<	確認メッセージID
//	VER2	<---

    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用
    ADDRESS_NUM addressDisp;                    ///<  表示用 
    ADDRESS_NUM addressCtrlInput;               ///<  制御：1=入力可/0=不可/他無し 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：1=表示/0=非表示/他無し 
    PPANEL_CAPTION1 pCaption;                   ///<  銘板情報へのポインタ 
    
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   ///<  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   ///<  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       ///<  ユーザデータサイズ
    void *pvUserData;                           ///<  ユーザデータポインタ

	//  ここからVER2の追加情報
    PPANEL_CAPTION1 pCaptionOn;                 ///<  ON銘板情報へのポインタ 
    ADDRESS_NUM addressCtrlParts;               ///<  制御：動作有効/無効 
    ADDRESS_NUM addressDisp2;                   ///<  表示用 
    ADDRESS_NUM addressCapSel;                  ///<  銘板切換えﾀｲﾐﾝｸﾞ用 
    ADDRESS_NUM addressCol1;                    ///<  色1用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol2;                    ///<  色2用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol3;                    ///<  色3用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol4;                    ///<  色4用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];             ///<  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];         ///<  コメント 
#endif
    BYTE bOutlineCol[3];                        ///<  0:左と上 1:右と下 2:枠の縁取り色
	BYTE bDmy;
    WORD wKey;                                  ///<  キー番号 
	WORD wFlickerIndex;							///<  フリッカ番号(0-5･･･0=未使用)
    ADDRESS_NUM addressFlicker;                 ///<  フリッカ開始ﾀｲﾐﾝｸﾞ 
    unsigned short wGroupIndex:8;               ///<  ラジオグループ番号 
    unsigned short nPassword:5;                 ///<  パスワード番号 (0-5･･･0or6～=未使用)
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 枠凹凸切換え間接指定有無
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short bCapChange   :1;             ///<  銘板切換え有無
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
	unsigned short nFontFit :1;					///<  1:自動調整有
    unsigned short xxxxx:6;		                ///<  予約(0固定)
    ADDRESS_NUM addressCol;                     ///<  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   ///<  高度な設定 銘板切換え間接指定
	//  ここからVER3の追加情報
	IPSS_MACRO dMacro[2][2];					///< [0][*] ON時  [1][*] OFF時  [*][0] Text [*][1] Obj
	unsigned short nMacroOn:1;					///< 1:ON時マクロ有り
	unsigned short nMacroOff:1;					///< 1:OFF時マクロ有り
	unsigned short nLog:1;						///< 1:履歴保存有り
	// 2004.4.27 add by m.baba [s] ON/OFFボタン押下色対応
	unsigned short nTouchColorSel:1;			//	ボタン押下時のON色表示(0:矩形型Simple(Type2-2)、丸型Simple(2-2)以外の場合　1:矩形型Simple(Type2-2)、丸型Simple(Type2-2)の場合)
	// 2004.4.27 add by m.baba [e]	
	unsigned short nOption:1;					///< 拡張情報有無 [NSV700]
	unsigned short nSpare1:11;
//#ifdef _UNICODE
//	TCHAR szImageFile[4][13];
//#else
//	TCHAR szImageFile[4][26];
//#endif
	WORD wFileCount;							///< 形状指定ファイル数
	PPANEL_FILE pImageFile;						///< 形状指定情報ポインタ
} PANEL_BUTTON1, *PPANEL_BUTTON1;

///  標準ボタン動画構造体(RUN用) 
typedef struct _PANEL_BUTTON1_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nAction  :4;                 ///<  ボタン動作 
    unsigned short nType    :4;                 ///<  ボタンタイプ 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short zzz      :8;                 ///<  予約(0固定)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short xxx      :4;                 ///<  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short nType    :4;                 ///<  ボタンタイプ 
    unsigned short nAction  :4;                 ///<  ボタン動作 
	unsigned short xxx      :4;                 ///<  予約(0固定)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short zzz      :8;                 ///<  予約(0固定)
#endif /* CPU_BIGEND */

//	VER2	--->
//  WORD yyy;                                   ///<  予約(0固定) 
	WORD wConfID;								///<	確認メッセージID
//	VER2	<---

    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressDisp;                    ///<  表示用 
    ADDRESS_NUM addressCtrlInput;               ///<  制御：入力可/不可 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：表示/非表示 
    PPANEL_CAPTION1 pCaption;                   ///<  銘板情報へのポインタ 

    //  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   ///<  ライブラリボタン名 ->
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];///<  ライブラリボタン名 ->
#endif
												///<	ラン実行中は管理ポインタ
    DWORD dwUserDataSize;                       ///<  ユーザデータサイズ
    void *pvUserData;                           ///<  ユーザデータポインタ

    //  ここからRUNの情報
    NUM_NUM_RUN numrWrite;                   	///<  書込み用 
    NUM_NUM_RUN numrDisp;                		///<  表示用 
    NUM_NUM_RUN numrCtrlInput;       		    ///<  制御：入力用 
    NUM_NUM_RUN numrCtrlDisp; 	 	            ///<  制御：表示用 

	//  ここからVER2の追加情報
    PPANEL_CAPTION1 pCaptionOn;                 ///<  ON銘板情報へのポインタ 
    ADDRESS_NUM addressCtrlParts;               ///<  制御：動作有効/無効 
    ADDRESS_NUM addressDisp2;                   ///<  表示用 
    ADDRESS_NUM addressCapSel;                  ///<  銘板切換えﾀｲﾐﾝｸﾞ用 
    ADDRESS_NUM addressCol1;                    ///<  色1用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol2;                    ///<  色2用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol3;                    ///<  色3用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol4;                    ///<  色4用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];             ///<  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];         ///<  コメント 
#endif
    BYTE bOutlineCol[3];                        ///<  0:左と上 1:右と下 2:枠の縁取り色
	BYTE bDmy;
    WORD wKey;                                  ///<  キー番号 
	WORD wFlickerIndex;							///<  フリッカ番号
    ADDRESS_NUM addressFlicker;                 ///<  フリッカ開始ﾀｲﾐﾝｸﾞ 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short wGroupIndex:8;               ///<  ラジオグループ番号 
    unsigned short nPassword:5;                 ///<  パスワード番号
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 枠凹凸切換え間接指定有無
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short bCapChange   :1;             ///<  銘板切換え有無
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
	unsigned short nFontFit :1;					///<  1:自動調整有
	unsigned short bFlickerIn :3;               ///<  [NSV700]フリッカタイプ  
    unsigned short xxxxx:3;		                ///<  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 枠凹凸切換え間接指定有無
    unsigned short nPassword:5;                 ///<  パスワード番号
    unsigned short wGroupIndex:8;               ///<  ラジオグループ番号 
    unsigned short xxxxx:3;		                ///<  予約(0固定)
	unsigned short bFlickerIn :3;               ///<  [NSV700]フリッカタイプ  
	unsigned short nFontFit :1;					///<  1:自動調整有
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short bCapChange   :1;             ///<  銘板切換え有無
#endif /* CPU_BIGEND */
    ADDRESS_NUM addressCol;                     ///<  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   ///<  高度な設定 銘板切換え間接指定
	//  ここからVER3の追加情報
	IPSS_MACRO dMacro[2][2];				///< [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nMacroOn:1;
	unsigned short nMacroOff:1;
	unsigned short nLog:1;
	// 2004.4.27 add by m.baba [s] ON/OFFボタン押下色対応
	unsigned short nTouchColorSel:1;			//	ボタン押下時のON色表示(0:矩形型Simple(Type2-2)、丸型Simple(2-2)以外の場合　1:矩形型Simple(Type2-2)、丸型Simple(Type2-2)の場合)
	// 2004.4.27 add by m.baba [e]
	unsigned short nOption:1;					///< 拡張情報有無 [NSV700]
	unsigned short nSpare1:11;
#else /* SH系 (上位から)*/
	unsigned short nSpare1:11;
	unsigned short nOption:1;					///< 拡張情報有無 [NSV700]
	unsigned short nTouchColorSel:1;			//	ボタン押下時のON色表示(0:矩形型Simple(Type2-2)、丸型Simple(2-2)以外の場合　1:矩形型Simple(Type2-2)、丸型Simple(Type2-2)の場合)
	unsigned short nLog:1;
	unsigned short nMacroOff:1;
	unsigned short nMacroOn:1;
#endif /* CPU_BIGEND */
//#ifdef _UNICODE
//	TCHAR szImageFile[4][13];
//#else
//	TCHAR szImageFile[4][26];
//#endif
	WORD wFileCount;
	PPANEL_FILE pImageFile;

    //  ここからVer2 RUNの情報
    NUM_NUM_RUN numrCtrlParts;                 	///<  制御：動作有効/無効 
    NUM_NUM_RUN numrDisp2;						///<  表示用 
    NUM_NUM_RUN numrCapSel;       			    ///<  銘板切換えﾀｲﾐﾝｸﾞ用 
    NUM_NUM_RUN numrCol1; 	 				    ///<  色1用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrCol2; 	 				    ///<  色2用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrCol3; 	 				    ///<  色3用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrCol4; 	 				    ///<  色4用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrFlicker; 	 				///<  フリッカ開始ﾀｲﾐﾝｸﾞ
    NUM_NUM_RUN numrFrame; 	 					///<  高度な設定 銘板切換え間接指定
    NUM_NUM_RUN numrCol;                        ///<  高度な設定 文字色
    unsigned short nChanged:1;	                ///<  
	unsigned short nOverlap:2;					///<  重なり描画	 0:他部品 1or2:自部品
												///<    1=描画しない、2=重なり描画終了
    unsigned short nDisp:1;	                    ///<  
    unsigned short nBlink:1;	                ///<  
	unsigned short nOnEvent:1;				
	unsigned short nCommOK:1;					///< 00.8.10 追加
	unsigned short nAutoDispClear:1;			///< [NSV820] 自動復帰ありモード消去フラグ 1:消去中, 0:通常
	unsigned short zzzz:8;						///<  予約
	short *nFontNum;
	long lSize;									///< WindowsﾌｫﾝﾄのBMPｻｲｽﾞ
	void **pTTBitmap;							///< WindowsﾌｫﾝﾄのBMPﾃﾞｰﾀﾃｰﾌﾞﾙ
/*2004/4/28NSV6押下色対応↓*/
	unsigned short nTouchOn:1;					//タッチフラグ
	unsigned short nDummy:15;					//予備
/*2004/4/28NSV6押下色対応↓*/

	PPANEL_BUTTON1_OPTION	pOption;			///<  拡張情報ポインタ

} PANEL_BUTTON1_RUN, *PPANEL_BUTTON1_RUN;

typedef struct _PANEL_BUTTON1_V2 {
    unsigned short nAction  :4;                 ///<  ボタン動作 
    unsigned short nType    :4;                 ///<  ボタンタイプ 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short zzz      :8;                 ///<  予約(0固定)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
    unsigned short xxx      :6;                 ///<  予約(0固定)
//	VER2	--->
//  WORD yyy;                                   ///<  予約(0固定) 
	WORD wConfID;								///<	確認メッセージID
//	VER2	<---

    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressDisp;                    ///<  表示用 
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

	//  ここからVER2の追加情報
    PPANEL_CAPTION1 pCaptionOn;                 ///<  ON銘板情報へのポインタ 
    ADDRESS_NUM addressCtrlParts;               ///<  制御：動作有効/無効 
    ADDRESS_NUM addressDisp2;                   ///<  表示用 
    ADDRESS_NUM addressCapSel;                  ///<  銘板切換えﾀｲﾐﾝｸﾞ用 
    ADDRESS_NUM addressCol1;                    ///<  色1用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol2;                    ///<  色2用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol3;                    ///<  色3用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol4;                    ///<  色4用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];             ///<  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];         ///<  コメント 
#endif
    BYTE bOutlineCol[3];                        ///<  0:左と上 1:右と下 2:枠の縁取り色
    WORD wKey;                                  ///<  キー番号 
	WORD wFlickerIndex;							///<  フリッカ番号
    ADDRESS_NUM addressFlicker;                 ///<  フリッカ開始ﾀｲﾐﾝｸﾞ 
    unsigned short wGroupIndex:8;               ///<  ラジオグループ番号 
    unsigned short nPassword:5;                 ///<  パスワード番号
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 枠凹凸切換え間接指定有無
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short xxxx:1;		                ///<  予約(0固定)
    unsigned short bCapChange   :1;             ///<  銘板切換え有無
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
    unsigned short xxxxx:8;		                ///<  予約(0固定)
    ADDRESS_NUM addressCol;                     ///<  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   ///<  高度な設定 銘板切換え間接指定
} PANEL_BUTTON1_V2, *PPANEL_BUTTON1_V2;

//  標準ボタン動画構造体(Version 1 BLDR用) 
typedef struct _PANEL_BUTTON1_V1 {
    unsigned short nAction  :4;                 ///<  ボタン動作 
    unsigned short nType    :4;                 ///<  ボタンタイプ 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short zzz      :8;                 ///<  予約(0固定)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
    unsigned short xxx      :6;                 ///<  予約(0固定)
	WORD wConfID;								///<	確認メッセージID
    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressDisp;                    ///<  表示用 
    ADDRESS_NUM addressCtrlInput;               ///<  制御：入力可/不可 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：表示/非表示 
    PPANEL_CAPTION1 pCaption;                   ///<  銘板情報へのポインタ 
} PANEL_BUTTON1_V1,*PPANEL_BUTTON1_V1;

typedef struct _PANEL_BUTTON1_USER_V1 {
    unsigned short nAction  :4;                 ///<  ボタン動作 
    unsigned short nType    :4;                 ///<  ボタンタイプ 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short zzz      :8;                 ///<  予約(0固定)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
    unsigned short xxx      :6;                 ///<  予約(0固定)
	WORD wConfID;								///<	確認メッセージID
    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressDisp;                    ///<  表示用 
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
} PANEL_BUTTON1_USER_V1,*PPANEL_BUTTON1_USER_V1;

//  高機能ボタン動画構造体(Version 1 BLDR) 
typedef struct _PANEL_BUTTON2_V1 {
    unsigned short nAction  :4;                 ///<  ボタン動作 
    unsigned short nType    :4;                 ///<  ボタンタイプ 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short zzz      :8;                 ///<  予約(0固定)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
    unsigned short xxx      :6;                 ///<  予約(0固定)
//  WORD yyy;                                   ///<  予約(0固定) 
	WORD wConfID;								///<	確認メッセージID
    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressDisp;                    ///<  表示用 
    ADDRESS_NUM addressCtrlInput;               ///<  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：表示用 
    PPANEL_CAPTION1 pCaptionOn;                 ///<  ON銘板情報へのポインタ 
    PPANEL_CAPTION1 pCaptionOff;                ///<  OFF銘板情報へのポインタ 
} PANEL_BUTTON2_V1, *PPANEL_BUTTON2_V1;

//  高機能ボタンUSER動画構造体(Version 1 BLDR) 
typedef struct _PANEL_BUTTON2_USER_V1 {
    unsigned short nAction  :4;                 ///<  ボタン動作 
    unsigned short nType    :4;                 ///<  ボタンタイプ 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short zzz      :8;                 ///<  予約(0固定)
    unsigned short nConf    :1;                 ///<  1:書込確認DIALOG表示 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
    unsigned short xxx      :6;                 ///<  予約(0固定)
//    WORD yyy;                                   ///<  予約(0固定) 
	WORD wConfID;								///<	確認メッセージID
    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressDisp;                    ///<  表示用 
    ADDRESS_NUM addressCtrlInput;               ///<  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：表示用 
    PPANEL_CAPTION1 pCaptionOn;                 ///<  ON銘板情報へのポインタ 
    PPANEL_CAPTION1 pCaptionOff;                ///<  OFF銘板情報へのポインタ 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  ///<  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  ///<  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       ///<  ユーザデータサイズ
    void *pvUserData;                           ///<  ユーザデータポインタ
} PANEL_BUTTON2_USER_V1, *PPANEL_BUTTON2_USER_V1;


/*****************************************************************************/
/* Endian変換 */
/// CPU_BIGEND
///  標準ボタン動画構造体(BLDR用) Endian変換用
typedef struct _PANEL_BUTTON1_END {
	short	nBitFld1;
	short	nBitFld2;
//	VER2	--->
//  WORD yyy;                                   ///<  予約(0固定) 
	WORD wConfID;								///<	確認メッセージID
//	VER2	<---

    BYTE bColor[BUTTON_COLORS];                 ///<  0:色指定1 ON 
                                                ///<  1:色指定1 OFF 
                                                ///<  2:色指定2 ON 
                                                ///<  3:色指定2 OFF 
    ADDRESS_NUM addressWrite;                   ///<  書込み用 
    ADDRESS_NUM addressDisp;                    ///<  表示用 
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

	//  ここからVER2の追加情報
    PPANEL_CAPTION1 pCaptionOn;                 ///<  ON銘板情報へのポインタ 
    ADDRESS_NUM addressCtrlParts;               ///<  制御：動作有効/無効 
    ADDRESS_NUM addressDisp2;                   ///<  表示用 
    ADDRESS_NUM addressCapSel;                  ///<  銘板切換えﾀｲﾐﾝｸﾞ用 
    ADDRESS_NUM addressCol1;                    ///<  色1用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol2;                    ///<  色2用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol3;                    ///<  色3用(間接指定でない場合は未使用)
    ADDRESS_NUM addressCol4;                    ///<  色4用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];             ///<  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];         ///<  コメント 
#endif
    BYTE bOutlineCol[3];                        ///<  0:左と上 1:右と下 2:枠の縁取り色
	BYTE bDmy;
    WORD wKey;                                  ///<  キー番号 
	WORD wFlickerIndex;							///<  フリッカ番号
    ADDRESS_NUM addressFlicker;                 ///<  フリッカ開始ﾀｲﾐﾝｸﾞ 
	short	nBitFld3;
	short	nBitFld4;
    ADDRESS_NUM addressCol;                     ///<  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   ///<  高度な設定 銘板切換え間接指定

	IPSS_MACRO dMacro[2][2];				///< [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
	short	nBitFld5;
	WORD wFileCount;
	PPANEL_FILE pImageFile;
} PANEL_BUTTON1_END, *PPANEL_BUTTON1_END;

#pragma pack()
