// @(h) lstrlenW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// lstrlen 
//	The function returns the length in bytes (ANSI version) or characters 
//	(Unicode version) of the specified string (not including the terminating 
//	null character). 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	lpString		address of string to count 
//Return Values
//	If the function succeeds, the return value specifies the length of the 
//	string in bytes (ANSI version) or characters (Unicode version). 
//---------------------------------------------------------------------------
int	lstrlenW(LPCWSTR lpString)
{
	return( wcslen(lpString) );
}
