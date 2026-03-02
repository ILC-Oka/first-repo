#include <genifa.h>
#include <gprivate.h>


static void GRRSetRect( GRect *pRect, short nXmin, short nYmin, short nXmax, short nYmax )
{
	pRect->nXmin = nXmin;
	pRect->nYmin = nYmin;
	pRect->nXmax = nXmax;
	pRect->nYmax = nYmax;
}

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	矩形エリア取得。
*
*	<parameter>:	
*
*	<return>:	なし
*
*	<description>:	
*/
short GRRestRect( GRect *pMain, GRect *pSub, GRect pRest[] )
{
	GRect wk[4];
	short i,num,ret;

#ifdef CHECK_PARAMETER
	if (pMain == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pSub == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/***  重なっていない時 ***/
	if( GRInceptRect( pMain, pSub, &wk[0] ) == FALSE ){
		pRest[0] = *pMain;
		return( 1 );
	}

	/***  1 ***/
	GRRSetRect( &wk[0], pMain->nXmin, pMain->nYmin, (short)(pSub->nXmin-1), pMain->nYmax );
	/***  2 ***/
	GRRSetRect( &wk[1], (short)(pSub->nXmax+1), pMain->nYmin, pMain->nXmax, pMain->nYmax );
	/***  3 ***/
	GRRSetRect( &wk[2],  (short)max( pSub->nXmin, pMain->nXmin), pMain->nYmin,  (short)min( pSub->nXmax, pMain->nXmax), (short)(pSub->nYmin-1) );
	/***  4 ***/
	GRRSetRect( &wk[3],  (short)max( pSub->nXmin, pMain->nXmin), (short)(pSub->nYmax+1),  (short)min( pSub->nXmax, pMain->nXmax), pMain->nYmax );
	/***  正しいかどうかチェックする ***/
	for( i=0, num=0; i<4; i++ ){
		ret = GRCheckRect( &wk[i] );
		if( ret == TRUE ){
			pRest[num] = wk[i];
			num++;
		}
	}
	return( num );
}
