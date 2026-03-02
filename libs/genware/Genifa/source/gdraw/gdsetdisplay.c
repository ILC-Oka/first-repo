#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	グラフィックモード設定
*
*	<parameter>:	(i/o) short hDraw		:描画ハンドル
*					(i) short nType			:設定するグラフィックモード
*
*	<return>:	FALSE:	設定失敗
*				TRUE:	設定成功
*
*	<description>:	グラフィックモードを設定する。
*					モードに関しては、プラットフォームに依存するため、
*					GENIFAとしては定義しない。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FALSE
*/
short	GDSetDisplay( HGDRAW hDraw, short nType )
{
	GDraw *pgdDraw;
	HGVRAM hVram;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* GPIに表示スクリーン切り替えを要求 */
	hVram = GPIGetVramHandle( hDraw, nType );
	if( hVram == NULL ) {
		return FALSE;
	}

	/* 表示スクリーンのハンドルを描画ハンドルに設定 */
	pgdDraw = (GDraw*)hDraw;
	pgdDraw->hSystemVram = hVram;

	return TRUE;
}
