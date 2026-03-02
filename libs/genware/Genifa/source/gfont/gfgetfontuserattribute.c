#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成
*　				1.00       実体作成作成
*
*	<summary>:	 フォントの独自フォント属性取得
*
*	<parameter>:		(i) HGFONT	hFont				:フォント
*						(i)	short	*pnAttributeArray	:ユーザ独自属性
*
*	<return>:	0	:失敗
*				1	:成功
*
*	<description>:	フォントハンドルの独自フォント属性を取得する。
*
*	<in/out>:		in:
*						hFont:フォントハンドル
*						 NULLの場合:異常処理
*						pnAttributeArray:取得する現在のユーザーフォント属性
*						 NULLの場合:異常処理
*					
*					out:
*						戻り値:
*							FALSE(0):
*								取得失敗
*								
*							TRUE(1):
*								取得成功
*								
*
*	<exception>:	hFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					pnAttributeArrayがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
short	GFGetFontUserAttribute( HGFONT hFont, short *pnAttributeArray )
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
	if (pnAttributeArray == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( gftFunctionTable.fpGPIGetFontUserAttribute == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION );
#endif
		return 0;
	}
	/* return GPIGetFontUserAttribute( hFont, pnAttributeArray ); */
	return gftFunctionTable.fpGPIGetFontUserAttribute( hFont, pnAttributeArray );
}
