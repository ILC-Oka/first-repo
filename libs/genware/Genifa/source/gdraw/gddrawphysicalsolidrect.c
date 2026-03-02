#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	指定された物理座標に単色塗りつぶし矩形を描画する。
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) short nXmin					: 左上 X座標
*					(i) short nYmin					: 左上 Y座標
*					(i) short nXmax					: 右下 X座標
*					(i) short nYmax					: 右下 Y座標
*					(i) GColor gcColor				: 塗りつぶし色
*					(i) short nMode					: 描画モード
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDDrawPhysicalSolidRect( HGDRAW hDraw, short nXmin, short nYmin, short nXmax, short nYmax, GColor gcColor, short nDrawingMode )
{
	GDraw *pgdDraw;
	/* short nX; */
	short nY;
	short retValue;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	if( gcColor == NO_DRAW_COLOR ){
		return;
	}

	/* プラットフォーム依存部(GPI)をコールする	*/
	GDMFillRect( hDraw, pgdDraw->hDrawVram, 
								nXmin, nYmin, (short)(nXmax - nXmin + 1), (short)(nYmax - nYmin + 1), gcColor, nDrawingMode, retValue );

	/* GPIがサポートしていない場合はGENIFA側で描画する */
	if (retValue == GPI_E_NO_SUPPORT){
		for( nY = nYmin; nY <= nYmax; nY++ ){
			GDMPlotPixels( hDraw, pgdDraw->hDrawVram, 
									nXmin, nY, gcColor, nDrawingMode, (short)(nXmax - nXmin+1));
		}
	}
}
