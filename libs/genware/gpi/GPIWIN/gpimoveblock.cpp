/*
 * $(s)
 * ファイル名
 *			gpimoveblock.cpp
 *
 * 機能
 *			描画に関連するGPI関数群(拡張部)
 *
 * 主関数
 *			GPIMoveBlock()			- ブロック転送
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- 新規作成
 *
 */
#include <windows.h>

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

#include "genifa.h"
#include "gpidefine.h"

//-----------------------------------------------
// GPIMoveBlock用定義
#define GBITBLT_TYPE1	0	// 左上からコピー
#define GBITBLT_TYPE2	1	// 左下からコピー
#define GBITBLT_TYPE3	2	// 右上からコピー

//-----------------------------------------------
// 外部変数
extern BOOL		s_bSecondaryDraw;

//-----------------------------------------------
// 内部関数定義
static short GPICheckSameMask(HGVRAM pSrc, HGVRAM pDest);				//
static void GPIMoveBlockSame(short nType, HGDRAW hDraw,					//
							 HGVRAM hSrc , short nSrcX , short nSrcY , short nWidth, short nHeight, 
							 HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode);
static void GPIMoveBlockDiff(short nType, HGDRAW hDraw,					//
							 HGVRAM hSrc , short nSrcX , short nSrcY , short nWidth, short nHeight, 
							 HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode);

/*
 *	<summary>		:	ブロック転送
 *
 *	<parameter>		:	
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 *
 */
void GPIMoveBlock(HGDRAW hDraw,
				  HGVRAM hSrc , short nSrcX , short nSrcY , short nWidth, short nHeight,
				  HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode)
{
	short		nType;
	GVram *		pGSrcvram;
	GVram *		pGDestvram;

	pGSrcvram  = (GVram *)hSrc;
	pGDestvram = (GVram *)hDest;

	/* 同じVRAMへのコピーか */
	if(pGSrcvram == pGDestvram) {
		if((nSrcX == nDestX) && (nSrcY == nDestY)) {
			return;/* 重なっている場合はコピーしない */
		}

		if(nSrcY > nDestY) {
			nType = GBITBLT_TYPE1;
		} else if(nSrcY < nDestY) {
			nType = GBITBLT_TYPE2;
		} else if(nSrcX > nDestX) {
			nType = GBITBLT_TYPE1;
		} else if(nSrcX < nDestX) {
			nType = GBITBLT_TYPE3;
		}
	} else {
		nType = GBITBLT_TYPE1;
	}

	/* BPP */
	if(pGSrcvram->nBitsPerPixel !=  8 &&
	   pGSrcvram->nBitsPerPixel != 16 &&
	   pGSrcvram->nBitsPerPixel != 24 &&
	   pGSrcvram->nBitsPerPixel != 32) {
		return;
	}

	if(pGDestvram->nBitsPerPixel !=  8 &&
	   pGDestvram->nBitsPerPixel != 16 &&
	   pGDestvram->nBitsPerPixel != 24 &&
	   pGDestvram->nBitsPerPixel != 32) {
		return;
	}

	if((pGDestvram->nBitsPerPixel == pGSrcvram->nBitsPerPixel) &&
							GPICheckSameMask(pGSrcvram, pGDestvram) == TRUE) {
		GPIMoveBlockSame(nType, hDraw, hSrc , nSrcX , nSrcY , nWidth, nHeight,
									   hDest, nDestX, nDestY, nDrawingMode);
	} else {
		GPIMoveBlockDiff(nType, hDraw, hSrc , nSrcX , nSrcY , nWidth, nHeight,
									   hDest, nDestX, nDestY, nDrawingMode);
	}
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
static short GPICheckSameMask( HGVRAM pSrc, HGVRAM pDest )
{
	if( pSrc->gcRedMask != pDest->gcRedMask ) return FALSE;
	if( pSrc->gcGreenMask != pDest->gcGreenMask ) return FALSE;
	if( pSrc->gcBlueMask != pDest->gcBlueMask ) return FALSE;
	return TRUE;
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
static void GPIMoveBlockSame( short nType,
					HGDRAW hDraw,
					HGVRAM hSrc,
					short nSrcX,
					short nSrcY,
					short nWidth,
					short nHeight,
					HGVRAM hDest,
					short nDestX,
					short nDestY,
					short nDrawingMode
				  )
{
	short y,x,ps;
	long lCopyWidth;
	char *pSrc;
	char *pPastSrc;
	long lSrcWidth;
	char *pDst;
	char *pPastDst;
	long lDstWidth;
	GVram *pGSrcvram;
	GVram *pGDestvram;
	long lSrcIncY;
	long lDstIncY;
	long lSrcIncX;
	long lDstIncX;
	short nSrcPixelSize;
	short nDestPixelSize;

	pGSrcvram = (GVram*)hSrc;
	pGDestvram = (GVram*)hDest;

	nSrcPixelSize = pGSrcvram->nBitsPerPixel / 8;
	nDestPixelSize = nSrcPixelSize;

	lSrcWidth = pGSrcvram->nWidth * nSrcPixelSize;
	pSrc = pGSrcvram->pcFrameBuffer + (nSrcY*lSrcWidth) + nSrcX*nSrcPixelSize;
	lDstWidth = pGDestvram->nWidth * nDestPixelSize;
	pDst = pGDestvram->pcFrameBuffer + (nDestY*lDstWidth) + nDestX*nDestPixelSize;

	lCopyWidth = nWidth * nSrcPixelSize;

	switch( nType ){
	default:
	case GBITBLT_TYPE1:
		pPastSrc = pSrc;
		pPastDst = pDst;
		lSrcIncY = lSrcWidth;
		lDstIncY = lDstWidth;
		lSrcIncX = nSrcPixelSize;
		lDstIncX = nDestPixelSize;
		break;
	case GBITBLT_TYPE3:
		/* 右からコピー */
		pSrc = pSrc + (nWidth-1)*nSrcPixelSize;
		pDst = pDst + (nWidth-1)*nDestPixelSize;
		pPastSrc = pSrc;
		pPastDst = pDst;
		lSrcIncY = lSrcWidth;
		lDstIncY = lDstWidth;
		lSrcIncX = -nSrcPixelSize;
		lDstIncX = -nDestPixelSize;
		break;
	case GBITBLT_TYPE2:
		/* 下からコピー */
		pSrc = pSrc + lSrcWidth * (nHeight-1);
		pDst = pDst + lDstWidth * (nHeight-1);
		pPastSrc = pSrc;
		pPastDst = pDst;
		/* １ラインずつデクリメントする */
		lSrcIncY = -lSrcWidth;
		lDstIncY = -lDstWidth;
		lSrcIncX = nSrcPixelSize;
		lDstIncX = nDestPixelSize;
		break;
	}
	for( y=0; y<nHeight; y++ ){
		/* コピー */
/*		memmove( pDst, pSrc, lCopyWidth ); */
		for( x=0; x<nWidth; x++ ){
			switch( nDrawingMode ){
			case GRASTER_OPERATION_REPLACE:
			memcpy( pDst, pSrc, nSrcPixelSize );/* 24bitコピー */
				break;
			case GRASTER_OPERATION_AND:
				for( ps=0; ps<nSrcPixelSize; ps++ ){
					pDst[ps] &= pSrc[ps];
				}
				break;
			case GRASTER_OPERATION_OR:
				for( ps=0; ps<nSrcPixelSize; ps++ ){
					pDst[ps] |= pSrc[ps];
				}
				break;
			case GRASTER_OPERATION_XOR:
				for( ps=0; ps<nSrcPixelSize; ps++ ){
					pDst[ps] ^= pSrc[ps];
				}
				break;
			}
			pSrc += lSrcIncX;
			pDst += lDstIncX;
		}

		/* 次のラインへ */
		pPastSrc = pSrc = pPastSrc + lSrcIncY;
		pPastDst = pDst = pPastDst + lDstIncY;
	}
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
static void GPIMoveBlockDiff( short nType,
					HGDRAW hDraw,
					HGVRAM hSrc,
					short nSrcX,
					short nSrcY,
					short nWidth,
					short nHeight,
					HGVRAM hDest,
					short nDestX,
					short nDestY,
					short nDrawingMode
				  )
{
	short y,x,ps;
	long lCopyWidth;
	char *pSrc;
	char *pPastSrc;
	long lSrcWidth;
	char *pDst;
	char *pPastDst;
	long lDstWidth;
	GVram *pGSrcvram;
	GVram *pGDestvram;
	long lSrcIncY;
	long lDstIncY;
	long lSrcIncX;
	long lDstIncX;
	short nSrcPixelSize;
	short nDestPixelSize;
	unsigned long lColor;
	unsigned char *pColor;
	GDraw *pgdDraw;
	// α>>
	unsigned char *pSrcAlpha;
	unsigned char *pPastSrcAlpha;
	long lSrcWidthAlpha;
//	unsigned char *pDstAlpha;
//	unsigned char *pPastDstAlpha;
//	long lDstWidthAlpha;
	long lSrcIncYAlpha;
//	long lDstIncYAlpha;
	long lSrcIncXAlpha;
//	long lDstIncXAlpha;
	unsigned char Alpha;
	unsigned char AlphaDst;
	GColor gcRedDst,gcGreenDst,gcBlueDst;
	// α<<

	GColor gcRed,gcGreen,gcBlue;
	char cRedShiftSrc,cGreenShiftSrc,cBlueShiftSrc;
	GColor gcRedMLBSrc,gcGreenMLBSrc,gcBlueMLBSrc;
	GColor gcRedFillSrc,gcGreenFillSrc,gcBlueFillSrc;
	char cRedShiftDest,cGreenShiftDest,cBlueShiftDest;
	GColor gcRedMLBDest,gcGreenMLBDest,gcBlueMLBDest;
	GColor gcRedFillDest,gcGreenFillDest,gcBlueFillDest;

	pGSrcvram = (GVram*)hSrc;
	pGDestvram = (GVram*)hDest;
	pgdDraw = (GDraw*)hDraw;

	nSrcPixelSize = pGSrcvram->nBitsPerPixel / 8;
	nDestPixelSize = pGDestvram->nBitsPerPixel / 8;

	lSrcWidth = pGSrcvram->nWidth * nSrcPixelSize;
	pSrc = pGSrcvram->pcFrameBuffer + (nSrcY*lSrcWidth) + nSrcX*nSrcPixelSize;

	lDstWidth = pGDestvram->nWidth * nDestPixelSize;
	pDst = pGDestvram->pcFrameBuffer + (nDestY*lDstWidth) + nDestX*nDestPixelSize;
	// α>>
	lSrcWidthAlpha = pGSrcvram->nWidth;
	pSrcAlpha = (unsigned char *)pGSrcvram->pcAlphaFrameBuffer + (nSrcY*lSrcWidthAlpha) + nSrcX;
//	lDstWidthAlpha = pGDestvram->nWidth;
//	pDstAlpha = (unsigned char *)pGDestvram->pcAlphaFrameBuffer + (nDestY*lDstWidthAlpha) + nDestX;
	// α<<

	lCopyWidth = nWidth * nSrcPixelSize;

	switch( nType ){
	default:
	case GBITBLT_TYPE1:
		pPastSrc = pSrc;
		pPastDst = pDst;
		lSrcIncY = lSrcWidth;
		lDstIncY = lDstWidth;
		lSrcIncX = nSrcPixelSize;
		lDstIncX = nDestPixelSize;
		// α>>
		pPastSrcAlpha = pSrcAlpha;
//		pPastDstAlpha = pDstAlpha;
		lSrcIncYAlpha = lSrcWidthAlpha;
//		lDstIncYAlpha = lDstWidthAlpha;
		lSrcIncXAlpha = 1;
//		lDstIncXAlpha = 1;
		// α<<
		break;
	case GBITBLT_TYPE3:
		/* 右からコピー */
		pSrc = pSrc + (nWidth-1)*nSrcPixelSize;
		pDst = pDst + (nWidth-1)*nDestPixelSize;
		pPastSrc = pSrc;
		pPastDst = pDst;
		lSrcIncY = lSrcWidth;
		lDstIncY = lDstWidth;
		lSrcIncX = -nSrcPixelSize;
		lDstIncX = -nDestPixelSize;
		// α>>
		pSrcAlpha = pSrcAlpha + (nWidth-1);
//		pDstAlpha = pDstAlpha + (nWidth-1);
		pPastSrcAlpha = pSrcAlpha;
//		pPastDstAlpha = pDstAlpha;
		lSrcIncYAlpha = lSrcWidthAlpha;
//		lDstIncYAlpha = lDstWidthAlpha;
		lSrcIncXAlpha = -1;
//		lDstIncXAlpha = -1;
		// α<<
		break;
	case GBITBLT_TYPE2:
		/* 下からコピー */
		pSrc = pSrc + lSrcWidth * (nHeight-1);
		pDst = pDst + lDstWidth * (nHeight-1);
		pPastSrc = pSrc;
		pPastDst = pDst;
		/* １ラインずつデクリメントする */
		lSrcIncY = -lSrcWidth;
		lDstIncY = -lDstWidth;
		lSrcIncX = nSrcPixelSize;
		lDstIncX = nDestPixelSize;
		// α>>
		pSrcAlpha = pSrcAlpha + lSrcWidthAlpha * (nHeight-1);
//		pDstAlpha = pDstAlpha + lDstWidthAlpha * (nHeight-1);
		pPastSrcAlpha = pSrcAlpha;
//		pPastDstAlpha = pDstAlpha;
		/* １ラインずつデクリメントする */
		lSrcIncYAlpha = -lSrcWidthAlpha;
//		lDstIncYAlpha = -lDstWidthAlpha;
		lSrcIncXAlpha = 1;
//		lDstIncXAlpha = 1;
		// α<<
		break;
	}

	// 色マスクから各種パラメータ取得
	GPIMakeColorParam( pGSrcvram->gcRedMask, &cRedShiftSrc, &gcRedMLBSrc, &gcRedFillSrc );
	GPIMakeColorParam( pGSrcvram->gcGreenMask, &cGreenShiftSrc, &gcGreenMLBSrc, &gcGreenFillSrc );
	GPIMakeColorParam( pGSrcvram->gcBlueMask, &cBlueShiftSrc, &gcBlueMLBSrc, &gcBlueFillSrc );

	// 色マスクから各種パラメータ取得
	GPIMakeColorParam( pGDestvram->gcRedMask, &cRedShiftDest, &gcRedMLBDest, &gcRedFillDest );
	GPIMakeColorParam( pGDestvram->gcGreenMask, &cGreenShiftDest, &gcGreenMLBDest, &gcGreenFillDest );
	GPIMakeColorParam( pGDestvram->gcBlueMask, &cBlueShiftDest, &gcBlueMLBDest, &gcBlueFillDest );

	for( y=0; y<nHeight; y++ ){
		/* コピー */
/*		memmove( pDst, pSrc, lCopyWidth ); */
		for( x=0; x<nWidth; x++ ){
#if 0
			if( pGSrcvram->ucColorMode == GCOLOR_INDEX_COLOR_MODE ){
				lColor = 0;
				memcpy( &lColor, &pGSrcvram->pPalette[(unsigned char)*pSrc], sizeof(GColor) );/* 24bitコピー */

				// 元の色からRGB値抽出
				gcRed = GPIGetColorValue( (long)lColor, pGSrcvram->gcRedMask, cRedShiftSrc, gcRedMLBSrc, gcRedFillSrc );
				gcGreen = GPIGetColorValue( (long)lColor, pGSrcvram->gcGreenMask, cGreenShiftSrc, gcGreenMLBSrc, gcGreenFillSrc );
				gcBlue = GPIGetColorValue( (long)lColor, pGSrcvram->gcBlueMask, cBlueShiftSrc, gcBlueMLBSrc, gcBlueFillSrc );

				// RGB値からGColor生成
				lColor =	GPISetColorValue( gcRed, pGDestvram->gcRedMask, cRedShiftDest ) |
							GPISetColorValue( gcGreen, pGDestvram->gcGreenMask, cGreenShiftDest) |
							GPISetColorValue( gcBlue, pGDestvram->gcBlueMask, cBlueShiftDest );
				pColor = (unsigned char *)&lColor;
			}
			else
			{
#endif
				lColor = 0;
				memcpy( &lColor, pSrc, nSrcPixelSize );
				
				// 元の色からRGB値抽出
				gcRed = GPIGetColorValue( (long)lColor, pGSrcvram->gcRedMask, cRedShiftSrc, gcRedMLBSrc, gcRedFillSrc );
				gcGreen = GPIGetColorValue( (long)lColor, pGSrcvram->gcGreenMask, cGreenShiftSrc, gcGreenMLBSrc, gcGreenFillSrc );
				gcBlue = GPIGetColorValue( (long)lColor, pGSrcvram->gcBlueMask, cBlueShiftSrc, gcBlueMLBSrc, gcBlueFillSrc );

				//先の色からRGB値抽出
				memcpy( &lColor, pDst, nDestPixelSize );
				gcRedDst = GPIGetColorValue( (long)lColor, pGDestvram->gcRedMask, cRedShiftDest, gcRedMLBDest, gcRedFillDest );
				gcGreenDst = GPIGetColorValue( (long)lColor, pGDestvram->gcGreenMask, cGreenShiftDest, gcGreenMLBDest, gcGreenFillDest );
				gcBlueDst = GPIGetColorValue( (long)lColor, pGDestvram->gcBlueMask, cBlueShiftDest, gcBlueMLBDest, gcBlueFillDest );

				//αブレンド
				Alpha = *pSrcAlpha;
				AlphaDst = 100 - Alpha;
				if( Alpha == 100 ){
					;
				}else if( AlphaDst == 100 ){
					gcRed = gcRedDst;
					gcGreen = gcGreenDst;
					gcBlue = gcBlueDst;
				}else{
					gcRed = gcRed*Alpha/100 + gcRedDst*AlphaDst/100;
					gcGreen = gcGreen*Alpha/100 + gcGreenDst*AlphaDst/100;
					gcBlue = gcBlue*Alpha/100 + gcBlueDst*AlphaDst/100;
				}
				// RGB値からGColor生成
				lColor =	GPISetColorValue( gcRed, pGDestvram->gcRedMask, cRedShiftDest ) |
							GPISetColorValue( gcGreen, pGDestvram->gcGreenMask, cGreenShiftDest) |
							GPISetColorValue( gcBlue, pGDestvram->gcBlueMask, cBlueShiftDest );
				pColor = (unsigned char *)&lColor;
#if 0
			}
#endif
			switch( nDrawingMode ){
			case GRASTER_OPERATION_REPLACE:
				memcpy( pDst, pColor, nDestPixelSize );
				break;
			case GRASTER_OPERATION_AND:
				for( ps=0; ps<nDestPixelSize; ps++ ){
					pDst[ps] &= pColor[ps];
				}
				break;
			case GRASTER_OPERATION_OR:
				for( ps=0; ps<nDestPixelSize; ps++ ){
					pDst[ps] |= pColor[ps];
				}
				break;
			case GRASTER_OPERATION_XOR:
				for( ps=0; ps<nDestPixelSize; ps++ ){
					pDst[ps] ^= pColor[ps];
				}
				break;
			}
			pSrc += lSrcIncX;
			pDst += lDstIncX;
			// α>>
			pSrcAlpha += lSrcIncXAlpha;
//			pDstAlpha += lDstIncXAlpha;
			// α<<
		}

		/* 次のラインへ */
		pPastSrc = pSrc = pPastSrc + lSrcIncY;
		pPastDst = pDst = pPastDst + lDstIncY;
		// α>>
		pPastSrcAlpha = pSrcAlpha = pPastSrcAlpha + lSrcIncYAlpha;
//		pPastDstAlpha = pDstAlpha = pPastDstAlpha + lDstIncYAlpha;
		// α<<
	}
}


#ifdef	__cplusplus
};
#endif//__cplusplus
