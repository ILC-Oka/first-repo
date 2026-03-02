#include <genifa.h>
#include <gprivate.h>
#include <ovalparam.h>

static void shift1(short *val,short offset,short count);
static void shift2(short *val,short offset,short count);
static void process_it( HGDRAW hDraw, short x1,short y1,short x2,short y2,short *op,short seg);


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
*/

/* ------------------------------------------------------------------ */
/* paints one quadrant of a curve 
 * builds up x contour of curve section and passes start and end pixel
 * count to process(). Quadrant traversed is always bottom right, and it is 
 * traversed with decreasing Y, increasing 'X'. Process() calculates three 
 * remaining sides, and reflects result into correct quadrant.
 *
 * start at start_x, start_y, traverse around outside edge passing chunks 
 * to process() until we reach end_x,end_y.
 *
 * format of 'special' poly points list is (all in physical cordinates):
 * normal points:
 *	x1,y1,			normal poly point
 *	x2,y2,			normal point
 * then curly bit
 *	x3,y3,			normal point, start of curve
 *	POLY_CURVE_LIST,y3,	curve flag, min y == min(y3,y4)
 *	*list,			pointer to list of absolute xvals, 
 *				in ascending y order.
 *	x4,y4,			normal point, end point of curve
 * then as per normal:
 *	x5,y5			normal poly point
 *	x6,y7			etc.....
 *
 */

void GDDrawCurve( HGDRAW hDraw, short inner_pixs,short outer_pixs,short seg)
{
	short x1=0;
	short y1=0;
	short op[DASH_PAT_SIZE * 8 + 1];
	short i=0,on;
	short last_x=0,last_y=0,outer_x=0,outer_y=0;
	char *dp;
	short dash_count,dash_inc;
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

    if(seg & 1)
    {			/* quadrants 1 & 3 */
	dash_inc = 1;
	dash_count = ags_dash_offset;
	pix_num = outer_pixs;
    }
    else
    {			/* quadrants 0 & 2 */
	dash_inc = -1;
        if(seg == start_q)
	{
	    ovals = omap;
	    outer_y = omna;
	    pix_num = 0;
	    outer_x = 0;
	    while(outer_y >= end_y && outer_x <= end_x)
	    {
		if(outer_x == *ovals)		/* move to next outside pixel */
		{
		    outer_y--;
		    ovals++;
		    if(outer_y <= ohalf)
			pix_num++;
		}
		else
		{
		    outer_x++;
		    if(outer_y > ohalf)
			pix_num++;			/* must count outside pixels */
		}
	    }
	}
	else
	    pix_num = outer_pixs;
	dash_count = (short)(((ags_dash_offset + pix_num) & 0x3f)-1);
    }
    ags_dash_offset = (short)((ags_dash_offset + pix_num) & 0x3f);

    ovals = omap;
    ivals = imap;
    outer_y = omna;

    inner_inc = (long)inner_pixs;
    inner_inc = (inner_inc << 16) / outer_pixs;
    inner_y = imna;
    inner_pix_num = 0;
    on = FALSE;
    pix_num = 0;
    outer_x = inner_x = 0;
    while(outer_y > start_y && outer_x < start_x)
    {
	if(outer_x == *ovals)		/* move to next outside pixel */
	{
	    outer_y--;
	    ovals++;
	    if(outer_y <= ohalf)
		pix_num++;
	}
	else
	{
	    outer_x++;
	    if(outer_y > ohalf)
		pix_num++;			/* must count outside pixels */
	}
    }
    while(outer_y >= end_y && outer_x <= end_x)
    {
	dp = &pgdDraw->cDashPatterns[pgdDraw->nPenDash-1][dash_count>>3];
	if((1 << (dash_count & 7)) & *dp)
	{	/* on */
	    if(!on)
	    {
		i = 0;
		on = TRUE;
		last_x = x1 = outer_x;
		last_y = y1 = outer_y;
		start_pix = pix_num;
	    }
	    else
	    {
		if(last_y != outer_y)
		{
		    op[i++] = last_x;
		    last_y = outer_y;
		}
		last_x = outer_x;
	    }
	}
	else	/* off */
	{
	    if(on)
	    {
		on = FALSE;
		op[i] = outer_x;
		process_it(hDraw,x1,y1,last_x,last_y,op,seg);
	    }
	}
	if(outer_x == *ovals)		/* move to next outside pixel */
	{
	    outer_y--;
	    ovals++;
	    if(outer_y <= ohalf)
	    {
		pix_num++;
		dash_count = (short)(dash_count + dash_inc);
		dash_count &= 0x3f;
	    }
	}
	else
	{
	    outer_x++;
	    if(outer_y > ohalf)
	    {
		pix_num++;			/* must count outside pixels */
		dash_count = (short)(dash_count + dash_inc);
		dash_count &= 0x3f;
	    }
	}
    }
    if(on)		/* finish of partial segment if started */
    {
	op[i] = outer_x;
	process_it(hDraw,x1,y1,last_x,last_y,op,seg);
    }
}


/* ------------------------------------------------------------------ */
static void shift1(short *val,short offset,short count)
{
#ifdef CHECK_PARAMETER
	if (val == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

    while(count-- >= 0 )
    {
	*val = (short)(*val + offset);
	val++;
    }
}
/* ------------------------------------------------------------------ */
static void shift2(short *val,short offset,short count)
{
#ifdef CHECK_PARAMETER
	if (val == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

    while(count-- >= 0 )
    {
	*val = (short)(offset - *val);
	val++;
    }
}
/* ------------------------------------------------------------------ */
/* given pixel 'number' of start and end of outer curve, and 
   intermediate outer x vals in op
   build poly of required segment */
static void process_it( HGDRAW hDraw, short x1,short y1,short x2,short y2,short *op,short seg)
{
	GPoint p[8];
	GPoly ph;
	void *pp;
	short last_y=0,i=0,x3=0,y3=0,x4=0,y4=0;
	short ip[DASH_PAT_SIZE * 8 + 1];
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
	if (op == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

    last_y = -1;
    start_pix = (short)(((long) start_pix * inner_inc + 0x8000L) >> 16);
    end_pix = (short)(((long) (pix_num-1) * inner_inc + 0x8000L) >> 16);

    i = 0;
    while(inner_y >= 0)
    {
	if(inner_pix_num == start_pix)
	{
	    y4 = inner_y;
	    x4 = inner_x;
	    last_y = inner_y;
	    ip[i++] = inner_x;
	}
	if(inner_pix_num == end_pix)
	    break;
	if(inner_x == *ivals)
	{
	    inner_y--;
	    ivals++;
	    if(inner_y <= ihalf)
		inner_pix_num++;	/* must count inside pixels */
	}
	else
	{
	    inner_x++;
	    if(inner_y > ihalf)
		inner_pix_num++;	/* must count inside pixels */
	}
	if(inner_pix_num > start_pix)
	{
	    if(inner_y != last_y)
	    {
		ip[i++] = inner_x;
		last_y = inner_y;
	    }
	}
    }
    if(last_y < 0)
	return;		/* to catch any rounding errors */
    ip[i] = inner_x;
    y3 = inner_y;
    x3 = inner_x;

    p[1].nX = POLY_CURVE_LIST;
    p[5].nX = POLY_CURVE_LIST;
    pp = &p[2].nX;
    *(short **)pp = &op[0];
    pp = &p[6].nX;
    *(short **)pp = &ip[0];

    switch(seg)
    {
    case 0:
		shift1(op,xmax,(short)(y1-y2+1));
		shift1(ip,xmax,(short)(y4-y3+1));
		x1 = (short)(xmax + x1);
		y1 = (short)(ymin - y1);
		x2 = (short)(xmax + x2);
		y2 = (short)(ymin - y2);
		x3 = (short)(xmax + x3);
		y3 = (short)(ymin - y3);
		x4 = (short)(xmax + x4);
		y4 = (short)(ymin - y4);
		p[1].nY = y1;
		p[5].nY = y4;
		break;
    case 3:
		shift1(op,xmax,(short)(y1-y2));
		shift1(ip,xmax,(short)(y4-y3));
		x1 = (short)(xmax + x1);
		y1 = (short)(ymax + y1);
		x2 = (short)(xmax + x2);
		y2 = (short)(ymax + y2);
		x3 = (short)(xmax + x3);
		y3 = (short)(ymax + y3);
		x4 = (short)(xmax + x4);
		y4 = (short)(ymax + y4);
		p[1].nY = y1;
		p[5].nY = y4;
		break;
    case 2:
		shift2(op,xmin,(short)(y1-y2));
		shift2(ip,xmin,(short)(y4-y3));
		x1 = (short)(xmin - x1);
		y1 = (short)(ymax + y1);
		x2 = (short)(xmin - x2);
		y2 = (short)(ymax + y2);
		x3 = (short)(xmin - x3);
		y3 = (short)(ymax + y3);
		x4 = (short)(xmin - x4);
		y4 = (short)(ymax + y4);
		p[1].nY = y1;
		p[5].nY = y4;
		break;
    case 1:
		shift2(op,xmin,(short)(y1-y2));
		shift2(ip,xmin,(short)(y4-y3));
		x1 = (short)(xmin - x1);
		y1 = (short)(ymin - y1);
		x2 = (short)(xmin - x2);
		y2 = (short)(ymin - y2);
		x3 = (short)(xmin - x3);
		y3 = (short)(ymin - y3);
		x4 = (short)(xmin - x4);
		y4 = (short)(ymin - y4);
		p[1].nY = y1;
		p[5].nY = y4;
		break;
    }
    p[0].nX = x1;
    p[0].nY = y1;
    p[3].nX = x2;
    p[3].nY = y2;
    p[4].nX = x3;
    p[4].nY = y3;
    p[7].nX = x4;
    p[7].nY = y4;

    ph.nNumPoints = 8;
    ph.pgptPoints = &p[0];
    GDFillPoly (hDraw,&ph,line_color,line_color,1,dispmode);		/* timer to paint it, nearly.... */
}
