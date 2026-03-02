#include <genifa.h>
#include <gprivate.h>

#define GROW_RECT(a,b,c)	(b)->nXmin = (a)->nXmin - (c);\
				(b)->nXmax = (a)->nXmax + (c);\
				(b)->nYmin = (a)->nYmin - (c);\
				(b)->nYmax = (a)->nYmax + (c);

/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	指定された物理座標に線分を描画する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) short nX1					: 始点 X座標
*					(i) short nY1					: 始点 Y座標
*					(i) short nX2					: 終点 X座標
*					(i) short nY2					: 終点 Y座標
*					(i) GColor gcColor				: 線色
*					(i) short nMode					: 描画モード
*
*	<return>:	0	:クリップ範囲外なので描画しなかった
*				1	:描画した
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:0
*/
short GDDrawPhysicalLine( HGDRAW hDraw, short nX1, short nY1, short nX2, short nY2,
						  GColor gcColor, short nMode )
{
	GLine l,l2;
	GRect lr;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	l.nX1 = nX1; l.nX2 = nX2; l.nY1 = nY1; l.nY2 = nY2;
	l2 = l;

	if(pgdDraw->gptPenSize.nX > 1 || pgdDraw->gptPenSize.nY > 1) {
/* 線が太くても全て表示できるようにGROW_RECTはやらない */
/* 		GROW_RECT(&cw->cliprect,&lr,max(cw->pensize.X,cw->pensize.Y)); */
		/* 太線を描画するので、クリッピング判定領域を線の太さだけ拡げる */
		GROW_RECT(&pgdDraw->grClipRect,&lr,max(pgdDraw->gptPenSize.nX,pgdDraw->gptPenSize.nY));
/* 		lr = pgdDraw->grClipRect; */
		if(!GLClipLine(&l,&lr) && !pgdDraw->nPenDash) {
 			return FALSE;
 		}
		if(pgdDraw->nPenDash) {		/* chop the line into small segments */
			GDDrawDashLine(hDraw,&l2,gcColor,nMode);	/* pass unclipped line */
		} else {
			GDDrawWideLine(hDraw,&l2,gcColor,nMode);
		}
	} else {
		if(!GLClipLine(&l,&pgdDraw->grClipRect)) {
			return FALSE;
		}
		if(pgdDraw->nPenDash) {
			/* chop the line into small segments */
			GDDrawDashLine(hDraw,&l2,gcColor,nMode);	/* pass unclipped line */
		} else {			/* single  thickness line */
			GDDrawSolidLine(hDraw,l.nX1,l.nY1,l.nX2,l.nY2,gcColor,nMode);
		}
	}

	return TRUE;
}
