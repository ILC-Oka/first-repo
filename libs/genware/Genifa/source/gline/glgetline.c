#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	直線の取得
*
*	<parameter>:	(i) GLine *pglLine			: 取得元の直線構造体
*					(o) short *nX1				: 直線構造体の始点のX座標
*					(o) short *nY1 				: 直線構造体の始点のY座標
*					(o) short *nX2				: 直線構造体の終点のX座標
*					(o) short *nY2				: 直線構造体の終点のY座標
*
*	<return>:	なし
*
*	<description>:	(nX1,nY1)、(nX2,nY2)に直線構造体pglLineの内容を取得する。
*
*	<in/out>:		in
*						pglLine:取得元の直線構造体
*						 NULLの場合:異常処理
*
*					Out
*						nX1:始点のX座標
*						 pglLine->nX1を格納。
*						 NULLの場合:異常処理
*
*						nY1:始点のY座標
*						 pglLine->nY1を格納。
*						 NULLの場合:異常処理
*
*						nX2:終点のX座標
*						 pglLine->nX2を格納。
*						 NULLの場合:異常処理
*
*						nY2:終点のY座標
*						 pglLine->nY2を格納。
*						 NULLの場合:異常処理
*
*	<exception>:	pglLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nX1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nY1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nX2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nY2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GLGetLine( GLine *pglLine, short *nX1, short *nY1, short *nX2, short *nY2 )
{
#ifdef CHECK_PARAMETER
	if (pglLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nX1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nY1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nX2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nY2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*nX1 = pglLine->nX1;
	*nY1 = pglLine->nY1;
	*nX2 = pglLine->nX2;
	*nY2 = pglLine->nY2;
}
