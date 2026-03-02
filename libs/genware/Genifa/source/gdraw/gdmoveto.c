#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00         関数作成	
*
*	<summary>:	ペン位置の移動
*
*	<parameter>:	(i/o) HGDRAW　hDraw		:描画ハンドル
*					(i) short nX			:X座標
*					(i) short nY			:Y座標
*
*	<return>:	なし
*
*	<description>:	ペン位置を(nX,nY)に移動する。
*					現在の座標軸にて(nX,nY)はポイントされる。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDMoveTo( HGDRAW hDraw, short nX, short nY )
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

	pgdDraw = (GDraw*)hDraw;
	GPTSetPoint( &pgdDraw->gptPenPosition, nX, nY );
}
