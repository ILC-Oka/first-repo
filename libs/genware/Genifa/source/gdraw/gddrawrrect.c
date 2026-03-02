#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*　			1.00       実体作成作成
* 				1.60  ( '05.05.16   仲野     )
*					- 図形の再描画範囲の不具合対応
*
*	<summary>:	角丸矩形描画
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) GRect *pgrRect			: 矩形エリア
*					(i) short nX				: 角の弧のX軸
*					(i) short nY				: 角の弧のY軸
*
*	<return>:	なし
*
*	<description>:	pgrRectにて定義されている矩形エリアに角丸矩形を描く。
*					角の丸みはnX、nYにて指定する。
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
void	GDDrawRRect( HGDRAW hDraw, GRect *pgrRect, short nX, short nY )
{
	GDraw *pgdDraw;
	GRect r2,d;
	/* GLine l; */
	GPoint p;
	/* short dx,dy,dx2,dy2,xc,yc,i,size,mja,mna,omja,omna; */
	short dx,dy;
	char *pat;
	/* short ofcol,omode; */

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

	pgdDraw = (GDraw*)hDraw;

	GRDuplicateRect( pgrRect, &r2 );
	GRMapToScreenRect( hDraw, &r2 );
/*  2006.05.16 図形の再描画不具合対応>> */
	if(GRInceptRect(&r2,&pgdDraw->grClipRect,&d))
	{
	p.nX = nX;		/* convert axis to local */
	p.nY = nY;
    if( pgdDraw->nDrawCondition & DRAW_CONDITION_VIRTUAL_MODE ) {
		p.nX = (short)(p.nX + pgdDraw->grVirtualRect.nXmin);
		p.nY = (short)(p.nY + pgdDraw->grVirtualRect.nYmin);
		GPTVirtualToPhysicalPoint(hDraw, &p);
	}
	dx = (short)(r2.nXmax - r2.nXmin);
	dy = (short)(r2.nYmax - r2.nYmin);
	nY = (short)min(dy >> 1,p.nY);		/* axis must be < length/2 */
	nX = (short)min(dx >> 1,p.nX);		/* axis must be < length/2 */
	if( pgdDraw->nFillPattern != NO_DRAW ){
		switch( pgdDraw->nFillPattern ){
			case FILL_FORE_COLOR:
				pat = &pgdDraw->cFillPatterns[0][0];
				GDDrawPhySolidOval(hDraw,nX,nY,&r2,pat,pgdDraw->gcForeColor,pgdDraw->gcForeColor,pgdDraw->nDrawingMode);
				GRSetRect(&d,r2.nXmin,(short)(r2.nYmin+nY),r2.nXmax,(short)(r2.nYmax-nY));
				if (GRInceptRect(&d,&pgdDraw->grClipRect,&d))
				{

					  GDDrawPhysicalSolidRect(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,pgdDraw->gcForeColor,pgdDraw->nDrawingMode);
				}
				break;
			case FILL_BACK_COLOR:
				pat = &pgdDraw->cFillPatterns[0][0];
				GDDrawPhySolidOval(hDraw,nX,nY,&r2,pat,pgdDraw->gcBackColor,pgdDraw->gcBackColor,pgdDraw->nDrawingMode);
				GRSetRect(&d,r2.nXmin,(short)(r2.nYmin+nY),r2.nXmax,(short)(r2.nYmax-nY));
				if (GRInceptRect(&d,&pgdDraw->grClipRect,&d))
				{

					  GDDrawPhysicalSolidRect(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,pgdDraw->gcBackColor,pgdDraw->nDrawingMode);
				}
				break;
			default:
				pat = &pgdDraw->cFillPatterns[pgdDraw->nFillPattern][0];
				GDDrawPhySolidOval(hDraw,nX,nY,&r2,pat,pgdDraw->gcForeColor,pgdDraw->gcBackColor,pgdDraw->nDrawingMode);
				GRSetRect(&d,r2.nXmin,(short)(r2.nYmin+nY),r2.nXmax,(short)(r2.nYmax-nY));
				if (GRInceptRect(&d,&pgdDraw->grClipRect,&d))
				{

					  GDDrawPhysicalPatternRect(hDraw,d.nXmin,d.nYmin,d.nXmax,d.nYmax,pgdDraw->gcForeColor,pgdDraw->gcBackColor,pgdDraw->nDrawingMode,pat);
				}
				break;
		}
	}
	}
/*  2006.05.16 図形の再描画不具合対応<< */
	if(pgdDraw->gcPenColor != NO_DRAW_COLOR)
	{
		GDDrawPhyConditionalOval(hDraw,nX,nY,&r2,pgdDraw->gcPenColor,pgdDraw->nDrawingMode);
		pgdDraw->nDashOffset = 0;
	}
}
