// @(h) lstrcmpW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// lstrcmp 
//	The function compares two character strings. The comparison is case sensitive. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	lpString1		address of first string 
//	lpString2		address of second string 
//Return Values
//	If the function succeeds and the string pointed to by lpString1 is less 
//	than the string pointed to by lpString2, the return value is negative; 
//	if the string pointed to by lpString1 is greater than the string pointed 
//	to by lpString2, it is positive. If the strings are equal, the return 
//	value is zero. 
//---------------------------------------------------------------------------
int	lstrcmpW(LPCWSTR lpString1, LPCWSTR lpString2)
{
	return ( wcscmp( lpString1, lpString2 ) );
	
}


