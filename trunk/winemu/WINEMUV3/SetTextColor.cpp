// @(h) SetTextColor.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SetTextColor 
//	The function sets the text color for the specified device context to the 
//	specified color. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hdc			handle of device context 
//	crColor		text color 
//Return Values
//	If the function succeeds, the return value is a color reference for the 
//	previous text color. 
//	If the function fails, the return value is CLR_INVALID. To get extended 
//	error information, call GetLastError. 
//---------------------------------------------------------------------------
COLORREF	SetTextColor(HDC hdc, COLORREF crColor)
{
	return( CLR_INVALID );
}

