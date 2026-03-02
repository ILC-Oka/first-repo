#include <genifa.h>
#include <gprivate.h>
#include <ovalparam.h>

static void pat2lines( HGDRAW hDraw, short x,short y);

/*
*
*   <histroy>:  1.00    	新規作成	
*
*	<summary>:	円塗りつぶし
*
*	<parameter>:	
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					rがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					patがNULLの場合:(不要)
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void GDDrawPhySolidOval( HGDRAW hDraw, short major_a,short minor_a,GRect *r,char *pat, GColor fcolor,GColor bcolor,short mode)
{
	int	x = 0;
	int	y = minor_a;
	
	long	a = major_a;				/* use 32-bit precision */
	long	b = minor_a;
	
	long	Asquared = a * a;		/* initialize values outside */
	long	TwoAsquared = 2 * Asquared;	/*  of loops */
	long	Bsquared = b * b;
	long	TwoBsquared = 2 * Bsquared;
	
	long	d;
	long	dx,dy;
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
	if (r == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pat == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetError (hDraw, GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */

	pgdDraw = (GDraw*)hDraw;

    pattern = pat;
    dispmode = mode;
    fore_col = fcolor;back_col = bcolor;
    d = Bsquared - Asquared*b + Asquared/4L;
    dx = 0;
    dy = TwoAsquared * b;
    xmin = (short)(r->nXmin + major_a);
    xmax = (short)(r->nXmax - major_a);
    ymin = (short)(r->nYmin + minor_a);
    ymax = (short)(r->nYmax - minor_a);

    while (dx<dy)
    {
		if (d > 0L)
		{
		    pat2lines( hDraw, (short)x, (short)y);
		    --y;
		    dy -= TwoAsquared;
		    d -= dy;
		}

		++x;
		dx += TwoBsquared;
		d += Bsquared + dx;
	}


    d += (3L*(Asquared-Bsquared)/2L - (dx+dy)) / 2L;

    while (y>=0)
    {
		pat2lines( hDraw, (short)x, (short)y);

		if (d < 0L)
		{
		    ++x;
		    dx += TwoBsquared;
		    d += dx;
		}

		--y;
		dy -= TwoAsquared;
		d += Asquared - dy;
	}
}

static void pat2lines( HGDRAW hDraw, short x,short y)
{
	GRect l,d;
	GDraw *pgdDraw;
	pgdDraw = (GDraw*)hDraw;

    l.nXmin = (short)(xmin - x);
    l.nXmax = (short)(xmax + x);
    l.nYmin = l.nYmax = (short)(ymin - y);
    if (incept_rect(&l,&pgdDraw->grClipRect,&d))
	/*  2004.08.26 mod by ILC GEN2ALL-44 >> */
	/*  GPIFillRectおよびPlotLine追加 */
	/* AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fore_col,back_col,dispmode,pattern); */
	{
		switch( pgdDraw->nFillPattern ){
			case FILL_FORE_COLOR:
				GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fore_col,dispmode );
				break;
			case FILL_BACK_COLOR:
				GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,back_col,dispmode );
				break;
			default:
				AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fore_col,back_col,dispmode,pattern);
				break;
		}
	}
	/*  2004.08.26 mod by ILC GEN2ALL-44 << */
    l.nYmin = (short)(ymax + y);
    if(l.nYmin == l.nYmax)
	return;
    l.nYmax = l.nYmin;
    if (incept_rect(&l,&pgdDraw->grClipRect,&d))
	/*  2004.08.26 mod by ILC GEN2ALL-44 >> */
	/*  GPIFillRectおよびPlotLine追加 */
	/* AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fore_col,back_col,dispmode,pattern); */
	{
		switch( pgdDraw->nFillPattern ){
			case FILL_FORE_COLOR:
				GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fore_col,dispmode );
				break;
			case FILL_BACK_COLOR:
				GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,back_col,dispmode );
				break;
			default:
				AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fore_col,back_col,dispmode,pattern);
				break;
		}
	}
	/*  2004.08.26 mod by ILC GEN2ALL-44 << */
}
