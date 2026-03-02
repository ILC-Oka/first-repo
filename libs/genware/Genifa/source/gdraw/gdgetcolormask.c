#include <stdlib.h>
#include <string.h>
#include <genifa.h>
#include <gprivate.h>
/*
*
*   <histroy>:  1.50    	新規作成
*
*	<summary>:	色マスクを取得する
*
*	<parameter>:	(i) HGDRAW hDraw;				: 描画ハンドル
*					(o) unsigned char *pUseColorMask;	:カラーマスク使用フラグ
*														 使用する(1)/しない(0)
*					(o) GColor *pRedMask;	:R値色マスク
*					(o) GColor *pGreenMask;	:G値色マスク
*					(o) GColor *pBlueMask;	:B値色マスク
*
*	<return>:	なし
*
*	<description>:	現在の色マスクの設定を取得する。
*					本関数はレイヤ機能を使用する場合のみサポートする。
*/
void GDGetColorMask( HGDRAW hDraw, unsigned char *pUseColorMask, GColor *pRedMask, GColor *pGreenMask, GColor *pBlueMask )
{
	GDraw *pgdDraw;
	pgdDraw = (GDraw*)hDraw;

	if( hDraw == NULL ){
#ifdef CHECK_DRAW_HANDLE
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return;
	}

	*pUseColorMask = pgdDraw->ucUseColorMask;
	*pRedMask = pgdDraw->gcRedMask;
	*pGreenMask = pgdDraw->gcGreenMask;
	*pBlueMask = pgdDraw->gcBlueMask;
}
