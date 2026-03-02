#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	多角形定義。
*
*	<parameter>:	(o) GPoly *pgpPolygon				: 多角形構造体
*					(i) short nNumPoints				: 頂点数
*					(i) GPoint *pgptPoints				: 点座標構造体				 
*					(i) GRect *pgrBounds				: 矩形エリア				 
*
*	<return>:	なし
*
*	<description>:	多角形標構造体pgpPolygonにnNumPoints、pgptPoints、
*					pgrBoundsを設定する。	
*
*	<in/out>:		in
*						nNumPoints:頂点数
*
*						pgptPoints:頂点情報を格納した点構造へのポインタ
*						 nNumPoints==0の場合にNULL以外の場合:異常処理
*						 nNumPoints>0の場合にNULLの場合:異常処理
*
*						pgrBounds:矩形エリア
*						 NULLの場合:異常処理
*
*					Out
*						pgpPolygon:定義した多角形構造体
*						 pgpPolygon->nNumPoints:nNumPointsを格納
*						 pgpPolygon->pgptPoints:pgptPointsを格納
*						 pgpPolygon->pgrBounds:pgrBoundsの値を格納
*						 NULLの場合:異常処理
*
*	<exception>:	pgpPolygonがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nNumPointsが0でpgptPointsがNULLでない場合か、nNumPointsが0より大きくpgptPointsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrBoundsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPSetPoly( GPoly *pgpPolygon,  short nNumPoints, GPoint *pgptPoints, GRect *pgrBounds )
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
	if ((nNumPoints == 0 && pgptPoints != NULL) ||
		(nNumPoints > 0 && pgptPoints == NULL)) {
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

	pgpPolygon->nNumPoints = nNumPoints;
	pgpPolygon->pgptPoints = pgptPoints;
	pgpPolygon->grBounds = *pgrBounds;
}
