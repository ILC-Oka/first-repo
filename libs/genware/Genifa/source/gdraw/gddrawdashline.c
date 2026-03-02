#include <genifa.h>
#include <gprivate.h>


#define sign(x)	((x) > 0 ? 1 : ((x)== 0 ? 0 : (-1)))

/*  浮動小数禁止対応 >> */
long	GSqrt( long lValue )
{
	long i, j;

	if(lValue <= 0){
		/*  負の値の場合0を返す。 */
		return 0;
	}

	i = 1;
	j = lValue;

	while (i < j){
		i <<= 1;  j >>= 1;
	}

	do {
		j = i;
		i = (lValue / i + i) >> 1;
	} while (i < j);

	return j;

}
/*  浮動小数禁止対応 << */

/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	パターン付き線分を描画する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GLine *pgdLine				: 直線構造体
*					(i) GColor gcColor				: 線色
*					(i) short nMode					: 描画モード
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgdLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
/*static void ags_dashline(line *l,GS_COLOR col,short mode)*/
void	GDDrawDashLine( HGDRAW hDraw, GLine *pgdLine, GColor gcColor, short nMode )
{
	int dx,dy,absdx,absdy,i,j,px,py,sdx,sdy,inc1,inc2,d;
	short dash_count;
	short size1,size2;
	char *dp;
	long dash_inc,dashl;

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
	if (pgdLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

/*	dp = &dashpat[cw->pendash-1][0];*/
	dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][0];
	dx = pgdLine->nX2 - pgdLine->nX1;
	dy = pgdLine->nY2 - pgdLine->nY1;
	if(dx == 0 && dy == 0)
		return;		/* zero length line */
	sdx = sign(dx);
	sdy = sign(dy);
	/*  浮動小数禁止対応 >> */
	/* absdx = (int)fabs(dx); */
	absdx = (int)GABS(dx);
	/* absdy = (int)fabs(dy); */
	absdy = (int)GABS(dy);
	/*  浮動小数禁止対応 << */
/*	AGS_DISP_ON(nMode,gcColor);*/
	px = pgdLine->nX1;
	py = pgdLine->nY1;
	dashl = ((long)(pgdDraw->nDashOffset & 0x3f)) << 16;
	dash_inc = (long)absdx * (long)absdx + (long)absdy * (long)absdy;
	/*  浮動小数禁止対応 >> */
	/* dash_inc = (long)(sqrt((double)dash_inc)) * 0x10000L; */
	dash_inc = (long)(GSqrt((long)dash_inc)) * 0x10000L;
	/*  浮動小数禁止対応 << */
	if(absdx >= absdy)
	{
		dash_inc = dash_inc / absdx;
		{
			size1 = (short)(pgdDraw->gptPenSize.nY >> 1);
			size2 = (short)((pgdDraw->gptPenSize.nY - 1) >> 1);
		}
		inc1 = absdy<<1;
		inc2 = (absdy - absdx)<<1;
		d=inc1-absdx;		/* start value */
		for( i = 0; i <= absdx; i++)
		{
			if(d < 0)
				d += inc1;
			else
			{
				d+= inc2;
				py += sdy;
			}
			dashl = (dashl + dash_inc) & 0xfffffff;
			dash_count = (short)((short)(dashl >> 16) & 0x3f);
			dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][dash_count>>3];
			if( (1 << (dash_count & 7)) & *dp)
			{
				for(j = -size1; j <= size2; j++){
					if( px >= pgdDraw->grClipRect.nXmin && pgdDraw->grClipRect.nXmax >= px &&
						py+j >= pgdDraw->grClipRect.nYmin && pgdDraw->grClipRect.nYmax >= py+j ){
						GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
							(short)px, (short)(py+j), 
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
					}
				}
			}
			px += sdx;
		}
	}
	else
	{
		dash_inc = dash_inc / absdy;
		{
			size2 = (short)(pgdDraw->gptPenSize.nX >> 1);
			size1 = (short)((pgdDraw->gptPenSize.nX - 1) >> 1);
		}
		inc1 = absdx<<1;
		inc2 = (absdx - absdy)<<1;
		d=inc1-absdy;		/* start value */
		for( i = 0; i <= absdy; i++)
		{
			if(d < 0)
				d += inc1;
			else
			{
				d+= inc2;
				px += sdx;
			}

			dashl = (dashl + dash_inc) & 0xfffffff;
			dash_count = (short)((short)(dashl >> 16) & 0x3f);
			dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][dash_count>>3];
			if( (1 << (dash_count & 7)) & *dp)
			{
				for(j = -size1; j <= size2; j++){
/*					AGS_PLOT(px+j,py);*/
					if( px >= pgdDraw->grClipRect.nXmin && pgdDraw->grClipRect.nXmax >= px &&
						(short)(py+j) >= pgdDraw->grClipRect.nYmin && pgdDraw->grClipRect.nYmax >= (short)(py+j) ){
/* 2005.02.23 GPIをコールするように修正>> */
/* 						pgdftDraw->GDPlotPixel( hDraw, pgdDraw->hDrawVram,  */
/* 							(short)(px+j),(short)py,  */
/* 							pgdDraw->gcPenColor, pgdDraw->nDrawingMode ); */
						GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
							(short)(px+j),(short)py, 
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
/* 2005.02.23 GPIをコールするように修正<< */
					}
				}
			}
			py += sdy;
		}
	}
/*	AGS_DISP_OFF();*/
	pgdDraw->nDashOffset = (short)((dashl >> 16) & 0x3f);
}
