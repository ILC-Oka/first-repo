// @(h) IsWindowVisible.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// IsWindowVisible 
//	The IsWindowVisible function retrieves the visibility state of the specified window. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//  hWnd Identifies the window. 
//Return Values
//If the specified window and its parent window have the WS_VISIBLE style, the return value is nonzero. 
//If the specified window and its parent window do not have the WS_VISIBLE style, the return value is zero. Because the return value specifies whether// the window has the WS_VISIBLE style, it may be nonzero even if the window is totally obscured by other windows. 
//
//--------------------------------------------------------------------------
BOOL IsWindowVisible(
    HWND hWnd)
{
	return(FALSE);
}
