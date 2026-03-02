#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	多角形の拡大/縮小
*
*	<parameter>:	(i/o) GPoly *pgpPolygon			: 多角形構造体
*					(i) GRect *pgrFrom				: 矩形エリア構造体
*					(i) GRect *pgrTo				: 矩形エリア構造体
*
*	<return>:	なし
*
*	<description>:	pgrFromにて定義された矩形エリアをpgrToにて定義された矩形
*					エリアに変換するのと同じ比率でpgpPolygonにて定義された
*					多角形を変換する。
*
*	<in/out>:		in:
*					pgpPolygon:変換前(PgrForm定義矩形エリア)の多角形構造体
*						 NULLの場合:異常処理
*					
*					pgrFrom:変換比率算出用の変換前の矩形エリア
*						 NULLの場合:異常処理
*
*					pgrTo:変換比率算出用の変換後の矩形エリア
*						 NULLの場合:異常処理
*
*					out:
*					pgpPolygon:変換後(PgrTo定義矩形エリア)の多角形構造体
*	
*	<exception>:	pgpPolygonがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrFromがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrToがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPMapPoly( GPoly *pgpPolygon, GRect *pgrFrom, GRect *pgrTo )
{
	short nCount;

#ifdef CHECK_PARAMETER
	if (pgpPolygon == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrFrom == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrTo == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	for( nCount = 0; nCount < pgpPolygon->nNumPoints; nCount++ )
		GPTMapPoint( &pgpPolygon->pgptPoints[nCount], pgrFrom, pgrTo );
	GRMapRect( &pgpPolygon->grBounds, pgrFrom, pgrTo );
}
