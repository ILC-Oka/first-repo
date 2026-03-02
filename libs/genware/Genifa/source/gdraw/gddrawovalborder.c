#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	(楕)円立体枠描画
*
*	<parameter>:	(i) HGDRAW hDraw			:	描画ハンドル
*					(i) GRect *pBounds			:	矩形エリア	
*					(i) GRect *pInside			:	内接の矩形
*					(i) GBorder *pBorder		:	立体枠
*					(i) short nStatus			:	状態
*														FALSE:	凸状態
*														TRUE:	凹状態
*
*	<return>:	なし
*
*	<description>:	pBoundsの矩形領域に内接する矩形大きさでpBorderの
*					立体枠を(楕)円の形で描画する。このとき、nStatus
*					がFALSEの場合は左上、右下の枠の塗潰しは設定色の
*					色で塗潰すが、TRUEの場合は、左上と右下の枠の塗潰し
*					は色を入れ替える。
*
*	<exception>:	hDrawがNULLの場合:(不要)
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pBoundsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pInsideがNULLの場合:(不要)
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pBorderがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDDrawOvalBorder( HGDRAW hDraw, GRect *pBounds, GRect *pInside, GBorder *pBorder, short nStatus )
{
	short nRevise;
	GRect grInside;
	GRect grArc;

/* #ifdef CHECK_DRAW_HANDLE */
/* 	if (hDraw == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE); */
/* 		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE); */
/* 		return; */
/* 	} */
/* #endif */
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pInside == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetError (hDraw, GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */
#ifdef CHECK_PARAMETER
	if (pBorder == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pBounds == NULL ) return;

	grInside = *pBounds;
	grArc = *pBounds;

	/* 何もない場合外周矩形を内部矩形にコピーする */
	if( pBorder->fBorder == FALSE ){
		if( pInside != NULL )
			*pInside = grInside;
		return;
	}

	if( pBorder->gcLineColor == NO_DRAW_COLOR ){
		/* 縁取り線がない場合 */
		nRevise = 0;
		if( pBorder->nSize > 0 ){
			GRResizeRect( &grInside, (short)-(pBorder->nSize-1), (short)-(pBorder->nSize-1) );
			GRResizeRect( &grArc, (short)-((pBorder->nSize-1)>>1), (short)-((pBorder->nSize-1)>>1) );
		}
	}else{
		/* 縁取り線がある場合 */		
		nRevise = 2;
		if( pBorder->nSize > 0 ){
			GRResizeRect( &grInside, (short)-(pBorder->nSize-1), (short)-(pBorder->nSize-1) );
			GRResizeRect( &grArc, (short)-((pBorder->nSize-1)>>1), (short)-((pBorder->nSize-1)>>1) );
		}
	}

	if( hDraw != NULL && pBorder->nSize > 0  ){
		GDSetPenDash( hDraw, 0 );
		GDSetPenColor( hDraw, pBorder->gcLineColor );
		GDSetPenSize( hDraw, pBorder->nSize, pBorder->nSize);
		GDSetFillPattern( hDraw, NO_DRAW );
		GDDrawOval( hDraw, &grArc );

		GDSetPenSize( hDraw, (short)(pBorder->nSize-nRevise), (short)(pBorder->nSize-nRevise) );
		if( nStatus == FALSE )
			GDSetPenColor( hDraw, pBorder->gcULColor );
		else
			GDSetPenColor( hDraw, pBorder->gcLRColor );
		GDDrawArc( hDraw, &grArc, 450, 2250 );

		if( nStatus == FALSE )
			GDSetPenColor( hDraw, pBorder->gcLRColor );
		else
			GDSetPenColor( hDraw, pBorder->gcULColor );
		GDDrawArc( hDraw, &grArc, 2250, 450 );

	}
/* 	else if( hDraw != NULL && pBorder->nSize == 0 ){ */
/* 		GDSetPenColor( hDraw, pBorder->gcLineColor ); */
/* 		GDSetPenSize( hDraw, 1, 1 ); */
/* 		GDSetPenDash( hDraw, 0 ); */
/* 		GDSetFillPattern( hDraw, NO_DRAW ); */
/* 		GDDrawOval( hDraw, &grInside ); */
/* 	} */

	if( pBorder->gcLineColor != NO_DRAW_COLOR || pBorder->nSize > 0 ){
		GRResizeRect( &grInside, -1, -1 );
	}

	if( pInside != NULL )
		*pInside = grInside;
}
