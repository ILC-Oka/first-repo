#include <stdlib.h>
#include <genifa.h>
#include <ovalparam.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00    	新規作成	
*
*	<summary>:	
*
*	<parameter>:	(i) HGDRAW hDraw: 
*					(i) short major_a: 
*					(i) short minor_a:
*					(o) short **map_ptr:
*					(o) short *half_way:
*
*	<return>:	
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:0
*					map_ptrがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					half_wayがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
short GDOvalMap( HGDRAW hDraw, short major_a,short minor_a,short **map_ptr,short *half_way)
{
	int	x,y;
	long	a,b;				/* use 32-bit precision */
	long	Asquared,TwoAsquared,Bsquared,TwoBsquared;
	long	d,dx,dy;
	short	*map;
	short	num_pixels = 0;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (map_ptr == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (half_way == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

    if( major_a <= 0 || minor_a <= 0)
	return(0);

/*     map = (short *)malloc(sizeof(short) * (minor_a+2)); */
	map = (short *)GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(short) * (minor_a+2) );
#ifdef CHECK_MEM
	if (map == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetError (hDraw, GERROR_NO_MEM);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
    if(map == NULL)
    {
/*	ags_error(NO_MEM);*/
		return(0);
    }
	*map_ptr = map+1;	/* frig to ensure list is preceded by zero */

    y = minor_a;
    a = major_a;			/* use 32-bit precision */
    b = minor_a;

    Asquared = a * a;		/* initialize values outside */
    TwoAsquared = 2 * Asquared;	/*  of loops */
    Bsquared = b * b;
    TwoBsquared = 2 * Bsquared;

    d = Bsquared - Asquared*b + Asquared/4L;
    dx = 0;
    dy = TwoAsquared * b;

    *map++ = (short)0;
	x = (short)0;

    while (dx < dy)
    {
		if (d > 0L)
		{
		    *map++ = (short)x;
		    --y;
		    dy -= TwoAsquared;
		    d -= dy;
		}
		++x;
		dx += TwoBsquared;
		d += Bsquared + dx;
    }

    d += (3L*(Asquared-Bsquared)/2L - (dx+dy)) / 2L;
    *half_way = (short)y;
    num_pixels = (short)(x + y + 1);

    while (y >= 0)
    {
		*map++ = (short)x;
		if (d < 0L)
		{
		    ++x;
		    dx += TwoBsquared;
		    d += dx;
		}
		--y;
		dy -= TwoAsquared;
		d += Asquared - dy;
	}
    return(num_pixels);
}
