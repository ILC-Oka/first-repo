// @(h) FreeLibrary.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// FreeLibrary 
//	The function decrements the reference count of the loaded dynamic-link 
//	library (DLL) module. When the reference count reaches zero, the module 
//	is unmapped from the address space of the calling process and the handle 
//	is no longer valid. This function supersedes the FreeModule function. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	hLibModule		handle to loaded library module 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
/**
 * FreeLibrary関数の説明 m.sato
 * データモジュール化した関数をアンリンクする関数です\n
 *
 * @param HMODULE hLibModule \n
 *         I:データモジュールのハンドル
 *
 * @return BOOL  0以外:正常終了	0:異常終了
 *
 * @see 
 *
 * @todo.1 2006.06.19 [NSV670]リソースのデータモジュール化
*/
BOOL	FreeLibrary(HMODULE hLibModule)
{
	return CloseHandle((HANDLE)hLibModule);
}
