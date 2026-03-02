#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*　			1.00        実体作成作成
* 			1.60  ( '05.05.16   仲野     )
*					- 図形の再描画範囲の不具合対応
*
*	<summary>:	扇形描画
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) GRect *pgrRect			: 矩形エリア
*					(i) short nStartAngle		: 始点角度の10倍
*					(i) short nEndAngle			: 終点角度の10倍
*
*	<return>:	なし
*
*	<description>:	pgrRectにて定義される矩形に内接する扇形を描く。
*					開始角度はnStartAngle、終了角度はnEndAngleとなる。
*					描画属性は、図形内部の塗潰しに塗潰しパターン、前景色、背景色
*					外周線として、線の色、線の太さ、線種、他にラスタオペレーション
*					が有効となる。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					範囲外の指定角度を設定した場合:
*						円弧／扇形角度異常(エラーコードGERROR_BAD_ARC_ANGLE)
*						戻り値なし
*/
void	GDDrawPie( HGDRAW hDraw, GRect *pgrRect, short nStartAngle, short nEndAngle )
{
	GRect l,d;
	short major_a,minor_a;
	char *pat;
	GDraw *pgdDraw;
/*  2006.05.16 図形の再描画不具合対応>> */
	GRect w;
	short wx;
/*  2006.05.16 図形の再描画不具合対応<< */

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 始点角度と終点角度が同一ならば楕円描画とする	*/
	if(nStartAngle == nEndAngle) {
		GDDrawOval(hDraw, pgrRect);
		return;
	}

	pgdDraw = (GDraw*)hDraw;

	/* if(nStartAngle < 0 || nEndAngle < 0) */
	/* { */
/*		ags_error(BAD_ARC_ANGLE);*/
	/* 	return; */
	/* } */

#ifdef CHECK_ARC_ANGLE
	if (nStartAngle < 0 || nEndAngle < 0) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_ARC_ANGLE);
		GDSetError (hDraw, GERROR_BAD_ARC_ANGLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GRDuplicateRect( pgrRect,&l );
	GRMapToScreenRect( hDraw, &l );
/*  2006.05.16 図形の再描画不具合対応>> */
	w = l;
	if(pgdDraw->gptPenSize.nX != 1 || pgdDraw->gptPenSize.nY != 1)
	{
		wx = (short)max(pgdDraw->gptPenSize.nX , pgdDraw->gptPenSize.nY);
		wx /= 2;
		w.nXmin = (short)(w.nXmin - wx);  /* Grow rect */
		w.nYmin = (short)(w.nYmin - wx);
		w.nXmax = (short)(w.nXmax + wx);
		w.nYmax = (short)(w.nYmax + wx);
	}
/*  2006.05.16 図形の再描画不具合対応<< */
/* 	if(GRInceptRect(&l,&pgdDraw->grClipRect,&d)) */
	if(GRInceptRect(&w,&pgdDraw->grClipRect,&d))	/*  2006.05.16 図形の再描画不具合対応 */
	{
		major_a = (short)((l.nXmax - l.nXmin)/2);
		minor_a = (short)((l.nYmax - l.nYmin)/2);
		switch( pgdDraw->nFillPattern ){
			case NO_DRAW:
				pat = NULL;
				GDDrawPhyArc(hDraw,&l,major_a,minor_a,nStartAngle,nEndAngle,
					pgdDraw->gcPenColor,NO_DRAW_COLOR,NO_DRAW_COLOR,pat,pgdDraw->nDrawingMode,TRUE);
				break;
			case FILL_FORE_COLOR:
				pat = &pgdDraw->cFillPatterns[0][0];
				GDDrawPhyArc(hDraw,&l,major_a,minor_a,nStartAngle,nEndAngle,
					pgdDraw->gcPenColor,pgdDraw->gcForeColor,pgdDraw->gcForeColor,pat,pgdDraw->nDrawingMode,TRUE);
				break;
			case FILL_BACK_COLOR:
				pat = &pgdDraw->cFillPatterns[0][0];
				GDDrawPhyArc(hDraw,&l,major_a,minor_a,nStartAngle,nEndAngle,
					pgdDraw->gcPenColor,pgdDraw->gcBackColor,pgdDraw->gcBackColor,pat,pgdDraw->nDrawingMode,TRUE);
				break;
			default:
				pat = &pgdDraw->cFillPatterns[pgdDraw->nFillPattern][0];
				GDDrawPhyArc(hDraw,&l,major_a,minor_a,nStartAngle,nEndAngle,
							pgdDraw->gcPenColor,pgdDraw->gcForeColor,pgdDraw->gcBackColor,pat,pgdDraw->nDrawingMode,TRUE);
				break;
		}
		pgdDraw->nDashOffset = 0;
	}
	GPTMapToVirtualPoint(hDraw, &pgdDraw->gpwOval.PieStart);
	GPTMapToVirtualPoint(hDraw, &pgdDraw->gpwOval.PieEnd);
}
