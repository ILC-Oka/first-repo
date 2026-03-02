#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	画面強制描画
*
*	<parameter>:	(i) HGDRAW　hDraw			: 描画ハンドル
*					(i)	short nX				: 描画始点X座標
*					(i) short nY				: 描画始点Y座標
*					(i) short nWidth			: 描画の幅
*					(i) short nHeight			: 描画の高さ
*		
*	<return>:	なし

*
*	<description>:	現在の座標系で画面の(nX,nY)を始点としてnWidth×nHeightの
*					サイズ分画面を強制描画する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDFlushScreen(  HGDRAW hDraw, short nX, short nY, short nWidth, short nHeight )
{
	GDraw *pgdDraw;
	GVram *pgvVram;
	GRect grPhysical;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	pgvVram = pgdDraw->hDrawVram;

	GRSetRect( &grPhysical, nX, nY, (short)(nX + nWidth - 1), (short)(nY + nHeight - 1) );

	GRMapToScreenRect( hDraw, &grPhysical );

	if(GRInceptRect(&grPhysical,&pgdDraw->grLocalRect,&grPhysical)){
		if(pgvVram->tFunctionTable.fpGPIFlushScreen != NULL) {
			pgvVram->tFunctionTable.fpGPIFlushScreen(
					hDraw,
					grPhysical.nXmin,
					grPhysical.nYmin,
					(short)(grPhysical.nXmax - grPhysical.nXmin + 1),
					(short)(grPhysical.nYmax - grPhysical.nYmin + 1));
		}
	}
}

