#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成	
*				1.00    	インタフェース修正	
*
*	<summary>:	パレットデータ設定。
*
*	<parameter>:	(i/o) HGDRAW　hDraw			: 描画ハンドル
*					(i)	short nStart			: 設定開始色番号
*					(i) short nCount			: 設定する色数
*					(i) GColor *pgcColorArray	: 設定色データの格納先
*
*	<return>:	なし
*
*	<description>:	nStartからnCountのパレットデータをpgcColorArrayに
*					置き換えて設定する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgcColorArrayがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDSetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgcColorArray == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( hDraw->hDrawVram->tFunctionTable.fpGPISetPalette == NULL ){
#ifdef CHECK_GPI_FUNCTION
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
#endif
		return;
	}

	/* ------------------------------- */
	/*  カラーマスク情報使用有りの場合 */
	if(hDraw->ucUseColorMask) {
		int			i;
		GColor *	pgcPalette;
		/*  色を変換する */
		pgcPalette = (GColor*)GMMemoryAlloc(GMEM_SPACE_GDRAW, 0, sizeof(GColor) * nCount);
		if(pgcPalette != NULL) {
			for(i = 0; i < nCount; i++) {
				pgcPalette[i] = GDGetPlatformColor(hDraw, pgcColorArray[i]);
			}
			hDraw->hDrawVram->tFunctionTable.fpGPISetPalette( hDraw, nStart, nCount, pgcPalette);
			GMMemoryFree(GMEM_SPACE_GDRAW, 0, pgcPalette);
		}
	/* ------------------------------- */
	/*  カラーマスク情報使用無しの場合 */
	} else {
		hDraw->hDrawVram->tFunctionTable.fpGPISetPalette( hDraw, nStart, nCount, pgcColorArray ); 
	}
}
