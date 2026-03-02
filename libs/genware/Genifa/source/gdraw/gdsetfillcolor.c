#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00         関数作成	
*
*	<summary>:	前景色・背景色設定
*
*	<parameter>:	(i/o) HGDRAW hDraw			:描画ハンドル
*					(i) GColor gcForeColor		:設定する前景色
*					(i) GColor gcBackColor		:設定する背景色
*
*	<return>:	なし
*
*	<description>:	前景色・背景色を設定する。
*					gcForeColor
*						NO_DRAW_COLOR	･･･前景塗潰しなし
*						色コード		･･･指定色コードで前景塗潰し
*					gcBackColor
*						NO_DRAW_COLOR	･･･背景塗潰しなし
*						色コード		･･･指定色コードで背景塗潰し
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						gcForeColor:前景色の設定値	
*						gcBackColor:背景色の設定値
*
*					out:
*						hDraw->gcForeColor:gcForeColorの設定値を格納
*						hDraw->gcBackColor:gcBackColorの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetFillColor( HGDRAW hDraw, GColor gcForeColor, GColor gcBackColor )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GDSetForeColor( hDraw, gcForeColor );
	GDSetBackColor( hDraw, gcBackColor );
}
