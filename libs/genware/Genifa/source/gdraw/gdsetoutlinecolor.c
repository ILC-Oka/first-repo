#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	縁取り色設定
*
*	<parameter>:	(i/o) HGDRAW hDraw		:描画ハンドル
*					(i) GColor gcOutlineColor	:設定する縁取り色
*
*	<return>:	なし
* 
*	<description>:	文字描画に使用する縁取り色を設定する
*					gcOutlineColor
*						色コード･･･縁取り線の色を指定する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						gcOutlineColor:縁取り線の色
*
*					out:
*						pgdDraw->gcOutlineColor:gcOutlineColorの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetOutlineColor( HGDRAW hDraw, GColor gcOutlineColor )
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

	//カラーマスクがあればカラーマスクで変換して登録
	if( ( pgdDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE ) &&  ( pgdDraw->ucUseColorMask == 1 ) ){
		pgdDraw->gcOutlineColor = 	GDGetPlatformColor( hDraw, gcOutlineColor );
	}else{
		pgdDraw->gcOutlineColor = gcOutlineColor;
	}
}
