#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00        実体作成作成
*
*   <summary>:	点構造体のオフセット処理
*
*	<parameter>:	(i/o) GPoint *pgptPoint		: 移動元の点座標構造体
*					(i) short nDx				: X方向の増加量
*					(i) short nDy				: Y方向の増加量
*
*	<return>:	なし
*
*	<description>:	点座標構造体pgptPointをX方向、Y方向にそれぞれnDx、nDyだけ移動する。
*
*	<in/out>:		in:
*						pgptPoint:移動元の点座標
*						 NULLの場合:異常処理
*						
*						nDx:X方向の増加量
*							
*						nDy:Y方向の増加量
*
*					out:
*						pgptPoint:移動後の点座標
*						 pgptPoint->nX:nDxを加えた座標値
*						 pgptPoint->nY:nDyを加えた座標値
*						 増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*	<exception>:	pgptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPTOffsetPoint( GPoint *pgptPoint, short nDx, short nDy)
{
#ifdef CHECK_PARAMETER
	if (pgptPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgptPoint->nX = (short)(pgptPoint->nX + nDx);
	pgptPoint->nY = (short)(pgptPoint->nY + nDy);
}
