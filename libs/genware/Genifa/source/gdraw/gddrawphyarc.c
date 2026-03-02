/*  浮動小数禁止対応 >> */
#ifndef PROHIBIT_FLOATING_DECIMAL
#include <math.h>
#endif
/*  浮動小数禁止対応 << */
#include <stdlib.h>
#include <genifa.h>
#include <gprivate.h>
#include <ovalparam.h>

static void ang_cnvt( HGDRAW hDraw, short angle, short *x, short *y,short a_xmax, short a_ymax, short *xvals);
static void arc_ends_set( HGDRAW hDraw, GPoint *pt,short x,short y,short quad);
static void arc_fat_line( HGDRAW hDraw, short a_omna,short *a_omap,short a_imna,short *a_imap);
static void arc_fill( HGDRAW hDraw, short a_omna,short *a_omap,GColor fcol,GColor bcol);

/*
*
*   <histroy>:  1.00    	新規作成	（2002/07/13)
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
*					patがNULLの場合:(不要)
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/

/* ================================================================== */
void GDDrawPhyArc( HGDRAW hDraw, GRect *r, short major_a, short minor_a, short start, short end, GColor lnecol, GColor fcol, GColor bcol, char *pat, short mode, short pie_flg)
{
	short x,y,*xvals,sx,sy,ex,ey,q;
	short dashed;
	short tmp,i;
	short inner_pixs = 0,outer_pixs;
	GPoint p1,p2;
/*	extern point agswl_p[6];*/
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
    if( major_a < 0 || minor_a < 0)
	return;

	xvals = NULL;

/* calculate parameters for bridging lines in rounded rect */

    xmax = (short)(r->nXmax - major_a);
    xr = xmax - 1;
    xmin = (short)(r->nXmin + major_a);
    xl = xmin + 1;
    ymin = (short)(r->nYmin + minor_a);
    yt = ymin + 1;
    ymax = (short)(r->nYmax - minor_a);
    yb = ymax - 1;

    line_color = lnecol;
    dashed = pgdDraw->nPenDash;
    dispmode = mode;
    omap = imap = NULL;

    x = 0;
    y = minor_a;

    start =  (short)(start % 3600);
    end =  (short)(end % 3600);

    start_q = (short)(start/900);
    end_q = (short)(end/900);

    if(start_q == end_q)
    {
		if(start > end)
		    end_q += 4;		/* wrap it around */
    }
    if(start_q > end_q)
        end_q += 4;		/* wrap around 0 */

    if(ovalmap(hDraw,major_a,minor_a,&xvals,&tmp)==0)
		return;

    ang_cnvt(hDraw,start,&start_x,&start_y,major_a,minor_a,xvals);
    start_inc = ang_inc;
    ang_cnvt(hDraw,end,&end_x,&end_y,major_a,minor_a,xvals);
    end_inc = ang_inc;
    if(pat)
		arc_fill(hDraw,minor_a,xvals,fcol,bcol);
        
    arc_ends_set(hDraw,&ags_pie_start,start_x,start_y,start_q);
    arc_ends_set(hDraw,&ags_pie_end,end_x,end_y,end_q);

    if((pgdDraw->gptPenSize.nX == 1 && pgdDraw->gptPenSize.nY == 1) || lnecol == NOLINE)
    {
		if(lnecol != NOLINE)
		{
			if(dashed)
			{
			 	dash_1_oval(hDraw,major_a,minor_a,r,xvals);
		    }
			else   		/* non dashed single width pen */
			{
				nodash_1_oval(hDraw,major_a,minor_a,r,xvals);
			}

			if(pie_flg)
			{
			    x = (short)((r->nXmin + r->nXmax) / 2);
			    y = (short)((r->nYmin + r->nYmax) / 2);
		        agslcline(hDraw,ags_pie_end.nX,ags_pie_end.nY,x,y,lnecol,dispmode);
			    agslcline(hDraw,x,y,ags_pie_start.nX,ags_pie_start.nY,lnecol,dispmode);
			}
		}
/* 		free(xvals-1); */
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, xvals-1 );
		return;
    }
/*   free(xvals-1); */
	GMMemoryFree( GMEM_SPACE_GDRAW, 0, xvals-1 );

/* pen size > 1 */

	x = (short)((pgdDraw->gptPenSize.nX-1) >> 1);
	y = (short)((pgdDraw->gptPenSize.nY-1) >> 1);
	if( x > major_a)
		major_a = (short)min(x,(r->nXmax - r->nXmin) >> 1);
	if( y > minor_a)
		minor_a = (short)min(y,(r->nYmax - r->nYmin) >> 1);

	x = (short)max(0,x);
	y = (short)max(0,y);
	omja = (short)(major_a + x);
	omna = (short)(minor_a + y);

	x = (short)(pgdDraw->gptPenSize.nX >> 1);
	y = (short)(pgdDraw->gptPenSize.nY >> 1);
	imja = (short)(major_a - x);
	imna = (short)(minor_a - y);
	if(imna > 0 && imja > 0)
	{
		inner_pixs = ovalmap(hDraw,imja,imna,&imap,&ihalf);
		if(inner_pixs == 0)
			return;
	}
	else
	{
		imna = 0;
	}
	
	outer_pixs = ovalmap(hDraw,omja,omna,&omap,&ohalf);
	if(outer_pixs == 0)
	{
		if(imap)
		{
/* 			free(imap-1); */
			GMMemoryFree( GMEM_SPACE_GDRAW, 0, imap-1 );
		}
		return;
	}

	ang_cnvt(hDraw,start,&sx,&sy,omja,omna,omap);
	ang_cnvt(hDraw,end,&ex,&ey,omja,omna,omap);

	if(dashed)
	{
		for(q = start_q; q <= end_q; q++)
		{
			end_y = start_x = 0;
			end_x = (short)(major_a + 10);		/* more than enough for whole section */
			if( q == end_q)
			{										/*  set up endpoints */
				if(q & 1)
				{
					end_x = ex;
					end_y = ey;
				}
				else
				{
					start_x = ex;
					start_y = ey;
				}
			}
			if( q == start_q)
			{
				if(q & 1)
				{
					start_x = sx;
					start_y = sy;
				}
				else
				{
					end_x = sx;
					end_y = sy;
				}
			}
			dash_curve_1(hDraw,inner_pixs,outer_pixs,(short)(q & 3));
		}
	}
	else		/* wide pen, no dash */
	{
		arc_fat_line(hDraw,omna,omap,imna,imap);
	}

	if(omap)
/* 		free(omap-1); */
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, omap-1 );
	if(imap)
/* 		free(imap-1); */
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, imap-1 );
	if(pie_flg)
	{
		x = (short)((r->nXmin + r->nXmax) / 2);
		y = (short)((r->nYmin + r->nYmax) / 2);
		i = agslcline(hDraw,ags_pie_end.nX,ags_pie_end.nY,x,y,lnecol,dispmode);
		p1 = pgdDraw->gpwWideLine.gptData[2];
		p2 = pgdDraw->gpwWideLine.gptData[3];
		if( agslcline(hDraw,x,y,ags_pie_start.nX,ags_pie_start.nY,lnecol,dispmode))
		{		/* only join line if it is drawn !! */
			arc_ends_set(hDraw,&pgdDraw->gpwWideLine.gptData[2],sx,sy,start_q);
			pgdDraw->gpwWideLine.gptData[3] = pgdDraw->gpwWideLine.gptData[2];
			ags_line_join(hDraw,ags_pie_start.nX,ags_pie_start.nY,lnecol,dispmode);
		}
		if(i)
		{		/* only join line if it is drawn !! */
			arc_ends_set(hDraw,&pgdDraw->gpwWideLine.gptData[2],ex,ey,end_q);
			pgdDraw->gpwWideLine.gptData[3] = pgdDraw->gpwWideLine.gptData[2];
			pgdDraw->gpwWideLine.gptData[0] = p1;
			pgdDraw->gpwWideLine.gptData[1] = p2;
			ags_line_join(hDraw,ags_pie_end.nX,ags_pie_end.nY,lnecol,dispmode);
		}
	}
}

/*  浮動小数禁止対応 >> */
#ifdef PROHIBIT_FLOATING_DECIMAL
static unsigned long tanTable[91]=
{
0,
1143,
2288,
3434,
4582,
5733,
6888,
8046,
9210,
10379,
11555,
12738,
13930,
15130,
16339,
17560,
18792,
20036,
21293,
22565,
23853,
25156,
26478,
27818,
29178,
30559,
31964,
33392,
34846,
36327,
37837,
39377,
40951,
42559,
44204,
45888,
47614,
49384,
51202,
53069,
54991,
56969,
59008,
61113,
63287,
65535,
67864,
70278,
72785,
75390,
78102,
80930,
83882,
86969,
90202,
93595,
97161,
100916,
104879,
109070,
113511,
118230,
123255,
128621,
134368,
140542,
147196,
154393,
162207,
170726,
180058,
190330,
201698,
214358,
228550,
244583,
262850,
283867,
308322,
337152,
371672,
413777,
466311,
533746,
623531,
749077,
937204,
1250494,
1876688,
3754488,
0
};
#endif
/*  浮動小数禁止対応 << */

static void ang_cnvt( HGDRAW hDraw, short angle, short *x, short *y,short a_xmax, short a_ymax, short *xvals)
{
	long y1,ratio;
	short *sp,last_x;
/*  浮動小数禁止対応 >> */
#ifndef PROHIBIT_FLOATING_DECIMAL
	float ftmp;
#endif
/*  浮動小数禁止対応 << */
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
	if (x == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (y == NULL) {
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

    if( angle == 900 || angle == 2700)
    {
	*y =  a_ymax;
	*x = 0;
	ang_inc = 0L;
	return;
    }
/*  浮動小数禁止対応 >> */
#ifdef PROHIBIT_FLOATING_DECIMAL
	if(angle == 1800 || angle == 3600){
		ratio = 0;	/*  tan pi doesn't return exactry 0!! */
        ang_inc = a_xmax * 0x10000L;
	}else{
		ratio = 0;
		if( angle >= 0 && angle < 900 ){
			/* 0 <= angle < 90 */
			ratio = tanTable[angle/10];
			ang_inc = tanTable[90 - (angle/10)];
		}else if(  angle > 900 && angle < 1800 ){
			/* 90 < angle < 180 */
			ratio = tanTable[180 - (angle/10)];
			ang_inc = tanTable[90 - (180 - (angle/10))];
		}else if(  angle > 1800 && angle < 2700 ){
			/* 180 < angle < 270 */
			ratio = tanTable[(angle/10)-180];
			ang_inc = tanTable[90 - ((angle/10)-180)];
		}else if(  angle > 2700 && angle < 3600 ){
			/* 270 < angle < 360 */
			ratio = tanTable[360 - (angle/10)];
			ang_inc = tanTable[90 - (360 - (angle/10))];
		}
		if( ratio == 0 ){
			ang_inc = a_xmax * 0x10000L;
		}
	}
#else
	if(angle == 1800 || angle == 3600)
		ftmp = 0;	/*  tan pi doesn't return exactry 0!! */
	else
	    ftmp = (float)fabs(tan((float)angle * PI/1800.0));
    ratio = (long)(ftmp * (float)0x10000L);
/*  ratio = ratio > 0 ? ratio : -ratio;*/
    if(ftmp == 0)
        ang_inc = a_xmax * 0x10000L;
    else
		ang_inc = (long)(0x10000L / ftmp);
#endif
/*  浮動小数禁止対応 << */

    y1 = (long)(a_ymax) * 0x10000L;
    for(sp = xvals; y1 > 0; sp++,y1 -= 0x10000)
    {
	if(*sp == 0)
	    continue;
	if((y1 / *sp) <= ratio)
	    break;
    }
    *y = (short)(y1>>16);
    *x = *sp--;
    last_x = (short)((sp >= xvals) ? *sp : 0);
    while(*x && (*x > last_x) && ((y1 / *x) < ratio))
	(*x)--;
}


/* ================================================================== */
static void arc_ends_set( HGDRAW hDraw, GPoint *pt,short x,short y,short quad)
{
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
	if (pt == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	pt->nX = (short)(xmax + x);
	pt->nY = (short)(ymin + y);
	switch(quad & 3)
	{
		case 0:		pt->nY = (short)(ymin - y);break;
		case 1:		pt->nY = (short)(ymin - y);
					pt->nX = (short)(xmax - x);break;
		case 2:		pt->nX = (short)(xmax - x);break;
	}
}



/* arc is drawn as with two bounding lines, normally these lines are
 * the x and y axis. if end or start is in current quadrant, then either
 * one or both of these are 'moved'
 * mv_1 moves the line closest to the Y axis,
 * mv_2 moves the line closest to the X axis,
 */
static void arc_fat_line( HGDRAW hDraw, short a_omna,short *a_omap,short a_imna,short *a_imap)
{
GRect l,d;
short y,*a_ovals,xa,xb;
short q,mv_1,mv_2;
long x1,x2,x1_inc=0,x2_inc=0;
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
	if (a_omap == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (a_imap == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	for(q = start_q; q <= end_q; q++)
	{
		mv_1 = mv_2 = FALSE;
		if(q == start_q)
		{
			if(q & 1)
			{
				mv_1 = TRUE;
				x1_inc = start_inc;
			}
			else
			{
				mv_2 = TRUE;
				x2_inc = start_inc;
			}
		}
		if(q == end_q)
		{
			if(q & 1)
			{
				mv_2 = TRUE;
				x2_inc = end_inc;
			}
			else
			{
				mv_1 = TRUE;
				x1_inc = end_inc;
			}
		}
		a_ovals = a_omap + a_omna;
		ivals = a_imap + a_imna;
		y = 0;
		x1 = x2 = 0;
		switch(q & 3)
		{
		case 0:						/* upper right */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmin = (short)(xmax + (short)(x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmin = xmax;
				if( y < a_imna)
				{
					xb = (short)(xmax + *ivals--);
					l.nXmin = (short)max(xb,l.nXmin);
				}
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmax = (short)(xmax + xa);
				l.nYmin = l.nYmax = (short)(ymin - y);
				if(  l.nXmax >= l.nXmin && GRInceptRect(&l,&pgdDraw->grClipRect,&d))
					GDDrawPhysicalSolidRect(hDraw,d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);
				y++;
			}
			break;

		case 1:						/* upper left */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmax = (short)(xmin - (short)(x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmax = xmin;
				if( y < a_imna)
				{
					xb = (short)(xmin - *ivals--);
					l.nXmax = (short)min(xb,l.nXmax);
				}
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmin = (short)(xmin - xa);
				l.nYmin = l.nYmax = (short)(ymin - y);
				if(  l.nXmax >= l.nXmin && GRInceptRect(&l,&pgdDraw->grClipRect,&d))
					GDDrawPhysicalSolidRect(hDraw,d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);
				y++;
			}
			break;

		case 2:						/* lower left */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmax = (short)(xmin - (x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmax = xmin;
				if( y < a_imna)
				{
					xb = (short)(xmin - *ivals--);
					l.nXmax = (short)min(xb,l.nXmax);
				}
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmin = (short)(xmin - xa);
				l.nYmin = l.nYmax = (short)(ymin + y);
				if(  l.nXmax >= l.nXmin && GRInceptRect(&l,&pgdDraw->grClipRect,&d))
					GDDrawPhysicalSolidRect(hDraw,d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);
				y++;
			}
			break;

		case 3:												/* lower right */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmin = (short)(xmax + (x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmin = xmax;
				if( y < a_imna)
				{
					xb = (short)(xmax + *ivals--);
					l.nXmin = (short)max(xb,l.nXmin);
				}
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmax = (short)(xmax + xa);
				l.nYmin = l.nYmax = (short)(ymin + y);
				if(  l.nXmax >= l.nXmin && GRInceptRect(&l,&pgdDraw->grClipRect,&d))
					GDDrawPhysicalSolidRect(hDraw,d.nXmin, d.nYmin, d.nXmax, d.nYmax, line_color, dispmode);
				y++;
			}
			break;
		}
	}
}


/* ------------------------------------------------------------------ */
/* arc is drawn as with two bounding lines, normally these lines are
 * the x and y axis. if end or start is in current quadrant, then either
 * one or both of these are 'moved'
 * mv_1 moves the line closest to the Y axis,
 * mv_2 moves the line closest to the X axis,
 */
static void arc_fill( HGDRAW hDraw, short a_omna,short *a_omap,GColor fcol,GColor bcol)
{
	GRect l,d;
	short y,*a_ovals,xa;
	short q,mv_1,mv_2;
	long x1,x2,x1_inc=0,x2_inc=0;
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
	if (a_omap == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	for(q = start_q; q <= end_q; q++)
	{
		mv_1 = mv_2 = FALSE;
		if(q == start_q)
		{
			if(q & 1)
			{
				mv_1 = TRUE;
				x1_inc = start_inc;
			}
			else
			{
				mv_2 = TRUE;
				x2_inc = start_inc;
			}
		}
		if(q == end_q)
		{
			if(q & 1)
			{
				mv_2 = TRUE;
				x2_inc = end_inc;
			}
			else
			{
				mv_1 = TRUE;
				x1_inc = end_inc;
			}
		}
		a_ovals = a_omap + a_omna;
		y = 0;
		x1 = x2 = 0;
		switch(q & 3)
		{
		case 0:						/* upper right */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmin = (short)(xmax + (short)(x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmin = xmax;
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmax = (short)(xmax + xa);
				l.nYmin = l.nYmax = (short)(ymin - y);
				if( GRInceptRect(&l,&pgdDraw->grClipRect,&d))
				/*  2004.08.26 mod by ILC GEN2ALL-44 >> */
				/*  GPIFillRectおよびPlotLine追加 */
					/* AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern); */
				{
					switch( pgdDraw->nFillPattern ){
						case FILL_FORE_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,dispmode );
							break;
						case FILL_BACK_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,bcol,dispmode );
							break;
						default:
					AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern);
							break;
					}
				}
				/*  2004.08.26 mod by ILC GEN2ALL-44 << */
				y++;
			}
			break;
		case 1:						/* upper left */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmax = (short)(xmin - (short)(x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmax = xmin;
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmin = (short)(xmin - xa);
				l.nYmin = l.nYmax = (short)(ymin - y);
				if (GRInceptRect(&l,&pgdDraw->grClipRect,&d))
				/*  2004.08.26 mod by ILC GEN2ALL-44 >> */
				/*  GPIFillRectおよびPlotLine追加 */
					/* AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern); */
				{
					switch( pgdDraw->nFillPattern ){
						case FILL_FORE_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,dispmode );
							break;
						case FILL_BACK_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,bcol,dispmode );
							break;
						default:
							AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern);
							break;
					}
				}
				/*  2004.08.26 mod by ILC GEN2ALL-44 << */
				y++;
			}
			break;

		case 2:						/* lower left */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmax = (short)(xmin - (short)(x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmax = xmin;
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmin = (short)(xmin - xa);
				l.nYmin = l.nYmax = (short)(ymin + y);
				if (GRInceptRect(&l,&pgdDraw->grClipRect,&d))
				/*  2004.08.26 mod by ILC GEN2ALL-44 >> */
				/*  GPIFillRectおよびPlotLine追加 */
					/* AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern); */
				{
					switch( pgdDraw->nFillPattern ){
						case FILL_FORE_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,dispmode );
							break;
						case FILL_BACK_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,bcol,dispmode );
							break;
						default:
							AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern);
							break;
					}
				}
				/*  2004.08.26 mod by ILC GEN2ALL-44 << */
				y++;
			}
			break;

		case 3:												/* lower right */
			while(y <= a_omna)
			{
				xa = *a_ovals--;
				if(mv_1)
				{
					x1 = x1 + x1_inc;
					l.nXmin = (short)(xmax + (short)(x1 >> 16));
					if(xa < (x1 >> 16))
						break;				/* finished */
				}
				else
					l.nXmin = xmax;
				if(mv_2)
				{
					x2 = x2 + x2_inc;
					if(xa <= (x2 >> 16))
						mv_2 = FALSE;
					else
						xa = (short)(x2 >> 16);
				}
				l.nXmax = (short)(xmax + xa);
				l.nYmin = l.nYmax = (short)(ymin + y);
				if (GRInceptRect(&l,&pgdDraw->grClipRect,&d))
				/*  2004.08.26 mod by ILC GEN2ALL-44 >> */
				/*  GPIFillRectおよびPlotLine追加 */
					/* AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern); */
				{
					switch( pgdDraw->nFillPattern ){
						case FILL_FORE_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,dispmode );
							break;
						case FILL_BACK_COLOR:
							GDDrawPhysicalSolidRect( hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,bcol,dispmode );
							break;
						default:
							AGS_PHRECT(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,fcol,bcol,dispmode,pattern);
							break;
					}
				}
				/*  2004.08.26 mod by ILC GEN2ALL-44 << */
				y++;
			}
			break;
		}
	}
}
/* ------------------------------------------------------------------ */
