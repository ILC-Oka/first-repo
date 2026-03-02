#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00         インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	ローカル座標の原点にオフセット
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル 
*					(i) GPoint *pgptPoint			: 点座標構造体
*
*	<return>:	なし
*
*	<description>:	ローカル（物理）座標の原点に対して、X方向にはpgptPoint.nX、Y方向
*					にはpgptPoint.nYのオフセットをかける。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDOffsetLocalOrigin( HGDRAW hDraw, GPoint *pgptPoint )
{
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
	if (pgptPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	pgdDraw->gptLocalOrigin.nX = (short)(pgdDraw->gptLocalOrigin.nX + pgptPoint->nX);
	pgdDraw->gptLocalOrigin.nY = (short)(pgdDraw->gptLocalOrigin.nY + pgptPoint->nY);
}
