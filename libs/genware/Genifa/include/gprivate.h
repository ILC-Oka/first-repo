#ifndef _GPRIVATE_H_
#define _GPRIVATE_H_

#ifdef __cplusplus
extern "C" {
#endif

extern GPIFunctionTable gftFunctionTable;
#ifdef	WIN32
extern int	gdfEndianBig;
#endif/*WIN32*/

/*									*/
#define	PREEMPT_NON			0		/*							*/
#define	PREEMPT_PANEL		1		/*							*/
#define	PREEMPT_CONTROL		2		/*							*/
#define	REEMPT_FIGURE		3		/*							*/
#define	_PREEMPT_MODE	PREEMPT_CONTROL

/* イメージ透過色有効/無効			*/
#ifndef	GD_USE_IMAGE_TRANS
#define	GD_USE_IMAGE_TRANS		1	/* イメージの透過色を使用する*/
									/* か否かを選択するコンパイル*/
									/* オプション				 */
									/*	0:使用しない			 */
									/*	1:使用する				 */
#endif/*GD_USE_IMAGE_TRANS*/

/* イメージフィッティング有効/無効	*/
#ifndef	GD_USE_IMAGE_FITTING
#define	GD_USE_IMAGE_FITTING	0	/* イメージフィッティング機能*/
									/* を使用するか否かを選択する*/
									/* コンパイルオプション		 */
									/*	0:使用しない			 */
									/*	1:使用する				 */
#endif/*GD_USE_IMAGE_FITTING*/

/*	ラインリピート機能有効/無効		*/
#ifndef	_USE_LINE_REPEAT_
#define	_USE_LINE_REPEAT_		0	/* ラインリピート機能を使用	*/
									/* するか否を選択する		*/
									/*  0:使用しない			*/
									/*  1:使用する				*/
#endif/*_USE_LINE_REPEAT_*/

#ifndef	GRC_USE_IMAGE_CACHE
#define GRC_USE_IMAGE_CACHE     0   /* イメージキャッシュを使用 */
                                    /* するか否かを選択するコン */
                                    /* パイルオプション         */
                                    /*  0:使用しない            */
                                    /*  1:使用する              */
#endif/*GRC_USE_IMAGE_CACHE*/

#if		(_USE_MULTI_COORDINATE_ != 0)
/* 複数座標対応時の最大座標数				*/
#define	MAX_NUM_COORDINATE		2	/* 最大座標数(=2)			*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#if	GRC_USE_IMAGE_CACHE		/* イメージキャッシュを使用する */
/* イメージキャッシュバッファの画素数を指定 */
#define GRC_CACHE_WIDTH__PANEL      320 /* パネル(幅)           */
#define GRC_CACHE_HEIGHT_PANEL      240 /* 〃    (高さ)         */
#define GRC_CACHE_WIDTH__WINDOW     108 /* ウィンドウ(幅)       */
#define GRC_CACHE_HEIGHT_WINDOW      90 /* 〃        (高さ)     */
#define GRC_CACHE_WIDTH__CONTROL    160 /* コントロール(幅)     */
#define GRC_CACHE_HEIGHT_CONTROL    120 /* 〃          (高さ)   */
#define GRC_CACHE_BPP                16 /* バッファのBPP値      */

/* イメージキャッシュバッファのサイズ */
#define GRC_CACHE_SIZE_PANEL            /* パネル               */\
    (GRC_CACHE_WIDTH__PANEL   * GRC_CACHE_HEIGHT_PANEL   * (GRC_CACHE_BPP / 8))
#define GRC_CACHE_SIZE_WINDOW           /* ウィンドウ           */\
    (GRC_CACHE_WIDTH__WINDOW  * GRC_CACHE_HEIGHT_WINDOW  * (GRC_CACHE_BPP / 8))
#define GRC_CACHE_SIZE_CONTROL          /* コントロール         */\
    (GRC_CACHE_WIDTH__CONTROL * GRC_CACHE_HEIGHT_CONTROL * (GRC_CACHE_BPP / 8))

/* イメージキャッシュバッファの面数を指定 */
#define GRC_NUM_CACHE_PANEL           1 /* パネル               */
#define GRC_NUM_CACHE_WINDOW          3 /* ウィンドウ           */
#define GRC_NUM_CACHE_CONTROL        12 /* コントロール         */


/* キャッシュ情報構造体 */
typedef struct tagGRCCacheInfo {
	unsigned long	ulSerialNo;			/* シリアルNo.			*/
	unsigned int	nResourceID;		/* イメージリソースID	*/
	GRFHeader		tGRFHead;			/* GRFヘッダ情報		*/
}GRCCacheInfo;

/* イメージキャッシュ関連関数のプロトタイプ宣言 */
void	GRCInitCacheTable(void);
GImage	*GRCSearchCacheTable(unsigned short usResourceID, GImage *pImageResource, int *pfHit);
int		GRCDeleteCacheTable(unsigned short usResourceID);
int		GRCDecodeGrfDDB(GImage *pSourceImage, GImage *pDestinationImage);
int		GRCDecodeGrfDIB(GImage *pSourceImage, GImage *pDestinationImage);

#endif	/* GRC_USE_IMAGE_CACHE */

/*-------------------------------------------------------------
	画面横(X座標)ピクセル数
	GDEffectBlendMask内でブレンドマスクの拡大縮小ロジックに使用
	とりあえず現状考えられる最大値(=1280x800)としておく
	本値を最適値とすることでスタック使用量を削減可能
  -------------------------------------------------------------*/
#define	MAX_WIDTH_RESOLUTION	1280
#define	MAX_HEIGHT_RESOLUTION	 800

/*****************************************************************************/
void	GDFillPoly( HGDRAW hDraw, GPoly *pgpPolygon,
					  GColor gcFColor,GColor gcBColor, short nPatNumber, short nMode );

short	GDDrawLine( HGDRAW hDraw, GLine *pgdLine );
short	GDDrawPhysicalLine( HGDRAW hDraw, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nMode );
void	GDDrawDashLine( HGDRAW hDraw, GLine *pgdLine, GColor gcColor, short nMode );
void	GDDrawSolidLine( HGDRAW hDraw, short nX1, short nY1,
										short nX2, short nY2,
										GColor gcColor, short nMode );
void	GDDrawWideLine( HGDRAW hDraw, GLine *pgdLine, GColor gcColor, short nMode );

short	GDLineToPoly( HGDRAW hDraw, GLine *pgrLine, GPoint *pgpPoint );
void	GDDrawLineJoin( HGDRAW hDraw, short nX, short nY, GColor gcColor, short nMode );

void	GDChangeDrawFuncTable( HGDRAW hDraw );
void	GDDrawPhysicalSolidRect( HGDRAW hDraw, short nXmin, short nYmin, short nXmax, short nYmax, GColor gcColor, short nDrawingMode );
void	GDDrawPhysicalPatternRect( HGDRAW hDraw, short nXmin, short nYmin, short nXmax, short nYmax,  GColor gcForeColor, GColor gcBackColor, short nDrawingMode, char *pcPattern );
void	GDDrawPhysicalLineRect( HGDRAW hDraw, short nXmin, short nYmin, short nXmax, short nYmax, GColor gcColor, short nMode );


void	GDDrawCurve( HGDRAW hDraw, short inner_pixs,short outer_pixs,short seg);
void	GDDrawDashOval( HGDRAW hDraw, short major_a,short minor_a,GRect *r,short *xvals);
void	GDDrawNodashOval( HGDRAW hDraw, short major_a,short minor_a,GRect *r,short *xvals);
void	GDDrawPhyArc( HGDRAW hDraw, GRect *r, short major_a, short minor_a, short start, short end, GColor lnecol, GColor fcol, GColor bcol, char *pat, short mode, short pie_flg);
void	GDDrawPhyConditionalOval( HGDRAW hDraw, short major_a,short minor_a,GRect *r,GColor color,short mode);
void	GDDrawPhySolidOval( HGDRAW hDraw, short major_a,short minor_a,GRect *r,char *pat, GColor fcolor,GColor bcolor,short mode);
short	GDOvalMap( HGDRAW hDraw, short major_a,short minor_a,short **map_ptr,short *half_way);

short	GDDrawPhysicalGrf( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax );
short	GDDrawPhysicalGrfDDB( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax );
short	GDDrawPhysicalGrfDIB( HGDRAW hDraw, GRFHeaderDIB *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax );
short	GDDrawPhysicalNoClipGrf( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY );
short	GDDrawPhysicalNoClipGrfDIB( HGDRAW hDraw, GRFHeaderDIB *pGHeader, unsigned char *pData, short nX, short nY );
short	GDDrawPhysicalNoClipGrfDDB( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY );
void	GDDrawChar( HGDRAW hDraw, GFontPattern *pgfpPattern );
void	GDDrawCharPat( HGDRAW hDraw, GFontPattern *pgfpPattern,	short startcol,short ncols,	short startrow,short nrows,	short x0,short y0,short feint );
void	GDDrawScaleChar( HGDRAW hDraw, GFontPattern *pgfpPattern, short nXScale, short nYScale );
short	GDDrawPhysicalGrfDIBNoCompress( HGDRAW hDraw,  GRFHeaderDIB *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax );
short	GDDrawPhysicalGrfDDBNoCompress( HGDRAW hDraw,  GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax );
short	GDDrawPhysicalGrfNoClipDIBNoCompress( HGDRAW hDraw,  GRFHeaderDIB *pGHeader, unsigned char *pData, short nX, short nY);
GColor*	GDCreateDDBPal( HGDRAW hDraw, unsigned short usCnt, GColor* pData );

GColor	GDGetPlatformColor(HGDRAW hDraw, GColor gcColor);	/* see "gdsetforecolor.c".	*/

/* イメージフィット機能関連プロトタイプ	*/
short	GDSetFitImage(HGDRAW hDraw, short fFit);
short	GDGetFitImage(HGDRAW hDraw);
GRect	GDSetFitRect(HGDRAW hDraw, const GRect *pgrFitRect);
GRect	GDSetFilRect(HGDRAW hDraw);

/*****************************************************************************/
int		GLClipLine( GLine *pglLine, GRect *pgrRect );

void	GDSetError( HGDRAW hDraw, unsigned short usErrorCode );

long	GSqrt( long lValue );


/* 描画マクロ(フレームアニメーション用に新設)							*/
/*	-フレームアニメーション用の処理を描画関数に付加するためにマクロ化	*/
/*	-GENIFAライブラリ内の描画関数は全て以下のマクロに置き換える			*/
#define	GDMMemCopy(pDest, pSrc, nSize)\
{\
	memcpy((pDest), (pSrc), (nSize));\
}

#define	GDMMemSet(pDest, cData, nSize)\
{\
	memset((pDest), (cData), (nSize));\
}

#define	GDMZeroClear(pDest, nSize)\
{\
	memset((pDest), 0x00, (nSize));\
}

#define	GDMPlotPixel(hDraw, hVram, nX, nY, gcColor, nDrawingMode)\
{\
	unsigned char *	pPlotPositionAlpha;\
	/* 描画 */\
	if(hVram->tFunctionTable.fpGPIPlotPixel != NULL) {\
		hVram->tFunctionTable.fpGPIPlotPixel(hDraw, hVram, nX, nY, gcColor, nDrawingMode);\
	}\
	/* フレームアニメーションならばアルファプレーンも操作 */\
	if(hVram->nType == MEMORY_SCREEN) {\
		pPlotPositionAlpha = (unsigned char *)(hVram->pcAlphaFrameBuffer + (nY * hVram->nAlphaBytesPerLine + nX));\
		*pPlotPositionAlpha = 100;\
	}\
}
#define	GDMPlotPixels(hDraw, hVram, nX, nY, gcColor, nDrawingMode, nCnt)\
{\
	unsigned char *	pPlotPositionAlpha;\
	/* 描画 */\
	if(hVram->tFunctionTable.fpGPIPlotPixels != NULL) {\
		hVram->tFunctionTable.fpGPIPlotPixels(hDraw, hVram, nX, nY, gcColor, nDrawingMode, nCnt);\
	}\
	/* フレームアニメーションならばアルファプレーンも操作 */\
	if(hVram->nType == MEMORY_SCREEN) {\
		pPlotPositionAlpha = (unsigned char *)(hVram->pcAlphaFrameBuffer + (nY * hVram->nAlphaBytesPerLine + nX));\
		GDMMemSet(pPlotPositionAlpha, 100, nCnt);\
	}\
}
#define	GDMPlotNextPixel(hDraw, hVram)\
{\
	/* 描画 */\
	gftFunctionTable.fpGPIPlotNextPixel(hDraw, hVram)\
}
#define	GDMMoveBlock(hDraw, hSrc, nSrcX, nSrcY, nWidth, nHeight, hDest, nDestX, nDestY, nDrawingMode)\
{\
	if(gftFunctionTable.fpGPIMoveBlock != NULL) {\
		/* 描画 */\
		gftFunctionTable.fpGPIMoveBlock(hDraw, hSrc, nSrcX, nSrcY, nWidth, nHeight, hDest, nDestX, nDestY, nDrawingMode);\
	}\
}
#define	GDMPlotPixelAlpha(hDraw, hVram, nX, nY, gcColor, nDrawingMode, ucAlpha)\
{\
	unsigned char *	pPlotPositionAlpha;\
	if(hVram->tFunctionTable.fpGPIPlotPixelAlpha != NULL) {\
		/* 描画 */\
		hVram->tFunctionTable.fpGPIPlotPixelAlpha(hDraw, hVram, nX, nY, gcColor, nDrawingMode, ucAlpha);\
		/* フレームアニメーションならばアルファプレーンも操作 */\
		if(hVram->nType == MEMORY_SCREEN) {\
			pPlotPositionAlpha = (unsigned char *)(hVram->pcAlphaFrameBuffer + (nY * hVram->nAlphaBytesPerLine + nX));\
			*pPlotPositionAlpha = 100;\
		}\
	}\
}
#define	GDMGetPixel(hDraw, hVram, nX, nY ,retColor )\
{\
	retColor = -1;\
	if( hVram->tFunctionTable.fpGPIGetPixel != NULL) {\
		/* 色を取得する */\
		retColor = hVram->tFunctionTable.fpGPIGetPixel(hDraw, hVram, nX, nY );\
	}\
}
#define	GDMDrawPixelmap(hDraw, pGHeader, pData, nXoffset, nYoffset, nXmin, nYmin, nXmax, nYmax, retValue)\
{\
	unsigned char *	pPlotPositionAlpha;\
	int		nPY;\
	if(hDraw->hDrawVram->tFunctionTable.fpGPIDrawPixelmap != NULL) {\
		/* 描画 */\
		if((retValue = hDraw->hDrawVram->tFunctionTable.fpGPIDrawPixelmap(hDraw, pGHeader, pData, nXoffset, nYoffset, nXmin, nYmin, nXmax, nYmax)) == GPI_E_SUCCESS) {\
			/* フレームアニメーションならばアルファプレーンも操作 */\
			if(hDraw->hDrawVram->nType == MEMORY_SCREEN) {\
				for(nPY = nYmin; nPY <= nYmax; nPY++) {\
					pPlotPositionAlpha = (unsigned char *)(hDraw->hDrawVram->pcAlphaFrameBuffer + (nPY * hDraw->hDrawVram->nAlphaBytesPerLine + nXmin));\
					GDMMemSet(pPlotPositionAlpha, 100, (nXmax-nXmin+1));\
				}\
			}\
		}\
	} else {\
		retValue = GPI_E_NO_SUPPORT;\
	}\
}
#define	GDMFillRect(hDraw, hVram, nX, nY, nWidth, nHeight, gcColor, nDrawingMode, retValue)\
{\
	unsigned char *	pPlotPositionAlpha;\
	int		nPY;\
	if(hVram->tFunctionTable.fpGPIFillRect != NULL) {\
		/* 描画 */\
		if((retValue = hVram->tFunctionTable.fpGPIFillRect(hDraw, hVram, nX, nY, nWidth, nHeight, gcColor, nDrawingMode)) == GPI_E_SUCCESS) {\
			/* フレームアニメーションならばアルファプレーンも操作 */\
			if(hVram->nType == MEMORY_SCREEN) {\
				for(nPY = nY; nPY < nY+nHeight; nPY++) {\
					pPlotPositionAlpha = (unsigned char *)(hVram->pcAlphaFrameBuffer + (nPY * hDraw->hDrawVram->nAlphaBytesPerLine + nX));\
					GDMMemSet(pPlotPositionAlpha, 100, nWidth);\
				}\
			}\
		}\
	} else {\
		retValue = GPI_E_NO_SUPPORT;\
	}\
}
#define	GDMPlotLine(hDraw, hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode, retValue)\
{\
	unsigned char *	pPlotPositionAlpha;\
\
	if(hVram->tFunctionTable.fpGPIPlotLine != NULL) {\
		/* 描画 */\
		if((retValue = hVram->tFunctionTable.fpGPIPlotLine(hDraw, hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode)) == GPI_E_SUCCESS) {\
\
			/* フレームアニメーションならばアルファプレーンも操作 */\
			if(hVram->nType == MEMORY_SCREEN) {\
				short x2size;\
				short y2size;\
				/* x方向増分算出 */\
				if( nX1 <= nX2 ) {\
					x2size = (nX2 - nX1)*2;\
				} else {\
					x2size = (nX1 - nX2)*2;\
				}\
				/* y方向増分算出 */\
				if( nY1 <= nY2 ) {\
					y2size = (nY2 - nY1)*2;\
				} else {\
					y2size = (nY1 - nY2)*2;\
				}\
				/* 水平線の場合 */\
				if(nY1 == nY2) {\
					int		nLeft;\
					int		nRight;\
					if(nX1 < nX2) {\
						nLeft  = nX1;\
						nRight = nX2;\
					} else {\
						nLeft  = nX2;\
						nRight = nX1;\
					}\
					pPlotPositionAlpha = ((unsigned char *)hVram->pcAlphaFrameBuffer) + ((nY1) * hDraw->hDrawVram->nAlphaBytesPerLine + (nLeft));\
					GDMMemSet(pPlotPositionAlpha, 100, ((nRight) - (nLeft) + 1));\
\
				/* 垂直線の場合 */\
				} else if(nX1 == nX2) {\
					int		nTop;\
					int		nBottom;\
					if(nY1 < nY2) {\
						nTop    = nY1;\
						nBottom = nY2;\
					} else {\
						nTop    = nY2;\
						nBottom = nY1;\
					}\
					pPlotPositionAlpha = ((unsigned char *)hVram->pcAlphaFrameBuffer) + ((nTop) * hDraw->hDrawVram->nAlphaBytesPerLine + (nX1));\
					for(; nTop <= nBottom; nTop++) {\
						*pPlotPositionAlpha = 100;\
						pPlotPositionAlpha += hDraw->hDrawVram->nAlphaBytesPerLine;\
					}\
\
				/* 傾き大の場合 */\
				} else if(y2size > x2size) {\
					short x, y;\
					short E;\
					short add_cood;\
					if(nY1 > nY2) {\
						short nTmp;\
						nTmp = nX2;\
						nX2 = nX1;\
						nX1 = nTmp;\
						nTmp = nY2;\
						nY2 = nY1;\
						nY1 = nTmp;\
					}\
					E = -(nY2 - nY1);\
					if(nX2 > nX1) {\
						add_cood =  1;\
					} else {\
						add_cood = -1;\
					}\
					x = nX1;\
					for(y = nY1; y <= nY2; y++) {\
						pPlotPositionAlpha = ((unsigned char *)hVram->pcAlphaFrameBuffer) + y * hDraw->hDrawVram->nAlphaBytesPerLine + (x * (hDraw->hDrawVram->nAlphaBitsPerPixel / 8));\
						*pPlotPositionAlpha = 100;\
						E += x2size;\
						if(E >= 0) {\
							x += add_cood;\
							E -= y2size;\
						}\
					}\
\
				/* 傾き小の場合 */\
				} else {\
					short x, y;\
					short E;\
					short add_cood;\
					if(nX1 > nX2) {\
						short nTmp;\
						nTmp = nX2;\
						nX2 = nX1;\
						nX1 = nTmp;\
						nTmp = nY2;\
						nY2 = nY1;\
						nY1 = nTmp;\
					}\
					E = -(nX2 - nX1);\
					if(nY2 > nY1) {\
						add_cood =  1;\
					} else {\
						add_cood = -1;\
					}\
					y = nY1;\
					for(x = nX1; x <= nX2; x++) {\
						pPlotPositionAlpha = ((unsigned char *)hVram->pcAlphaFrameBuffer) + y * hDraw->hDrawVram->nAlphaBytesPerLine + (x * (hDraw->hDrawVram->nAlphaBitsPerPixel / 8));\
						*pPlotPositionAlpha = 100;\
						E += y2size;\
						if(E >= 0) {\
							y += add_cood;\
							E -= x2size;\
						}\
					}\
				}\
			}\
		}\
	}else {\
		retValue = GPI_E_NO_SUPPORT;\
	}\
}

#define	GDMFillPolygon(hDraw, hVram, pgpPolygon, gcBColor, nMode, grClipRect, retValue)\
{\
	if(hVram->tFunctionTable.fpGPIFillPolygon != NULL) {\
		/* 描画 */\
		if((retValue = hVram->tFunctionTable.fpGPIFillPolygon(hDraw, hVram, pgpPolygon, gcBColor, nMode, grClipRect)) == GPI_E_SUCCESS){;\
			/* フレームアニメーションならばアルファプレーンも操作 */\
			/* ここに追加 */\
		}\
	} else {\
		retValue = GPI_E_NO_SUPPORT;\
	}\
}

/*
	イメージリソースから色情報を取得するマクロ
		GET_IMAGE_TO_COLOR			- リトルエンディアン時
		GET_IMAGE_TO_COLOR_BIG		- ビッグエンディアン＆ターゲット時
		GET_IMAGE_TO_COLOR_BIG_WIN	- ビッグエンディアン＆Windows時
 */
#define	GET_IMAGE_TO_COLOR(c, s, p) \
{\
	GDMMemCopy(&c, p, s);\
}

#define	GET_IMAGE_TO_COLOR_BIG(c, s, p) \
{\
	unsigned char *pd;\
	switch(s) {\
		case 1: /* 8BPP*/\
			c = *(unsigned char *)p;\
			break;\
		case 2: /*16BPP*/\
			c = 0x0000;\
			pd = (unsigned char *)&c;\
			pd[2] = p[0];\
			pd[3] = p[1];\
			break;\
		case 3:/*24BPP*/\
			pd = (unsigned char *)&c;\
			pd[0] = 0;\
			pd[1] = p[0];\
			pd[2] = p[1];\
			pd[3] = p[2];\
			break;\
	}\
}

#define	GET_IMAGE_TO_COLOR_BIG_WIN(c, s, p) \
{\
	unsigned char *pd;\
	c = 0x0000;\
	pd = (unsigned char *)&c;\
	switch(s) {\
		case 1: /* 8BPP*/\
			pd[0] = p[0];\
			break;\
		case 2: /*16BPP*/\
			pd[0] = p[1];\
			pd[1] = p[0];\
			break;\
		case 3:/*24BPP*/\
			pd[0] = p[2];\
			pd[1] = p[1];\
			pd[2] = p[0];\
			break;\
	}\
}

#ifdef __cplusplus
};
#endif

#endif /* _GPRIVATE_H_ */

