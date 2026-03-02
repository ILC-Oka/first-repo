// @(h) GetWindowLongW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetWindowLong 
//	The function retrieves information about the specified window. 
//	The function also retrieves the 32-bit (long) value at the specified 
//	offset into the extra window memory of a window. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of window 
//	nIndex		offset of value to retrieve 
//Return Values
//	If the function succeeds, the return value is the requested 32-bit value. 
//	If the function fails, the return value is zero. To get extended error 
//	information, call GetLastError. 
//---------------------------------------------------------------------------
LONG	GetWindowLongW(HWND hWnd, int nIndex)
{
	return( 0L );
}

