#define BLDPARTSSTRUCT PANEL_LIST3
#define PBLDPARTSSTRUCT PPANEL_LIST3
#define RUNPARTSSTRUCT PANEL_LIST3_RUN
#define PRUNPARTSSTRUCT PPANEL_LIST3_RUN
#define MAX_COMMENT	32
#pragma pack(2)
enum {
	UPARROW,
	DOWNARROW,
	DOUBLEUPARROW,
	DOUBLEDOWNARROW,
};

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

typedef struct _PANEL_LIST3 {
    unsigned short nType    :4;                 //  リストタイプ 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nUnicode :1;                 //  1:リソースはunicode
    unsigned short nOnlyBar :1;                 //  1:バーのみ再表示(ラン)
    unsigned short xxx      :1;                 //  予約(0固定)
    WORD wMaxLines;                             //  最大行番号 
    WORD wMaxLen;                               //  １行文字列長 
    WORD wMaxPage;                              //  最大ページ
    WORD yyy;                                   //  予約(0固定) 
    BYTE bColor;                                //  選択バーの色 
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressPage;                    //  表示ページ
    ADDRESS_NUM addressTop;                     //  先頭行格納先
    ADDRESS_NUM addressSel;                     //  選択行番号格納先
    ADDRESS_NUM addressSelString;               //  選択文字列格納先
    ADDRESS_NUM addressReDisp;                  //  リスト再表示
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PPANEL_CAPTION4 pCaption;                   //  銘板情報へのポインタ 
// Y.Tsuji 95対応 >>
//	_TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
// << Y.Tsuji 95対応
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	// Ver.2	追加
// Y.Tsuji 95対応 >>
//	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
	WCHAR szComment[MAX_COMMENT+1];				//	部品コメント
// << Y.Tsuji 95対応
	ADDRESS_NUM	addressCtrlParts;				//	制御:全体
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nDraw:1;						//	1:背景の塗り潰し
	unsigned short nDispScroll:1;				//	1:スクロールバー表示
	unsigned short nOneLineScroll:1;			//	1:1行スクロール表示
	unsigned short nMultiLineScroll:1;			//	1:複数行スクロール表示
	unsigned short nDispBar:1;					//	1:選択バー表示
	unsigned short nWriteLine:1;				//	1:行番号書込
	unsigned short nWriteString:1;				//	1:文字列書込
	unsigned short nFlicker:1;					//	1:フリッカする
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nEdge:1;						//	1:縁あり
	unsigned short nPageChange:1;				//	1:ブロック切換えあり
	unsigned short nListTop:1;					//	1:表示先頭切換えあり
	unsigned short nRedraw:1;					//	1:リスト再表示あり
	unsigned short nUnicodeType:1;				//	Unicode 0:UTF16,1:UTF8
	unsigned short nBarWidth:8;					//	横サイズ
	unsigned short nButtonHeight:8;				//	ボタン縦サイズ
	unsigned short nPassword:4;					//	パスワード番号
	unsigned short nScrollType:4;				//	複数スクロールタイプ
	unsigned short nFrameSize:8;				//	枠のサイズ
	WORD wFlickerIndex;							//	フリッカ番号
	WORD wScrollSize;							//	複数スクロールサイズ
	WORD wKey;									//	キー番号
	BYTE bBkColor;								//	背景色(塗り潰し時)
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色

	// Ver3追加
	IPSS_MACRO dMacro[1][2];
	unsigned short nMacroSelect:1;
	unsigned short nIndirectFile:1;
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nSpare:12;
	ADDRESS_NUM addressIndirectFile;
} PANEL_LIST3, *PPANEL_LIST3;

typedef struct _PANEL_LIST3_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nType    :4;                 //  リストタイプ 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nUnicode :1;                 //  1:リソースはunicode
    unsigned short nOnlyBar :1;                 //  1:バーのみ再表示(ラン)
    unsigned short xxx      :1;                 //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx      :1;                 //  予約(0固定)
    unsigned short nOnlyBar :1;                 //  1:バーのみ再表示(ラン)
    unsigned short nUnicode :1;                 //  1:リソースはunicode
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nType    :4;                 //  リストタイプ 
#endif /* CPU_BIGEND */
    WORD wMaxLines;                             //  最大行番号 
    WORD wMaxLen;                               //  １行文字列長 
    WORD wMaxPage;                              //  最大ページ
    WORD yyy;                                   //  予約(0固定) 
    BYTE bColor;                                //  選択バーの色 
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressPage;                    //  表示ページ
    ADDRESS_NUM addressTop;                     //  先頭行格納先
    ADDRESS_NUM addressSel;                     //  選択行番号格納先
    ADDRESS_NUM addressSelString;               //  選択文字列格納先
    ADDRESS_NUM addressReDisp;                  //  リスト再表示
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PPANEL_CAPTION4 pCaption;                   //  銘板情報へのポインタ 
// Y.Tsuji 95対応 >> 
//	_TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
	WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
// << Y.Tsuji 95対応
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	// Ver.1	RUN
    NUM_NUM_RUN numrPage;                       //  表示ページ
    NUM_NUM_RUN numrTop;                     	//  先頭行格納先
    NUM_NUM_RUN numrSel;                     	//  選択行番号格納先
    NUM_NUM_RUN numrSelString;               	//  選択文字列格納先
    NUM_NUM_RUN numrReDisp;                     //  リスト再表示
    NUM_NUM_RUN numrCtrlInput;               	//  制御：入力用 
    NUM_NUM_RUN numrCtrlDisp;                	//  制御：表示用 
	BYTE *pbListBuf;							//	リスト表示文字バッファ
    short nLastSel; 		                  	//  前回選択行位置(画面上)

	// Ver.2	追加
// Y.Tsuji 95対応 >> 
//	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
	WCHAR szComment[MAX_COMMENT+1];				//	部品コメント
// << Y.Tsuji 95対応
	ADDRESS_NUM	addressCtrlParts;				//	制御:全体
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nDraw:1;						//	1:背景の塗り潰し
	unsigned short nDispScroll:1;				//	1:スクロールバー表示
	unsigned short nOneLineScroll:1;			//	1:1行スクロール表示
	unsigned short nMultiLineScroll:1;			//	1:複数行スクロール表示
	unsigned short nDispBar:1;					//	1:選択バー表示
	unsigned short nWriteLine:1;				//	1:行番号書込
	unsigned short nWriteString:1;				//	1:文字列書込
	unsigned short nFlicker:1;					//	1:フリッカする
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nEdge:1;						//	1:縁あり
	unsigned short nPageChange:1;				//	1:ブロック切換えあり
	unsigned short nListTop:1;					//	1:表示先頭切換えあり
	unsigned short nRedraw:1;					//	1:リスト再表示あり
	unsigned short nUnicodeType:1;				//	Unicode 0:UTF16,1:UTF8
	unsigned short nBarWidth:8;					//	横サイズ
	unsigned short nButtonHeight:8;				//	ボタン縦サイズ
	unsigned short nPassword:4;					//	パスワード番号
	unsigned short nScrollType:4;				//	複数スクロールタイプ
	unsigned short nFrameSize:8;				//	枠のサイズ
#else /* SH系 (上位から)*/
	unsigned short nUnicodeType:1;				//	Unicode 0:UTF16,1:UTF8
	unsigned short nRedraw:1;					//	1:リスト再表示あり
	unsigned short nListTop:1;					//	1:表示先頭切換えあり
	unsigned short nPageChange:1;				//	1:ブロック切換えあり
	unsigned short nEdge:1;						//	1:縁あり
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nFlicker:1;					//	1:フリッカする
	unsigned short nWriteString:1;				//	1:文字列書込
	unsigned short nWriteLine:1;				//	1:行番号書込
	unsigned short nDispBar:1;					//	1:選択バー表示
	unsigned short nMultiLineScroll:1;			//	1:複数行スクロール表示
	unsigned short nOneLineScroll:1;			//	1:1行スクロール表示
	unsigned short nDispScroll:1;				//	1:スクロールバー表示
	unsigned short nDraw:1;						//	1:背景の塗り潰し
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始

	unsigned short nButtonHeight:8;				//	ボタン縦サイズ
	unsigned short nBarWidth:8;					//	横サイズ
	unsigned short nFrameSize:8;				//	枠のサイズ
	unsigned short nScrollType:4;				//	複数スクロールタイプ
	unsigned short nPassword:4;					//	パスワード番号
#endif /* CPU_BIGEND */
	WORD wFlickerIndex;							//	フリッカ番号
	WORD wScrollSize;							//	複数スクロールサイズ
	WORD wKey;									//	キー番号
	BYTE bBkColor;								//	背景色(塗り潰し時)
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色

	// Ver.2	RUN
	NUM_NUM_RUN	numrCtrlParts;					//	制御:全体
	NUM_NUM_RUN numrBkColor;					//	背景色(間接指定)
	NUM_NUM_RUN numrFlicker;					//	フリッカタイミング
	NUM_NUM_RUN numrFrame;						//	枠の凹凸(間接指定アドレス)
	unsigned short nBlink:1;					//	フリッカ状態 0:OFF 1:ON
	unsigned short nChanged:1;					//	表示関係変化 0:なし 1:あり
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
												//    1=描画しない、2=重なり描画終了
	unsigned short nDisp:1;						//	表示中
	unsigned short nState:1;					//	状態 0:OFF 1:ON
	unsigned short nInit:1;						//	
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
	unsigned short nDispAll:1;                  // 全体表示要求フラグ 2000.12.02
	unsigned short xxxx:7;						//	予約(0固定)

	short *nFontNum;

	IPSS_MACRO dMacro[1][2];
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nMacroSelect:1;
	unsigned short nIndirectFile:1;
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nSpare:12;
#else /* SH系 (上位から)*/
	unsigned short nSpare:12;
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectFile:1;
	unsigned short nMacroSelect:1;
#endif /* CPU_BIGEND */
	ADDRESS_NUM addressIndirectFile;
	unsigned short nSpare2;

	NUM_NUM_RUN numrIndirectFile;
	short nListDispLines;						// 現在のﾘｽﾄ表示行数
} PANEL_LIST3_RUN, *PPANEL_LIST3_RUN;

/*****************************************************************************/
/* Endian変換 */
#ifdef _LINUX
typedef struct _PANEL_LIST3_END {
	short	nBitFld1;
    WORD wMaxLines;                             //  最大行番号 
    WORD wMaxLen;                               //  １行文字列長 
    WORD wMaxPage;                              //  最大ページ
    WORD yyy;                                   //  予約(0固定) 
    BYTE bColor;                                //  選択バーの色 
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressPage;                    //  表示ページ
    ADDRESS_NUM addressTop;                     //  先頭行格納先
    ADDRESS_NUM addressSel;                     //  選択行番号格納先
    ADDRESS_NUM addressSelString;               //  選択文字列格納先
    ADDRESS_NUM addressReDisp;                  //  リスト再表示
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PPANEL_CAPTION4 pCaption;                   //  銘板情報へのポインタ 
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	// Ver.2	追加
	WCHAR szComment[MAX_COMMENT+1];				//	部品コメント
	ADDRESS_NUM	addressCtrlParts;				//	制御:全体
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	short	nBitFld2;
	short	nBitFld3;
	short	nBitFld4;
	WORD wFlickerIndex;							//	フリッカ番号
	WORD wScrollSize;							//	複数スクロールサイズ
	WORD wKey;									//	キー番号
	BYTE bBkColor;								//	背景色(塗り潰し時)
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色

	// Ver3追加
	IPSS_MACRO dMacro[1][2];
	short	nBitFld5;
	ADDRESS_NUM addressIndirectFile;
} PANEL_LIST3_END, *PPANEL_LIST3_END;
#endif /* CPU_BIGEND */

#pragma pack()
void GetButtonRect(void *pHandle, rect& r, rect& rBar, int nKind );
