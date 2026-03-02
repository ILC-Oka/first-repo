/******************************************************************************/
/*! 
 *	@mainpage
 *		GPI for Armadillo-840 <BR>
 */
/******************************************************************************/
/*! 
 * @file		gpidisplay.c
 * @brief		描画に関連するGPI関数群
 * @author		ILC
 * @date		2014/04/21
 * @copyright	(c) 2014 International Laboratory Corporation.
*******************************************************************************
 *	@par		History
 *				- 2014/04/21
 *					-# 新規作成
*******************************************************************************
 *	@par		主関数
 *				- GPIInitPlatform()			- プラットフォーム初期化
 *				- GPIQuitPlatform()			- プラットフォームの終了処理
 *				- GPIGetVramHandle()		- VRAMハンドルの取得
 *				- GPIReleaseVramHandle()	- VRAMハンドルの解放
 *				- GPIPlotPixel()			- 1点描画
 *				- GPIPlotPixels()			- 連続点描画
 *				- GPIFlushScreen()			- 表示面のフラッシュ処理
 */
/*****************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <linux/fs.h>
#include <sys/mman.h>
#include<X11/Xlib.h>
#include<X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/Xatom.h>

#include "genifa.h"
#include "gevent.h"
#include "gpidefine.h"

#define DEVICE_NAME	"/sys/class/graphics/fb*"	/* lcd device-file name */

//#define CHECK_DRAWING_MODE	描画モード確認フラグ


#ifdef __cplusplus
extern "C" {
#endif
	
typedef unsigned long GUInt32;
typedef unsigned short GUInt16;
typedef unsigned char GUInt8;

typedef signed long GInt32;
typedef signed short GInt16;
typedef signed char GInt8;
	
#define G_TRUE 1
#define G_FALSE 0
	
#define IMG_ALPHA_BIT_SIZE	8
#define IMG_ALPHA_VAL_MAX	256
#define BACK_COLOR_DEFAULT	0x00000000	/* 透過色の置き換え色 : 透明度付きイメージデータの作成方針に合わせて決定する */

/*****************************************************************************/
/* 変数定義 */
/*****************************************************************************/
/*! GPIが管理する描画プレーン */
static GUInt8 *	s_pLayerBuffer[LAYER_NUM] = {NULL, };
/*! GPIが管理する描画プレーンごとのα値 */
static GUInt8 *	s_pLayerAlphaPlane[LAYER_NUM] = {NULL, };
	
static GVram		s_gvVram[LAYER_NUM];	/*!< VRAM構造体				*/
static GPIUserData	s_guData[LAYER_NUM];	/*!< ユーザデータ			*/

static GUInt32 *s_fbAddr = NULL;											/*!< 表示VRAM先頭アドレス		*/
static GUInt32 s_framebuffer[LAYER_NUM][DISPLAY_WIDTH * DISPLAY_HEIGHT];	/*!< フレームバッファ			*/

static int s_fbdev = -1;					/*!< フレームバッファデバイス	*/
static size_t s_fbsize = 0;					/*!< 固定スクリーンサイズ		*/
static struct fb_fix_screeninfo	s_finfo;	/*!< 固定スクリーン情報			*/
static struct fb_var_screeninfo	s_vinfo;	/*!< 変動スクリーン情報			*/

//nakayama
/* -------------------------------- */
/* イベント監視用スレッド変数       */
/* -------------------------------- */
static pthread_t	checkEventThread;
	
/* -------------------------------- */
/* ウィンドウシステム用変数       */
/* -------------------------------- */
Display	*s_pDisplay;
Window	s_displayWindow;
GC 		s_gc;
	
extern GUInt32 ulMaxImageResource;

typedef struct windowStatus_{
	GUInt32 flags;
	GUInt32 functions;
	GUInt32 decorations;
	GInt32 inputMode;
	GUInt32 status;
} windowStatus;
	
/*-----------------------------------------------
 * パレットデータ
 ------------------------------------------------*/
static GColor	s_gcSystemPalette[LAYER_NUM][256] = {
	{0, },
};
	
/*****************************************************************************/
/* GPI関数定義 */
/*****************************************************************************/
void GPIFlushScreen( HGDRAW hDraw, GInt16 nX, GInt16 nY, GInt16 nWidth, GInt16 nHeight);
void GPIFlipScreen( HGDRAW hDraw );
void GPIPlotPixel(HGDRAW hDraw, HGVRAM hVram, GInt16 nX, GInt16 nY, GColor gcColor, GInt16 nDrawingMode );
void GPIPlotPixels(HGDRAW hDraw, HGVRAM hVram, GInt16 nX, GInt16 nY, GColor gcColor, GInt16 nDrawingMode, GInt16 nCnt );
void GPISetPalette( HGDRAW hDraw, GInt16 nStart, GInt16 nCount, GColor *pgcColorArray );
void GPIGetPalette( HGDRAW hDraw, GInt16 nStart, GInt16 nCount, GColor *pgcColorArray );
void GPIPlotPixelAlpha(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, unsigned char ucAlpha);
void GPIPlotPixelAlphaChar(HGDRAW hDraw, HGVRAM hVram, GInt16 nX, GInt16 nY, GColor gcColor, GInt16 nDrawingMode, GUInt8 ucAlpha, GUInt8 ucAlphaMax);
GInt16 GPIPlotLine( HGDRAW hDraw, HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode );
GInt16 GPIFillRect(HGDRAW hDraw, HGVRAM hVram, GInt16 nX, GInt16 nY, GInt16 nWidth, GInt16 nHeight, GColor gcColor, GInt16 nDrawingMode );

/*****************************************************************************/
/* 内部関数定義 */
/*****************************************************************************/
static GInt16 gpiInitTarget(void);
static GInt16 gpiInitLayer(void);
void gpiPlotLineHorizontal(HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode);
void gpiPlotLineVertical(HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode);
void gpiPlotLineSteepSlant(HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode);
void gpiPlotLineGentilSlant(HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode);
static void* CheckEventProc( void* args );
static GUInt32 ConvertKeycode( KeySym xKeycode);
	
#define ENDIAN_CONV_DO(color) (0x000000FF & ((color) >> 24)) | (0x0000FF00 & ((color) >> 8)) | (0x00FF0000 & ((color) << 8)) | (0xFF000000 & ((color) << 24))

#define ENDIAN_CONV(color) (color)

//#define RGB565TO888(color) (0x00FF0000)
//231
//#define RGB565TO888(color) (((0x0000F800 & ((GUInt32)color)) >> 11) | ((0x000007E0 & ((GUInt32)color)) << 11) | ((0x0000001F & ((GUInt32)color)) << 8) | 0xFF000000)
//213
//#define RGB565TO888(color) (((0x0000F800 & ((GUInt32)color)) >> 3) | ((0x000007E0 & ((GUInt32)color)) << 11) | (0x0000001F & ((GUInt32)color)) | 0xFF000000)
//132
//#define RGB565TO888(color) (((0x0000F800 & ((GUInt32)color)) << 5) | ((0x000007E0 & ((GUInt32)color)) >> 5) | ((0x0000001F & ((GUInt32)color)) << 8) | 0xFF000000)
//312
//#define RGB565TO888(color) (((0x0000F800 & ((GUInt32)color)) >> 3) | ((0x000007E0 & ((GUInt32)color)) >> 5) | ((0x0000001F & ((GUInt32)color)) << 16) | 0xFF000000)
//321
//#define RGB565TO888(color) (((0x0000F800 & ((GUInt32)color)) >> 11) | ((0x000007E0 & ((GUInt32)color)) << 3) | ((0x0000001F & ((GUInt32)color)) << 16) | 0xFF000000)
//123
#define RGB565TO888(color) (((0x0000F800 & ((GUInt32)color)) << 8) | ((0x000007E0 & ((GUInt32)color)) << 5) | ((0x0000001F & ((GUInt32)color)) << 3) | 0xFF000000)
#define RGB565TO888L(color) (((0xF8000000 & ((GUInt32)color)) >> 8) | ((0x07E00000 & ((GUInt32)color)) >> 11) | ((0x001F0000 & ((GUInt32)color)) >>13) | 0xFF000000)
//#define RGB565TO888(color) ((GUInt32)(color))

/*---------------------------------------------------------------------------
     GPIInitPlatform
---------------------------------------------------------------------------*/
/*!
 *	@brief			プラットフォームの初期化
 *	@param[in]		pvParameter		インスタンスハンドル
 *	@par			description
 *					本関数は、GDInitPlatform関数の中から呼び出される
 *					関数であり、GUIタスクで使用するハードウェアの初
 *					期化を行う。
 */
GInt16 GPIInitPlatform( void *pvParameter )
{
	//printf("  -- GPIInitPlatform START -- \n\n\n");

	/* ライセンスチェック */
	if (0 == activationcheck()) {
		//printf("license ok\n");
	}
	else {
		printf("Cannot run on this hardware.\n");
		
		exit(0);
	}	
	
	if( gpiInitTarget() == G_FALSE ){
		return G_FALSE;
	}
	
	if( gpiInitLayer() == G_FALSE ){
		return G_FALSE;
	}
	
	return G_TRUE;
}


/*---------------------------------------------------------------------------
     GPIQuitPlatform
---------------------------------------------------------------------------*/
/*!
 *	@brief			プラットフォームの終了処理
 *	@param[in]		なし
 *	@return			G_FALSE	異常終了
 *	@return			G_TRUE	正常終了
 *	@par			description
 *					本関数は、GDQuitPlatform関数の中から呼び出される
 *					関数であり、GUIタスクで使用したハードウェアの終了
 *					処理を行う。
 */
GInt16 GPIQuitPlatform(void)
{	
	/* 正常終了 */
	return G_TRUE;
}

/*---------------------------------------------------------------------------
     GPIGetVramHandle
---------------------------------------------------------------------------*/
/*!
 *	@brief			VRAMハンドルの取得
 *	@param[in]		hDraw		GENIFA描画ハンドル
 *	@param[in]		nType		画面種類
 *	@return			NULL		VRAMハンドル取得失敗
 *	@return			NULL以外	VRAMハンドルへのポインタ
 *	@par			description
 *					本関数は、GDOpenDrawHandle、GDSetDisplayおよび
 *					GDSetDisplay関数の中から呼び出される関数であり、
 *					nTypeで指定されるVRAMのハンドルを返す関数である。
 *					複数ページのVRAMを使い分けるシステムの場合には、
 *					GPIGetVramHandle内で、VRAMハンドルを生成するので
 *					はなく、GPIInitPlatform内であらかじめVRAMハンドル
 *					を作成しておき、GPIGetVramHandleでは、nTypeで指定
 *					されたVRAMハンドルを返すだけの処理にする。
 */
HGVRAM GPIGetVramHandle( HGDRAW hDraw, GInt16 nType )
{
	/* 静的に取得したVRAM構造体のポインタを返す */
	return (HGVRAM)&s_gvVram[0];
}

/*---------------------------------------------------------------------------
     GPIReleaseVramHandle
---------------------------------------------------------------------------*/
/*!
 *	@brief			VRAMハンドルの解放
 *	@param[in]		hDraw		GENIFA描画ハンドル
 *	@param[in]		hVram		解放するVRAMハンドル
 *	@return			なし
 *	@par			description
 *					本関数は、GPIGetVramHandleで取得したVRAMハンドルを
 *					リリースする時に呼び出される関数である。
 *					GPIGetVramHandleで取得したVRAMハンドルを解放
 *					複数ページのVRAMを使い分けるシステムの場合には、ここで
 *					解放するのではなく、GPIQuitPlatformで解放する。
 */
void GPIReleaseVramHandle( HGDRAW hDraw, HGVRAM hVram )
{
	return;
}



/*---------------------------------------------------------------------------
     GPIPlotPixel
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への1点描画
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX				描画位置(X座標)
 *	@param[in]		nY				描画位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@return			なし
 *	@par			description
 *					本関数は、hVramで指定されるVRAMに対してnX,nY位置に
 *					gcColorで点を描画する時に呼ばれる関数である。
 */
void GPIPlotPixel( HGDRAW hDraw, HGVRAM hVram, GInt16 nX, GInt16 nY, GColor gcColor, GInt16 nDrawingMode )
{
	GUInt32 *pusFB = NULL;

	/* アプリケーション操作用の先頭アドレスを取得 */
	pusFB = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * nY + nX ) * BYTE_PER_PIXEL );

#ifndef CHECK_DRAWING_MODE
	gcColor = RGB565TO888(gcColor);
	*pusFB = (GUInt32)gcColor;
#else /* CHECK_DRAWING_MODE */
	
	/* 描画モードを判断 */
	switch( nDrawingMode ){
		case GRASTER_OPERATION_REPLACE:
			/* 仮想VRAMに描画 */
			*pusFB = (GUInt32)gcColor;
			break;
		
		case GRASTER_OPERATION_AND:
			/* 仮想VRAMに描画 */
			*pusFB &= (GUInt32)gcColor;
			break;
		
		case GRASTER_OPERATION_OR:
			/* 仮想VRAMに描画 */
			*pusFB |= (GUInt32)gcColor;
			break;
		
		case GRASTER_OPERATION_XOR:
			/* 仮想VRAMに描画 */
			*pusFB ^= (GUInt32)gcColor;
			break;
		
		default:
			break;
	}
#endif /* CHECK_DRAWING_MODE */
	return;
}

/*---------------------------------------------------------------------------
     GPIPlotPixels
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への連続描画
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX				描画位置(X座標)
 *	@param[in]		nY				描画位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@param[in]		nCnt			描画点数
 *	@return			なし
 *	@par			description
 *					本関数は、hVramで指定されるVRAMに対してnX,nY位置に
 *					gcColorで点をnCnt回描画する時に呼ばれる関数である。
 */
void GPIPlotPixels( HGDRAW hDraw, HGVRAM hVram, GInt16 nX, GInt16 nY, GColor gcColor, GInt16 nDrawingMode, GInt16 nCnt )
{

#if 1
	GPIPlotLine( hDraw, hVram, nX, nY, (nX + nCnt), nY, gcColor, nDrawingMode );
#else
	GUInt32 *pusFB = NULL;
	GInt32 i = 0;
	
	/* アプリケーション操作用の先頭アドレスを取得 */
	pusFB = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * nY + nX ) * BYTE_PER_PIXEL );

	for( i = 0; i < nCnt; i++ ){
		*pusFB = (GUInt32)gcColor;
		pusFB++;
	}

#ifndef CHECK_DRAWING_MODE
	for( i = 0; i < nCnt; i++ ){
		*pusFB = (GUInt32)gcColor;
		pusFB++;
	}
#else /* CHECK_DRAWING_MODE */
	/* 描画モードを判断 */
	switch( nDrawingMode ){
		case GRASTER_OPERATION_REPLACE:
			for( i = 0; i < nCnt; i++ ){
				*pusFB = (GUInt32)gcColor;
				pusFB++;
			}
			break;
			
		case GRASTER_OPERATION_AND:
			for( i = 0; i < nCnt; i++ ){
				*pusFB &= (GUInt32)gcColor;
				pusFB++;
			}
			break;
			
		case GRASTER_OPERATION_OR:
			for( i = 0; i < nCnt; i++ ){
				*pusFB |= (GUInt32)gcColor;
				pusFB++;
			}
			break;
			
		case GRASTER_OPERATION_XOR:
			for( i = 0; i < nCnt; i++ ){
				*pusFB ^= (GUInt32)gcColor;
				pusFB++;
			}
			break;
			
		default:
			break;
	}
#endif /* CHECK_DRAWING_MODE */
#endif
	return;
}
	
	
/*!
 *	@brief			指定座標への1点描画(透過度付き描画用)
 *	@param[in]		hDraw			描画ハンドル
 *	@param[in]		hVram			VRAMハンドル
 *	@param[in]		nX				描画位置(X座標)
 *	@param[in]		nY				描画位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画モード
 *	@param[in]		ucAlpha			α値
 *	@return			なし
 *	@par			description
 *					α値の範囲はイメージリソースの透明度の範囲に依存する。
 *					(1byte分をα値として使用する場合の範囲は0-255である)
 *					備考：フォントのアンチエイリアス処理はGPIDrawCharで処理している。
 */	
void GPIPlotPixelAlpha(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor,
														short nDrawingMode, unsigned char ucAlpha)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
	GUInt32 *pusFB = NULL;
	int		nBitsPerPixel = hVram->nBitsPerPixel;
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;
	int		nBytesPerLine = hVram->nBytesPerLine;
	GColor	gcBackColor;
	GUInt32 dstR32 = 0;	
	GUInt32 dstG32 = 0;	
	GUInt32 dstB32 = 0;	
	GUInt32 srcR32 = 0;	
	GUInt32 srcG32 = 0;	
	GUInt32 srcB32 = 0;
	
	/* アプリケーション操作用の先頭アドレスを取得 */
	pusFB = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * nY + nX ) * BYTE_PER_PIXEL );

	gcColor = RGB565TO888(gcColor);

	/* 描画モードがリプレスの場合のみ対応 */
	if(nDrawingMode == GRASTER_OPERATION_REPLACE) {
	/* フレームバッファから背景色を取得 */
		//gcBackColor = BACK_COLOR_DEFAULT;
	GET_FB_TO_COLOR(pusFB, nBitsPerPixel, gcBackColor);

	if( nBitsPerPixel == 32 ){
		/* 背景色と描画色で論理演算 */
		dstR32 = (GUInt32)((gcColor     & 0x00FF0000) >> 16);
		srcR32 = (GUInt32)((gcBackColor & 0x00FF0000) >> 16);
		dstG32 = (GUInt32)((gcColor     & 0x0000FF00) >> 8);
		srcG32 = (GUInt32)((gcBackColor & 0x0000FF00) >> 8);
		dstB32 = (GUInt32)((gcColor     & 0x000000FF));
		srcB32 = (GUInt32)((gcBackColor & 0x000000FF));

		dstR32 = ((srcR32)*(IMG_ALPHA_VAL_MAX-ucAlpha) + (dstR32)*(ucAlpha+1))>>IMG_ALPHA_BIT_SIZE;
		dstG32 = ((srcG32)*(IMG_ALPHA_VAL_MAX-ucAlpha) + (dstG32)*(ucAlpha+1))>>IMG_ALPHA_BIT_SIZE;
		dstB32 = ((srcB32)*(IMG_ALPHA_VAL_MAX-ucAlpha) + (dstB32)*(ucAlpha+1))>>IMG_ALPHA_BIT_SIZE;

		gcColor = ((dstR32 << 16) & 0x00FF0000);
		gcColor = ((dstG32 <<  8) & 0x0000FF00) | gcColor;
		gcColor = ((dstB32)       & 0x000000FF) | gcColor;
	}
	
	/* フレームバッファに描画色を反映 */
	*pusFB = (GUInt32)gcColor;
	}

	return;
	
	
}
	
	
	
void GPIPlotPixelAlphaChar(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor,
														short nDrawingMode, unsigned char ucAlpha, unsigned char ucAlphaMax)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
	GUInt32 *pusFB = NULL;
	int		nBitsPerPixel = hVram->nBitsPerPixel;
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;
	int		nBytesPerLine = hVram->nBytesPerLine;
	GColor	gcBackColor;
	GUInt32 dstR32 = 0;	
	GUInt32 dstG32 = 0;	
	GUInt32 dstB32 = 0;	
	GUInt32 srcR32 = 0;	
	GUInt32 srcG32 = 0;	
	GUInt32 srcB32 = 0;
	
	/* アプリケーション操作用の先頭アドレスを取得 */
	pusFB = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * nY + nX ) * BYTE_PER_PIXEL );

	gcColor = RGB565TO888(gcColor);

	/* 描画モードがリプレスの場合のみ対応 */
	if(nDrawingMode == GRASTER_OPERATION_REPLACE) {
	/* フレームバッファから背景色を取得 */
		//gcBackColor = BACK_COLOR_DEFAULT;
	GET_FB_TO_COLOR(pusFB, nBitsPerPixel, gcBackColor);

	if( nBitsPerPixel == 32 ){
		/* 背景色と描画色で論理演算 */
		dstR32 = (GUInt32)((gcColor     & 0x00FF0000) >> 16);
		srcR32 = (GUInt32)((gcBackColor & 0x00FF0000) >> 16);
		dstG32 = (GUInt32)((gcColor     & 0x0000FF00) >> 8);
		srcG32 = (GUInt32)((gcBackColor & 0x0000FF00) >> 8);
		dstB32 = (GUInt32)((gcColor     & 0x000000FF));
		srcB32 = (GUInt32)((gcBackColor & 0x000000FF));

		dstR32 = ((srcR32)*(IMG_ALPHA_VAL_MAX-ucAlpha) + (dstR32)*(ucAlpha+1))>>IMG_ALPHA_BIT_SIZE;
		dstG32 = ((srcG32)*(IMG_ALPHA_VAL_MAX-ucAlpha) + (dstG32)*(ucAlpha+1))>>IMG_ALPHA_BIT_SIZE;
		dstB32 = ((srcB32)*(IMG_ALPHA_VAL_MAX-ucAlpha) + (dstB32)*(ucAlpha+1))>>IMG_ALPHA_BIT_SIZE;

		gcColor = ((dstR32 << 16) & 0x00FF0000);
		gcColor = ((dstG32 <<  8) & 0x0000FF00) | gcColor;
		gcColor = ((dstB32)       & 0x000000FF) | gcColor;
	}
	
	/* フレームバッファに描画色を反映 */
	*pusFB = (GUInt32)gcColor;
	}

	return;
	
	
}
	
/*---------------------------------------------------------------------------
     GPIPlotLine
---------------------------------------------------------------------------*/
/*!
 *	@brief			直線描画
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX1				描画開始位置(X座標)
 *	@param[in]		nY1				描画開始位置(Y座標)
 *	@param[in]		nX2				描画終了位置(X座標)
 *	@param[in]		nY2				描画終了位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@return			GPI_E_NO_SUPPORT	無処理
 *	@return			GPI_E_SUCCESS		処理成功
 *	@par			description
 *					
 */
GInt16 GPIPlotLine( HGDRAW hDraw, HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode )
{
	GInt32 x2size = 0;
	GInt32 y2size = 0;

    //gcColor = ENDIAN_CONV_DO(gcColor);
	//printf("0x%08x\n", gcColor);
	/*最大値最小値セット*/
	x2size = abs( nX1 - nX2 ) * 2;
	y2size = abs( nY1 - nY2 ) * 2;

	if( x2size == 0 && y2size == 0 ){
		return GPI_E_NO_SUPPORT;
	}
	
	if( y2size == 0 ){
		/* 水平線	*/
		gpiPlotLineHorizontal( hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode );
	}else if( x2size == 0 ){
		/* 垂直線	*/
		gpiPlotLineVertical( hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode );
	}else if( y2size > x2size ){
		/* 傾き大	*/
		gpiPlotLineSteepSlant( hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode );
	}else{
		/* 傾き小	*/
		gpiPlotLineGentilSlant( hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode );
	}
	return GPI_E_SUCCESS;
}
	
/*---------------------------------------------------------------------------
     gpiPlotLineHorizontal
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への水平直線描画
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX1				描画開始位置(X座標)
 *	@param[in]		nY1				描画開始位置(Y座標)
 *	@param[in]		nX2				描画終了位置(X座標)
 *	@param[in]		nY2				描画終了位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@return			なし
 *	@par			description
 *					
 */
void gpiPlotLineHorizontal( HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode )
{
	GUInt32 *pcBuff = NULL;
	GInt32 nWidth = 0;
	GInt32 x = 0;

	if( nX1 > nX2 ){
		SWAP( nX1, nX2 );
	}

	/* 座標からVRAMアドレス計算 */
	pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * nY1 + nX1 ) * BYTE_PER_PIXEL );

	/* 描画を行う幅を算出 */
	nWidth = ( nX2 - nX1 + 1 );

#ifndef CHECK_DRAWING_MODE
//	printf("1. 0x%08x(%d)\n", gcColor, __LINE__);
	//gcColor = ENDIAN_CONV_DO(gcColor);
//	printf("2. 0x%08x\n", gcColor);
	gcColor = RGB565TO888(gcColor);
//	printf("3. 0x%08x\n", gcColor);
	for( x = 0; x < nWidth; x++ ){
		*pcBuff = (GUInt32)gcColor;
		pcBuff++;
	}	
#else /* CHECK_DRAWING_MODE */
	/* 描画モードに合わせて描画を行う */
	switch( nDrawingMode ) {
		case GRASTER_OPERATION_REPLACE:
			for( x = 0; x < nWidth; x++ ){
				*pcBuff = (GUInt32)gcColor;
				pcBuff++;
			}
			break;
		
		case GRASTER_OPERATION_AND:
			for( x = 0; x < nWidth; x++ ){
				*pcBuff &= (GUInt32)gcColor;
				pcBuff++;
			}
			break;
		
		case GRASTER_OPERATION_OR:
			for( x = 0; x < nWidth; x++ ){
				*pcBuff |= (GUInt32)gcColor;
				pcBuff++;
			}
			break;
		
		case GRASTER_OPERATION_XOR:
			for( x = 0; x < nWidth; x++ ){
				*pcBuff ^= (GUInt32)gcColor;
				pcBuff++;
			}
			break;
		
		default:
			break;
	}
#endif /* CHECK_DRAWING_MODE */
	return;
}

/*---------------------------------------------------------------------------
     gpiPlotLineVertical
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への垂直直線描画
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX1				描画開始位置(X座標)
 *	@param[in]		nY1				描画開始位置(Y座標)
 *	@param[in]		nX2				描画終了位置(X座標)
 *	@param[in]		nY2				描画終了位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@return			なし
 *	@par			description
 *					
 */
void gpiPlotLineVertical(HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode)
{
	GUInt32 *pcBuff = NULL;
	GInt32 y = 0;

	if( nY1 > nY2 ){
		SWAP( nY1, nY2 );
	}

	/* 座標からVRAMアドレス計算 */
	pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * nY1 + nX1 ) * BYTE_PER_PIXEL );

#ifndef CHECK_DRAWING_MODE
	//printf("1. 0x%08x(%d)\n", gcColor, __LINE__);
	//gcColor = ENDIAN_CONV(gcColor);
	gcColor = RGB565TO888(gcColor);
	//printf("2. 0x%08x\n", gcColor);
	for( y = nY1; y <= nY2; y++ ){
		*pcBuff = (GUInt32)gcColor;
		pcBuff += hVram->nWidth;
	}
#else /* CHECK_DRAWING_MODE */
	/* 描画モードに合わせて描画を行う */
	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			for( y = nY1; y <= nY2; y++ ){
				*pcBuff = (GUInt32)gcColor;
				pcBuff += hVram->nWidth;
			}
			break;
		
		case GRASTER_OPERATION_AND:
			for( y = nY1; y <= nY2; y++ ){
				*pcBuff &= (GUInt32)gcColor;
				pcBuff += hVram->nWidth;
			}
			break;
		
		case GRASTER_OPERATION_OR:
			for( y = nY1; y <= nY2; y++ ){
				*pcBuff |= (GUInt32)gcColor;
				pcBuff += hVram->nWidth;
			}
			break;
		
		case GRASTER_OPERATION_XOR:
			for( y = nY1; y <= nY2; y++ ){
				*pcBuff ^= (GUInt32)gcColor;
				pcBuff += hVram->nWidth;
			}
			break;
		
		default:
			break;
	}
#endif /* CHECK_DRAWING_MODE */
	return;
}


/*---------------------------------------------------------------------------
     GPIPlotLineSteepSlant
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への直線描画(直線の傾き大)
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX1				描画開始位置(X座標)
 *	@param[in]		nY1				描画開始位置(Y座標)
 *	@param[in]		nX2				描画終了位置(X座標)
 *	@param[in]		nY2				描画終了位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@return			なし
 *	@par			description
 *					
 */
void gpiPlotLineSteepSlant(HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode)
{
	GUInt32 *pcBuff;
	GInt32 x = 0;
	GInt32 y = 0;

	GInt32 x2size = 0;
	GInt32 y2size = 0;
	GInt32 add_cood = 0;
	//GInt32 cood = 0;
	GInt32 E = 0;

	if( nY1 > nY2 ){
		SWAP( nX1, nX2 );
		SWAP( nY1, nY2 );
	}

	/*最大値最小値セット*/
	x2size = abs( nX1 - nX2 ) * 2;
	y2size = abs( nY1 - nY2 ) * 2;

	//cood = nX1;
	E = -( nY2 - nY1 );
	if( nX2 > nX1 ){
		add_cood =  1;
	}else{
		add_cood = -1;
	}

	/* 描画モードに合わせて描画を行う */
	x = nX1;
	
#ifndef CHECK_DRAWING_MODE
	//printf("1. 0x%08x(%d)\n", gcColor, __LINE__);
	//gcColor = ENDIAN_CONV(gcColor);
	gcColor = RGB565TO888(gcColor);
	//printf("2. 0x%08x\n", gcColor);
	for( y = nY1; y <= nY2; y++ ){
		pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
		*pcBuff = (GUInt32)gcColor;
		E += x2size;
		if( E >= 0 ){
			x += add_cood;
			E -= y2size;
		}
	}
#else /* CHECK_DRAWING_MODE */
	switch( nDrawingMode ){
		case GRASTER_OPERATION_REPLACE:
			for( y = nY1; y <= nY2; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff = (GUInt32)gcColor;
				E += x2size;
				if( E >= 0 ){
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		
		case GRASTER_OPERATION_AND:
			for( y = nY1; y <= nY2; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff &= (GUInt32)gcColor;
				E += x2size;
				if( E >= 0 ){
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		
		case GRASTER_OPERATION_OR:
			for( y = nY1; y <= nY2; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff |= (GUInt32)gcColor;
				E += x2size;
				if( E >= 0 ){
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		
		case GRASTER_OPERATION_XOR:
			for( y = nY1; y <= nY2; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff ^= (GUInt32)gcColor;
				E += x2size;
				if( E >= 0 ){
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		
		default:
			break;
	}
#endif /* CHECK_DRAWING_MODE */
	return;
}

/*---------------------------------------------------------------------------
     gpiPlotLineGentilSlant
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への直線描画(直線の傾き小)
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX1				描画開始位置(X座標)
 *	@param[in]		nY1				描画開始位置(Y座標)
 *	@param[in]		nX2				描画終了位置(X座標)
 *	@param[in]		nY2				描画終了位置(Y座標)
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@return			なし
 *	@par			description
 *					
 */
void gpiPlotLineGentilSlant(HGVRAM hVram, GInt16 nX1, GInt16 nY1, GInt16 nX2, GInt16 nY2, GColor gcColor, GInt16 nDrawingMode)
{
	GUInt32 *pcBuff;
	GInt32 x = 0;
	GInt32 y = 0;

	GInt32 x2size = 0;
	GInt32 y2size = 0;
	GInt32 add_cood = 0;
	//GInt32 cood = 0;
	GInt32 E = 0;

	if( nX1 > nX2 ){
		SWAP( nX1, nX2 );
		SWAP( nY1, nY2 );
	}

	/*最大値最小値セット*/
	x2size = abs( nX1 - nX2 ) * 2;
	y2size = abs( nY1 - nY2 ) * 2;

	//cood = nY1;
	E = -( nX2 - nX1 );
	if( nY2 > nY1 ){
		add_cood =  1;
	}else{
		add_cood = -1;
	}

	y = nY1;
	
#ifndef CHECK_DRAWING_MODE
	//printf("1. 0x%08x(%d)\n", gcColor, __LINE__);
	//gcColor = ENDIAN_CONV(gcColor);
	gcColor = RGB565TO888(gcColor);
	//printf("2. 0x%08x\n", gcColor);
	for( x = nX1; x <= nX2; x++ ){
		pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
		*pcBuff = (GUInt32)gcColor;
		E += y2size;
		if( E >= 0 ){
			y += add_cood;
			E -= x2size;
		}
	}
#else /* NOT_CHECK_DRAWING_MODE */
	switch( nDrawingMode ){
		case GRASTER_OPERATION_REPLACE:
			for( x = nX1; x <= nX2; x++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff = (GUInt32)gcColor;
				E += y2size;
				if( E >= 0 ){
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		
		case GRASTER_OPERATION_AND:
			for( x = nX1; x <= nX2; x++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff &= (GUInt32)gcColor;
				E += y2size;
				if( E >= 0 ){
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		
		case GRASTER_OPERATION_OR:
			for( x = nX1; x <= nX2; x++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff |= (GUInt32)gcColor;
				E += y2size;
				if( E >= 0 ){
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		
		case GRASTER_OPERATION_XOR:
			for( x = nX1; x <= nX2; x++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * y + x ) * BYTE_PER_PIXEL );
				*pcBuff ^= (GUInt32)gcColor;
				E += y2size;
				if( E >= 0 ){
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		
		default:
			break;
	}
#endif /* CHECK_DRAWING_MODE */
	return;
}

	
/*****************************************************************************/
/*!
 *	@brief			処理中レイヤのパレット情報の設定
 *	@param[in]		hDraw			描画ハンドル
 *	@param[in]		nStart			先頭Index番号
 *	@param[in]		nCount			設定数
 *	@param[in]		pgcColorArray	パレット情報取得用バッファ
 *	@return			なし
 *	@par			description
 *					ダイレクトカラーの場合は処理なし
 */
void GPISetPalette(HGDRAW hDraw, GInt16 nStart, GInt16 nCount, GColor *pgcColorArray)
{
	GVram *	pgVram = (GVram *)hDraw->hDrawVram;
	GInt32		i;
	GInt32		nIndex;
	GInt32		nLayerNo;

	/* 引数チェック */
	if(pgcColorArray == NULL) {
		return;
	}
	
	/* レイヤーNo,の範囲チェック */
	if((0 <= pgVram->nType) || (pgVram->nType < LAYER_NUM)) {
		nLayerNo = pgVram->nType;
	} else {
		return;
	}

	/* パレットデータをGPI管理領域へコピー */
	for(i = 0, nIndex = nStart; (i < nCount) && (nIndex < 256); i++, nIndex++) {
		s_gcSystemPalette[nLayerNo][nIndex] = pgcColorArray[i];
	}

	return;
}
	
/*****************************************************************************/
/*!
 *	@brief			処理中レイヤのパレット情報の取得
 *	@param[in]		hDraw			描画ハンドル
 *	@param[in]		nStart			先頭Index番号
 *	@param[in]		nCount			取得数
 *	@param[out]		pgcColorArray	パレット情報取得用バッファ
 *	@return			なし
 *	@par			description
 *					ダイレクトカラーの場合は処理なし
 */
void GPIGetPalette(HGDRAW hDraw, GInt16 nStart, GInt16 nCount, GColor *pgcColorArray)
{
	GVram *	pgVram = (GVram *)hDraw->hDrawVram;
	GInt32		i;
	GInt32		nIndex;
	GInt32		nLayerNo;

	/* 引数チェック */
	if(pgcColorArray == NULL) {
		return;
	}

	/* レイヤーNo,の範囲チェック */
	if((0 <= pgVram->nType) || (pgVram->nType < LAYER_NUM)) {
		nLayerNo = pgVram->nType;
	} else {
		return;
	}

	/* パレットデータをGPI管理領域からコピー */
	for(i = 0, nIndex = nStart; (i < nCount) && (nIndex < 256); i++, nIndex++) {
		pgcColorArray[i] = s_gcSystemPalette[nLayerNo][nIndex];
	}

	return;
}

/*---------------------------------------------------------------------------
     GPIFillRect
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への塗りつぶし矩形描画
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		nX				描画開始位置(X座標)
 *	@param[in]		nY				描画開始位置(Y座標)
 *	@param[in]		nWidth			横幅
 *	@param[in]		nHeight			高さ
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@return			GPI_E_SUCCESS以外	処理失敗
 *	@return			GPI_E_SUCCESS		処理成功
 *	@par			description
 *					
 */
GInt16 GPIFillRect(HGDRAW hDraw, HGVRAM hVram, GInt16 nX, GInt16 nY, GInt16 nWidth, GInt16 nHeight, GColor gcColor, GInt16 nDrawingMode )
{

	GUInt32 *pcBuff = NULL;
	int x = 0;
	int y = 0;

	//printf("1. 0x%08x(%d)\n", gcColor, __LINE__);

#ifndef CHECK_DRAWING_MODE
	//gcColor = ENDIAN_CONV(gcColor);
	gcColor = RGB565TO888(gcColor);
	//printf("2. 0x%08x\n", gcColor);
	for( y = 0; y < nHeight; y++ ){
		pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * (nY + y) + nX ) * BYTE_PER_PIXEL );
		for( x = 0; x < nWidth; x++ ){
			*pcBuff = (GUInt32)gcColor;
			pcBuff++;
		}
		/*
		memset(pcBuff, (GUInt32)gcColor, sizeof(GUInt32) * nWidth);
		*/
	}

#else /* CHECK_DRAWING_MODE */
	
	/* 描画モードに合わせて描画を行う */
	switch( nDrawingMode ){
		case GRASTER_OPERATION_REPLACE:
			for( y = 0; y < nHeight; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * (nY + y) + nX ) * BYTE_PER_PIXEL );
				/*
				for(x = 0; x < nWidth; x++){
					*pcBuff = (GUInt32)gcColor;
					pcBuff++;
				}*/
				memset( pcBuff, (GUInt32)gcColor, sizeof(GUInt32) * nWidth );
			}
			break;
		
		case GRASTER_OPERATION_AND:
			for( y = 0; y < nHeight; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * (nY + y) + nX ) * BYTE_PER_PIXEL );
				for( x = 0; x < nWidth; x++ ){
					*pcBuff &= (GUInt32)gcColor;
					pcBuff++;
				}
			}
			break;
		
		case GRASTER_OPERATION_OR:
			for( y = 0; y < nHeight; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * (nY + y) + nX ) * BYTE_PER_PIXEL );
				for( x = 0; x < nWidth; x++ ){
					*pcBuff |= (GUInt32)gcColor;
					pcBuff++;
				}
			}
			break;
		
		case GRASTER_OPERATION_XOR:
			for( y = 0; y < nHeight; y++ ){
				pcBuff = (GUInt32 *)( hVram->pcFrameBuffer + ( hVram->nWidth * (nY + y) + nX ) * BYTE_PER_PIXEL );
				for( x = 0; x < nWidth; x++ ){
					*pcBuff ^= (GUInt32)gcColor;
					pcBuff++;
				}
			}
			break;
		
		default:
			y = 0;
			x = 0;
			break;
	}
#endif /* CHECK_DRAWING_MODE */

	return GPI_E_SUCCESS;
}

/*---------------------------------------------------------------------------
     GPIFillPolygon
---------------------------------------------------------------------------*/
/*!
 *	@brief			指定座標への塗りつぶし多角形描画
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		hVram			描画するVRAMハンドル
 *	@param[in]		pgpPolygon		描画頂点情報
 *	@param[in]		gcColor			描画色
 *	@param[in]		nDrawingMode	描画方式
 *	@param[in]		pgrClip			クリッピング領域
 *	@return			GPI_E_SUCCESS以外	処理失敗
 *	@return			GPI_E_SUCCESS		処理成功
 *	@par			description
 *					
 */
GInt16 GPIFillPolygon( HGDRAW hDraw, HGVRAM hVram, GPoly *pgpPolygon, GColor gcColor, GInt16 nDrawingMode, GRect pgrClip )
{
	return GPI_E_NO_SUPPORT;
}

/*---------------------------------------------------------------------------
     GPIFlushScreen
---------------------------------------------------------------------------*/
/*!
 *	@brief			裏VRAMから表VRAMへの転送
 *	@param[in]		hDraw			GENIFA描画ハンドル
 *	@param[in]		nX				転送開始横位置
 *	@param[in]		nY				転送開始縦位置
 *	@param[in]		nWidth			転送横幅
 *	@param[in]		nHeight			転送縦幅
 *	@return			なし
 *	@par			description
 *					
 */
#if defined(RASPBERRY_PI)
#define X_DISP_OFFSET 0
#define Y_DISP_OFFSET 0
#else
#define X_DISP_OFFSET 160
#define Y_DISP_OFFSET 100
#endif
void GPIFlushScreen( HGDRAW hDraw, GInt16 nX, GInt16 nY, GInt16 nWidth, GInt16 nHeight )
{	
	GUInt32 *pDst;
  	XImage *image;
	GUInt32 *pSrc;
	
	pSrc = (GUInt32 *)&s_framebuffer[LAYER_NUM-1][0];
	
	/*描画位置が範囲外であれば描画しない*/
	if( ( nX < 0 ) || ( nY < 0 ) ){
		return;
	}

	image->format			= ZPixmap;
	image->width			= 800;
	image->height			= 480;
	image->xoffset			= 0; 
	image->byte_order		= LSBFirst;
	image->bitmap_bit_order	= LSBFirst;
	image->bits_per_pixel	= 32;
	image->bytes_per_line	= 3200;
	image->bitmap_unit		= 32;
	image->bitmap_pad		= 32;
	image->depth			= 24;
	image->data = pSrc;
	
	XPutImage( s_pDisplay, s_displayWindow, s_gc, image, 0, 0, 0, 0, 800, 480 );
	XFlush( s_pDisplay );

	return;
}
	
	
/*---------------------------------------------------------------------------
     CheckEventProc
---------------------------------------------------------------------------*/
/*!
 *	@brief			実機の操作イベント監視用スレッド
 *	@param			なし
 *	@return			
 *	@par			description
 *					
 */
static void* CheckEventProc( void* args )
{
	XEvent xevent;
	GUInt32 x = 0;
	GUInt32 y = 0;
	GUInt32 param = 0;
	KeySym key;
	char strbuf[10];
	
	while(1){
		while(XPending(s_pDisplay)){
			XLockDisplay(s_pDisplay);
			XNextEvent(s_pDisplay, &xevent);
			XUnlockDisplay(s_pDisplay);
						
			switch(xevent.type){
			case MotionNotify:
				x = xevent.xbutton.x;
				y = xevent.xbutton.y;
				y = y << 16;
				param = x | y;
				
				GESetEvent( GECreateEventMessage( GM_MOUSEMOVE, NULL, 0, param ), 0 );
				break;
			
			case ButtonPress:
				x = xevent.xbutton.x;
				y = xevent.xbutton.y;
				y = y << 16;
				param = x | y;
				
				if (xevent.xbutton.button == 1) {//左クリック
					GESetEvent( GECreateEventMessage( GM_LBUTTONPRESS, NULL, 0, param ), 0 );
				}
				else if(xevent.xbutton.button == 3){//右クリック
					GESetEvent( GECreateEventMessage( GM_RBUTTONPRESS, NULL, 0, param ), 0 );
				}
				break;
			
			case ButtonRelease :
				x = xevent.xbutton.x;
				y = xevent.xbutton.y;
				y = y << 16;
				param = x | y;
			
				if (xevent.xbutton.button == 1) {//左クリック
					GESetEvent( GECreateEventMessage( GM_LBUTTONRELEASE, NULL, 0, param ), 0 );
				}
				else if(xevent.xbutton.button == 3){//右クリック
					GESetEvent( GECreateEventMessage( GM_RBUTTONRELEASE, NULL, 0, param ), 0 );
				}
				break;
			
			case KeyPress:
				key = XKeycodeToKeysym(s_pDisplay, xevent.xkey.keycode, 0);

				/* Escキー押下の場合、終了 */
				if (key == XK_Escape){
					XDestroyWindow(s_pDisplay, s_displayWindow);
					exit(0);
				}

				/* キーコード変換 */
				param = ConvertKeycode(key);
				GESetEvent( GECreateEventMessage( GM_KEYPRESS, NULL, param, 0), 0 );
				
				XLookupString((XKeyEvent *)&xevent, strbuf, sizeof(strbuf), &key, NULL);
				
				/* 入力が文字の場合のみ文字入力イベントの発行処理 */
				if (IS_USABLE_CHAR_CODE(key)){
					GESetEvent( GECreateEventMessage( GM_CHAR, NULL, key, 0 ), 0 );
				}
				
				break;

			case KeyRelease:
				key = XKeycodeToKeysym(s_pDisplay, xevent.xkey.keycode, 0);

				/* キーコード変換 */
				param = ConvertKeycode(key);
				GESetEvent( GECreateEventMessage( GM_KEYRELEASE, NULL, param, 0), 0 );
				break;
			
			default:
				break;
			}
		}
	}

	return NULL;
}

/*---------------------------------------------------------------------------
     ConvertKeycode
---------------------------------------------------------------------------*/
/*!
 *	@brief			X11のキーコードをWindowsのキーコードに変換する
 *	@param			xKeycode	X11が取得したキーコード
 *	@return			winKeycode	Windowsのキーコード
 *	@par			description
 *					
 */
static GUInt32 ConvertKeycode( KeySym xKeycode){
	GUInt32 winKeycode = 0;
	
	/* 0 ～ 9 */
	if (xKeycode >= XK_0 && xKeycode <= XK_9){
		winKeycode = xKeycode;
	}
	/* a ～ z */
	else if (xKeycode >= XK_a && xKeycode <= XK_z){
		winKeycode = xKeycode - 32;
	}
	/* F1 ～ F24 */
	else if (xKeycode >= XK_F1 && xKeycode <= XK_F24){
		winKeycode = xKeycode - 65358;
	}
	/* ← ↑ → ↓ */
	else if (xKeycode >= XK_Left && xKeycode <= XK_Down){
		winKeycode = xKeycode - 65324;
	}			
	/* , - . / */
	else if (xKeycode >= XK_comma && xKeycode <= XK_slash){
		winKeycode = xKeycode + 144;
	}			
	/* : ; @ [ ] ^ */
	else if (xKeycode == XK_colon || xKeycode == XK_semicolon || xKeycode == XK_at || 
			 xKeycode == XK_bracketleft || xKeycode == XK_bracketright || xKeycode == XK_asciicircum){
		winKeycode = xKeycode + 128;
	}
	/* Shift */
	else if (xKeycode == XK_Shift_L || xKeycode == XK_Shift_R){
		winKeycode = 16;
	}
	/* Control */
	else if (xKeycode == XK_Control_L || xKeycode == XK_Control_R){
		winKeycode = 17;
	}
	/* Space */
	else if (xKeycode == XK_space){
		winKeycode = xKeycode;
	}
	/* Backslash */
	else if (xKeycode == XK_backslash){
		winKeycode = 226;
	}
	/* Backspace Tab Enter Escape */
	else if (xKeycode == XK_BackSpace || xKeycode == XK_Tab || xKeycode == XK_Return || xKeycode == XK_Escape){
		winKeycode = xKeycode - 65280;
	}
	/* Insert */
	else if (xKeycode == XK_Insert){
		winKeycode = 45;
	}
	/* Delete */
	else if (xKeycode == XK_Delete){
		winKeycode = 46;
	}
	
	return winKeycode;
}

/*---------------------------------------------------------------------------
     gpiInitTarget
---------------------------------------------------------------------------*/
/*!
 *	@brief			実機依存環境の取得
 *	@param			なし
 *	@return			G_FALSE	処理失敗
 *	@return			G_TRUE	処理成功
 *	@par			description
 *					
 */
static GInt16 gpiInitTarget( void )
{
	int xscreen;
	XSetWindowAttributes attr;
    GInt32 nResult;
	windowStatus winStatus;
	Atom property;

	//Xサーバーに接続する
	s_pDisplay = XOpenDisplay( NULL );
	
	if(s_pDisplay < 0){ 
    	/* 初期化失敗 */
		printf( "frame buffer device s_pDisplay open failed. [%d]\n", errno);
		
		return G_FALSE;
	}
	
    xscreen = DefaultScreen(s_pDisplay);
	
	//ウインドウの作成
	s_displayWindow = XCreateSimpleWindow(s_pDisplay, RootWindow(s_pDisplay, xscreen),
						0, 0, 800, 480,//ウインドウのサイズ
						1,BlackPixel(s_pDisplay, xscreen),//枠の設定
						WhitePixel(s_pDisplay, xscreen));//背景色の色番号
	
	//ウィンドウの内容を記憶
	attr.backing_store = WhenMapped;
	XChangeWindowAttributes( s_pDisplay, s_displayWindow, CWBackingStore, &attr); 

	//ウインドウ名の設定
	XStoreName(s_pDisplay, s_displayWindow, "AIRKit");
	XSetIconName(s_pDisplay, s_displayWindow, "AIRKit");
	
	//グラフィックコンテキストを取得
	s_gc = XCreateGC(s_pDisplay, RootWindow( s_pDisplay, xscreen ), 0, 0); 
	
	//イベントマスクを登録
	XSelectInput(s_pDisplay, s_displayWindow,
		ButtonPressMask |
		ExposureMask |
		ButtonReleaseMask |
		ButtonMotionMask | 
		KeyPressMask |
		KeyReleaseMask |
		PointerMotionMask
	); 

	/*フルスクリーン化*/
	Atom wm_state, state_fs;
	wm_state = XInternAtom (s_pDisplay, "_NET_WM_STATE", False);
	state_fs = XInternAtom (s_pDisplay, "_NET_WM_STATE_FULLSCREEN", False);
	XChangeProperty (s_pDisplay, s_displayWindow, wm_state, XA_ATOM, 32, PropModeReplace, (unsigned char *) &state_fs, 1);
	
	//マップして表示
	XMapWindow(s_pDisplay, s_displayWindow);
	XFlush(s_pDisplay);
    
	/* イベント監視用スレッド作成 */
	nResult = pthread_create(&checkEventThread, NULL, CheckEventProc, NULL);
	if(nResult != 0) {
		perror("pthread_create(CheckEventProc)");
	}
	
	return G_TRUE;
}

/*---------------------------------------------------------------------------
     gpiCreateLayer
---------------------------------------------------------------------------*/
/*!
 *	@brief			レイヤ情報の初期化
 *	@param			なし
 *	@return			G_FALSE	処理失敗
 *	@return			G_TRUE	処理成功
 *	@par			description
 *					
 */
static GInt16 gpiInitLayer( void )
{
	int i = 0;
	
	/* まずは初期化 */
	for(i = 0; i < LAYER_NUM; i++) {
		s_pLayerBuffer[i] = NULL;
		s_pLayerAlphaPlane[i] = NULL;
		memset(&s_guData[i], 0, sizeof(GPIUserData));	/* ユーザデータ */
#ifndef	_GPI_SUPPORT_LAYER
		/* レイヤー未対応の場合には無条件にアクティブにする */
		s_guData[i].nActiveLayer = 1;
#endif	/* _GPI_SUPPORT_LAYER */
	}
		
		
	/* VRAM情報構造体の初期化 */
	for ( i = 0; i < LAYER_NUM; i++ ){
		
		s_gvVram[i].nType				= i;
		s_gvVram[i].nWidth				= DISPLAY_WIDTH;					/* レイヤ横幅 */
		s_gvVram[i].nHeight				= DISPLAY_HEIGHT;					/* レイヤ高さ */
		s_gvVram[i].nBitsPerPixel		= BIT_PER_PIXEL;					/**/
		s_gvVram[i].nBytesPerLine		= DISPLAY_WIDTH * BYTE_PER_PIXEL;	/**/
		s_gvVram[i].pcFrameBuffer		= (GInt8 *)&s_framebuffer[i][0];	/* フレームバッファ */
		s_gvVram[i].ucColorMode			= 0x00;								/* 色環境設定 */
		s_gvVram[i].gcRedMask			= 0x00FF0000;						/* ダイレクトカラー時のR使用ビット */
		s_gvVram[i].gcGreenMask			= 0x0000FF00;						/* ダイレクトカラー時のG使用ビット */
		s_gvVram[i].gcBlueMask			= 0x000000FF;						/* ダイレクトカラー時のB使用ビット */
		s_gvVram[i].nAlphaBytesPerLine	= 0;								/* 1ラインあたりのバイト数 */
		s_gvVram[i].nAlphaBitsPerPixel	= 8;								/* 1ピクセルあたりのα値ビット数 */
		s_gvVram[i].pcAlphaFrameBuffer	= NULL;								/* アニメーション用フレームバッファ */
		
		/* プラットフォーム依存部		*/
		s_gvVram[i].pvData = (void *)&s_guData[i];

		/* ファンクションテーブル設定	*/
		memset( &s_gvVram[i].tFunctionTable, 0x00, sizeof(GUIFunctionTable));
		s_gvVram[i].tFunctionTable.fpGPIPlotPixel	 	= (void (*)(void*,void*,GInt16,GInt16,GColor,GInt16))GPIPlotPixel;

		s_gvVram[i].tFunctionTable.fpGPIPlotPixels	 		= (void (*)(void*,void*,GInt16,GInt16,GColor,GInt16,GInt16))GPIPlotPixels;
		s_gvVram[i].tFunctionTable.fpGPIPlotPixelAlpha		= (void (*)(void*, void*, GInt16, GInt16, GColor, GInt16, GUInt8))GPIPlotPixelAlpha;
		s_gvVram[i].tFunctionTable.fpGPIFlushScreen	 		= (void (*)(void *,GInt16,GInt16,GInt16,GInt16))GPIFlushScreen;
		s_gvVram[i].tFunctionTable.fpGPIFillRect			= (GInt16 (*)(void*, void*, GInt16, GInt16, GInt16, GInt16, GColor, GInt16))GPIFillRect;
		s_gvVram[i].tFunctionTable.fpGPIPlotLine			= (GInt16 (*)(void*, void*, GInt16, GInt16, GInt16, GInt16, GColor, GInt16))GPIPlotLine;
		s_gvVram[i].tFunctionTable.fpGPIFillPolygon	 		= NULL;/*(GInt16 (*)(void*, void*, GPoly*, GUInt32, GInt16, GRect))GPIFillPolygon;*/
		s_gvVram[i].tFunctionTable.fpGPIDrawChar			= NULL;//(void (*)(void*, GFontPattern*, GInt16, GInt16, GInt16, GInt16, GInt16, GInt16))GPIDrawChar;
		s_gvVram[i].tFunctionTable.fpGPIDrawString	 		= NULL;/*(void (*)(void *,GTCHAR *,GInt16,GInt16,GRect *))GPIDrawString;*/
		s_gvVram[i].tFunctionTable.fpGPIDrawPixelmap		= (GInt16 (*)(void*, GRFHeader*, GUInt8*, GInt16, GInt16, GInt16, GInt16, GInt16, GInt16))GPIDrawPixelmap;
		s_gvVram[i].tFunctionTable.fpGPIGetPixel			= NULL;/*(GUInt32 (*)(void*, void*, GInt16, GInt16));*/
		s_gvVram[i].tFunctionTable.fpGPIMoveBlock	 		= NULL;/*(void (*)(void*, void*, GInt16, GInt16, GInt16, GInt16, void*, GInt16, GInt16, GInt16));*/
		s_gvVram[i].tFunctionTable.fpGPISetPalette	 		= (void (*)(void*, GInt16, GInt16, GColor *))GPISetPalette;
		s_gvVram[i].tFunctionTable.fpGPIGetPalette	 		= (void (*)(void*, GInt16, GInt16, GColor *))GPIGetPalette;
		s_gvVram[i].tFunctionTable.fpGPISetLayerParam 		= NULL;/*(GInt16 (*)(void*, void*, GLayer*));*/
		s_gvVram[i].tFunctionTable.fpGPIGetLayerParam 		= NULL;/*(GInt16 (*)(void*, void*, GLayer*));*/
		// s_gvVram[i].tFunctionTable.fpGPIPlotPixelAlphaChar	= (void (*)(void *,GInt16,GInt16,GColor,GInt16,GUInt8,GUInt8))GPIPlotPixelAlphaChar;
	}
	return G_TRUE;
}

/*
 *	<summary>		:	指定領域のYUVカラーをRGBカラーに変換する
 *
 *	<parameter>		:	(i)unsigned short resourceID - 置き換えるイメージリソースID
 *						(i)void *imgData		     - 置き換えるイメージデータ
 *
 *	<return>		:	!=NULL	置き換えたイメージリソースヘッダ
 *						=NULL	エラー
 *
 *	<description>	:	指定されたイメージリソース情報を置き換える
 *
 */

typedef struct _GRFHeaderTransEx{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	short reserved;			/* Reserved			*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */
	unsigned long gcTransColor;	/* Transparent color */
}GRFHeaderTransEx;

void* GRCChangeImageData(unsigned short resourceID, void *imgData)
{
	void *retAddr = NULL;
	GImage *img = NULL;
	
	if ((0 < resourceID) && (imgData != NULL)) {
		img = GRCLoadImage(resourceID);

		if ((NULL != img) && (NULL != img->pImage)) {
			/*置換元データ種別判別*/
			if ((GRF_TYPE_DDBRLE_TRANS == ((GRFHeaderTransEx*)imgData)->nType) || (GRF_TYPE_DDB_TRANS == ((GRFHeaderTransEx*)imgData)->nType)) {
				if ((GRF_TYPE_DDBRLE_TRANS == img->pImage->nType) || (GRF_TYPE_DDB_TRANS == img->pImage->nType)) {
					((GRFHeaderTrans*)(img->pImage))->gcTransColor = ((GRFHeaderTransEx*)imgData)->gcTransColor;
				}
			}

			img->pImage->nType = ((GRFHeaderTransEx*)imgData)->nType;						/*Image type.*/
			img->pImage->nWidth = ((GRFHeaderTransEx*)imgData)->nWidth;						/*Width pixels.*/
			img->pImage->nHeight = ((GRFHeaderTransEx*)imgData)->nHeight;					/*Height pixels.*/
			img->pImage->nBpp = ((GRFHeaderTransEx*)imgData)->nBpp;							/*Bitsperpixel.*/
			img->pImage->nStatus = ((GRFHeaderTransEx*)imgData)->nStatus;					/*Image Status.*/
			img->pImage->lSize = ((GRFHeaderTransEx*)imgData)->lSize;						/*Size.*/
			img->pImage->pData = (((unsigned char*)imgData) + sizeof(GRFHeaderTransEx));	/*ImageData.*/
		
			/*戻り値（置き換えたヘッダ情報）設定*/
			retAddr = (void*)(img->pImage);
#ifdef __GCOMM_SERVER__
#ifdef __OUTPUT_RESOURCE__
			GCommSendOutputResource(resourceID,img);
#endif /*__OUTPUT_RESOURCE__*/
#endif /*__GCOMM_SERVER__*/
		}
	}

	return retAddr;
}

#ifdef __cplusplus
}
#endif /*#ifdef __cplusplus*/


