#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	
*　				1.00        実体作成作成
*
*	<summary>:	フォント属性設定
*
*	<parameter>:		(i) HGFONT	hFont					:フォント
*						(i)	GFontattribute	*pgfaAttribute	:属性
*
*	<return>:	0	:失敗
*				1	:成功
*
*	<description>:	指定フォントの属性を取得する。
*
*	<in/out>:		in:
*						hFont:指定フォントハンドル
*						 NULLの場合:異常処理
*						pgfaAttribute:設定するフォント属性
*						 NULLの場合:異常処理
*					
*					out:
*						戻り値:
*							FALSE(0):
*								設定失敗
*								hFontがNULLの場合
*							TRUE(1):
*								設定成功
*
*	<exception>:	hFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					pgfaAttributeがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
short	GFSetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute )
{
#ifdef CHECK_PARAMETER
	if (hFont == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgfaAttribute == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( gftFunctionTable.fpGPISetFontAttribute == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION );
#endif
		return 0;
	}

	/* return GPISetFontAttribute( hFont, pgfaAttribute ); */
	return gftFunctionTable.fpGPISetFontAttribute( hFont, pgfaAttribute );
}
