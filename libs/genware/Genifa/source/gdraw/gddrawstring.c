#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成
*　				1.00        実体作成作成
*
*	<summary>:	文字列描画
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) char *pszString			:描画文字列
*
*	<return>:	なし
*
*	<description>:	pszString文字列を現在のペン位置から描画する。
*					描画属性は、ペン色、背景色、テキストモードが
*					有効になる。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pszStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
/* void	GDDrawString( HGDRAW hDraw, char *pszString ) */
void	GDDrawString( HGDRAW hDraw, GTCHAR *pszString )
{
	GFontPattern patInfo;
	GFontPattern sizeInfo;
	GDraw *pgdDraw;
	GVram *pgvVram;
	GPoint pt;
	short	nX;
	short	nY;
	short	nWidth;
	short	nHeight;
	GRect	grRect, l;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontPattern == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pszString == NULL) {
		return;
	}
	pgdDraw = (GDraw*)hDraw;
	if( pgdDraw->hFont == NULL ){
		return;
	}
	pgvVram = pgdDraw->hDrawVram;

	/* NULLになるまでループ */
	if( ((GFontHandle*)pgdDraw->hFont)->nAttributeType == ATTR_TYPE_GFONTSTRUCT &&
		((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucXScale == 1 && 
		((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucYScale == 1 ){
		if( pgvVram->tFunctionTable.fpGPIDrawString != NULL ){
			pt = pgdDraw->gptPenPosition;
			GPTMapToScreenPoint( hDraw, &pt );
			pgvVram->tFunctionTable.fpGPIDrawString( hDraw, pszString, pt.nX, pt.nY, NULL );
		}else{
			while( *pszString ){
				patInfo.pcChar = pszString;
				sizeInfo.pcChar = pszString;
				if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
					pt = pgdDraw->gptPenPosition;
					GPTMapToScreenPoint( hDraw, &pt );

					nX = pt.nX;
					nY = pt.nY;
					nWidth = (short)(sizeInfo.nWidth 
									 - sizeInfo.nLeftMargin
									 - sizeInfo.nRightMargin);	/*1文字幅*/
					nHeight = sizeInfo.nHeight;

					GRSetRect(	&grRect, nX, nY, (short)(nX + nWidth), (short)(nY + nHeight));
					if(GRInceptRect(&grRect, &pgdDraw->grClipRect, &l))
					{
						if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
							/* １文字分描画 */
							GDDrawChar( hDraw, &patInfo );
							/* 次のポインタへ移動 */
							pszString = patInfo.pcNextChar;
						}else{
							/* 一応次のポインタへ移動 */
							pszString++;
						}
					}else{
						/* 文字列ポインタを次に進める */
						pszString = sizeInfo.pcNextChar;
						
						/* ペン位置を文字幅だけ進める */
						pgdDraw->gptPenPosition.nX = pgdDraw->gptPenPosition.nX + nWidth;
					}
				}else{
					pszString++;
				}
			}
		}
	}else{
		while( *pszString ){
			patInfo.pcChar = pszString;
			sizeInfo.pcChar = pszString;
			if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
				pt = pgdDraw->gptPenPosition;
				GPTMapToScreenPoint( hDraw, &pt );

				nX = pt.nX;
				nY = pt.nY;
				nWidth  = sizeInfo.nWidth * ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucXScale;
				nHeight = sizeInfo.nHeight * ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucYScale;

				GRSetRect(	&grRect, nX, nY, (short)(nX + nWidth), (short)(nY + nHeight));
				if(GRInceptRect(&grRect, &pgdDraw->grClipRect, &l))
				{
					if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
						/* １文字分描画 */
						GDDrawScaleChar( hDraw, &patInfo, ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucXScale, ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucYScale );
						/* 次のポインタへ移動 */
						pszString = patInfo.pcNextChar;
					}else{
						/* 一応次のポインタへ移動 */
						pszString++;
					}
				}else{
					/* 文字列ポインタを次に進める */
					pszString = sizeInfo.pcNextChar;
					
					/* ペン位置を文字幅だけ進める */
					pgdDraw->gptPenPosition.nX = pgdDraw->gptPenPosition.nX + nWidth;
				}
			}else{
				pszString++;
			}
		}
	}
}


/*
*
*   <histroy>:  1.00        実体作成作成
*
*	<summary>:	文字描画　文字背景も含む
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) GFontPattern *pgfpPattern			:
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgfpPatternがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDDrawChar( HGDRAW hDraw, GFontPattern *pgfpPattern )
{
	GColor gcFillColor;
	/* short nFill; */
	/* short mapwidth,ncols,startcol,startrow,nrows; */
	short ncols,startcol,startrow,nrows;
	GPoint a,b;
	GRect r,l;
	short mask = 0xff;

	GDraw *pgdDraw;
	GVram *pgvVram;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgfpPattern == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	if( pgdDraw->hFont == NULL ){
		return;
	}
	pgvVram = pgdDraw->hDrawVram;

/* 2004.09.07> プロポーショナル対応 */
	/* ncols = pgfpPattern->nWidth; */
	ncols = (short)(pgfpPattern->nWidth - pgfpPattern->nLeftMargin - pgfpPattern->nRightMargin);
/* 2004.09.07< プロポーショナル対応 */

	nrows = pgfpPattern->nHeight;
	/* mapwidth = pgfpPattern->nWidth; */
	startcol = startrow = 0;

/*	
	dup_pt(&cw->penloc,&a);
	if(cw->virtmode)
		vir2phy_pt(&a);
	else {
		if(cw->localorigin.X || cw->localorigin.Y) {
			a.X -= cw->localorigin.X;
			a.Y -= cw->localorigin.Y;
        }
    }
*/
	a = pgdDraw->gptPenPosition;
	GPTMapToScreenPoint( hDraw, &a );

/*	dup_pt(&a,&b);
	b.X += ncols + cw->txextra;
	map2vir_pt(&b);
	cw->penloc.X = b.X;
*/
	b = a;
/* 2004.09.07> プロポーショナル対応 */
	/* b.nX = (short)(b.nX + pgfpPattern->nWidth); */
	b.nX = (short)(b.nX + pgfpPattern->nWidth 
					    - pgfpPattern->nLeftMargin 
					    - pgfpPattern->nRightMargin);
/* 2004.09.07< プロポーショナル対応 */
	GPTMapToVirtualPoint( hDraw, &b );
	pgdDraw->gptPenPosition = b;

/*	switch(cw->txalign)
	{
	case ALIGN_BASE:
	case ALIGN_BOTTOM:	a.Y -= nrows;break;
	case ALIGN_TOP:		break;
	}
*/
/* now to clip if necessary */

/*	GRSetRect( &r, a.nX, a.nY, a.nX+(ncols-1)+cw->txextra,a.Y+nrows);*/
	GRSetRect( &r, a.nX, a.nY, (short)(a.nX+ncols-1), (short)(a.nY+nrows-1));
/*	if(incept_rect(&r,&cw->cliprect,&l))*/
	if(GRInceptRect(&r,&pgdDraw->grClipRect,&l))
	{
		startcol = (short)(startcol + (l.nXmin - r.nXmin));
		ncols = (short)(l.nXmax - l.nXmin + 1); /*- (l.Xmin-r.Xmin);*/
		startrow = (short)(l.nYmin - a.nY);
		nrows = (short)(l.nYmax - l.nYmin + 1);
/*
		if((cw->txmode & TRANS) == 0)
			ags_frect(l.Xmin,l.Ymin,l.Xmax,l.Ymax,cw->bcol,cw->penmode);
		if(cw->txmode & FEINT)
			mask = 0x55;
		agsdispchar(
			map,
			mapwidth,
			startcol,ncols,
			startrow,nrows,
			l.nXmin,l.nYmin,
			cw->fcol,cw->penmode,mask);
*/
		/* 塗りつぶし */
		if( pgdDraw->nTextMode & (unsigned short)GTEXTMODE_TYPE_TRANS ){
			;
		}else{
			gcFillColor = pgdDraw->gcBackColor;
			if( gcFillColor != NO_DRAW_COLOR )
				GDDrawPhysicalSolidRect( hDraw, l.nXmin, l.nYmin, 
											l.nXmax, l.nYmax, 
											gcFillColor, pgdDraw->nDrawingMode );
		}

		/*  2005.02.03 文字描画GPI関数対応 >> */
		if(pgvVram->tFunctionTable.fpGPIDrawChar == NULL)
		{
		/*  2005.02.03 文字描画GPI関数対応 << */
			/* 文字描画 */
			GDDrawCharPat(
				hDraw,
				pgfpPattern,
				startcol, ncols,
				startrow, nrows,
				l.nXmin, l.nYmin,
				mask);
		/*  2005.02.03 文字描画GPI関数対応 >> */
		}else
		{
			/* GPIで文字描画 */
			pgvVram->tFunctionTable.fpGPIDrawChar(hDraw,
										   pgfpPattern,
										   l.nXmin, l.nYmin,
										   startcol, ncols,
										   startrow, nrows);
		}
		/*  2005.02.03 文字描画GPI関数対応 << */
	}
}
/*
*
*   <histroy>	:  1.00       実体作成作成
*
*	<summary>	:	文字パターン描画
*
*	<parameter>	:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) GFontPattern *pgfpPattern			:
*
*	<return>	:	なし
*
*	<exception>	:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgfpPatternがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*	<history>	:	2005.02.17	K. Hara
*						-フレームアニメーションのエフェクトとアンチエイリアス
*						 の組み合わせでアンチエイリアスが正常に行われない不具合
*						 を修正
*					2007.02.22	K. Hara
*						- GPIDrawPixelAlphaのエントリ先をVRAMハンドルに変更
*/
void	GDDrawCharPat( HGDRAW hDraw, GFontPattern *pgfpPattern,
				short startcol,short ncols,
				short startrow,short nrows,
				short x0,short y0,short feint )
{
	short nX,nY;
	short i,j;
	unsigned char maskstart;
	unsigned char mask;
	unsigned char *pPat;
	unsigned char *pPastPat;
	short patwidth;
	unsigned char ucShift;
	unsigned char ucAlpha;	/* α値 */
	unsigned char ucMaskPattern[9]={0x00,0x01,0x03,0x07,0x0F,0x1F,0x3F,0x7F,0xFF};
    GColor gcPenColor;
    short nDrawingMode;
    HGVRAM hDrawVram;
    short nBpp;
    short nOffset;
    short nOffsetByte;
    short nOffsetBit;

	GFontAttribute gfAttr;	/* フォント属性取得用変数 */

	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgfpPattern == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	gcPenColor = pgdDraw->gcPenColor;
    nDrawingMode = pgdDraw->nDrawingMode;
    hDrawVram = pgdDraw->hDrawVram;
    nBpp = pgfpPattern->nBpp;
    nOffset = (short)(startcol*nBpp);
    nOffsetByte = (short)(nOffset/8);
    nOffsetBit = (short)(nOffset%8);

	GFGetFontAttribute(pgdDraw->hFont, &gfAttr);

	/* maskstart = (pgfpPattern->nBpp*2 - pgfpPattern->nBpp) << (8-pgfpPattern->nBpp); */
	maskstart = (unsigned char)(ucMaskPattern[nBpp] << (8-nBpp));

	nY = y0;

	/* 横幅のbyte数を算出 */
	/* パターン幅はpgfpPattern->nWidthのまま */
	patwidth = (short)(((pgfpPattern->nWidth * pgfpPattern->nBpp) + 7) / 8);

	/* 表示するパターンがどこから始まるか */
	pPat = pPastPat = (unsigned char *)&pgfpPattern->pcPattern[startrow*patwidth];

	for( i=0; i<nrows ; i++, nY++ ){

		/* 表示するパターンがどこから始まるか 横方向もずらす */
		pPat = &pPat[ nOffsetByte ];
		mask = (unsigned char)(maskstart >> nOffsetBit);
		ucShift = (unsigned char)(8 - (nOffsetBit+nBpp));

		nX = x0;
		for( j=0; j<ncols ; j++, nX++ ){
			/* 点があれば描画 */
			if( *pPat & mask ){
				/* アンチエイリアス無しの場合							*/
				/* (又はPlotPixelAlphaがポーティングされていない場合)	*/
				if(nBpp == 1 || hDrawVram->tFunctionTable.fpGPIPlotPixelAlpha == NULL) {
					GDMPlotPixel(hDraw, hDrawVram,
						nX, nY, gcPenColor, nDrawingMode);
					/* 100%をアルファプレーンへ反映	*/
					/* 	BMPフォントでアプリケーションエラーが起きる(1/2) 05/02/25 Y.Myoi	>> */
					if(hDrawVram->nType == MEMORY_SCREEN) {
					/* 	BMPフォントでアプリケーションエラーが起きる(1/2) 05/02/25 Y.Myoi	<< */
						GDEffectSetAlpha(hDraw, hDrawVram,
							nX, nY, 100);
						if(hDraw->ucHasTextAlpha) {
							/* 文字透明度をアルファプレーンへ反映	*/
							GDEffectSetAlpha(hDraw, hDrawVram,
								nX, nY, hDraw->ucTextAlpha);
						}
					/* 	BMPフォントでアプリケーションエラーが起きる(2/2) 05/02/25 Y.Myoi	>> */
					}
					/* 	BMPフォントでアプリケーションエラーが起きる(2/2) 05/02/25 Y.Myoi	<< */
				}
				/* アンチエイリアス有りでフレームアニメーション描画の場合			*/
				/*	-アンチエイリアスをどこにかけるかで処理を分岐する				*/
				/*	-文字ぼかしの場合にはかならず文字背景があるのでアンチエイリアス	*/
				/*	 は文字背景に対して色計算でかける								*/
				/*	-該当ピクセルのα値が0%(完全透過)の場合には文字背景が無いと判断	*/
				/*	 してアンチエイリアスはアルファプレーンを使用してかける			*/
				else if(hDrawVram->nType == MEMORY_SCREEN) {
					/* フォントパターンから階調データを取得	*/
					ucAlpha = (unsigned char)(((*pPat) & mask) >> ucShift);
					/* 文字ぼかし有りの場合									*/
					if(hDraw->ucHasTextShade) {
						/* 文字色と階調データでピクセル描画	*/
						GDMPlotPixelAlpha(hDraw, hDrawVram,
							nX, nY, gcPenColor, nDrawingMode, ucAlpha);
						/* 文字透明度をアルファプレーンへ反映	*/
						if(hDraw->ucHasTextAlpha) {
							GDEffectSetAlpha(hDraw, hDrawVram,
								nX, nY, hDraw->ucTextAlpha);
						}
					}
					/* 文字ぼかし無しの場合	*/
					else {
						/* 文字背面が完全透過の場合								*/
						unsigned short ucBackAlpha;
						ucBackAlpha = GDEffectGetAlpha(hDraw, hDrawVram, nX, nY);
						if(ucBackAlpha == 0) {
							/* 文字色でピクセル描画	*/
							GDMPlotPixel(hDraw, hDrawVram,
								nX, nY, gcPenColor, nDrawingMode);
							/* 文字透明度をアルファプレーンへ反映	*/
							if(hDraw->ucHasTextAlpha) {
								GDEffectSetAlpha(hDraw, hDrawVram,
									nX, nY, hDraw->ucTextAlpha);
							}
							/* 階調データをアルファプレーンに反映	*/
							GDEffectSetBlendAlpha(hDraw, hDrawVram,
								nX, nY, ucAlpha);
						}
						/* 文字背景が完全透過でない場合	*/
						else {
							/* 文字色と階調データでピクセル描画	*/
							GDMPlotPixelAlpha(hDraw, hDrawVram,
								nX, nY, gcPenColor, nDrawingMode, ucAlpha);

							/* 階調データを0-100%スケールに変換	*/
							ucAlpha = (unsigned char)(100*ucAlpha/3);
							/* 階調データが100%の場合(文字実体の場合)	*/
							if(ucAlpha == 100) {
								if(hDraw->ucHasTextAlpha) {
									/* 文字透明度をアルファプレーンへ反映	*/
									ucAlpha = hDraw->ucTextAlpha;
									GDEffectSetAlpha(hDraw, hDrawVram,
										nX, nY, ucAlpha);
								}
								else {
									/* 100%値をアルファプレーンへ反映		*/
									GDEffectSetAlpha(hDraw, hDrawVram,
										nX, nY, 100);
								}
							}
						}
					}
				}
				/* アンチエイリアス有りでフレームアニメーション以外の場合	*/
				else {
					ucAlpha = (unsigned char)(((*pPat) & mask) >> ucShift);
					GDMPlotPixelAlpha(hDraw, hDrawVram,
						nX, nY, gcPenColor, nDrawingMode, ucAlpha);
				}
			}
			/* マスクをずらす */
			mask >>= nBpp;
			ucShift = (unsigned char)(ucShift - nBpp);

			/* マスクをずらしきったら次のデータへ */
			if( mask == 0 ){
				pPat++;
				mask = maskstart;
				ucShift = (unsigned char)(8 - nBpp);
			}
		}

		/* 次のラインへ */
		pPat = pPastPat+patwidth;
		pPastPat = pPat;
	}
}


/*
*
*   <histroy>:  1.00        実体作成作成
*
*	<summary>:	文字描画　文字背景も含む
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) GFontPattern *pgfpPattern			:
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgfpPatternがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*	<revision marking>: Ver.1.60  ( 05/08/26 Y.Nakano )
*						フォントスケールを1倍以外にすると文字描画に不具合がでる件を修正
*
*/
void	GDDrawScaleChar( HGDRAW hDraw, GFontPattern *pgfpPattern, short nXScale, short nYScale )
{
	GColor gcFillColor;
	/* short nFill; */
	GRect grRect;
	unsigned char maskstart;
	unsigned char mask;
	unsigned char *pPat;
	unsigned char *pPastPat;
	short patwidth;
	short x,y,j;
	int i = 0;
	short nFillPattern;
	GColor gcBackColor;
	GColor gcPenColor;
	/*  Mod by ILC 2004/04/15 >> */
	/*  ucMaskPatternを1originに修正 */
	/*  unsigned char ucMaskPattern[8]={0x01,0x03,0x07,0x0F,0x1F,0x3F,0x7F,0xFF}; */
	unsigned char ucMaskPattern[9]={0x00,0x01,0x03,0x07,0x0F,0x1F,0x3F,0x7F,0xFF};
	/*  Mod by ILC 2004/04/15 << */

	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgfpPattern == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	if( pgdDraw->hFont == NULL ){
		return;
	}

	x = pgdDraw->gptPenPosition.nX;
	y = pgdDraw->gptPenPosition.nY;

	nFillPattern = pgdDraw->nFillPattern;	/*  塗りつぶしパターン保持 */
	gcBackColor = pgdDraw->gcBackColor;		/*  塗りつぶし背景色保持 */
	gcPenColor = pgdDraw->gcPenColor;		/*  線色保持 */

	GDSetFillPattern( hDraw, FILL_BACK_COLOR );
	GDSetBackColor( hDraw, pgdDraw->gcBackColor );
	GDSetPenColor( hDraw, NO_DRAW_COLOR );

	/* 塗りつぶし */
	if( pgdDraw->nTextMode & (unsigned short)GTEXTMODE_TYPE_TRANS ){
		;
	}else{
		gcFillColor = pgdDraw->gcBackColor;
		if( gcFillColor != NO_DRAW_COLOR ){
			GRSetRect( &grRect, x, y, 
				(short)(x + (pgfpPattern->nWidth 
						   - pgfpPattern->nLeftMargin
						   - pgfpPattern->nRightMargin)
						   * nXScale - 1), 
				(short)(y + pgfpPattern->nHeight * nYScale - 1) );
			GDDrawRect( hDraw, &grRect );
		}
	}

	/* maskstart = (pgfpPattern->nBpp*2 - pgfpPattern->nBpp) << (8-pgfpPattern->nBpp); */
	maskstart = (unsigned char)(ucMaskPattern[pgfpPattern->nBpp] << (8-pgfpPattern->nBpp));
	/* パターン幅はpgfpPattern->nWidthのまま */
	patwidth = (short)(((pgfpPattern->nWidth * pgfpPattern->nBpp) + 7) / 8);

	pPat = pPastPat = (unsigned char *)&pgfpPattern->pcPattern[0];

	GDSetBackColor( hDraw, gcPenColor );		/*  文字描画のため線色を塗りつぶし背景色に設定 */
/* 	pgdDraw->gcPenColor = gcPenColor; */
/* 	pgdDraw->gcBackColor = gcBackColor;		 */

	for( j = 0; j < pgfpPattern->nHeight; j++ ){
		pPat = &pPat[ (pgfpPattern->nBpp)/8 ];
		mask = maskstart;

		for( i = 0; i <  pgfpPattern->nWidth 
					   - pgfpPattern->nLeftMargin 
					   - pgfpPattern->nRightMargin; i++ )
		{
			/* 点があれば描画 */
			if( *pPat & mask ){
				GRSetRect( &grRect, (short)(x + i * nXScale), (short)(y + j * nYScale), (short)(x + i * nXScale + nXScale - 1), (short)(y + j * nYScale + nYScale - 1) );
				GDDrawRect( hDraw, &grRect );
			}
			/* マスクをずらす */
			mask >>= pgfpPattern->nBpp;

			/* マスクをずらしきったら次のデータへ */
			if( mask == 0 ){
				pPat++;
				mask = maskstart;
			}
		}

		/* 次のラインへ */
		pPat = pPastPat+patwidth;
		pPastPat = pPat;
	}

	GDSetFillPattern( hDraw, nFillPattern );	/*  塗りつぶしパターンを元に戻す */
	GDSetPenColor( hDraw, gcPenColor );			/*  線色を元に戻す */
	GDSetBackColor( hDraw, gcBackColor );		/*  塗りつぶし背景色を元に戻す */

	GDMoveTo( hDraw, (short)(x + (pgfpPattern->nWidth 
								- pgfpPattern->nLeftMargin 
								- pgfpPattern->nRightMargin) * nXScale), y ); 
}
