#include <string.h>
#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*
*	<summary>:	矩形のコピー
*
*	<parameter>:	(i) GRect *pgrSrc				: コピー元
*					(o) GRect *pgrDest				: コピー先
*
*	<return>:	なし
*
*	<description>:	pgrSrcにて定義された矩形エリアをpgrDestの
*					矩形エリアへコピーする。
*
*	<in/out>:		in:
*						pgrSrc:複製元の矩形領域
*							NULLの場合:異常処理
*					out:
*						pgrDest:複製先の矩形領域
*							pgrSrcの矩形領域を格納する
*							NULLの場合:異常処理
*
*	<exception>:	pgrSrcがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrDestがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GRDuplicateRect( GRect *pgrSrc, GRect *pgrDest )
{
#ifdef CHECK_PARAMETER
	if (pgrSrc == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy(pgrDest,pgrSrc,sizeof(GRect));
}
