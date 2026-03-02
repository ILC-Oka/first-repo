// @(h) ReleaseMutex.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// ReleaseMutex 
//	The function releases ownership of the specified mutex object. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	hMutex		handle of mutex object 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
BOOL	ReleaseMutex(HANDLE hMutex)
{
	return( FALSE );
}

