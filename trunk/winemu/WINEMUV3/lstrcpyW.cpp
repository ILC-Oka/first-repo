// @(h) lstrcpyW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// lstrcpy 
//	The function copies a string to a buffer. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	lpString1		address of buffer 
//	lpString2		address of string to copy 
//Return Values
//	If the function succeeds, the return value is a pointer to the buffer. 
//	If the function fails, the return value is NULL. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
LPWSTR lstrcpyW(LPWSTR lpString1, LPCWSTR lpString2)
{
	return( wcscpy(lpString1, lpString2) );
}

