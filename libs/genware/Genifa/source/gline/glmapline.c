#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	直線座標の拡大/縮小
*
*	<parameter>:	(i/o) GLine *pgrLine			: 直線構造体
*					(i) GRect *pgrForm				: 矩形エリア
*					(i) GRect *pgrTo 				: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	pgrFromにて定義された矩形エリアをpgrToにて定義された矩形
*					エリアに変換するのと同じ比率でpgrLineにて定義された直線
*					構造体を変換する。
*
*
*	<in/out>:		in:
*					pgrLine:変換前(pgrForm定義矩形エリア)の直線構造体
*						 NULLの場合:異常処理
*					
*					pgrFrom:変換比率算出用の変換前の矩形エリア
*						 NULLの場合:異常処理
*
*					pgrTo:変換比率算出用の変換後の矩形エリア
*						 NULLの場合:異常処理
*
*					out:
*					pgrLine:変換後(pgrTo定義矩形エリア)の直線構造体
*
*
*	<exception>:	pgrLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrFromがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrToがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GLMapLine( GLine *pgrLine, GRect *pgrFrom, GRect *pgrTo )
{
	long sdx,sdy,ddx,ddy;

#ifdef CHECK_PARAMETER
	if (pgrLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrFrom == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrTo == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	sdx = max( 1, pgrFrom->nXmax - pgrFrom->nXmin );
	sdy = max( 1, pgrFrom->nYmax - pgrFrom->nYmin );
	ddx = max( 1, pgrTo->nXmax - pgrTo->nXmin );
	ddy = max( 1, pgrTo->nYmax - pgrTo->nYmin );
	
	pgrLine->nX1 = (short)(( (long)( pgrLine->nX1 - pgrFrom->nXmin ) * ddx + ( sdx >> 1 ) ) / sdx + pgrTo->nXmin);
	pgrLine->nY1 = (short)(( (long)( pgrLine->nY1 - pgrFrom->nYmin ) * ddy + ( sdy >> 1 ) ) / sdy + pgrTo->nYmin);
	pgrLine->nX2 = (short)(( (long)( pgrLine->nX2 - pgrFrom->nXmin ) * ddx + ( sdx >> 1 ) ) / sdx + pgrTo->nXmin);
	pgrLine->nY2 = (short)(( (long)( pgrLine->nY2 - pgrFrom->nYmin ) * ddy + ( sdy >> 1 ) ) / sdy + pgrTo->nYmin);
}
