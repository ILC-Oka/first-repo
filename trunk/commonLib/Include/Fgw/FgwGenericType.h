/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifndef _FgwGenericType_h_
#define _FgwGenericType_h_

#pragma message(__FILE__)
//#include <Fgw/FgwConfig.h>
#include <Fgw/FgwConfig.h>
//#include "maui_dummy.h"

#if defined(cFgwPlatform_Windows) || defined(cFgwPlatform_WCE)
#include <windows.h>
#endif

#if defined(cFgwPlatform_QNX) || defined(cFgwPlatform_Linux)
#include <unistd.h>
#endif //defined(cFgwPlatform_QNX)||defined(cFgwPlatform_Linux)

#include <limits.h>
//#pragma pack(1)
//--------------------------------------
// C language keyword
//--------------------------------------
#if (!defined(cFgwPlatform_Windows)) && (!defined(cFgwPlatform_WCE))
#define CONST const
#endif
//--------------------------------------
// math macros
//--------------------------------------
#ifndef NB_V1
#ifdef cFgwPlatform_Linux
#ifndef max
#define max(a,b) ((a) > (b) ? (a) : (b))
#endif
#ifndef min
#define min(a,b) ((a) < (b) ? (a) : (b))
#endif
#endif
#endif
//--------------------------------------
// BYTE/WORD/DWORD
//--------------------------------------
#if (!defined(cFgwPlatform_Windows)) && (!defined(cFgwPlatform_WCE))
typedef unsigned long DWORD;
typedef DWORD* PDWORD;
typedef unsigned short WORD;
typedef WORD* PWORD;
typedef unsigned char BYTE;
typedef unsigned short USHORT;
typedef unsigned int UINT;
//typedef int INT;
typedef INT* PINT;
#else
typedef int		pid_t;
#endif
#if defined(cFgwPlatform_Linux)
typedef unsigned int uint_t;
#endif //Linux
//--------------------------------------
// HANDLE/VOID
//--------------------------------------
#if (!defined(cFgwPlatform_Windows)) && (!defined(cFgwPlatform_WCE))
typedef void* HANDLE;
//typedef void VOID;
typedef VOID* LPVOID;
typedef LPVOID PVOID;
typedef HANDLE HLOCAL;
#endif
//--------------------------------------
// WINAPI
//--------------------------------------
#if (!defined(cFgwPlatform_Windows))
#define WINAPI
#define ERROR_SUCCESS			(0)
#endif
//--------------------------------------
//BOOL/BOOLEAN
//--------------------------------------
#if defined(cFgwPlatform_QNX)||defined(cFgwPlatform_Linux)
#ifndef TRUE
#define TRUE 1
#endif //ifndef TRUE
#ifndef FALSE
#define FALSE 0
#endif //ifndef FALSE
//typedef BYTE BOOL;
//typedef BYTE BOOLEAN;
typedef BOOLEAN* PBOOLEAN;
#endif //defined(cFgwPlatform_QNX)
//--------------------------------------
//STRING MANIPULATION
//
#if defined(cFgwPlatform_QNX)||defined(cFgwPlatform_Linux)
typedef char* LPSTR;
typedef LPSTR LPCSTR;
//typedef LPSTR LPTSTR;
typedef LPTSTR LPCTSTR;
typedef char* PCHAR;
//typedef char TCHAR;
#endif //defined(cFgwPlatform_QNX)
//--------------------------------------
//METHOD PUBLISHING
//--------------------------------------
#if defined(cFgwPlatform_QNX)||defined(cFgwPlatform_Linux)
#define EXPORT
#endif //defined(cFgwPlatform_QNX)
//--------------------------------------
//Termination procedure support
//--------------------------------------
typedef void (*tExitProc)(void);
#if defined(cFgwPlatform_QNX) || defined(cFgwPlatform_Linux)
typedef void (*tFgwLibMgrOnInit)(void);
typedef void (*tFgwLibMgrOnQuit)(void);
typedef void (*tFgwLibMgrOnCommand)(__pid_t, void* v);
typedef void (*tFgwLibMgrOnProcDeath)(__pid_t);
#endif //defined(cFgwPlatform_QNX)

//--------------------------------------
//WORD manipulation
//--------------------------------------
#define MAKEWORD(a, b)      ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#define MAKELONG(a, b)      ((LONG)(((WORD)(a)) | ((DWORD)((WORD)(b))) << 16))
#define LOWORD(l)           ((WORD)(l))
#define HIWORD(l)           ((WORD)(((DWORD)(l) >> 16) & 0xFFFF))
#define LOBYTE(w)           ((BYTE)(w))
#define HIBYTE(w)           ((BYTE)(((WORD)(w) >> 8) & 0xFF))
#define mNetWordToIntelWord(wordValue) \
	( (LOBYTE(wordValue)<<8) | (HIBYTE(wordValue)))

//--------------------------------------
// BCD
//--------------------------------------
#define LOBCD(b)           ((BYTE)((b)&0x0F))
#define HIBCD(b)           ((BYTE)(((b) >> 4) & 0x0F))
#define mIsValidBcd(byte)	( /*((byte) >= 0x00)&&*/ (((BYTE)(byte)) <= 0x09))
#define mIsValidBcdByte(byte)	\
		( mIsValidBcd(HIBCD(byte)) && mIsValidBcd(LOBCD(byte)) )
#define mBinToBcd(hex)	((BYTE)(((_UNDER_99(hex) / 10) << 4) | ((hex) % 10)))
#define mBcdToBin(byte)	((BYTE)( (HIBCD((byte))*10) + (LOBCD((byte))) ))

#ifndef toBCD
#define toBCD(hex)	((BYTE)(((_UNDER_99(hex) / 10) << 4) | ((hex) % 10)))
#endif
#ifndef fromBCD
#define fromBCD(hex)		((((hex) >> 4) * 0x0a) + ((hex) & 0x0f))
#endif

//--------------------------------------
// Endian
//--------------------------------------
enum
{ 
	eFgwEndian_BigEndian, 
	eFgwEndian_LittleEndian, 
	eFgwEndian_Unknown 
};
//--------------------------------------
typedef int tIndex;

//--------------------------------------
#ifndef INFINITE
#define INFINITE	((DWORD)0xFFFFFFFF)
#endif /*INFINITE*/

//----- for debug -----
#if !defined(CHECKPOINT)
#define CHECKPOINT	printf("CP->%s@%d\n", __FILE__,__LINE__);
#endif //!defined(CHECKPOINT)

//#pragma pack()
#endif //_FgwGenericType_h_
