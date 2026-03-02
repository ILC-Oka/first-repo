#include <genifa.h>
#include <gprivate.h>


/*
 *	<summary>	:	矩形立体枠描画
 *
 *	<parameter>	:	(i) HGDRAW hDraw;			:	描画ハンドル
 *					(i) GRect *pBounds;			:	矩形エリア
 *					(i) GRect *pInside;			:	内接の矩形
 *					(i) GBorder *pBorder;		:	立体枠
 *					(i) short nStatus;			:	状態(TRUE=ON状態 FALSE=OFF状態)
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	pBoundsの矩形領域に内接する矩形大きさでpBorderの
 *					立体枠を矩形で描画する。このとき、nStatus
 *					がFALSEの場合は左上、右下の枠の塗潰しは設定色の
 *					色で塗潰すが、TRUEの場合は、左上と右下の枠の塗潰し
 *					は色を入れ替える。
 *
 *	<exception>	:	hDrawがNULLの場合:(不要)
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
 *
 *	<histroy>	:	1.00    		新規作成
 *					2006.05.10	K. Hara		立体枠の描画を高速化するために多角形
 *											を使用せず、直線のみで描画するように
 *											修正
 *					2007.02.22	K. Hara		直線の太さを設定していなかったため、
 *											別箇所で設定された太さで描画されて
 *											いた。必ず太さ1で描画するように修正
 *
 */
void	GDDrawRectBorder( HGDRAW hDraw, GRect *pBounds, GRect *pInside, GBorder *pBorder, short nStatus )
{
	short nRevise;			/* 補正用変数 */
	GRect grInside;
	int		i;				/* ループカウンタ	*/
	int		nLineStart = 0;	/* 立体枠線描画開始位置 */
	int		nLineEnd = 0;	/* 立体枠線描画終了位置 */
	int		nBorderSize = 0;/* 立体枠幅 */
	short	nWidth = 0;		/* コントロール幅計算用 */
	short	nHeight = 0;	/* コントロール高さ計算用 */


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

	/* 何もない場合外周矩形を内部矩形にコピーする */
	if( pBorder->fBorder == FALSE ){
		if( pInside != NULL )
			*pInside = grInside;
		return;
	}

	/* コントロールの幅、高さの短い方の半分よりも立体枠幅が大きい場合は
	立体枠幅を幅、高さの短い方の1/2に補正する*/
	nBorderSize = pBorder->nSize;
	nWidth = pBounds->nXmax - pBounds->nXmin + 1;
	nHeight = pBounds->nYmax - pBounds->nYmin + 1;

	if( (nWidth >= nHeight)&&( nHeight/2 < nBorderSize ) ){
		nBorderSize = nHeight / 2;
	}else if((nWidth < nHeight)&&( nWidth/2 < nBorderSize )){
		nBorderSize = nWidth / 2;
	}

	if( pBorder->gcLineColor == NO_DRAW_COLOR ){
		/* 縁取り線がない場合 */
		nRevise = 1;
		nLineStart = 0;					/* 描画開始位置を1行目からにする */
		nLineEnd = nBorderSize;			/* 描画終了位置を枠線幅までにする */

		if( nBorderSize > 0 ) {
#if		(_USE_LINE_REPEAT_ == 0)
			GRResizeRect( &grInside, (short)-(nBorderSize-1), (short)-(nBorderSize-1) );
#else /*(_USE_LINE_REPEAT_ == 0)*/
			/* ラインリピートなので、立体枠の縦方向を1/2サイズに補正する	*/
			GRResizeRect( &grInside, (short)-(nBorderSize-1), (short)-((nBorderSize / 2)-1) );
#endif/*(_USE_LINE_REPEAT_ == 0)*/
		}
	}else{
		/* 縁取り線がある場合 */
		nRevise = 0;
		nLineStart = 1;					/* 描画開始位置を2行目からにする */
		nLineEnd = nBorderSize - 1;		/* 描画終了位置を枠線幅-1までにする */

		if( nBorderSize > 0 ) {
#if		(_USE_LINE_REPEAT_ == 0)
			GRResizeRect( &grInside, (short)-(nBorderSize-1), (short)-(nBorderSize-1) );
#else /*(_USE_LINE_REPEAT_ == 0)*/
			/* ラインリピートなので、立体枠の縦方向を1/2サイズに補正する	*/
			GRResizeRect( &grInside, (short)-(nBorderSize-1), (short)-((nBorderSize / 2)-1) );
#endif/*(_USE_LINE_REPEAT_ == 0)*/
		}
	}

	if( hDraw == NULL ){
	}
	else if( nBorderSize > 0 ){
		/*				*/
		if(hDraw->gptLocalOrigin.nX || hDraw->gptLocalOrigin.nY) {
			GROffsetRect( pBounds, (short)(-hDraw->gptLocalOrigin.nX), (short)(-hDraw->gptLocalOrigin.nY) );
			GROffsetRect( &grInside, (short)(-hDraw->gptLocalOrigin.nX), (short)(-hDraw->gptLocalOrigin.nY) );
		}

		/*
		ペンサイズを１、線パターンを0(実線)に設定
		*/
		GDSetPenSize( hDraw, 1, 1 );
		GDSetPenDash( hDraw, 0 );

		/*
		立体枠は内側に太くしていく
		*/

		/* Line Color */
		if( nStatus == FALSE ){			/* OFF時は左上色を設定 */
			GDSetPenColor( hDraw, pBorder->gcULColor );
		} else {						/* ON時は右下色を設定 */
			GDSetPenColor( hDraw, pBorder->gcLRColor );
		}
		/* Upper line	*/
		for(i = nLineStart; i < nLineEnd; i++) {
			GDDrawPhysicalLine( hDraw, pBounds->nXmin, (short)(pBounds->nYmin + i), pBounds->nXmax, (short)(pBounds->nYmin + i), 0L, 0);
		}
		/* Left line	*/
		for(i = nLineStart; i < nLineEnd; i++) {
			GDDrawPhysicalLine( hDraw, (short)(pBounds->nXmin + i), pBounds->nYmin, (short)(pBounds->nXmin + i), pBounds->nYmax, 0L, 0);
		}

		/*
		立体に見せる為にBottom lineとRight lineは内側にいくに従って始点を
		1ドットづつ短くしていく.
		*/

		/* Line Color */
		if( nStatus == FALSE ){			/* OFF時は右下色を設定 */
			GDSetPenColor( hDraw, pBorder->gcLRColor );
		} else {						/* ON時は左上色を設定 */
			GDSetPenColor( hDraw, pBorder->gcULColor );
		}
		/* Bottom line	*/
		for(i = nLineStart; i < nLineEnd; i++) {
			GDDrawPhysicalLine( hDraw, (short)(pBounds->nXmin + i), (short)(pBounds->nYmax - i), pBounds->nXmax, (short)(pBounds->nYmax - i), 0L, 0);
		}
		/* Right line	*/
		for(i = nLineStart; i < nLineEnd; i++) {
			GDDrawPhysicalLine( hDraw, (short)(pBounds->nXmax - i), (short)(pBounds->nYmin + i), (short)(pBounds->nXmax - i), pBounds->nYmax, 0L, 0);
		}

		/* 「枠線あり」の場合は立体枠線を描画する */
		if( pBorder->gcLineColor != NO_DRAW_COLOR ){
			GDSetPenColor( hDraw, pBorder->gcLineColor );
			/* Upper line	*/
			GDDrawPhysicalLine( hDraw, pBounds->nXmin, pBounds->nYmin, pBounds->nXmax, pBounds->nYmin, 0L, 0);
			GDDrawPhysicalLine( hDraw, grInside.nXmin, grInside.nYmin, grInside.nXmax, grInside.nYmin, 0L, 0);
			/* Left line	*/
			GDDrawPhysicalLine( hDraw, pBounds->nXmin, pBounds->nYmin, pBounds->nXmin, pBounds->nYmax, 0L, 0);
			GDDrawPhysicalLine( hDraw, grInside.nXmin, grInside.nYmin, grInside.nXmin, grInside.nYmax, 0L, 0);
			/* Bottom line	*/
			GDDrawPhysicalLine( hDraw, pBounds->nXmin, pBounds->nYmax, pBounds->nXmax, pBounds->nYmax, 0L, 0);
			GDDrawPhysicalLine( hDraw, grInside.nXmin, grInside.nYmax, grInside.nXmax, grInside.nYmax, 0L, 0);
			/* Right line	*/
			GDDrawPhysicalLine( hDraw, pBounds->nXmax, pBounds->nYmin, pBounds->nXmax, pBounds->nYmax, 0L, 0);
			GDDrawPhysicalLine( hDraw, grInside.nXmax, grInside.nYmin, grInside.nXmax, grInside.nYmax, 0L, 0);

			/* 斜め線描画 */
			GDDrawPhysicalLine( hDraw, pBounds->nXmin, pBounds->nYmin, grInside.nXmin, grInside.nYmin, 0L, 0);
			GDDrawPhysicalLine( hDraw, pBounds->nXmax, pBounds->nYmin, grInside.nXmax, grInside.nYmin, 0L, 0);
			GDDrawPhysicalLine( hDraw, pBounds->nXmin, pBounds->nYmax, grInside.nXmin, grInside.nYmax, 0L, 0);
			GDDrawPhysicalLine( hDraw, pBounds->nXmax, pBounds->nYmax, grInside.nXmax, grInside.nYmax, 0L, 0);
		}

		/*				*/
		if(hDraw->gptLocalOrigin.nX || hDraw->gptLocalOrigin.nY) {
			GROffsetRect( pBounds, (short)(hDraw->gptLocalOrigin.nX), (short)(hDraw->gptLocalOrigin.nY) );
			GROffsetRect( &grInside, (short)(hDraw->gptLocalOrigin.nX), (short)(hDraw->gptLocalOrigin.nY) );
		}
	}
	if( pBorder->gcLineColor != NO_DRAW_COLOR || pBorder->nSize > 0 ){	 
		GRResizeRect( &grInside, -1, -1 );
	}

	if( pInside != NULL )
		*pInside = grInside;
}
