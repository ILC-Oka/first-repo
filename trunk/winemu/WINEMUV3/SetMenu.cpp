// @(h) SetMenu.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SetMenu 
//	The function assigns a new menu to the specified window. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	hWnd			handle of window 
//	hMenu			handle of menu 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
BOOL	SetMenu(HWND hWnd, HMENU hMenu)
{
	return( FALSE );
}

