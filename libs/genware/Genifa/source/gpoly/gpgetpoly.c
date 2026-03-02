#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	多角形の設定取得
*
*	<parameter>:	(i) GPoly *pgpPolygon				: 取得元の多角形構造体
*					(o) short *numPoints				: 頂点数
*					(o) GPoint **pgptPoints				: 頂点情報を格納した点構造へのポインタ
*					(o) GRect *pgrBounds				: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	numPoints、pgptPoints、pgrBoundsに多角形構造体pgpPolygonの内容を取得する。
*
*	<in/out>:		in
*						pgpPolygon:取得元の多角形構造体
*						 NULLの場合:異常処理
*
*					Out
*						numPoints:頂点数
*						 pgpPolygon->nNumPointsを格納。
*						 NULLの場合:異常処理
*
*						pgptPoints:頂点情報を格納した点構造へのポインタ
*						 pgpPolygon->pgptPointsを格納。
*						 NULLの場合:異常処理
*
*						pgrBounds:矩形エリア
*						 pgrRect->grBoundsを格納。
*						 NULLの場合:異常処理
*
*	<exception>:	pgpPolygonがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nNumPointsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgptPointsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrBoundsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPGetPoly( GPoly *pgpPolygon,  short *nNumPoints, GPoint **pgptPoints, GRect *pgrBounds )
{
#ifdef CHECK_PARAMETER
	if (pgpPolygon == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nNumPoints == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgptPoints == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	*nNumPoints = pgpPolygon->nNumPoints;
	*pgptPoints = pgpPolygon->pgptPoints;
	*pgrBounds = pgpPolygon->grBounds;
}
