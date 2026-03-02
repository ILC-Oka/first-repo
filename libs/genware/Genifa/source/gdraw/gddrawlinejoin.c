#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	太線接続箇所の描画を行なう。
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GLine *pgrLine				: 直線構造体
*					(o) GPoint *pgpPoint			: ポリゴン変換後の頂点座標
*
*	<return>:	なし
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
/*ags_line_join(short x,short y,GS_COLOR col,short mode)*/
void	GDDrawLineJoin( HGDRAW hDraw, short nX, short nY, GColor gcColor, short nMode )
{
	GPoly pl;
	GRect r;
	short mja1,mna1,mja2,mna2;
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

	switch(pgdDraw->nPenJoin)
	{
	case GLINEJOIN_TYPE_NONE:	break;
	case GLINEJOIN_TYPE_BEVEL:	pl.nNumPoints = 4;
			pl.pgptPoints = &pgdDraw->gpwWideLine.gptData[0];
/*			agsfillpoly(&pl,col,col,1,mode);*/
			GDFillPoly(hDraw,&pl,gcColor,gcColor,1,nMode);
			break;
	case GLINEJOIN_TYPE_ROUND:
			mja1 = (short)(pgdDraw->gptPenSize.nX >> 1);
			mna1 = (short)(pgdDraw->gptPenSize.nY >> 1);
			mja2 = (short)((pgdDraw->gptPenSize.nX-1) >> 1);
			mna2 = (short)((pgdDraw->gptPenSize.nY-1) >> 1);
			GRSetRect(&r,(short)(nX-mja1),(short)(nY-mna1),(short)(nX+mja2),(short)(nY+mna2));
/*			ags_filloval(mja1,mna1,&r,&patterns[1][0],col,col,mode);*/
			GDDrawPhySolidOval(hDraw,mja1,mna1,&r,&pgdDraw->cFillPatterns[1][0],gcColor,gcColor,nMode);
			break;
	}
}
