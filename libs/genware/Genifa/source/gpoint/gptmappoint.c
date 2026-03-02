#include <genifa.h>
#include <gprivate.h>

/*
*
*  <histroy>:  0.00          インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	pgrFromにて定義された矩形エリアをpgrToにて定義された矩形
*				エリアに変換するのと同じ比率でpgptPointにて定義された点座標
*				構造体を変換する。
*
*	<parameter>:	(i/o) GPoint *pgptPoint			: 点座標
*					(i) GRect *pgrFrom				: 矩形エリア
*					(i) GRect *pgrTo				: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	

*	<in/out>:		in:
*					pgptPoint:変換前(PgrForm定義矩形エリア)の点座標
*						 NULLの場合:異常処理
*					
*					pgrFrom:変換比率算出用の変換前の矩形エリア
*						 NULLの場合:異常処理
*
*					pgrTo:変換比率算出用の変換後の矩形エリア
*						 NULLの場合:異常処理
*
*					out:
*					pgptPoint:変換後(PgrTo定義矩形エリア)の点座標
*
*	<exception>:	pgptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrFromがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrToがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPTMapPoint( GPoint *pgptPoint, GRect *pgrFrom, GRect *pgrTo )
{
	long lSdx,lSdy,lDdx,lDdy;

#ifdef CHECK_PARAMETER
	if (pgptPoint == NULL) {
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

	lSdx = max(1,pgrFrom->nXmax - pgrFrom->nXmin);
	lSdy = max(1,pgrFrom->nYmax - pgrFrom->nYmin);
	lDdx = max(1,pgrTo->nXmax - pgrTo->nXmin);	/* silly to map to 0!!*/
	lDdy = max(1,pgrTo->nYmax - pgrTo->nYmin);
	pgptPoint->nX = (short)(((long)(pgptPoint->nX - pgrFrom->nXmin) * lDdx + (lSdx>>1) ) / lSdx + pgrTo->nXmin);
	pgptPoint->nY = (short)(((long)(pgptPoint->nY - pgrFrom->nYmin) * lDdy + (lSdy>>1) ) / lSdy + pgrTo->nYmin);
}
