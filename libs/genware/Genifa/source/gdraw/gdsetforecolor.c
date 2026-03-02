#include <genifa.h>
#include <gprivate.h>


/*
 *	<summary>	:	プラットフォーム依存カラーを取得【内部関数】
 *
 *	<parameter>	:	(i) GColor	gcColor;	色情報
 *
 *	<return>	:	プラットフォーム依存カラー
 *					
 *	<description>
 *				:	描画ハンドル内に色マスク情報が設定されている場合にはその情報
 *					を使用してプラットフォーム依存カラーを生成し、その結果を戻り値
 *					として返す
 *
 *	<histroy>	:  1.06		'05.06.02		関数作成
 *
 */
GColor	GDGetPlatformColor(HGDRAW hDraw, GColor gcColor)
{
	GColor	gcRed;				/*  赤成分 */
	GColor	gcGreen;			/*  緑成分 */
	GColor	gcBlue;				/*  青成分 */

	/*  変換条件確認 */
	if((!hDraw->ucUseColorMask) ||		/*  色マスク情報使用有無 */
	   (gcColor == NO_DRAW_COLOR)) {			/*  描画有無 */
		/*  変換せずに返す */
		return gcColor;
	}
			
	/*  赤成分抽出 */
	if(hDraw->cRedShift >= 0) {
		gcRed = (GetRValueRGB888(gcColor) << hDraw->cRedShift);
	} else {
		gcRed = (GetRValueRGB888(gcColor) >> (-hDraw->cRedShift));
	}
	/*  緑成分抽出 */
	if(hDraw->cGreenShift >= 0) {
		gcGreen = (GetGValueRGB888(gcColor) << hDraw->cGreenShift);
	} else {
		gcGreen = (GetGValueRGB888(gcColor) >> (-hDraw->cGreenShift));
	}
	/*  青成分抽出 */
	if( hDraw->cBlueShift >= 0 ){
		gcBlue = (GetBValueRGB888(gcColor) << hDraw->cBlueShift);
	} else {
		gcBlue = (GetBValueRGB888(gcColor) >> (-hDraw->cBlueShift));
	}

	return ((gcRed   & hDraw->gcRedMask  ) | 
			(gcGreen & hDraw->gcGreenMask) | 
			(gcBlue  & hDraw->gcBlueMask ));
}


/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	前景色設定
*
*	<parameter>:	(i/o) HGDRAW hDraw		:描画ハンドル
*					(i) GColor gcForeColor	:設定する前景色
*
*	<return>:	なし
*
*	<description>:	前景色を設定する。
*					gcForeColor
*						NO_DRAW_COLOR	･･･前景塗潰しなし
*						色コード		･･･指定色コードで前景塗潰し
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						gcForeColor:前景色の設定値	
*
*					out:
*						pgdDraw->gcForeColor:gcForeColorの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetForeColor( HGDRAW hDraw, GColor gcForeColor )
{
	GDraw *	pgdDraw = (GDraw *)hDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw->gcForeColorOriginal = gcForeColor;
	if(hDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE) {
		pgdDraw->gcForeColor = GDGetPlatformColor(hDraw, gcForeColor);
	} else {
		pgdDraw->gcForeColor = gcForeColor;
	}

	return;
}
