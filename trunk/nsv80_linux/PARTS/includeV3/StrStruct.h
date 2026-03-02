#define BLDPARTSSTRUCT PANEL_STRING31
#define PBLDPARTSSTRUCT PPANEL_STRING31
#define RUNPARTSSTRUCT PANEL_STRING3_RUN
#define PRUNPARTSSTRUCT PPANEL_STRING3_RUN
#define MAX_COMMENT	32
#pragma pack(2)
#define KEY_AUTO_BOTTOM 0                       //  自動計算 
#define KEY_AUTO_TOP	1						//	自動計算
#define KEY_WIN_LEFT_TOP 2						//  ウィンドウの左上
#define KEY_WIN_RIGHT_TOP 3						//  ウィンドウの右上
#define KEY_WIN_LEFT_BOTTOM 4					//  ウィンドウの左下
#define KEY_WIN_RIGHT_BOTTOM 5					//  ウィンドウの右下
#define KEY_WIN_CENTER 6						//  ウィンドウの中央
#define KEY_INPUT 7								//  直接指定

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

typedef struct _PANEL_POPUP_MENU {
// Y.Tsuji 95対応 >>
//	TCHAR szItem[MAX_COMMENT+1];			//	表示項目名
	WCHAR szItem[MAX_COMMENT+1];			//	表示項目名
// << Y.Tsuji 95対応
}PANEL_POPUP_MENU,*PPANEL_POPUP_MENU;

typedef struct _PANEL_STRING3 {
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    WORD nLen;                                  //  文字列長 
    unsigned short nDraw    :1;                 //  1:塗潰し 
    unsigned short nNoEdge  :1;                 //  1:枠非表示 
    unsigned short nBkColor :8;                 //  背景の色(塗潰し時) 
    unsigned short yyy      :6;                 //  予約(0固定)
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nUnicode :1;                 //  1:リソースはunicode
    unsigned short nKeyType :4;                 //  キーボード種類 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short xxx      :2;                 //  予約(0固定)
    PPANEL_CAPTION5 pCaption;                   //  銘板情報へのポインタ 
// Y.Tsuji 95対応 >>
//	_TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
// << Y.Tsuji 95対応
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

//	Ver.2	追加
// Y.Tsuji 95対応 >>
//	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
	WCHAR szComment[MAX_COMMENT+1];				//	部品コメント
// << Y.Tsuji 95対応
	ADDRESS_NUM	addressCtrlParts;				//	制御:全体
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressWrite;					//	文字確定時の入力アドレス
	PADDRESS_NUM paddressStrColor;				//	文字間接指定
	WORD wMessageNo;							//	書込み確認メッセージNO(0:標準 1～:指定メッセージ)
	WORD wFlickerIndex;							//	フリッカインデックス
	WORD wKey;									//	キー番号

	WORD wPopupWidth;							//	ポップアップ横幅
	WORD wPopupMenuNum;							//	ポップアップメニュー数(注意：ポップアップは言語毎にあるので、このメンバーは使用ない)
	PPANEL_POPUP_MENU pppmMenu;					//	ポップアップメニュー

	WORD wKeyPosX;								//	横キーポジション
	WORD wKeyPosY;								//	縦キーポジション
	unsigned short nKeyPlace :4;				//	表示位置
	unsigned short nFocus:1;					//	フォーカス移動時の処理 0:ｷｬﾝｾﾙ 1:確定
	unsigned short nPopup:1;					//	1:ポップアップメニュー使用
	unsigned short nBigSize:1;					//	1:大きいサイズのキーボード使用
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nFlicker:1;					//  1:フリッカする
	unsigned short nSetReady:1;					//  1:値確定時にON
    unsigned short nDmy1:4;
    unsigned short zzz      :8;                 //  予約(0固定)
	unsigned short nPassword:4;					//	パスワード番号
    unsigned short nDmy2:4;
	unsigned short nFrameSize:8;				//	枠のサイズ
    unsigned short nDmy3:8;
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
	BYTE bDmy1;

	IPSS_MACRO dMacro[4][2];						//  マクロ
	WORD wPage;
	ADDRESS_NUM addressRefresh;
	unsigned short nMacroInput:1;
	unsigned short nMacroBWrite:1;
	unsigned short nMacroAWrite:1;
	unsigned short nMacroChange:1;
	unsigned short nInputType:4;
	unsigned short nSpare1:8;
}PANEL_STRING3, *PPANEL_STRING3;

//	2000/2/12	追加	->>
typedef struct _PANEL_STRING31 {
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    WORD nLen;                                  //  文字列長 
    unsigned short nDraw    :1;                 //  1:塗潰し 
    unsigned short nNoEdge  :1;                 //  1:枠非表示 
    unsigned short nBkColor :8;                 //  背景の色(塗潰し時) 
	unsigned short nIndirectInput :1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp  :1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nInputClear    :2;			//  NSV6 入力開始時文字ｸﾘｱ有無(0:無 1:有)
	unsigned short nTempInput     :1;			//  NSV6 ﾃﾝﾎﾟﾗﾘ入力有無(0:無 1:有)
    unsigned short yyy      :1;                 //  予約(0固定)
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nUnicode :1;                 //  1:リソースはunicode
    unsigned short nKeyType :4;                 //  キーボード種類 
    unsigned short nLang    :8;                 //  言語数 
												//< 2003.02.25 mod by V4.0追加機能改善
    unsigned short nEchoBack:1;                 //< *エコバックフラグ(0:しない／1:する)
    unsigned short nUnicodeType:1;				//< Unicode 0:UTF16,1:UTF8

    PPANEL_CAPTION5 pCaption;                   //  銘板情報へのポインタ 
#ifdef WIN95
    _TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#else
    _TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

//	Ver.2	追加
#ifdef WIN95
	TCHAR szComment[(MAX_COMMENT+1)*2];				//	部品コメント
#else
	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
#endif
	ADDRESS_NUM	addressCtrlParts;				//	制御:全体
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressWrite;					//	文字確定時の入力アドレス
	PADDRESS_NUM paddressStrColor;				//	文字間接指定
	WORD wMessageNo;							//	書込み確認メッセージNO(0:標準 1～:指定メッセージ)
	WORD wFlickerIndex;							//	フリッカインデックス
	WORD wInputNo;								//  NSV5:入力ﾌｫｰｶｽ移動順序(キー番号から変更)

	WORD wPopupWidth;							//	ポップアップ横幅
	WORD wPopupMenuNum;							//	ポップアップメニュー数(注意：ポップアップは言語毎にあるので、このメンバーは使用ない)
	PPANEL_POPUP_MENU pppmMenu;					//	ポップアップメニュー

	WORD wKeyPosX;								//	横キーポジション
	WORD wKeyPosY;								//	縦キーポジション

	// nBitFld3
	unsigned short nKeyPlace :4;				//	表示位置
	unsigned short nFocus:1;					//	フォーカス移動時の処理 0:
	unsigned short nPopup:1;					//	1:ポップアップメニュー使用
	unsigned short nBigSize:1;					//	1:大きいサイズのキーボード使用
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nFlicker:1;					//  1:フリッカする
	unsigned short nSetReady:1;					//  1:値確定時にON
	unsigned short nLimitOtherInput:4;			//	入力制限 0:制限しない, 1:機能部品からの入力禁止, 2:BCRからの入力禁止 [NSV830]

	// nBitFld4
    unsigned short zzz      :8;                 //  予約(0固定)
	unsigned short nPassword:4;					//	パスワード番号
    unsigned short nDmy2:4;

	// nBitFld5
	unsigned short nFrameSize:8;				//	枠のサイズ
    unsigned short nDmy3:8;
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
	BYTE bDmy1;
//	Ver.3	追加
	IPSS_MACRO dMacro[4][2];						//  マクロ
	WORD wPage;
	ADDRESS_NUM addressRefresh;
	unsigned short nMacroInput:1;
	unsigned short nMacroBWrite:1;
	unsigned short nMacroAWrite:1;
	unsigned short nMacroChange:1;
	unsigned short nInputType:4;
	unsigned short nSpace:1;
	unsigned short nStrColor:1;					// 文字間接指定有り無し
	unsigned short nNull:1;						// [NSV660] スペース埋め
	unsigned short nSpare:5;
// Ver.3.01追加		20000.2.12
	ADDRESS_NUM	addressStrColor;				//	文字間接指定
}PANEL_STRING31, *PPANEL_STRING31;
//	2000/2/12	追加

typedef struct _PANEL_STRING3_RUN {
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    WORD nLen;                                  //  文字列長 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nDraw    :1;                 //  1:塗潰し 
    unsigned short nNoEdge  :1;                 //  1:枠非表示 
    unsigned short nBkColor :8;                 //  背景の色(塗潰し時) 
	unsigned short nIndirectInput :1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp  :1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nInputClear    :2;			//  NSV6 入力開始時文字ｸﾘｱ有無(0:無 1:有)
	unsigned short nTempInput     :1;			//  NSV6 ﾃﾝﾎﾟﾗﾘ入力有無(0:無 1:有)
    unsigned short yyy      :1;                 //  予約(0固定)

    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
    unsigned short nUnicode :1;                 //  1:リソースはunicode
    unsigned short nKeyType :4;                 //  キーボード種類 
    unsigned short nLang    :8;                 //  言語数 
												//< 2003.02.25 mod by V4.0追加機能改善
    unsigned short nEchoBack:1;                 //< *エコバックフラグ(0:しない／1:する)
    unsigned short nUnicodeType:1;				//< Unicode 0:UTF16,1:UTF8
#else /* SH系 (上位から)*/
    unsigned short yyy      :1;                 //  予約(0固定)
	unsigned short nTempInput     :1;			//  NSV6 ﾃﾝﾎﾟﾗﾘ入力有無(0:無 1:有)
	unsigned short nInputClear    :2;			//  NSV6 入力開始時文字ｸﾘｱ有無(0:無 1:有)
	unsigned short nIndirectDisp  :1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput :1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
    unsigned short nBkColor :8;                 //  背景の色(塗潰し時) 
    unsigned short nNoEdge  :1;                 //  1:枠非表示 
    unsigned short nDraw    :1;                 //  1:塗潰し 
												//< 2003.02.25 mod by V4.0追加機能改善
    unsigned short nUnicodeType:1;				//< Unicode 0:UTF16,1:UTF8
    unsigned short nEchoBack:1;                 //< *エコバックフラグ(0:しない／1:する)
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nKeyType :4;                 //  キーボード種類 
    unsigned short nUnicode :1;                 //  1:リソースはunicode
    unsigned short nConf    :1;                 //  1:書込確認DIALOG表示 
#endif /* CPU_BIGEND */
    PPANEL_CAPTION5 pCaption;                   //  銘板情報へのポインタ 
// Y.Tsuji 95対応 >>
//	_TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
// << Y.Tsuji 95対応
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	//	Ver.1	RUN
    NUM_NUM_RUN numrCtrlInput;               	//  制御：入力用 
    NUM_NUM_RUN numrCtrlDisp;                	//  制御：表示用 
    _TCHAR *pszDisp;           					//  表示文字列
    _TCHAR *pszInput;                           //  入力文字列


//	Ver.2	追加
// Y.Tsuji 95対応 >>
//	TCHAR szComment[MAX_COMMENT+1];				//	部品コメント
	WCHAR szComment[MAX_COMMENT+1];				//	部品コメント
// << Y.Tsuji 95対応
	ADDRESS_NUM	addressCtrlParts;				//	制御:全体
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressWrite;					//	文字確定時の入力アドレス
	PADDRESS_NUM paddressStrColor;				//	文字間接指定
	WORD wMessageNo;							//	書込み確認メッセージNO(0:標準 1～:指定メッセージ)
	WORD wFlickerIndex;							//	フリッカインデックス
	WORD wInputNo;								//  NSV5:入力ﾌｫｰｶｽ移動順序(キー番号から変更)

	WORD wPopupWidth;							//	ポップアップ横幅
	WORD wPopupMenuNum;							//	ポップアップメニュー数(注意：ポップアップは言語毎にあるので、このメンバーは使用ない)
	PPANEL_POPUP_MENU pppmMenu;					//	ポップアップメニュー

	WORD wKeyPosX;								//	横キーポジション
	WORD wKeyPosY;								//	縦キーポジション
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	// nBitFld3
	unsigned short nKeyPlace :4;				//	表示位置
	unsigned short nFocus:1;					//	フォーカス移動時の処理 0:
	unsigned short nPopup:1;					//	1:ポップアップメニュー使用
	unsigned short nBigSize:1;					//	1:大きいサイズのキーボード使用
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nFlicker:1;					//  1:フリッカする
	unsigned short nSetReady:1;					//  1:値確定時にON
	unsigned short nLimitOtherInput:4;			//	入力制限 0:制限しない, 1:機能部品からの入力禁止, 2:BCRからの入力禁止 [NSV830]

	// nBitFld4
    unsigned short zzz      :8;                 //  予約(0固定)
	unsigned short nPassword:4;					//	パスワード番号
    unsigned short nDmy2:4;

	// nBitFld5
	unsigned short nFrameSize:8;				//	枠のサイズ
    unsigned short nDmy3:8;
#else /* SH系 (上位から)*/
	// nBitFld3
	unsigned short nLimitOtherInput:4;			//	入力制限 0:制限しない, 1:機能部品からの入力禁止, 2:BCRからの入力禁止 [NSV830]
	unsigned short nSetReady:1;					//  1:値確定時にON
	unsigned short nFlicker:1;					//  1:フリッカする
	unsigned short nIndirectFrame:1;			//	1:枠のON/OFF間接指定
	unsigned short nIndirectColor:1;			//	1:背景色の間接指定
	unsigned short nBlinkAddress:1;				//	1:指定アドレスのONでフリッカ開始
	unsigned short nBigSize:1;					//	1:大きいサイズのキーボード使用
	unsigned short nPopup:1;					//	1:ポップアップメニュー使用
	unsigned short nFocus:1;					//	フォーカス移動時の処理 0:
	unsigned short nKeyPlace :4;				//	表示位置

	// nBitFld4
    unsigned short nDmy2:4;
	unsigned short nPassword:4;					//	パスワード番号
    unsigned short zzz      :8;                 //  予約(0固定)

	// nBitFld5
    unsigned short nDmy3:8;
	unsigned short nFrameSize:8;				//	枠のサイズ
#endif /* CPU_BIGEND */
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
	BYTE bDmy1;
	//	Ver.2	RUN
	NUM_NUM_RUN	numrCtrlParts;				//	制御:全体
	NUM_NUM_RUN numrBkColor;					//	背景色(間接指定)
	NUM_NUM_RUN numrFrame;					//	枠の凹凸(間接指定アドレス)
	NUM_NUM_RUN numrFlicker;					//	フリッカタイミング
	NUM_NUM_RUN numrWrite;					//	文字確定時の入力アドレス
	PNUM_NUM_RUN pnumrStrColor;				//	文字間接指定
	unsigned short nBlink:1;					//	フリッカ状態 0:OFF 1:ON
//	unsigned short nChanged:1;					//	表示関係変化 0:なし 1:あり
	unsigned short nChanged:2;					//	表示関係変化 0:なし 1:あり
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
												//    1=描画しない、2=重なり描画終了
	unsigned short nDisp:1;						//	表示中
	unsigned short nState:1;					//	状態 0:OFF 1:ON
	unsigned short nInputChanged:1;				//  文字入力ありフラグ
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
#ifdef _LINUX
	unsigned short bFlickerIn:3;				//  [NSV700]フリッカタイプ	
	unsigned short xxxx:1;						//	予約(0固定)
	unsigned short nStringsOK:1;				//  1:文字列有効になった 0:一度も有効になってない
	unsigned short nValidStrings:1;				//  1:文字列有効 0:無効
	unsigned short nNotDisped:1;				//  1:表示されなかった 0:表示された
#else
	unsigned short xxxx:7;						//	予約(0固定)
#endif
	WORD *pPopupNum;								//	ポップアップ用
	short *nFontNum;

	IPSS_MACRO dMacro[4][2];						//  マクロ
	WORD wPage;
	ADDRESS_NUM addressRefresh;
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nMacroInput:1;
	unsigned short nMacroBWrite:1;
	unsigned short nMacroAWrite:1;
	unsigned short nMacroChange:1;
	unsigned short nInputType:4;
	unsigned short nSpace:1;
	unsigned short nStrColor:1;					// 文字間接指定有り無し
	unsigned short nNull:1;						// [NSV660] スペース埋め
	unsigned short nSpare1:5;
#else /* SH系 (上位から)*/
	unsigned short nSpare1:5;
	unsigned short nNull:1;						// [NSV660] スペース埋め
	unsigned short nStrColor:1;					// 文字間接指定有り無し
	unsigned short nSpace:1;
	unsigned short nInputType:4;
	unsigned short nMacroChange:1;
	unsigned short nMacroAWrite:1;
	unsigned short nMacroBWrite:1;
	unsigned short nMacroInput:1;
#endif /* CPU_BIGEND */
// Ver.3.01追加		20000.2.12
	ADDRESS_NUM	addressStrColor;				//	文字間接指定
	unsigned short nSpare2;
	NUM_NUM_RUN numrRefresh;
	NUM_NUM_RUN numrStrColor;
	NUM_NUM_RUN numrStrTop;						//	文字列データ先頭

	short nDispAfterKeyin;
}PANEL_STRING3_RUN, *PPANEL_STRING3_RUN;

/*****************************************************************************/
/* Endian変換 */
#ifdef _LINUX
typedef struct _PANEL_STRING3_END {
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    WORD nLen;                                  //  文字列長 
	short	nBitFld1;
	short	nBitFld2;
    PPANEL_CAPTION5 pCaption;                   //  銘板情報へのポインタ 
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

//	Ver.2	追加
	WCHAR szComment[MAX_COMMENT+1];				//	部品コメント
	ADDRESS_NUM	addressCtrlParts;				//	制御:全体
	ADDRESS_NUM addressBkColor;					//	背景色(間接指定)
	ADDRESS_NUM addressFrame;					//	枠の凹凸(間接指定アドレス)
	ADDRESS_NUM addressFlicker;					//	フリッカタイミング
	ADDRESS_NUM addressWrite;					//	文字確定時の入力アドレス
	PADDRESS_NUM paddressStrColor;				//	文字間接指定
	WORD wMessageNo;							//	書込み確認メッセージNO(0:標準 1～:指定メッセージ)
	WORD wFlickerIndex;							//	フリッカインデックス
	WORD wInputNo;								//  NSV5:入力ﾌｫｰｶｽ移動順序(キー番号から変更)

	WORD wPopupWidth;							//	ポップアップ横幅
	WORD wPopupMenuNum;							//	ポップアップメニュー数(注意：ポップアップは言語毎にあるので、このメンバーは使用ない)
	PPANEL_POPUP_MENU pppmMenu;					//	ポップアップメニュー

	WORD wKeyPosX;								//	横キーポジション
	WORD wKeyPosY;								//	縦キーポジション
	short	nBitFld3;
	short	nBitFld4;
	short	nBitFld5;
	BYTE bUpperLeftColor;						//	左上枠色
	BYTE bLowerRightColor;						//	右下枠色
	BYTE bEdgeColor;							//	縁色
#ifdef _LINUX
	BYTE bDmy1;
#endif
	IPSS_MACRO dMacro[4][2];						//  マクロ
	WORD wPage;
	ADDRESS_NUM addressRefresh;
	short	nBitFld6;
	ADDRESS_NUM	addressStrColor;				//	文字間接指定
}PANEL_STRING3_END, *PPANEL_STRING3_END;
#endif /* CPU_BIGEND */

#pragma pack()
