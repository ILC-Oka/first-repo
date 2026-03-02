// @(h) iswdigit.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
//===========================================================================

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------

int	iswdigit(wint_t c)
{
	return( isdigit( (int)c ) );
}


int	iswxdigit(wint_t c)
{
	return( isxdigit( (int)c ) );
}
