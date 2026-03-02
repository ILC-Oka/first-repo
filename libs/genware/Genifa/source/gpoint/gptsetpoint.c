#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00        実体作成作成
*
*	<summary>:	点構造体定義
*
*	<parameter>:	(o) GPoint *pgptPoint		: 点座標構造体
*					(i) short nX				: X方向の座標
*					(i) short nY				: Y方向の座標
*
*	<return>:	なし
*
*	<description>:	点座標構造体pgptPointに(nX,nY)の座標を設定する。
*
*	<in/out>		in:
*						nX1:X座標
*
*						nY1:Y座標
*
*					out:
*						pgptPoint:定義された点座標構造体
*						 pgptPoint->nX:nX1
*						 pgptPoint->nY:nY1
*						 NULLの場合:異常処理
*
*	<exception>:	pgptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GPTSetPoint( GPoint *pgptPoint, short nX, short nY )
{
#ifdef CHECK_PARAMETER
	if (pgptPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgptPoint->nX = nX;
	pgptPoint->nY = nY;
}
