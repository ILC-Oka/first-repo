#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	直線構造体にオフセット処理
*
*	<parameter>:	(i/o) GLine *pglLine		: 移動元の直線
*					(i) short nDx				: X方向の増加量
*					(i) short nDy 				: Y方向の増加量
*
*	<return>:	なし
*
*	<description>:	*pglLineにて定義される直線をX方向、Y方向にそれぞれnDx,nDy
*					だけ移動する。
*
*	<in/out>:		in:
*						pglLine:移動元の直線構造体
*						 NULLの場合:異常処理
*						
*						nDx:X方向の増加量
*							
*						nDy:Y方向の増加量
*
*					out:
*						pglLine:移動後の直線構造体
*						 pgrRect->nX1:nDxを加えた座標値
*						 pgrRect->nY1:nDyを加えた座標値
*						 pgrRect->nX2:nDxを加えた座標値
*						 pgrRect->nY2:nDyを加えた座標値
*						 増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*	<exception>:	pglLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GLOffsetLine( GLine *pglLine, short nDx, short nDy )
{
#ifdef CHECK_PARAMETER
	if (pglLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pglLine->nX1 = (short)(pglLine->nX1 + nDx);
	pglLine->nY1 = (short)(pglLine->nY1 + nDy);
	pglLine->nX2 = (short)(pglLine->nX2 + nDx);
	pglLine->nY2 = (short)(pglLine->nY2 + nDy);
}
