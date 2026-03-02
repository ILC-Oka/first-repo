#include <genifa.h>
#include <gprivate.h>

/*
*
*  <histroy>:  0.00          インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	点構造体の物理座標から仮想座標への変換
*
*	<parameter>:	(i/o) HGDRAW hDraw					: 描画ハンドル 
*					(i) GPoint *pgptPoint				: 点座標構造体
*
*	<return>:	なし
*
*	<description>:	pgptPointにて定義された点を仮想画面の座標系に変換する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*						NULLの場合:異常処理
*						
*						pgptPoint:変換前の点座標構造体
*						NULLの場合:異常処理
*
*					out:
*						pgptPoint:変換後の点座標構造体
*							描画条件が仮想描画モード:仮想画面の座標系へ変換
*							上記以外のモード:点座標原点オフセット処理(物理座標)
*												
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPTMapToVirtualPoint( HGDRAW hDraw, GPoint *pgptPoint )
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
    if( pgdDraw->nDrawCondition & DRAW_CONDITION_VIRTUAL_MODE ) {
		GPTPhysicalToVirtualPoint( hDraw, pgptPoint );
    }else {
		if(pgdDraw->gptLocalOrigin.nX || pgdDraw->gptLocalOrigin.nY) {
			pgptPoint->nX = (short)(pgptPoint->nX + pgdDraw->gptLocalOrigin.nX);
			pgptPoint->nY = (short)(pgptPoint->nY + pgdDraw->gptLocalOrigin.nY);
		}
    }
}
