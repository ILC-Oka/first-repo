/* for OS-9 WCHARをTCHAR*2で対応 */
#define BLDPARTSSTRUCT PANEL_LABEL2
#define PBLDPARTSSTRUCT PPANEL_LABEL2
#define RUNPARTSSTRUCT PANEL_LABEL2_RUN
#define PRUNPARTSSTRUCT PPANEL_LABEL2_RUN

#pragma pack(2)

typedef struct _DUMMYSTRUCT{
	// BLD
	ADDRESS_NUM addressCtrlInput;				//	制御:入力用
	ADDRESS_NUM addressCtrlDisp;				//  制御:表示用				
	ADDRESS_NUM addressCtrlParts;				//	制御:全体用
	ADDRESS_NUM addressFlicker;					//	フリッカ開始/終了アドレス
	ADDRESS_NUM addressFrame;					//	枠の凹凸表示
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	WORD wFlickerIndex;							//	フリッカインデックス
	unsigned short nBlinkAddress:1;				//	フリッカタイミング
	unsigned short nDraw:1;						//	背景色塗り潰し
	unsigned short nIndirectFrame:1;			//	枠の状態を間接指定で変化
	unsigned short nEdge:1;						//	縁取り表示
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nPassword:4;					//	パスワード番号
	unsigned short nFrameSize:6;				//	枠の幅
	BYTE nBkColor;
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
	// RUN
	NUM_NUM_RUN numrCtrlInput;
	NUM_NUM_RUN numrCtrlDisp;
	NUM_NUM_RUN numrCtrlParts;
	NUM_NUM_RUN numrFlicker;
	NUM_NUM_RUN numrFrame;
	NUM_NUM_RUN numrBkColor;
	unsigned short nBlink:1;					//	フリッカ状態 0:OFF 1:ON
	unsigned short nChanged:1;					//	表示関係変化 0:なし 1:あり
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1:自部品
	unsigned short nDisp:1;						//	表示中
	unsigned short nState:1;					//	状態 0:OFF 1:ON
}DUMMYSTRUCT,*PDUMMYSTRUCT;

//  ラベルUSER動画構造体(BLDR) for Ver2
typedef struct _PANEL_LABEL2 {
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nDraw    :1;                 //  1:塗潰し 
    unsigned short nEdge    :1;                 //  1:枠表示 
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOption	:1;					//  拡張情報有無 [NSV700]
	unsigned short xxx      :4;                 //  予約(0固定)	
    unsigned short nBkColor :8;                 //  背景の色(塗潰し時) 
    //Ver4 多言語対応 2002.12.12 >>
	//unsigned short yyy    :8;                 //  予約(0固定)
	unsigned short nCCode   :1;                 //  文字コード
	unsigned short yyy      :7;                 //  予約(0固定)
	//Ver4 多言語対応 2002.12.12 <<
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef UNICODE
    _TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	//	Ver.2	追加
#ifdef UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//	部品コメント
#endif
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	ADDRESS_NUM addressStrColor;				//	文字色間接指定
	ADDRESS_NUM addressLine;					//	ファイル行指定
//	PADDRESS_FILE paddressFile;					//	ファイル名指定（言語数分)
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectString:1;			//	1:文字列の間接指定
	unsigned short nIndirectStrColor:1;			//	1:文字色の間接指定
	unsigned short nFlicker:1;					//  1:フリッカする
//	unsigned short zzz:2;						//	予約(0固定)
    unsigned short nZeroClr :1;                 //  ﾌｧｲﾙ0行指定で表示ｸﾘｱ 99.8.2
    unsigned short nBmpData :1;                 //  TrueTypeBitmap
	unsigned short nFrameSize:8;				//	枠のサイズ
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
#ifdef _LINUX
	BYTE bDmy;
#endif
	WORD wFlickerIndex;							//	フリッカ番号

} PANEL_LABEL2, *PPANEL_LABEL2;

/*** ラベル部品拡張情報構造体 [NSV700] ***/
typedef struct _PANEL_LABEL2_OPTION{
	WORD			wStructSize;				//  本構造体のサイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTxtTable:1;				//  文字列テーブル使用有無
	unsigned short	nMessageCompatible:1;		//	メッセージ互換モード1:有り0:無し
	unsigned short	nSetTxtTable:1;				//  文字列番号設定済みフラグ1:使用する0:未設定
	unsigned short	xxx:13;						//  予約
#else /* CPU_BIGEND */
	unsigned short	xxx:13;						//  予約
	unsigned short	nSetTxtTable:1;				//  文字列番号設定済みフラグ1:使用する0:未設定
	unsigned short	nMessageCompatible:1;		//	メッセージ互換モード1:有り0:無し
	unsigned short	nTxtTable:1;				//  文字列テーブル使用有無	
#endif /* CPU_BIGEND */
	WORD	wTxtIndex;							//  文字列番号（文字列テーブルを直接指定で使用）
	WORD	wTxtState;							//  状態数,状態設定しない場合は｢0｣
	WORD	wRelationNum;						//	関連付け情報数（文字列番号が設定されていない場合は、数をカウントしない）
	WORD	wBackColorNum;						// 背景色数(初期値フォントと同じ場合は、カウントしない)
	WORD	wFontNum;							// フォント数(初期値フォントと同じ場合は、カウントしない)
	WORD	wPage;								//	画面番号（本部品が配置されている画面の番号）
	ADDRESS_NUM		addrTxtChange;				//  テキスト切換間接指定アドレス
													// 間接指定する：data.nType=TYPE_LOCAL
													// 間接指定しない：data.wType=TYPE_WORD(値:0)
	ADDRESS_NUM	addrTxtState;					//	状態切換アドレス
	PANEL_CONTENTS_RELATION*	ppnlRelation;	//	関連情報のポインタ
	PANEL_CONTENTS_COLOR*	ppnlBackColor;		//	背景色情報のポインタ
	PANEL_CONTENTS_CAPTION*	ppnlCaption;		//	フォント情報のポインタ
} PANEL_LABEL2_OPTION, *PPANEL_LABEL2_OPTION;

/*** ラベル部品拡張情報エンディアン変換用構造体 [NSV700] ***/
typedef struct _PANEL_LABEL2_OPTION_END{
	WORD			wStructSize;				//  本構造体のサイズ
	short			nBitFld;
	WORD			wTxtIndex;					//  テキストテーブルのインデックス
	WORD	wTxtState;							//  状態数,状態設定しない場合は｢0｣
	WORD	wRelationNum;						//	関連付け情報数（文字列番号が設定されていない場合は、数をカウントしない）
	WORD	wBackColorNum;						// 背景色数(初期値フォントと同じ場合は、カウントしない)
	WORD	wFontNum;							// フォント数(初期値フォントと同じ場合は、カウントしない)
	WORD	wPage;								//	画面番号（本部品が配置されている画面の番号）
	ADDRESS_NUM		addrTxtChange;				//  テキスト切換間接指定アドレス
													// 間接指定する：data.nType=TYPE_LOCAL
													// 間接指定しない：data.wType=TYPE_WORD(値:0)
	ADDRESS_NUM	addrTxtState;					//	状態切換アドレス
	PANEL_CONTENTS_RELATION*	ppnlRelation;	//	関連情報のポインタ
	PANEL_CONTENTS_COLOR*	ppnlBackColor;		//	背景色情報のポインタ
	PANEL_CONTENTS_CAPTION*	ppnlCaption;		//	フォント情報のポインタ
} PANEL_LABEL2_OPTION_END, *PPANEL_LABEL2_OPTION_END;

//  ラベルUSER動画構造体(BLDR) for Ver2
typedef struct _PANEL_LABEL2_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nDraw    :1;                 //  1:塗潰し 
    unsigned short nEdge    :1;                 //  1:枠表示 
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOption	:1;					//  拡張情報有無 [NSV700]
    unsigned short xxx      :4;                 //  予約(0固定)
    unsigned short nBkColor :8;                 //  背景の色(塗潰し時) 
    //Ver4 多言語対応 2002.12.12 >>
	//unsigned short yyy    :8;                 //  予約(0固定)
	unsigned short nCCode   :1;                 //  文字コード
	unsigned short yyy      :7;                 //  予約(0固定)
	//Ver4 多言語対応 2002.12.12 <<
#else /* SH系 (上位から)*/
    unsigned short xxx      :4;                 //  予約(0固定)
	unsigned short nOption	:1;					//  拡張情報有無 [NSV700]
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short nEdge    :1;                 //  1:枠表示 
    unsigned short nDraw    :1;                 //  1:塗潰し 
    unsigned short nLang    :8;                 //  言語数 
    //Ver4 多言語対応 2002.12.12 >>
	//unsigned short yyy    :8;                 //  予約(0固定)
	unsigned short yyy      :7;                 //  予約(0固定)
	unsigned short nCCode   :1;                 //  文字コード
	//Ver4 多言語対応 2002.12.12 <<
    unsigned short nBkColor :8;                 //  背景の色(塗潰し時) 
#endif /* CPU_BIGEND */
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef UNICODE
    _TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

    NUM_NUM_RUN numrCtrlDisp;                	//  制御：表示用 

	//	Ver.2	追加
#ifdef UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//	部品コメント
#endif
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	ADDRESS_NUM addressStrColor;				//	文字色間接指定
	ADDRESS_NUM addressLine;					//	ファイル行指定
//	PADDRESS_FILE paddressFile;					//	ファイル名指定（言語数分)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectString:1;			//	1:文字列の間接指定
	unsigned short nIndirectStrColor:1;			//	1:文字色の間接指定
	unsigned short nFlicker:1;					//  1:フリッカする
//	unsigned short zzz:2;						//	予約(0固定)
    unsigned short nZeroClr :1;                 //  ﾌｧｲﾙ0行指定で表示ｸﾘｱ 99.8.2
    unsigned short nBmpData :1;                 //  TrueTypeBitmap
	unsigned short nFrameSize:8;				//	枠のサイズ
#else /* SH系 (上位から)*/
	unsigned short nFrameSize:8;				//	枠のサイズ
    unsigned short nBmpData :1;                 //  TrueTypeBitmap
    unsigned short nZeroClr :1;                 //  ﾌｧｲﾙ0行指定で表示ｸﾘｱ 99.8.2
	unsigned short nFlicker:1;					//  1:フリッカする
	unsigned short nIndirectStrColor:1;			//	1:文字色の間接指定
	unsigned short nIndirectString:1;			//	1:文字列の間接指定
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
#endif /* CPU_BIGEND */
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
#ifdef _LINUX
	BYTE bDmy;
#endif
	WORD wFlickerIndex;							//	フリッカ番号
	NUM_NUM_RUN numrBkColor;					//	背景色(間接指定)
	NUM_NUM_RUN numrFlicker;					//	フリッカタイミング
	NUM_NUM_RUN numrFrame;						//	枠の凹凸(間接指定アドレス)
	NUM_NUM_RUN numrStrColor;					//	文字色間接指定
	NUM_NUM_RUN numrLine;						//	ファイル行指定
	NUM_NUM_RUN numrLine2;						//	ファイル行指定2
	unsigned short nBlink:1;					//	フリッカ状態 0:OFF 1:ON
	unsigned short nChanged:1;					//	表示関係変化 0:なし 1:あり
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
												//    1=描画しない、2=重なり描画終了
	unsigned short nDisp:1;						//	表示中
	unsigned short nState:1;					//	状態 0:OFF 1:ON
	unsigned short nInit:1;						//	初期状態
	unsigned short nTransparent:1;				//	初期状態
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
	unsigned short nDispAll:1;                  // 全体表示要求フラグ 2000.12.02
	unsigned short bFlickerIn:3;                // [NSV700] フリッカタイプ
	unsigned short xxxx:3;						//	予約(0固定)
	_TCHAR **pszDisp;							//	ファイル取得文字列

	short *nFontNum;
	WORD *wFileType;
	WORD *wExtType;
	BYTE byRGB[3];
	long lSize;
	void **pTTBitmap;

	PPANEL_LABEL2_OPTION pOption;				//  拡張情報有無 [NSV700]
	TCHAR*					pContents;			//  コンテンツ[NSV700]
	NUM_NUM_RUN	numrTxtChange;					//	テキスト切換間接指定アドレス
													// 間接指定する：data.nType=TYPE_LOCAL
													// 間接指定しない：data.wType=TYPE_WORD(値:0)
	NUM_NUM_RUN	numrTxtState;					//	状態切換アドレス

	//  [APT12-008] ラベル部品で同じコンテンツを再読出ししないように、コンテンツの情報を保持しておく（性能改善）
	short sContentsID;
	short sContentsLang;

} PANEL_LABEL2_RUN, *PPANEL_LABEL2_RUN;

/*****************************************************************************/
/* Endian変換 */
//  ラベルUSER動画構造体(BLDR) for Ver2
typedef struct _PANEL_LABEL2_END {
	short	nBitFld1;
	short	nBitFld2;
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef UNICODE
    _TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	//	Ver.2	追加
#ifdef UNICODE
	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
#else
	TCHAR szComment[(MAX_COMMENT+1)*2];				//	部品コメント
#endif
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	ADDRESS_NUM addressStrColor;				//	文字色間接指定
	ADDRESS_NUM addressLine;					//	ファイル行指定
//	PADDRESS_FILE paddressFile;					//	ファイル名指定（言語数分)
	short	nBitFld3;
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
	BYTE bDmy;
	WORD wFlickerIndex;							//	フリッカ番号

} PANEL_LABEL2_END, *PPANEL_LABEL2_END;

#pragma pack()
