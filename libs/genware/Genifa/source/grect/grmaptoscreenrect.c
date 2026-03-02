#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成	
*　			1.00        実体作成作成
*
*	<summary>:	pgrRectにて定義された矩形エリアを実画面の座標系に変換する
*
*	<parameter>:	(i) HGDRAW　hDraw			: 描画ハンドル
*					(i/o) GRect *pgrRect		: 矩形構造体	
*
*	<return>:	なし
*
*	<description>:	pgrRectにて定義された矩形エリアを実画面の座標系に変換する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*						 NULLの場合:異常処理
*
*						pgrRect:変換前の矩形構造体
*						 NULLの場合:異常処理
*
*					out:
*						pgrRect:変換後の矩形構造体
*							描画条件が仮想描画モード:実画面座標系へ変換
*							上記以外のモード:矩形オフセット処理
*												
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GRMapToScreenRect( HGDRAW hDraw, GRect *pgrRect )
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

    if( pgdDraw->nDrawCondition & DRAW_CONDITION_VIRTUAL_MODE ) {
		GRVirtualToPhysicalRect(hDraw, pgrRect);
	}else{
/*		if(cw->localorigin.X || cw->localorigin.Y) {*/
		if(pgdDraw->gptLocalOrigin.nX || pgdDraw->gptLocalOrigin.nY) {
/*			offset_rect(r,-cw->localorigin.X,-cw->localorigin.Y);*/
			GROffsetRect(pgrRect,(short)(-pgdDraw->gptLocalOrigin.nX),(short)(-pgdDraw->gptLocalOrigin.nY));
		}
    }
}
