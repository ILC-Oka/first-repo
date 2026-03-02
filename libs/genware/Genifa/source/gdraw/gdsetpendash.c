#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	線パターン設定
*
*	<parameter>:	(i/o) HGDRAW hDraw			: 描画ハンドル
*					(i) short nDash				: 線パターン
*					
*	<return>:	なし
*			
*	<description>:	線を書くときに使用する線パターンを指定する。
*					nDash
*						0:実線
*						1～8:定義済み線パターン
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						nDash:線パターンの設定値	
*
*					out:
*						pgdDraw->nPenDash:nDashの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*
*/
void	GDSetPenDash( HGDRAW hDraw, short nDash )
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

	pgdDraw->nPenDash = nDash;
}
