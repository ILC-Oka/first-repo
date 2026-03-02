// @(h) lstrcatW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: T. Shimizu (Nov.05.'99)
//===========================================================================
// lstrcat 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	lpString1		address of buffer 
//	lpString2		address of string to cat 
//Return Values
//	If the function succeeds, the return value is a pointer to the buffer. 
//	If the function fails, the return value is NULL. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
LPWSTR lstrcatW(LPWSTR lpString1, LPCWSTR lpString2)
{
	wcscat( lpString1, lpString2 );
	
	return( lpString1 );
}
