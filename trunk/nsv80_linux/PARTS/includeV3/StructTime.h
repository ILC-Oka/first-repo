//#ifndef _PNLCOMM_INC
//#define _PNLCOMM_INC 1

//#include <genifa.h>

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
#define	MY_VERSION					200			// Ver2.00
#define NAM_DEFFILE		_T("TimeViewParts.Def")
#define MAX_MESSAGE					128			// メッセージ長最大
#define MAX_ADDR_STR				64			// アドレス文字列最大長
#define CHK_DEVICE					IPSSCHK_CB | \
									IPSSCHK_CW | \
									IPSSCHK_LD | \
									IPSSCHK_SB | \
									IPSSCHK_SW

//  日付動画構造体(BLDR)
typedef struct _PANEL_TIME_USER{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体

//	VER2	--->
//  unsigned short zzz          : 8;            //  予約(0固定)
    unsigned short nEdgeCol     : 8;            //  枠の色
//	VER2	<---

    unsigned short nConf        : 1;            //  1:書込確認DIALOG表示 
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
//	VER2	--->
//    unsigned short xxx          : 5;            //  予約(0固定)
    unsigned short bBigKeypad   : 1;            //  1:大きなキーパッド
    unsigned short xxx1			: 1;            //  予約(0固定)
    unsigned short bMessage     : 1;            //  1:メッセージ指定
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short bBlink		: 1;            //  1:指定アドレスON時フリッカ
//	VER2	<---
    unsigned short nLang        : 8;            //  言語数 
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
    PPANEL_CAPTION3 pCaption;                   //  銘板情報へのポインタ 
    WCHAR szLibName[BUTTON_LIBNAME_LENGTH];     //  ライブラリ名 
	// NSV5以降、予約領域が無かったのでszLibNameの最後の2ByteをBitFieldにして使用
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short xxx2			: 14;
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
//	VER2	--->
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
	WORD		wConfID;						//	確認メッセージID
    WORD		szComment[MAX_COMMENT+1];       //  コメント 
	short		nLangNo;						//  言語番号
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
	short		nPassWord;						//  パスワードレベル
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
//	VER2	<---
}PANEL_TIME_USER, *PPANEL_TIME_USER;


//  日付動画構造体(RUN)
typedef struct _PANEL_TIME_RUN{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
//	VER2	--->
//  unsigned short zzz          : 8;            //  予約(0固定)
    unsigned short nEdgeCol     : 8;            //  枠の色
//	VER2	<---

    unsigned short nConf        : 1;            //  1:書込確認DIALOG表示 
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
//	VER2	--->
//    unsigned short xxx          : 5;            //  予約(0固定)
    unsigned short bBigKeypad   : 1;            //  1:大きなキーパッド
    unsigned short xxx1			: 1;            //  予約(0固定)
    unsigned short bMessage     : 1;            //  1:メッセージ指定
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short bBlink		: 1;            //  1:指定アドレスON時フリッカ
//	VER2	<---
    unsigned short nLang        : 8;            //  言語数 
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
#else /* SH系 (上位から)*/
    unsigned short bBlink		: 1;            //  1:指定アドレスON時フリッカ
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short bMessage     : 1;            //  1:メッセージ指定
    unsigned short xxx1			: 1;            //  予約(0固定)
    unsigned short bBigKeypad   : 1;            //  1:大きなキーパッド
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nConf        : 1;            //  1:書込確認DIALOG表示 
    unsigned short nEdgeCol     : 8;            //  枠の色
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
    unsigned short nLang        : 8;            //  言語数 
#endif /* CPU_BIGEND */
    PPANEL_CAPTION3 pCaption;                   //  銘板情報へのポインタ 
	WCHAR szLibName[BUTTON_LIBNAME_LENGTH];   //  ライブラリ名 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short xxx2			: 14;
#else /* SH系 (上位から)*/
	unsigned short xxx2			: 14;
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
#endif /* CPU_BIGEND */
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
    //  ここにRUNでのみ使用する変数を必要に応じて追加する
    NUM_NUM_RUN numrCtrlInput;               	//  制御：入力用 
    NUM_NUM_RUN numrCtrlAll;					//  制御：入力／表示全体
    SYSTEMTIME systemtimeDisp;                  //  表示日付
    SYSTEMTIME systemtimeInput;                 //  入力日付
//	VER2	--->
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
	WORD wConfID;								//	確認メッセージID
    WORD		szComment[MAX_COMMENT+1];       //  コメント 
	short		nLangNo;						//  言語番号
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
	short		nPassWord;						//  パスワードレベル
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
#else /* SH系 (上位から)*/
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineSize	: 7;            //  枠サイズ
#endif /* CPU_BIGEND */
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
//	VER2	<---
//	VER2 RUN --->
    NUM_NUM_RUN numrColor;						//  背景色指定アドレス
    NUM_NUM_RUN numrBlink;						//  フリッカータイミング
    NUM_NUM_RUN numrCtrlDisp;                	//  制御：表示用 
    NUM_NUM_RUN numrOnOff;						//  アドレス値で凹凸する
    unsigned short bReDraw		: 1;            //  再描画フラグ
    unsigned short bDelete		: 1;            //  消去フラグ
    unsigned short bDisp		: 1;            //  表示中フラグ
    unsigned short bOverlap		: 2;            //  自部品以外の重なり再描画
												//    1=描画しない、2=重なり描画終了
    unsigned short bBlinkOn		: 1;            //  再描画フラグ
    unsigned short bDrawInside	: 1;            //  内側のみの描画フラグ
    unsigned short bDrawInside2	: 1;            //  内側のみの描画フラグ（DRAW_ALLで失敗した時１）
	unsigned short bFlickerIn	: 3;			//  [NSV700]フリッカタイプ	
    unsigned short fff		    : 5;            //  予約(0固定)
//	VER2 RUN <---
#ifdef _LINUX			// 00.10.5 K.Konomi 追加 fontのメモリリーク対策と高速化
	short *nFontNum;							//	フォント情報
#endif
}PANEL_TIME_RUN, *PPANEL_TIME_RUN;

//  時計動画構造体(VER1)
typedef struct _P_TIME_V1{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    unsigned short zzz          : 8;            //  予約(0固定)
    unsigned short nConf        : 1;            //  1:書込確認DIALOG表示 
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
    unsigned short xxx          : 5;            //  予約(0固定)
    unsigned short nLang        : 8;            //  言語数 
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
    PPANEL_CAPTION3 pCaption;                   //  銘板情報へのポインタ 
}P_TIME_V1, *PP_TIME_V1;

typedef struct _P_TIME_USER_V1{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    unsigned short zzz          : 8;            //  予約(0固定)
    unsigned short nConf        : 1;            //  1:書込確認DIALOG表示 
    unsigned short nDraw        : 1;            //  1:塗潰し 
    unsigned short nNoEdge      : 1;            //  1:枠非表示 
    unsigned short xxx          : 5;            //  予約(0固定)
    unsigned short nLang        : 8;            //  言語数 
    unsigned short nBkColor     : 8;            //  背景の色(塗潰し時) 
    PPANEL_CAPTION3 pCaption;                   //  銘板情報へのポインタ 
// Y.Tsuji 95対応 >>
//	_TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
	WCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
// Y.Tsuji 95対応 >>
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
}P_TIME_USER_V1, *PP_TIME_USER_V1;

// =========================  RUN  ↓====================================== //


/////////////////////////////////////////////////////////////////////////
//	ラン用関数宣言
#ifndef _LINUX
long PartsInfoSet( LPVOID pHandle, FILE *fp );
long PartsDataInit( LPVOID pHandle );
long PartsDataQuit( LPVOID pHandle );
void PartsDeviceInit( LPVOID pHandle );
void PartsLocalInit( LPVOID pHandle );
long PartsDataGet( LPVOID pHandle );

BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, int wParam, void* lParam, PPANEL_TIME_RUN pData);

BOOL EventParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL EventCheck( void* pHandle, int wParam, void* lParam, void* pResult);

#else
long TIM_PartsInfoSet( LPVOID pHandle, FILE *fp );
long TIM_PartsDataInit( LPVOID pHandle );
long TIM_PartsDataQuit( LPVOID pHandle );
void TIM_PartsDeviceInit( LPVOID pHandle );
void TIM_PartsLocalInit( LPVOID pHandle );
long TIM_PartsDataGet( LPVOID pHandle );

#ifndef _LINUX
BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, int wParam, void* lParam, PPANEL_TIME_RUN pData);

BOOL EventParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL EventCheck( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
#endif

// =========================  RUN  ↑====================================== //

/*****************************************************************************/
/* Endian変換 */
//  時間動画構造体(BLDR)
typedef struct _PANEL_TIME_USER_END{
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addrCtrlAll;					//  制御：入力／表示全体

	short	nBitFld1;
	short	nBitFld2;
    PPANEL_CAPTION3 pCaption;                   //  銘板情報へのポインタ 
	WCHAR szLibName[BUTTON_LIBNAME_LENGTH];     //  ライブラリ名 
	short	nBitFld5;
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
//	VER2	--->
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
	WORD		wConfID;						//	確認メッセージID
    WORD		szComment[MAX_COMMENT+1];       //  コメント 
	short		nLangNo;						//  言語番号
    ADDRESS_NUM addrColor;						//  背景色指定アドレス
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
	short		nPassWord;						//  パスワードレベル
	short	nBitFld3;
	short	nBitFld4;
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
//	VER2	<---
}PANEL_TIME_USER_END, *PPANEL_TIME_USER_END;

#pragma pack()

//#endif 											//	#ifdef _PNLCOMM_INC
