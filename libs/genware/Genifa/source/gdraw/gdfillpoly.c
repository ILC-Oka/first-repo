#include <stdlib.h>
#include <string.h>
#include <genifa.h>
#include <gprivate.h>

static short et_add( HGDRAW hDraw, GPoint *p1,GPoint *p2, GPolyEdgeTable *etfp);
static void et_add_c( HGDRAW hDraw, GPoint *p, GPolyEdgeTable *etfp );
static short update_aet( HGDRAW hDraw, short y);
static void jump_aet( HGDRAW hDraw, short y);
static void draw_lines( HGDRAW hDraw, short y);

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  1.00         新規作成
*
*	<summary>:	pgpPolygonにて定義されている多角形を描く。
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) GPoly *pgpPolygon		: 多角形構造体
*					(i) GColor gcFColor			: 前景色
*					(i) GColor gcBColor			: 背景色
*					(i) short nPatNumber		: 塗りつぶしパターン -1:パターンなし
*					(i) short nMode				: 描画モード
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgpPolygonがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値なし
*/
void	GDFillPoly( HGDRAW hDraw, GPoly *pgpPolygon,
					  GColor gcFColor,GColor gcBColor, short nPatNumber, short nMode )
{
	GPoint *p,*first;
	int j = 0;
	int i = 0;
	short y;
	struct _GPolyEdgeTable *etfp;	/* free pointer */
	short num_edges;
	int nCondition;
	short retValue;

	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgpPolygon == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	/* GPIに多角形描画処理が実装されている場合はGPIを使用する */
	if(nPatNumber == -1)
	{
		GDMFillPolygon(hDraw,pgdDraw->hDrawVram,pgpPolygon,gcBColor,nMode,pgdDraw->grClipRect,retValue);
		/* GPIで描画が成功した場合は処理を終了する */
		if(retValue == GPI_E_SUCCESS)
		{
			return;
		}
	}

	num_edges = pgpPolygon->nNumPoints;
	if(num_edges < 3)   
		return;	/* must start with at least 3 */
	etfp = (struct _GPolyEdgeTable *)GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, (num_edges + 1) * sizeof( struct _GPolyEdgeTable ));
#ifdef CHECK_MEM
	if (etfp == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_NO_MEM);
		GDSetError (hDraw, GERROR_NO_MEM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if(etfp == NULL)
	{
/*		ags_error(NO_MEM);*/
		return;
	}
	GDMZeroClear(etfp,(num_edges+1)*sizeof(struct _GPolyEdgeTable));
	pgdDraw->gpPoly.gpeEdgeTable = etfp;
	pgdDraw->gpPoly.gpeActiveEdgeTable = pgdDraw->gpPoly.gpeET = NULL;
	first = pgpPolygon->pgptPoints;
	j = num_edges;
	for(i = 0; i < j - 1; i++)
	{
		p = first+i;
		if ((p+1)->nX == POLY_CURVE_LIST)
		{				/* curved line */
			et_add_c(hDraw,p,etfp);
			etfp++;
			i+= 2;
			num_edges -= 2;		/* curve takes place of three edges */
		}
		else
		{				/* normal line */
			if (!et_add(hDraw,p,p+1,etfp))
				num_edges--;	/* ignore horizontal lines */
			else
				etfp++;		/* point to next free */
		}
	}
	if (!et_add(hDraw,first,first+i,etfp))	/* don't forget closing edge */
		num_edges--;		/* ignore horizontal lines */
	if(num_edges < 2)
		goto l_end;	/* must have at least 2 edges left */

/* et now contains a list of edges, sorted in ascending ymin order */

	y = pgdDraw->gpPoly.gpeET->ymin;	/* starting scan line */

	if(y < (pgdDraw->grClipRect.nYmin - 5))
	{
		y = pgdDraw->grClipRect.nYmin;
		jump_aet(hDraw,(short)(y-1));		/* jump to correct line */
	}
	if( nPatNumber >= 0 ){
		pgdDraw->gpPoly.nPolyPatnum = (short)(nPatNumber % (sizeof(pgdDraw->cFillPatterns)/8));
		pgdDraw->gpPoly.pcPolyPat = &pgdDraw->cFillPatterns[pgdDraw->gpPoly.nPolyPatnum][0];
	}else{
		pgdDraw->gpPoly.nPolyPatnum = nPatNumber;
		pgdDraw->gpPoly.pcPolyPat = NULL;
	}
	pgdDraw->gpPoly.gcPolyForeColor = gcFColor;
	pgdDraw->gpPoly.gcPolyBackColor = gcBColor;
	pgdDraw->gpPoly.nPolyMode = nMode;

	nCondition = 1;
	while(nCondition)
	{
		if(update_aet(hDraw,y))	/* update active edge table */
		{
			//break;		/* all done */
			nCondition = 0;
			continue;
		}
		draw_lines(hDraw,y);
		y++;
		if( y > pgdDraw->grClipRect.nYmax)
		{
			nCondition = 0;
			//break;
		}
	}
l_end:		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgdDraw->gpPoly.gpeEdgeTable );

}


/* ------------------------------------------------------------------ */
/* et_add, adds an edge to the edge table */

static short et_add( HGDRAW hDraw, GPoint *p1,GPoint *p2, GPolyEdgeTable *etfp)
{
	GPoint *tmp;
	GPolyEdgeTable **etpp;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (p1 == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (p2 == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (etfp == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	if(p1->nY == p2->nY)
		return(FALSE);	/* don't add horizontal lines */
	if(p1->nY > p2->nY)
	{			/* make p1 lowest y */
		tmp = p1;
		p1 = p2;
		p2 = tmp;
	}
	/* now find place in table to place this entry */
	for(etpp = &pgdDraw->gpPoly.gpeET; *etpp != NULL; etpp = &(*etpp)->next)
	{
		if((*etpp)->ymin > p1->nY)
			break;		/* insert here */
	}
	etfp->next = *etpp;
	*etpp = etfp;
	etfp->curve = FALSE;
	etfp->ymin = p1->nY;
	etfp->dy = (short)(p2->nY - p1->nY + 1);
	etfp->sl.slope = ((long)(p2->nX - p1->nX)<<15) / (p2->nY - p1->nY);
	etfp->x = (long)p1->nX << 15;
	return(TRUE);
}
static void et_add_c( HGDRAW hDraw, GPoint *p, GPolyEdgeTable *etfp )
{
	GPolyEdgeTable **etpp;
	short first;
	GDraw *pgdDraw;
	pgdDraw = (GDraw*)hDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (p == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (etfp == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* list must always be in right order!! (min y first)*/

	/* now find place in table to place this entry */

	first = (short)min((p+3)->nY,p->nY);
	for(etpp = &pgdDraw->gpPoly.gpeET; *etpp != NULL; etpp = &(*etpp)->next)
	{
		if((*etpp)->ymin > first)
			break;		/* insert here */
	}
	etfp->next = *etpp;
	*etpp = etfp;
	etfp->curve = TRUE;
	etfp->ymin = first;
	etfp->inverse = (etfp->ymin != (p+1)->nY);
	/*  浮動小数禁止対応 >> */
	/* etfp->dy = (short)(abs((p+3)->nY - p->nY) + 1); */
	etfp->dy = (short)(GABS((p+3)->nY-p->nY) + 1);
	/*  浮動小数禁止対応 << */
	etfp->sl.list = *(short **)(p+2);
	if(etfp->inverse)
		first = (short)(etfp->dy - 1);
	else
		first = 0;
	etfp->x = (long)(*(etfp->sl.list+first)) << 15;	/* first value */
}
/* ------------------------------------------------------------------ */
/* update aet, decrement all dy's in aet */
/* and remove any from aet that have dy == 0 */
/* increment x's */
/* add entries to aet from et that have ymin == y */
/* returns TRUE if aet empty */

static short update_aet( HGDRAW hDraw, short y)
{
GPolyEdgeTable **etpp,*etp;
short sorted,*xval;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

/* update aet, decrement all dy's in aet */
/* and remove any from aet that have dy == 0 */

	for(etpp = &pgdDraw->gpPoly.gpeActiveEdgeTable; *etpp != NULL; )
	{
		etp = *etpp;
		if( --etp->dy <= 0)
			*etpp = etp->next;	/* remove it from list */
		else
		{
			if(etp->curve)
			{
				if(etp->inverse)
					xval = etp->sl.list + etp->dy - 1;
				else
					xval = etp->sl.list + (y - etp->ymin);
				etp->x = (long)(*xval) << 15;
			}
			else
			{
				etp->x += etp->sl.slope;
			}
			etpp = &etp->next;	/* on to next */
		}
	}
/* add entries from et that have ymin == y, to aet */
/*	while(et->ymin == y)	 shift to aet */
	while(pgdDraw->gpPoly.gpeET && pgdDraw->gpPoly.gpeET->ymin == y)	
	{
		etp = *etpp = pgdDraw->gpPoly.gpeET;	/* add to end */
		pgdDraw->gpPoly.gpeET = pgdDraw->gpPoly.gpeET->next;
		etp->next = NULL;
		etpp = &etp->next;
	}

/* now sort aet on x val */
/* simple bubble sort, typically its a very small list */

	sorted = (short)((pgdDraw->gpPoly.gpeActiveEdgeTable == NULL)); 	/* anything in list? */
	while(!sorted)
	{
		sorted = TRUE;
		for(etpp = &pgdDraw->gpPoly.gpeActiveEdgeTable; (*etpp)->next != NULL; )
		{
			etp = *etpp;
			if(etp->x > etp->next->x)
			{					/* swap */
				*etpp = etp->next;
				etp->next = etp->next->next;	/* I think !! */
				(*etpp)->next = etp;
				sorted = FALSE;
			}
			else
				etpp=&etp->next;
		}
	}
	return(short)(pgdDraw->gpPoly.gpeActiveEdgeTable == NULL);
}
/* ------------------------------------------------------------------ */
/* initialize aet to line y */
/* on entry AET must be empty */
static void jump_aet( HGDRAW hDraw, short y)
{
GPolyEdgeTable **etpp,*etp;
short dy,*xval;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

/* add entries from et that have ymin <= y, and ymin + dy >= y */

	etpp = &pgdDraw->gpPoly.gpeActiveEdgeTable;
	while(pgdDraw->gpPoly.gpeET && pgdDraw->gpPoly.gpeET->ymin <= y)
	{
		if( (pgdDraw->gpPoly.gpeET->ymin + pgdDraw->gpPoly.gpeET->dy) >= y)
		{
			etp = *etpp = pgdDraw->gpPoly.gpeET;	/* add to end */
			pgdDraw->gpPoly.gpeET = pgdDraw->gpPoly.gpeET->next;
			etp->next = NULL;
			etpp = &etp->next;
		}
		else
		{				/* discard */
			pgdDraw->gpPoly.gpeET = pgdDraw->gpPoly.gpeET->next;
		}
	}
/* now update current xval and dy */
	for(etp = pgdDraw->gpPoly.gpeActiveEdgeTable; etp != NULL;etp = etp->next )
	{
		dy = (short)(y - etp->ymin);
		etp->dy = (short)(etp->dy - dy);
		if(etp->curve)
		{
			xval = etp->sl.list + (y - etp->ymin);
			etp->x = (long)(*xval) << 15;
		}
		else
		{
			etp->x += (long)dy * etp->sl.slope;
		}
	}
}
/* ------------------------------------------------------------------ */

static void draw_lines( HGDRAW hDraw, short y)
{
GPolyEdgeTable *etp,*etp2;
GRect l,d;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	for(etp = pgdDraw->gpPoly.gpeActiveEdgeTable; etp != NULL; etp = etp->next)
	{
		l.nXmin = (short)((etp->x+0x4000L) >> 15);
		if((etp2 = etp->next) == NULL)
		{
			/*if(etp->dy != 1)*/	/* safe to ignore orphan ends */
/*				ags_error(999);*/
/*				;*/
			return;
		}
		if(etp->dy == 1)
		{			/* first is an end */
/*			if(etp2->dy != 1)        */
			{		/* second is not an end */
					/* so discard first point */
				continue;
			}
		}
		else
		{			/* first is not end */
			while(etp2->dy == 1)
			{		/* second is an end */
					/* so discard second point */
				etp2 = etp2->next;
				if(etp2 == NULL)
				{
/*					ags_error(998);*/
					return;
				}
			}
		}
		etp = etp2;
		l.nXmax = (short)((etp->x+0x4000L) >> 15);
		l.nYmin = l.nYmax = y;

		if (GRInceptRect(&l,&pgdDraw->grClipRect,&d))
		{
			switch(pgdDraw->gpPoly.nPolyPatnum)
			{
#if 0
			case 0:
       	 		AGS_FRECT(d.Xmin,d.Ymin,d.Xmax,d.Ymax,poly_bcol,poly_mode);
				break;
			case 1:
       		 	AGS_FRECT(d.Xmin,d.Ymin,d.Xmax,d.Ymax,poly_fcol,poly_mode);
				break;
			default:
				AGS_PHRECT(d.Xmin,d.Ymin,d.Xmax,d.Ymax,poly_fcol,poly_bcol,poly_mode,poly_pat);
				break;
#else
			case -1:/* -1の場合は単色塗りつぶし */
       		 	GDDrawPhysicalSolidRect(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,
					pgdDraw->gpPoly.gcPolyForeColor,pgdDraw->gpPoly.nPolyMode);
				break;
			case FILL_FORE_COLOR:
       		 	GDDrawPhysicalSolidRect(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,
					pgdDraw->gpPoly.gcPolyForeColor,pgdDraw->gpPoly.nPolyMode);
				break;
			case FILL_BACK_COLOR:
       		 	GDDrawPhysicalSolidRect(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,
					pgdDraw->gpPoly.gcPolyBackColor,pgdDraw->gpPoly.nPolyMode);
				break;
			default:
				GDDrawPhysicalPatternRect(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,
					pgdDraw->gpPoly.gcPolyForeColor,pgdDraw->gpPoly.gcPolyBackColor,pgdDraw->gpPoly.nPolyMode,pgdDraw->gpPoly.pcPolyPat);
				break;
#endif
			}
		}
	}
}
