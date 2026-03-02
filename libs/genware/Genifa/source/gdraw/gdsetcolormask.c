#include <stdlib.h>
#include <string.h>
#include <genifa.h>
#include <gprivate.h>

char GDGetShift( GColor gcColorMask );

/*
*
*   <histroy>:  1.50    	新規作成
*
*	<summary>:	色マスクを設定する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) unsigned char ucUseColorMask	:カラーマスク使用フラグ
*					(i) GColor gcRedMask;	:R値色マスク
*					(i) GColor gcGreenMask;	:G値色マスク
*					(i) GColor gcBlueMask;	:B値色マスク
*
*	<return>:	なし
*
*	<description>:	現在の色マスクの設定を設定する。色マスクを使用する場合はucUseColorMaskに
*					1を設定し、gcRedMask、gcGreenMask、gcBlueMaskに色マスクを設定する。
*					本関数はレイヤ機能を使用する場合のみサポートする。
*/
void	GDSetColorMask( HGDRAW hDraw, unsigned char ucUseColorMask, GColor gcRedMask, GColor gcGreenMask, GColor gcBlueMask )
{
	GDraw *pgdDraw;

	if( hDraw == NULL ){
#ifdef CHECK_DRAW_HANDLE
		int nCondition=1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return;
	}

	pgdDraw = (GDraw*)hDraw;

	pgdDraw->ucUseColorMask = ucUseColorMask;
	pgdDraw->gcRedMask = gcRedMask;
	pgdDraw->gcGreenMask = gcGreenMask;
	pgdDraw->gcBlueMask = gcBlueMask;

	pgdDraw->cRedShift = GDGetShift( pgdDraw->gcRedMask );
	pgdDraw->cGreenShift = GDGetShift( pgdDraw->gcGreenMask );
	pgdDraw->cBlueShift = GDGetShift( pgdDraw->gcBlueMask );

	GDSetForeColor( hDraw, pgdDraw->gcForeColorOriginal );
	GDSetBackColor( hDraw, pgdDraw->gcBackColorOriginal );
	GDSetPenColor( hDraw, pgdDraw->gcPenColorOriginal );
}

char GDGetShift( GColor gcColorMask )
{
	unsigned char ucShift;
	GColor gcCheckBit;
	
	for( ucShift = sizeof(GColor)*8, gcCheckBit = 0x80000000; ucShift > 0; ucShift--, gcCheckBit >>= 1 )
	{
		if( gcColorMask & gcCheckBit )
		{
			return (char)(ucShift - 8);
		}
	}
	return 0;
}

