#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	エフェクト付きビットブロック転送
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
void GDBitBltTransform(
					HGDRAW hDraw,
					GBitBltSrc gbSrcParam,
					HGDRAW hDrawDest,
					GBitBltDest gbDestParam
					)
{
	GVram *pVramDest;

	if (hDraw == NULL) {
#ifdef CHECK_DRAW_HANDLE
		GABORTERROR (1, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return;
	}

	pVramDest = (GVram*)hDrawDest->hDrawVram;

	/* コピー先が実VRAMならGPIを呼び出す */
	/* 実VRAM以外の場合もあるため条件排除 */
/*	if( pVramDest->nType > MEMORY_SCREEN ){*/
		if(gftFunctionTable.fpGPIBitBltTransform != NULL) {
			gftFunctionTable.fpGPIBitBltTransform( hDraw, gbSrcParam, hDrawDest, gbDestParam );
		}
/*	}*/
}


/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	エフェクト付きビットブロック転送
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
void GDGetTransformRect(
					GBitBltSrc gbSrcParam,
					GBitBltDest gbDestParam,
					GRect *ptResultRect
					)
{
/* 	if( gftFunctionTable.fpGPIMoveBlock == NULL ){ */
#ifdef CHECK_GPI_FUNCTION
/* 		GABORTERROR (1, GERROR_BAD_GPI_FUNCTION ); */
/* 		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION ); */
#endif
/* 		return; */
/* 	} */

	if(gftFunctionTable.fpGPIGetTransformRect != NULL) {
		gftFunctionTable.fpGPIGetTransformRect(gbSrcParam, gbDestParam, ptResultRect );
	}
}

