#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;

/*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	次の文字取得
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) char *pszString			: 文字列
*					(i) char *pszNow			: 次の文字を探す起点となる
*												  文字位置
*					
*	<return>:	指定文字の次の文字へのポインタ
*			
*	<description>:	指定された文字列の指定文字を起点にして次の文字を検索する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:NULL
*					pszStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:NULL
*					pszNowがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:NULL
*
*/
/* char* GDGetNextChar( HGDRAW hDraw, char *pszString, char *pszNow ) */
GTCHAR* GDGetNextChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszNow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(NULL);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetNextChar == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return gftFunctionTable.fpGPIGetNextChar( hDraw, pszString, pszNow );
}
