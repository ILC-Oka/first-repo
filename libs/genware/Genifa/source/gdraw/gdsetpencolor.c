#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	線/文字色設定
*
*	<parameter>:	(i/o) HGDRAW hDraw		:描画ハンドル
*					(i) GColor gcPenColor	:設定する線/文字色
*
*	<return>:	なし
* 
*	<description>:	線や文字で使用する色を設定する。
*					gcPenColor
*						NO_DRAW_COLOR･･･描画しない
*						色コード･･･指定の色コードで線/文字を描画する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						gcPenColor:線/文字色の設定値	
*
*					out:
*						pgdDraw->gcPenColor:gcPenColorの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetPenColor( HGDRAW hDraw, GColor gcPenColor )
{
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	pgdDraw->gcPenColor = gcPenColor;

	pgdDraw->gcPenColorOriginal = gcPenColor;
	if( ( pgdDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE ) &&  ( pgdDraw->ucUseColorMask == 1 ) ){
		GColor gcRed;
		GColor gcGreen;
		GColor gcBlue;
			
		if( gcPenColor == NO_DRAW_COLOR ){
			return;
		}

		if( pgdDraw->cRedShift >= 0 ){
			gcRed = ( GetRValueRGB888( gcPenColor ) << pgdDraw->cRedShift );
		}else{
			gcRed = ( GetRValueRGB888( gcPenColor ) >> (-pgdDraw->cRedShift));
		}

		if( pgdDraw->cGreenShift >= 0 ){
			gcGreen = ( GetGValueRGB888( gcPenColor ) << pgdDraw->cGreenShift );
		}else{
			gcGreen = ( GetGValueRGB888( gcPenColor ) >> (-pgdDraw->cGreenShift));
		}

		if( pgdDraw->cBlueShift >= 0 ){
			gcBlue = ( GetBValueRGB888( gcPenColor ) << pgdDraw->cBlueShift );
		}else{
			gcBlue = ( GetBValueRGB888( gcPenColor ) >> (-pgdDraw->cBlueShift));
		}

		pgdDraw->gcPenColor = 	( gcRed 	& pgdDraw->gcRedMask 	)| 
								( gcGreen 	& pgdDraw->gcGreenMask 	)| 
								( gcBlue 	& pgdDraw->gcBlueMask 	);

	}
}
