#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00          関数作成
*
*	<summary>:	塗りつぶし属性設定
*
*	<parameter>:	(i/o) HGDRAW hDraw;			: 描画ハンドル
*					(i) short nPattern;			: 塗潰しパターン
*					(i) GColor gcForeColor;		: 前景色
*					(i) GColor gcBackColor;		: 背景色
*					
*	<return>:	なし
*
*	<description>:	塗潰し属性を設定する。
*					nPattern
*						NO_DRAW			･･･塗潰しなし
*						FILL_FORE_COLOR	･･･前景色で単色塗潰し
*						FILL_BACK_COLOR	･･･背景色で単色塗潰し
*						0～37			･･･指定番号のパターンで塗潰し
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
*						nPattern:塗潰しパターンの設定値
*						gcForeColor:前景色の設定値	
*						gcBackColor:背景色の設定値
*
*					out:
*						hDraw->nFillPattern:nPatternの設定値を格納
*						hDraw->gcForeColor:gcForeColorの設定値を格納
*						hDraw->gcBackColor:gcBackColorの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetFillAttribute( HGDRAW hDraw, short nPattern, GColor gcForeColor, GColor gcBackColor )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GDSetFillPattern( hDraw, nPattern );
	GDSetFillColor( hDraw, gcForeColor, gcBackColor );
}
