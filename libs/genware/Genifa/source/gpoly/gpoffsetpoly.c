#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	多角形のオフセット処理
*
*	<parameter>:	(i/o) GPoly *pgpPolygon			: 移動元の多角形
*					(i) short nDx					: X方向の増加量
*					(i) short nDy					: Y方向の増加量				 
*
*	<return>:	なし
*
*	<description>:	pgpPolygonにて定義された多角形をX方向、Y方向に
*					それぞれnDx、nDyだけ移動させる。
*
*	<in/out>:		in:
*						pgpPolygon:移動元の多角形構造体
*						 NULLの場合:異常処理
*						
*						nDx:X方向の増加量
*							
*						nDy:Y方向の増加量
*
*					out:
*						pgpPolygon:移動後の多角形構造体
*						 pgpPolygon->nNumPoints:不変
*
*						 pgpPolygon->pgptPoints
* 						  pgpPolygon->pgptPoints[pgpPolygon->nNumPoints-1]以下の頂点座標
*						   pgpPolygon->pgptPoints[].nX:nDxを加えた座標値
*						   pgpPolygon->pgptPoints[].nY:nDyを加えた座標値
*						   増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*						  pgpPolygon->pgptPoints[pgpPolygon->nNumPoints]以上の頂点座標
*						   pgpPolygon->pgptPoints[].nX:不変
*						   pgpPolygon->pgptPoints[].nY:不変
*
*						 pgpPolygon->grBounds
*						  pgpPolygon->grBounds.nXmin:nDxを加えた座標値
*						  pgpPolygon->grBounds.nYmin:nDyを加えた座標値
*						  pgpPolygon->grBounds.nXmax:nDxを加えた座標値
*						  pgpPolygon->grBounds.nYmax:nDyを加えた座標値
*						  増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*	<exception>:	pgpPolygonがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPOffsetPoly( GPoly *pgpPolygon, short nDx, short nDy )
{
	short nCount;

#ifdef CHECK_PARAMETER
	if (pgpPolygon == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( nCount = 0; nCount < pgpPolygon->nNumPoints; nCount++ )
		GPTOffsetPoint( &pgpPolygon->pgptPoints[nCount], nDx, nDy );
}
