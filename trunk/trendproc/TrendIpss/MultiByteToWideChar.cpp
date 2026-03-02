// @(h) MultiByteToWideChar.c  SAKAUE_2000_09_30 終端NULLも文字列長にカウントするため+1する
// @(h) MultiByteToWideChar.c  SAKAUE_2000_09_04 第６引数に0を指定された場合の処理を追加
// @(h) MultiByteToWideChar.c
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
#include <winemu.h>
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
//	lpDefaultChar		address of default for unmappable characters 
//	lpUsedDefaultChar	address of flag set when default char. used 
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
int MultiByteToWideChar(UINT     CodePage,
					    DWORD    dwFlags,
					    LPCSTR   lpMultiByteStr,
					    int      cchMultiByte,
					    LPWSTR   lpWideCharStr,
					    int      cchWideChar)
{
	int		nBytes = 0;
	int		i;						// ループカウンタ
	BYTE 	*lpMB = (BYTE *)lpMultiByteStr;
	LPWSTR	lpWC = lpWideCharStr;
	wchar_t	wctTemp;

	ASSERT(lpMB != NULL);

	if( cchMultiByte < 0 ) {
		// [SAKAUE_2000_09_04]
		// [第６引数cchWideCharに0が指定された場合コピーに必要な文字数を返す仕様を追加]
		// [Start]
		if(cchWideChar <= 0){
			/// 半角ｺｰﾄﾞのみ
			for( ; *lpMB != '\0'; lpMB++ ) {
				nBytes += 1;
			}
			// [SAKAUE_2000_09_30]
			// [終端NULLも文字列長にカウントするため+1する]
			nBytes +=1;
		} else {
			for( ; *lpMB != '\0'; lpMB++ ) {
				/// WideChar文字数の確認
				if( (nBytes+1) > cchWideChar ) {
					break;
				}
				// 半角・英数コードのみ対応
				(void)mbtowc( &wctTemp, (char *)lpMB, 1 );
				*lpWC = (WCHAR)wctTemp;
				lpWC++;
				nBytes += 1;
			}

			/// 終端(ヌル)文字の付加
			if( (nBytes+1) <= cchWideChar ) {
				*lpWC = '\0';
			}
		}
		// [End]
	}
	else/*if( ccMultiByte >= 0 )*/{
		for( i = 0 ; i < cchMultiByte && *lpMB != '\0' ; i++ ) {
			/// WideChar文字数の確認
			if( (nBytes+1) > cchWideChar ) {
				break;
			}
			// 半角英数のみ対応
			(void)mbtowc( &wctTemp, (char *)lpMB, 1 );
			*lpWC = (WCHAR)wctTemp;
			lpMB++;
			lpWC++;
			nBytes += 1;
		}

		/// 終端(ヌル)文字の付加
		if( (nBytes+1) <= cchWideChar ) {
			*lpWC = '\0';
		}
	}

	return( nBytes );
}

