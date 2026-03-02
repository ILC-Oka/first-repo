#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	システムVRAM取得
*
*	<parameter>:	(i) HGDRAW hDraw		:描画ハンドル
*
*	<return>:	HGVRAM :システムVRAMハンドル
*
*	<description>:	システムVRAMを取得する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:NULL
*/
HGVRAM	GDGetVram ( HGDRAW hDraw )
{
	GDraw *pgdDraw;

	if (hDraw == NULL) {
#ifdef CHECK_DRAW_HANDLE
		GABORTERROR (1, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return((HGVRAM)NULL);
	}
	pgdDraw = (GDraw*)hDraw;
	return pgdDraw->hSystemVram;
}

