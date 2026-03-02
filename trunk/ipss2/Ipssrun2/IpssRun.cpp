// ============================================================================
// @(h) IpssRun.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート

	IpssRun.cpp

*/

#include "IPSSCommonInclude.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_IPSS_FONT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PIPSS_FONT pOS9 = (PIPSS_FONT)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szFontName[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nFontPoint, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->wFontStyle, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->bFontColor, (void *)&pOrg[70], 1 );
} /* IPSS_FONT ( Size = 72 ) */


void cpy_IPSS_CAPTION( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PIPSS_CAPTION pOS9 = (PIPSS_CAPTION)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 4 );	/* BitField */
	cpy_IPSS_FONT( &pOS9->font, (void *)&pOrg[4] );
} /* IPSS_CAPTION ( Size = 12 ) */


void cpy_IPSS_MACRO( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PIPSS_MACRO pOS9 = (PIPSS_MACRO)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->ulByteSize, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->pBuf, (void *)&pOrg[4], 4 );
} /* IPSS_MACRO ( Size = 8 ) */
