#include <genifa.h>
#include <gprivate.h>
#include <ovalparam.h>


/*
*
*   <histroy>:  1.00    	新規作成	
*
*	<summary>:	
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
*					xvalsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void GDDrawDashOval( HGDRAW hDraw, short major_a,short minor_a,GRect *r,short *xvals)
{
	short x,y,*xmap;
	short dash_count;
	char *dp;
	short ex,ey;
	short q;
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
#ifdef CHECK_PARAMETER
	if (xvals == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif


	pgdDraw = (GDraw*)hDraw;

    xmap = xvals;

    for(q = start_q; q <= end_q; q++)
    {
	if( q == end_q)
	{
	    ex = end_x;
	    ey = end_y;
	}
	else
	{
	    if( q & 1)
	    {
		ex = (short)(major_a+1);
		ey = -1;
	    }
	    else
	    {
		ex = -1;
		ey = (short)(minor_a+1);
	    }
	}
        if( q & 1)
	{			/* set start for quadrants 1 & 3*/
        xvals = xmap;
	    y = minor_a;
	    x = 0;
	    if( q == start_q)
	    {
		while( y > start_y && x < start_x)
		{		/* skip to start */
		    if(x == *xvals)
		    {
			y--;
			xvals++;
		    }
		    else
			x++;
		}
	    }
	}
	else
	{			/* set start for quadrants 0 & 2*/
	    xvals = xmap + minor_a;
	    y = -1;
	    x = major_a;
	    if( q == start_q)
	    {
		while( y < start_y && x > start_x)
		{		/* skip to start */
		    if(x == *xvals)
		    {
			y++;
			xvals--;
		    }
		    else
			x--;
		}
	    }
	}
	dash_count = pgdDraw->nDashOffset;
/*	AGS_DISP_ON(dispmode,line_color);*/
	switch(q & 3)		/* '91.12.14 by R.Swan */
	{
	case 0:			/* upper right */
		while(x > 0 ) /* upper right */
		{
		    if(x == *xvals)
		    {
			y++;
			xvals--;
		    }
		    else
			x--;
		    dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][dash_count>>3];
		    if( (1 << (dash_count & 7)) & *dp)
		    {
			if(y == 0)	/* omit bottoms */
			    continue;
#if 0
				AGS_PLOT(hDraw, xmax+x, ymin-y);	/* upper right */
#else
				if( xmax+x >= pgdDraw->grClipRect.nXmin && pgdDraw->grClipRect.nXmax >= xmax+x &&
					ymin-y >= pgdDraw->grClipRect.nYmin && pgdDraw->grClipRect.nYmax >= ymin-y ){
/* 2005.02.23 GPIをコールするように修正>> */
/* 					pgdftDraw->GDPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmax+x), (short)(ymin-y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode );  */
					GDMPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmax+x), (short)(ymin-y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode ); 
/* 2005.02.23 GPIをコールするように修正<< */
				}
#endif
		    }
		    ++dash_count;
		    dash_count &= 0x3f;
		    if( x <= ex && y >= ey)
		        break;				/* end of the road */
		}
		break;
	case 1:			/* upper left */
		while(y > 0)
		{
		    if(x == *xvals)
		    {
			y--;
			xvals++;
		    }
		    else
			x++;
		    dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][dash_count>>3];
		    if( (1 << (dash_count & 7)) & *dp)
		    {
			if( x == 0 || y == 0)	/* omit bottoms and rights */
			    continue;
#if 0
			AGS_PLOT(hDraw, xmin-x, ymin-y);
#else
				if( xmin-x >= pgdDraw->grClipRect.nXmin && pgdDraw->grClipRect.nXmax >= xmin-x &&
					ymin-y >= pgdDraw->grClipRect.nYmin && pgdDraw->grClipRect.nYmax >= ymin-y ){
/* 2005.02.23 GPIをコールするように修正>> */
/* 					pgdftDraw->GDPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmin-x), (short)(ymin-y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode );  */
					GDMPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmin-x), (short)(ymin-y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode ); 
/* 2005.02.23 GPIをコールするように修正<< */
				}
#endif
		    }
		    ++dash_count;
		    dash_count &= 0x3f;
		    if( x >= ex && y <= ey)
		        break;				/* end of the road */
		}
		break;
	case 2:			/* lower left */
		while(x > 0) /* lower left */
		{
		    if(x == *xvals)
		    {
			y++;
			xvals--;
		    }
		    else
			x--;
		    dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][dash_count>>3];
		    if( (1 << (dash_count & 7)) & *dp)
		    {
			if( x == 0)		/* omit rights */
		            continue;
#if 0
			AGS_PLOT(hDraw, xmin-x, ymax+y);			/* lower left */
#else
				if( xmin-x >= pgdDraw->grClipRect.nXmin && pgdDraw->grClipRect.nXmax >= xmin-x &&
					ymax+y >= pgdDraw->grClipRect.nYmin && pgdDraw->grClipRect.nYmax >= ymax+y ){
/* 2005.02.23 GPIをコールするように修正>> */
/* 					pgdftDraw->GDPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmin-x), (short)(ymax+y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode );  */
					GDMPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmin-x), (short)(ymax+y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode ); 
/* 2005.02.23 GPIをコールするように修正<< */
				}
#endif
		    }
		    ++dash_count;
		    dash_count &= 0x3f;
		    if( x <= ex && y >= ey)
		        break;				/* end of the road */
		}
		break;
	case 3:						/* lower right */
		while(y > 0) /* lower right */
		{
		    if(x == *xvals)
		    {
			y--;
			xvals++;
		    }
		    else
			x++;
		    dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][dash_count>>3];
		    if( (1 << (dash_count & 7)) & *dp)
		    {
#if 0
			AGS_PLOT(hDraw, xmax+x, ymax+y);				/* lower right */
#else
				if( xmax+x >= pgdDraw->grClipRect.nXmin && pgdDraw->grClipRect.nXmax >= xmax+x &&
					ymax+y >= pgdDraw->grClipRect.nYmin && pgdDraw->grClipRect.nYmax >= ymax+y ){
/* 2005.02.23 GPIをコールするように修正>> */
/* 					pgdftDraw->GDPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmax+x), (short)(ymax+y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode );  */
					GDMPlotPixel( hDraw, pgdDraw->hDrawVram, (short)(xmax+x), (short)(ymax+y), pgdDraw->gcPenColor, pgdDraw->nDrawingMode ); 
/* 2005.02.23 GPIをコールするように修正<< */
				}
#endif
		    }
		    ++dash_count;
		    dash_count &= 0x3f;
		    if( x >= ex && y <= ey)
		        break;				/* end of the road */
		}
		break;
	}
/*	AGS_DISP_OFF();*/
	pgdDraw->nDashOffset = dash_count;
	if(q != end_q)
	{
	    switch(q & 3)
	    {
		case 0:
		    if(xl <= xr)
/* 2004/5/10　RRECT >> */
#if 0
			agslcline(hDraw,(short)(xr),r->nYmin,(short)(xl),r->nYmin,line_color,dispmode);
#else
			agslcline(hDraw,(short)(xr+1),r->nYmin,(short)(xl-1),r->nYmin,line_color,dispmode);
#endif
/* 2004/5/10　RRECT << */
		    break;
		case 1:
		    if(yt <= yb)
			agslcline(hDraw,r->nXmin,(short)(yt),r->nXmin,(short)(yb),line_color,dispmode);
		    break;
		case 2:
		    if(xl <= xr)
/* 2004/5/10　RRECT >> */
#if 0
			agslcline(hDraw,(short)(xl),r->nYmax,(short)(xr),r->nYmax,line_color,dispmode);
#else
			agslcline(hDraw,(short)(xl-1),r->nYmax,(short)(xr+1),r->nYmax,line_color,dispmode);
#endif
/* 2004/5/10　RRECT << */
		    break;
		case 3:
		    if(yt <= yb)
			agslcline(hDraw,r->nXmax,(short)(yb),r->nXmax,(short)(yt),line_color,dispmode);
		    break;
	    }
	}
    }
}
