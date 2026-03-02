#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	簡易フォント設定
*
*	<parameter>:	(i/o) HGDRAW hDraw;			: 描画ハンドル
*					(i)GSimpleFont *pFont;		: 簡易フォント設定	
*
*	<return>:	設定したフォントハンドル
*
*	<description>:	現在のフォントを簡易フォントpFontに変更する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:NULL
*					pFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:NULL
*/
HGFONT	GDSetSimpleFont( HGDRAW hDraw, GSimpleFont *pFont )
{
	HGFONT hFont;
	GFontAttribute gfAttribute={0};
	
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pFont == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	hFont = GFLoadFont( pFont->szFontName );
	if( hFont == NULL ){
		GDSetFont( hDraw, NULL );
		return NULL;
	}
	gfAttribute.usWidth = pFont->ucSize;
	gfAttribute.usHeight = pFont->ucSize;
	gfAttribute.ucXScale = pFont->gptXScale;
	gfAttribute.ucYScale = pFont->gptYScale;
	gfAttribute.usWeight = pFont->ucWeight;
	if( pFont->ucStyle & GFONT_STYLE_ITALIC ){
		gfAttribute.usItalic = 1;
	}
	if( pFont->ucStyle & GFONT_STYLE_OUTLINE ){
		gfAttribute.usOutline = 1;
	}
	gfAttribute.usExStyle = pFont->ucExStyle;
	gfAttribute.ucDirection = pFont->ucDirection;
	GFSetFontAttribute( hFont, &gfAttribute );

	GDSetFont( hDraw, hFont );
	return hFont;
}
