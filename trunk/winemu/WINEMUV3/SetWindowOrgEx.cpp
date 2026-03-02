// @(h) SetWindowOrgEx.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SetWindowOrgEx 
//	The function sets the window origin of the device context by using the 
//	specified coordinates. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hdc			handle of device context 
//	X			new x-coordinate of window origin 
//	Y			new y-coordinate of window origin 
//	lpPoint		address of structure receiving original origin 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//---------------------------------------------------------------------------
BOOL	SetWindowOrgEx(HDC hdc, int X, int Y, LPPOINT lpPoint)
{
	return( FALSE );
}

