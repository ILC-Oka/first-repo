#include <genifa.h>
#include <gprivate.h>



/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	背景色の設定
*
*	<parameter>:	(i/o) HGDRAW hDraw		:描画ハンドル
*					(i) GColor gcBackColor	:設定する背景色
*
*	<return>:	なし
*
*	<description>:	背景色を設定する。
*					背景色として NO_DRAW_COLOR を指定した場合は、描画時に
*					背景色のピクセルは塗潰されない。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						
*						gcBackColor:設定する背景色
*
*					out:
*						pgdDraw->gcBackColor:gcBackColorを設定
*						 						 
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetBackColor( HGDRAW hDraw, GColor gcBackColor )
{
	GDraw *	pgdDraw = (GDraw*)hDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw->gcBackColorOriginal = gcBackColor;
	if(hDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE) {
		pgdDraw->gcBackColor = GDGetPlatformColor(hDraw, gcBackColor);
	} else {
		pgdDraw->gcBackColor = gcBackColor;
	}

	return;
}
