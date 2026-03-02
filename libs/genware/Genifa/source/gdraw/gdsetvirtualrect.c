#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00         インタフェース作成日
*
*	<summary>:	仮想座標の矩形領域設定
*
*	<parameter>:	(i/o) HGDRAW hDraw					: 描画ハンドル
*					(i) GRect *pgrVirtual				: 仮想座標矩形領域
*
*	<return>:	なし
*
*	<description>:	仮想座標系の矩形領域をpgrVirtualに設定する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						pgrVirtual:仮想座標矩形領域
*
*					out:
*						pgdDraw->grVirtualRect:pgrVirtualの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrVirtualがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDSetVirtualRect( HGDRAW hDraw, GRect *pgrVirtual )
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
	if (pgrVirtual == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	GRDuplicateRect( pgrVirtual, &pgdDraw->grVirtualRect );
}
