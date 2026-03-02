// @(h) GetWindowText.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// FindClose
//	The function closes the specified search handle. The FindFirstFile and 
//	FindNextFile functions use the search handle to locate files with names 
//	that match a given name. 
//===========================================================================
#include "runv3commoninclude.h"	

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hFindFile			file search handle 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero.
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
int GetWindowTextW(
    HWND hWnd,
    LPWSTR lpString,
    int nMaxCount)
{
	return(0);
}
