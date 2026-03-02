// @(h) lstrcmpiW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// lstrcmpi 
//	This function compares two character strings. 
//	The comparison is not case sensitive. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	lpString1		address of first string 
//	lpString2		address of second string 
//Return Values
//	If the function succeeds and the string pointed to by lpString1 is less 
//	than the string pointed to by lpString2, the return value is negative; 
//	if the string pointed to by lpString1 is greater than the string pointed 
//	to by lpString2, it is positive. If the strings are equal, the return 
//	value is zero. 
//---------------------------------------------------------------------------
int	lstrcmpiW(LPCWSTR lpString1, LPCWSTR lpString2)
{
	return wcscasecmp( lpString1, lpString2 );
}

#ifndef _LINUX
/**
* 文字列を小文字、大文字の区別なく比較する関数です。
*
* @param	 LPCSTR 	lpString1 		I:比較文字列
* @param	 LPCSTR		lpString2	 	I:比較文字列
*
* @return	int 0  ：文字列一致<BR>
*				0 <：lpString1はlpString2より小さい<BR>
* 				0 >：lpString2はlpString1より小さい<BR>
*
* @note		[NSV800] 性能改善 IPSSDispImageFileで使用するため新規作成
*/
int	stricmp(LPCSTR lpString1, LPCSTR lpString2)
{
	int		nResult = 1;
	CHAR	cS1, cS2;

	ASSERT((lpString1 != NULL) && (lpString2 != NULL));

	for( ; ; lpString1++, lpString2++ ) {
		cS1 = *lpString1;
		if( isalpha( (int)cS1 ) )	cS1 = (CHAR)toupper( (int)cS1 );
		cS2 = *lpString2;
		if( isalpha( (int)cS2 ) )	cS2 = (CHAR)toupper( (int)cS2 );

		if(      cS1 == '\0' ) {
			if(  cS2 == '\0' ) {
				nResult = 0;
				break;
			}
			else {
				nResult = strlen( lpString2 )*-1;
				break;
			}
		}
		else if( cS2 == '\0' ) {
			nResult = strlen( lpString1 );
			break;
		}
		else if( cS1 != cS2 ) {
			nResult = (int)(cS1 - cS2);
			break;
		}
		else {
			nResult++;
		}
	}

	return( nResult );
}
#endif

