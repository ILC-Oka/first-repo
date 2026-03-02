#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成　
*				1.00			関数作成			
*
*	<summary>:	描画時のラスタオペレーション設定
*
*	<parameter>:	(i/o) HGDRAW hDraw			: 描画ハンドル
*					(i) short nMode				: ラスタオペレーション
*					
*	<return>:	なし
*
*	<description>:	描画時のラスタオペレーションを設定する。
*					GRASTER_OPERATION_REPLACE	･･･上書き
*					GRASTER_OPERATION_AND		･･･下地とのAND
*					GRASTER_OPERATION_OR		･･･下地とのOR
*					GRASTER_OPERATION_XOR		･･･下地とのXOR
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetDrawingMode( HGDRAW hDraw, short nMode )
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
	pgdDraw->nDrawingMode = nMode;
}
