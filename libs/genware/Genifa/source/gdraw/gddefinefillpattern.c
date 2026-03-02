#include <genifa.h>
#include <string.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00        インタフェース作成	
*　				1.00        実体作成作成
*
*	<summary>:	塗りつぶしのパターンの定義
*
*	<parameter>:	(i/o) HGDRAW　hDraw;		: 描画ハンドル
*					(i)	short nFillPattern;		: 塗りつぶしのパターン指定
*					(i) char *pcPattern;		: 塗りつぶしのパターン定義	 	
*
*	<return>:	なし
*
*	<description>:	nFillPattern番号の塗潰しパターンにpcPatternを設定する。
*					範囲外のパターン番号を設定した場合には、
*					GERROR_BAD_PATTERN_NUMをエラーとして設定する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pcPatternがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					範囲外の塗潰しパターン番号を設定した場合:
*						塗潰しパターン番号異常(エラーコードGERROR_BAD_PATTERN_NUM)
*						戻り値なし
*/
void	GDDefineFillPattern( HGDRAW hDraw, short nFillPattern, char *pcPattern )
{
	char *dest;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pcPattern == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	/*
	if(nFillPattern < 0 || nFillPattern >= NUM_FILL_PATS)
	{
		GDSetError( hDraw,GERROR_BAD_PATTERN_NUM );
		return;
	}
	*/
#ifdef CHECK_PATTERN_NUM
	if (nFillPattern < 0 || nFillPattern >= NUM_FILL_PATS) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PATTERN_NUM);
		GDSetError (hDraw, GERROR_BAD_PATTERN_NUM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	dest = &pgdDraw->cFillPatterns[nFillPattern][0];
	memcpy(dest,pcPattern,FILL_PAT_SIZE);
}
