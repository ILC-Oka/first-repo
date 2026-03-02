/******************************************************************************/
/*! 
 *	@mainpage
 *		GPI for Armadillo-840 <BR>
 */
/******************************************************************************/
/*! 
 *	@file		gpidefine.h
 *	@brief		GPI関連の共通宣言/定義用ヘッダファイル
 *	@author		ILC
 *	@data		2014/04/22
 *	@par		Copyright(c) 2014 
 *				International Laboratory Corporation. All rights reserved.
*******************************************************************************
 *	@par		History
 *				- 2014/04/22
 *					-# 新規作成
 */
/*****************************************************************************/
#ifndef	_GPIDEFINE_H
#define	_GPIDEFINE_H

#include "genifa.h"


/*---------------------------------------------
	デバッグログ出力マクロ
  ---------------------------------------------*/
#ifdef WIN32
#define GPI_DBG_LOG1(format)		OutputDebugString( _T(format) )
#define GPI_DBG_LOG2(format,a)		{ TCHAR _tmpOutStr[256]; wsprintf(_tmpOutStr,_T(format),a); OutputDebugString(_tmpOutStr); }
#define GPI_DBG_LOG3(format,a,b)	{ TCHAR _tmpOutStr[256]; wsprintf(_tmpOutStr,_T(format),a,b); OutputDebugString(_tmpOutStr); }
#else
#define GPI_DBG_LOG1(format)		printf( format )
#define GPI_DBG_LOG2(format,a)		printf( format,a )
#define GPI_DBG_LOG3(format,a,b)	printf( format,a,b )
#endif

/*---------------------------------------------
	構造体定義
  ---------------------------------------------*/
/*****************************************************************************/
/*! VRAM構造体内のプラットフォーム依存部 */
typedef struct _GPIUserData {
	GColor	color;				/*!< 描画色								*/
	unsigned char*	pBuf;				/*!< 次回描画位置						*/
	short	nDrawingMode;		/*!< 描画モード							*/
	short	nActiveLayer;		/*!< レイヤ状態(0:未使用, 0以外:使用)	*/
	GLayer	glLayerParam;		/*!< レイヤー情報						*/
	GColor	gcTransparentColor;	/*!< 透過色								*/
	unsigned char	ucWindowAnima;		/*!< ウィンドウアニメフラグ				*/
} GPIUserData;

/*****************************************************************************/
/*! 色環境情報 */
#ifdef WIN32
typedef struct {
	TCHAR	szRGB[16];
	int		nBitCount;
	DWORD	dwBitFields[3];		/*!< ビットフィールド指定 */
	BYTE	byRShift[3];		/*!< ビットフィールド指定 */
	BYTE	byLShift[3];		/*!< ビットフィールド指定 */
} RGBPATTERN;
#endif

/*---------------------------------------------
	定数定義
  ---------------------------------------------*/
/* スクリーン構成 */
#define	LAYER_NUM		1				/*!< レイヤ数				*/
#if defined(RASPBERRY_PI)
#define	DISPLAY_WIDTH	(800)			/*!< スクリーンの幅			*/
#define DISPLAY_HEIGHT 	(480)			/*!< スクリーンの高さ		*/
#else
#define	DISPLAY_WIDTH	(800)			/*!< スクリーンの幅			*/
#define DISPLAY_HEIGHT 	(480)			/*!< スクリーンの高さ		*/
#endif
#define BIT_PER_PIXEL	32				/*!< PixelあたりのBIT数		*/
#define BIT_PER_BYTE	8				/*!< ByteあたりのBIT数		*/
#define BYTE_PER_PIXEL	4				/*!< PixelあたりのBYTE数	*/
#define IMAGE_DATASIZE_PER_PIXEL	3	/*!< PixelあたりのBYTE数	*/


/*****************************************************************************/
/* α値がとり得る値の範囲 */
#define	ALPHA_RANGE_LOW		  0			/*!< 透過		*/
#define	ALPHA_RANGE_HIGH	100			/*!< 非透過		*/
#define CHAR_ALPHA_RANGE_HIGH 3


/*! α値範囲 */
#define ALPHA_VAL_MAX  255
/*! α値のビット数 */
#define ALPHA_BIT_SIZE  8
/*! COLORREFでα値保存箇所 */
#define ALPHA_VAL_POS  0xff000000

/*****************************************************************************/
/* 簡単なマクロ */
#define MIN(x,y) (((x) < (y))? (x): (y))
#define MAX(x,y) (((x) > (y))? (x): (y))
#define	SWAP(x, y) {\
	GInt32		z;\
	z = x;\
	x = y;\
	y = z;\
}\

/* 線パターンMAX数 */
#define	MAX_LINEDASH_PATTRN	65

/*---------------------------------------------
	インライン関数(マクロ)定義
  ---------------------------------------------*/
/*!
 *	@brief			フレームバッファ上のポインタを算出する
 *	@param[in,out]	pBuff			フレームバッファの先頭アドレス
 *	@param[in]		nX				フレームバッファ上のX座標位置
 *	@param[in]		nY				フレームバッファ上のY座標位置
 *	@param[in]		nBPP			１ピクセルのバイト数
 *	@param[in]		nBPL			１ラスタのバイト数
 *	@return			なし
 * 	@par			description
 *					nX, nYで指定された座標のポインタが算出される
 */
#define	GET_FB_POINTER(pBuff, nX, nY, nBPP, nBPL)\
	((unsigned char *)(pBuff)) + ((nY) * (nBPL)) + ((nX) * (nBPP))

/*!
 *	@brief			フレームバッファから色を取得する
 *	@param[in]		pcBuff			フレームバッファ上のポインタ
 *	@param[in]		nBitsPerPixel	１ピクセルのビット数
 *	@param[out]		gcColor:		取得色の格納場所
 *	@return			なし
 * 	@par			description
 *					なし
 */
#define	GET_FB_TO_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファから背景色を取得 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			(gcColor) = (GColor)*((unsigned char *)(pcBuff));\
			break;\
		case 16:	/* 16BPP */\
			(gcColor) = (GColor)*((GUInt16 *)(pcBuff));\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)&(gcColor))[0] = ((unsigned char *)(pcBuff))[0];	/*R*/\
			((unsigned char *)&(gcColor))[1] = ((unsigned char *)(pcBuff))[1];	/*G*/\
			((unsigned char *)&(gcColor))[2] = ((unsigned char *)(pcBuff))[2];	/*B*/\
			((unsigned char *)&(gcColor))[3] = 0;\
			break;\
		case 32:	/* 32BPP */\
			((unsigned char *)&(gcColor))[0] = ((unsigned char *)(pcBuff))[0];	/*R*/\
			((unsigned char *)&(gcColor))[1] = ((unsigned char *)(pcBuff))[1];	/*G*/\
			((unsigned char *)&(gcColor))[2] = ((unsigned char *)(pcBuff))[2];	/*B*/\
			((unsigned char *)&(gcColor))[3] = ((unsigned char *)(pcBuff))[3];\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*!
 *	@brief			フレームバッファに色を設定する
 *	@param[out]		pcBuff			フレームバッファ上のポインタ
 *	@param[in]		nBitsPerPixel	１ピクセルのビット数
 *	@param[in]		gcColor			カラー
 *	@return			なし
 * 	@par			description
 *					なし
 */
#define	SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) = (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((GUInt16 *)(pcBuff)) = (GUInt16)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] = ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] = ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] = ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		case 32:	/* 32BPP */\
			((unsigned char *)&(gcColor))[2] = ((unsigned char *)(pcBuff))[2];	/*R*/\
			((unsigned char *)&(gcColor))[1] = ((unsigned char *)(pcBuff))[1];	/*G*/\
			((unsigned char *)&(gcColor))[0] = ((unsigned char *)(pcBuff))[0];	/*B*/\
			((unsigned char *)&(gcColor))[3] = ((unsigned char *)(pcBuff))[3];\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*!
 *	@brief			フレームバッファの内容と色をAND演算する
 *	@param[out]		pcBuff			フレームバッファ上のポインタ
 *	@param[in]		nBitsPerPixel	１ピクセルのビット数
 *	@param[in]		gcColor			カラー
 *	@return			なし
 * 	@par			description
 *					なし
 */
#define	COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) &= (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((GUInt16 *)(pcBuff)) &= (GUInt16)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] &= ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] &= ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] &= ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*!
 *	@brief			フレームバッファの内容と色をOR演算する
 *	@param[out]		pcBuff			フレームバッファ上のポインタ
 *	@param[in]		nBitsPerPixel	１ピクセルのビット数
 *	@param[in]		gcColor			カラー
 *	@return			なし
 * 	@par			description
 *					なし
 */
#define	COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) |= (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((GUInt16 *)(pcBuff)) |= (GUInt16)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] |= ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] |= ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] |= ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*!
 *	@brief			フレームバッファの内容と色をXOR演算する
 *	@param[out]		pcBuff			フレームバッファ上のポインタ
 *	@param[in]		nBitsPerPixel	１ピクセルのビット数
 *	@param[in]		gcColor			カラー
 *	@return			なし
 * 	@par			description
 *					なし
 */
#define	COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) ^= (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((GUInt16 *)(pcBuff)) ^= (GUInt16)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] ^= ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] ^= ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] ^= ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\
	
/*!
 *	@brief			表示可能な文字かどうか判定する
 *	@param[in]		入力キーコード

 */
#define IS_USABLE_CHAR_CODE(key) (key >= 0x0020 && key <= 0x00ff)

/*
	外部変数(for gpiex)
 */
/*****************************************************************************/
/* プロトタイプ宣言(gpifillrect.c) */
void	GPIPlotPixel(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode);
void	GPIPlotPixels(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt);
short	GPIPlotLine(HGDRAW hDraw, HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode);
short	GPIFillRect(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, short nWidth, short nHeight, GColor gcColor, short nDrawingMode);

/*****************************************************************************/
/* プロトタイプ宣言(gpidrawpixelmap.c) */
short	GPIDrawPixelmap(HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nXoffset, short nYoffset, short nXmin, short nYmin, short nXmax, short nYmax);

/*****************************************************************************/
/* プロトタイプ宣言(gpidrawchar.c)...文字描画 */
void	GPIDrawChar(HGDRAW hDraw, GFontPattern *pgfpPattern, short x0,short y0, short startcol, short ncols, short startrow, short nrows);

/*****************************************************************************/
/* プロトタイプ宣言(gpiDrawString.c)...文字列描画 */
void GPIDrawString(HGDRAW hDraw, GTCHAR *pszString, short nX, short nY, GRect *pgrBounds);

#endif/*_GPIDEFINE_H*/

