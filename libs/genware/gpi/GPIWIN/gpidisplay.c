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
 * @(h)     ver 1.62  ( '05.12.01   原          )
 *				- 複数画面出力対応のコードを追加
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

//-----------------------------------------------
// GPIの関数は全てC言語で作成する
#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

#include "gpidefine.h"
#include "gpiex.h"

//-----------------------------------------------
// コンフィグレーション(to "Config.ini")
extern int		s_nNumScreen;					// 対応スクリーン数
extern TCHAR	s_szScreenName	[][MAX_TITLE_LENGTH + 1]; 
												// スクリーン名
extern int		s_fUsePalette	[];				// パレット使用の有無
												//	FALSE:ダイレクトカラー
												//	TRUE :パレット
extern TCHAR	s_szRGB			[][16 + 1];		//
extern RGBPATTERN *
				s_prgbPattern[];				//
extern BOOL		s_fBigEndian;					// エンディアン

//-----------------------------------------------
// Windows用変数(see "gpiwindows.c")
extern HWND		s_hFrameWnd;					// MDIフレームウィンドウハンドル
extern	HWND	s_hChildWnd[];					// チャイルドウィンドウハンドル
extern BOOL		s_bSecondaryDraw[];				//
extern unsigned char *	s_pFrameBuffer[];		// ビットマッププレーン


//-----------------------------------------------
// 画面属性
extern int		SIZEX[];						// 描画領域のピクセル数(幅)
extern int		SIZEY[];						// 〃　　　　　　　　　(高さ)

//-----------------------------------------------
// 静的外部変数
static GPIUserData	s_tUserData	[MAX_NUM_SCREEN][NUM_LAYER];
static GVram		s_tVramInfo	[MAX_NUM_SCREEN][NUM_LAYER];
static GColor		s_gcSystemPalette
								[MAX_NUM_SCREEN][NUM_LAYER][NUM_PALETTE];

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

extern short	GPIFillRect(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, short nWidth, short nHeight, GColor gcColor, short nDrawingMode );
extern short	GPIPlotLine(HGDRAW hDraw, HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode );
extern void 	GPIMoveBlock( HGDRAW hDraw, HGVRAM hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode );

//-----------------------------------------------
// 内部関数定義
static BOOL	gpiCreateScreen(short nScreenNo);
static unsigned char * GetPixelAdd(void *pFBuf, short x, short y);		// 指定座標のメモリ取得


/*
 *	<summary>		:	スクリーン毎の初期処理
 *
 *	<parameter>		:	(i)short nScreenNo;		:スクリーンNo.(1～)
 *
 *	<return>		:	TRUE	:初期化成功
 *						FALSE	:初期化失敗
 *
 *	<description>	:	
 *
 */
static BOOL	gpiCreateScreen(short nScreenNo)
{
	BOOL	fResult = TRUE;			// 戻り値
	int		nLayerNo;				// レイヤNo.
	int		nBitPerPixel;			// ビット/ピクセル
	int		nBytePerPixel;			// バイト/ピクセル
	GUIFunctionTable *pFuncTbl;		// ファンクションテーブル
	int		nScreenIndex;			// テーブル用インデックス

	//
	nScreenIndex = (nScreenNo - 1);

	// 
	if(!s_fUsePalette[nScreenIndex]) {
		nBitPerPixel = s_prgbPattern[nScreenIndex]->nBitCount;
	} else {
		nBitPerPixel = 8;	// インデックスカラーの場合は8BPP(256色)固定
	}
	nBytePerPixel = nBitPerPixel / 8;

	// 外部変数の初期化
	for(nLayerNo = 0; nLayerNo < NUM_LAYER; nLayerNo++) {
		memset(&s_tUserData[nScreenIndex][nLayerNo], 0x00, sizeof(GPIUserData));
		memset(&s_tVramInfo[nScreenIndex][nLayerNo], 0x00, sizeof(GVram)      );
	}

	//
	for(nLayerNo = 0; nLayerNo < NUM_LAYER; nLayerNo++) {
		// 描画用フレームバッファを確保
		s_tUserData[nScreenIndex][nLayerNo].pucFrameBuffer = 
					(unsigned char *)malloc(SIZEX[nScreenIndex] * SIZEY[nScreenIndex] * nBytePerPixel);
		if(s_tUserData[nScreenIndex][nLayerNo].pucFrameBuffer == NULL) {
			fResult = FALSE;
			break;
		}

		// 拡張情報(ユーザデータ)を設定
		s_tUserData[nScreenIndex][nLayerNo].nScreenNo = nScreenNo;	// スクリーンNo.
		s_tUserData[nScreenIndex][nLayerNo].hWnd = s_hChildWnd[nScreenIndex];
																	// MDI子ウィンドウハンドル

#ifndef	_GPI_SUPPORT_LAYER_		// レイヤ未対応の場合は、ここでレイヤ情報を設定する
		// レイヤ情報を設定(固定値)
		s_tUserData[nScreenIndex][nLayerNo].nActiveLayer = TRUE;	// レイヤ状態
		s_tUserData[nScreenIndex][nLayerNo].glLayerParam.nType = nLayerNo;
																	// レイヤNo.
		s_tUserData[nScreenIndex][nLayerNo].glLayerParam.ulStatus =	GLAYER_ENABLE | GLAYER_USE_TRANSPARENT;
																	// 状態フラグ
		s_tUserData[nScreenIndex][nLayerNo].gcTransparent = 
		s_tUserData[nScreenIndex][nLayerNo].glLayerParam.gcTransparentColor = RGB555(255,0,255);
																	// 透過色(マゼンタ)
#endif//_GPI_SUPPORT_LAYER_

		// ハンドルに値を設定
		s_tVramInfo[nScreenIndex][nLayerNo].nType         = nLayerNo;									// VRAMタイプ(レイヤーNo.とする)
		s_tVramInfo[nScreenIndex][nLayerNo].nWidth        = (short)SIZEX[nScreenIndex];					// 幅
		s_tVramInfo[nScreenIndex][nLayerNo].nHeight       = (short)SIZEY[nScreenIndex];					// 高さ
		s_tVramInfo[nScreenIndex][nLayerNo].nBitsPerPixel = nBitPerPixel;								// 1ピクセルあたりのビット数
		s_tVramInfo[nScreenIndex][nLayerNo].nBytesPerLine = (short)(SIZEX[nScreenIndex] * nBytePerPixel);// 1ラインあたりのバイト数
		s_tVramInfo[nScreenIndex][nLayerNo].pcFrameBuffer = (char *)s_tUserData[nScreenIndex][nLayerNo].pucFrameBuffer;
																										// 描画用フレームバッファ
		s_tVramInfo[nScreenIndex][nLayerNo].pvData        = &s_tUserData[nScreenIndex][nLayerNo];		// ユーザデータ
		s_tVramInfo[nScreenIndex][nLayerNo].ucColorMode   = GCOLOR_DIRECT_COLOR_MODE;					//
		s_tVramInfo[nScreenIndex][nLayerNo].gcRedMask     = s_prgbPattern[nScreenIndex]->dwBitFields[0];//
		s_tVramInfo[nScreenIndex][nLayerNo].gcGreenMask   = s_prgbPattern[nScreenIndex]->dwBitFields[1];//
		s_tVramInfo[nScreenIndex][nLayerNo].gcBlueMask    = s_prgbPattern[nScreenIndex]->dwBitFields[2];//

		// ファンクションテーブル
		pFuncTbl = &s_tVramInfo[nScreenIndex][nLayerNo].tFunctionTable;
		memset(pFuncTbl, 0x00, sizeof(GUIFunctionTable));
		pFuncTbl->fpGPIPlotPixel	 = GPIPlotPixel;
		pFuncTbl->fpGPIPlotPixels	 = GPIPlotPixels;
		pFuncTbl->fpGPIFlushScreen	 = GPIFlushScreen;
		pFuncTbl->fpGPIMoveBlock	 = GPIMoveBlock;
		pFuncTbl->fpGPIFillRect		 = GPIFillRect;
		pFuncTbl->fpGPIPlotLine		 = GPIPlotLine;
		pFuncTbl->fpGPIFillPolygon	 = NULL;
		pFuncTbl->fpGPIDrawChar		 = NULL;
		pFuncTbl->fpGPIDrawString	 = NULL;
		pFuncTbl->fpGPIDrawPixelmap	 = GPIDrawPixelmap;
		pFuncTbl->fpGPIPlotPixelAlpha= NULL;
		pFuncTbl->fpGPISetPalette	 = GPISetPalette;
		pFuncTbl->fpGPIGetPalette	 = GPIGetPalette;
		pFuncTbl->fpGPISetLayerParam = GPISetLayerParam;
		pFuncTbl->fpGPIGetLayerParam = GPIGetLayerParam;
	}

	// エラー処理
	if(!fResult) {
		for(nLayerNo = 0; nLayerNo < NUM_LAYER; nLayerNo++) {
			if(s_tUserData[nScreenIndex][nLayerNo].pucFrameBuffer != NULL) {
				free(s_tUserData[nScreenIndex][nLayerNo].pucFrameBuffer);
			}
		}
	}

	return fResult;
}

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
	short	nScreenNo;		// スクリーンNo.

	// Windows系の初期化処理を実行
	if(!gpiInitWindows((HINSTANCE)pvParameter, SW_SHOW)) {
		return FALSE;
	}

	// スクリーン毎の初期化処理を実行
	for(nScreenNo = 1; nScreenNo <= s_nNumScreen; nScreenNo++) {
		if(!gpiCreateScreen(nScreenNo)) {
			return FALSE;
		}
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
	short	nScreenNo;	// スクリーンNo.
	short	nLayerNo;	// レイヤNo.

	// MDIフレームウィンドウに対してWM_CLOSEをポストする
	PostMessage(s_hFrameWnd, WM_CLOSE, 0, 0);

	// 各レイヤーに用意したフレームバッファを破棄する
	for(nScreenNo = 1; nScreenNo <= s_nNumScreen; nScreenNo++) {
		for(nLayerNo = 0; nLayerNo < NUM_LAYER; nLayerNo++) {
			free(s_tUserData[(nScreenNo - 1)][nLayerNo].pucFrameBuffer);
		}
	}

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
	HGVRAM	hVram = NULL;	// 戻り値
	short	nScreenID = hDraw->nScreenID;
							// スクリーンID

	hVram = &s_tVramInfo[(nScreenID - 1)][nType];

	return hVram;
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
static short GPISetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;

	// 未使用レイヤは登録しない
	if(!(pLayer->ulStatus & GLAYER_ENABLE)) {
		return TRUE;
	}

	// 該当レイヤをアクティブにする
	// (このフラグがONするとGPIFlushScreen関数でのフラッシュ対象となる)
	pUserData->nActiveLayer = 1;

	// レイヤ情報を保持する
	pUserData->glLayerParam = *pLayer;
	// 透過色を保持する
	pUserData->gcTransparent = pLayer->gcTransparentColor;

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
static short GPIGetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer)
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
static void GPISetPalette(HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray)
{
	HGVRAM			hVram;		// VRAMハンドル
	GPIUserData *	pUserData;	// ユーザデータ
	int		i;					// ループカウンタ
	short	nLayerNo;			// レイヤNo.
	short	nScreenNo;			// スクリーンNo.
	int		nIndex;				// パレットインデックス

	// 引数チェック
	if(pgcColorArray == NULL) {
		return;
	}

	// VRAMハンドル＆ユーザデータを取得
	hVram = (HGVRAM)hDraw->hDrawVram;
	pUserData = (GPIUserData *)hVram->pvData;

	// レイヤNo.＆スクリーンNo.を取得
	nLayerNo = hVram->nType;
	nScreenNo = pUserData->nScreenNo;

	// パレットデータをGPI管理領域へコピー
	for(i = 0, nIndex = nStart; (i < nCount) && (nIndex < NUM_PALETTE); i++, nIndex++) {
		s_gcSystemPalette[(nScreenNo - 1)][nLayerNo][nIndex] = pgcColorArray[i];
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
static void GPIGetPalette(HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray)
{
	HGVRAM			hVram;		// VRAMハンドル
	GPIUserData *	pUserData;	// ユーザデータ
	int		i;					// ループカウンタ
	int		nIndex;				// パレットインデックス
	short	nLayerNo;			// レイヤNo.
	short	nScreenNo;			// スクリーンNo.

	// 引数チェック
	if(pgcColorArray == NULL) {
		return;
	}

	// VRAMハンドル＆ユーザデータを取得
	hVram = (HGVRAM)hDraw->hDrawVram;
	pUserData = (GPIUserData *)hVram->pvData;

	// レイヤNo.＆スクリーンNo.を取得
	nLayerNo = hVram->nType;
	nScreenNo = pUserData->nScreenNo;

	// パレットデータをGPI管理領域からコピー
	for(i = 0, nIndex = nStart; (i < nCount) && (nIndex < NUM_PALETTE); i++, nIndex++) {
		pgcColorArray[i] = s_gcSystemPalette[(nScreenNo - 1)][nLayerNo][nIndex];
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
static void GPIPlotPixel(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode)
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

	//
	s_bSecondaryDraw[(pUserData->nScreenNo - 1)] = TRUE;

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
static void GPIPlotPixels(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt)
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

	//
	s_bSecondaryDraw[(pUserData->nScreenNo - 1)] = TRUE;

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

	//
	s_bSecondaryDraw[(pUserData->nScreenNo - 1)] = TRUE;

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
 *	<Return>		:	GPI_E_SUCCESS		: ユーザ描画処理を実行
 *					GPI_E_NO_SUPPORT	: GENIFA の標準処理を実施
 *
 *	<Description>	:	イメージデータをフレームバッファへ直接転送する。
 *
 */
static short GPIDrawPixelmap(HGDRAW hDraw,GRFHeader *pGHeader,unsigned char *pData,
					  short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax )
{
	HGVRAM	hVram = hDraw->hDrawVram;					//
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
														//
	unsigned char *	pcSrc;								//
	unsigned char *	pcDst;								//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		nBytesPerLine = hVram->nBytesPerLine;		//
	int		x, y;										//
	int		nWidth;										//
	int		nHeight;									//

	/* Windows版GPI(サンプル)では、イメージデータ形式は、ユーザ形式のみ対応	*/
	/* とする. それ以外はGENIFA側で描画する									*/
	switch(pGHeader->nType) {
		case GRF_TYPE_DDBRLE:	/* ダイレクトカラー   ランレングス圧縮あり	*/
		case GRF_TYPE_DIBRLE:	/* インデックスカラー ランレングス圧縮あり	*/
//		case GRF_TYPE_DDB:		/* ダイレクトカラー   ランレングス圧縮なし	*/
//		case GRF_TYPE_DIB:		/* インデックスカラー ランレングス圧縮なし	*/
			return GPI_E_NO_SUPPORT;

		default:
			break;
	}

	// BPPが異なる場合には描画できない
	if(nBitsPerPixel !=  pGHeader->nBpp) {
		return GPI_E_NO_SUPPORT;
	}

	// 幅[バイト]・高さ[ピクセル]を算出
	nWidth  = (nXmax - nXmin + 1);
	nHeight = (nYmax - nYmin + 1);

	for(y = 0; y < nHeight; y++) {
		// 転送元のアドレス計算
		pcSrc = &pGHeader->pData[(nXoffset + ((nYoffset + y) * pGHeader->nWidth)) * nBytesPerPixel];
		// 座標からVRAMアドレス(転送先)計算
		pcDst = GET_FB_POINTER(hVram->pcFrameBuffer, nXmin, (nYmin + y), nBytesPerPixel, nBytesPerLine);
		// 1ライン分コピー
		if(s_fBigEndian) {
			// Windows(LittleEndian)でBigEndianをシュミレートするためのコードです
			// ターゲットではわざわざ反転する必要はありません
			for(x = 0; x < nWidth; x++) {
				switch(nBytesPerPixel) {
				case 1:/* 8BPP*/
					pcDst[0] = pcSrc[0];
					break;
				case 2:/*16BPP*/
					pcDst[0] = pcSrc[1];
					pcDst[1] = pcSrc[0];
					break;
				case 3:/*24BPP*/
					pcDst[0] = pcSrc[2];
					pcDst[1] = pcSrc[1];
					pcDst[2] = pcSrc[0];
					break;
				default:
					/* No operate */
					break;
				}
				pcDst += nBytesPerPixel;
				pcSrc += nBytesPerPixel;
			}
		}
		else {
			memcpy(pcDst, pcSrc, (nWidth * nBytesPerPixel));
		}
	}

	//
	s_bSecondaryDraw[(pUserData->nScreenNo - 1)] = TRUE;

	return GPI_E_SUCCESS;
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
static void GPIFlushScreen( HGDRAW hDraw, short nX, short nY, short nWidth, short nHeight )
{
	GVram *			pgVram;				//
	GPIUserData *	pUserData;			//
	unsigned char *	pucSrcFB;			//
	unsigned char *	pucDstFB;			//
	unsigned char *	pcSrc = NULL;		//
	unsigned char *	pcDst = NULL;		//
	short			nScreenNo;			//
	short			nLayer;				//
	int				nScreenIndex;		//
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

	// カラーマスク用変数
	unsigned char	ucSrcShiftRed, ucSrcShiftGreen, ucSrcShiftBlue;	//
	unsigned char	ucDstShiftRed, ucDstShiftGreen, ucDstShiftBlue;	//
	GColor			gcSrcMaskRed , gcSrcMaskGreen , gcSrcMaskBlue ;	//
	GColor			gcDstMaskRed , gcDstMaskGreen , gcDstMaskBlue ;	//
	GColor			gcSrcMLBRed  , gcSrcMLBGreen  , gcSrcMLBBlue  ;	//
	GColor			gcDstMLBRed  , gcDstMLBGreen  , gcDstMLBBlue  ;	//
	GColor			gcSrcFillRed , gcSrcFillGreen , gcSrcFillBlue ;	//
	GColor			gcDstFillRed , gcDstFillGreen , gcDstFillBlue ;	//

	// スクリーンNo.を取得
	pUserData = (GPIUserData *)hDraw->hDrawVram->pvData;
	nScreenNo = pUserData->nScreenNo;
	nScreenIndex = (pUserData->nScreenNo - 1);

	// フラッシュ範囲座標を算出
	nXmin = nX;
	nYmin = nY;
	nXmax = (nX + nWidth  - 1);
	nYmax = (nY + nHeight - 1);

#ifdef	_GPI_SUPPORT_LAYER_
	// 描画用フレームバッファをクリア
	pucDstFB = s_pFrameBuffer[nScreenIndex];					//
	nDstBiPP =  s_prgbPattern[nScreenIndex]->nBitCount;			//
	nDstByPP = (s_prgbPattern[nScreenIndex]->nBitCount + 7) / 8;//
	nDstByPL = nDstByPP * SIZEX[nScreenIndex];					//
	for(y = nYmin; y <= nYmax; y++) {
		pcDst = &pucDstFB[(y * nDstByPL) + (nXmin * nDstByPP)];
		memset(pcDst, 0, (nWidth * nDstByPP));
	}
#endif//_GPI_SUPPORT_LAYER_

	// 色マスク
	gcDstMaskRed   = s_prgbPattern[nScreenIndex]->dwBitFields[0];
	gcDstMaskGreen = s_prgbPattern[nScreenIndex]->dwBitFields[1];
	gcDstMaskBlue  = s_prgbPattern[nScreenIndex]->dwBitFields[2];
	GPIMakeColorParam(gcDstMaskRed  , (char *)&ucDstShiftRed  , &gcDstMLBRed  , &gcDstFillRed  );
	GPIMakeColorParam(gcDstMaskGreen, (char *)&ucDstShiftGreen, &gcDstMLBGreen, &gcDstFillGreen);
	GPIMakeColorParam(gcDstMaskBlue , (char *)&ucDstShiftBlue , &gcDstMLBBlue , &gcDstFillBlue );

	// 全レイヤーからフレームバッファに描画
	for(nLayer = 0; nLayer < NUM_LAYER; nLayer++) {
		// VRAMハンドル＆ユーザデータを取得
		pgVram    = &s_tVramInfo[nScreenIndex][nLayer];
		pUserData = &s_tUserData[nScreenIndex][nLayer];

		// レイヤーが非アクティブであればフラッシュ対象としない
		if(!pUserData->nActiveLayer) {
			continue;	// 次の(前面の)レイヤーへ
		}

		// ソース側FBの情報を取得
		pucSrcFB = (unsigned char *)pgVram->pcFrameBuffer;
		nSrcBiPP = pgVram->nBitsPerPixel;							//
		nSrcByPP = (pgVram->nBitsPerPixel + 7) / 8;					//
		nSrcByPL = nSrcByPP * pgVram->nWidth;						//
		// デスティネーション側FBの情報を取得
		pucDstFB = s_pFrameBuffer[nScreenIndex];
		nDstBiPP =  s_prgbPattern[nScreenIndex]->nBitCount;			//
		nDstByPP = (s_prgbPattern[nScreenIndex]->nBitCount + 7) / 8;	//
		nDstByPL = nDstByPP * SIZEX[nScreenIndex];								//

		// 透過およびαブレンディングの情報を取得
		fTransColor = (pUserData->glLayerParam.ulStatus & GLAYER_USE_TRANSPARENT)? TRUE: FALSE;
																	//
		gcTransColor = pUserData->gcTransparent;					//
		fAlphaValue = (pUserData->glLayerParam.ulStatus & GLAYER_USE_ALPHABLENDING)? TRUE: FALSE;
																	//
		ucAlphaValue =  pUserData->glLayerParam.ucAlphaValue;		//

		// 
		gcSrcMaskRed   = pgVram->gcRedMask  ;
		gcSrcMaskGreen = pgVram->gcGreenMask;
		gcSrcMaskBlue  = pgVram->gcBlueMask ;
		GPIMakeColorParam(gcSrcMaskRed  , (char *)&ucSrcShiftRed  , &gcSrcMLBRed  , &gcSrcFillRed  );
		GPIMakeColorParam(gcSrcMaskGreen, (char *)&ucSrcShiftGreen, &gcSrcMLBGreen, &gcSrcFillGreen);
		GPIMakeColorParam(gcSrcMaskBlue , (char *)&ucSrcShiftBlue , &gcSrcMLBBlue , &gcSrcFillBlue );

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
				pcSrc = &pucSrcFB[(y * nSrcByPL) + (nXmin * nSrcByPP)];
				pcDst = &pucDstFB[(y * nDstByPL) + (nXmin * nDstByPP)];

				// X座標系ループ
				for(x = nXmin; x <= nXmax; x++) {
					// 描画
					GET_FB_TO_COLOR(pcSrc, nSrcBiPP, gcForeColor);	// ソース側FBから取得
					if(s_fUsePalette[nScreenIndex]) {				// パレット使用ならばCLUTを参照
						gcForeColor = s_gcSystemPalette[nScreenIndex][nLayer][gcForeColor];
					}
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
				pcSrc = &pucSrcFB[(y * nSrcByPL) + (nXmin * nSrcByPP)];
				pcDst = &pucDstFB[(y * nDstByPL) + (nXmin * nDstByPP)];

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
						if(s_fUsePalette[nScreenIndex]) {				// パレット使用ならばCLUTを参照
							gcForeColor = s_gcSystemPalette[nScreenIndex][nLayer][gcForeColor];
						}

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
						if(s_fUsePalette[nScreenIndex]) {				// パレット使用ならばCLUTを参照
							gcForeColor = s_gcSystemPalette[nScreenIndex][nLayer][gcForeColor];
						}
						SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);	// デスティネーション側FBに格納
					}

					// ポインタ移動
					pcSrc += nSrcByPP;		// ソース側FB
					pcDst += nDstByPP;		// デスティネーション側FB
				}
			}
		}
	}

	// カレット表示
	nXmin = tGPICaretInfo[nScreenIndex].sPX;
	nYmin = tGPICaretInfo[nScreenIndex].sPY;
	nXmax = (nXmin + tGPICaretInfo[nScreenIndex].sDX  - 1);
	nYmax = (nYmin + tGPICaretInfo[nScreenIndex].sDY  - 1);
	gcForeColor = tGPICaretInfo[nScreenIndex].gcColor;
	if(tGPICaretInfo[nScreenIndex].sStatus & GPI_CARET_OVERWRITE_MODE) {
		// 矩形描画
		for(y = nYmin; y <= nYmax; y++) {
			pcDst = &pucDstFB[(y * nDstByPL) + (nXmin * nDstByPP)];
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
			pcDst = &pucDstFB[(y * nDstByPL) + (nXmin * nDstByPP)];
			for(x = nXmin; x <= nXmax; x++) {
				SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);
				pcDst += nDstByPP;
			}
		}
		for(; y <= nY2; y++) {
			pcDst = &pucDstFB[(y * nDstByPL) + (nX1 * nDstByPP)];
			for(x = nX1; x <= nX2; x++) {
				SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);
				pcDst += nDstByPP;
			}
		}
		for(; y <= nYmax; y++) {
			pcDst = &pucDstFB[(y * nDstByPL) + (nXmin * nDstByPP)];
			for(x = nXmin; x <= nXmax; x++) {
				SET_COLOR_TO_FB(pcDst, nDstBiPP, gcForeColor);
				pcDst += nDstByPP;
			}
		}
	}

	// 画面へBitBlt
	gpiToScreen((short)nScreenNo, nX, nY, nWidth, nHeight);
	gpiWaitProc(0);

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
	int		nScreenNo;

	// 
	if((0 > pgVram->nType) || (pgVram->nType >= NUM_LAYER)) {
		return 0;
	}

	// スクリーンNo.を取得
	nScreenNo = ((GPIUserData *)pgVram->pvData)->nScreenNo;

	// パレット使用ならば戻り値を用意する
	if(s_fUsePalette[(nScreenNo - 1)]) {
		*pgcPalette = &s_gcSystemPalette[(nScreenNo - 1)][0][pgVram->nType];
	}

	return s_fUsePalette[(nScreenNo - 1)];
}

#ifdef	__cplusplus
};
#endif//__cplusplus
