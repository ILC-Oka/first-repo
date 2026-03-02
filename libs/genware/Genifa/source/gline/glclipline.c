#include <genifa.h>
#include <gprivate.h>

/* ------------------------------------------------------------------ */
#define swap(a,b)	{short tmp;tmp = (a);(a) = (b); (b) = tmp;}

struct ocs
{
	unsigned code0 : 1;	/* x < Clip_X1 */
	unsigned code1 : 1;	/* y < Clip_Y1 */
	unsigned code2 : 1;	/* x > Clip_X2 */
	unsigned code3 : 1;	/* y > Clip_Y2 */
};

union OutcodeUnion	/* outcodes are represented as bit fields */
{
	struct ocs  ocs;
	unsigned	outcodes;
};
#define	LX1	pglLine->nX1
#define	LX2	pglLine->nX2
#define	LY1	pglLine->nY1
#define	LY2	pglLine->nY2

#define	Clip_X1	pgrRect->nXmin
#define	Clip_Y1	pgrRect->nYmin
#define	Clip_X2	pgrRect->nXmax
#define	Clip_Y2	pgrRect->nYmax

static void SetOutcodes(union OutcodeUnion *u,GRect *r,short x,short y);

/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	線分をクリッピングする
*
*	<parameter>:	(i/o) GLine *pglLine		: 線分
*					(i) GRect *pgrRect			: クリップ領域
*
*	<return>:	0	:クリップ範囲外
*				1	:クリップ範囲内に変換完了
*
*	<exception>:	pglLineがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
/* static int ags_line_clip(line *l,rect *r) */
int	GLClipLine( GLine *pglLine, GRect *pgrRect )
{
	union OutcodeUnion	ocu1,ocu2;
	int	Inside;
	int	Outside;
	int	swapped = FALSE;

#ifdef CHECK_PARAMETER
	if (pglLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* initialize 4-bit codes */

	SetOutcodes( &ocu1, pgrRect, LX1, LY1 );	/* initial 4-bit codes */
	SetOutcodes( &ocu2, pgrRect, LX2, LY2 );

	Inside  = ((ocu1.outcodes | ocu2.outcodes) == 0);
	Outside = ((ocu1.outcodes & ocu2.outcodes) != 0);

	while (!Outside && !Inside)
	{
	  if (ocu1.outcodes==0)		/* swap endpoints if necessary so */
	  {				/*  that (x1,y1) needs to be clipped */
	    swap( LX1, LX2 );
	    swap( LY1, LY2 );
	    swap( ocu1.outcodes, ocu2.outcodes );
	    swapped = !swapped;
	  }


	  if (ocu1.ocs.code0)			/* clip left */
	  {
	    LY1 = (short)( LY1 + ((long)(LY2-LY1)*(Clip_X1-LX1)/(LX2-LX1)));
	    LX1 = Clip_X1;
	  }

	  else if (ocu1.ocs.code1)		/* clip above */
	  {
	    LX1 = (short)( LX1 + ((long)(LX2-LX1)*(Clip_Y1-LY1)/(LY2-LY1)));
	    LY1 = Clip_Y1;
	  }

	  else if (ocu1.ocs.code2)		/* clip right */
	  {
	    LY1 = (short)(LY1 + ((long)(LY2-LY1)*(Clip_X2-LX1)/(LX2-LX1)));
	    LX1 = Clip_X2;
	  }

	  else if (ocu1.ocs.code3)		/* clip below */
	  {
	    LX1 = (short)(LX1 + ((long)(LX2-LX1)*(Clip_Y2-LY1)/(LY2-LY1)));
	    LY1 = Clip_Y2;
	  }

          SetOutcodes( &ocu1, pgrRect, LX1, LY1 );	      /* update for (x1,y1) */

	  Inside  = ((ocu1.outcodes | ocu2.outcodes) == 0); /* update       */
	  Outside = ((ocu1.outcodes & ocu2.outcodes) != 0); /*  4-bit codes */
	}

	  if (swapped)		/* put line back in same direction as given */
	  {
	    swap( LX1, LX2 );
	    swap( LY1, LY2 );
	  }

	return( Inside );
}

/* ------------------------------------------------------------------ */
static void SetOutcodes(union OutcodeUnion *u,GRect *pgrRect,short x,short y)
{
#ifdef CHECK_PARAMETER
	if (u == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	u->outcodes = 0;
	u->ocs.code0 = (x < Clip_X1);
	u->ocs.code1 = (y < Clip_Y1);
	u->ocs.code2 = (x > Clip_X2);
	u->ocs.code3 = (y > Clip_Y2);
}
