#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	縁取り色設定
*
*	<parameter>:	(i/o) HGDRAW hDraw		:描画ハンドル
*					(i) GColor gcOptionColor	:設定するスタイル色
*
*	<return>:	なし
* 
*	<description>:	文字描画に使用するスタイル色を設定する
*					gcOutlineColor
*						色コード･･･スタイルの色を指定する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						gcOutlineColor:スタイルの色
*
*					out:
*						pgdDraw->gcOptionColor:gcOptionColorの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetOptionColor( HGDRAW hDraw, GColor gcOptionColor )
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
		pgdDraw->gcOptionColor = 	GDGetPlatformColor( hDraw, gcOptionColor );
	}else{
		pgdDraw->gcOptionColor = gcOptionColor;
	}
}
