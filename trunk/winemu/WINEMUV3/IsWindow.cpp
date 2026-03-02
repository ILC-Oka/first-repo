// @(h) IsWindow.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// IsWindow 
//	The function determines whether the specified window handle identifies an 
//	existing window. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of window 
//Return Values
//	If the window handle identifies an existing window, the return value is nonzero. 
//	If the window handle does not identify an existing window, the return value is zero. 
//---------------------------------------------------------------------------
BOOL	IsWindow(HWND hWnd)
{
	return( TRUE );
}
 

