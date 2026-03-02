#include <genifa.h>
#include <gprivate.h>

/*
*   <histroy>:  1.50    	新規作成
*
*	<summary>:	レイヤ状態設定
*
*	<parameter>:	(i) HGDRAW hDraw;	: 描画ハンドル
*					(o) GLayer *pLayer;	:レイヤ設定
*
*	<return>:	FLASE:設定失敗
*				TRUE:設定成功
*
*	<description>:	現在のレイヤ状態を設定をする。
*					本関数はレイヤ機能を使用する場合のみサポートする。
 */
short GDSetLayerParam( HGDRAW hDraw, GLayer *pLayer )
{
	GLayer			glLayer;
	GPaletteHeader *pPalette;

#ifdef CHECK_GPI_FUNCTION
	if( hDraw->hDrawVram->tFunctionTable.fpGPISetLayerParam == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( (pLayer->ulStatus & GLAYER_USE_PALETTE) ){
		pPalette = GRCLoadPalette( pLayer->usPaletteID );
		GDSetPalette( hDraw, 0, pPalette->usCnt, pPalette->pData );
	}

	/*  レイヤー情報をVRAMハンドルに保持する */
	hDraw->hDrawVram->glLayer = *pLayer;

	/*  透過色をプラットフォームの色形式に合わせる */
	glLayer = *pLayer;
	if(hDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE) {
		glLayer.gcTransparentColor = GDGetPlatformColor(hDraw, glLayer.gcTransparentColor);
	}

	if(hDraw->hDrawVram->tFunctionTable.fpGPISetLayerParam == NULL) {
		return FALSE;
	}
	return hDraw->hDrawVram->tFunctionTable.fpGPISetLayerParam( hDraw, hDraw->hDrawVram, &glLayer);
}
