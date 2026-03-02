/*
 * $(s)
 * ファイル名
 *			gpidisplay.cpp
 *
 * 機能
 *			描画に関連するGPI関数群
 *
 * 主関数
 *			GPIInitPlatform()		- プラットフォームの初期化処理
 *			GPIQuitPlatform()		- プラットフォームの終了処理
 *			GPIGetVramHandle()		- VRAMハンドルの取得
 *			GPIReleaseVramHandle()	- VRAMハンドルの解放
 *			GPISetLayerParam()		- レイヤー情報の設定
 *			GPIGetLayerParam()		- レイヤー情報の取得
 *			GPISetPalette()			- パレット情報の設定
 *			GPIGetPalette()			- パレット情報の取得
 *			GPIPlotPixel()			- 1点描画
 *			GPIPlotPixels()			- 連続点描画
 *			GPIPlotNextPixel()		- 1点描画
 *			GPIPlotPixelAlpha()		- 1点描画(アンチエイリアス対応)
 *			GPIDrawPixelmap()		- イメージ描画
 *			GPIFlushScreen()		- 表示面のフラッシュ処理
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- インデックスカラーに対して正規に対応されていなかったので
 *				  主関数をメインにコードを全面的に改定
 *				- イベント系/タイマ系のGPI関数をgpievent.hに分割
 *
 */
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "genifa.h"
#include "gwin.h"
#include "gevent.h"
#include "tchar.h"
#include "gprivate.h"
#include "resource.h"
//-----------------------------------------------
// GPIの関数は全てC言語で作成する
#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

#include "gpidefine.h"
#include "gpimenu.h"

//-----------------------------------------------
// レイヤー数定義(最大16面)
#ifdef	_GPI_SUPPORT_LAYER
#define LAYER_NUM	3		// レイヤー数は、スタータキットに添付する
							// サンプルBSPにあわせて3面とする
#else //_GPI_SUPPORT_LAYER
#define	LAYER_NUM	1		// レイヤー未サポート時はレイヤー1面とする
#endif//_GPI_SUPPORT_LAYER

extern int ngZoom;
extern int ngChangeZoom;

//-----------------------------------------------
// 画面属性
static int		SIZEX			= DEFAULT_WIDTH;		// 画面サイズ(幅)
static int		SIZEY			= DEFAULT_HEIGHT;		// 画面サイズ(高さ)
short			s_nBitPerPixel	= DEFAULT_BPP;			//
short			s_nBytePerPixel	= (DEFAULT_BPP + 7) / 8;//

static TCHAR s_szFilePrefix[200];
static unsigned short s_nFileNumber;
static TCHAR s_szSaveFolder[MAX_PATH+1];
static int   s_iZoom;
static unsigned short   s_nChange;
TCHAR szProjectFile[MAX_PATH+1];

typedef struct {
	TCHAR	szRGB[16];
	int		nBitCount;
	DWORD	dwBitFields[3];		//ビットフィールド指定
	BYTE	byRShift[3];		//ビットフィールド指定
	BYTE	byLShift[3];		//ビットフィールド指定
} RGBPATTERN;


//-----------------------------------------------
// ウィンドウ
static int		s_nViewWidth;			//
static int		s_nViewHeight;			//
static int		s_nWindowOrginX = 0;	//
static int		s_nWindowOrginY = 0;	//
static bool		s_bShowHScroll = false;	//
static bool		s_bShowVScroll = false;	//
static int		s_nWidth;				//
static int		s_nHeight;				//
static TCHAR	s_szRGB[16];			//
static TCHAR	s_szTitle[MAX_TITLE_LENGTH+1] = {0, };
static int		s_nTitleBar;			//
static int		s_nScale = 0;			//
static RGBPATTERN *	s_prgbPattern;		//
static RGBPATTERN *	s_prgbPatternPal = NULL;//
static int		s_fBigEndian = FALSE;	//


//-----------------------------------------------
// Windows用変数
static HWND		s_hWnd;					// ウィンドウハンドル
static HDC		s_hDC;					// ディスプレイコンテキスト
static HDC		s_hMemDC;				// メモリデバイスコンテキストハンドル
static BITMAPINFO *	s_pbm = NULL;		// 描画用ビットマップ情報
static HBITMAP	s_hBitmap;				// ビットマップハンドル(s_pFrameBuffer)
static DWORD	s_dwBitFields[3];		// ビットフィールド指定
static bool		s_bFinSys = false;		// 終了フラグ
HWND     s_hViewWnd;

	   bool		s_bSecondaryDraw = false;
										//

//-----------------------------------------------
// フレームバッファ
static unsigned char *	s_pFrameBuffer = NULL;
										// Windowsが管理するビットマッププレーン
static unsigned char *	s_pLayerBuffer[LAYER_NUM] = {NULL, };
										// GPIが管理する描画プレーン

//-----------------------------------------------
// パレット関係
static int		s_fUsePalette = FALSE;	// パレット使用の有無(FALSE:ダイレクトカラー、TRUE:パレット)
static GColor	s_gcSystemPalette[LAYER_NUM][256] = {
	{0, },								// パレットデータ
};

//-----------------------------------------------
// デフォルトスクリーン用VRAM構造体
static GVram		s_gvVram[LAYER_NUM];	// VRAM構造体
static GPIUserData	s_guData[LAYER_NUM];	// ユーザデータ
//-----------------------------------------------
// フレームアニメーション用VRAM構造体
static GVram		s_gvAniVram;			// VRAM構造体
static GPIUserData	s_guAniData;			// ユーザデータ

static GVram		s_gvAniWinVram;			// VRAM構造体
static GPIUserData	s_guAniWinData;			// ユーザデータ

//-----------------------------------------------
// 内部関数定義
//-----------------------------------------------
// 内部関数定義
void 	GPIPlotPixel(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode );
void 	GPIPlotPixels(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt );
short	GPIDrawPixelmap(HGDRAW hDraw,GRFHeader *pGHeader,unsigned char *pData,short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax );

void	GPIFlushScreen( HGDRAW hDraw, short nX, short nY, short nWidth, short nHeight );
void	GPISetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray );
void	GPIGetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray );
short	GPISetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer );
short	GPIGetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer );
BOOL CALLBACK EnumWindowsForCloseVPanel( HWND hwnd, LPARAM lParam );


extern short	GPIFillRect(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, short nWidth, short nHeight, GColor gcColor, short nDrawingMode );
extern short	GPIPlotLine(HGDRAW hDraw, HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode );
extern void 	GPIMoveBlock( HGDRAW hDraw, HGVRAM hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode );

static BOOL	GPICreateLayer(void);										//
static unsigned char * GetPixelAdd(void *pFBuf, short x, short y);		// 指定座標のメモリ取得

static short CreateMemoryScreen(HWND hWnd);								//
static BOOL doInit(HINSTANCE hInstance, int nCmdShow);					// 初期化
static void WaitProc(long msec);										// メッセージ配信処理
static void ToScreen(short nX, short nY, short nWidth, short nHeight);	// 仮想VRAM→SCREEN転送
static void LoadConfig(void);	
static BOOL LoadGpimenuInfo( void );
static void WriteGpimenuInfo( void );										//

/*
 *	<summary>		:	プラットフォームの初期化	
 *
 *	<parameter>		:	(i)	void * pvParameter	: インスタンスハンドル
 *															(Windows版のみ)
 *
 *	<return>		:	FALSE	: 初期化失敗
 *						TRUE	: 初期化成功
 *	
 *	<description>	:	本関数は、GDInitPlatform関数の中から呼び出される
 *						関数であり、GUIタスクで使用するハードウェアの初
 *						期化を行う。
 *						サンプルでは、表示に使用するウィンドウの作成を
 *						行う。引数のpvParameterはGDInitPlatformの引数で
 *						あるpvParameterがそのまま渡る用になっており、
 *						Windows版では、インスタンスハンドルの受け渡しに
 *						使用している。
 */
short	GPIInitPlatform(void *pvParameter)
{
	//
	if(!doInit((HINSTANCE)pvParameter, SW_SHOW)) {
		return FALSE;
	}
	//
	if(!GPICreateLayer()) {
		return FALSE;
	}

	// デフォルトスクリーン用の設定値を一旦アニメーション用VRAMハンドルにコピー
	memcpy(&s_gvAniVram, &s_gvVram, sizeof(GVram));

	// フレームアニメーション用VRAMハンドルを生成
	s_gvAniVram.nType = MEMORY_SCREEN;					// VRAMタイプ( = MEMORY_SCREEN)
	s_gvAniVram.nWidth = (short)SIZEX*2;			// 幅
	s_gvAniVram.nHeight = (short)SIZEY*2;			// 高さ
	s_gvAniVram.nBitsPerPixel = s_nBitPerPixel;	// 1ピクセルあたりのビット数
	s_gvAniVram.nBytesPerLine = (short)(SIZEX*2* s_nBytePerPixel);
	s_gvAniVram.pvData = &s_guAniData;					// ユーザデータ
	s_gvAniVram.nAlphaBitsPerPixel = 8;					// 1ピクセルあたりのビット数
	s_gvAniVram.nAlphaBytesPerLine = s_gvAniVram.nWidth;// 1ラインあたりのバイト数

	// アニメーション用フレームバッファをアロケート
	s_gvAniVram.pcFrameBuffer      = new char[s_gvAniVram.nWidth * s_gvAniVram.nHeight * s_nBytePerPixel];
													// 通常バッファ
	s_gvAniVram.pcAlphaFrameBuffer = new char[s_gvAniVram.nWidth * s_gvAniVram.nHeight];
													// α用バッファ
	if(s_gvAniVram.pcFrameBuffer == NULL || s_gvAniVram.pcAlphaFrameBuffer == NULL) {
		// アロケーションエラーならば...
		if(s_gvAniVram.pcFrameBuffer      == NULL)	delete s_gvAniVram.pcFrameBuffer;
		if(s_gvAniVram.pcAlphaFrameBuffer == NULL)	delete s_gvAniVram.pcAlphaFrameBuffer;
		return FALSE;
	}

	// デフォルトスクリーン用の設定値を一旦アニメーション用VRAMハンドルにコピー
	memcpy(&s_gvAniWinVram, &s_gvVram, sizeof(GVram));

	// フレームアニメーション用VRAMハンドルを生成
	s_gvAniWinVram.nType = MEMORY_SCREEN;					// VRAMタイプ( = MEMORY_SCREEN)
	s_gvAniWinVram.nWidth = (short)SIZEX*2;			// 幅
	s_gvAniWinVram.nHeight = (short)SIZEY*2;			// 高さ
	s_gvAniWinVram.nBitsPerPixel = s_nBitPerPixel;	// 1ピクセルあたりのビット数
	s_gvAniWinVram.nBytesPerLine = (short)(SIZEX*2* s_nBytePerPixel);
	s_gvAniWinVram.pvData = &s_guAniWinData;					// ユーザデータ
	s_gvAniWinVram.nAlphaBitsPerPixel = 8;					// 1ピクセルあたりのビット数
	s_gvAniWinVram.nAlphaBytesPerLine = s_gvAniWinVram.nWidth;// 1ラインあたりのバイト数

	// アニメーション用フレームバッファをアロケート
	s_gvAniWinVram.pcFrameBuffer      = new char[s_gvAniWinVram.nWidth * s_gvAniWinVram.nHeight * s_nBytePerPixel];
													// 通常バッファ
	s_gvAniWinVram.pcAlphaFrameBuffer = new char[s_gvAniWinVram.nWidth * s_gvAniWinVram.nHeight];
													// α用バッファ
	if(s_gvAniWinVram.pcFrameBuffer == NULL || s_gvAniWinVram.pcAlphaFrameBuffer == NULL) {
		// アロケーションエラーならば...
		if(s_gvAniWinVram.pcFrameBuffer      == NULL)	delete s_gvAniWinVram.pcFrameBuffer;
		if(s_gvAniWinVram.pcAlphaFrameBuffer == NULL)	delete s_gvAniWinVram.pcAlphaFrameBuffer;
		return FALSE;
	}

	return TRUE;
}

/*
 *	<summary>		:	プラットフォームの終了処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE(0):	終了処理失敗
 *						TRUE(1):	終了処理成功
 *
 *	<description>	:	本関数は、GDQuitPlatform関数の中から呼び出される
 *						関数であり、GUIタスクで使用したハードウェアの終了
 *						処理を行う。
 *						サンプルではでは、WM_CLOSEをPostして、Windowを終了さ
 *						せる。
 */
short	GPIQuitPlatform(void)
{
	int	i;
	
	//EnumWindows( EnumWindowsForCloseVPanel, 0 );

	// 自分自身にWM_CLOSEをポストする
	PostMessage(s_hWnd, WM_CLOSE, 0, 0);

	// 各レイヤーに用意したフレームバッファを破棄する
	for(i = 0; i < LAYER_NUM; i++) {
		delete s_pLayerBuffer[i];
	}

	// フレームアニメーション用フレームバッファを破棄する
	delete s_gvAniVram.pcFrameBuffer;		// ビットマップ
	delete s_gvAniVram.pcAlphaFrameBuffer;	// アルファ

	return TRUE;
}

/*
 *	<summary>		:	VRAMハンドルの取得
 *
 *	<parameter>		:	HGDRAW hDraw;	: GENIFA2描画ハンドル
 *						short nType;	: 画面種類
 *
 *	<return>		:	NULL		: VRAMハンドル取得失敗
 *						NULL以外	: VRAMハンドルへのポインタ
 *
 *	<description>	:	本関数は、GDOpenDrawHandle、GDSetDisplayおよび
 *						GDSetDisplay関数の中から呼び出される関数であり、
 *						nTypeで指定されるVRAMのハンドルを返す関数である。
 *						複数ページのVRAMを使い分けるシステムの場合には、
 *						GPIGetVramHandle内で、VRAMハンドルを生成するので
 *						はなく、GPIInitPlatform内であらかじめVRAMハンドル
 *						を作成しておき、GPIGetVramHandleでは、nTypeで指定
 *						されたVRAMハンドルを返すだけの処理にする。
 */
HGVRAM GPIGetVramHandle(HGDRAW hDraw, short nType)
{
	HGVRAM	pgvRet = NULL;	// 戻り値

	if((0 <= nType) && (nType < LAYER_NUM)) {
		// デフォルトスクリーンの場合
		pgvRet = (HGVRAM)&s_gvVram[nType];
	} else if(nType == MEMORY_SCREEN) {
		// アニメーション用の場合
		pgvRet = (HGVRAM)&s_gvAniVram;
	} else if(nType == MEMORY_SCREEN_WINDOW) {
		// アニメーション用の場合
		pgvRet = (HGVRAM)&s_gvAniWinVram;
	}


	return pgvRet;
}

/*
 *	<summary>		:	VRAMハンドルの解放
 *
 *	<parameter>		:	HGDRAW hDraw;	:GENIFA2描画ハンドル
 *						HGVRAM hVram;	:解放するVRAM
 *
 *	<return>		:	なし
 *
 *	<description>	:	本関数は、GPIGetVramHandleで取得したVRAMハンドルを
 *						リリースする時に呼び出される関数である。
 *						サンプルではGPIGetVramHandleで取得したVRAMハンドル
 *						を解放している。
 *						複数ページのVRAMを使い分けるシステムの場合には、ここで
 *						解放するのではなく、GPIQuitPlatformで解放する。
 */
void GPIReleaseVramHandle(HGDRAW hDraw, HGVRAM hVram)
{
	/* no operate.	*/
}

/*
 *	<summary>		:	レイヤー情報の設定
 *
 *	<parameter>		:	HGDRAW hDraw;		:
 *						HGVRAM hVram;		:
 *						GLayer *pGLayer;	:
 *
 *	<return>		:	TRUE :
 *						FALSE:
 *
 *	<description>	:
 *
 */
short GPISetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;

	/* レイヤ構成上、未使用のレイヤは登録しない */
	if((pLayer->ulStatus & GLAYER_ENABLE) == 0) {
		return TRUE;
	}

	// 該当レイヤをアクティブにする
	// このフラグがONするとGPIFlushScreen関数でのフラッシュ対象となる
	pUserData->nActiveLayer = 1;

	// レイヤパラメータをVRAMハンドル内に保持する
	pUserData->glLayerParam = *pLayer;

	pUserData->gcTransparentColor = pLayer->gcTransparentColor;

	return TRUE;
}

/*
 *	<summary>	:
 *
 *	<parameter>	:	HGDRAW hDraw;		:
 *					HGVRAM hVram;		:
 *					GLayer *pGLayer;	:
 *
 *	<return>	:	TRUE :
 *					FALSE:
 *
 *	<description>
 *				:
 *
 */
short GPIGetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;

	*pLayer = pUserData->glLayerParam;

	return TRUE;
}

/*
 *	<summary>	:	パレット情報の設定
 *
 *	<parameter>	:	HGDRAW hDraw;			:
 *					short nStart;			:
 *					short nCount;			:
 *					GColor *pgcColorArray;	:
 *
 *	<return>	:	TRUE :
 *					FALSE:
 *
 *	<description>
 *				:
 *
 */
void GPISetPalette(HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray)
{
	GVram *	pgVram = (GVram *)hDraw->hDrawVram;
	int		i;
	int		nIndex;
	int		nLayerNo;

	// 引数チェック
	if(pgcColorArray == NULL) {
		return;
	}

	// レイヤーNo,の範囲チェック
	if((0 <= pgVram->nType) || (pgVram->nType < LAYER_NUM)) {
		nLayerNo = pgVram->nType;
	} else {
		return;
	}

	// パレットデータをGPI管理領域へコピー
	for(i = 0, nIndex = nStart; (i < nCount) && (nIndex < 256); i++, nIndex++) {
		s_gcSystemPalette[nLayerNo][nIndex] = pgcColorArray[i];
	}

	return;
}

/*
 *	<summary>	:	パレット情報の取得
 *
 *	<parameter>	:	HGDRAW hDraw;			:
 *					short nStart;			:
 *					short nCount;			:
 *					GColor *pgcColorArray;	:
 *
 *	<return>	:	TRUE :
 *					FALSE:
 *
 *	<description>
 *				:
 *
 */
void GPIGetPalette(HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray)
{
	GVram *	pgVram = (GVram *)hDraw->hDrawVram;
	int		i;
	int		nIndex;
	int		nLayerNo;

	// 引数チェック
	if(pgcColorArray == NULL) {
		return;
	}

	// レイヤーNo,の範囲チェック
	if((0 <= pgVram->nType) || (pgVram->nType < LAYER_NUM)) {
		nLayerNo = pgVram->nType;
	} else {
		return;
	}

	// パレットデータをGPI管理領域からコピー
	for(i = 0, nIndex = nStart; (i < nCount) && (nIndex < 256); i++, nIndex++) {
		pgcColorArray[i] = s_gcSystemPalette[nLayerNo][nIndex];
	}

	return;
}

/*
 *	<summary>		:	指定座標への1点描画
 *
 *	<parameter>		:	HGDRAW hDraw;		: GENIFA2描画ハンドル
 *						HGVRAM hVram;		: 描画するVRAMハンドル
 *						short nX;			: 横位置
 *						short nY;			: 縦位置
 *						GColor gcColor;		: 描画色
 *						short nDrawingMode;	: 描画方式
 *
 *	<return>		:	なし
 *
 *	<description>	:	本関数は、hVramで指定されるVRAMに対してnX,nY位置に
 *						gcColorで点を描画する時に呼ばれる関数である。
 *						本関数をコールした後、GPIPlotNextPixelを呼び出し、
 *						同じ色情報、描画方式で横方向に1ドット移動した位置に
 *						描画する事を可能とするため、色情報とVRAM位置を
 *						記憶しておく必要がある。
 *						サンプルでは、描画モードはGRASTER_OPERATION_REPLACE
 *						(上書き)のみに対応している。
 *						GRASTER_OPERATION_AND
 *						GRASTER_OPERATION_OR
 *						GRASTER_OPERATION_XOR
 *						にも、対応する必要がある。
 */
void GPIPlotPixel(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
														//
	unsigned char *	pcBuff;								//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		nBytesPerLine = hVram->nBytesPerLine;		//

	// 座標からVRAMアドレス計算
	pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX, nY, nBytesPerPixel, nBytesPerLine);

	// 背景色と描画色で論理演算
	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
			break;
		case GRASTER_OPERATION_AND:
			COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
			break;
		case GRASTER_OPERATION_OR:
			COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor);
			break;
		case GRASTER_OPERATION_XOR:
			COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor);
			break;
		default:
			// no operate.
			break;
	}

	// ユーザデータ領域に次のピクセルのアドレスを保持
	pUserData->pBuf = pcBuff + ((nBitsPerPixel + 7) / 8 );

	// ユーザデータ領域に描画色・描画モードを保持(GPIPlotNextPixel用)
	pUserData->nDrawingMode	= nDrawingMode;
	pUserData->color = gcColor;

	s_bSecondaryDraw = TRUE;

	return;
}


/*
 *	<summary>		:	指定座標への連続点描画
 *
 *	<parameter>		:	HGDRAW hDraw;		: GENIFA2描画ハンドル
 *						HGVRAM hVram;		: 描画するVRAMハンドル
 *						short nX;			: 横位置
 *						short nY;			: 縦位置
 *						GColor gcColor;		: 描画色
 *						short nDrawingMode;	: 描画方式
 *						short nCnt;			: 描画回数
 *
 *	<return>		:	なし
 *
 *	<description>	:	本関数は、hVramで指定されるVRAMに対してnX,nY位置に
 *						gcColorで点をnCnt回描画する時に呼ばれる関数である。
 *						本関数をコールした後、GPIPlotNextPixelを呼び出し、
 *						サンプルでは、描画モードはGRASTER_OPERATION_REPLACE
 *						(上書き)のみに対応している。
 *						GRASTER_OPERATION_AND
 *						GRASTER_OPERATION_OR
 *						GRASTER_OPERATION_XOR
 *						にも、対応する必要がある。
 */
void GPIPlotPixels(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
														//
	unsigned char *	pcBuff;								//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		nBytesPerLine = hVram->nBytesPerLine;		//
	int		i;											//

	// 座標からVRAMアドレス計算
	pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX, nY, nBytesPerPixel, nBytesPerLine);

	for(i = 0; i < nCnt; i++) {
		// 背景色と描画色で論理演算
		switch(nDrawingMode) {
			case GRASTER_OPERATION_REPLACE:
				SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
				break;
			case GRASTER_OPERATION_AND:
				COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
				break;
			case GRASTER_OPERATION_OR:
				COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				break;
			case GRASTER_OPERATION_XOR:
				COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				break;
			default:
				// no operate.
				break;
		}

		// ポインタの次のピクセルへ移動
		pcBuff += ((nBitsPerPixel + 7) / 8 );
	}

	// ユーザデータ領域に次のピクセルのアドレスを保持
	pUserData->pBuf = pcBuff + ((nBitsPerPixel + 7) / 8 );

	// ユーザデータ領域に描画色・描画モードを保持(GPIPlotNextPixel用)
	pUserData->nDrawingMode	= nDrawingMode;
	pUserData->color = gcColor;

	s_bSecondaryDraw = TRUE;

	return;
}

/*
 *	<summary>		:	指定座標への1点描画
 *
 *	<parameter>		:	HGDRAW hDraw;		: GENIFA2描画ハンドル
 *						HGVRAM hVram;		: 描画するVRAMハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	本関数は、GPIPlotPixelで指定した、同じ色情報、
 *						描画方式で横方向に1ドット移動した位置に描画
 *						する時に呼び出される関数である。
 *						GPIPlotPixel時に記憶した、色情報と描画方式で
 *						1ドットずれた位置に描画をおこなう。
 *						サンプルでは、描画モードはGRASTER_OPERATION_REPLACE
 *						(上書き)のみに対応している。
 *						GRASTER_OPERATION_AND
 *						GRASTER_OPERATION_OR
 *						GRASTER_OPERATION_XOR
 *						にも、対応する必要がある。
 */
void	GPIPlotNextPixel(HGDRAW hDraw, HGVRAM hVram)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
														//
	unsigned char *	pcBuff;								//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nDrawingMode;								//
	GColor	gcColor;									//

	// ユーザデータ領域から各描画属性を取得
	pcBuff = pUserData->pBuf;				// 描画位置
	nDrawingMode = pUserData->nDrawingMode;	// 描画モード
	gcColor = pUserData->color;				// 描画色

	// 背景色と描画色で論理演算
	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
			break;
		case GRASTER_OPERATION_AND:
			COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
			break;
		case GRASTER_OPERATION_OR:
			COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor);
			break;
		case GRASTER_OPERATION_XOR:
			COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor);
			break;
		default:
			// no operate.
			break;
	}

	// ユーザデータ領域に次のピクセルのアドレスを保持
	pUserData->pBuf = pcBuff + ((nBitsPerPixel + 7) / 8 );

	s_bSecondaryDraw = TRUE;

	return;
}

/*
 *	<summary>		:	指定座標への1点描画(アンチエイリアス対応)
 *
 *	<parameter>		:	HGDRAW hDraw;			: 描画ハンドル
 *						HGVRAM hVram;			: VRAMハンドル
 *						short nX;				: 描画位置(X座標)
 *						short nY;				: 描画位置(Y座標)
 *						GColor gcColor;			: 描画色
 *						short nDrawingMode;		: 描画モード
 *						unsigned char ucAlpha	: α値(フォントデータ依存)
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *						
 *						α値の範囲はフォントデータに依存するので、フォントデータ
 *						にあわせて描画色の演算部分をカスタマイズする
 *
 */
void GPIPlotPixelAlpha(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor,
														short nDrawingMode, unsigned char ucAlpha)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
														//
	unsigned char *	pcBuff;								//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		nBytesPerLine = hVram->nBytesPerLine;		//
	GColor	gcBackColor;								//

	// 座標からVRAMアドレス計算
	pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX, nY, nBytesPerPixel, nBytesPerLine);

	// 描画モードがリプレスの場合のみ対応
	if(nDrawingMode == GRASTER_OPERATION_REPLACE) {
		// フレームバッファから背景色を取得
		GET_FB_TO_COLOR(pcBuff, nBitsPerPixel, gcBackColor);

		// 背景色と描画色で論理演算

		// フレームバッファに描画色を反映
		SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
	}

	// ユーザデータ領域に次のピクセルのアドレスを保持
	pUserData->pBuf = pcBuff + ((nBitsPerPixel + 7) / 8 );

	// ユーザデータ領域に描画色・描画モードを保持(GPIPlotNextPixel用)
	pUserData->nDrawingMode	= nDrawingMode;
	pUserData->color = gcColor;

	s_bSecondaryDraw = TRUE;

	return;
}


/*
 *	<Summary>		:	イメージ描画
 *
 *	<Parameter>		:	HGDRAW hDraw;			: 描画ハンドル
 *						GRFHeader *pGHeader;	: BMP情報構造体
 *						unsigned char *pData;	: BMPデータ
 *						short nXoffset;			: クリッピング後のBMPの描画開始X座標
 *						short nYoffset;			: クリッピング後のBMPの描画開始Y座標
 *						short nXmin;			: 表示エリア
 *						short nYmin;			: 表示エリア
 *						short nXmax;			: 表示エリア
 *						short nYmax;			: 表示エリア
 *
 *	<Return>		:	GPI_E_SUCCESS		: ユーザ描画処理を実行(未使用)
 *					GPI_E_NO_SUPPORT	: GENIFA の標準処理を実施
 *
 *	<Description>	:	イメージデータをフレームバッファへ直接転送する。
 *
 */
short GPIDrawPixelmap(HGDRAW hDraw,GRFHeader *pGHeader,unsigned char *pData,
					  short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax )
{
	return GPI_E_NO_SUPPORT;
}


/*
 *	<summary>		:	裏VRAMから表VRAMへの転送
 *
 *	<parameter>		:	HGDRAW hDraw;		: GENIFA2描画ハンドル
 *						short nX;			: 転送開始横位置
 *						short nY;			: 転送開始縦位置
 *						short nWidth;		: 転送横幅
 *						short nHeight;		: 転送縦幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	本関数は、一連のGENIFA2による描画が終了した
 *						あとに、実画面への転送トリガとして呼び出される
 *						関数である。GDFlushScreenから呼び出され、
 *						GPI内部で裏VRAMから表VRAMへの転送を行う時に
 *						使用する。GPI内部で直接表VRAMへの描画を行って
 *						いる場合には、ここでの処理は必要ない。
 *						サンプル版では、描画はメモリDCに行っているため
 *						BitBltを使用してスクリーンへ転送している。
 */
void GPIFlushScreen( HGDRAW hDraw, short nX, short nY, short nWidth, short nHeight )
{
	GVram *			pgVram = (GVram *)hDraw->hDrawVram;
	unsigned char *	pcSrc = NULL;
	unsigned char *	pcDst = NULL;
	int				nLayer;
	int				x, y;
	int				nXmin, nXmax;
	int				nYmin, nYmax;
	BOOL			 fTransColor;
	GColor			gcTransColor;
	BOOL			 fAlphaValue;
	unsigned char	ucAlphaValue;
	GColor			gcForeColor;
	GColor			gcBackColor;
	int				nSrcBiPP, nSrcByPP, nSrcByPL;
	int				nDstBiPP, nDstByPP, nDstByPL;
	GColor			gcForeRed, gcForeGreen, gcForeBlue;	//
	GColor			gcBackRed, gcBackGreen, gcBackBlue;	//
	int				nScreenIndex = 0;
	short			nByPLRev;			/* Byte/Lineの値補正値 */

	// カラーマスク用変数
	unsigned char	ucSrcShiftRed, ucSrcShiftGreen, ucSrcShiftBlue;	//
	unsigned char	ucDstShiftRed, ucDstShiftGreen, ucDstShiftBlue;	//
	GColor			gcSrcMaskRed , gcSrcMaskGreen , gcSrcMaskBlue ;	//
	GColor			gcDstMaskRed , gcDstMaskGreen , gcDstMaskBlue ;	//
	GColor			gcSrcMLBRed  , gcSrcMLBGreen  , gcSrcMLBBlue  ;	//
	GColor			gcDstMLBRed  , gcDstMLBGreen  , gcDstMLBBlue  ;	//
	GColor			gcSrcFillRed , gcSrcFillGreen , gcSrcFillBlue ;	//
	GColor			gcDstFillRed , gcDstFillGreen , gcDstFillBlue ;	//

	// フラッシュ範囲座標を算出
	nXmin = nX;
	nYmin = nY;
	nXmax = (nX + nWidth  - 1);
	nYmax = (nY + nHeight - 1);

#ifdef	_GPI_SUPPORT_LAYER
	// 描画用フレームバッファをクリア
	for(y = nYmin; y <= nYmax; y++) {
		pcDst = GetPixelAdd(s_pFrameBuffer, nXmin, y);
		memset(pcDst, 0, (nWidth * s_nBytePerPixel));
	}
#endif//_GPI_SUPPORT_LAYER

	// 色マスク
	gcDstMaskRed   = s_prgbPattern->dwBitFields[0];
	gcDstMaskGreen = s_prgbPattern->dwBitFields[1];
	gcDstMaskBlue  = s_prgbPattern->dwBitFields[2];
	GPIMakeColorParam(gcDstMaskRed  , (char *)&ucDstShiftRed  , &gcDstMLBRed  , &gcDstFillRed  );
	GPIMakeColorParam(gcDstMaskGreen, (char *)&ucDstShiftGreen, &gcDstMLBGreen, &gcDstFillGreen);
	GPIMakeColorParam(gcDstMaskBlue , (char *)&ucDstShiftBlue , &gcDstMLBBlue , &gcDstFillBlue );

	// 全レイヤーからフレームバッファに描画
	for(nLayer = 0; nLayer < LAYER_NUM; nLayer++) {
		// レイヤーが非アクティブであればフラッシュ対象としない
		if(!s_guData[nLayer].nActiveLayer) {
			continue;	// 次の(前面の)レイヤーへ
		}

		// 透過およびαブレンディングの情報を取得
		fTransColor = (s_guData[nLayer].glLayerParam.ulStatus & GLAYER_USE_TRANSPARENT)? TRUE: FALSE;
																	//
		gcTransColor = s_guData[nLayer].gcTransparentColor;		//
		fAlphaValue = (s_guData[nLayer].glLayerParam.ulStatus & GLAYER_USE_ALPHABLENDING)? TRUE: FALSE;
																	//
		ucAlphaValue =  s_guData[nLayer].glLayerParam.ucAlphaValue;	//

		// ソース側FBの情報を取得
		nSrcBiPP = s_gvVram[nLayer].nBitsPerPixel;					//
		nSrcByPP = (s_gvVram[nLayer].nBitsPerPixel + 7) / 8;		//
		nSrcByPL = nSrcByPP * s_gvVram[nLayer].nWidth;				//
		// デスティネーション側FBの情報を取得
		nDstBiPP = s_prgbPattern->nBitCount;						//
		nDstByPP = (s_prgbPattern->nBitCount + 7) / 8;				//
		nDstByPL = nDstByPP * SIZEX;								//

		/* 画面サイズ(幅)が4の倍数以外の場合、折り返し位置がずれて描画が */
		/* 崩れるためnDstByPLの値を4の倍数に補正する                     */
		if( nDstByPL%4 ){
			nByPLRev = 4 - nDstByPL%4;
			nDstByPL += nByPLRev;
		}

		if( s_guData[nLayer].glLayerParam.ulStatus & GLAYER_USE_PALETTE ){
			gcSrcMaskRed   = s_prgbPatternPal->dwBitFields[0];
			gcSrcMaskGreen = s_prgbPatternPal->dwBitFields[1];
			gcSrcMaskBlue  = s_prgbPatternPal->dwBitFields[2];
			GPIMakeColorParam(gcSrcMaskRed  , (char *)&ucSrcShiftRed  , &gcSrcMLBRed  , &gcSrcFillRed  );
			GPIMakeColorParam(gcSrcMaskGreen, (char *)&ucSrcShiftGreen, &gcSrcMLBGreen, &gcSrcFillGreen);
			GPIMakeColorParam(gcSrcMaskBlue , (char *)&ucSrcShiftBlue , &gcSrcMLBBlue , &gcSrcFillBlue );
		}
		else{
			// 
			gcSrcMaskRed   = s_gvVram[nLayer].gcRedMask  ;
			gcSrcMaskGreen = s_gvVram[nLayer].gcGreenMask;
			gcSrcMaskBlue  = s_gvVram[nLayer].gcBlueMask ;
			GPIMakeColorParam(gcSrcMaskRed  , (char *)&ucSrcShiftRed  , &gcSrcMLBRed  , &gcSrcFillRed  );
			GPIMakeColorParam(gcSrcMaskGreen, (char *)&ucSrcShiftGreen, &gcSrcMLBGreen, &gcSrcFillGreen);
			GPIMakeColorParam(gcSrcMaskBlue , (char *)&ucSrcShiftBlue , &gcSrcMLBBlue , &gcSrcFillBlue );
		}

		//-----------------------------------
		// αブレンディングが0%(全透過)な場合
		if(fAlphaValue && ucAlphaValue == 0) {
			// 透過なので描画処理は無し
		//-------------------------------------
		// 透過色もアルファブレンドも無効な場合
		} else if(!fTransColor && !fAlphaValue) {
			// Y座標系ループ
			for(y = nYmin; y <= nYmax; y++) {
				// フレームバッファ上のポインタを算出
				pcSrc = &s_pLayerBuffer[nLayer][(y * nSrcByPL) + (nXmin * nSrcByPP)];
				pcDst = &((unsigned char *)s_pFrameBuffer)[(y * nDstByPL) + (nXmin * nDstByPP)];

				// X座標系ループ
				for(x = nXmin; x <= nXmax; x++) {
					// 描画
					GET_FB_TO_COLOR(pcSrc, nSrcBiPP, gcForeColor);	// ソース側FBから取得
					// パレットの判定方法を変更 >>
					//if(s_fUsePalette) {								// パレット使用ならばCLUTを参照
					if(s_guData[nLayer].glLayerParam.ulStatus & GLAYER_USE_PALETTE) {								// パレット使用ならばCLUTを参照
						gcForeColor &= 0xFF;
						gcForeColor = s_gcSystemPalette[nLayer][gcForeColor];

						// 前景色の色成分を抽出
						gcForeRed   = GPIGetColorValue(gcForeColor, gcSrcMaskRed  , ucSrcShiftRed  , gcSrcMLBRed  , gcSrcFillRed  );
						gcForeGreen = GPIGetColorValue(gcForeColor, gcSrcMaskGreen, ucSrcShiftGreen, gcSrcMLBGreen, gcSrcFillGreen);
						gcForeBlue  = GPIGetColorValue(gcForeColor, gcSrcMaskBlue , ucSrcShiftBlue , gcSrcMLBBlue , gcSrcFillBlue );

						// 色成分を合成
						gcForeColor = (GPISetColorValue(gcForeRed  , gcDstMaskRed  , ucDstShiftRed  ) |
									   GPISetColorValue(gcForeGreen, gcDstMaskGreen, ucDstShiftGreen) |
									   GPISetColorValue(gcForeBlue , gcDstMaskBlue , ucDstShiftBlue ));
					}
					// パレットの判定方法を変更 <<
					SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);	// デスティネーション側FBに格納

					// ポインタ移動
					pcSrc += nSrcByPP;		// ソース側FB
					pcDst += nDstByPP;		// デスティネーション側FB
				}
			}
		//-----------------------------------------------
		// 透過色かアルファブレンドのどちらかが有効な場合
		} else {
			// Y座標系ループ
			for(y = nYmin; y <= nYmax; y++) {
				// フレームバッファ上のポインタを算出
				pcSrc = &s_pLayerBuffer[nLayer][(y * nSrcByPL) + (nXmin * nSrcByPP)];
				pcDst = &((unsigned char *)s_pFrameBuffer)[(y * nDstByPL) + (nXmin * nDstByPP)];

				// X座標系ループ
				for(x = nXmin; x <= nXmax; x++) {
					// 描画色を取得
					GET_FB_TO_COLOR(pcSrc, nSrcBiPP, gcForeColor);

					//---------------------
					// 描画色が透過色の場合
					if(fTransColor && (gcTransColor == gcForeColor)) {
						// 透過色なので描画しない
					//-----------------------------
					// αブレンディングや有効な場合
					} else if(fAlphaValue) {
						// 背景色を取得
						GET_FB_TO_COLOR(pcDst, nDstBiPP, gcBackColor);

						// パレット使用ならばCLUTを参照
						// パレットの判定方法を変更 >>
						//if(s_fUsePalette) {
						if(s_guData[nLayer].glLayerParam.ulStatus & GLAYER_USE_PALETTE) {								// パレット使用ならばCLUTを参照
							gcForeColor &= 0xFF;
							gcForeColor = s_gcSystemPalette[nLayer][gcForeColor];
						}
						// パレットの判定方法を変更 <<

						// ブレンディング処理を実行

						// 前景色の色成分を抽出
						gcForeRed   = GPIGetColorValue(gcForeColor, gcSrcMaskRed  , ucSrcShiftRed  , gcSrcMLBRed  , gcSrcFillRed  );
						gcForeGreen = GPIGetColorValue(gcForeColor, gcSrcMaskGreen, ucSrcShiftGreen, gcSrcMLBGreen, gcSrcFillGreen);
						gcForeBlue  = GPIGetColorValue(gcForeColor, gcSrcMaskBlue , ucSrcShiftBlue , gcSrcMLBBlue , gcSrcFillBlue );

						// 背景色の色成分を抽出
						gcBackRed   = GPIGetColorValue(gcBackColor, gcDstMaskRed  , ucDstShiftRed  , gcDstMLBRed  , gcDstFillRed  );
						gcBackGreen = GPIGetColorValue(gcBackColor, gcDstMaskGreen, ucDstShiftGreen, gcDstMLBGreen, gcDstFillGreen);
						gcBackBlue  = GPIGetColorValue(gcBackColor, gcDstMaskBlue , ucDstShiftBlue , gcDstMLBBlue , gcDstFillBlue );

						// 色成分毎にブレンディング
						gcBackRed   = ((gcForeRed   * ucAlphaValue) + (gcBackRed   * (ALPHA_RANGE_HIGH - ucAlphaValue))) / ALPHA_RANGE_HIGH;
						gcBackGreen = ((gcForeGreen * ucAlphaValue) + (gcBackGreen * (ALPHA_RANGE_HIGH - ucAlphaValue))) / ALPHA_RANGE_HIGH;
						gcBackBlue  = ((gcForeBlue  * ucAlphaValue) + (gcBackBlue  * (ALPHA_RANGE_HIGH - ucAlphaValue))) / ALPHA_RANGE_HIGH;

						// 色成分を合成
						gcBackColor = (GPISetColorValue(gcBackRed  , gcDstMaskRed  , ucDstShiftRed  ) |
									   GPISetColorValue(gcBackGreen, gcDstMaskGreen, ucDstShiftGreen) |
									   GPISetColorValue(gcBackBlue , gcDstMaskBlue , ucDstShiftBlue ));

						// 描画
						SET_COLOR_TO_FB(pcDst, nDstBiPP, gcBackColor);
					//-------------------------------------------
					// 透過色でもなくαブレンディングも無効な場合
					} else {
						// パレットの判定方法を変更 >>
						//if(s_fUsePalette) {								// パレット使用ならばCLUTを参照
						if(s_guData[nLayer].glLayerParam.ulStatus & GLAYER_USE_PALETTE) {								// パレット使用ならばCLUTを参照
							gcForeColor &= 0xFF;
							gcForeColor = s_gcSystemPalette[nLayer][gcForeColor];

							// 前景色の色成分を抽出
							gcForeRed   = GPIGetColorValue(gcForeColor, gcSrcMaskRed  , ucSrcShiftRed  , gcSrcMLBRed  , gcSrcFillRed  );
							gcForeGreen = GPIGetColorValue(gcForeColor, gcSrcMaskGreen, ucSrcShiftGreen, gcSrcMLBGreen, gcSrcFillGreen);
							gcForeBlue  = GPIGetColorValue(gcForeColor, gcSrcMaskBlue , ucSrcShiftBlue , gcSrcMLBBlue , gcSrcFillBlue );

							// 色成分を合成
							gcForeColor = (GPISetColorValue(gcForeRed  , gcDstMaskRed  , ucDstShiftRed  ) |
										   GPISetColorValue(gcForeGreen, gcDstMaskGreen, ucDstShiftGreen) |
										   GPISetColorValue(gcForeBlue , gcDstMaskBlue , ucDstShiftBlue ));
						}
						// パレットの判定方法を変更 <<
						SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);	// デスティネーション側FBに格納
					}

					// ポインタ移動
					pcSrc += nSrcByPP;		// ソース側FB
					pcDst += nDstByPP;		// デスティネーション側FB
				}
			}
		}
	}
#if 0
	// カレット表示
	nXmin = tGPICaretInfo[nScreenIndex].sPX;
	nYmin = tGPICaretInfo[nScreenIndex].sPY;
	nXmax = (nXmin + tGPICaretInfo[nScreenIndex].sDX  - 1);
	nYmax = (nYmin + tGPICaretInfo[nScreenIndex].sDY  - 1);
	gcForeColor = tGPICaretInfo[nScreenIndex].gcColor;
	if(tGPICaretInfo[nScreenIndex].sStatus & GPI_CARET_OVERWRITE_MODE) {
		// 矩形描画
		for(y = nYmin; y <= nYmax; y++) {
			pcDst = &((unsigned char *)s_pFrameBuffer)[(y * nDstByPL) + (nXmin * nDstByPP)];
			for(x = nXmin; x <= nXmax; x++) {
				SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);
				pcDst += nDstByPP;
			}
		}
	}
	else {
		// Ｉ描画
		short nX1 = nXmin + (tGPICaretInfo[nScreenIndex].sDX / 4);
		short nX2 = nXmax - (tGPICaretInfo[nScreenIndex].sDX / 4);
		short nY1 = nYmin + (tGPICaretInfo[nScreenIndex].sDY / 8);
		short nY2 = nYmax - (tGPICaretInfo[nScreenIndex].sDY / 8);

		for(y = nYmin; y <= nY1; y++) {
			pcDst = &((unsigned char *)s_pFrameBuffer)[(y * nDstByPL) + (nXmin * nDstByPP)];
			for(x = nXmin; x <= nXmax; x++) {
				SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);
				pcDst += nDstByPP;
			}
		}
		for(; y <= nY2; y++) {
			pcDst = &((unsigned char *)s_pFrameBuffer)[(y * nDstByPL) + (nX1 * nDstByPP)];
			for(x = nX1; x <= nX2; x++) {
				SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);
				pcDst += nDstByPP;
			}
		}
		for(; y <= nYmax; y++) {
			pcDst = &((unsigned char *)s_pFrameBuffer)[(y * nDstByPL) + (nXmin * nDstByPP)];
			for(x = nXmin; x <= nXmax; x++) {
				SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);
				pcDst += nDstByPP;
			}
		}
	}
#endif
	// BitBLTする領域をYUVからRGBへ変換する
	if( _tcscmp( s_prgbPattern->szRGB, TEXT("YUV888") ) == 0 ){
		YUV2RGB_ConvArea(nX, nY, nWidth, nHeight);
	}

	// 画面へBitBlt
	ToScreen(nX, nY, nWidth, nHeight);
	WaitProc(0);

	return;
}

////////////////////////////////////////////////////////////////////////////////////
// 以下の関数は内部的に使用している関数
////////////////////////////////////////////////////////////////////////////////////


/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
static BOOL	GPICreateLayer(void)
{
	int		i;
	BOOL	fResult = TRUE;
	GUIFunctionTable *pFuncTbl;		// ファンクションテーブル

	// インデックスカラーかダイレクトカラーかの判定
	// パレットの判定方法を変更 >>
	s_nBitPerPixel = s_prgbPattern->nBitCount;
	// パレットの判定方法を変更 <<

	// 1ピクセルあたりのバイト数を算出
	s_nBytePerPixel = s_nBitPerPixel / 8;	// 8 is 1バイトのビット数

	// まずは初期化
	for(i = 0; i < LAYER_NUM; i++) {
		s_pLayerBuffer[i] = NULL;						//
		memset(&s_guData[i], 0, sizeof(GPIUserData));	// ユーザデータ
#ifndef	_GPI_SUPPORT_LAYER
		// レイヤー未対応の場合には無条件にアクティブにする
		s_guData[i].nActiveLayer = 1;
#endif//_GPI_SUPPORT_LAYER
	}

	// レイヤー毎のVRAMハンドルを生成
	for(i = 0; i < LAYER_NUM; i++) {
		// フレームバッファ用メモリを取得
		s_pLayerBuffer[i] = new unsigned char[SIZEX * SIZEY * s_nBytePerPixel];
		if(s_pLayerBuffer[i] == NULL) {
			// アロケーションエラー
			fResult = FALSE;
			break;
		}

		// ハンドルに値を設定
		s_gvVram[i].nType  = i;						// VRAMタイプ(レイヤーNo.とする)
		s_gvVram[i].nWidth = (short)SIZEX;			// 幅
		s_gvVram[i].nHeight = (short)SIZEY;			// 高さ
		s_gvVram[i].nBitsPerPixel = s_nBitPerPixel;	// 1ピクセルあたりのビット数
		s_gvVram[i].nBytesPerLine = (short)(SIZEX * s_nBytePerPixel);
													// 1ラインあたりのバイト数
		s_gvVram[i].pcFrameBuffer = (char* )s_pLayerBuffer[i];
													// VRAM先頭アドレスへのポインタ
		s_gvVram[i].pvData = &s_guData[i];			// ユーザデータ

		s_gvVram[i].ucColorMode = GCOLOR_DIRECT_COLOR_MODE;			//
		s_gvVram[i].gcRedMask   = s_prgbPattern->dwBitFields[0];	//
		s_gvVram[i].gcGreenMask = s_prgbPattern->dwBitFields[1];	//
		s_gvVram[i].gcBlueMask  = s_prgbPattern->dwBitFields[2];	//

		// ファンクションテーブル
		pFuncTbl = &s_gvVram[i].tFunctionTable;
		memset(pFuncTbl, 0x00, sizeof(GUIFunctionTable));
		pFuncTbl->fpGPIPlotPixel	 = (void (__cdecl *)(void *,void *,short,short,GColor,short))GPIPlotPixel;
		pFuncTbl->fpGPIPlotPixels	 = (void (__cdecl *)(void *,void *,short,short,GColor,short,short))GPIPlotPixels;
		pFuncTbl->fpGPIFlushScreen	 = (void (__cdecl *)(void *,short,short,short,short))GPIFlushScreen;
		pFuncTbl->fpGPIMoveBlock	 = (void (__cdecl *)(void *,void *,short,short,short,short,void *,short,short,short))GPIMoveBlock;
		pFuncTbl->fpGPIFillRect		 = (short (__cdecl *)(void *,void *,short,short,short,short,GColor,short))GPIFillRect;
		pFuncTbl->fpGPIPlotLine		 = (short (__cdecl *)(void *,void *,short,short,short,short,GColor,short))GPIPlotLine;
		pFuncTbl->fpGPIFillPolygon	 = NULL;
		pFuncTbl->fpGPIDrawChar		 = NULL;
		pFuncTbl->fpGPIDrawString	 = NULL;
		pFuncTbl->fpGPIDrawPixelmap	 = (short (__cdecl *)(void *,struct _GRFHeader *,unsigned char *,short,short,short,short,short,short))GPIDrawPixelmap;
		pFuncTbl->fpGPIPlotPixelAlpha= (void (__cdecl *)(void *,void *,short,short,GColor,short,unsigned char))GPIPlotPixelAlpha;
		pFuncTbl->fpGPISetPalette	 = (void (__cdecl *)(void *,short,short,GColor *))GPISetPalette;
		pFuncTbl->fpGPIGetPalette	 = (void (__cdecl *)(void *,short,short,GColor *))GPIGetPalette;
		pFuncTbl->fpGPISetLayerParam = (short (__cdecl *)(void *,void *,struct _GLayer *))GPISetLayerParam;
		pFuncTbl->fpGPIGetLayerParam = (short (__cdecl *)(void *,void *,struct _GLayer *))GPIGetLayerParam;
	}

	// エラー処理
	if(!fResult) {
		for(i = 0; i < LAYER_NUM; i++) {
			if(s_pLayerBuffer[i] != NULL) {
				delete s_pLayerBuffer[i];
			}
		}
	}

	return fResult;
}


static void ToLogical( unsigned long *ulPos )
{
	unsigned long ulX,ulY;

	// 物理座標から論理座標に変換
	ulX = (unsigned long)(*ulPos & 0x0000FFFF);
	ulY = (unsigned long)((*ulPos & 0xFFFF0000)>>16);

	ulX = (ulX + s_nWindowOrginX) * 100 / s_nScale; 
	ulY = (ulY + s_nWindowOrginY) * 100 / s_nScale;

	*ulPos = ((ulY<<16) & 0xFFFF0000) | (ulX & 0x0000FFFF);
}

static void ToLogicalRect( RECT *rBounds )
{
	// 物理座標から論理座標に変換
	rBounds->left = ( rBounds->left + s_nWindowOrginX )* 100 / s_nScale; 
	rBounds->right = ( rBounds->right + s_nWindowOrginX ) * 100 / s_nScale;
	rBounds->top = ( rBounds->top + s_nWindowOrginY ) * 100 / s_nScale; 
	rBounds->bottom = ( rBounds->bottom + s_nWindowOrginY ) * 100 / s_nScale;
}

/*
 *	<summary>		:	アドレス計算処理
 *
 *	<parameter>		:	void* pFBuf;	:フレームバッファ先頭アドレス
 *						short x;		:横位置
 *						short y;		:縦位置
 *
 *	<return>		:	指定座標のアドレス
 *
 *	<description>	:	16BPP環境の座標→アドレス変換を行う関数
 */
static unsigned char* GetPixelAdd( void* pFBuf, short x, short y ){
	int xlen = SIZEX*((s_prgbPattern->nBitCount + 7) / 8);
	xlen = (xlen+3)/4*4;
	return ((unsigned char *)pFBuf) + (y * xlen + (x * ((s_prgbPattern->nBitCount + 7) / 8)));
}

/*
 *	<summary>		:	メモリDC→スクリーンDC転送処理
 *
 *	<parameter>		:	short nX;		: 横位置
 *						short nY;		: 縦位置
 *						short nWidth;	: 幅
 *						short nHeight;	: 高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	メモリDC上に描画したデータをスクリーンDCへBitBlt
 *						を用いて転送する。
 */
#define GROW_SIZE 10
static void ToScreen( short nX, short nY, short nWidth, short nHeight )
{
	//int iStretchMode;

	if( s_bSecondaryDraw == true ){
		//	メモリデバイスコンテキストから表示デバイスへビットマップ転送

		//拡大/縮小時に色が変化するため下記オプション設定は無効とする
		//iStretchMode = SetStretchBltMode( s_hDC, HALFTONE );


		BitBlt(
			s_hDC,			//	転送先デバイスコンテキスト
/* [G3 RD-121] 2007/7/11 >> */
//			nX,				//	転送先左上X
//			nY,//	転送先左上Y
//			nWidth ,			//	転送ピクセルX
//			nHeight,		//	転送ピクセルY
			nX-(GROW_SIZE/2),				//	転送先左上X
			nY-(GROW_SIZE/2),//	転送先左上Y
			nWidth+GROW_SIZE,			//	転送ピクセルX
			nHeight+GROW_SIZE,		//	転送ピクセルY
/* [G3 RD-121] 2007/7/11 << */
			s_hMemDC,
/* [G3 RD-121] 2007/7/11 >> */
//			nX,				//	転送元左上X
//			nY,		//	転送元左上Y
			nX-(GROW_SIZE/2),				//	転送元左上X
			nY-(GROW_SIZE/2),		//	転送元左上Y
/* [G3 RD-121] 2007/7/11 << */
			SRCCOPY
		);

		//SetStretchBltMode( s_hDC, iStretchMode );

	}
}



/*
 *	<summary>		:	ウェイト処理
 *
 *	<parameter>		:	long msec;	:待ち時間
 *
 *	<return>		:	なし
 *
 *	<description>	:	指定ms時間、ウェイト処理を行う。
 */
static void WaitProc( long msec )
{
	MSG Message;
	Sleep( msec );
	while(PeekMessage(&Message, NULL, 0, 0, PM_REMOVE))
	{
		if(Message.message == WM_QUIT){
			break;
		}
		TranslateMessage (&Message);
		DispatchMessage (&Message);
	}
}

/*
 *	<summary>		:	ビットマップ解放処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	メモリ確保しているビットマップデータを
 *						解放する。
 */
static void finiObjects( void )
{
	if( s_pbm ){
		delete [] s_pbm;
		s_pbm = NULL;
	}

} 

static void SetScrollBarPosition( HWND hWnd, int nHPos, int nVPos, int nHPage, int nVPage )
{
	// 左上を原点としてスクロールバーの設定を行う
	SCROLLINFO si = {0};

	if( s_bShowHScroll ){
		nHPos = min( s_nViewWidth - nHPage, nHPos );
		s_nWindowOrginX = nHPos;
		si.cbSize = sizeof(SCROLLINFO);
		si.fMask = SIF_ALL;
		si.nMin = 0;
		si.nMax = s_nViewWidth - 1;
		si.nPage = nHPage;
		si.nPos = nHPos; 
		SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);

	}

	if( s_bShowVScroll ){
		nVPos = min( s_nViewHeight - nVPage, nVPos );
		s_nWindowOrginY = nVPos;
		si.cbSize = sizeof(SCROLLINFO);
		si.fMask = SIF_ALL;
		si.nMin = 0;
		si.nMax = s_nViewHeight - 1;
		si.nPage = nVPage;
		si.nPos = nVPos; 
		SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
	}

	SetViewportOrgEx( s_hDC, -s_nWindowOrginX, -s_nWindowOrginY, NULL );
	InvalidateRect( hWnd, NULL, FALSE );
}

static void UpdateScrollPos( HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam )
{
	RECT rClient;
	int nScrollCode = (int) LOWORD(wParam);  // scroll bar value 
	int nPos = (short int) HIWORD(wParam);   // scroll box position 
	HWND hWndScrollBar = (HWND) lParam;       // handle to scroll bar 
	SCROLLINFO si = {0};

	GetClientRect( hWnd, &rClient );

	si.cbSize = sizeof(SCROLLINFO);
	si.fMask = SIF_ALL;
	if( WM_HSCROLL == message ){
		GetScrollInfo(hWnd, SB_HORZ, &si );
		switch( nScrollCode ){
			case SB_LINELEFT:
				if( si.nPos - 1 >= 0 )
					si.nPos--;
				break;
			case SB_LINERIGHT:
				if( si.nPos + 1 <= s_nViewWidth - rClient.right )
					si.nPos++;
				break;
			case SB_PAGELEFT:
				if( si.nPos - rClient.right >= 0  )
					si.nPos -= rClient.right;
				else
					si.nPos = 0;
				break;
			case SB_PAGERIGHT:
				if( si.nPos + rClient.right <= s_nViewWidth - rClient.right  )
					si.nPos += rClient.right;
				else
					si.nPos = s_nViewWidth - rClient.right;
				break;
			case SB_THUMBTRACK:
				si.nPos = nPos;
				break;
		}
		s_nWindowOrginX = si.nPos;
		SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);
	}
	if( WM_VSCROLL == message ){
		GetScrollInfo(hWnd, SB_VERT, &si );
		switch( nScrollCode ){
			case SB_LINELEFT:
				if( si.nPos > 0 )
					si.nPos--;
				break;
			case SB_LINERIGHT:
				if( si.nPos < s_nViewHeight - rClient.bottom )
					si.nPos++;
				break;
			case SB_PAGELEFT:
				if( si.nPos - rClient.bottom >= 0  )
					si.nPos -= rClient.bottom;
				else
					si.nPos = 0;
				break;
			case SB_PAGERIGHT:
				if( si.nPos + rClient.bottom <= s_nViewHeight - rClient.bottom  )
					si.nPos += rClient.bottom;
				else
					si.nPos = s_nViewHeight - rClient.bottom;
				break;
			case SB_THUMBTRACK:
				si.nPos = nPos;
				break;
		}
		s_nWindowOrginY = si.nPos;
		SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
	}

	SetViewportOrgEx( s_hDC, -s_nWindowOrginX, -s_nWindowOrginY, NULL );
	InvalidateRect( hWnd, NULL, FALSE );
}

/*
 *	<summary>		:	ウィンドウプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	ウィンドウプロシージャ
 *						イベントハンドラの代替
 */
static long FAR PASCAL WindowProc( HWND hWnd, UINT message, 
                            WPARAM wParam, LPARAM lParam )
{
	static BOOL bMultiByte = FALSE;
	static unsigned short usMultiByteChar;
	bool bFlag;
	PAINTSTRUCT ps;
	HDC hdc;
	static unsigned int uiMsgShellFileOpened = 0;	/* ShellFileOpenedメッセージID */

    switch( message )
    {
    case WM_ACTIVATEAPP:
        break;
    case WM_PALETTECHANGED:
        if ((HWND)wParam == hWnd)
            break;
    case WM_CREATE:
		SetTimer( hWnd, 1, 10, NULL );
		/* ShellFileOpenedメッセージID取得 */
		uiMsgShellFileOpened = ::RegisterWindowMessage( TEXT("ShellFileOpened") );
        break;

    case WM_GETMINMAXINFO:
        ((MINMAXINFO*)lParam)->ptMinTrackSize.x = SIZEX;
        ((MINMAXINFO*)lParam)->ptMinTrackSize.y = SIZEY;
        return 0;

    case WM_KEYDOWN:
        switch( wParam )
        {
        case VK_ESCAPE:
        case VK_F12:
            PostMessage(hWnd, WM_CLOSE, 0, 0);
            break;
		default:
#ifdef __GPI_USE_EVENT__
			// キーイベントの発行処理
			GESetEvent( GECreateEventMessage( GM_KEYPRESS, NULL, wParam, 0 ), FALSE );
#endif//__GPI_USE_EVENT__
			break;
        }
        break;

    case WM_KEYUP:
        switch( wParam )
        {
        case VK_ESCAPE:
        case VK_F12:
            break;
		default:
#ifdef __GPI_USE_EVENT__
			// キーイベントの発行処理
			GESetEvent( GECreateEventMessage( GM_KEYRELEASE, NULL, wParam, 0 ), FALSE );
#endif//__GPI_USE_EVENT__
			break;
        }
        break;

#ifdef __GPI_USE_EVENT__
	case WM_CHAR:
		/* システムキーの場合は送らない */
		if( bMultiByte == FALSE ){
			//[ILCD][FPP-035] liulili 2008/03/27>>
			if( wParam < 0x20 || wParam == 0x7f ){
			//[ILCD][FPP-035] liulili 2008/03/27<<
				break;
			}
			if(((0x80<=wParam) && (wParam<=0x9f)) || ((0xe0<=wParam) && (wParam<=0xfc))){
				bMultiByte = TRUE;
				usMultiByteChar = (wParam & 0x00FF);
				break;
			}
		}else if( bMultiByte == TRUE ){
			bMultiByte = FALSE;
			wParam = usMultiByteChar | ((wParam << 8) & 0xFF00);
		}
		// 文字入力イベントの発行処理
		GESetEvent( GECreateEventMessage( GM_CHAR, NULL, wParam, lParam ), FALSE );
		break;
#endif//__GPI_USE_EVENT__
    case WM_DESTROY:
        finiObjects();
#ifdef __GPI_USE_EVENT__
		GESetEvent( GECreateEventMessage( GM_QUIT, NULL, 0, 0 ), FALSE );
#endif//__GPI_USE_EVENT__
        PostQuitMessage( 0 );
        break;
	case WM_CLOSE:
		s_bFinSys = true;
        finiObjects();
		break;
//		return(0);	//ここで終わらせる
	case WM_LBUTTONDOWN:
#ifdef __GPI_USE_EVENT__
		ToLogical( (unsigned long*)&lParam );
		// 左マウスボタンプレスイベントの発行処理
		GESetEvent( GECreateEventMessage( GM_LBUTTONPRESS, NULL, 0, lParam ), FALSE );
#endif//__GPI_USE_EVENT__
		break;
	case WM_LBUTTONUP:
#ifdef __GPI_USE_EVENT__
		ToLogical( (unsigned long*)&lParam );
		// 左マウスボタンプレスリリースの発行処理
		GESetEvent( GECreateEventMessage( GM_LBUTTONRELEASE, NULL, 0, lParam ), FALSE );
#endif//__GPI_USE_EVENT__
		break;
	case WM_RBUTTONDOWN:
#ifdef __GPI_USE_EVENT__
		ToLogical( (unsigned long*)&lParam );
		// 右マウスボタンプレスイベントの発行処理
		GESetEvent( GECreateEventMessage( GM_RBUTTONPRESS, NULL, 0, lParam ), FALSE );
#endif//__GPI_USE_EVENT__
		break;
	case WM_RBUTTONUP:
#ifdef __GPI_USE_EVENT__
		ToLogical( (unsigned long*)&lParam );
		// 右マウスボタンプレスリリースの発行処理
		GESetEvent( GECreateEventMessage( GM_RBUTTONRELEASE, NULL, 0, lParam ), FALSE );
#endif//__GPI_USE_EVENT__
		break;
	case WM_MOUSEMOVE:
#ifdef __GPI_USE_EVENT__
		ToLogical( (unsigned long*)&lParam );
		wParam = (wParam & (MK_LBUTTON | MK_RBUTTON) );	//右ボタンと左ボタンだけ有効にする。
		// マウス移動の発行処理
		GESetEvent( GECreateEventMessage( GM_MOUSEMOVE, NULL, wParam, lParam ), FALSE );
#endif//__GPI_USE_EVENT__
		break;
	case WM_TIMER:
#ifdef __GPI_USE_EVENT__
		if( GPIMIsTimerEnable() == TRUE ){
			// タイマ割込発生時のタイマイベント発行処理
			GECheckTimer();
		}
#endif//__GPI_USE_EVENT__
		break;
	case WM_PAINT:
		hdc = BeginPaint (hWnd, &ps);
		bFlag = s_bSecondaryDraw;
		s_bSecondaryDraw = true;
		ToLogicalRect( &ps.rcPaint );
		ToScreen( (short)ps.rcPaint.left, 	(short)ps.rcPaint.top, 
					(short)(ps.rcPaint.right - ps.rcPaint.left + 1), 
					(short)(ps.rcPaint.bottom - ps.rcPaint.top + 1));
		s_bSecondaryDraw = bFlag;
		EndPaint( hWnd, &ps );
		break;
	case WM_SIZE:
		{
			RECT rClient;

			GetClientRect( hWnd, &rClient );
			if( s_nViewWidth > rClient.right ){
				//	スクロールバーは表示にする
				ShowScrollBar( hWnd, SB_HORZ, TRUE);
				s_bShowHScroll = true;
			}else{
				//	スクロールバーは非表示にする
				ShowScrollBar( hWnd, SB_HORZ, FALSE);
				s_bShowHScroll = false;
			}

			GetClientRect( hWnd, &rClient );
			if( s_nViewHeight > rClient.bottom ){
				//	スクロールバーは表示にする
				ShowScrollBar( hWnd, SB_VERT, TRUE);
				s_bShowVScroll = true;
			}else{
				//	スクロールバーは非表示にする
				ShowScrollBar( hWnd, SB_VERT, FALSE);
				s_bShowVScroll = false;
			}

			GetClientRect( hWnd, &rClient );
			SetScrollBarPosition( hWnd, s_nWindowOrginX, s_nWindowOrginY, rClient.right, rClient.bottom );
		}
		break;
	case WM_HSCROLL:
		UpdateScrollPos( hWnd, message, wParam, lParam );
		break;
	case WM_VSCROLL:
		UpdateScrollPos( hWnd, message, wParam, lParam );
		break;
	default:
#ifdef __GPI_USE_EVENT__
		// [WM_USER以上のメッセージが送られてきた場合にユーザイベントとみなし ]
		// [メッセージ送信する             ]
		if( message >= WM_USER && uiMsgShellFileOpened != message ) {
			// [WM_USERはオフセットなので引く]
			message-=WM_USER;
			// [イベント発行]
			GESetEvent( GECreateEventMessage( message, NULL, wParam, lParam ), FALSE );
		}
#endif//__GPI_USE_EVENT__
		break;
    }

    return DefWindowProc(hWnd, message, wParam, lParam);

}

RGBPATTERN rgbPattern[]=
{
	{ _TEXT("RGB555"),16,{ 0x00007C00, 0x000003E0, 0x0000001F },{7,2,0},{0,0,3}},
	{ _TEXT("RBG555"),16,{ 0x00007C00, 0x0000001F, 0x000003E0 },{7,0,2},{0,3,0}},
	{ _TEXT("GRB555"),16,{ 0x000003E0, 0x00007C00, 0x0000001F },{2,7,0},{0,0,3}},
	{ _TEXT("GBR555"),16,{ 0x0000001F, 0x00007C00, 0x000003E0 },{0,7,2},{3,0,0}},
	{ _TEXT("BRG555"),16,{ 0x000003E0, 0x0000001F, 0x00007C00 },{2,0,7},{0,3,0}},
	{ _TEXT("BGR555"),16,{ 0x0000001F, 0x000003E0, 0x00007C00 },{0,2,7},{3,0,0}},
	//windows用　>>
	{ _TEXT("XRGB8888"),32,{ 0x00FF0000, 0x0000FF00, 0x000000FF },{16,8,0},{0,0,0}},
	{ _TEXT("XRBG8888"),32,{ 0x00FF0000, 0x000000FF, 0x0000FF00 },{16,8,0},{0,0,0}},
	{ _TEXT("XGRB8888"),32,{ 0x0000FF00, 0x00FF0000, 0x000000FF },{8,16,0},{0,0,0}},
	{ _TEXT("XGBR8888"),32,{ 0x000000FF, 0x00FF0000, 0x0000FF00 },{0,16,8},{0,0,0}},
	{ _TEXT("XBRG8888"),32,{ 0x0000FF00, 0x000000FF, 0x00FF0000 },{8,0,16},{0,0,0}},
	{ _TEXT("XBGR8888"),32,{ 0x000000FF, 0x0000FF00, 0x00FF0000 },{0,8,16},{0,0,0}},
	//windows用　<<

//	{ _TEXT("RGB888"),32,{ 0x00FF0000, 0x0000FF00, 0x000000FF },{16,8,0},{0,0,0}},
	{ _TEXT("RGB888"),24,{ 0x00FF0000, 0x0000FF00, 0x000000FF },{16,8,0},{0,0,0}},
	{ _TEXT("RBG888"),32,{ 0x00FF0000, 0x000000FF, 0x0000FF00 },{16,8,0},{0,0,0}},
	{ _TEXT("GRB888"),32,{ 0x0000FF00, 0x00FF0000, 0x000000FF },{8,16,0},{0,0,0}},
	{ _TEXT("GBR888"),32,{ 0x000000FF, 0x00FF0000, 0x0000FF00 },{0,16,8},{0,0,0}},
	{ _TEXT("BRG888"),32,{ 0x0000FF00, 0x000000FF, 0x00FF0000 },{8,0,16},{0,0,0}},
	{ _TEXT("BGR888"),32,{ 0x000000FF, 0x0000FF00, 0x00FF0000 },{0,8,16},{0,0,0}},

	{ _TEXT("RGB655"),16,{ 0x0000FC00, 0x000002E0, 0x0000001F },{8,2,0},{0,0,3}},
	{ _TEXT("RGB565"),16,{ 0x0000F800, 0x000007E0, 0x0000001F },{8,3,0},{0,0,3}},
	{ _TEXT("RGB556"),16,{ 0x0000F800, 0x000007C0, 0x0000003F },{8,3,0},{0,0,2}},

	{ _TEXT("RBG655"),16,{ 0x0000FC00, 0x0000001F, 0x000003E0 },{8,0,2},{0,3,0}},
	{ _TEXT("RBG565"),16,{ 0x0000F800, 0x0000001F, 0x000007E0 },{8,0,3},{0,3,0}},
	{ _TEXT("RBG556"),16,{ 0x0000F800, 0x0000003F, 0x000007C0 },{8,0,3},{0,2,0}},

	{ _TEXT("GRB655"),16,{ 0x000003E0, 0x0000FC00, 0x0000001F },{2,8,0},{0,0,3}},
	{ _TEXT("GRB565"),16,{ 0x000007E0, 0x0000F800, 0x0000001F },{3,8,0},{0,0,3}},
	{ _TEXT("GRB556"),16,{ 0x000007C0, 0x0000F800, 0x0000003F },{3,8,0},{0,0,2}},

	{ _TEXT("GBR655"),16,{ 0x0000001F, 0x0000FC00, 0x000003E0 },{0,8,2},{3,0,0}},
	{ _TEXT("GBR565"),16,{ 0x0000001F, 0x0000F800, 0x000007E0 },{0,8,3},{3,0,0}},
	{ _TEXT("GBR556"),16,{ 0x0000003F, 0x0000F800, 0x000007C0 },{0,8,3},{2,0,0}},

	{ _TEXT("BRG655"),16,{ 0x000003E0, 0x0000001F, 0x0000FC00 },{2,0,8},{0,3,0}},
	{ _TEXT("BRG565"),16,{ 0x000007E0, 0x0000001F, 0x0000F800 },{3,0,8},{0,3,0}},
	{ _TEXT("BRG556"),16,{ 0x000007C0, 0x0000003F, 0x0000F800 },{3,0,8},{0,2,0}},

	{ _TEXT("BGR655"),16,{ 0x0000001F, 0x000003E0, 0x0000FC00 },{0,2,8},{3,0,0}},
	{ _TEXT("BGR565"),16,{ 0x0000001F, 0x000007E0, 0x0000F800 },{0,3,8},{3,0,0}},
	{ _TEXT("BGR556"),16,{ 0x0000003F, 0x000007C0, 0x0000F800 },{0,3,8},{2,0,0}},
	{ _TEXT("YUV888"),24,{ 0x00FF0000, 0x0000FF00, 0x000000FF },{16,8,0},{0,0,0}},
};

/*
 *	<summary>		:	RGB文字列からシステムのRGB設定を検索
 *
 *	<parameter>		:	TCHAR *pszRGB;		: 検索キーとなる文字列
 *
 *	<return>		:	RGB設定へのポインタ
 *
 *	<description>	:	指定された文字列を検索キーとしてRGB設定を取得する
 *
 */
static RGBPATTERN *SearchRGBPattern( TCHAR *pszRGB )
{
	if( pszRGB == NULL ){
		return &rgbPattern[0];
	}
	for( int i = 0; i < sizeof(rgbPattern)/sizeof(RGBPATTERN); i++ ){
		if( _tcsicmp( pszRGB, rgbPattern[i].szRGB ) == 0 ){
			return &rgbPattern[i];
		}
	}
	return &rgbPattern[0];
}

static short CreateMemoryScreen( HWND hWnd )
{
    /////////////////////////////////////////////////////////////////
    //DIB作成
	s_hDC = GetDC( hWnd );

	// 表示倍率が100%以外か確認
	if( s_nScale != 100 ){
		// 表示倍率にあわせてスケール変更
		SetMapMode( s_hDC, MM_ISOTROPIC );
		SetWindowExtEx( s_hDC, 100, 100, NULL );
		SetViewportExtEx( s_hDC, s_nScale, s_nScale, NULL );
	}

	//	メモリデバイスコンテキストを作成する
	s_hMemDC = CreateCompatibleDC( s_hDC );

	//	ビットマップを作成する
	s_pbm = (BITMAPINFO*)new char[sizeof(BITMAPINFOHEADER)+sizeof(DWORD)*3];

	/*	BITMAP情報構造体にデータをセット		*/
	s_pbm->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);	//	構造体のサイズ
	s_pbm->bmiHeader.biWidth = SIZEX;		//	Xのピクセル数
	s_pbm->bmiHeader.biHeight = -SIZEY;		//	Yのピクセル数 縦反転
	s_pbm->bmiHeader.biPlanes = 1;	//	カラープレーン数
	//s_pbm->bmiHeader.biBitCount	= 16;//	1バイトのピクセル数
	s_pbm->bmiHeader.biBitCount	= s_prgbPattern->nBitCount;//	1バイトのピクセル数
	s_pbm->bmiHeader.biCompression = BI_BITFIELDS;//ビットフィールド
	//24bit対応にする 2004/2/18 >>
	if( s_prgbPattern->nBitCount == 24 ){
		s_pbm->bmiHeader.biCompression = BI_RGB;
	}
	//24bit対応にする 2004/2/18 <<
	//pbm->bmiHeader.biSizeImage = ( SIZEX * 16 / 8 ) * SIZEY;
	s_pbm->bmiHeader.biSizeImage = ( SIZEX * s_prgbPattern->nBitCount / 8 ) * SIZEY;
	s_pbm->bmiHeader.biXPelsPerMeter = 0;
	s_pbm->bmiHeader.biYPelsPerMeter = 0;
	s_pbm->bmiHeader.biClrUsed       = 0;
	s_pbm->bmiHeader.biClrImportant  = 0;

	//ビットフィールド指定
	// INIで指定されたRGBの設定を行う。
	s_dwBitFields[0] = s_prgbPattern->dwBitFields[0];
	s_dwBitFields[1] = s_prgbPattern->dwBitFields[1];
	s_dwBitFields[2] = s_prgbPattern->dwBitFields[2];
	memcpy( s_pbm->bmiColors, s_dwBitFields, sizeof(DWORD)*3 );

	s_hBitmap = CreateDIBSection(
		s_hDC,/* デバイス コンテキストのハンドル */
		s_pbm,/*ビットマップのサイズ､ 形式､ およびカラー データを含む構造体のアドレス */
		DIB_RGB_COLORS,/* カラー データの種類 (RGB値またはパレットのインデックス) を示す値 */
		(void**)&s_pFrameBuffer,/* ビットマップのビット値へのポインタを受け取る変数へのポインタ */
		NULL,/* ファイル マッピング オブジェクトのハンドル (省略可能) */
		0);/* ファイル マッピング オブジェクト内のビットマップのビット値へのオフセット */
	//	ビットマップを選択する
	SelectObject(s_hMemDC, s_hBitmap);

	/* キャプチャ用ビットマップの登録 */
	GPIMSetScreenBitmap( 0, s_hBitmap );

	return TRUE;
}

static void LoadConfig()
{
	TCHAR szPath[_MAX_PATH],szDrive[_MAX_DRIVE],szDir[_MAX_DIR],szFName[_MAX_FNAME],szExt[_MAX_EXT];

	// Config.iniのフルパスを生成
	GetModuleFileName( NULL, szPath, _MAX_PATH );
	_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
	_tmakepath( szPath, szDrive, szDir, _TEXT("config"), _TEXT(".ini") );
    
	//config.ini読出
	// スクリーンサイズ
	s_nWidth = GetPrivateProfileInt( SECTION_SCREEN, KEY_WIDTH, DEFAULT_WIDTH, szPath );
	if((s_nWidth <= 0) || (s_nWidth > 2560)) {
		s_nWidth = DEFAULT_WIDTH;
	}
	s_nHeight = GetPrivateProfileInt( SECTION_SCREEN, KEY_HEIGHT, DEFAULT_HEIGHT, szPath );
	if((s_nHeight <= 0) || (s_nHeight > 1920)) {
		s_nHeight = DEFAULT_HEIGHT;
	}
	
	// 表示倍率
	s_nScale = GetPrivateProfileInt( SECTION_SCREEN, KEY_SCALE, DEFAULT_SCALE, szPath );
	if((s_nScale <= 0) || (s_nScale > 1600)) {
		s_nScale = DEFAULT_SCALE;
	}

	// タイトルバー
	s_nTitleBar = GetPrivateProfileInt( SECTION_WINDOW, KEY_TITLEBAR, DEFAULT_TITLEBAR, szPath );
	GetPrivateProfileString( SECTION_WINDOW, KEY_TITLE, DEFAULT_TITLE, s_szTitle, MAX_TITLE_LENGTH, szPath );

	// 色環境
	GetPrivateProfileString( SECTION_COLOR, KEY_RGBCOLOR, DEFAULT_RGBCOLOR, s_szRGB, 16, szPath );
	// パレットの判定方法を変更 >>
	//s_fUsePalette = GetPrivateProfileInt( SECTION_COLOR, KEY_PALETTEUSE, DEFAULT_PALETTEUSE, szPath );
	// パレットの判定方法を変更 <<

	// エンディアン
	s_fBigEndian = GetPrivateProfileInt( SECTION_ENDIAN, KEY_BIGENDIAN, DEFAULT_BIGENDIAN, szPath )? TRUE: FALSE;
#ifndef	_WINDLL
	if(s_fBigEndian) {
		gdfEndianBig = TRUE;
	}
#endif//_WINDLL

	// スクリーンサイズ指定
	SIZEX = s_nWidth;
	SIZEY = s_nHeight;

	// 表示倍率補正
	s_nScale = ( s_nScale < SCALE_MIN ) ? SCALE_MIN: s_nScale;
	s_nScale = ( s_nScale > SCALE_MAX ) ? SCALE_MAX: s_nScale;

	// 表示倍率にあわせて表示領域サイズ変更
	s_nViewWidth = s_nWidth * s_nScale/100;
	s_nViewHeight = s_nHeight * s_nScale/100;

	// 表示領域サイズにあわせてウィンドウサイズ変更
	s_nWidth = s_nViewWidth;
	s_nHeight = s_nViewHeight;

	s_prgbPattern = SearchRGBPattern( s_szRGB );
	s_prgbPatternPal = SearchRGBPattern( TEXT("RGB888") );
}

/*
 *	<summary>		:	ウィンドウ生成処理
 *
 *	<parameter>		:	HINSTANCE hInstance;	: インスタンスハンドル
 *						int nCmdShow;			: 表示コマンド
 *
 *	<return>		:	FALSE	: 初期化失敗
 *						TRUE	: 初期化成功
 *
 *	<description>	:	ウィンドウの生成とメモリDCの生成を行う。
 */
static BOOL doInit( HINSTANCE hInstance, int nCmdShow )
{
    WNDCLASS            wc;
	DWORD dwStyle = 0;
	HWND hMainFrame = NULL;

	/* GPIメニュー機能の初期化 */
	GPIMInitMenuFunction( hInstance );

    /*
     * set up and register window class
     */
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon( hInstance, IDI_APPLICATION );
    wc.hCursor = LoadCursor( NULL, IDC_ARROW );
    wc.hbrBackground = CreateSolidBrush( 0x00000000 );
    wc.lpszMenuName = NULL;
    wc.lpszClassName = NAME;
    RegisterClass( &wc );

	LoadConfig();
	

	// タイトルバーの有無設定
	if( s_nTitleBar ){
		// タイトルバーがある場合
		// ウィンドウスタイルをWS_OVERLAPPEDWINDOWに設定。あわせてスクロールバーも追加。
		dwStyle = WS_OVERLAPPEDWINDOW;
		// 幅と高さの補正
		s_nWidth += GetSystemMetrics( SM_CXSIZEFRAME )*2;
		s_nHeight += GetSystemMetrics( SM_CYSIZEFRAME )*2 + GetSystemMetrics( SM_CYCAPTION );
	}else{
		// タイトルバーがない場合
		// ウィンドウスタイルをWS_POPUPに設定。あわせてスクロールバーも追加。
		dwStyle = WS_POPUP;
	}

	// ウィンドウサイズが画面サイズからはみ出すか確認
	if( s_nWidth > GetSystemMetrics( SM_CXSCREEN ) ){
		// 幅がはみ出す場合画面の幅に設定
		s_nWidth = GetSystemMetrics( SM_CXSCREEN );
	}
	if( s_nHeight > GetSystemMetrics( SM_CYSCREEN ) ){
		// 高さがはみ出す場合画面の高さに設定
		s_nHeight = GetSystemMetrics( SM_CYSCREEN );
	}

	hMainFrame = GPIMCreateMainFrame( s_szTitle, s_nWidth, s_nHeight, dwStyle );

    /*
     * create a window
     */
    s_hWnd = CreateWindowEx(
        0,
        NAME,
        s_szTitle,
        (( hMainFrame == NULL ) ? dwStyle : WS_CHILD)  | WS_HSCROLL |  WS_VSCROLL,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
		s_nWidth,
		s_nHeight,
        hMainFrame,
        NULL,
        hInstance,
        NULL );

    if( !s_hWnd )
    {
        return false;
    }


	//	一旦スクロールバーは非表示にする
	ShowScrollBar( s_hWnd, SB_BOTH, FALSE);
	LoadGpimenuInfo();

	if( hMainFrame ){
		GPIMSetChildWindow( s_hWnd );
	    ShowWindow( hMainFrame, nCmdShow );
		UpdateWindow( hMainFrame );
	}

    ShowWindow( s_hWnd, nCmdShow );
    UpdateWindow( s_hWnd );
	s_hViewWnd = s_hWnd;    //hanbo
	CreateMemoryScreen( s_hWnd );
    return true;
} /* doInit */

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
GColor GPIGetColorValue(GColor gcColor, GColor gcMask, char cShift, GColor gcMLB, GColor gcFill) 
{
	if(cShift >= 0) {
		gcColor = (gcColor & gcMask) >> ( cShift);
	} else {
		gcColor = (gcColor & gcMask) << (-cShift);
	}

	if(gcColor & gcMLB) {
		gcColor	|= gcFill;
	}

	return gcColor;
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
GColor GPISetColorValue(GColor gcColor, GColor gcMask, char cShift)
{
	if(cShift >= 0) {
		gcColor = (gcColor << ( cShift)) & gcMask;
	} else {
		gcColor = (gcColor >> (-cShift)) & gcMask;
	}

	return gcColor;
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
static char GPIGetShift( GColor gcColorMask )
{
	unsigned char	ucShift;
	GColor			gcCheckBit;
	
	for(ucShift = sizeof(GColor) * 8, gcCheckBit = 0x80000000; ucShift > 0; ucShift--, gcCheckBit >>= 1) {
		if(gcColorMask & gcCheckBit) {
			return ucShift - 8;
		}
	}

	return 0;
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
void GPIMakeColorParam( GColor gcMask, char *pShift, GColor *pMLB, GColor *pFill )
{
	int		i;
	GColor	gcBit;
	
	*pMLB = gcMask;
	*pShift = GPIGetShift(gcMask);
	if( *pShift >= 0 ) {
		*pMLB >>= ( *pShift);
	} else {
		*pMLB <<= (-*pShift);
	}

	gcBit = 0x00000001;
	*pFill = 0;
	for(i = 0; i < 8; i++) {
		if(*pMLB & gcBit) {
			break;
		}
		*pFill |= gcBit;
		gcBit <<= 1;
	}
	*pMLB = gcBit;
}


/*
 *	<summary>		:	現在のパレット情報を取得する
 *
 *	<parameter>		:	GColor *pgcPalette		- パレットテーブルへのポインタ
 *
 *	<return>		:	0:パレット未使用
 *						1:パレット使用
 *
 *	<description>	:	GPIBitBlt.cからのみコールされる
 *
 */
int	GPILocalGetPaletteInfo(GVram *pgVram, GColor **pgcPalette)
{
	// 
	if((0 > pgVram->nType) || (pgVram->nType >= LAYER_NUM)) {
		return 0;
	}

	// パレット使用ならば戻り値を用意する
	// パレットの判定方法を変更 >>
	//if(s_fUsePalette) {
	if(s_guData[pgVram->nType].glLayerParam.ulStatus & GLAYER_USE_PALETTE) {								// パレット使用ならばCLUTを参照
		*pgcPalette = s_gcSystemPalette[pgVram->nType];
	}
	// パレットの判定方法を変更 <<

	return s_fUsePalette;
}

// 2007.04.23 Y.Nakano >>
/*
 *	<summary>		:	YUVカラーをRGB変換する
 *
 *	<parameter>		:	(i/o)GColor *pgcColor		- 色変換を行うカラー
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 */
void GPIYUV2RGB(GColor *pgcColor)
{
	unsigned long	Y, U, V;
	short	R, G, B;

	// YUVをRGB変換
	Y =  (*pgcColor & 0x00FF0000) >> 16;
	U =  (*pgcColor & 0x0000FF00) >> 8;
	V =  (*pgcColor & 0x000000FF);

	R = (short)(Y + ((long)(1402*(V-128)) /1000 ));
	G = (short)(Y - ((long)( 344*(U-128)) /1000 ) - ((long)(714*(V-128)) /1000 ));
	B = (short)(Y + ((long)(1772*(U-128)) /1000 ));

	if(R < 0)	R = 0;
	if(G < 0)	G = 0;
	if(B < 0)	B = 0;
	if(255 < R)	R = 255;
	if(255 < G)	G = 255;
	if(255 < B)	B = 255;

	*pgcColor = R<<16 | G<<8 | B;
}

/*
 *	<summary>		:	RGBカラーをYUV変換する
 *
 *	<parameter>		:	(i/o)GColor *pgcColor		- 色変換を行うカラー
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 */
void GPIRGB2YUV(GColor *pgcColor)
{
	unsigned long	R, G, B;
	unsigned long	Y, U, V;

	R = (*pgcColor & 0x00FF0000) >> 16;
	G = (*pgcColor & 0x0000FF00) >> 8;
	B = *pgcColor & 0x000000FF;

	Y =  299*R/1000 + 587*G/1000 + 114*B/1000;
	U = -169*R/1000 - 331*G/1000 + 500*B/1000 + 128;
	V =  500*R/1000 - 419*G/1000 - 81*B/1000 + 128;

	*pgcColor = R<<16 | G<<8 | B;
}

/*
 *	<summary>		:	指定領域のYUVカラーをRGBカラーに変換する
 *
 *	<parameter>		:	(i)short nX		- X座標
 *						(i)short nY		- X座標
 *						(i)short nWidth	- X座標
 *						(i)short nHeight- X座標
 *
 *	<return>		:	なし
 *
 *	<description>	:	s_pFrameBufferの領域のYUVカラーをRGBカラーに
 *						変換して上書きする。
 *
 */
void YUV2RGB_ConvArea( short nX, short nY, short nWidth, short nHeight )
{
	int		y, x;
	int		nBiPP, nByPP, nByPL;
	unsigned char * pAddr = s_pFrameBuffer;
	GColor	gcColor;

	nBiPP = s_prgbPattern->nBitCount;						//
	nByPP = (s_prgbPattern->nBitCount + 7) / 8;				//
	nByPL = nByPP * SIZEX;									//

	for( y=0; y<nHeight; y++ ){
		// アドレスを計算
		pAddr = &((unsigned char *)s_pFrameBuffer)[((nY+y) * nByPL) + (nX * nByPP)];
		for( x= 0; x<nWidth; x++ ){
			// 色を取得
			GET_FB_TO_COLOR(pAddr, nBiPP, gcColor);
			// YUV→RGB変換(YUV888で描画されているとする)
			GPIYUV2RGB(&gcColor);
			// 色を設定
			SET_COLOR_TO_FB(pAddr, nBiPP, gcColor);
			// ポインタ移動
			pAddr += nByPP;
		}
	}


}
/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 */
void SetScale( int nScale )
{
	RECT rClient;

	s_nScale = nScale;
	SetMapMode( s_hDC, MM_ISOTROPIC );
	SetWindowExtEx( s_hDC, 100, 100, NULL );
	SetViewportExtEx( s_hDC, s_nScale, s_nScale, NULL );

	s_nViewWidth = SIZEX * s_nScale/100;
	s_nViewHeight = SIZEY * s_nScale/100;
	GetClientRect( s_hWnd, &rClient );
	if( s_nViewWidth > rClient.right ){
		
		//	スクロールバーは表示にする
		ShowScrollBar( s_hWnd, SB_HORZ, TRUE );
		s_bShowHScroll = true;
	}else{

		//	スクロールバーは非表示にする
		ShowScrollBar( s_hWnd, SB_HORZ, FALSE);
		s_bShowHScroll = false;
	}
	
	GetClientRect( s_hWnd, &rClient );
	if( s_nViewHeight > rClient.bottom ){
		//	スクロールバーは表示にする
		ShowScrollBar( s_hWnd, SB_VERT, TRUE);
		s_bShowVScroll = true;
	}else{
		//	スクロールバーは非表示にする
		ShowScrollBar( s_hWnd, SB_VERT, FALSE);
		s_bShowVScroll = false;
	}
	GetClientRect( s_hWnd, &rClient );
	SetScrollBarPosition( s_hWnd, s_nWindowOrginX, s_nWindowOrginY, rClient.right, rClient.bottom );

	InvalidateRect( s_hViewWnd, NULL,true );	
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
static BOOL LoadGpimenuInfo( void )
{
	TCHAR szPath[_MAX_PATH];
	TCHAR szDrive[_MAX_DRIVE];
	TCHAR szDir[_MAX_DIR];
	TCHAR szFName[_MAX_FNAME];
	TCHAR szExt[_MAX_EXT];
	TCHAR szFileDirectory[_MAX_PATH];
	
	//変数初期化
	memset( szPath, 0, _MAX_PATH );
	memset( szDrive, 0, _MAX_DRIVE );
	memset( szDir, 0, _MAX_DIR );
	memset( szFName, 0, _MAX_FNAME );
	memset( szExt, 0, _MAX_EXT );
	memset( szFileDirectory, 0, _MAX_PATH );
	
	// GPIMenu.iniのフルパスを生成
	GetModuleFileName( NULL, szPath, _MAX_PATH );
	_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
	_tcscat( szFileDirectory, szPath );
	_tcscat( szFileDirectory, szDrive );
	_tcscat( szFileDirectory, szDir );
	_tmakepath( szPath, szDrive, szDir, _TEXT("GPIMenu"), _TEXT(".ini") );
	
	//GPIMenu.ini読出
	GetPrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, DEFAULT_FILEPREFIX, s_szFilePrefix, 200, szPath);
	s_nFileNumber = GetPrivateProfileInt( SECTION_CAPTURE, KEY_FILENUMBER, DEFAULT_FILENUMBER, szPath );
	GetPrivateProfileString( SECTION_CAPTURE, KEY_SAVEFOLDER, TEXT(""), s_szSaveFolder, MAX_PATH, szPath );
	s_iZoom = GetPrivateProfileInt( SECTION_ZOOM, KEY_ZOOM, DEFAULT_ZOOM, szPath );
	s_nChange = GetPrivateProfileInt( SECTION_ZOOM, KEY_CHANGE_VALUE, DEFAULT_CHANGE_VALUE, szPath );
	
	if( s_iZoom == -1 ){
		TCHAR szPath[_MAX_PATH];
		TCHAR szDrive[_MAX_DRIVE];
		TCHAR szDir[_MAX_DIR];
		TCHAR szFName[_MAX_FNAME];
		TCHAR szExt[_MAX_EXT];
		int nWidth;
		int nHeight;
		RECT rClient;
		unsigned int uiWidthScale = 0;
		unsigned int uiHeightScale = 0;
		
		memset( szPath, 0, _MAX_PATH );
		memset( szDrive, 0, _MAX_DRIVE );
		memset( szDir, 0, _MAX_DIR );
		memset( szFName, 0, _MAX_FNAME );
		memset( szExt, 0, _MAX_EXT );
		
		// Config.iniのフルパスを生成
		GetModuleFileName( NULL, szPath, _MAX_PATH );
		_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
		_tmakepath( szPath, szDrive, szDir, _TEXT("config"), _TEXT(".ini") );
		
		//config.ini読出
		// スクリーンサイズ
		nWidth = GetPrivateProfileInt( SECTION_SCREEN, KEY_WIDTH, DEFAULT_WIDTH, szPath );
		if((nWidth <= 0) || (nWidth > 2560)) {
			nWidth = DEFAULT_WIDTH;
		}
		nHeight = GetPrivateProfileInt( SECTION_SCREEN, KEY_HEIGHT, DEFAULT_HEIGHT, szPath );
		if((nHeight <= 0) || (nHeight > 1920)) {
			nHeight = DEFAULT_HEIGHT;
		}	
		
		GetClientRect( s_hWnd, &rClient );
		uiWidthScale = ( (rClient.right-rClient.left)*100 ) / nWidth;
		uiHeightScale = ( (rClient.bottom-rClient.top)*100 ) / nHeight;
		if( uiWidthScale > uiHeightScale ){
			ngZoom = uiHeightScale;
		}else{
			ngZoom = uiWidthScale;
		}

		SetScale( ngZoom );
		return TRUE;
	}else if( s_iZoom == -2 ){
		ngZoom = GetPrivateProfileInt( SECTION_ZOOM, KEY_SPECIFY_ZOOM, DEFAULT_ZOOM, szPath );
		SetScale( ngZoom );
	}else if( (s_iZoom >= 25) && (s_iZoom <= 800) ){
		ngZoom = s_iZoom;
		SetScale( ngZoom );		
	}else{
		s_iZoom = 100;
		ngZoom = s_iZoom;
		SetScale( ngZoom );
	}
	
	if( (s_nChange < 5) || (s_nChange > 100) ){
		s_nChange = 5;
	}
	ngChangeZoom = s_nChange;

	return true;
}

static void WriteGpimenuInfo( void )
{
	TCHAR szPath[_MAX_PATH];
	TCHAR szDrive[_MAX_DRIVE];
	TCHAR szDir[_MAX_DIR];
	TCHAR szFName[_MAX_FNAME];
	TCHAR szExt[_MAX_EXT];
	TCHAR szFileDirectory[_MAX_PATH];
	TCHAR szTemp[4];
	
	//変数初期化
	memset( szPath, 0, _MAX_PATH );
	memset( szDrive, 0, _MAX_DRIVE );
	memset( szDir, 0, _MAX_DIR );
	memset( szFName, 0, _MAX_FNAME );
	memset( szExt, 0, _MAX_EXT );
	memset( szFileDirectory, 0, _MAX_PATH );
	memset( szTemp, 0, 4 );
	
	// GPIMenu.iniのフルパスを生成
	GetModuleFileName( NULL, szPath, _MAX_PATH );
	_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
	_tcscat( szFileDirectory, szPath );
	_tcscat( szFileDirectory, szDrive );
	_tcscat( szFileDirectory, szDir );
	_tmakepath( szPath, szDrive, szDir, _TEXT("GPIMenu"), _TEXT(".ini") );

	// write information to GPIMenu.ini
	_itot( ngZoom, szTemp, 10 );
	WritePrivateProfileString( SECTION_ZOOM, KEY_ZOOM, szTemp, szPath );
	_itot( ngChangeZoom, szTemp, 10 );
	WritePrivateProfileString( SECTION_ZOOM, KEY_CHANGE_VALUE, szTemp, szPath );
}

BOOL CALLBACK EnumWindowsForCloseVPanel( HWND hwnd, LPARAM lParam )
{
	TCHAR szVpanel[MAX_PATH];
	TCHAR szWindowText[256];

	memset( szVpanel, 0, MAX_PATH );
	memset( szWindowText, 0, sizeof(szWindowText));
	
	_tcscpy( szVpanel, TEXT("VPanel ClassName") );
	int i=::GetClassName( hwnd, szWindowText, 100 );
		
	if( _tcsncmp(szVpanel, szWindowText, _tcslen(szVpanel)) == 0 ){
		::SendMessage( hwnd, WM_CLOSE, 0, 0 );
		return FALSE;
	}	
	return TRUE;
}

#ifdef	__cplusplus
};
#endif//__cplusplus
