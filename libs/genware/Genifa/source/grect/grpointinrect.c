#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:		0.00          インタフェース作成	
*					1.00			関数作成
*
*	<summary>:		点座標が矩形座標内に含まれるか確認
*
*	<parameter>:	(i) GPoint *pptPoint			: 点座標
*					(i) GRect *pgrRect				: 矩形エリア
*
*	<return>:		FALSE	:内側でない
*					TRUE	:内側である（pgrRect上も含む）
*
*	<description>:	pptPointにて定義された点座標がpgrRectにて定義された矩形
*					エリア内かどうかを調べる。
*	<in/out>:		in:
*						pptPoint:位置を確認する点座標
*						 NULLの場合:異常処理
*
*						pgrRect:点座標の存在確認を行う矩形エリア
*						 NULLの場合:異常処理
*	
*					out:
*						戻り値:
*						 FALSE:
*						  (1)点座標が矩形エリア内に存在しない場合
*							pgrRect->nXmax >= pptPoint->nX >= pgrRect->nXmin
*							pgrRect->nYmax >= pptPoint->nY >= pgrRect->nYmin
*							上記条件にpptPointがない場合
*						  (2)異常処理実施時
*						 TRUE:
*						  点座標が矩形エリア内に存在する場合
*							pgrRect->nXmax >= pptPoint->nX >= pgrRect->nXmin
*							pgrRect->nYmax >= pptPoint->nY >= pgrRect->nYmin
*
*	<exception>:	pptPointがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GRPointInRect( GPoint *pptPoint, GRect *pgrRect )
{
#ifdef CHECK_PARAMETER
	if (pptPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return(short)( pptPoint->nX >= pgrRect->nXmin && pptPoint->nX <= pgrRect->nXmax
		&& pptPoint->nY >= pgrRect->nYmin && pptPoint->nY <= pgrRect->nYmax);
}
