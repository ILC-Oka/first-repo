#include <stdlib.h>
#include <string.h>
#include <genifa.h>
#include <gprivate.h>
/*
*
*   <histroy>:  1.50    	新規作成
*
*	<summary>:	色環境を設定する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) unsigned char ucColorMode	: ダイレクトカラー／インデックスカラー
*
*	<return>:	なし
*
*	<description>:	現在の色環境を設定する。
*					ダイレクトカラーの場合にはucColorModeに
*					GCOLOR_DIRECT_COLOR_MODEを設定する。インデックスカラーの場合には
*					GCOLOR_INDEX_COLOR_MODEを設定する。
*/
void	GDSetColorMode( HGDRAW hDraw, unsigned char ucColorMode)
{
	GDraw *pgdDraw;

	if( hDraw == NULL ){
#ifdef CHECK_DRAW_HANDLE
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return;
	}

	pgdDraw = (GDraw*)hDraw;

	pgdDraw->ucColorMode = ucColorMode;

}

/*
*   <histroy>:  1.50    	新規作成
*
*	<summary>:	色環境を取得する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*
*	<return>:	現在の色環境
*				GCOLOR_DIRECT_COLOR_MODE:ダイレクトカラー
*				GCOLOR_INDEX_COLOR_MODE:インデックスカラー
*
*	<descrioption>:	現在の色環境を取得する。
*/
unsigned char GDGetColorMode( HGDRAW hDraw )
{
	unsigned char ucColorMode=1;/*初期値を設定*/
	GDraw *pgdDraw;
	pgdDraw = (GDraw*)hDraw;

	ucColorMode=pgdDraw->ucColorMode;

	return ucColorMode;

}
