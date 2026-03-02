#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  	0.00          インタフェース作成	
*					1.00			関数作成			
*
*	<summary>:		矩形エリアの重なり確認
*
*	<parameter>:	(i) GRect *pgrSrc1				: 矩形エリア
*					(i) GRect *pgrSrc2				: 矩形エリア
*					(o) GRect *pgrDest				: 矩形エリア
*
*	<return>:		FALSE	:pgrSrc1とpgrSrc2が重なっていない。（pgrDestは不定）
*					TRUE 	:pgrSrc1とpgrSrc2が重なっている。
*
*	<description>:	pgrSrc1とpgrSrc2の２つの矩形エリアが重なっているかを調べる。
*					重なっている場合は、pgrDestにその矩形エリアをセットする。
*
*	<in/out>:		in:
*						pgrSrc1:重なりをチェックする矩形エリア
*						 NULLの場合:異常処理
*
*						pgrSrc2:重なりをチェックする矩形エリア
*						 NULLの場合:異常処理
*					out:
*						戻り値:
*	 					 FALSE:
*						  (1)重なりがなかった場合
*							pgrSrc1->nXmaxがpgrSrc2->nXminより小さい時
*							pgrSrc1->nXminがpgrSrc2->nXmaxより大きい時
*							pgrSrc1->nYmaxがpgrSrc2->nYminより小さい時
*							pgrSrc1->nYminがpgrSrc2->nYmaxより大きい時
*						  (2)異常処理実施時
*						 TRUE:
*						  重なりがあった場合
*
*						pgrDest:重なった矩形領域
*						 pgrDest->nXmin:pgrSrc1->nXminとpgrSrc2->nXminの大きな値
*					 　　pgrDest->nYmin:pgrSrc1->nYminとpgrSrc2->nYminの大きな値
*						 pgrDest->nXmax:pgrSrc1->nXmaxとpgrSrc2->nXmaxの小さな値
*						 pgrDest->nYmax:pgrSrc1->nYmaxとpgrSrc2->nYmaxの小さな値
*						 NULLの場合:異常処理
*
*	<exception>:	pgrSrc1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pgrSrc2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pgrDestがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GRInceptRect( GRect *pgrSrc1, GRect *pgrSrc2, GRect *pgrDest )
{
#ifdef CHECK_PARAMETER
	if (pgrSrc1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrSrc2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if(	pgrSrc1->nXmax < pgrSrc2->nXmin || pgrSrc1->nXmin > pgrSrc2->nXmax ||
		pgrSrc1->nYmax < pgrSrc2->nYmin || pgrSrc1->nYmin > pgrSrc2->nYmax )
		return(FALSE);			/* no overlap */

	pgrDest->nXmin = (short)max(pgrSrc1->nXmin,pgrSrc2->nXmin);
	pgrDest->nYmin = (short)max(pgrSrc1->nYmin,pgrSrc2->nYmin);
	pgrDest->nXmax = (short)min(pgrSrc1->nXmax,pgrSrc2->nXmax);
	pgrDest->nYmax = (short)min(pgrSrc1->nYmax,pgrSrc2->nYmax);
	return(TRUE);
}
