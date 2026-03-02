#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00         インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	矩形、多角形の線の結び目を指定する
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) short nJoin				: 結び目タイプ
*					
*	<return>:	なし
*
*	<description>:	矩形や多角形などの外周線の結び目を設定する。
*					nJoin
*						NONE:	なし
*						BEVEL:	直線
*						ROUND:	角丸
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						nJoin:結び目タイプの設定値	
*
*					out:
*						pgdDraw->nPenJoin:nJoinの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetPenJoin( HGDRAW hDraw, short nJoin )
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
	pgdDraw->nPenJoin = nJoin;
}
