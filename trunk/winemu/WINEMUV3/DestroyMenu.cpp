// @(h) DestroyMenu.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// DestroyMenu 
//	The function destroys the specified menu and frees any memory that the 
//	menu occupies. 
//===========================================================================

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	hMenu		handle to menu to destroy 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
BOOL	DestroyMenu(HMENU hMenu)
{
	free(hMenu);
	return( TRUE );
}

