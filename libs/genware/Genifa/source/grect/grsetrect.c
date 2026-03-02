#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*  				1.00          関数作成			
*
*	<summary>:	矩形エリア定義
*				
*
*	<parameter>:	(o) GRect *pgrRect				: 矩形エリア
*					(i) short nX1					: 左上角のX座標
*					(i) short nY1					: 左上角のY座標
*					(i) short nX2					: 右下角のX座標
*					(i) short nY2					: 右下角のY座標
*
*	<return>:		なし
*
*	<description>:	矩形の左上角の座標が(nX1,nY2)右下角の座標が(nX2,nY2)として
*					指定する。
*
*	<in/out>		in:
*						nX1:左上角のX座標
*
*						nY1:左上角のY座標
*
*						nX2:右下角のX座標
*
*						nY2:右下角のY座標
*
*					out:
*						pgrRect1:定義されて矩形エリア
*						 pgrRect->nXmin:nX1とnX2で小さい座標値を格納
*						 pgrRect->nYmin:nY1とnY2で小さい座標値を格納
*						 pgrRect->nXmax:nX1とnX2で大きい座標値を格納
*						 pgrRect->nYmax:nY1とnY2で大きい座標値を格納
*						 NULLの場合:異常処理
*
*	<exception>:	pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void GRSetRect( GRect *pgrRect, short nX1, short nY1, 
								short nX2, short nY2 )
{
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pgrRect->nXmin = (short)min( nX1, nX2 );
	pgrRect->nYmin = (short)min( nY1, nY2 );
	pgrRect->nXmax = (short)max( nX1, nX2 );
	pgrRect->nYmax = (short)max( nY1, nY2 );
}
