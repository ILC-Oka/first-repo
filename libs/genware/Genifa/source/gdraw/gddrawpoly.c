#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00         インタフェース作成日
*　			1.00        実体作成作成
*
*	<summary>:	多角形描画
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) GPoly *pgpPoly			: 多角形構造体
*
*	<return>:		なし
*
*	<description>:	pgpPolyにて定義されている多角形を描く。
*					描画属性は、図形内部の塗潰しに塗潰しパターン、前景色、背景色
*					外周線として、線の色、線の太さ、線種、他にラスタオペレーション
*					が有効となる。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgpPolyがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void 	GDDrawPoly( HGDRAW hDraw, GPoly *pgpPoly )
{
	GPoint *gpFirst,*gpP;
	/*extern point agswl_p[8];*/
	short nJoinIt;

	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgpPoly == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
/*	dmode = m[mode];*/

	/* 座標変換 */
	/* first, convert poly to global cordinates if necessary */

/*	if(cw->virtmode)*/
    if( pgdDraw->nDrawCondition & DRAW_CONDITION_VIRTUAL_MODE ) {
/*	    set_rect(&r,0,0,cw->video->xpix,cw->video->ypix);
	    map_poly (ph,&cw->virtrect,&r);
*/
/* 要注意 ポリゴン座標を変えてしまっています　 */
		GPVirtualToPhysicalPoly( hDraw, pgpPoly );
	}else{
/*        if(cw->localorigin.X || cw->localorigin.Y)
            offset_poly(ph, -cw->localorigin.X, -cw->localorigin.Y);
*/
		if(pgdDraw->gptLocalOrigin.nX || pgdDraw->gptLocalOrigin.nY) {
			GPOffsetPoly( pgpPoly, (short)(-pgdDraw->gptLocalOrigin.nX),
							(short)(-pgdDraw->gptLocalOrigin.nY) );
		}
	}
	/* 塗りつぶし */

	if( pgdDraw->nFillPattern != NO_DRAW ){
		switch( pgdDraw->nFillPattern ){
			case FILL_FORE_COLOR:
				GDFillPoly(hDraw,pgpPoly,pgdDraw->gcForeColor,
											pgdDraw->gcForeColor,
											pgdDraw->nFillPattern,
											pgdDraw->nDrawingMode);
				break;
			case FILL_BACK_COLOR:
				GDFillPoly(hDraw,pgpPoly,pgdDraw->gcBackColor,
											pgdDraw->gcBackColor,
											pgdDraw->nFillPattern,
											pgdDraw->nDrawingMode);
				break;
			default:
				GDFillPoly(hDraw,pgpPoly,pgdDraw->gcForeColor,
											pgdDraw->gcBackColor,
											pgdDraw->nFillPattern,
											pgdDraw->nDrawingMode);
				break;
		}
	}
	/* 外周線の描画 */
	if( pgdDraw->gcPenColor != NO_DRAW_COLOR ){
		gpP = gpFirst = pgpPoly->pgptPoints;
		for(  ; gpP < pgpPoly->pgptPoints+pgpPoly->nNumPoints - 1; gpP++)
		    GDDrawPhysicalLine(hDraw,gpP->nX,gpP->nY,
		    							(gpP+1)->nX,
		    							(gpP+1)->nY,
		    							pgdDraw->gcPenColor,
		    							pgdDraw->nDrawingMode);
		GDDrawPhysicalLine(hDraw,gpP->nX,gpP->nY,
										gpFirst->nX,
										gpFirst->nY,
										pgdDraw->gcPenColor,
										pgdDraw->nDrawingMode);
		nJoinIt = (short)(pgdDraw->nPenJoin && (pgdDraw->gptPenSize.nX>1 
										|| pgdDraw->gptPenSize.nY>1));
		if(nJoinIt)
		{
	/*	    ags_line2poly(first,&agswl_p[2]);*/
	/* 要注意　GPointの配列ペアをGLineとして使っている */
			GDLineToPoly( hDraw, (GLine *)gpFirst, 
						&pgdDraw->gpwWideLine.gptData[2] );
	/*	    ags_line_join(first->X,first->Y,lnecol,dmode);*/
			GDDrawLineJoin(hDraw, gpFirst->nX, gpFirst->nY, 
					pgdDraw->gcPenColor, pgdDraw->nDrawingMode);
		}
		pgdDraw->nDashOffset = 0;
	}
	
    if( pgdDraw->nDrawCondition & DRAW_CONDITION_VIRTUAL_MODE ) {
		GPPhysicalToVirtualPoly( hDraw, pgpPoly );
	}else{
		if(pgdDraw->gptLocalOrigin.nX || pgdDraw->gptLocalOrigin.nY) {
			GPOffsetPoly( pgpPoly, pgdDraw->gptLocalOrigin.nX,
									pgdDraw->gptLocalOrigin.nY );
		}
	}
	

}
