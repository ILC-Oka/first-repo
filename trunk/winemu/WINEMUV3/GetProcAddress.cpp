// @(h) GetProcAddress.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetProcAddress 
//	The function returns the address of the specified exported dynamic-link 
//	library (DLL) function. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hModule			handle to DLL module 
//	lpProcName		name of function 
//Return Values
//	If the function succeeds, the return value is the address of the DLL's 
//	exported function. 
//	If the function fails, the return value is NULL. To get extended error 
//	information, call GetLastError. 
//---------------------------------------------------------------------------
FARPROC	GetProcAddress(HMODULE hModule, LPCSTR lpProcName)
{
	return( (FARPROC)NULL );
}

