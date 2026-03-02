#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00         インタフェース作成日
*				1.00			関数作成		
*
*	<summary>:	ピクセル描画
*
*	<parameter>:	(i/o) HGDRAW hDraw			: 描画ハンドル
*					(i) short nX				: X座標
*					(i) short nY				: Y座標
*
*	<return>:	なし
*
*	<description>:	指定の(nX,xY)座標に点を描く。
*					点描画後に現在位置を指定座標に変更する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetPixel( HGDRAW hDraw, short nX, short nY )
{
	GDraw *pgdDraw;
	GVram *pgvDraw;
	GPoint gptPoint;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	/* NO_DRAW_COLOR の場合は描画しない */
	if( pgdDraw->gcPenColor == NO_DRAW_COLOR ) return;

	/* 現在座標変更 */
	GDMoveTo( hDraw, nX, nY );
	
	/* 仮想座標変換 */
	GPTSetPoint( &gptPoint, nX, nY );
	GPTMapToScreenPoint( hDraw, &gptPoint );

	pgvDraw = (GVram*)pgdDraw->hDrawVram;

	/* VRAM範囲チェック */
    if( gptPoint.nX < 0 || gptPoint.nY < 0 || 
		gptPoint.nX > pgvDraw->nWidth || gptPoint.nY > pgvDraw->nHeight )
		return;

	/* クリッピングチェック */
	if( GRPointInRect( &gptPoint, &pgdDraw->grClipRect ) == FALSE )
		return;

	/* 点描画 */
	GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
							gptPoint.nX, gptPoint.nY, 
							pgdDraw->gcPenColor, pgdDraw->nDrawingMode );
/* 2005.02.23 GPIをコールするように修正<< */
}
