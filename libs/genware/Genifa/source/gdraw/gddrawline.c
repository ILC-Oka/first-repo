#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	指定座標に線分を描画する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GLine *pgrLine				: 直線構造体
*
*	<return>:	0	:クリップ範囲外なので描画しなかった
*				1	:描画した
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FASLE
*					pgdLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FASLE
*/
/*short agscline(line *l)*/
short	GDDrawLine( HGDRAW hDraw, GLine *pgdLine )
{
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgdLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

/*	if(cw->virtmode)	 convert virt to local coordinates */ 
    if( pgdDraw->nDrawCondition & DRAW_CONDITION_VIRTUAL_MODE ) {
/*		vir2phy_rect((rect *)l);*/
/*要注意 GLineからGRectにキャストしています*/
		GRVirtualToPhysicalRect( hDraw, (GRect *)pgdLine );
	}else{
/*		if(cw->localorigin.X || cw->localorigin.Y)*/
		if(pgdDraw->gptLocalOrigin.nX || pgdDraw->gptLocalOrigin.nY) {
/*			offset_rect((rect *)l,-cw->localorigin.X,-cw->localorigin.Y);*/
/*要注意 GLineからGRectにキャストしています*/
			GROffsetRect( (GRect *)pgdLine,
							(short)(-pgdDraw->gptLocalOrigin.nX),
							(short)(-pgdDraw->gptLocalOrigin.nY));
		}
	}
/*	return(agslcline(l->X1,l->Y1,l->X2,l->Y2,cw->fcol,cw->penmode));*/
	return( GDDrawPhysicalLine( hDraw, pgdLine->nX1,
										pgdLine->nY1,
										pgdLine->nX2,
										pgdLine->nY2,
										pgdDraw->gcPenColor,
										pgdDraw->nDrawingMode ) );
}
