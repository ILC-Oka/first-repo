#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	矩形エリアの結合処理
*
*	<parameter>:	(i) GRect *pgrSrc1			: 矩形エリア
*					(i) GRect *pgrSrc2			: 矩形エリア
*					(o) GRect *pgrDest			: 合成された矩形エリア
*
*	<return>:	なし
*
*	<description>:	指定された２つの矩形エリアpgrSrc1、pgrSrc2を囲む最小の矩形
*					エリアをpgrDestにセットする。
*
*	<in/out>:		in:
*						pgrSrc1:合成元の矩形構造体
*						 NULLの場合:異常処理
*
*						pgrSrc2:合成元の矩形構造体
*						 NULLの場合:異常処理
*
*					out:
*						pgrDest:合成された矩形構造体
*						 pgrDest->nXmin:pgrSrc1->nXminとpgrSrc2->nXminで小さい座標値
*					 　　pgrDest->nYmin:pgrSrc1->nYminとpgrSrc2->nYminで小さい座標値
*						 pgrDest->nXmax:pgrSrc1->nXmaxとpgrSrc2->nXmaxの大きい座標値
*						 pgrDest->nYmax:pgrSrc1->nYmaxとpgrSrc2->nYmaxの大きい座標値
*						 NULLの場合:異常処理
*
*	<exception>:	pgrSrc1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrSrc2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pgrDestがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GRUnionRect( GRect *pgrSrc1, GRect *pgrSrc2, GRect *pgrDest )
{
#ifdef CHECK_PARAMETER
	if (pgrSrc1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrSrc2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pgrDest->nXmin = (short)min( pgrSrc1->nXmin, pgrSrc2->nXmin );
	pgrDest->nYmin = (short)min( pgrSrc1->nYmin, pgrSrc2->nYmin );
	pgrDest->nXmax = (short)max( pgrSrc1->nXmax, pgrSrc2->nXmax );
	pgrDest->nYmax = (short)max( pgrSrc1->nYmax, pgrSrc2->nYmax );
}
