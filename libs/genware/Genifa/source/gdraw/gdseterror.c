#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00    S.Okui      インタフェース作成	（2002/07/04)
*
*	<summary>:	ウィンドウの描画を開始する。基本図形の描画・イメージデータの表示
*				等、ウィンドウに描画を行う際に１回だけコールする必要がある。
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						GDSetGlobalErrorを呼び出す。
*						戻り値なし
*/
void	GDSetError( HGDRAW hDraw, unsigned short usErrorCode )
{
	if (hDraw == NULL) {
		GDSetGlobalError (usErrorCode);
	}
	else {
		((GDraw*)hDraw)->usErrorCode = usErrorCode;
	}
}
