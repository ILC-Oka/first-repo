#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	直線構造体のコピー
*
*	<parameter>:	(i) GLine *pgptSrc				: コピー元
*					(o) GLine *pgptDest				: コピー先
*
*	<return>:	なし
*
*	<description>:	pgptSrcにて定義された直線構造体をpgptDestの直線構造体へ
*					コピーする。
*
*	<in/out>:		in:
*						pgptSrc:コピー元の直線構造体
*							NULLの場合:異常処理
*
*					out:
*						pgrDest:コピー先の直線構造体
*							pgptSrcの直線座標を格納する
*							NULLの場合:異常処理
*
*	<exception>:	pgptSrcがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgptDestがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*/
void	GLDuplicateLine( GLine *pgptSrc, GLine *pgptDest )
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
