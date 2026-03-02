#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	矩形のリサイズ
*
*	<parameter>:	(i/o) GRect *pgrRect			: 矩形エリア
*					(i) short nDx					: X方向増加量
*					(i) short nDy					: Y方向増加量
*
*	<return>:	なし
*
*	<description>:	pgtRectの始点X座標をnDxだけマイナスし、終点X座標をnDxだけプラスする。
*					また始点Y座標をnDyだけマイナスし、終点Y座標をnDyだけプラスする。
*	<in/out>:		in:
*						pgrRect:移動元の矩形エリア
*						 NULLの場合:異常処理
*						
*						nDx:X方向増加量
*						
*						nDy:Y方向増加量
*					
*					out:
*						pgrRect:移動先の矩形エリア
*						 pgrRect->nXmin:nDxを引いた座標値
*						 pgrRect->nYmin:nDyを引いた座標値
*						 pgrRect->nXmax:nDxを加えた座標値
*						 pgrRect->nYmax:nDyを加えた座標値
*
*						 増加量を加えた座標値が
*						  pgrRect->nXmin>pgrRect->nXmax
*						  pgrRect->nYmin>pgrRect->nYmax
*						 となる場合は、	
*						  pgrRect->nXmin<pgrRect->nXmax
*						  pgrRect->nYmin<pgrRect->nYmax
*						 となるように入換する。
*
*						 増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*	<exception>:	pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし						
*						　
*/
void	GRResizeRect( GRect *pgrRect, short nDx, short nDy )
{
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pgrRect->nXmin = (short)(pgrRect->nXmin - nDx);
	pgrRect->nYmin = (short)(pgrRect->nYmin - nDy);
	pgrRect->nXmax = (short)(pgrRect->nXmax + nDx);
	pgrRect->nYmax = (short)(pgrRect->nYmax + nDy);
	
	pgrRect->nXmin = (short)min( pgrRect->nXmin, pgrRect->nXmax );
	pgrRect->nYmin = (short)min( pgrRect->nYmin, pgrRect->nYmax );
	pgrRect->nXmax = (short)max( pgrRect->nXmin, pgrRect->nXmax );
	pgrRect->nYmax = (short)max( pgrRect->nYmin, pgrRect->nYmax );
}
