// @(h) ClientToScreen.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// ClientToScreen
//	The function converts the client coordinates of a specified point to
//	screen coordinates. 
//===========================================================================
#include "runv3commoninclude.h"


#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	hWnd		window handle for source coordinates 
//	lpPoint 	pointer to structure containing screen coordinates 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//---------------------------------------------------------------------------
BOOL	ClientToScreen(HWND hWnd, LPPOINT lpPoint)
{
	return( TRUE );
}
