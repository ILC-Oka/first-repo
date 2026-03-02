/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _FgwLog_h_
#define _FgwLog_h_

#include <stdarg.h>
#include <stdio.h>
#include <syslog.h>

#include <Fgw/FgwGenericType.h>

#ifdef __cplusplus
extern "C" {
#endif

#define cFGWLOG_MAXSTORENAME	30
#define cFGWLOG_MAXAPPNAME	30
#define cFGWLOG_MSGTERMINATE  ((DWORD)0xFFFFFFFF)

//#pragma pack(1)
typedef struct _tagFgwLogMessageForm
{
	DWORD id;
	//LPCTSTR* form;
	LPCTSTR form;
} tFgwLogMessageForm, *pFgwLogMessageForm;

//#pragma pack()

//------------------------------------------------
//------------------------------------------------
HANDLE FgwLog_open(
	const char* store,
	const char* appName
	);
//------------------------------------------------
//------------------------------------------------
VOID FgwLog_close(
	HANDLE hLog
	);
//------------------------------------------------
//------------------------------------------------
BOOL FgwLog_report(
	HANDLE hLog,
	BYTE type,
	DWORD id,
	pFgwLogMessageForm messageForms,
	void* rawData,
	size_t rawDataByteSize,
	...
	);
//------------------------------------------------
//------------------------------------------------
EXPORT BOOL FgwLog_reportSimple(
	const char* store,
	const char* appName,
	BYTE type,
	DWORD id,
	pFgwLogMessageForm messageForms,
	void* rawData,				//Not Avialable, reserved
	size_t rawDataByteSize,		//Not Avialable, reserved
	...
	);
//------------------------------------------------
//------------------------------------------------
EXPORT BOOL FgwLog_reportSQ(
	const char* appName,
	BYTE type,
	DWORD id,
	pFgwLogMessageForm messageForms,
	...
	);
//------------------------------------------------
//------------------------------------------------
BOOL FgwLog_reportExtension(
	HANDLE hLog,
	BYTE type,
	DWORD id,
	LPTSTR message,
	void* rawData,
	size_t rawDataByteSize
	);
//------------------------------------------------
//------------------------------------------------
BOOL FgwLog_reportExtQ(
	HANDLE hLog,
	BYTE type,
	DWORD id,
	LPTSTR message
	);
//------------------------------------------------
//------------------------------------------------
LPCTSTR FgwLog_getStoreName(
	HANDLE hLog
	);
//------------------------------------------------
//------------------------------------------------
LPCTSTR FgwLog_getAppName(
	HANDLE hLog
	);



#ifdef __cplusplus
};
#endif
#endif //_FgwLog_h_
