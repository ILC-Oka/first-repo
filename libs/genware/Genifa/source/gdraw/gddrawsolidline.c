#include <stdlib.h>
#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  1.00    		新規作成
* 				1.60  ( '05.05.16   仲野     )
*					- 図形の再描画範囲の不具合対応
*
*	<summary>:	指定座標に太さ１、パターンなしの線分を描画する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) short nX1					: 始点 X座標
*					(i) short nY1					: 始点 Y座標
*					(i) short nX2					: 終点 X座標
*					(i) short nY2					: 終点 Y座標
*					(i) GColor gcColor				: 線色
*					(i) short nMode					: 描画モード
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDDrawSolidLine( HGDRAW hDraw, short nX1, short nY1,
										short nX2, short nY2,
										GColor gcColor, short nMode )
{
	short wk;
	int x2size;
	int y2size;
	int E;
	short i,j;
	/* int cood; */
	int add_cood;
	short retValue;

	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	/* プラットフォーム依存部(GPI)をコールする	*/
	GDMPlotLine( hDraw, pgdDraw->hDrawVram,
					nX1, nY1, nX2, nY2,
					pgdDraw->gcPenColor, pgdDraw->nDrawingMode, retValue );

	/* GPIがサポートしていない場合はGENIFA側で描画 */
	if(retValue == GPI_E_NO_SUPPORT){

		/*最大値最小値セット*/
		/*  浮動小数禁止対応 >> */
		/* x2size = abs( nX1 - nX2 ) * 2; */
		x2size = GABS( nX1 - nX2 ) * 2;
		/* y2size = abs( nY1 - nY2 ) * 2; */
		y2size = GABS( nY1 - nY2 ) * 2;
		/*  浮動小数禁止対応 << */

		/* if( x2size == 0 && y2size == 0 )  return; */	/*  2005.05.16  1ドットの場合描画がされない不具合対応 */
                         
		if( y2size == 0 ){
			/*水平線*/
			if( nX1 > nX2 ){	/*入れ替え*/
				wk = nX1; nX1 = nX2; nX2 = wk;
				wk = nY1; nY1 = nY2; nY2 = wk;
			}
#if 0
			i = nX1;
			GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
							i, nY1, 
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
			i++;
			for( ; i <= nX2; i++ ){
				GDMPlotNextPixel( hDraw, pgdDraw->hDrawVram );
			}
#endif
			GDMPlotPixels( hDraw, pgdDraw->hDrawVram, 
							nX1, nY1, 
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode, (short)(nX2-nX1+1) );
		}else if( x2size == 0 ){
			/*垂直線*/
			if( nY1 > nY2 ){	/*入れ替え*/
				wk = nX1; nX1 = nX2; nX2 = wk;
				wk = nY1; nY1 = nY2; nY2 = wk;
			}
			for( i = nY1; i <= nY2; i++ ){
				GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
							nX1, i, 
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
			}
		}else if( y2size > x2size ){
			/*傾き大*/
			if( nY1 > nY2 ){	/*入れ替え*/
				wk = nX1; nX1 = nX2; nX2 = wk;
				wk = nY1; nY1 = nY2; nY2 = wk;
			}
			/* cood = nX1; */
			E = -( nY2 - nY1 );
			if( nX2 > nX1 )	add_cood = 1;
			else			add_cood = -1;

			j = nX1;
			for( i = nY1; i <= nY2; i++ ){
				GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
							j, i, 
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
				E += x2size;
				if( E >= 0 ){
					j=(short)(j + add_cood);
					E -= y2size;
				}
			}
		}else{
			/*傾き小*/
			if( nX1 > nX2 ){	/*入れ替え*/
				wk = nX1; nX1 = nX2; nX2 = wk;
				wk = nY1; nY1 = nY2; nY2 = wk;
			}
			/* cood = nY1; */
			E = -( nX2 - nX1 );
			if( nY2 > nY1 )	add_cood = 1;
			else			add_cood = -1;

			j = nY1;
			for( i = nX1; i <= nX2; i++ ){
				GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
							i, j,
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
				E += y2size;
				if( E >= 0 ){
					j=(short)(j + add_cood);
					E -= x2size;
				}
			}
		}
	}
}
