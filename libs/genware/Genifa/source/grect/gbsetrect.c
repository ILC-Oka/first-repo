#include <genifa.h>
#include <gprivate.h>

/*
 *	<summary>	:	矩形エリア定義
 *
 *	<parameter>	:	(o) GBound *pgBound			: 矩形エリア
 *					(i) short nX1				: 左上角のX座標
 *					(i) short nY1				: 左上角のY座標
 *					(i) short nX2				: 右下角のX座標
 *					(i) short nY2				: 右下角のY座標
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	
 *
 *	<histroy>	:	1.62	'05.12.21	原 勝彦		新規作成
 *
 */
void GBSetRect(GBound *pgBound, short nX1, short nY1, 
								short nX2, short nY2)
{
	short	nTemp;

#ifdef CHECK_PARAMETER
	if(pgBound == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if(nX1 > nX2) {
		nTemp = nX1;
		nX1   = nX2;
		nX2   = nTemp;
	}
	if(nY1 > nY2) {
		nTemp = nY1;
		nY1   = nY2;
		nY2   = nTemp;
	}

	pgBound->nX      = nX1;
	pgBound->nY      = nY1;
	pgBound->nWidth  = ((nX2 - nX1) + 1);
	pgBound->nHeight = ((nY2 - nY1) + 1);

	return;
}

