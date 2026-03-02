
// 2000.11.09	流れ文字の速さの設定を追加(nFlowFast2)

//#ifndef _PNLCOMM_INC
//#define _PNLCOMM_INC 1

#include "pnlalarm.h"

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

//	VER2	--->
//	VER2マークがあるものはVer.2.00で変更・追加した内容である。
//	ただし、_TCHARについてはVER2では、TCHARに変更した。
//	これについてはVER2マークをつけていないので注意のこと。
//	*** 構造体追加時の注意 ***
//	構造体にメンバを追加するときは、これまでと互換性がなくならないように
//	注意すること。特に、ユーザDLLは現在の構造体を基に作成しており、
//	現在の構造体のメンバ位置をずらすことはできない
//	以下の構造体は、旧データとの互換のため、既存の範囲にメンバを追加せず、
//	構造体の最後に追加している。これらの構造体では、標準部品とユーザ部品で
//	コーディングの簡単のため、標準部品の構造体で、ユーザ部品の処理も実施する
//	ことはできない。特に注意すること。
//		数値部品、文字部品、リスト、特殊ボタン
//	*** S/W作成の注意 ***
//	プロジェクトファイルヘッダに、メッセージテーブル情報を記録すること
//	ただし、この構造体はプロジェクトヘッダ構造体には含まれない。
//	背景の色(リスト)と枠の色(文字、数値、リスト、ラベル、日付、時刻)を
//	追加したが、これらは、Ver1->Ver2への変換時にデフォルト色をセットすること
//	VER2	<---

#pragma pack(2)

/////////////////////////////////////////////////////////////////////////
//	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////

//  ==== 銘板 ====
#define CAPTION_MAX_LENGTH         64           //  銘板の長さ
#define CAPTION_ATTR_CENTER         0           //  中央
#define CAPTION_ATTR_TOP            1           //  上寄せ
#define CAPTION_ATTR_BOTTOM         2           //  下
#define CAPTION_ATTR_LEFT           1           //  左
#define CAPTION_ATTR_RIGHT          2           //  右

//  ==== フォント ====
#define FONT_NAME_LENGTH            32          //  フォント名の長さ
#define FONT_STYLE_NORMAL           0x0000      //  標準
#define FONT_STYLE_ITALIC           0x0001      //  斜体
#define FONT_STYLE_BOLD             0x0002      //  太字

//  ==== アドレスタイプ ====
#define TYPE_NON 0                              //  型未決定
#define TYPE_CHAR 1                             //  char型
#define TYPE_BYTE 2                             //  byte(unsigned char)型
#define TYPE_SHORT 3                            //  short型
#define TYPE_WORD 4                             //  WORD(unsigned short)型
#define TYPE_LONG 5                             //  long型
#define TYPE_ULONG 6                            //  unsigned long型
#define TYPE_FLOAT 7                            //  float型
#define TYPE_DOUBLE 8                           //  double型
#define TYPE_LINT 9                             //  long long
#define TYPE_ULINT 10                           //  unsigned long long
#define TYPE_RESERVE 11                         //  (予約)
#define TYPE_LOCAL 12                           //  ローカルデバイス
#define TYPE_LOCALL 13                          //  ローカルデバイス
#define TYPE_FILE 14                            //  ファイル
#define TYPE_LOCALLL 15                         //  ローカルデバイス
#define TYPE_RESERVE1 16                        //  (予約)
#define TYPE_RESERVE2 17                        //  (予約)
#define TYPE_SB 18                              //  共有メモリSB
#define TYPE_SW 19                              //  共有メモリSW

/////////////////////////////////////////////////////////////////////////
//	固有の物
//	Ver1互換を考慮し、元の構造体は残す
/////////////////////////////////////////////////////////////////////////
//  ==== ボタン動作 ====
#define BUTTON_ACTION_MOMENTARY     0           //  モーメンタリ
#define BUTTON_ACTION_ALTERNATE     1           //  オルタネート
#define BUTTON_ACTION_SET           2           //  セット
#define BUTTON_ACTION_RESET         3           //  リセット
//#define BUTTON_ACTION_MAX BUTTON_ACTION_RESET   //  ﾀｲﾌﾟ数

//  ==== ボタンタイプ ====
#define BUTTON_TYPE_SIMPLE          0           //  シンプル
#define BUTTON_TYPE_TYPE1           1           //  2照光Type1
#define BUTTON_TYPE_TYPE2           2           //  2照光Type2
//	VER2	--->
#define BUTTON_TYPE_SIMPLE2         3           //  シンプルType2
#define BUTTON_TYPE_TYPE3           4           //  2照光Type3
#define BUTTON_TYPE_TYPE4           5           //  2照光Type4
#define BUTTON_TYPE_SIMPLE3         6           //  シンプルType3
#define BUTTON_TYPE_SIMPLE4         7           //  シンプルType4
#define BUTTON_TYPE_MAX 8                       //  ﾀｲﾌﾟ数
//	VER2	<---

//  ==== ボタンその他 ====
#define BUTTON_LIBNAME_LENGTH       25          //  ライブラリ名の長さ
#define MAX_COMMENT 32                          //  コメント文字数

#define BUTTON_COLORS               4           //  色数

#define FILE_NAME_MAX 12                        //  ファイル名(拡張子込)

#define MY_VERSION 0x300						//  Parts Version
#define FLOW_SPEED_SLOW				5			//  流れ文字表示（遅い）の間隔
#define FLOW_RANGE_MAX				4			//  流れ文字表示（全部）の文字間隔

#define SHIFT_CLEAR					0			//  ずらす必要なし
#define SHIFT_SET					1			//  ずらしなしで描画した→次回流す時に2にする
#define SHIFT_NEXT					2			//  次回ずらす必要あり
#define SHIFT_END					3			//  ずらして描画した→次回流す時に0にする

//  アラーム表示動画構造体(BLDR)
typedef struct _PANEL_ALMDISP_USER{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD		szComment[MAX_COMMENT+1];       //  コメント
	short		nLangNo;						//  言語番号
	short		nBlink;							//  フリッカー番号
	short		nPassWord;						//  パスワードレベル
    unsigned short nLang        : 8;            //  言語数
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時)
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short nLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nDraw        : 1;            //  1:塗潰し
    unsigned short nNoEdge      : 1;            //  1:枠非表示
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
	unsigned short nState		: 1;			//	ON/OFF
	unsigned short nDispDate	: 1;			//	日付描画
	unsigned short nDispTime	: 1;			//	時刻描画
	unsigned short nPageJump	: 1;			//	ﾍﾟｰｼﾞｼﾞｬﾝﾌﾟ
	unsigned short nDelMsg		: 1;			//	ﾒｯｾｰｼﾞ削除
//  unsigned short xxx			: 7;            //  予約(0固定)
// VER3 -->
	unsigned short nDispAlarmH		: 1;		//  表示種別（重）
	unsigned short nDispAlarmM		: 1;		//  表示種別（中）
	unsigned short nDispAlarmL		: 1;		//  表示種別（軽）
	unsigned short nDispEvent		: 1;		//  表示種別（ｲﾍﾞﾝﾄ）
	unsigned short nIndirectInput	: 1;		//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	: 1;		//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short xxx			: 1;            //  予約(0固定)
// VER3 <--
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ
// 95対応 >>
//	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名
// << 95対応
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
// VER3 -->
	unsigned short nGroup:1;					//  指定グループのみ
	unsigned short nMacroClick:1;				//  選択時のマクロ有り無し
	unsigned short nMacroReserve:1;				//  マクロ(予約)有り無し
	unsigned short nFlowStr:1;					//  流れ文字設定
	unsigned short nFlowIndirect:1;				//	流れ文字開始ｱﾄﾞﾚｽ指定
	unsigned short nFlowFast:1;					//  流れ文字速い
	unsigned short nFlowAllMessage:1;			//  流れ文字全ｱﾗｰﾑ
//2000/11/08 表示速度を４段階に設定可能とする
	unsigned short nFlowFast2:1;				//  流れ文字速いその２
//2007.05.11 [NSV700] コンテンツ機能不具合No.041 >>
	unsigned short nUseContents:1;
	unsigned short nSpare1:7;
//2007.05.11 [NSV700] コンテンツ機能不具合No.041 <<
//2000/11/08 表示速度を４段階に設定可能とする End;
	WORD wGroupSelect;							//  指定グループ番号
	WORD wFlowRange;							//  流れ文字表示間隔(0-4)
    ADDRESS_NUM addrFlowOn;						//  アドレス値で流れ文字を開始
	IPSS_MACRO dMacro[2][2];					// [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
// VER3 <--
}PANEL_ALMDISP_USER, *PPANEL_ALMDISP_USER;


//  アラーム表示動画構造体(RUN)
typedef struct _PANEL_ALMDISP_USER_RUN{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD		szComment[MAX_COMMENT+1];       //  コメント
	short		nLangNo;						//  言語番号
	short		nBlink;							//  フリッカー番号
	short		nPassWord;						//  パスワードレベル
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nLang        : 8;            //  言語数
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時)
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short nLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nDraw        : 1;            //  1:塗潰し
    unsigned short nNoEdge      : 1;            //  1:枠非表示
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
	unsigned short nState		: 1;			//	ON/OFF
	unsigned short nDispDate	: 1;			//	日付描画
	unsigned short nDispTime	: 1;			//	時刻描画
	unsigned short nPageJump	: 1;			//	ﾍﾟｰｼﾞｼﾞｬﾝﾌﾟ
	unsigned short nDelMsg		: 1;			//	ﾒｯｾｰｼﾞ削除
//  unsigned short xxx			: 7;            //  予約(0固定)
// VER3 -->
	unsigned short nDispAlarmH		: 1;		//  表示種別（重）
	unsigned short nDispAlarmM		: 1;		//  表示種別（中）
	unsigned short nDispAlarmL		: 1;		//  表示種別（軽）
	unsigned short nDispEvent		: 1;		//  表示種別（ｲﾍﾞﾝﾄ）
	unsigned short nIndirectInput	: 1;		//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	: 1;		//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short xxx			: 1;            //  予約(0固定)
// VER3 <--
#else /* SH系 (上位から)*/
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時)
    unsigned short nLang        : 8;            //  言語数
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nLineOut		: 1;            //  縁取り有無
    unsigned short nLineSize	: 7;            //  枠サイズ

    unsigned short xxxDmy		: 1;            //  予約(0固定)
    unsigned short xxx			: 1;            //  予約(0固定)
	unsigned short nIndirectDisp	: 1;		//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	: 1;		//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nDispEvent		: 1;		//  表示種別（ｲﾍﾞﾝﾄ）
	unsigned short nDispAlarmL		: 1;		//  表示種別（軽）
	unsigned short nDispAlarmM		: 1;		//  表示種別（中）
	unsigned short nDispAlarmH		: 1;		//  表示種別（重）
	unsigned short nDelMsg		: 1;			//	ﾒｯｾｰｼﾞ削除
	unsigned short nPageJump	: 1;			//	ﾍﾟｰｼﾞｼﾞｬﾝﾌﾟ
	unsigned short nDispTime	: 1;			//	時刻描画
	unsigned short nDispDate	: 1;			//	日付描画
	unsigned short nState		: 1;			//	ON/OFF
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short nNoEdge      : 1;            //  1:枠非表示
    unsigned short nDraw        : 1;            //  1:塗潰し
#endif /* CPU_BIGEND */
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ
// 95対応 >>
//	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名
// << 95対応
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
// VER3 -->
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nGroup:1;					//  指定グループのみ
	unsigned short nMacroClick:1;				//  選択時のマクロ有り無し
	unsigned short nMacroReserve:1;				//  マクロ(予約)有り無し
	unsigned short nFlowStr:1;					//  流れ文字設定
	unsigned short nFlowIndirect:1;				//	流れ文字開始ｱﾄﾞﾚｽ指定
	unsigned short nFlowFast:1;					//  流れ文字速い
	unsigned short nFlowAllMessage:1;			//  流れ文字全ｱﾗｰﾑ
//2000/11/08 表示速度を４段階に設定可能とする
	unsigned short nFlowFast2:1;				//  流れ文字速いその２
	unsigned short nUseContents:1;
	unsigned short nSpare1:7;
//2007.04.18 <<
//2000/11/08 表示速度を４段階に設定可能とする End;
#else /* SH系 (上位から)*/
	unsigned short nSpare1:7;					// 
	unsigned short nUseContents:1;
	unsigned short nFlowFast2:1;				//  流れ文字速いその２
	unsigned short nFlowAllMessage:1;			//  流れ文字全ｱﾗｰﾑ
	unsigned short nFlowFast:1;					//  流れ文字速い
	unsigned short nFlowIndirect:1;				//	流れ文字開始ｱﾄﾞﾚｽ指定
	unsigned short nFlowStr:1;					//  流れ文字設定
	unsigned short nMacroReserve:1;				//  マクロ(予約)有り無し
	unsigned short nMacroClick:1;				//  選択時のマクロ有り無し
	unsigned short nGroup:1;					//  指定グループのみ
#endif /* CPU_BIGEND */
	WORD wGroupSelect;							//  指定グループ番号
	WORD wFlowRange;							//  流れ文字表示間隔
    ADDRESS_NUM addrFlowOn;						//  アドレス値で流れ文字を開始
	IPSS_MACRO dMacro[2][2];					// [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
// VER3 <--
    //  ここにRUNでのみ使用する変数を必要に応じて追加する
    NUM_NUM_RUN numrCtrlInput;               	//  制御：入力用
    NUM_NUM_RUN numrCtrlDisp;                	//  制御：表示用
    NUM_NUM_RUN numrColor;						//  背景色指定アドレス
    NUM_NUM_RUN numrBlink;						//  フリッカータイミング
    NUM_NUM_RUN numrCtrlAll;					//  制御：入力／表示全体
    NUM_NUM_RUN numrLine;						//  周辺枠有無の間接参照
    NUM_NUM_RUN numrOnOff;						//  アドレス値で凹凸する
// VER3 -->
    NUM_NUM_RUN numrFlowOn;						//  アドレス値で流れ文字を開始
// VER3 <--
	unsigned short nChanged:1;
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
												//    1=描画しない、2=重なり描画終了
	unsigned short nDisp:1;
	unsigned short nBlinkOnOff:1;
//	unsigned short zzz:12;
// VER3 -->
	unsigned short nFlowStrOn:1;
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
	unsigned short nDispAll:1;					// 00.11.28 全体描画要求フラグ
	unsigned short bFlickerIn:3;				// [NSV700]フリッカタイプ
	unsigned short zzz:5;
// VER3 <--
	WORD wID;									//	最新アラームID
	WORD wPosition;								//	アラーム位置
	PANEL_ALARM_ITEM paiItem;					//	最新アラーム情報1
	PANEL_ALARM_DATA padData;					//	最新アラーム情報2
	short *nFontNum;							//	フォント情報
// VER3 -->
	short nFlowStrCnt;							// 流れ文字表示カウンタ
	short nFlowStrPosCnt;						// 流れ文字表示位置カウンタ
	BYTE *bpFlowStrTb;							// 流れ文字表示用ID table
	short nFlowStart;
	WORD wDispID;
// VER3 <--
	int nFlowOffset;							// NSV6:流れ文字開始位置オフセット
	short nFlowFlg;								// NSV6:流れ文字補正フラグ(1:補正有り)
	short nFlowPosShift;						// NSV621:流れ文字半角ズラシ表示ﾌﾗｸﾞ
												//        (0:ずらしなし、1:次回ずらす、2:前回ずらした)
	short nSavePos;								// NSV621:前回位置保存用
}PANEL_ALMDISP_USER_RUN, *PPANEL_ALMDISP_USER_RUN;

typedef struct _PANEL_ALMDISP_USER_V2{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD		szComment[MAX_COMMENT+1];       //  コメント
	short		nLangNo;						//  言語番号
	short		nBlink;							//  フリッカー番号
	short		nPassWord;						//  パスワードレベル
    unsigned short nLang        : 8;            //  言語数
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時)
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short nLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nDraw        : 1;            //  1:塗潰し
    unsigned short nNoEdge      : 1;            //  1:枠非表示
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
	unsigned short nState		: 1;			//	ON/OFF
	unsigned short nDispDate	: 1;			//	日付描画
	unsigned short nDispTime	: 1;			//	時刻描画
	unsigned short nPageJump	: 1;			//	ﾍﾟｰｼﾞｼﾞｬﾝﾌﾟ
	unsigned short nDelMsg		: 1;			//	ﾒｯｾｰｼﾞ削除
    unsigned short xxx			: 7;            //  予約(0固定)
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ
// 95対応 >>
//	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名
// << 95対応
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
}PANEL_ALMDISP_USER_V2, *PPANEL_ALMDISP_USER_V2;

#ifndef PANEL_VER3
void GenifaDrawRect( CWnd* pWnd, RECT& rect, short nCol );
#endif

/*****************************************************************************/
/* Endian変換 */
#if (defined CPU_BIGEND || defined _LINUX)
typedef struct _PANEL_ALMDISP_END{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD		szComment[MAX_COMMENT+1];       //  コメント
	short		nLangNo;						//  言語番号
	short		nBlink;							//  フリッカー番号
	short		nPassWord;						//  パスワードレベル
	short	nBitFld1;
	short	nBitFld2;
	short	nBitFld3;
	short	nBitFld4;
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
// VER3 -->
	short	nBitFld5;
	WORD wGroupSelect;							//  指定グループ番号
	WORD wFlowRange;							//  流れ文字表示間隔(0-4)
    ADDRESS_NUM addrFlowOn;						//  アドレス値で流れ文字を開始
	IPSS_MACRO dMacro[2][2];					// [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
// VER3 <--
}PANEL_ALMDISP_END, *PPANEL_ALMDISP_END;
#endif /* CPU_BIGEND */

#pragma pack()

//#endif 											//	#ifdef _PNLCOMM_INC
