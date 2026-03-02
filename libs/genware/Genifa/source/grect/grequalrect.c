#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	矩形エリアの一致確認
*
*	<parameter>:	(i) GRect *pgrSrc1				: 矩形エリア
*					(i) GRect *pgrSrc2				: 矩形エリア
*
*	<return>:	FALSE	:不一致
*				TRUE	:一致
*
*	<description>:	pgrSrc1,pgrSrc2にて定義された矩形エリアが
*					一致するかを調べる。
*	<in/out>:		in:
*						pgrSrc1:比較元の矩形エリア
*							NULLの場合:異常処理
*
*						pgrSrc2:比較元の矩形エリア
*							NULLの場合:異常処理
*					out:
*						戻り値:
*							FALSE:
*								(1)pgrSrc1とpgrSrc2の座標の値が1つでも一致しない場合
*								(2)異常処理実施時
*							TRUE:
*								pgrSrc1とpgrSrc2の座標の値がすべて一致する場合
*
*	<exception>:	pgrSrc1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pgrSrc2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GREqualRect( GRect *pgrSrc1, GRect *pgrSrc2 )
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
	return(short)(	pgrSrc1->nXmin == pgrSrc2->nXmin && 
			pgrSrc1->nYmin == pgrSrc2->nYmin && 
			pgrSrc1->nXmax == pgrSrc2->nXmax && 
			pgrSrc1->nYmax == pgrSrc2->nYmax );
}
