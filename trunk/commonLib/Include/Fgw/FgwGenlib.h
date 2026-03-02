/*
 *	(c) Copyright OMRON Corporation 1998,2003
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwGenlib_h_
#define _FGW_FgwGenlib_h_

#pragma message(__FILE__)

#include <stdlib.h>
#include <errno.h>

#include <Fgw/FgwConfig.h>
#include <Fgw/FgwGenericType.h>

#ifdef __cplusplus
extern "C" {
#endif

//----------------------------------------------------------------------
#if (!defined(cFgwPlatform_Windows)) && (!defined(cFgwPlatform_WCE))
#define LocalAlloc(x,y)	calloc(1, (y))
#define LocalFree(x)	free(x)
#define ZeroMemory(p,s)	memset(p, 0, s)
#define CopyMemory(d, s, l )	memcpy( d, s, l)

#define _tcscpy(a,b) strcpy((char*)a,(const char*)b)
#define _tcsncpy(a,b,c)	strncpy(a,b,c)
#define _tcsclen(a)	strlen(a)
#define _stscanf	sscanf
#endif //(!defined(cFgwPlatform_Windows)) && (!defined(cFgwPlatform_WCE))
//----------------------------------------------------------------------
//==================================================
//	Fgw_atexit: Termination procedure support
//==================================================
//-----------------------------------
//	Fgw_atexit:
//		CAUTION: This function isn't THREAD SAFE.
//-----------------------------------
int EXPORT Fgw_atexit(
	tExitProc proc
	);
//==================================================
// FgwString_cutHeadAndTailSpace
//   SP|TAB CHARs NULL-> CHARs NULL
//	 return value: string - non-space string pointer
//	               NULL - consisted only space
//==================================================
char* FgwString_cutHeadAndTailSpace(
	LPCTSTR string
	);
//==================================================
//	FgwStringToNumeric
//==================================================
BOOL FgwStringToNumeric(
	LPSTR string,
	int *numeric,
	int base
	);
//==================================================
// FgwStringToUnsignedNumeric
//==================================================
BOOL FgwStringToUnsingedNumeric(
	LPSTR string,
	unsigned long *numeric,
	int base
	);
//==================================================
// FgwString_cutHeadSpace
//   SP|TAB CHARs NULL-> CHARs NULL
//	 return value: string - non-space string pointer
//	               NULL - consisted only space
//==================================================
char* FgwString_cutHeadSpace(
	LPCTSTR string
	);
//==================================================
// FgwString_cutTailSpace
//   SP|TAB CHARs NULL-> CHARs NULL
//	 return value: string - non-space string pointer
//	               NULL - consisted only space
//==================================================
char* FgwString_cutTailSpace(
	LPCTSTR string
	);
//==================================================
// FgwStringToXfrData
// convert string FINS data to byte data
// e.g. "0501" -> 0x05, 0x01
//==================================================
int FgwStringToXfrData(
	LPSTR dataStr,
	BYTE* data,
	DWORD dataSize
	);
//==================================================
//	FgwString_XfrDataToString
// convert byte FINS data to String
// e.g. 0x05, 0x01 -> "0501" 
//==================================================
int FgwString_XfrDataToString(
	BYTE* data,
	DWORD dataSize,
	LPSTR dataStr,
	DWORD dataStrSize
	);
//-----------------------------------------------------------
//-----------------------------------------------------------
char* FgwString_getBaseName(
	char* string,
	char* separators
	);
//-----------------------------------------------------------
// convertIntelDwordToNbDword
//-----------------------------------------------------------
DWORD convertIntelDwordToNbDword(
	DWORD intelDword
	);

//(((((((((((((((((((((((((((((((((((((((((((((((((((((((((
#ifdef __cplusplus
};
#endif

#endif //_FGW_FgwGenlib_h_
