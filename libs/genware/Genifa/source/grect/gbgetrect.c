#include <genifa.h>
#include <gprivate.h>

/*
 *	<summary>	:	矩形エリア定義
 *
 *	<parameter>	:	(i) GBound *pgBound			: 矩形エリア
 *					(o) short *pnX1				: 左上角のX座標
 *					(o) short *pnY1				: 左上角のY座標
 *					(o) short *pnX2				: 右下角のX座標
 *					(o) short *pnY2				: 右下角のY座標
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	
 *
 *	<histroy>	:	1.62	'05.12.21	原 勝彦		新規作成
 *
 */
void GBGetRect(GBound *pgBound, short *pnX1, short *pnY1,
								short *pnX2, short *pnY2)
{
#ifdef CHECK_PARAMETER
	if(pgBound == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if(pnX1 == NULL || pnX2 == NULL || pnY1 == NULL || pnY2 == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*pnX1 = pgBound->nX;
	*pnY2 = pgBound->nY;
	*pnY1 = ((pgBound->nX + pgBound->nWidth ) - 1);
	*pnX2 = ((pgBound->nY + pgBound->nHeight) - 1);
}

