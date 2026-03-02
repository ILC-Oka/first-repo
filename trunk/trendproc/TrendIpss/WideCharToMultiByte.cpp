// @(h) WideCharToMultiByte.c  [SAKAUE_2000_10_02 文字列長が偶数の場合はさらに1バイトヌルを付加する]
// @(h) WideCharToMultiByte.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// WideCharToMultiByte 
//	The function maps a wide-character string to a new character string. 
//	The new character string is not necessarily from a multibyte character set. 
//===========================================================================
/*
#include "nsbs.h"
#include <errno.h>
#include <ctype.h>
#include <stdlib.h>

#include "windows.h"
*/
#include "TrendCommonInclude.h"
//---------------------------------------------------------------------------
//Parameters
//	CodePage			code page (Not support)
//	dwFlags				performance and mapping flags (Not support)
//	lpWideCharStr		address of wide-character string 
//	cchWideChar			number of characters in string 
//	lpMultiByteStr		address of buffer for new string 
//	cchMultiByte		size of buffer 
//	lpDefaultChar		address of default for unmappable characters (Not support)
//	lpUsedDefaultChar	address of flag set when default char. used (Not support)
//Return Values
//	If the function succeeds, and cchMultiByte is nonzero, 
//	the return value is the number of bytes written to the buffer pointed to 
//	by lpMultiByteStr. 
//	If the function succeeds, and cchMultiByte is zero, the return value is 
//	the required size, in bytes, for a buffer that can receive the translated string. 
//	If the function fails, the return value is zero. To get extended error 
//	information, call GetLastError. GetLastError may return one of the following 
//	error codes: 
//
//	ERROR_INSUFFICIENT_BUFFER
//	ERROR_INVALID_FLAGS
//	ERROR_INVALID_PARAMETER 
//---------------------------------------------------------------------------
int	WideCharToMultiByte(UINT	CodePage,
						DWORD	dwFlags,
						LPCWSTR	lpWideCharStr, 
						int		cchWideChar,
						LPSTR	lpMultiByteStr, 
						int		cchMultiByte,
						LPCSTR	lpDefaultChar, 
						LPBOOL	lpUsedDefaultChar)
{
	int		nBytes = 0;
	int		i;						// ループカウンタ
	LPSTR	lpMB = lpMultiByteStr;
	LPCWSTR	lpWC = lpWideCharStr;
	wchar_t	wctTemp;
	USHORT	usHigh;
	USHORT	usLow;
	WORD	wTemp;

	ASSERT(lpWC != NULL);

	if( cchWideChar < 0 ) {
		for( ; *lpWC != '\0'; lpWC++ ) {
			/// MultiByte文字数の確認
			if( (nBytes+(sizeof(CHAR)*2)) > cchMultiByte ) {
				break;
			}
			///
			usHigh = ((*lpWC)>>8)&0xFF;
			usLow  = ((*lpWC)   )&0xFF;

			/// 半角英数コードのみ
			if ( (usHigh==0) ){
				wTemp = usLow;
			} else {
				wTemp = 0x00;
			}
#ifdef CPU_BIGEND
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+0);
				*lpMB++ = *((LPSTR)&wTemp+1);
				nBytes += 2;
			}
#else
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+1);
				*lpMB++ = *((LPSTR)&wTemp+0);
				nBytes += 2;
			}
#endif /* CPU_BIGEND */

		}
		/// 終端(ヌル)文字の付加
		if( (nBytes+1) <= cchMultiByte ) { /* [+1]はNULLコード設定分 */
			*lpMB = '\0';
			// [SAKAUE_2000_10_02]
			// [文字列長が偶数の場合はさらに1バイトヌルを付加する]
			if( (nBytes%2) == 0 && (nBytes+2) <= cchMultiByte ) { /* [+2]はNULLコード設定分 */
				*(lpMB+1) = '\0';
			}
		}
	}
	else/*if( cchWideChar >= 0 )*/{
		for( i = 0; i < cchWideChar && *lpWC != '\0' ; i++ ) {
			/// MultiByte文字数の確認
			if( (nBytes+1) > cchMultiByte ) {
				break;
			}

			///
			usHigh = ((*lpWC)>>8)&0xFF;
			usLow  = ((*lpWC)   )&0xFF;
			/// 半角英数コードのみ
			if ( (usHigh==0) ){
				wTemp = usLow;
			} else {
				wTemp = 0x00;
			}
#ifdef CPU_BIGEND
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+0);
				*lpMB++ = *((LPSTR)&wTemp+1);
				nBytes += 2;
			}
#else
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+1);
				*lpMB++ = *((LPSTR)&wTemp+0);
				nBytes += 2;
			}
#endif /* CPU_BIGEND */

			lpWC++;
		}
		/// 終端(ヌル)文字の付加
		if( (nBytes+1) <= cchMultiByte ) {
			*lpMB = '\0';
		}
	}

	return( nBytes );
}

