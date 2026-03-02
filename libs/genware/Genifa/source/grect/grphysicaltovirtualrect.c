#include <genifa.h>
#include <gprivate.h>

extern GRect grScreenRect;

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	矩形の物理座標から仮想座標へ変換
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i/o) GRect *pgrRect		: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	pgrRectにて定義された矩形エリアを物理（ローカル）座標
*					から仮想座標へ変換する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*						 NULLの場合:異常処理
*
*						pgrRect:変換前の矩形エリア
*						 NULLの場合:異常処理
*
*						grScreenRect:変換元(物理座標)の矩形エリア
*
*					out:
*						pgrRect:仮想座標へ変換後の矩形エリア
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GRPhysicalToVirtualRect( HGDRAW hDraw, GRect *pgrRect )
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
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	GRMapRect( pgrRect, &grScreenRect, &pgdDraw->grVirtualRect );
}
