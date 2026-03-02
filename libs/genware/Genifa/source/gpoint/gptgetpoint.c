#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00     インタフェース修正 実体作成作成
*
*	<summary>:	点構造体の内容取得
*
*	<parameter>:	(i) GPoint *pgptPoint		: 取得元の点座標構造体
*					(o) short *nX				: 点座標構造体のX座標
*					(o) short *nY				: 点座標構造体のY座標
*
*	<return>:	なし
*
*	<description>:	(nX,nY)に点座標構造体pgptPointの内容を取得する。
*
*	<in/out>:		in
*						pgptPoint:取得元の点座標
*						 NULLの場合:異常処理
*
*					Out
*						nX:点座標構造体のX座標
*						 pgptPoint->nXを格納。
*						 NULLの場合:異常処理
*
*						nY:点座標構造体のY座標
*						 pgptPoint->nYを格納。
*						 NULLの場合:異常処理
*
*	<exception>:	pgptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nXがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nYがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPTGetPoint( GPoint *pgptPoint, short *nX, short *nY )
{
#ifdef CHECK_PARAMETER
	if (pgptPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nX == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nY == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*nX = pgptPoint->nX;
	*nY = pgptPoint->nY;
}
