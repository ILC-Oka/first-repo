#include <genifa.h>
#include <gprivate.h>

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	描画開始
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*
*	<return>:	なし
*
*	<description>:	基本図形の描画・イメージデータの表示等、画面に描画を
*					行う際に１回だけコールする必要がある。
*	<note>:			現状無処理である。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					
*/
void	GDBeginDraw( HGDRAW hDraw )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/*  描画前に必要な処理がある場合はここに記述する。 */
	/*  現状では無処理 */
}
