#include <genifa.h>
#include <gprivate.h>

short GDShowCaret(HGDRAW hDraw, short nStatus, GColor gcCaretColor, short nX, short nY, short nWidth, short nHeight)
{
	short nResult = FALSE;
	GPoint	gptPhysical;		/* 物理座標系	*/

	/* 座標変換(論理座標->物理座標) */
	gptPhysical.nX = nX;
	gptPhysical.nY = nY;
	GPTMapToScreenPoint(hDraw, &gptPhysical);

	if(gftFunctionTable.fpGPIShowCaret != NULL) {
		nResult = gftFunctionTable.fpGPIShowCaret(hDraw, nStatus, gcCaretColor, gptPhysical.nX, gptPhysical.nY, nWidth, nHeight);
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/

	return nResult;
}
