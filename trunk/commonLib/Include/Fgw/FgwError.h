//
//	(c) Copyright OMRON Corporation 2000
//	All Rights Reserved

// FgwError
//	General perpose error recorder
//
//	2000.3.20 : Y.Nishiyama 
//
#ifndef _FgwError_h_
#define _FgwError_h_
//===================================
//	IMPORTS
//===================================
#include <errno.h>
#include <Fgw/FgwGenericType.h>
//===================================
#ifdef __cplusplus
extern "C" {
#endif
//===================================
//	CLASS
//===================================
#pragma pack(1)

enum 
{
	eFgwErrorType_None = 0,		//no error assigned
	eFgwErrorType_OS = 1,		//OS error
	eFgwErrorType_Gen = 2,		//FgwGen error
	eFgwErrorType_Scm = 3,		//FgwScm errror
	eFgwErrorType_Msg = 4,		//FgwMsg error
	eFgwErrorType_EvtMem = 5,	//EvtMem error
	eFgwErrorType_Fins = 6,		//FINS protocol error
	eFgwErrorType_Journal = 7,	//FgwJournal error
	eFgwErrorType_Basic = 100,	//BASIC Language error
	eFgwErrorType_End
};
typedef short tFgwErrorType;
//---------------------------
struct  _tagFgwErrorCode;
typedef DWORD (* tFgwErrorDecoder)(
				struct _tagFgwErrorCode* code,
				LPTSTR buffer, 
				DWORD bufferSize
				);
//---------------------------
typedef struct _tagFgwErrorCode
{
	tFgwErrorType type;
	DWORD code;
	LPTSTR file;
	DWORD line;
	tFgwErrorDecoder decoder;
} tFgwErrorCode, *pFgwErrorCode;
//---------------------------
typedef struct 
{
	WORD size;
	WORD numErrors;
	tFgwErrorCode errors/*[]*/;
} tFgwErrorStack, *pFgwErrorStack;

#pragma pack()
//===================================
//	METHODS
//===================================
//--------------------------------
//
//--------------------------------
pFgwErrorStack FgwErrorStack_new(
	DWORD size
	);
//--------------------------------
//
//--------------------------------
void FgwErrorStack_delete(
	pFgwErrorStack stack
	);
//--------------------------------
//
//--------------------------------
void FgwErrorStack_clear(
	pFgwErrorStack stack
	);
//--------------------------------
//
//--------------------------------
void FgwErrorStack_push(
	pFgwErrorStack stack,
	tFgwErrorType type,
	DWORD code,
#ifdef NB_V1
	char* file,
#else
	LPTSTR file,
#endif
	DWORD line,
	tFgwErrorDecoder decoder
	);
//--------------------------------
//
//--------------------------------
DWORD FgwErrorDecoder_os(
	pFgwErrorCode code,
	LPTSTR buffer,
	DWORD bufferSize
	);
//--------------------------------
//
//--------------------------------
DWORD FgwErrorDecoder_default(
	pFgwErrorCode code,
	LPTSTR buffer,
	DWORD bufferSize
	);
//--------------------------------
//
//--------------------------------
BOOL FgwErrorStack_decode(
	pFgwErrorStack stack,
	DWORD index,
	LPSTR buffer,
	DWORD bufferSize
	);
//====================================================
//	Global Variable
//====================================================
extern pFgwErrorStack gFgwError;
//--------------------------------
//
//--------------------------------
void FgwError_new();
//--------------------------------
//
//--------------------------------
void FgwError_delete();
//--------------------------------
//
//--------------------------------
BOOL FgwError_setStackSize(
	DWORD size
	);
//--------------------------------
//
//--------------------------------
void FgwError_clear(
	);
//--------------------------------
//
//--------------------------------
void FgwError_push(
	tFgwErrorType type,
	DWORD code,
	LPTSTR file,
	DWORD line,
	tFgwErrorDecoder decoder
	);
//--------------------------------
//
//--------------------------------
BOOL FgwError_decode(
	DWORD index,
	LPSTR buffer,
	DWORD bufferSize
	);
//--------------------------------------------------
DWORD FgwError_getLastError();
//--------------------------------------------------
void FgwError_setLastError(
	DWORD errorCode
	);

void FgwError_simpleDisplayStack(
	void
	);
//===================================
//	UTILITY MACROS
//===================================
#define mFgwErrorStack_push( stack, type, code, decoder )	\
			FgwErrorStack_push( \
						(stack),\
						(type), \
						(code), \
						__FILE__, \
						__LINE__, \
						(decoder) \
						)
#define mFgwErrorStack_pushOsError( stack )	\
			mFgwErrorStack_push( \
						(stack),\
						eFgwErrorType_OS, \
						errno, \
						FgwErrorDecoder_os \
						)
#define mFgwError_pushOsError()	mFgwErrorStack_pushOsError(gFgwError)
#define mFgwError_pushPoint()	\
			mFgwErrorStack_push(\
							gFgwError,\
							eFgwErrorType_None,\
							0,\
							NULL\
							)

#if (!defined(cFgwPlatformm_Windows)) && (!defined(cFgwPlatform_WCE))
#define SetLastError(errorCode)	FgwError_setLastError(errorCode)
#define GetLasstError(errorCode)	FgwError_getLastError()
#endif	//(!defined(cFgwPlatformm_Windows)) && (!defined(cFgwPlatform_WCE))
//===================================
#ifdef __cplusplus
};
#endif	//__cplusplus
#endif	//_FgwError_h_
