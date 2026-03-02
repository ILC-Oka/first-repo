#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	リソース簡易フォント設定
*
*	<parameter>:	(i/o) HGDRAW hDraw;				: 描画ハンドル
*					(i)unsigned short usResourceID;	: 簡易フォント設定	
*
*	<return>:	設定したフォントハンドル
* 
*	<description>:	現在のフォントをリソース簡易フォントusResourceIDに変更する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:NULL
*/
HGFONT	GDSetSimpleFontResource( HGDRAW hDraw, unsigned short usResourceID )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GDSetSimpleFont( hDraw, GRCLoadFont( usResourceID ) );
}
