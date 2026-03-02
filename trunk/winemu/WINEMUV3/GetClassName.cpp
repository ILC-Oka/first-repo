// @(h) GetClassName.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetClassName
//	The GetClassName function retrieves the name of the class to which the 
//  specified window belongs.  
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
// hWnd 		Identifies the window and, indirectly, the class to which the 
//              window belongs. 
// lpClassName 	Points to the buffer that is to receive the class name string. 
// nMaxCount 	Specifies the length, in characters, of the buffer pointed to 
//              by the lpClassName parameter. The class name string is truncated
//              if it is longer than the buffer. 
//Return Values
//  If the function succeeds, the return value is the number of characters copied
//  to the specified buffer. 
//---------------------------------------------------------------------------
int GetClassNameW(
    HWND hWnd,
    LPWSTR lpClassName,
    int nMaxCount)
{
	return(0);
}
