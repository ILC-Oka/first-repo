#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;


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
void	GDReleaseVramHandle ( HGDRAW hDraw, HGVRAM hVram )
{
	GPIReleaseVramHandle( hDraw, hVram );
}

