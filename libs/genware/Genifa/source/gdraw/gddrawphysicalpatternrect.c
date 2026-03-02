#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	指定された物理座標にパターン塗りつぶし矩形を描画する。
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) short nXmin					: 左上 X座標
*					(i) short nYmin					: 左上 Y座標
*					(i) short nXmax					: 右下 X座標
*					(i) short nYmax					: 右下 Y座標
*					(i) GColor gcForeColor			: 前景色
*					(i) GColor gcBackColor			: 背景色
*					(i) short nMode					: 描画モード
*					(i) char* pcPattern;			: 塗りつぶしパターン
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pcPatternがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDDrawPhysicalPatternRect( HGDRAW hDraw, short nXmin, short nYmin, short nXmax, short nYmax, GColor gcForeColor, GColor gcBackColor, short nDrawingMode, char *pcPattern )
{
	GDraw *pgdDraw;
	short nX;
	short nY;
	unsigned char ucPattern;
	/* short nOffset; */
	/* char cStartMask; */
	/* char cMask; */

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pcPattern == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	for( nY = nYmin; nY <= nYmax; nY++ ){
		ucPattern = (unsigned char)pcPattern[nY&7];
		switch( ucPattern ){
			case 0x0:
/* 2005.02.23 GPIをコールするように修正>> */
/* 				pgdftDraw->GDPlotPixels( hDraw, pgdDraw->hDrawVram,  */
/* 								nXmin, nY, gcBackColor, nDrawingMode, (short)(nXmax - nXmin + 1) ); */
				GDMPlotPixels( hDraw, pgdDraw->hDrawVram, 
								nXmin, nY, gcBackColor, nDrawingMode, (short)(nXmax - nXmin + 1) );
/* 2005.02.23 GPIをコールするように修正<< */
				break;
			case 0xFF:
/* 2005.02.23 GPIをコールするように修正>> */
/* 				pgdftDraw->GDPlotPixels( hDraw, pgdDraw->hDrawVram,  */
/* 								nXmin, nY, gcForeColor, nDrawingMode, (short)(nXmax - nXmin + 1) ); */
				GDMPlotPixels( hDraw, pgdDraw->hDrawVram, 
								nXmin, nY, gcForeColor, nDrawingMode, (short)(nXmax - nXmin + 1) );
/* 2005.02.23 GPIをコールするように修正<< */
				break;
			default:
				for( nX = nXmin; nX <= nXmax; nX++ ){
					if( (ucPattern >> (7-(nX&7))) & 0x1 ){
/* 2005.02.23 GPIをコールするように修正>> */
/* 						pgdftDraw->GDPlotPixel( hDraw, pgdDraw->hDrawVram,  */
/* 										nX, nY, gcForeColor, nDrawingMode ); */
						GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
										nX, nY, gcForeColor, nDrawingMode );
/* 2005.02.23 GPIをコールするように修正<< */
					}else{
/* 2005.02.23 GPIをコールするように修正>> */
/* 						pgdftDraw->GDPlotPixel( hDraw, pgdDraw->hDrawVram,  */
/* 										nX, nY, gcBackColor, nDrawingMode ); */
						GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
										nX, nY, gcBackColor, nDrawingMode );
/* 2005.02.23 GPIをコールするように修正<< */
					}
				}
				break;
		}
	}
}
