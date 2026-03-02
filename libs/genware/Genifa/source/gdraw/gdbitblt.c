#include <genifa.h>
#include <gprivate.h>


#define GBITBLT_TYPE1 0	/* 左上からコピー */
#define GBITBLT_TYPE2 1	/* 左下からコピー */
#define GBITBLT_TYPE3 2	/* 右上からコピー */

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	ビットブロック転送
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) 
*
*	<return>:	なし
*
*	<description>:	
*
*
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void 	GDBitBlt( HGDRAW hDraw, HGVRAM hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode )
{
	GDraw *pgdDraw;
	GVram *pVramSrc;
	GRect grDest;
	GRect grSrc;

	GRect r;
	GRect newSrcRect;
	GRect newDestRect;
	GRect newClip;
	GRect wkcpSrcRect;
	GRect wkcpDestRect;

	if (hDraw == NULL) {
#ifdef CHECK_DRAW_HANDLE
		GABORTERROR (1, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return;
	}
	if (hSrc == NULL) {
#ifdef CHECK_PARAMETER
		GABORTERROR (1, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
#endif
		return;
	}
	if (hDest == NULL) {
#ifdef CHECK_PARAMETER
		GABORTERROR (1, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
#endif
		return;
	}

	GRSetRect( &grSrc, nSrcX, nSrcY,
		(short)(nSrcX + nWidth -1), (short)(nSrcY + nHeight -1) );
	GRSetRect( &grDest, nDestX, nDestY,
		(short)(nDestX + nWidth -1), (short)(nDestY + nHeight -1) );

	/* 座標変換 */
	GRMapToScreenRect( hDraw, &grDest );
	GRMapToScreenRect( hDraw, &grSrc );

	pgdDraw = (GDraw*)hDraw;
	pVramSrc = (GVram*)hSrc;

	/* クリッピングチェック */
	if (!GRInceptRect( &grDest, &pgdDraw->grClipRect, &newDestRect))		/* GRT-101 */
	{
		return;
	}
	/*** 元をクリッピングする ***/
	GRDuplicateRect( &pgdDraw->grClipRect, &newClip );						/* GRT-101 */
	GROffsetRect( &newClip, (short)(grSrc.nXmin - grDest.nXmin), (short)(grSrc.nYmin - grDest.nYmin) );
	if( !GRInceptRect( &newClip, &grSrc, &newSrcRect ))
	{
		return;	
	}

	/*** 元を画面内にする ***/
	GRSetRect( &r, 0, 0, (short)(pVramSrc->nWidth - 1), (short)(pVramSrc->nHeight - 1) );
	if( !GRInceptRect( &r, &newSrcRect, &wkcpSrcRect ))
	{
		return;
	}
	GRDuplicateRect( &wkcpSrcRect, &wkcpDestRect );
	GROffsetRect( &wkcpDestRect, (short)(newDestRect.nXmin - newSrcRect.nXmin), (short)(newDestRect.nYmin - newSrcRect.nYmin) );
	GRDuplicateRect( &wkcpSrcRect, &newSrcRect );
	GRDuplicateRect( &wkcpDestRect, &newDestRect );

	if( hSrc->tFunctionTable.fpGPIMoveBlock ){
		hSrc->tFunctionTable.fpGPIMoveBlock( hDraw,
					hSrc, newSrcRect.nXmin, newSrcRect.nYmin,
							(short)(newSrcRect.nXmax - newSrcRect.nXmin + 1),
							(short)(newSrcRect.nYmax - newSrcRect.nYmin + 1),
					hDest, newDestRect.nXmin, newDestRect.nYmin, nDrawingMode );
	}
}

