// ============================================================================
// @(h) MacroObj.cpp
/*
	INTACORE for OS-9
*/

#include "IPSSCommonInclude.h"
#include "MacroDef.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/* マクロ情報のエンディアン変換 */

void chg_MACRO_OBJ( long lSize, void *pBuf )
{
	long		lPos    = 0; 
	char		*pData  = (char *)pBuf;
	MACRO_OBJ	*pMacro;

	while( lPos < lSize ){
		pMacro = (MACRO_OBJ *)&pData[lPos];
		IPSSChgEndian16( (short *)&pMacro->nByteLen );
		IPSSChgEndian16( (short *)&pMacro->nCode );
		IPSSChgEndian16( (short *)&pMacro->nFlag );
		lPos += pMacro->nByteLen;
	}
}
