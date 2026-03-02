#include <stdlib.h>
#include <genifa.h>
#include <gprivate.h>
#include <ovalparam.h>


static void Set4lines( HGDRAW hDraw, int ox, int ix, int y);

/*
*
*   <histroy>:  1.00    	新規作成
*
*	<summary>:	太線 or Dash or クリップあり　の円を描く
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
*/

/* ================================================================== */
/* general oval and rounded rect drawing code */
/* all data is in physical coordinates */

void GDDrawPhyConditionalOval( HGDRAW hDraw, short major_a,short minor_a,GRect *r,GColor color,short mode)
{
	int	x,y;
	short dashed;
	short *xvals,tmp;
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

	pgdDraw = (GDraw*)hDraw;

    if( major_a < 0 || minor_a < 0)
		return;

/* calculate parameters for bridging lines in rounded rect */

    xmax = (short)(r->nXmax - major_a);
    xr = xmax - 1;
    xmin = (short)(r->nXmin + major_a);
    xl = xmin + 1;
    ymin = (short)(r->nYmin + minor_a);
    yt = ymin + 1;
    ymax = (short)(r->nYmax - minor_a);
    yb = ymax - 1;

    line_color = color;
    dashed = pgdDraw->nPenDash;
    dispmode = mode;
    omap = imap = NULL;

    start_q = 0;end_q = 3;
    end_x = major_a;end_y = 0;
    start_x = major_a;start_y = 0;

    if(pgdDraw->gptPenSize.nX == 1 && pgdDraw->gptPenSize.nY == 1)
    {
		if(ovalmap(hDraw, major_a,minor_a,&xvals,&tmp) == 0)
		    return;

		if(dashed)
		    dash_1_oval(hDraw, major_a,minor_a,r,xvals);
		else		/* non dashed single width pen */
		    nodash_1_oval(hDraw, major_a,minor_a,r,xvals);

		if(yt <= yb)	/* closing line for rrects */
		    agslcline(hDraw, r->nXmax,(short)yb,r->nXmax,(short)yt,line_color,dispmode);

/* 		free(xvals-1); */
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, xvals-1 );
    }
    else	/* pen size > 1 */
    {
    short xa,xb;
    short inner_pixs = 0,outer_pixs;

		x = (pgdDraw->gptPenSize.nX-1) >> 1;
		y = (pgdDraw->gptPenSize.nY-1) >> 1;
		if( x > major_a)
		    major_a = (short)min(x,(r->nXmax - r->nXmin) >> 1);
		if( y > minor_a)
		    minor_a = (short)min(y,(r->nYmax - r->nYmin) >> 1);

		x = max(0,x);
		y = max(0,y);
		omja = (short)(major_a + x);
		omna = (short)(minor_a + y);

		x = pgdDraw->gptPenSize.nX >> 1;
		y = pgdDraw->gptPenSize.nY >> 1;
		imja = (short)(major_a - x);
		imna = (short)(minor_a - y);
		if(imna > 0 && imja > 0)
		{
		    inner_pixs = ovalmap(hDraw, imja,imna,&imap,&ihalf);
		    if(inner_pixs == 0)
				return;
		}
		else
		    imna = 0;
		outer_pixs = ovalmap(hDraw, omja,omna,&omap,&ohalf);
		if(outer_pixs == 0)
		{
		    if(imap)
		    {
/* 				free(imap-1); */
				GMMemoryFree( GMEM_SPACE_GDRAW, 0, imap-1 );
		    }
		    return;
		}

		if(dashed)
		{
		    end_y = start_x = 0;
		    end_x = (short)(major_a + 10);	/* more than enough */
		    dash_curve_1(hDraw, inner_pixs,outer_pixs,0);
		    if(xl <= xr)
				agslcline(hDraw, (short)(xr),r->nYmin,(short)(xl),r->nYmin,color,mode);
		    dash_curve_1(hDraw, inner_pixs,outer_pixs,1);
		    if(yt <= yb)
				agslcline(hDraw, r->nXmin,(short)(yt),r->nXmin,(short)(yb),color,mode);
		    dash_curve_1(hDraw, inner_pixs,outer_pixs,2);
		    if(xl <= xr)
				agslcline(hDraw, (short)(xl),r->nYmax,(short)(xr),r->nYmax,color,mode);
		    dash_curve_1(hDraw, inner_pixs,outer_pixs,3);
		    if(yt <= yb)
				agslcline(hDraw, r->nXmax,(short)(yb),r->nXmax,(short)(yt),color,mode);
		}
		else	/* wide pen, no dash */
		{
		short *a_ivals,*a_ovals;
		    a_ovals = omap;
		    a_ivals = imap;
		    xb = 0;
		    y = omna;
		    while(y >= 0)
		    {
				xa = *a_ovals++;			/* outer x */
				if(y < imna)
				    xb = *a_ivals++;
				Set4lines(hDraw, xa, xb, y);		/* inner x */
				y--;
		    }
		    if(xl <= xr)
		    {
				agslcline(hDraw, (short)(xl),r->nYmin,(short)(xr),r->nYmin,color,mode);
				agslcline(hDraw, (short)(xl),(short)(r->nYmax+1),(short)(xr),(short)(r->nYmax+1),color,mode);
		    }
		    if(yt <= yb)
		    {
				agslcline(hDraw, r->nXmin,(short)(yt),r->nXmin,(short)(yb+1),color,mode);
				agslcline(hDraw, r->nXmax,(short)(yt),r->nXmax,(short)(yb+1),color,mode);
		    }
		}
		if(omap)
/* 		    free(omap-1); */
			GMMemoryFree( GMEM_SPACE_GDRAW, 0, omap-1 );
		if(imap)
/* 		    free(imap-1); */
			GMMemoryFree( GMEM_SPACE_GDRAW, 0, imap-1 );
    }
}

/* ------------------------------------------------------------------ */
static void Set4lines( HGDRAW hDraw, int ox, int ix, int y)	/* set pixels by symmetry in 4 quadrants */
{
	GRect line,d;
	short x1,x2,x3,x4,a_yt,a_yb;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

    if(ox == 0)
	return;
    x1 = (short)(xmin - ox);
    x2 = (short)(xmin - ix);
    x3 = (short)(xmax + ix);
    x4 = (short)(xmax + ox);
    a_yt = (short)(ymin - y);
    a_yb = (short)(ymax + y);

    if(x2 == x3)
	x3++;
    if(a_yt != a_yb)
    {
	line.nXmin = x1;		/* top left */
	line.nXmax = x2;
	line.nYmin = line.nYmax = a_yt;
	if (incept_rect(&line,&pgdDraw->grClipRect,&d))
	    AGS_FRECT(hDraw, d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);

	    line.nXmin = x3;		/* top right */
	    line.nXmax = x4;
	    if (incept_rect(&line,&pgdDraw->grClipRect,&d))
		AGS_FRECT(hDraw, d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);
    }
    line.nXmin = x1;			/* bottom left */
    line.nXmax = x2;
    line.nYmin = line.nYmax = a_yb;
    if (incept_rect(&line,&pgdDraw->grClipRect,&d))
	AGS_FRECT(hDraw, d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);

    line.nXmin = x3;			/* bottom right */
    line.nXmax = x4;
    if (incept_rect(&line,&pgdDraw->grClipRect,&d))
	AGS_FRECT(hDraw, d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);
}
