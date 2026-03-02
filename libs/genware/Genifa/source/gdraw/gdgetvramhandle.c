#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;


/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	システムVRAM取得
*
*	<parameter>:	(i) HGDRAW hDraw;		:描画ハンドル
*					(i) short nType;		:VRAMタイプ
*
*	<return>:	HGVRAM :システムVRAMハンドル
*
*	<description>:	システムVRAMを取得する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:NULL
*/
HGVRAM	GDGetVramHandle ( HGDRAW hDraw, short nType )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GPIGetVramHandle( hDraw, nType );
}

