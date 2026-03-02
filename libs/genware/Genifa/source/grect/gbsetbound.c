#include <genifa.h>
#include <gprivate.h>

/*
 *	<summary>	:	矩形エリア定義
 *
 *	<parameter>	:	(o) GBound *pgBound			: 矩形エリア
 *					(i) short nX				: 左上原点座標
 *					(i) short nY				: 左上原点座標
 *					(i) short nWidth			: 幅
 *					(i) short nHeight			: 高さ
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	
 *
 *	<histroy>	:	1.62	'05.12.21	原 勝彦		新規作成
 *
 */
void GBSetBound(GBound *pgBound, short nX, short nY, short nWidth, short nHeight)
{
#ifdef CHECK_PARAMETER
	if(pgBound == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pgBound->nX      = nX;
	pgBound->nY      = nY;
	pgBound->nWidth  = nWidth;
	pgBound->nHeight = nHeight;

	return;
}

