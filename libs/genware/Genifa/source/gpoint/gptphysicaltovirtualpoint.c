#include <genifa.h>
#include <gprivate.h>

extern GRect grScreenRect;

/*
*
*   <histroy>:  0.00          インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	点構造体の物理座標から仮想座標への変換
*
*	<parameter>:	(i/o) HGDRAW hDraw				: 描画ハンドル	 
*					(i/o) GPoint *pgptPoint			: 点座標構造体
*
*	<return>:	なし
*
*	<description>:	pgptPointにて定義された座標を物理（ローカル）座標から仮想座標へ変換する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*						 NULLの場合:異常処理
*
*						pgptPoint:変換前の座標構造体
*						 NULLの場合:異常処理
*
*						grScreenRect:変換元(物理座標)の矩形エリア
*
*					out:
*						pgptPoint:仮想座標へ変換後の座標構造体
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPTPhysicalToVirtualPoint( HGDRAW hDraw, GPoint *pgptPoint )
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

	GPTMapPoint( pgptPoint, &grScreenRect, &pgdDraw->grVirtualRect );
}
