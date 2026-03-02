#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	
*　				1.00        実体作成作成
*
*	<summary>:	 指定した番号のフォント情報を取得する
*
*	<parameter>:		(i)	short nIndex		:フォント番号
*						(i)	GFont	*pgfFont	:フォント情報
*						
*	<return>:	0	:失敗
*				1	:成功
*
*	<description>:	プラットフォームでサポートしている
*					指定フォント番号のフォント情報を取得する。
*
*	<in/out>:		in:
*						nIndex:指定したフォント番号
*						pgfFont:取得するフォント情報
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
*	<exception>:	pgfFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
short	GFGetFontInformation( short nIndex, GFont **pgfFont )
{
#ifdef CHECK_PARAMETER
	if (pgfFont == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( gftFunctionTable.fpGPIGetFontInformation == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION );
#endif
		return 0;
	}
	/* return GPIGetFontInformation( nIndex, pgfFont ); */
	return gftFunctionTable.fpGPIGetFontInformation( nIndex, pgfFont );
}
