#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	文字列表示モードの設定。
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) short	nTextMode		: 0:普通(NORMAL) 1:ぼかし(FEINT) 2:背景色を残して(TRANS)
*
*	<return>:	なし
*
*	<description>:	文字列表示モードを設定する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						nTextMode:文字列表示モードの設定値	
*
*					out:
*						pgdDraw->nTextMode:nTextModeの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetTextMode( HGDRAW hDraw, short nTextMode )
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
	pgdDraw->nTextMode = nTextMode;
}
