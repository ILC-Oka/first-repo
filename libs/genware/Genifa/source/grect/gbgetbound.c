#include <genifa.h>
#include <gprivate.h>

/*
 *	<summary>	:	矩形エリア定義
 *
 *	<parameter>	:	(i) GBound *pgBound			: 矩形エリア
 *					(o) short *pnX				: 左上原点座標
 *					(o) short *pnY				: 左上原点座標
 *					(o) short *pnWidth			: 幅
 *					(o) short *pnHeight			: 高さ
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	
 *
 *	<histroy>	:	1.62	'05.12.21	原 勝彦		新規作成
 *
 */
void GBGetBound(GBound *pgBound, short *pnX, short *pnY, short *pnWidth, short *pnHeight)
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
	if(pnX == NULL || pnX == NULL || pnWidth == NULL || pnHeight == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*pnX      = pgBound->nX;
	*pnY      = pgBound->nY;
	*pnWidth  = pgBound->nWidth;
	*pnHeight = pgBound->nHeight;
}

