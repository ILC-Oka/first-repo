// @(h) WinDummy.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: T. Shimizu (2000.03.03)
//===========================================================================
//	IsIconic
//	
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

WINUSERAPI BOOL WINAPI IsIconic( HWND hWnd ){ return(FALSE); }
