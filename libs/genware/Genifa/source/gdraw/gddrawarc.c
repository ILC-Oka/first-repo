#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	円弧描画
*
*	<parameter>:	(i) HGDRAW hDraw;			: 描画ハンドル
*					(i) GRect *pgrRect;			: 矩形エリア
*					(i) short nStartAngle;		: 開始角度の10倍
*					(i) short nEndAngle;		: 終了角度の10倍
*
*	<return>:	なし
*
*	<description>:	pgrRectにて定義される矩形に内接する弧を描く。
*					開始角度はnStartAngle、終了角度はnEndAngleとなる。
*					描画属性は、線の色、線種、線の太さ、ラスタオペレーション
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
void	GDDrawArc( HGDRAW hDraw, GRect *pgrRect, short nStartAngle, short nEndAngle )
{
	GRect l,d;
	GRect grPhysical;
	short wx;
	short major_a,minor_a;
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
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 始点角度と終点角度が同一ならば楕円描画とする	*/
	if(nStartAngle == nEndAngle) {
		hDraw->nFillPattern = NO_DRAW;	/* 塗り潰しなし	*/
		GDDrawOval(hDraw, pgrRect);
		return;
	}

	pgdDraw = (GDraw*)hDraw;

	/*
	if(nStartAngle < 0 || nEndAngle < 0)
	{
		GDSetError( hDraw, GERROR_BAD_ARC_ANGLE );
		return;
	}
	*/
#ifdef CHECK_ARC_ANGLE
	if (nStartAngle < 0 || nEndAngle < 0) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_ARC_ANGLE);
		GDSetError (hDraw, GERROR_BAD_ARC_ANGLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GRDuplicateRect( pgrRect,&grPhysical );
	GRMapToScreenRect( hDraw, &grPhysical );
	
	l = grPhysical;
	if(pgdDraw->gptPenSize.nX != 1 || pgdDraw->gptPenSize.nY != 1)
	{
		wx = (short)max(pgdDraw->gptPenSize.nX , pgdDraw->gptPenSize.nY);
		wx /= 2;
		grPhysical.nXmin = (short)(grPhysical.nXmin - wx);  /* Grow rect */
		grPhysical.nYmin = (short)(grPhysical.nYmin - wx);
		grPhysical.nXmax = (short)(grPhysical.nXmax + wx);
		grPhysical.nYmax = (short)(grPhysical.nYmax + wx);
	}

	if (GRInceptRect(&grPhysical,&pgdDraw->grClipRect,&d))
	{
		major_a = (short)((l.nXmax - l.nXmin)/2);
		minor_a = (short)((l.nYmax - l.nYmin)/2);
		GDDrawPhyArc(hDraw,&l,major_a,minor_a,nStartAngle,nEndAngle,
					pgdDraw->gcPenColor,0,0,NULL,pgdDraw->nDrawingMode,FALSE);
		pgdDraw->nDashOffset = 0;
	}

	GPTMapToVirtualPoint(hDraw, &pgdDraw->gpwOval.PieStart);
	GPTMapToVirtualPoint(hDraw, &pgdDraw->gpwOval.PieEnd);
}
