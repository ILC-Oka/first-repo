// @(h) LoadLibraryW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// LoadLibrary 
//	The function maps the specified executable module into the address space 
//	of the calling process. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static void WideCharToMulti(  LPWSTR   lpWideCharStr,
					    	LPCSTR   lpMultiByteStr)
{
	LPWSTR	lpWC = lpWideCharStr;
	BYTE 	*lpMB = (BYTE *)lpMultiByteStr;
	WORD	wTemp = 0;
	USHORT	usHigh,	usLow;
	int i;

	for(i=0 ; *lpWC != '\0'; lpWC++,i++ ) {
		usHigh = ((*lpWC)>>8)&0xFF;
		usLow  = ((*lpWC)   )&0xFF;
		/// 半角英数コードのみ
		if ( (usHigh==0) ){
			wTemp = usLow;
		} else {
			wTemp = 0x00;
		}
		*lpMB++ = (BYTE)wTemp;
	}
	*lpMB=NULL;
}

//---------------------------------------------------------------------------
//Parameters
//	lpLibFileName		address of filename of executable module
//Return Values
//	If the function succeeds, the return value is a handle to the module.
//	If the function fails, the return value is NULL. To get extended error
//	information, call GetLastError.
//---------------------------------------------------------------------------
/**
 * LoadLibraryW関数の説明
 * データモジュール化を行う関数です（引数ユニコード）\n
 *
 * @param LPCWSTR lpLibFileName \n
 *         I:データモジュール化するファイル名
 *
 * @return HINSTANCE  NULL以外:正常終了	NULL:異常終了
 *
 * @see
 *
 * @note 2006.06.19 [NSV670]リソースのデータモジュール化
*/
HINSTANCE	LoadLibraryW(LPCWSTR lpLibFileName)
{
	char 	szLibFile[256] = {0};
	PEMU_HANDLE pHandle = NULL;
	WideCharToMulti(  (LPWSTR)lpLibFileName, (LPCSTR)szLibFile);
	// [NSV3 Porting]: 9425
	if(strstr(szLibFile,"/fr0/font/"))
	{
		char *szLibFile_temp = szLibFile+10;
		pHandle = (PEMU_HANDLE)CreateNamedHandle(szLibFile_temp, WEM_HT_FILE);
	}
	else
		pHandle = (PEMU_HANDLE)CreateNamedHandle(szLibFile, WEM_HT_FILE);

	return( (HINSTANCE)pHandle );
}

//---------------------------------------------------------------------------
/**
 * LoadLibraryA関数の説明
 * データモジュール化を行う関数です（引数マルチバイト）\n
 *
 * @param LPCSTR lpLibFileName \n
 *         I:データモジュール化するファイル名
 *
 * @return HINSTANCE  NULL以外:正常終了	NULL:異常終了
 *
 * @see
 *
 * @note 2006.06.19 [NSV670]リソースのデータモジュール化
*/

HINSTANCE	LoadLibraryA(LPCSTR lpLibFileName)
{
	WCHAR		lpFileName[256] = {0};
	int			nCount			= 0;

	nCount = MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, lpLibFileName, -1, lpFileName, 0 );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, lpLibFileName, -1, lpFileName, nCount );


	return( LoadLibraryW( lpFileName ) );
}

#if 0
static void WideCharToMulti(  LPWSTR   lpWideCharStr,
					    	LPCSTR   lpMultiByteStr)
{
	return;
}

//---------------------------------------------------------------------------
//Parameters
//	lpLibFileName		address of filename of executable module 
//Return Values
//	If the function succeeds, the return value is a handle to the module. 
//	If the function fails, the return value is NULL. To get extended error 
//	information, call GetLastError. 
//---------------------------------------------------------------------------
/**
 * LoadLibraryW関数の説明 
 * データモジュール化を行う関数です（引数ユニコード）\n
 *
 * @param LPCWSTR lpLibFileName \n
 *         I:データモジュール化するファイル名
 *
 * @return HINSTANCE  NULL以外:正常終了	NULL:異常終了
 *
 * @see 
 *
 * @note 2006.06.19 [NSV670]リソースのデータモジュール化
*/
HINSTANCE	LoadLibraryW(LPCWSTR lpLibFileName)
{
	char szLibFile[256] = {0};
	
	PEMU_HANDLE pHandle = (PEMU_HANDLE)CreateNamedHandle(szLibFile, WEM_HT_FILE);
	return( (HINSTANCE)pHandle );
}

#endif
