#include <genifa.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	立体枠の設定を元に矩形領域を算出
*
*	<parameter>:	(i) GRect *pBounds;			:	外周矩形エリア	
*					(o) GRect *pInside;			:	立体枠内部の矩形エリア
*					(o) GRect *pBorderRect;		:	立体枠の矩形エリア
*					(i) GBorder *pBorder;		:	立体枠
*
*	<return>:	なし
*
*	<description>:	pBorderの設定をもとに、pBounds内に立体枠を描画した場合の
*					矩形位置を算出する。
*					立体枠内部の矩形エリアをpInsideに格納する。
*					立体枠の外周矩形をpBorderRectに格納する。
*
*	<exception>:	pBoundsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pInsideがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pBorderRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pBorderがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDCalcBorderRect( GRect *pBounds, GRect *pInside, GRect *pBorderRect, GBorder *pBorder )
{
	GRect grInside;

#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pInside == NULL) {
		int nCondition=1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBorderRect == NULL) {
		int nCondition=1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBorder == NULL) {
		int nCondition=1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pBounds == NULL ) return;

	grInside = *pBounds;

	/* 何もない場合外周矩形を内部矩形にコピーする */
	if( pBorderRect != NULL )
		*pBorderRect = *pBounds;

	if( pBorder->fBorder == FALSE ){
		if( pInside != NULL )
			*pInside = grInside;
		return;
	}

	GRResizeRect( &grInside, (short)-pBorder->nSize, (short)-pBorder->nSize );
	if( pBorder->gcLineColor != NO_DRAW_COLOR ){
		GRResizeRect( &grInside, -1, -1 );
		if( pInside != NULL )
			*pInside = grInside;
	}
}
