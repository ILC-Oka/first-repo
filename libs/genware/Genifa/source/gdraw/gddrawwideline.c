#include <genifa.h>
#include <gprivate.h>

#define	LX1	pglLine->nX1
#define	LX2	pglLine->nX2
#define	LY1	pglLine->nY1
#define	LY2	pglLine->nY2

/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	指定座標に太線を描画する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GLine *pgrLine				: 直線構造体
*					(i) GColor gcColor				: 線色
*					(i) short nMode					: 描画モード
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pglLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDDrawWideLine( HGDRAW hDraw, GLine *pglLine, GColor gcColor, short nMode )
{

	GPoly pl;
/*	static point lastend;*/
	GDraw *pgdDraw;
	/*  <2004.08.10> 垂直水平線はFillRectで描画 >> */
	GRect	grRect;
	/*  <2004.10.04> クリッピング処理追加 */
	GRect	grClip;
	short	nCenter;
	/*  <2004.08.10> 垂直水平線はFillRectで描画 << */

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pglLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	/*  <2004.08.10> 垂直水平線はFillRectで描画 >> */
	if(LX1 == LX2)
	{
		nCenter = (short)(pgdDraw->gptPenSize.nX / 2);
		/*  <2004.10.04> クリッピング処理追加 >> */
		/* GDDrawPhysicalSolidRect(hDraw, LX1 - 1, min(LY1, LY2), (LX2 + pgdDraw->gptPenSize.nX - 2), max(LY1, LY2) - 1, gcColor, pgdDraw->nDrawingMode); */
		GRSetRect( &grRect, (short)(LX1 - nCenter), (short)min(LY1, LY2), (short)(LX2 + pgdDraw->gptPenSize.nX - nCenter - 1), (short)max(LY1, LY2));
		if( GRInceptRect( &grRect, 	&pgdDraw->grClipRect, &grClip ) == TRUE ){
			GDDrawPhysicalSolidRect(hDraw, grClip.nXmin, grClip.nYmin, grClip.nXmax, grClip.nYmax, gcColor, pgdDraw->nDrawingMode);
		}
		/*  <2004.10.04> クリッピング処理追加 << */
	}else
	/*  <2004.08.10> 水平線か？ */
	if(LY1 == LY2)
	{
		nCenter = (short)(pgdDraw->gptPenSize.nY / 2);
		/*  <2004.10.04> クリッピング処理追加 >> */
		/* GDDrawPhysicalSolidRect(hDraw, min(LX1, LX2), LY1 - 1, max(LX1, LX2), (LY2 + pgdDraw->gptPenSize.nY - 2), gcColor, pgdDraw->nDrawingMode); */
		GRSetRect( &grRect, (short)min(LX1, LX2), (short)(LY1 - nCenter), (short)max(LX1, LX2), (short)(LY2 + pgdDraw->gptPenSize.nY - nCenter - 1) );
		if( GRInceptRect( &grRect, 	&pgdDraw->grClipRect, &grClip ) == TRUE ){
			GDDrawPhysicalSolidRect(hDraw, grClip.nXmin, grClip.nYmin, grClip.nXmax, grClip.nYmax, gcColor, pgdDraw->nDrawingMode);
		}
		/*  <2004.10.04> クリッピング処理追加 << */
	}else
	/*  <2004.08.10> 垂直水平線はFillRectで描画 << */

	/*  <2004.08.10> 斜め線の場合 */
	{
/*    if(!ags_line2poly(l,&agswl_p[2]))*/
	if( !GDLineToPoly( hDraw, pglLine, &pgdDraw->gpwWideLine.gptData[2] ) )
    	return;
	pl.nNumPoints = 4;
	pl.pgptPoints = &pgdDraw->gpwWideLine.gptData[2];
/*	agsfillpoly(&pl,col,col,1,mode);*/

	GDFillPoly(hDraw,&pl,gcColor,gcColor,-1,nMode);
	if(LX1 == pgdDraw->gpwWideLine.gptLastEnd.nX && LY1 == pgdDraw->gpwWideLine.gptLastEnd.nY)	/* join line? */
	{
/*		ags_line_join(LX1,LY1,col,mode);*/
		GDDrawLineJoin(hDraw, LX1,LY1,gcColor,nMode);
	}
	/*  <2004.08.10> 垂直水平線はFillRectで描画 >> */
	}
	/*  <2004.08.10> 垂直水平線はFillRectで描画 << */
	pgdDraw->gpwWideLine.gptLastEnd.nX = LX2;
	pgdDraw->gpwWideLine.gptLastEnd.nY = LY2;
	pgdDraw->gpwWideLine.gptData[0] = pgdDraw->gpwWideLine.gptData[4];
	pgdDraw->gpwWideLine.gptData[1] = pgdDraw->gpwWideLine.gptData[5];
}
