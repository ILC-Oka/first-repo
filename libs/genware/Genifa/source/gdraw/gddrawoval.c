#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00         インタフェース作成日
*　				1.00       実体作成作成
*
*	<summary>:	楕円描画
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GRect *pgrRect				: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	pgrRectにて定義されている矩形エリアに内接する（楕）円を描く。
*					描画属性は、図形内部の塗潰しに塗潰しパターン、前景色、背景色、
*					外周線として、線の色、線の太さ、線種、他にラスタオペレーション
*					が有効である。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDDrawOval( HGDRAW hDraw, GRect *pgrRect )
{
	GDraw *pgdDraw;
	GRect grPhysical;
	GRect w,d;
	short wx;
	short major_a,minor_a;
	char *pat;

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

	/* 座標変換 */
	GRDuplicateRect( pgrRect, &grPhysical );
	GRMapToScreenRect( hDraw, &grPhysical );

	pgdDraw = (GDraw*)hDraw;

	w = grPhysical;
	if(pgdDraw->gptPenSize.nX != 1 || pgdDraw->gptPenSize.nY != 1)
	{
		wx = (short)max(pgdDraw->gptPenSize.nX , pgdDraw->gptPenSize.nY);
		wx /= 2;
		grPhysical.nXmin = (short)(grPhysical.nXmin - wx);  /* Grow rect */
		grPhysical.nYmin = (short)(grPhysical.nYmin - wx);
		grPhysical.nXmax = (short)(grPhysical.nXmax + wx);
		grPhysical.nYmax = (short)(grPhysical.nYmax + wx);
	}

	if (!GRInceptRect(&grPhysical,&pgdDraw->grClipRect,&d))
	{
		return;
	}
	
/*	clip = !equal_rect(&grPhysical,&d);*/

	major_a = (short)((w.nXmax - w.nXmin)/2);
	minor_a = (short)((w.nYmax - w.nYmin)/2);
/*
	if(pat_num >= 0)
	{
		pat_num = pat_num % (sizeof(patterns)/8);
		pat = &patterns[pat_num][0];
		GDDrawPhySolidOval(hDraw,major_a,minor_a,&w,pat,pgdDraw->gcForeColor,pgdDraw->gcBackColor,pgdDraw->nDrawingMode);
	}
*/
	if( pgdDraw->nFillPattern != NO_DRAW ){
		switch( pgdDraw->nFillPattern ){
			case FILL_FORE_COLOR:
				pat = &pgdDraw->cFillPatterns[0][0];
				GDDrawPhySolidOval(hDraw,major_a,minor_a,&w,pat,pgdDraw->gcForeColor,pgdDraw->gcForeColor,pgdDraw->nDrawingMode);
				break;
			case FILL_BACK_COLOR:
				pat = &pgdDraw->cFillPatterns[0][0];
				GDDrawPhySolidOval(hDraw,major_a,minor_a,&w,pat,pgdDraw->gcBackColor,pgdDraw->gcBackColor,pgdDraw->nDrawingMode);
				break;
			default:
				pat = &pgdDraw->cFillPatterns[pgdDraw->nFillPattern][0];
				GDDrawPhySolidOval(hDraw,major_a,minor_a,&w,pat,pgdDraw->gcForeColor,pgdDraw->gcBackColor,pgdDraw->nDrawingMode);
				break;
		}
	}
	if(pgdDraw->gcPenColor != NO_DRAW_COLOR)
	{
#if 0
		if(pgdDraw->gptPenSize.nX != 1 || pgdDraw->gptPenSize.nY != 1)
		{
			GDDrawPhyConditionalOval(hDraw,major_a,minor_a,&w,pgdDraw->gcPenColor,pgdDraw->nDrawingMode);
		}
		else
		{
			if(!clip && !cw->pendash)
				AGS_OVALNCLP(w.Xmin,w.Ymin,w.Xmax,w.Ymax,lnecol,dmode);
			else
#endif
				GDDrawPhyConditionalOval(hDraw,major_a,minor_a,&w,pgdDraw->gcPenColor,pgdDraw->nDrawingMode);
#if 0
		}
#endif
		pgdDraw->nDashOffset = 0;
	}
}
