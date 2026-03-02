#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	直線描画
*
*	<parameter>:	(i/o) HGDRAW hDraw			: ハンドル
*					(i) short nX				: X座標
*					(i) short nY				: Y座標
*
*	<return>:	なし
*
*	<description>:	現在のペン位置から(nX,nY)へ線を描く。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDLineTo( HGDRAW hDraw, short nX, short nY )
{
	GDraw *pgdDraw;
	GLine l;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	if( pgdDraw->gcPenColor == NO_DRAW_COLOR ) return;

	GLSetLine( &l, pgdDraw->gptPenPosition.nX,
					pgdDraw->gptPenPosition.nY,
					nX, nY );
	GDDrawLine( hDraw, &l );
	pgdDraw->nDashOffset = 0;
	GDMoveTo( hDraw, nX, nY );
}
