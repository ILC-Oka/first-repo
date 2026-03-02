#include <genifa.h>
#include <gprivate.h>

extern GRect grScreenRect;

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	直線構造体の仮想座標から物理座標へ変換
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i/o) GLine *pgrLine				: 直線構造体
*
*	<return>:	なし
*
*	<description>:	pgrLineにて定義された直線構造体を仮想座標から物理(ローカル)座標へ
*					変換する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*						 NULLの場合:異常処理
*
*						pgrLine:変換前(仮想座標で)の直線構造体
*						 NULLの場合:異常処理
*
*						grScreenRect:変換先(物理座標)の矩形エリア
*
*					out:
*						pgrLine:物理座標へ変換後の直線構造体
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GLVirtualToPhysicalLine( HGDRAW hDraw, GLine *pgrLine )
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
	if (pgrLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	GLMapLine( pgrLine, &pgdDraw->grVirtualRect, &grScreenRect );
}
