// @(h) WIO.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
/* XXX */ /* no use? */
FILE * _wfopen(const WCHAR *fname, const WCHAR *atr)
{
	return( NULL );
}
