#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	直線構造体の定義
*
*	<parameter>:	(o) GLine *pglLine			: 直線構造体
*					(i) short nX1				: 始点のX座標
*					(i) short nY1 				: 始点のY座標
*					(i) short nX2 				: 終点のX座標
*					(i) short nY2 				: 終点のY座標
*
*	<return>:	なし
*
*	<description>:	直線構造体を定義する。直線の始点の座標が(nX1,nY1)終点の座標が
*					(nX2,nX2)として指定する。
*
*	<in/out>		in:
*						nX1:始点のX座標
*
*						nY1:始点のY座標
*
*						nX2:終点のX座標
*
*						nY2:終点のY座標
*
*					out:
*						pglLine:定義されて矩形エリア
*						 pglLine->nX1:nX1の座標値を格納
*						 pglLine->nY1:nY1の座標値を格納
*						 pglLine->nX2:nX2の座標値を格納
*						 pglLine->nY2:nY2の座標値を格納
*						 NULLの場合:異常処理
*
*	<exception>:	pglLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GLSetLine( GLine *pglLine, short nX1, short nY1, short nX2, short nY2 )
{
#ifdef CHECK_PARAMETER
	if (pglLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pglLine->nX1 = nX1;
	pglLine->nY1 = nY1;
	pglLine->nX2 = nX2;
	pglLine->nY2 = nY2;
}
