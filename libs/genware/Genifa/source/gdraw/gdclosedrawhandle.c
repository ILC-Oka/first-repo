#include <stdlib.h>
#include <genifa.h>
#include <gprivate.h>

/*
 *
 *	<summary>:	描画ハンドルの解放
 *
 *	<parameter>:	(i) HGDRAW hDraw;			:解放する描画ハンドル 
 *
 *	<return>:	なし
 *
 *	<description>:	描画ハンドルを解放する。
 *
 *	<in/out>:		in:
 *						hDraw:解放する描画ハンドル
 *
 *	<exception>:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値なし
 *
 *	<histroy>	:  	1.00	関数作成
 *					2005.08.16	K. Hara		VRAMハンドルをクローズする処理が抜けていたため追加
 *
 */
void	GDCloseDrawHandle( HGDRAW hDraw )
{
	GDraw* pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	if( pgdDraw != NULL ){
		/* VRAMハンドルを解放 */
		GPIReleaseVramHandle( hDraw, pgdDraw->hSystemVram );

		/* 描画構造体のメモリを解放 */
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgdDraw );
	}

	return;
}
