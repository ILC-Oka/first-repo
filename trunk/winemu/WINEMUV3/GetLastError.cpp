// @(h) GetLastError.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetLastError 
//	The function returns the calling thread's last-error code value. 
//	The last-error code is maintained on a per-thread basis. 
//	Multiple threads do not overwrite each other's last-error code. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
static DWORD	dwLastError = 0x0000;

//---------------------------------------------------------------------------
//Parameters
//	This function has no parameters. 
//Return Values
//	The return value is the calling thread's last-error code value. 
//	Functions set this value by calling the SetLastError function. 
//	The Return Value section of each reference page notes the conditions 
//	under which the function sets the last-error code. 
//---------------------------------------------------------------------------
DWORD	GetLastError(VOID)
{
	return( dwLastError );
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
VOID	SetLastError(DWORD dwError)
{
	dwLastError = dwError;
}
