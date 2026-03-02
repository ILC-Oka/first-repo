#include <genifa.h>
#include <gprivate.h>

/*
*
*  <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	点構造体のコピー
*
*	<parameter>:	(i) GPoint *pgptSrc				: コピー元
*					(o) GPoint *pgptDest			: コピー先
*
*	<return>:	なし
*
*	<description>:	pgptSrcにて定義された点座標構造体をpgptDestへコピーする。
*
*	<in/out>:		in:
*						pgptSrc:コピー元の点座標構造体
*						NULLの場合:異常処理
*
*					out:
*						pgptDest:コピー先の点座標構造体
*						 pgptSrcの点座標を格納する
*						NULLの場合:異常処理
*
*	<exception>:	pgptSrcがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgptDestがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*/
void	GPTDuplicatePoint( GPoint *pgptSrc, GPoint *pgptDest )
{
#ifdef CHECK_PARAMETER
	if (pgptSrc == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgptDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*pgptDest = *pgptSrc;
}
