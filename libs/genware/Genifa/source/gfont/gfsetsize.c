#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	
*　				1.00        実体作成作成
*
*	<summary>:	 文字サイズ設定
*
*	<parameter>:		(i) HGFONT	hFont		:指定するフォント
*						(i) short	nWidth		:横幅
*						(i)	short	nHeight		:高さ
*
*	<return>:	0	:失敗
*				1	:成功
*
*	<description>:	指定フォントの文字サイズを設定する
*
*	<in/out>:		in:
*						hFont:フォントハンドル
*						 NULLの場合:異常処理
*
*					out:
*					nWidth:
*					nHeight:	
*					戻り値:
*							FALSE(0):
*								取得失敗
*								hFontがNULLの場合
*							TRUE(1):
*								取得成功
*								hFontがNULLでない場合
*
*	<exception>:	hFontがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
short	GFSetSize( HGFONT hFont, short nWidth, short nHeight )
{
#ifdef CHECK_PARAMETER
	if (hFont == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( gftFunctionTable.fpGPISetSize == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION );
#endif
		return 0;
	}
	/* return GPISetSize( hFont, nWidth, nHeight ); */
	return gftFunctionTable.fpGPISetSize( hFont, nWidth, nHeight );
}
