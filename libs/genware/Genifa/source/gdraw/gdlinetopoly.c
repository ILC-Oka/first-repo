#include <genifa.h>
#include <gprivate.h>

#define	LX1	pglLine->nX1
#define	LX2	pglLine->nX2
#define	LY1	pglLine->nY1
#define	LY2	pglLine->nY2

/*
*
*   <histroy>:  1.00   		新規作成
*
*	<summary>:	太線をポリゴンに変換する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GLine *pgrLine				: 直線構造体
*					(o) GPoint *pgpPoint			: ポリゴン変換後の頂点座標
*
*	<return>:	FALSE	:変換失敗
*				TRUE	:変換成功
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FALSE
*					pglLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pgpPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
/*short ags_line2poly(line *l,point *p)  */
short	GDLineToPoly( HGDRAW hDraw, GLine *pglLine, GPoint *pgpPoint )
{
	short l_len,x_width,y_width,x1,y1,x2,y2;
	long dx,dy;
	short	px,py;     
	int nVirtualMode;
	GPoint gptLocalOrigin;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pglLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgpPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	dx = LX2 - LX1;
	dy = LY2 - LY1;
	/*  浮動小数禁止対応 >> */
	/* l_len = (short)sqrt(dx*dx + dy*dy); */
	l_len = (short)GSqrt(dx*dx + dy*dy);
	/*  浮動小数禁止対応 << */
	if(l_len <= 0)
		return(FALSE);			/* strange.... zero length line... */
	x_width = (short)((pgdDraw->gptPenSize.nX * dy)/l_len);
	/*  浮動小数禁止対応 >> */
	/* x_width = (short)fabs(x_width); */
	x_width = (short)GABS(x_width);
	y_width = (short)((pgdDraw->gptPenSize.nY * dx)/l_len);
	/* y_width = (short)fabs(y_width); */
	y_width = (short)GABS(y_width);
	/*  浮動小数禁止対応 << */

	if(y_width)
	{
		y2 = (short)(y_width >> 1);
		y1 = (short)((y_width-1) >> 1);
		if (dx < 0)
		{
			y1 = (short)(-y1);
			y2 = (short)(-y2);
		}
	}
	else
	{
		y1 = y2 = 0;
	}
	if(x_width)
	{
		x2 = (short)(x_width >> 1);
		x1 = (short)((x_width-1) >> 1);
		if (dy < 0)
		{
			x1 = (short)(-x1);
			x2 = (short)(-x2);
		}
	}
	else
	{	/* horizontal line */
		x1 = x2 = 0;
	}
	if((x1==0)&&(x2==0)&&(y1==0)&&(y2==0)) 
	{
		px=pgdDraw->gptPenSize.nX;
		py=pgdDraw->gptPenSize.nY;
/*		pen_size(1,1);
		move_to(LX1,LY1);
		line_to(LX2,LY2);
		pen_size(px,py);
*/
		/* 再入するためオフセットおよび仮想座標の設定は一旦取り除く */
	    nVirtualMode = pgdDraw->nDrawCondition & DRAW_CONDITION_VIRTUAL_MODE;
		gptLocalOrigin = pgdDraw->gptLocalOrigin;
		gptLocalOrigin.nX = (short)(-gptLocalOrigin.nX);
		gptLocalOrigin.nY = (short)(-gptLocalOrigin.nY);

		GDSetLocalMode( hDraw );
		GDOffsetLocalOrigin( hDraw, &gptLocalOrigin );
		
		GDSetPenSize(hDraw, 1,1);
		GDMoveTo(hDraw, LX1,LY1);
		GDLineTo(hDraw, LX2,LY2);
		GDSetPenSize(hDraw, px,py);
		
		/* オフセットおよび仮想座標の設定を元に戻す */
		if( nVirtualMode ){
			GDSetVirtualMode( hDraw );
		}
		gptLocalOrigin.nX = (short)(-gptLocalOrigin.nX);
		gptLocalOrigin.nY = (short)(-gptLocalOrigin.nY);
		GDOffsetLocalOrigin( hDraw, &gptLocalOrigin );
		return(FALSE);
	}

	pgpPoint->nX = (short)(LX1-x1);
	pgpPoint->nY = (short)(LY1+y1);
	pgpPoint++;
	pgpPoint->nX = (short)(LX1+x2);
	pgpPoint->nY = (short)(LY1-y2);
	pgpPoint++;
	pgpPoint->nX = (short)(LX2+x2);
	pgpPoint->nY = (short)(LY2-y2);
	pgpPoint++;
	pgpPoint->nX = (short)(LX2-x1);
	pgpPoint->nY = (short)(LY2+y1);
	return(TRUE);
}
