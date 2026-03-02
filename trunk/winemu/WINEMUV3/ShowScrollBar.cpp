// @(h) ShowScrollBar.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// ShowScrollBar 
//	The function shows or hides the specified scroll bar. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of window with scroll bar 
//	wBar		scroll bar flag 
//	bShow		scroll bar visibility flag 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
BOOL	ShowScrollBar(HWND hWnd, int wBar, BOOL bShow)
{
	return( FALSE );
}

