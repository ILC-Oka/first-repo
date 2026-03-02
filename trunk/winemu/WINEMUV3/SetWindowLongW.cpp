// @(h) SetWindowLongW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SetWindowLong 
//	The function changes an attribute of the specified window. 
//	The function also sets a 32-bit (long) value at the specified offset 
//	into the extra window memory of a window. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of window 
//	nIndex		offset of value to set 
//	dwNewLong	new value 
//Return Values
//	If the function succeeds, the return value is the previous value of the 
//	specified 32-bit integer. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
LONG	SetWindowLongW(HWND hWnd, int nIndex, LONG dwNewLong)
{
	return( 0L );
}
