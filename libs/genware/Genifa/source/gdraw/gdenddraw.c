#include <genifa.h>
#include <gprivate.h>

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	描画終了
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*
*	<return>:	なし
*
*	<description>:	画面描画を終了する。基本図形の描画・イメージデータの表示
*					等、画面に描画を行った後にコールする。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDEndDraw( HGDRAW hDraw )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}
