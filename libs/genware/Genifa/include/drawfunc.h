#ifndef _GEN_DRAWFUNC_
#define _GEN_DRAWFUNC_

#define GDPlotPixelVVram( BPP, DRAWINGMODE )\
GDPlotPixel_##BPP##bpp_##DRAWINGMODE\

#define GDPlotPixelAlphaVVram( BPP, DRAWINGMODE )\
GDPlotPixelAlpha_##BPP##bpp_##DRAWINGMODE\

#define GDPlotNextPixelVVram( BPP, DRAWINGMODE )\
GDPlotNextPixel_##BPP##bpp_##DRAWINGMODE\

#define GDPlotPixelsVVram( BPP, DRAWINGMODE )\
GDPlotPixels_##BPP##bpp_##DRAWINGMODE\

#define GDDrawPixelmapVVram( BPP, DRAWINGMODE )\
GDDrawPixelmap_##BPP##bpp_##DRAWINGMODE\

#define InterfaceDrawFunc( BPP, DRAWINGMODE )\
\
void GDPlotPixel_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode ); \
void GDPlotPixelAlpha_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, unsigned char ucAlpha ); \
void GDPlotNextPixel_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram ); \
void GDPlotPixels_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt ); \
void GDMoveBlock_##BPP##bpp_##DRAWINGMODE( HGDRAW hDraw, HGVRAM hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode ); \
short GDDrawPixelmap_##BPP##bpp_##DRAWINGMODE(  HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData,short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax ); \

#define ImplementDrawFunc( BPP, DRAWINGMODE, BYTESPERPIXEL, OPERATION )\
\
static char* pPlotColor;\
static GColor gcPlotColor;\
static char *pPlotPosition;\
static unsigned char cPlotColorAlpha;\
static unsigned char *pPlotPositionAlpha;\
\
void GDPlotPixel_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode )\
{\
	int i;\
	GVram *pVram;\
	pVram = (GVram*)hVram;\
\
	gcPlotColor = gcColor;\
	pPlotColor = (char*)&gcPlotColor;\
	pPlotPosition = pVram->pcFrameBuffer + (nY * pVram->nBytesPerLine + nX * BYTESPERPIXEL );\
\
	for( i = 0; i < BYTESPERPIXEL; i++ ){\
		*pPlotPosition++ OPERATION pPlotColor[i];\
	}\
\
	pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nY * pVram->nAlphaBytesPerLine + nX ));\
	cPlotColorAlpha = 100;\
	*pPlotPositionAlpha = cPlotColorAlpha;\
}\
\
void GDPlotPixelAlpha_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, unsigned char ucAlpha )\
{\
	unsigned short *pusFBuff;\
	unsigned short	usBC;\
	unsigned short	usFC;\
	GVram *pVram;\
	pVram = (GVram*)hVram;\
\
	gcPlotColor = gcColor;\
	pPlotColor = (char*)&gcPlotColor;\
	pPlotPosition = pVram->pcFrameBuffer + (nY * pVram->nBytesPerLine + nX * BYTESPERPIXEL );\
	pusFBuff = (unsigned short *)pPlotPosition;\
\
	if(ucAlpha == 3) {\
		*pusFBuff = (unsigned short)gcColor;\
	}\
	else if(ucAlpha != 0) {\
		usBC = *pusFBuff;\
		usFC = (unsigned short)gcColor;\
		*pusFBuff = (\
			(((( ((usFC)>>11)		 *(ucAlpha))+( ((usBC)>>11) 	   *(3-(ucAlpha))))/3)<<11)|\
			(((((((usFC)>> 5)&0x003F)*(ucAlpha))+((((usBC)>> 5)&0x003F)*(3-(ucAlpha))))/3)<< 5)|\
			((((( (usFC)	 &0x001F)*(ucAlpha))+(( (usBC)	   &0x001F)*(3-(ucAlpha))))/3)	  )\
			);\
	}\
\
	pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nY * pVram->nAlphaBytesPerLine + nX ));\
	cPlotColorAlpha = 100;\
	*pPlotPositionAlpha = cPlotColorAlpha;\
}\
\
\
void GDPlotNextPixel_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram )\
{\
	int i;\
	for( i = 0; i < BYTESPERPIXEL; i++ ){\
		*pPlotPosition++ OPERATION pPlotColor[i];\
	}\
\
	*pPlotPositionAlpha++ = cPlotColorAlpha;\
}\
\
\
void GDPlotPixels_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt )\
{\
\
	int i,j;\
	GVram *pVram;\
	pVram = (GVram*)hVram;\
\
	gcPlotColor = gcColor;\
	pPlotColor = (char*)&gcPlotColor;\
	pPlotPosition = pVram->pcFrameBuffer + (nY * pVram->nBytesPerLine + nX * BYTESPERPIXEL );\
\
	for( j = 0; j < nCnt; j++ ){\
		for( i = 0; i < BYTESPERPIXEL; i++ ){\
			*pPlotPosition++ OPERATION pPlotColor[i];\
		}\
	}\
\
	pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nY * pVram->nAlphaBytesPerLine + nX ));\
	cPlotColorAlpha = 100;\
	for( j = 0; j < nCnt; j++ ){\
		*pPlotPositionAlpha++ = cPlotColorAlpha;\
	}\
\
}\
\
\
short GDDrawPixelmap_##BPP##bpp_##DRAWINGMODE ( HGDRAW hDraw, GRFHeader *pGHeader,unsigned char *pData,short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax )\
{\
	unsigned char* pSrc;/*転送元*/\
	unsigned char* pDst;/*転送先*/\
	short nHeight,nWidth;\
	long nLine; /*1ライン*/\
	short nDataSize;\
	long nSrcLine; /*src 1ライン*/\
	long nDstLine; /*dst 1ライン*/\
	unsigned long *	pulTempSrc;\
	unsigned long *	pulTempDst;\
	unsigned short *	pusTempSrc;\
	unsigned short *	pusTempDst;\
\
	nDataSize=BYTESPERPIXEL;\
	nLine = (nXmax - nXmin +1)*nDataSize;\
\
	/* 転送元のアドレス計算 */\
	pSrc = &pGHeader->pData[(nXoffset+(nYoffset*pGHeader->nWidth))*nDataSize];\
	/* 座標からVRAMアドレス(転送先)計算 */\
	pDst = hDraw->hDrawVram->pcFrameBuffer + (nYmin * hDraw->hDrawVram->nBytesPerLine + nXmin * BYTESPERPIXEL );\
	nSrcLine = pGHeader->nWidth * nDataSize;\
	nDstLine = hDraw->hDrawVram->nBytesPerLine;\
\
	/* src dst 両方のアドレスが4で割り切れた */\
	if( !((unsigned long)pSrc%4) && !((unsigned long)pDst%4) ){\
		for(nHeight=0 ; nHeight<(nYmax - nYmin + 1);nHeight++){\
			/*1ライン分コピー*/\
			pulTempSrc = (unsigned long *)pSrc;\
			pulTempDst = (unsigned long *)pDst;\
			for(nWidth = 0; nWidth < (nLine>>2); nWidth++){\
				*pulTempDst++ = *pulTempSrc++;\
			}\
			if(nLine%4){\
				*((unsigned short *)pulTempDst) = *((unsigned short *)pulTempSrc);\
			}\
			pSrc+=nSrcLine;\
			pDst+=nDstLine;\
		}\
	}else if( ((unsigned long)pSrc%4) && ((unsigned long)pDst%4) ){\
		/* src dst 両方のアドレスが4で割り切れない */\
		nLine-=2;\
		for(nHeight=0 ; nHeight<(nYmax - nYmin + 1);nHeight++){\
			/* short一つ分事前に処理する */\
			*pDst = *pSrc;\
			/*1ライン分コピー*/\
			pulTempSrc = (unsigned long *)(pSrc+1);\
			pulTempDst = (unsigned long *)(pDst+1);\
			for(nWidth = 0; nWidth < (nLine>>2); nWidth++){\
				*pulTempDst++ = *pulTempSrc++;\
			}\
			if(nLine%4){\
				*((unsigned short *)pulTempDst) = *((unsigned short *)pulTempSrc);\
			}\
			pSrc+=nSrcLine;\
			pDst+=nDstLine;\
		}\
	}else{\
		for(nHeight=0 ; nHeight<(nYmax - nYmin + 1);nHeight++){\
			pusTempSrc = (unsigned short *)pSrc;\
			pusTempDst = (unsigned short *)pDst;\
			for(nWidth = 0; nWidth < nLine; nWidth++){\
				*pusTempDst++ = *pusTempSrc++;\
			}\
			pSrc+=nSrcLine;\
			pDst+=nDstLine;\
		}\
	}\
	if( pGHeader->nType == GRF_TYPE_DDBALPHA_USER ){\
		/* αプレーン付き */\
		GRFHeaderAlpha* pAlphaGrf;\
		unsigned char* pAlphaSrc;/* 転送元 */\
		pAlphaGrf = (GRFHeaderAlpha*)pGHeader;\
		if( pAlphaGrf->pAlpha ){/* αプレーンがあるなら */\
			nLine = (nXmax - nXmin +1)*1;/* 1要素1byte */\
			for(nHeight=0 ; nHeight<(nYmax - nYmin + 1); nHeight++){\
				pAlphaSrc = &pAlphaGrf->pAlpha[nXoffset + ((nYoffset+nHeight) * pAlphaGrf->nWidth)];\
				pPlotPositionAlpha = (unsigned char *)(hDraw->hDrawVram->pcAlphaFrameBuffer + ((nYmin+nHeight) * hDraw->hDrawVram->nAlphaBytesPerLine + nXmin ));\
				/*1ライン分コピー*/\
				GDMMemCopy(pPlotPositionAlpha,pAlphaSrc,nLine);\
			}\
			return TRUE;\
		}\
	}\
	cPlotColorAlpha = 100;\
	for(nHeight=0 ; nHeight<(nYmax - nYmin + 1); nHeight++){\
		pPlotPositionAlpha = (unsigned char *)(hDraw->hDrawVram->pcAlphaFrameBuffer + ((nYmin+nHeight) * hDraw->hDrawVram->nAlphaBytesPerLine + nXmin ));\
		for(nWidth=0 ; nWidth<(nXmax - nXmin + 1); nWidth++){\
			*pPlotPositionAlpha++ = cPlotColorAlpha;\
		}\
	}\
	return TRUE;\
}\

#endif

