#include <genifa.h>
#include <gprivate.h>
#include <bzrcoif.h>

#define segments 64

/*
*
*   <histroy>:  0.00    S.Okui      インタフェース作成日（2002/07/03)
*
*	<summary>:	ベジエ曲線描画
*
*	<parameter>:	(i) HGDRAW hDraw;			: 描画ハンドル
*					(i) GPoly *pgpPoly;			: 多角形構造体
*
*	<return>:	なし
*
*	<description>:	pgpPolyにより定義された点を結ぶベジエ曲線を描く。
*					描画属性は、線の色、線種、線の太さ、ラスタオペレーション
*					が有効となる。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pcDashがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDDrawBezier( HGDRAW hDraw, GPoly *pgpPoly )
{
	GDraw *pgdDraw;
	GPoint *p,*first;
	GLine l;
	short i,j,num_points;
	short oldx,oldy,px,py;
	long x,y;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgpPoly == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	if( pgdDraw->gcPenColor == NO_DRAW_COLOR ) return;

    num_points = 4;			/* pre condition */
    first = pgpPoly->pgptPoints;
    oldx = first->nX;
    oldy = first->nY;
    for(i = 1; i < segments; i++)
    {
		x = y = 0x8000L;	/* .5 for rounding at end */
		for(j = 0,p = first; j < num_points; j++,p++)
		{
			x += (long)p->nX * c[i][j];
			y += (long)p->nY * c[i][j];
		}
		px = (short)(x >> 16);
		py = (short)(y >> 16);

		if(px == oldx && py == oldy)
			continue;		/* same point */

		GLSetLine(&l,oldx,oldy,px,py);
		GDDrawLine(hDraw,&l);
		oldx = px;
		oldy = py;
    }
}
