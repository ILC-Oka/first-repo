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

enum {
	ICONNEW,
	ICONOLD,
	ICONHIGHP,
	ICONLOWP,
	ICONMANY,
	ICONFEW,
	ICONDEL,
	ICONPRINT,
	ICONCONF,
	ICONSELECT,
	ICONCANCEL,
	ICONSELECTTYPE
};

/// アラームの表示タイプ
typedef enum _ALARM_DISP_TYPE{
	ALM_TYPE_OCCUR = 0,			///< 発生中アラーム表示:0
	ALM_TYPE_HISTORY,			///< 履歴表示:1
	ALM_TYPE_ERROR,				///< エラー（未使用のため変更可）:2
}ALARM_DISP_TYPE;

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
#define TYPE_RESERVE 11                         //    (予約)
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

#define		FILL_PATTERN		0			// 塗込みパーターン（全般）
#define		BLANK_PATTERN		-1			// 塗込みパーターン（全般）
#define		ARROW_COLOR			0			// 矢印の表示色
#define		UPARROW				0
#define		DOWNARROW			1
#define		DOUBLEUPARROW		2
#define		DOUBLEDOWNARROW		3
#define		LEFTARROW			4
#define		RIGHTARROW			5
#define		DOUBLELEFTARROW		6
#define		DOUBLERIGHTARROW	7

#define SC_LINEUP			1
#define SC_LINEDOWN			2
#define SC_MULTILINEUP		5
#define SC_MULTILINEDOWN	6
#define ALARMLINE			3		// 行を選択
#define NO_SELECT			4		// 選択無し
#define ALARMMESBOX			7		// 行を選択してメッセージボックスを表示
#define ICON_NEW			10
#define ICON_OLD			11
#define ICON_HIGHP			12
#define ICON_LOWP			13
#define ICON_MANY			14
#define ICON_FEW			15
#define ICON_DEL			16
#define ICON_PRINT			17
#define ICON_CONF			18
#define ICON_SELECT			19
#define ICON_CANCEL			20
#define ICON_SELECTTYPE		21
#define ALARM_HOME			22
#define ALARM_END			23
#define ALARM_NOACTION		24
#define SC_LINELEFT			25
#define SC_LINERIGHT		26
#define SC_MULTILINELEFT	27
#define SC_MULTILINERIGHT	28

#define ALLSELECT -1
#define ALLCANCEL -2
#define ICON_SIZE 35

// 2003.06.05 NSV5 状態表示色の表示定義 
#define NO_DISP_ALM_STATUS1		0	// 表示なし
#define NO_DISP_ALM_STATUS2		1	// 表示なし(*のみ表示)
#define DISP_ALM_STATUS			2	// 表示あり

// NSV62 ﾒｯｾｰｼﾞﾎﾞｯｸｽの自動改行文字数定義
#define CNT_MESBOX_CR_VGA		49
#define CNT_MESBOX_CR_QVGA		29

// NSV62 日付表示最適化用ｵﾌﾟｼｮﾝ
#define DATE_DISP_OCCUR			0x0001
#define DATE_DISP_RELEASE		0x0002
#define DATE_DISP_CHECK			0x0004

/*
 *@todo 1.	2016.12.08 APT16-007 アラーム履歴の頻度順表示で削除後発生回数がリセットされない。
 */
#define DELETE_SELECT_ALARM		-3
#define DELETE_SELECT_EVENT		-4

/* ｿｰﾄ種別 */
enum ALARM_HIST_SORT_KIND {
	SORT_NEW = 0,
	SORT_OLD,
	SORT_HIGHP,
	SORT_LOWP,
	SORT_MANY,
	SORT_FEW,
};

typedef struct _ALARM_SORT {
	WORD nIndex;
#ifdef FILETIME_VERSION
	FILETIME fTime;
#else
	time_t fTime;
#endif
	long lData;
	long lCount;
	long lPriority;
	short bOff;			// 2000.3.19 追加
	short nAlarmType;	// [NSV6265] 0:発生中アラーム,1:アラーム履歴
	short nHeadAlarm;	// [NSV6265] -1:リングしていない,!-1:リング位置
} ALARM_SORT,*PALARM_SORT;

#define MY_VERSION 0x300

typedef struct _PANEL_CSV_ALARM{
	WORD wID;							// 何番目のアラームか
#ifdef FILETIME_VERSTION
	FILETIME fTimeOn;					// 発生時刻			(8bytes)
	FILETIME fTimeOff;					// 解除時刻			(8bytes)
	FILETIME fTimeConfirm;				// 確認時刻			(8bytes)
#else
	time_t fTimeOn;						// 発生時刻			(4bytes)
	time_t fTimeOff;					// 解除時刻			(4bytes)
	time_t fTimeConfirm;				// 確認時刻			(4bytes)
#endif
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nOnOff:1;			// ON or OFF
	unsigned short nConfirmed:1;		// 確認有り無し
	unsigned short nDeleted:1;			// 削除されたかどうか
	unsigned short xxx:13;				// 予備
#else /* SH系 (上位から)*/
	unsigned short xxx:13;				// 予備
	unsigned short nDeleted:1;			// 削除されたかどうか
	unsigned short nConfirmed:1;		// 確認有り無し
	unsigned short nOnOff:1;			// ON or OFF
#endif /* CPU_BIGEND */
	unsigned long ulOnCnt;				// ON 回数
	NUM_NUM dOpt[3];					// 付属情報値(設定されていなければfileには保存しない)
#ifdef _UNICODE
	TCHAR szMessage[64];
#else
	TCHAR szMessage[128];
#endif
}PANEL_CSV_ALARM,*PPANEL_CSV_ALARM;

/*** アラーム／イベントサマリ・履歴部品拡張情報構造体 [NSV700] ***/
typedef struct _PANEL_ALMHIST_OPTION{
	WORD			wStructSize;			// 本構造体のサイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nSameDefault:1;			// 制御：表示用
	unsigned short	nSameHighTimes:1;		// 制御：有効／無効
	unsigned short	nSameLowTimes:1;		// 書込みアドレス
	unsigned short	nHScroll:1;				// 横スクロールバー使用有無
	unsigned short	nHOneScroll:1;			// １項目横スクロールバー
	unsigned short	nHMultiScroll:1;		// 指定項目横スクロールバー
	unsigned short	nUseContents:1;			// 操作に連動してコンテンツを切り換える
	unsigned short	nHMultiScrollType:2;	// 横スクロール量タイプ
	unsigned short	xxx:7;					// 予約
#else /* CPU_BIGEND */
	unsigned short	xxx:7;					// 予約
	unsigned short	nHMultiScrollType:2;	// 横スクロール量タイプ
	unsigned short	nUseContents:1;			// 操作に連動してコンテンツを切り換える
	unsigned short	nHMultiScroll:1;		// 指定項目横スクロールバー
	unsigned short	nHOneScroll:1;			// １項目横スクロールバー
	unsigned short	nHScroll:1;				// 横スクロールバー使用有無
	unsigned short	nSameLowTimes:1;		// 書込みアドレス
	unsigned short	nSameHighTimes:1;		// 制御：有効／無効
	unsigned short	nSameDefault:1;			// 制御：表示用
#endif /* CPU_BIGEND */
	WORD			wHScrollValue;			// 指定横スクロール量
} PANEL_ALMHIST_OPTION, *PPANEL_ALMHIST_OPTION;

/*** アラーム／イベントサマリ・履歴部品拡張情報エンディアン変換用構造体 [NSV700] ***/
typedef struct _PANEL_ALMHIST_OPTION_END{
	WORD			wStructSize;			// 本構造体のサイズ
	short			nBitFld;
	WORD			wHScrollValue;			// 指定横スクロール量
} PANEL_ALMHIST_OPTION_END, *PPANEL_ALMHIST_OPTION_END;

//  アラーム表示動画構造体(BLDR)
typedef struct _PANEL_ALMHIST{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrWrite;						//	書込みアドレス
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD szComment[MAX_COMMENT+1];		       //  コメント 
	short		nBlink;							//  フリッカー番号
	short		nPassWord;						//  パスワードレベル
    unsigned short nLang        : 8;            //  言語数 
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short nLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nEdgeCol     : 8;            //  枠の色
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
	unsigned short nOrder		: 4;			//	表示順
    unsigned short nAlarmWrite	: 1;            //  1:ｱﾗｰﾑ番号書込み
    unsigned short nIconNew		: 1;			//	1:新しいｱﾗｰﾑを上に表示
    unsigned short nIconOld		: 1;			//	1:古いｱﾗｰﾑを上に表示
    unsigned short nIconDel		: 1;			//	1:選択中のｱﾗｰﾑ削除
    unsigned short nIconPrint	: 1;			//	1:印刷
    unsigned short nIconConfirm	: 1;			//	1:確認
    unsigned short nIconAllSelect :	1;			//	1:全選択
    unsigned short nIconCancel	: 1;			//	1:選択解除
	unsigned short nIconHighPriority : 1;		//	1:優先順位の高い順  
	unsigned short nIconLowPriority : 1;		//	1:優先順位の低い順
	unsigned short nIconHighTimes : 1;			//	1:発生頻度の高い順
	unsigned short nIconLowTimes : 1;			//	1:発生頻度の低い順  
	unsigned short nIconSelectType : 1;			//	1:表示種別切換 
	unsigned short nIConxxx		: 4;			//	予約(0固定)  
	unsigned short nSelectColor	: 8;			//	選択バーの色
	unsigned short nDispAlarmH		: 1;		//  表示種別（重）
	unsigned short nDispAlarmM		: 1;		//  表示種別（中）
	unsigned short nDispAlarmL		: 1;		//  表示種別（軽）
	unsigned short nDispEvent		: 1;		//  表示種別（ｲﾍﾞﾝﾄ）
	unsigned short nAlarmType		: 2;		//	0:発生中データ 1:履歴データ  
	unsigned short nLogType		: 1;			//	復元 (0:履歴 1:発生中)
	unsigned short zzz			: 1;			//	予約(0固定)  
	unsigned short nDispScroll	: 1;			//	1:スクロールバー使用
	unsigned short nOneLineScroll : 1;			//	1:1行スクロール
	unsigned short nMultiLineScroll :1;			//	1:複数行スクロール
	unsigned short nScrollValueCheck: 4;		//	1:スクロール量選択
	unsigned short nState		: 1;			//	ON/OFF
	unsigned short nBarColor	: 8;			//	バーの色
	short nScrollRange;							//	スクロール量
	unsigned short nScrollBarWidth :8;			//	スクロール横サイズ
	unsigned short nScrollBarHeight :8;			//	スクロールボタン縦サイズ
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
	unsigned short nGroup:1;					//  指定グループのみ 
	unsigned short nMacroClick:1;				//  選択時のマクロ有り無し
	unsigned short nMacroReserve:1;				//  マクロ(予約)有り無し
	unsigned short nDispGroupNo:1;				//  Group No.を表示するかどうか
	unsigned short nDispPriority:1;				//  Priority No.を表示するかどうか
	unsigned short nDispClass:1;				//  種別を表示するかどうか
	unsigned short nDispCount:1;				//  発生回数を表示するかどうか
	unsigned short nDispGrid:1;					//  罫線を表示するかどうか
	unsigned short nDispOption1:1;				//  付属情報１を表示するかどうか
	unsigned short nDispOption2:1;				//  付属情報２を表示するかどうか
	unsigned short nDispOption3:1;				//  付属情報３を表示するかどうか
	unsigned short nPageJump:1;					//	ﾍﾟｰｼﾞｼﾞｬﾝﾌﾟ
	unsigned short nFontColorType:1;			//  1:ｱﾗｰﾑ設定の表示文字色にて表示
	unsigned short nDispConfirmTime:1;			//  確認時間を表示するかどうか
	unsigned short nDispDate:1;					//  日付を表示するかどうか
	unsigned short nDispHistFormat:1;			//  0:発生解除を同じ行 1:別の行
	unsigned short bGridColor:8;				//  罫線の色
	unsigned short bLineHeight:8;				//	行の高さ
	unsigned short nIconWidth :8;				//	ICON横サイズ
	unsigned short nIconHeight :8;				//	ICON縦サイズ
	unsigned short nDelOption1:1;				//  1:履歴ﾃﾞｰﾀ削除可能
	unsigned short nDelOption2:1;				//  1:未確認ﾃﾞｰﾀ削除可能
	unsigned short nDelOption3:1;				//  1:発生中ﾃﾞｰﾀ削除可能
	unsigned short nDelOption4:1;				//  1:削除ﾒｯｾｰｼﾞ
	unsigned short nDelOption5:1;				//  1:確認解除ﾒｯｾｰｼﾞ
	unsigned short nOptDisp:1;					//  0:表示つめるOFF 1:表示つめるON V2.20A
	unsigned short nDispOnDtTime:1;				//  発生日時 0:表示あり 1:表示なし V2.20A
	unsigned short nDispOffDtTime:1;			//  復旧日時 0:表示あり 1:表示なし V2.20A
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nTitleDisp	:1;				//  Ver6.2 タイトル行表示(0:無し 1:有り)
	unsigned short nAlarmFull	:1;				//  Ver6.2 アラームメッセージ全体表示(0:無し 1:有り)
	unsigned short nDateOption	:1;				//  Ver6.2 日付表示最適化(0:無し 1:有り)
	unsigned short nOption:1;					//  拡張情報有無 [NSV700]
	unsigned short nSpare2:2;					//  V6.20 6→3
	WORD wGroupSelect;							//  指定グループ番号
	BYTE bStatusCol[4];							// 状態表示色
	IPSS_MACRO dMacro[2][2];					// [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
}PANEL_ALMHIST, *PPANEL_ALMHIST;


//  アラーム表示動画構造体(RUN)
typedef struct _PANEL_ALMHIST_RUN{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrWrite;						//	書込みアドレス
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD szComment[MAX_COMMENT+1];		        //  コメント 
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
    unsigned short nEdgeCol     : 8;            //  枠の色
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
	unsigned short nOrder		: 4;			//	表示順
    unsigned short nAlarmWrite	: 1;            //  1:ｱﾗｰﾑ番号書込み
    unsigned short nIconNew		: 1;			//	1:新しいｱﾗｰﾑを上に表示
    unsigned short nIconOld		: 1;			//	1:古いｱﾗｰﾑを上に表示
    unsigned short nIconDel		: 1;			//	1:選択中のｱﾗｰﾑ削除
    unsigned short nIconPrint	: 1;			//	1:印刷
    unsigned short nIconConfirm	: 1;			//	1:確認
    unsigned short nIconAllSelect :	1;			//	1:全選択
    unsigned short nIconCancel	: 1;			//	1:選択解除
	unsigned short nIconHighPriority : 1;		//	1:優先順位の高い順  
	unsigned short nIconLowPriority : 1;		//	1:優先順位の低い順
	unsigned short nIconHighTimes : 1;			//	1:発生頻度の高い順
	unsigned short nIconLowTimes : 1;			//	1:発生頻度の低い順  
	unsigned short nIconSelectType : 1;			//	1:表示種別切換 
	unsigned short nIConxxx		: 4;			//	予約(0固定)  
	unsigned short nSelectColor	: 8;			//	選択バーの色
	unsigned short nDispAlarmH		: 1;		//  表示種別（重）
	unsigned short nDispAlarmM		: 1;		//  表示種別（中）
	unsigned short nDispAlarmL		: 1;		//  表示種別（軽）
	unsigned short nDispEvent		: 1;		//  表示種別（ｲﾍﾞﾝﾄ）
	unsigned short nAlarmType		: 2;		//	0:発生中データ 1:履歴データ  
	unsigned short nLogType		: 1;			//	復元 (0:履歴 1:発生中)
	unsigned short zzz			: 1;			//	予約(0固定)  
	unsigned short nDispScroll	: 1;			//	1:スクロールバー使用
	unsigned short nOneLineScroll : 1;			//	1:1行スクロール
	unsigned short nMultiLineScroll :1;			//	1:複数行スクロール
	unsigned short nScrollValueCheck: 4;		//	1:スクロール量選択
	unsigned short nState		: 1;			//	ON/OFF
	unsigned short nBarColor	: 8;			//	バーの色
#else /* SH系 (上位から)*/
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
    unsigned short nLang        : 8;            //  言語数 
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nLineOut		: 1;            //  縁取り有無
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short nAlarmWrite	: 1;            //  1:ｱﾗｰﾑ番号書込み
	unsigned short nOrder		: 4;			//	表示順
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nEdgeCol     : 8;            //  枠の色
	unsigned short nIConxxx		: 4;			//	予約(0固定)  
	unsigned short nIconSelectType : 1;			//	1:表示種別切換 
	unsigned short nIconLowTimes : 1;			//	1:発生頻度の低い順  
	unsigned short nIconHighTimes : 1;			//	1:発生頻度の高い順
	unsigned short nIconLowPriority : 1;		//	1:優先順位の低い順
	unsigned short nIconHighPriority : 1;		//	1:優先順位の高い順  
    unsigned short nIconCancel	: 1;			//	1:選択解除
    unsigned short nIconAllSelect :	1;			//	1:全選択
    unsigned short nIconConfirm	: 1;			//	1:確認
    unsigned short nIconPrint	: 1;			//	1:印刷
    unsigned short nIconDel		: 1;			//	1:選択中のｱﾗｰﾑ削除
    unsigned short nIconOld		: 1;			//	1:古いｱﾗｰﾑを上に表示
    unsigned short nIconNew		: 1;			//	1:新しいｱﾗｰﾑを上に表示
	unsigned short zzz			: 1;			//	予約(0固定)  
	unsigned short nLogType		: 1;			//	復元 (0:履歴 1:発生中)
	unsigned short nAlarmType		: 2;		//	0:発生中データ 1:履歴データ  
	unsigned short nDispEvent		: 1;		//  表示種別（ｲﾍﾞﾝﾄ）
	unsigned short nDispAlarmL		: 1;		//  表示種別（軽）
	unsigned short nDispAlarmM		: 1;		//  表示種別（中）
	unsigned short nDispAlarmH		: 1;		//  表示種別（重）
	unsigned short nSelectColor	: 8;			//	選択バーの色
	unsigned short nBarColor	: 8;			//	バーの色
	unsigned short nState		: 1;			//	ON/OFF
	unsigned short nScrollValueCheck: 4;		//	1:スクロール量選択
	unsigned short nMultiLineScroll :1;			//	1:複数行スクロール
	unsigned short nOneLineScroll : 1;			//	1:1行スクロール
	unsigned short nDispScroll	: 1;			//	1:スクロールバー使用
#endif /* CPU_BIGEND */
	short nScrollRange;							//	スクロール量
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nScrollBarWidth :8;			//	スクロール横サイズ
	unsigned short nScrollBarHeight :8;			//	スクロールボタン縦サイズ
#else /* SH系 (上位から)*/
	unsigned short nScrollBarHeight :8;			//	スクロールボタン縦サイズ
	unsigned short nScrollBarWidth :8;			//	スクロール横サイズ
#endif /* CPU_BIGEND */
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nGroup:1;					//  指定グループのみ
	unsigned short nMacroClick:1;				//  選択時のマクロ有り無し
	unsigned short nMacroReserve:1;				//  マクロ(予約)有り無し
	unsigned short nDispGroupNo:1;				//  Group No.を表示するかどうか
	unsigned short nDispPriority:1;				//  Priority No.を表示するかどうか
	unsigned short nDispClass:1;				//  種別を表示するかどうか
	unsigned short nDispCount:1;				//  発生回数を表示するかどうか
	unsigned short nDispGrid:1;					//  罫線を表示するかどうか
	unsigned short nDispOption1:1;				//  付属情報１を表示するかどうか
	unsigned short nDispOption2:1;				//  付属情報２を表示するかどうか
	unsigned short nDispOption3:1;				//  付属情報３を表示するかどうか
	unsigned short nPageJump:1;					//	ﾍﾟｰｼﾞｼﾞｬﾝﾌﾟ
	unsigned short nFontColorType:1;			//  1:ｱﾗｰﾑ設定の表示文字色にて表示
	unsigned short nDispConfirmTime:1;			//  確認時間を表示するかどうか
	unsigned short nDispDate:1;					//  日付を表示するかどうか
	unsigned short nDispHistFormat:1;			//  0:発生解除を同じ行 1:別の行
	unsigned short bGridColor:8;				//  罫線の色
	unsigned short bLineHeight:8;				//	行の高さ
	unsigned short nIconWidth :8;				//	ICON横サイズ
	unsigned short nIconHeight :8;				//	ICON縦サイズ
	unsigned short nDelOption1:1;				//  1:履歴ﾃﾞｰﾀ削除可能
	unsigned short nDelOption2:1;				//  1:未確認ﾃﾞｰﾀ削除可能
	unsigned short nDelOption3:1;				//  1:発生中ﾃﾞｰﾀ削除可能
	unsigned short nDelOption4:1;				//  1:削除ﾒｯｾｰｼﾞ
	unsigned short nDelOption5:1;				//  1:確認解除ﾒｯｾｰｼﾞ
	unsigned short nOptDisp:1;					//  0:表示つめるOFF 1:表示つめるON V2.20A
	unsigned short nDispOnDtTime:1;				//  発生日時 0:表示あり 1:表示なし V2.20A
	unsigned short nDispOffDtTime:1;			//  復旧日時 0:表示あり 1:表示なし V2.20A
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nTitleDisp	:1;				//  Ver6.2 タイトル行表示(0:無し 1:有り)
	unsigned short nAlarmFull	:1;				//  Ver6.2 アラームメッセージ全体表示(0:無し 1:有り)
	unsigned short nDateOption	:1;				//  Ver6.2 日付表示最適化(0:無し 1:有り)
	unsigned short nOption:1;					//  拡張情報有無 [NSV700]
	unsigned short nSpare2:2;					//  V6.20 6→3
#else /* SH系 (上位から)*/
	unsigned short nDispHistFormat:1;			//  0:発生解除を同じ行 1:別の行
	unsigned short nDispDate:1;					//  日付を表示するかどうか
	unsigned short nDispConfirmTime:1;			//  確認時間を表示するかどうか
	unsigned short nFontColorType:1;			//  1:ｱﾗｰﾑ設定の表示文字色にて表示
	unsigned short nPageJump:1;					//	ﾍﾟｰｼﾞｼﾞｬﾝﾌﾟ
	unsigned short nDispOption3:1;				//  付属情報３を表示するかどうか
	unsigned short nDispOption2:1;				//  付属情報２を表示するかどうか
	unsigned short nDispOption1:1;				//  付属情報１を表示するかどうか
	unsigned short nDispGrid:1;					//  罫線を表示するかどうか
	unsigned short nDispCount:1;				//  発生回数を表示するかどうか
	unsigned short nDispClass:1;				//  種別を表示するかどうか
	unsigned short nDispPriority:1;				//  Priority No.を表示するかどうか
	unsigned short nDispGroupNo:1;				//  Group No.を表示するかどうか
	unsigned short nMacroReserve:1;				//  マクロ(予約)有り無し
	unsigned short nMacroClick:1;				//  選択時のマクロ有り無し
	unsigned short nGroup:1;					//  指定グループのみ
	unsigned short bLineHeight:8;				//	行の高さ
	unsigned short bGridColor:8;				//  罫線の色
	unsigned short nIconHeight :8;				//	ICON縦サイズ
	unsigned short nIconWidth :8;				//	ICON横サイズ
	unsigned short nSpare2:2;					//  V6.20 6→3
	unsigned short nOption:1;					//  拡張情報有無 [NSV700]
	unsigned short nDateOption	:1;				//  Ver6.2 日付表示最適化(0:無し 1:有り)
	unsigned short nAlarmFull	:1;				//  Ver6.2 アラームメッセージ全体表示(0:無し 1:有り)
	unsigned short nTitleDisp	:1;				//  Ver6.2 タイトル行表示(0:無し 1:有り)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nDispOffDtTime:1;			//  復旧日時 0:表示あり 1:表示なし V2.20A
	unsigned short nDispOnDtTime:1;				//  発生日時 0:表示あり 1:表示なし V2.20A
	unsigned short nOptDisp:1;					//  0:表示つめるOFF 1:表示つめるON V2.20A
	unsigned short nDelOption5:1;				//  1:確認解除ﾒｯｾｰｼﾞ
	unsigned short nDelOption4:1;				//  1:削除ﾒｯｾｰｼﾞ
	unsigned short nDelOption3:1;				//  1:発生中ﾃﾞｰﾀ削除可能
	unsigned short nDelOption2:1;				//  1:未確認ﾃﾞｰﾀ削除可能
	unsigned short nDelOption1:1;				//  1:履歴ﾃﾞｰﾀ削除可能
#endif /* CPU_BIGEND */
	WORD wGroupSelect;							//  指定グループ番号
	BYTE bStatusCol[4];							// 状態表示色
	IPSS_MACRO dMacro[2][2];					// [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
    //  ここにRUNでのみ使用する変数を必要に応じて追加する
    NUM_NUM_RUN numrCtrlInput;               	//  制御：入力用 
    NUM_NUM_RUN numrCtrlDisp;                	//  制御：表示用 
    NUM_NUM_RUN numrColor;						//  背景色指定アドレス
    NUM_NUM_RUN numrBlink;						//  フリッカータイミング
    NUM_NUM_RUN numrCtrlAll;					//  制御：入力／表示全体
    NUM_NUM_RUN numrWrite;						//	書込みアドレス
    NUM_NUM_RUN numrLine;						//  周辺枠有無の間接参照
    NUM_NUM_RUN numrOnOff;						//  アドレス値で凹凸する
	unsigned short nChanged:1;
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
												//    1=描画しない、2=重なり描画終了
	unsigned short nDisp:1;
	unsigned short nBlinkOnOff:1;
	unsigned short nSortOrder:4;				//	0-5 SORT_**** order
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
	unsigned short nDispAll:1;					// 00.11.28 全体描画要求フラグ
	unsigned short nInitializeParts:1;			/*[NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応　部品初期化ﾌﾗｸﾞ						*/
	unsigned short xxx:4;						/*[NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応　部品初期化ﾌﾗｸﾞ追加のため1ﾋﾞｯﾄ削減	*/
	short nHeadAlarm;							
	short nTop;									//	先頭行
	short nSelect;								//	アラーム位置
	PANEL_ALARM_DATA padData;					//	選択アラーム
	WORD wMaxLines;
	short *nFontNum;
	PPANEL_CSV_ALARM pCsvAlarm;
	short nMessagePosX;							// 描画時にﾒｯｾｰｼﾞ部分表示範囲のX座標を保存する
	short nMessageIndex;						// 描画処理後のﾒｯｾｰｼﾞﾎﾞｯｸｽ表示するﾒｯｾｰｼﾞのID
#ifdef SPECIAL
	char			nCfgFile;					//　CFGファイル有無フラグ（0：無し、1:有り）
	unsigned long	nCWAddr;					//　アラームデータ保存アドレス
#endif // SPECIAL

	PPANEL_ALMHIST_OPTION	pOption;			// 拡張情報ポインタ [NSV700]
	unsigned char			nColDispFlag[10];	//列の表示フラグ
	int						nLeftColDisp;		//表示列のIndex
	int						nColDispCnt;		//表示列数を保存する
	int						nLinePosx[20];		//罫線のX座標を保存する
	RECT					rcInside;			//部品 Rectを保存する
	
	NUM_NUM_RUN				numrContents;		//[NSV823B]コンテンツ切換アドレスのNUM_NUM_RUN
	short					nLastAlarmNum;		//[NSV823B]前回のアラーム表示数
	bool					bCursolReDraw;		//[NSV823B]カーソル再描画要求フラグ(立てた場合部品を再描画)
	bool					bCursolInitial;		//[NSV823B]カーソル初回描画要求フラグ ※初回カーソル描画用 他の用途では使用禁止
}PANEL_ALMHIST_RUN, *PPANEL_ALMHIST_RUN;


//  アラーム表示動画構造体(BLDR)
typedef struct _PANEL_ALMSUM{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrWrite;						//	書込みアドレス
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD		szComment[MAX_COMMENT+1];       //  コメント 
	short		nBlink;							//  フリッカー番号
	short		nPassWord;						//  パスワードレベル
    unsigned short nLang        : 8;            //  言語数 
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short nLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nEdgeCol     : 8;            //  枠の色
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
	unsigned short nOrder		: 4;			//	表示順
    unsigned short nAlarmWrite	: 1;            //  1:ｱﾗｰﾑ番号書込み
    unsigned short nIconNew		: 1;			//	1:新しいｱﾗｰﾑを上に表示
    unsigned short nIconOld		: 1;			//	1:古いｱﾗｰﾑを上に表示
    unsigned short nIconDel		: 1;			//	1:選択中のｱﾗｰﾑ削除
    unsigned short nIconPrint	: 1;			//	1:印刷
    unsigned short nIconConfirm	: 1;			//	1:確認
    unsigned short nIconAllSelect :	1;			//	1:全選択
    unsigned short nIconCancel	: 1;			//	1:選択解除
	unsigned short nIConxxx		: 9;			//	予約(0固定)  
	unsigned short nSelectColor	: 8;			//	選択バーの色
	unsigned short zzz			: 8;			//	予約(0固定)  
	unsigned short nDispScroll	: 1;			//	1:スクロールバー使用
	unsigned short nOneLineScroll : 1;			//	1:1行スクロール
	unsigned short nMultiLineScroll :1;			//	1:複数行スクロール
	unsigned short nScrollValueCheck: 4;		//	1:スクロール量選択
	unsigned short nState		: 1;			//	ON/OFF
	unsigned short nBarColor	: 8;			//	バーの色
	short nScrollRange;							//	スクロール量
	unsigned short nScrollBarWidth :8;			//	スクロール横サイズ
	unsigned short nScrollBarHeight :8;			//	スクロールボタン縦サイズ
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
	WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名 
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
}PANEL_ALMSUM, *PPANEL_ALMSUM;

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_ALMHIST_END{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体
    ADDRESS_NUM addrWrite;						//	書込みアドレス
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    ADDRESS_NUM addrLine;						//  周辺枠有無の間接参照
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    WORD		szComment[MAX_COMMENT+1];       //  コメント 
	short		nBlink;							//  フリッカー番号
	short		nPassWord;						//  パスワードレベル
	short	nBitFld1;
	short	nBitFld2;
	short	nBitFld3;
	short	nBitFld4;
	short	nBitFld5;
	short	nBitFld6;
	short	nBitFld7;
	short nScrollRange;							//	スクロール量
	short	nBitFld8;
	WORD *wDateFormat;							//	日付表示フォーマット
	WORD *wTimeFormat;							//	時刻表示フォーマット
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
	short	nBitFld9;
	short	nBitFld10;
	short	nBitFld11;
	short	nBitFld12;
	WORD wGroupSelect;							//  指定グループ番号
	BYTE bStatusCol[4];							// 状態表示色
	IPSS_MACRO dMacro[2][2];					// [0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
}PANEL_ALMHIST_END, *PPANEL_ALMHIST_END;


#pragma pack()

#ifndef PANEL_VER3
void GenifaDrawRect( CWnd* pWnd, RECT& rect, short nCol );
#endif

// 2003.06.05 NSV5 状態表示色の表示定義 
int WINAPI GetAlarmStatus(void*	pHandle);

// NSV62 ﾀｲﾄﾙ行表示・ｱﾗｰﾑﾒｯｾｰｼﾞ全体表示・ｱﾗｰﾑ履歴削除
void DrawAlmTitle( void *, void *, AGSWINDOW_SYS *, IPSS_CAPTION *, int *, RECT *, short, short, short );
void DrawAlmMesBox( void *, short );
short DelAlarmData( void *, short );

WORD GetLines( void* pHandle );

/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
#define UpLeftCol		15
#define DownRightCol	0
#define BackCol1		254
#define BackCol2		7
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/

// 検索時のタイプ
#define ALARM_TYPE	1
#define EVENT_TYPE	2
#define BOTH_TYPE	3

#define ALARM_VERSION_SIZE			2		// バージョンのバイト数
#define ALARM_ITEM_SIZE				4		// アイテム数のバイト数
#define ALARM_LANG_SIZE				4		// 銘板数のバイト数
#define ALARM_HEAD					ALARM_VERSION_SIZE + ALARM_ITEM_SIZE + ALARM_LANG_SIZE		// PANEL_ALARM_V5の先頭のサイズ
#define ALARM_ITEM_HEAD				20		// PANEL_ALARM_ITEM_V5の先頭サイズ
#define ALARM_ITEM_MODETOSIZE		36		// PANEL_ALARM_ITEM_V5のnModeからnStringCntまでのサイズ
#define FIXED_ALARM_ITEM_LEN		ALARM_ITEM_HEAD + ALARM_ITEM_MODETOSIZE		// 新しいファイル形式のアラーム文字列を除く固定長のサイズ
#define ALARM_ICON_NUM		11				//Ver5 アイコン数

//////////////////////////////////////////////////////////////////////////////////
/// [NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応
#define ALARM_MEM_FREE( p ) if( p ){ free( p ); p = NULL;}

BOOL DrawAlarmParts(void* pHandle,int wParam,void* lParam,void*	pResult);
short AlmDrawIcon( void* pHandle, void* lParam, AGSWINDOW_SYS *agsGS, RECT rInside, short nIconCleared );

short PNLGetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo );
short PNLSetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo );
short SetAlarmMentenanceInfoForAlmHist(void* pHandle, int wParam, void* lParam,void* pResult);
short UpdateAlarmMaintenanceInfo(void* pHandle, int wParam, PALARM_SORT pAlarmData, int nAlarmNum, short nLines);

int  GetSummaryArray( void *pHandle, PALARM_SORT AlarmData, int nAlarmNum, int nOrder ,int nd);
SHORT AlmEventPageJump(void *pHandle, int iEvent, SHORT nSelectOption, SHORT nID);

void ALM_GetButtonRect(void *pHandle, rect& r, rect& rBar, int nKind );

int multiLineScroll(PPANEL_ALMHIST_RUN pMem, int nDirection); //nDirection 0:left 1:right
short hasHScroll(PPANEL_ALMHIST_RUN pMem);
short IsSameLineDispNow(PPANEL_ALMHIST_RUN pMem);

short GetSelectedID(void* pHandle, PALARM_SORT pAlarmData, int nAlarmNum);

/*[NSV700M] 2008.01.22 AlmHist.cppから移動*/
void SetAlarmSelect(void *pHandle);
BOOL CheckAlarmType(PPANEL_ALMHIST_RUN pMem,PPANEL_ALARM_ITEM_RUN pItem,WORD wCheckType);
int CalcUnicodeStringNum( TCHAR *pszString );
int PrintAlarmSummary( void *pHandle );
void LoadSaveData( void *pHandle );
int SelectAlarmDispType(void *pHandle,PPANEL_ALMHIST_RUN partsData,rect *rIcon);
int PartsAlmHistEvent( void* pHandle, WORD *wLine, rect *rIcon );

/// 未選択のコンテンツをセットする
void SetUnSelectContents( void* pHandle, PPANEL_ALMHIST_RUN partsData );

/// 発生中アラーム表示かどうか判定する
inline bool IsAlmDispOccurrence( PPANEL_ALMHIST_RUN pMem )
{
	if( pMem->nAlarmType == ALM_TYPE_OCCUR ){ 
		return true; 
	}else{
		return false; 
	}
}
/// 履歴表示かどうか判定する
inline bool IsAlmDispHistory( PPANEL_ALMHIST_RUN pMem )
{
	if( pMem->nAlarmType == ALM_TYPE_HISTORY ){ 
		return true;
	}else{
		return false;	
	}
}
/// アラーム履歴表示でかつ同行表示の場合かどうかを判定する
inline bool IsAlmHistDispSameLine( PPANEL_ALMHIST_RUN pMem )
{
	if( IsAlmDispHistory( pMem ) && IsSameLineDispNow( pMem ) == 1 ){ 
		return true; 
	}else{
		return false; 
	}
}

/// アラーム履歴部品とコンテンツが連動するかどうかを判定する
inline bool IsAlarmHistUseContents( PPANEL_ALMHIST_RUN partsData )
{
	if( partsData->pOption && partsData->pOption->nUseContents ){
		return true;
	}else{
		return false;
	}
}

/// アラーム発生時コンテンツ自動切換え判別
inline bool IsAlmV7AutoContentsChange( WORD wVersion, PPANEL_ALARM_RUN pAlarm, int Selected )
{
	if( wVersion >= ALARM_VERSION_700 && ( pAlarm->pItemV700 && pAlarm->pItemV700[Selected].nAutoContents ) ){
		return true;
	}else{
		return false;
	}
}

//#endif 											//	#ifdef _PNLCOMM_INC
