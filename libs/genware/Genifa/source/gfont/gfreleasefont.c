#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	（2002/07/08)
*　				1.00        実体作成作成（2002/07/21)
*
*	<summary>:	 フォント解放
*
*	<parameter>:		(i) HGFONT	hFont	:フォント
*						
*	<return>:	なし
*
*	<description>:	指定したハンドルのフォントを解放する
*
*	<in/out>:		in:
*						hFont:指定したフォントハンドル
*						 NULLの場合:異常処理
*
*	<exception>:	hFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GFReleaseFont( HGFONT hFont )
{
	if (hFont == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return;
	}
	if( gftFunctionTable.fpGPIReleaseFont == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION );
#endif
		return;
	}
	/* GPIReleaseFont( hFont ); */
	gftFunctionTable.fpGPIReleaseFont( hFont );
}
