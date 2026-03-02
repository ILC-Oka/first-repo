#include <genifa.h>
#include <gprivate.h>

/*
*
*	<summary>:		複数行文字列の行間ピッチ取得
*
*	<parameter>:	(i)HGDRAW hDraw;				: 描画ハンドル
*
*	<return>:		行間ピッチの値
*
*	<description>:	複数行文字列描画時の行間ピッチを取得する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*					out:
*						pgdDraw->usLeading:行間ピッチの設定値
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値0
*/
unsigned short	GDGetTextLeading( HGDRAW hDraw )
{
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	return pgdDraw->usTextLeading;
}
