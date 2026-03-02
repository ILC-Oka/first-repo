#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00         インタフェース作成日
*
*	<summary>:	複数行文字列の行間ピッチ設定
*
*	<parameter>:	(i/o)HGDRAW hDraw;				: 描画ハンドル
*					(i)unsigned short usLeading;	: 行間ピッチ
*
*	<return>:	なし
*
*	<description>:	複数行文字列の行間ピッチを指定する。この関数で設定した行間ピッチ
*					はGDDrawCaptionString(GDDrawCaptionStringResource)で複数行の文字
*					列を表示するときに行と行との間にusLeadingで指定したドット分スペー
*					スをあける。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						usLeading:行間ピッチ
*
*					out:
*						pgdDraw->usLeading:usLeadingの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetTextLeading( HGDRAW hDraw, unsigned short usLeading )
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
	pgdDraw->usTextLeading = usLeading;
}
