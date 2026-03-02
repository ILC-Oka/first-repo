// @(h) wsprintfW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// wsprintf 
//	The function formats and stores a series of characters and values in a buffer. 
//	Any arguments are converted and copied to the output buffer according to 
//	the corresponding format specification in the format string. 
//	The function appends a terminating null character to the characters it 
//	writes, but the return value does not include the terminating null character 
//	in its character count. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	lpOut		pointer to buffer for output 
//	lpFmt		pointer to format-control string 
//	...			optional arguments 
//Return Values
//	If the function succeeds, the return value is the number of characters 
//	stored in the output buffer, not counting the terminating null character. 
//	If the function fails, the return value is less than the length of the 
//	format-control string. To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
int	wsprintfW(LPWSTR lpOut, LPCWSTR lpFmt, ...)
{
	return( 0 );
}

int	wsprintfA(LPSTR lpOut, LPCSTR lpFmt, ...)
{
	return( 0 );
}

