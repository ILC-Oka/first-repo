/*
 *	Copyright (c) 1995,96-2000 OMRON Corporation.
 *	All rights reserved.
 */

#ifndef _FGWERROR_H_
#define _FGWERROR_H_

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

#include <Fgw/FgwError.h>
#include <Fgw/FgwMsgErrorId.h>


//Max error message size
#define GW_MAX_ERROR_MESSAGE			128

/*
 * Error code consisted 32 bits.
 * On Windows, bit 29th defined for application specific.
 * FGW use this bit for preventing conflict the system errors
 */
#define C_APPLICATION_ERROR_BIT			(0x20000000)
#define mToFgwCode(n)					((n) | C_APPLICATION_ERROR_BIT)
#define mToResourceID(n)				((n) & ~C_APPLICATION_ERROR_BIT)
#define mTestFgwCode(n)					(((n) & C_APPLICATION_ERROR_BIT) != 0)

//-------------------------------------------------------------------
#define GW_ERROR_SUCCESS				0

//-------------------------------------------------------------------
/*
 * General Error
 */
// Cannot change the version
#define GW_ERROR_VERSION_ALREADY_LOCKED	mToFgwCode(IDS_VERSION_ALREADY_LOCKED)
// Cannot execute: unsupported version specified
#define GW_ERROR_NOT_SUPPORTED_VERSION	mToFgwCode(IDS_NOT_SUPPORTED_VERSION)
// Unsupported service
#define GW_ERROR_NOT_SUPPORTED 			mToFgwCode(IDS_NOT_SUPPORTED)
// Invalid network handle
#define GW_ERROR_INVALID_HANDLE			mToFgwCode(IDS_INVALID_HANDLE)
// Cannot execute: insufficient memory
#define GW_ERROR_NOT_ENOUGH_MEMORY		mToFgwCode(IDS_NOT_ENOUGH_MEMORY)
// Unexpected error: shared memory mutex wait failure
#define GW_ERROR_WAIT_MUTEX_FAILED		mToFgwCode(IDS_WAIT_MUTEX_FAILED)
// Unexpected error: Unexpected error
#define GW_ERROR_UNEXPECTED_FAILED		mToFgwCode(IDS_UNEXPECTED_FAILED)
// Allocated buffer is too small
#define GW_ERROR_INVALID_BUFFER			mToFgwCode(IDS_INVALID_BUFFER)


//-------------------------------------------------------------------
/*
 *	initializing error
 */
//Unexpected error: shared memory map failure
#define GW_ERROR_MEMORY_MAPPING			mToFgwCode(IDS_MEMORY_MAPPING)
//Object name is too long
#define GW_ERROR_NAME_TOO_LONG			mToFgwCode(IDS_NAME_TOO_LONG)
//Unexpected error: shared memory initialization failure
#define GW_ERROR_MEMORY_INITIALIZE_FAILED	mToFgwCode(IDS_MEMORY_INITIALIZE_FAILED)
//Unexpected error: shared memory attach failure
#define GW_ERROR_MEMORY_ATTACH_FAILED	mToFgwCode(IDS_MEMORY_ATTACH_FAILED)

/*
 * 
 */
//Invalid window handle
#define GW_ERROR_INVALID_HWND			mToFgwCode(IDS_INVALID_HWND)
//Invalid Windows message
#define GW_ERROR_INVALID_MESSAGE		mToFgwCode(IDS_INVALID_MESSAGE)
//PostMessage thread startup failure
#define GW_ERROR_RAISE_RETRY_THREAD		mToFgwCode(IDS_RAISE_RETRY_THREAD)
//Duplicate message set
#define GW_ERROR_DOUBLE_SET_MESSAGE		mToFgwCode(IDS_DOUBLE_SET_MESSAGE)
//-------------------------------------------------------------------
/*
 *
 */
//Unit ID already exists
#define GW_ERROR_ENTRY_ALREADY_EXISTS	mToFgwCode(IDS_ENTRY_ALREADY_EXISTS)
//All handles used
#define GW_ERROR_NO_MORE_HANDLE			mToFgwCode(IDS_NO_MORE_HANDLE)
//Too many units
#define GW_ERROR_NO_MORE_ENTRY_UNITS	mToFgwCode(IDS_NO_MORE_ENTRY_UNITS)

//-------------------------------------------------------------------
/*
 *
 */
//Unused unit address release failure
#define GW_ERROR_DETACH_FREE_UNIT		mToFgwCode(IDS_DETACH_FREE_UNIT)

//-------------------------------------------------------------------
/*
 * sendData error
 */
//Invalid FINS header SID
#define GW_ERROR_ILLEGAL_SID			mToFgwCode(IDS_ILLEGAL_SID)
//Cannot make a response header: message received was a response
#define GW_ERROR_NO_RESPOND				mToFgwCode(IDS_NO_RESPOND)
//Invalid FINS header
#define GW_ERROR_INVALID_FINS_HEADER	mToFgwCode(IDS_INVALID_FINS_HEADER)
//Cannot make a response header: message received does not require a response
#define GW_ERROR_NOT_NEED_ACK			mToFgwCode(IDS_NOT_NEED_ACK)
//Data is too long
#define GW_ERROR_DATA_SIZE_TOO_LONG		mToFgwCode(IDS_DATA_SIZE_TOO_LONG)
// Network busy: internal buffer full
#define GW_ERROR_NETWORK_BUSY			mToFgwCode(IDS_NETWORK_BUSY)
//Routing table error: cannot find destination network
#define GW_ERROR_BAD_NETPATH			mToFgwCode(IDS_BAD_NETPATH)
//Invalid routing table
#define GW_ERROR_ROUTE_ILLOGICAL		mToFgwCode(IDS_ROUTE_ILLOGICAL)
//GCT set limit exceeded
#define GW_ERROR_CONSUME_GCT			mToFgwCode(IDS_CONSUME_GCT)
//Cannot make a response header: message received was a response
#define GW_ERROR_NO_RESPOND				mToFgwCode(IDS_NO_RESPOND)
//Peer unit does not exist
#define GW_ERROR_NO_PEER_UNIT			mToFgwCode(IDS_NO_PEER_UNIT)
//Unexpected error: data send notification failure
#define GW_ERROR_SEND_INFORM_FAILED		mToFgwCode(IDS_SEND_INFORM_FAILED)
//Message post failure
#define GW_ERROR_POST_MESSAGE_FAILED	mToFgwCode(IDS_POST_MESSAGE_FAILED)

//Unexpected error: event object create failure
#define GW_ERROR_EVENT_CREATE_FAILED	mToFgwCode(IDS_EVENT_CREATE_FAILED)
//Unexpected error: receive queue list object create failure
#define GW_ERROR_LIST_CREATE_FAILED		mToFgwCode(IDS_LIST_CREATE_FAILED)

//-------------------------------------------------------------------
/*
 * receiveData error
 */
//Receive buffer overflow error
#define GW_ERROR_BUFFER_OVERFLOW		mToFgwCode(IDS_BUFFER_OVERFLOW)
/*Receive timeout error*/
#define GW_ERROR_RECEIVE_TIMEOUT		mToFgwCode(IDS_RECEIVE_TIMEOUT)
//Unexpected error: receive data wait aborted due to other process failure
#define GW_ERROR_WAIT_ABANDONED			mToFgwCode(IDS_WAIT_ABANDONED)
//Receive data wait timeout
#define GW_ERROR_RECEIVE_WAIT_FAILED	mToFgwCode(IDS_RECEIVE_WAIT_FAILED)
//Unexpected error: data notification received, but data  not received
#define GW_ERROR_NO_RECEIVE_DATA		mToFgwCode(IDS_NO_RECEIVE_DATA)

//-------------------------------------------------------------------
// QNX error
//-------------------------------------------------------------------
#define GW_ERROR_SHMEM_UNLOCK 			mToFgwCode(IDS_SHMEM_UNLOCK_FAILED)
#define GW_ERROR_TIMER_CREATE 			mToFgwCode(IDS_TIMER_CREATE_FAILED)

/*
 * detail error information about source code
 */
typedef struct _LastErrorLog {
	LPCSTR 		lpszSourceFile;
	LPCSTR		lpszModifiedDate;
	LPCSTR		lpszModifiedTime;
	UINT		dwLineNumber;
} ERROR_DETAIL, *PERROR_DETAIL;


/*
******************************************************************************
 	P R O T O T Y P E S
******************************************************************************
*/

#if 0
#ifdef	_EXPORT_FINSGETWAY_ERROR_
#define _EXPORT	__declspec(dllexport)
#define _EXTERN
#else
#define _EXPORT	__declspec(dllimport)
#define _EXTERN	extern
#endif 
#endif //0

#define _EXPORT

#if 0
//index of thread local storage
_EXTERN DWORD	g_dwTlsIndex;
#endif //0

/*
;-----------------------------------------------------------------------------
; FGW_THIS_FILE()
;
; DESCRIPTION:	for debug: store the file name on internal code
; ENTRY:		void
; EXIT:			void
;=============================================================================
*/
#ifdef _LAST_ERROR_DETAIL_

#define THIS_FILE_INFORMATION(file, date, time) \
						static const char _g_szThisFileName[] = file; \
						static const char _g_szDate[] = date; \
						static const char _g_szTime[] = time;

#else

#define THIS_FILE_INFORMATION(file, date, time) /*nothing*/

#endif //_LAST_ERROR_DETAIL_

/*
;-----------------------------------------------------------------------------
; Fins_setLastError()
;
; DESCRIPTION: set the errorcod
; ENTRY:		hNet:	network handle
; EXIT:			void
;=============================================================================
*/
#ifdef _LAST_ERROR_DETAIL_

#define Fins_setLastError(dwCode)	\
			{{ \
				PERROR_DETAIL pDetail = (PERROR_DETAIL)TlsGetValue(g_dwTlsIndex); \
				if(pDetail != NULL) { \
					pDetail->lpszSourceFile = _g_szThisFileName;\
					pDetail->lpszModifiedDate = _g_szDate;\
					pDetail->lpszModifiedTime = _g_szTime;\
					pDetail->dwLineNumber = __LINE__;\
				} \
			} \
			SetLastError(dwCode);}
#else

#ifndef QNX
#define Fins_setLastError(dwCode)		SetLastError(dwCode)
#else //ifndef QNX
#define Fins_setLastError(dwCode)		FgwError_setLastError(dwCode)
#endif //ifndef QNX

#endif //_LAST_ERROR_DETAIL_
/*
;-----------------------------------------------------------------------------
; Fins_getLastError()
;
; DESCRIPTION:	get the error code
; ENTRY:		void
; EXIT:			void
;=============================================================================
*/
#ifndef QNX
#define Fins_getLastError()				GetLastError() 
#else //ifndef QNX
#define Fins_getLastError()				FgwError_getLastError() 
#endif //ifndef QNX

#if 0
//#ifndef QNX
/*
;-----------------------------------------------------------------------------
; Fins_getLastErrorMessage()
;
; DESCRIPTION:	get the error message on FGW
;
; ENTRY:		dwErrorCode:		error code by GetLastError()
;				lpszErrorMessage:	buffer for error message
;				dwSize:				size of buffer
;
; EXIT:			TRUE - success, FALSE-failure
;=============================================================================
*/
_EXPORT  BOOL WINAPI Fins_getLastErrorMessage(
							DWORD	dwCode, 
							LPSTR	lpszErrorMessage, 
							DWORD	dwSize);
/*
;-----------------------------------------------------------------------------
; Fins_printLastErrorMessage()
;
; DESCRIPTION:	display error message on FGW
; ENTRY:		void
; EXIT:			TRUE/FALSE
;=============================================================================
*/

_EXPORT  BOOL WINAPI Fins_printLastErrorMessage(VOID); 

/*
;-----------------------------------------------------------------------------
; Debug_printLastErrorMessage()
;
; DESCRIPTION:	display the error cause on FGW
; ENTRY:		hNet:	network handle
; EXIT:			TRUE/FALSE
;=============================================================================
*/
_EXPORT  BOOL WINAPI Debug_printLastErrorMessage(VOID);
#endif //ifndef QNX
 

//===================================
//	UTILITY MACROS
//===================================
#define mFgwError_pushMsgError( code )	\
			mFgwErrorStack_push( \
						gFgwError,\
						eFgwErrorType_Msg, \
						code, \
						NULL \
						)


#undef _EXTERN
#undef _EXPORT

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif	//_FGWERROR_H_
