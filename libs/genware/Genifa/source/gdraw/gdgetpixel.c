#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	指定座標の色コード取得
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) short nX				: X座標
*					(i) short nY				: Y座標
*
*	<return>:	色コード
*
*	<description>:	(nX,xY)の色コードを取得する。
*					色コードは現在の色環境に依存する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:-1
*/
GColor	GDGetPixel( HGDRAW hDraw, short nX, short nY )
{
	GDraw *pgdDraw;
	GVram *pgvDraw;
	GPoint gptPoint;
	GColor retColor;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	/* 仮想座標変換 */
	GPTSetPoint( &gptPoint, nX, nY );
	GPTMapToScreenPoint( hDraw, &gptPoint );

	pgvDraw = (GVram*)pgdDraw->hDrawVram;

	/* VRAM範囲チェック */
    if( gptPoint.nX < 0 || gptPoint.nY < 0 || 
		gptPoint.nX > pgvDraw->nWidth || gptPoint.nY > pgvDraw->nHeight )
		return -1;

	/* クリッピングチェック */
	if( GRPointInRect( &gptPoint, &pgdDraw->grClipRect ) == FALSE )
		return -1;

	/* 点の色取得 */
	GDMGetPixel( hDraw, pgdDraw->hDrawVram, gptPoint.nX, gptPoint.nY ,retColor );
	return retColor;
}

