#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	矩形エリアの拡大/縮小
*
*	<parameter>:	(i/o) GRect *pgrRect			: 矩形構造体
*					(i) GRect *pgrFrom				: 矩形エリア
*					(i) GRect *pgrTo				: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	pgrFromにて定義された矩形エリアをpgrToにて定義された矩形
*					エリアに変換するのと同じ比率でpgrRectにて定義された矩形
*					エリアを変換する。
*	<in/out>:		in:
*						pgrRect:変換前(PgrForm定義矩形エリア)の矩形構造体
*						 NULLの場合:異常処理
*
*						pgrFrom:変換比率算出用の変換前の矩形エリア
*						 NULLの場合:異常処理
*
*						pgrTo:変換比率算出用の変換後の矩形エリア
*						 NULLの場合:異常処理
*
*					out:
*						pgrRect:変換後(PgrTo定義矩形エリア)の矩形構造体
*
*	<exception>:	pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrFromがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrToがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*/
void	GRMapRect( GRect *pgrRect, GRect *pgrFrom, GRect *pgrTo )
{
	long sdx,sdy,ddx,ddy;

#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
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
	
	pgrRect->nXmin = (short)(( (long)( pgrRect->nXmin - pgrFrom->nXmin ) * ddx + ( sdx >> 1 ) ) / sdx + pgrTo->nXmin);
	pgrRect->nYmin = (short)(( (long)( pgrRect->nYmin - pgrFrom->nYmin ) * ddy + ( sdy >> 1 ) ) / sdy + pgrTo->nYmin);
	pgrRect->nXmax = (short)(( (long)( pgrRect->nXmax - pgrFrom->nXmin ) * ddx + ( sdx >> 1 ) ) / sdx + pgrTo->nXmin);
	pgrRect->nYmax = (short)(( (long)( pgrRect->nYmax - pgrFrom->nYmin ) * ddy + ( sdy >> 1 ) ) / sdy + pgrTo->nYmin);
}
