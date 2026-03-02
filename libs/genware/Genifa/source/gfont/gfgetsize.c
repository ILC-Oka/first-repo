#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	
*　				1.00        実体作成作成
*
*	<summary>:	 フォントサイズ取得
*
*	<parameter>:		(i) HGFONT	hFont	:フォント
*						(o) short	nWidth	:横幅
*						(o)	short	nHeight	:高さ
*
*	<return>:	0	:失敗
*				1	:成功
*
*	<description>:	指定フォントハンドルの現在のフォントサイズを取得する。
*
*	<exception>:	hFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					nWidthがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					nHeightがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
short	GFGetSize( HGFONT hFont, short *nWidth, short *nHeight )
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
	if (nWidth == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nHeight == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( gftFunctionTable.fpGPIGetSize == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION );
#endif
		return 0;
	}

	/* return GPIGetSize( hFont, nWidth, nHeight ); */
	return gftFunctionTable.fpGPIGetSize( hFont, nWidth, nHeight );
}
