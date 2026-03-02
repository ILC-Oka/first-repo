// ==========================================================================
// @(h) StructTempIn.h			Ver 06.00 ( 2004.04.06 T.Shimizu )

// @(s)
// オムロン NSシリーズ専用
// テンポラリ入力部品用ヘッダーファイル
//
// ==========================================================================
#ifndef _TEMP_PARTS_INFO_
#define _TEMP_PARTS_INFO_

#pragma pack(2)

/////////////////////////////////////////////////////////////////////////
//	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION			300					// NS Ver6.00
#define NAM_DEFFILE			_T("TempInParts.Def")

#define TEMP_FONT_NAME		_T("Standard")

#define	TEMPIN_PARTS_TYPE	29

// オプション設定
#define SET_PARTS_FRAME		0x0001				// 立体枠有り
#define SET_PARTS_EDGE		0x0002				// 縁線有り

// 部品の表示モード
#define TEMP_MODE_NOSTR		0					// 入力中では無い状態
#define TEMP_MODE_STR		1					// 入力元文字列表示中
#define TEMP_MODE_MAX		2					// 入力最大値表示中
#define TEMP_MODE_MIN		3					// 入力最小値表示中
#define TEMP_MODE_INPUT		4					// 入力中文字列表示中

#define MAX_TEMPIN_CHAR		32					// 入力可能最大文字数

#define PARTS_ID		_T("TMP")				//部品ID名
#define PARTS_ID_FORM	_T("TMP%04d")			//部品ID表示フォーマット
#define PARTS_NAME		_T("ﾃﾝﾎﾟﾗﾘ入力")		//部品名称
#define PARTS_DEF_FILE	_T("TempInParts.def")	//部品既定値格納ファイル名称

//////////////////////////////////////////////////////////////////////////////
// テンポラリ入力部品構造体(BLDR)
typedef struct _PANEL_TEMPIN_OM {
												// === 一般タブ ===
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];		//  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];	//  コメント 
#endif
	short		nDispType;						// 表示項目(0=ﾃﾝﾎﾟﾗﾘ入力、1=最大値、2=最小値)
												// === 背景・周辺枠タブ ===
	WORD		wOption;						// ｵﾌﾟｼｮﾝ設定
												//  0x0001:立体枠有無
												//  0x0002:縁線有無
	short		nLangCnt;						// 保持銘板文字数
	PPANEL_CAPTION2 pCaption;					// 文字属性情報のポインタ
	BYTE		ucBackColor;					// 背景色
	BYTE		ucLineLTColor;					// 立体枠左上色
	BYTE		ucLineRBColor;					// 立体枠右下色
	BYTE		ucEdgeColor;					// 縁線色
	short		nFrameSize;						// 周辺枠サイズ
	char		xxx[8];							// 予約

} PANEL_TEMPIN_OM, *PPANEL_TEMPIN_OM;


//////////////////////////////////////////////////////////////////////////////
// テンポラリ入力部品構造体(RUN)
typedef struct _PANEL_TEMPIN_OM_RUN {
												// === 一般タブ ===
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];		//  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];	//  コメント 
#endif
	short		nDispType;						// 表示項目(0=ﾃﾝﾎﾟﾗﾘ入力、1=最大値、2=最小値)
												// === 背景・周辺枠タブ ===
	WORD		wOption;						// ｵﾌﾟｼｮﾝ設定
												//  0x0001:立体枠有無
												//  0x0002:縁線有無
	short		nLangCnt;						// 保持銘板文字数
	PPANEL_CAPTION2 pCaption;					// 文字属性情報のポインタ
	BYTE		ucBackColor;					// 背景色
	BYTE		ucLineLTColor;					// 立体枠左上色
	BYTE		ucLineRBColor;					// 立体枠右下色
	BYTE		ucEdgeColor;					// 縁線色
    short		nFrameSize;						// 周辺枠サイズ
	char		xxx[8];							// 予約

	// === 以下RUN用情報 ======================================================
	unsigned short bReDraw		: 1;            //  再描画フラグ(1=再描画必要)
	unsigned short bDisp		: 1;            //  表示中フラグ(1=表示中)
	unsigned short bOverlap		: 1;            //  自部品以外の重なり再描画
	unsigned short bChanged		: 1;            //  変更有無フラグ(1=変化有り)
	unsigned short fff			: 12;           //  予約(0固定)
	short		*nFontNum;						// フォント番号 (IPSSDrawCaption用)
	short		nTempMode;						// テンポラリ入力モード
} PANEL_TEMPIN_OM_RUN, *PPANEL_TEMPIN_OM_RUN;


//////////////////////////////////////////////////////////////////////////////
// =========================  RUN  ↓====================================== //

/////////////////////////////////////////////////////////////////////////
//	ラン用関数宣言 //
long TMP_PartsRead( LPVOID pHandle, FILE *fp );
long TMP_PartsDataInit( LPVOID pHandle );
long TMP_PartsDataQuit( LPVOID pHandle );
void TMP_PartsDeviceInit( LPVOID pHandle );
void TMP_PartsLocalInit( LPVOID pHandle );
long TMP_PartsDataGet( LPVOID pHandle );
long TMP_IsTempType( LPVOID pHandle );
void TMP_SetParts( LPVOID pHandle );

// 描画関連
#ifndef _LINUX
static BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawParts( void* pHandle, void* lParam, PPANEL_TEMPIN_OM_RUN pMem);
#endif //_LINUX

// =========================  RUN  ↑====================================== //

#pragma pack()

#endif
