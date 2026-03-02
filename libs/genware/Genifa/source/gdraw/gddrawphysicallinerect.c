#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	指定された物理座標に線矩形を描画する。
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) short nXmin					: 左上 X座標
*					(i) short nYmin					: 左上 Y座標
*					(i) short nXmax					: 右下 X座標
*					(i) short nYmax					: 右下 Y座標
*					(i) GColor gcColor				: 線色
*					(i) short nMode					: 描画モード
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDDrawPhysicalLineRect( HGDRAW hDraw, short nXmin, short nYmin, short nXmax, short nYmax, GColor gcColor, short nDrawingMode )
{
	GDraw *pgdDraw;
	GPoint gptP[2],gptPoint;
	GPoint gptWL[8];
	short nJoin;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	GDDrawPhysicalLine( hDraw, nXmin, nYmin, 
								nXmax, nYmin, 
								gcColor, nDrawingMode );

	nJoin = (short)(pgdDraw->nPenJoin && 
				(pgdDraw->gptPenSize.nX>1 || pgdDraw->gptPenSize.nY>1));
	GPTSetPoint(&gptPoint,nXmin,nYmin);
	nJoin &= GRPointInRect(&gptPoint,&pgdDraw->grClipRect);
	
	if(nJoin)
	{
		GPTDuplicatePoint(&gptWL[2],&gptP[0]);
		GPTDuplicatePoint(&gptWL[3],&gptP[1]);
	}
	GDDrawPhysicalLine( hDraw,nXmax, nYmin, nXmax, nYmax,
										gcColor,nDrawingMode);
	GDDrawPhysicalLine( hDraw,nXmax, nYmax, nXmin, nYmax,
										gcColor,nDrawingMode);
	GDDrawPhysicalLine( hDraw,nXmin, nYmax, nXmin, nYmin,
										gcColor,nDrawingMode);
	if(nJoin)
	{
		GPTDuplicatePoint(&gptP[0],&gptWL[2]);
		GPTDuplicatePoint(&gptP[1],&gptWL[3]);
		GDDrawLineJoin( hDraw, nXmin, nYmin, gcColor, nDrawingMode );
	}
	pgdDraw->nDashOffset = 0;
}
