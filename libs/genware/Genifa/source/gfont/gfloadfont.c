#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成
*　				1.00        実体作成作成
*
*	<summary>:	 指定フォントのロード
*
*	<parameter>:	(i) char	*pszFontName	:フォント名
*
*	<return>:	フォントハンドル
*
*	<description>:	指定したフォントを使用可能な状態にしてハンドルを返す
*
*	<in/out>:		in:
*						pszFontName:指定フォント名
*						 NULLの場合:異常処理
*					
*					out:
*						戻り値:
*							NULL:取得失敗
*							NULL以外: フォントハンドル
*						 NULLの場合:異常処理
*
*	<exception>:	pszFontNameがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:NULL
*					GPILoadFont関数の戻り値がNULLの場合:
*						ロードフォント異常(エラーコードGERROR_FONT_NOT_LOADED)
*						戻り値:NULL
*/
/* HGFONT	GFLoadFont( char *pszFontName ) */
HGFONT	GFLoadFont( GTCHAR *pszFontName )
{
	HGFONT	hFont;

#ifdef CHECK_PARAMETER
	if (pszFontName == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( gftFunctionTable.fpGPILoadFont == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION );
#endif
		return NULL;
	}

	/* hFont = GPILoadFont( pszFontName ); */
	hFont = gftFunctionTable.fpGPILoadFont( pszFontName );

#ifdef CHECK_FONT_LOAD
	if (hFont == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_FONT_NOT_LOADED);
		GDSetGlobalError (GERROR_FONT_NOT_LOADED);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return hFont;
}
