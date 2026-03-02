#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00         インタフェース作成日
*
*	<summary>:	塗りつぶしパターン設定
*
*	<parameter>:	(i/o) HGDRAW hDraw			: 描画ハンドル
*					(i) short nPattern			: 線パターン
*					
*	<return>:	なし
*
*	<description>:	塗潰しパターンを設定する。
*					nPattern
*						NO_DRAW			･･･塗潰しなし
*						FILL_FORE_COLOR	･･･前景色で単色塗潰し
*						FILL_BACK_COLOR	･･･背景色で単色塗潰し
*						0～37			･･･指定番号のパターンで塗潰し
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						nPattern:線パターンの設定値	
*
*					out:
*						pgdDraw->nFillPattern:nPatternの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetFillPattern( HGDRAW hDraw, short nPattern )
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
	if( nPattern >= 0 )
		pgdDraw->nFillPattern = (short)(nPattern % NUM_FILL_PATS);
	else
		pgdDraw->nFillPattern = nPattern;
}
