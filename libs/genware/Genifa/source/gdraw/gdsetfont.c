#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成	
*　				1.00        実体作成作成
*
*	<summary>:	フォント指定
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) HGFONT  hFont			:フォントハンドル		
*
*	<return>:	FALSE:	設定失敗
*				TRUE:	設定成功
*
*	<description>:	hFontのフォントを文字描画用のフォントとして
*					設定する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						hFont:フォントハンドル	
*							NULLの場合:異常処理
*
*					out:
*						戻り値:
*								TRUE:hFontのフォントを文字描画用のフォントとして設定成功
*								FALSE:設定失敗								
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FALSE
*					hFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GDSetFont( HGDRAW hDraw, HGFONT hFont )
{
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (hFont == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	if( !pgdDraw ){
		return FALSE;
	}
	pgdDraw->hFont = hFont;
	return TRUE;
}
