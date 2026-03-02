// @(h) CreateMutex.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emurate function module.
// Auther: K. Hara (Aug.24.'99)
//===========================================================================
// CreateMutex 
//	This function creates a named or unnamed mutex object. 
//===========================================================================
/*
#include "nsbs.h"
#include <string.h>

#include "windows.h"
#include "winemu.h"
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	lpMutexAttributes			pointer to security attributes 
//	bInitialOwner				flag for initial ownership 
//	lpName						pointer to mutex-object name 
//
//Return Values
//	If the function succeeds, the return value is a handle to the mutex object. 
//	If the named mutex object existed before the function call, 
//	the GetLastError function returns ERROR_ALREADY_EXISTS. 
//	Otherwise, GetLastError returns zero. 
//
//	If the function fails, the return value is NULL. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
/* XXX *//* no use? */
HANDLE	CreateMutexW(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCWSTR lpName)
{
	PEMU_HANDLE	pMutex;					//
	char		szName[NAME_MAX+1];		//

	// ｲﾍﾞﾝﾄ名に拡張子を付加
	if( lpName != NULL ) {
		if( *lpName != '\0' ) {
			strncpy( &szName[0], (char *)lpName, NAME_MAX );
			strncat( &szName[0], WEM_EXT_MUTEX , NAME_MAX );	// add extention
		}
		else {
			lpName = NULL;
		}
	}

	// ﾊﾝﾄﾞﾙﾃﾞｨｽｸﾘﾌﾟﾀの作成
	pMutex = CreateNamedHandle( (char *)lpName, WEM_HT_MUTEX );
	if( pMutex == (PEMU_HANDLE)NULL ) {
		return( (HANDLE)NULL );
	}

	return( (HANDLE)pMutex );
}

#ifndef UNICODE
HANDLE	CreateMutexA(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCSTR lpName)
{
	return 0;
}
#endif /* UNICODE */
