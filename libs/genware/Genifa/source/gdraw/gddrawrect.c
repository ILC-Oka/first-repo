#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
* 				1.60  ( '05.05.16   仲野     )
*					- 図形の再描画範囲の不具合対応
*
*	<summary>:	矩形描画
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) GRect *pgrRect			: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	pgrRectにて定義されている矩形エリアに矩形を描く。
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
void	GDDrawRect( HGDRAW hDraw, GRect *pgrRect )
{
	GDraw *pgdDraw;
	GRect grPhysical;
	GRect grClip;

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

/*  2006.05.16 図形の再描画不具合対応>> */
	/* クリッピングチェック */
	if(GRInceptRect( &grPhysical,&pgdDraw->grClipRect,&grClip))
	{
	/* 塗りつぶし */
	if( pgdDraw->nFillPattern != NO_DRAW ){
		switch( pgdDraw->nFillPattern ){
			case FILL_FORE_COLOR:
				GDDrawPhysicalSolidRect( hDraw, grClip.nXmin, grClip.nYmin, 
												grClip.nXmax, grClip.nYmax, 
												pgdDraw->gcForeColor, 
												pgdDraw->nDrawingMode );
				break;
			case FILL_BACK_COLOR:
				GDDrawPhysicalSolidRect( hDraw, grClip.nXmin, grClip.nYmin, 
												grClip.nXmax, grClip.nYmax, 
												pgdDraw->gcBackColor, 
												pgdDraw->nDrawingMode  );
				break;
			default:
				GDDrawPhysicalPatternRect( hDraw, grClip.nXmin, grClip.nYmin, 
												grClip.nXmax, grClip.nYmax, 
												pgdDraw->gcForeColor, 
												pgdDraw->gcBackColor, 
												pgdDraw->nDrawingMode,pgdDraw->cFillPatterns[pgdDraw->nFillPattern]  );
				break;
		}
	}
	}
/*  2006.05.16 図形の再描画不具合対応<< */

	/* 外周矩形の描画 */
	if( pgdDraw->gcPenColor == NO_DRAW_COLOR ) return;

	/* 外周矩形の描画 */
	GDDrawPhysicalLineRect( hDraw, grPhysical.nXmin, grPhysical.nYmin, 
								grPhysical.nXmax, grPhysical.nYmax, 
								pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
}
