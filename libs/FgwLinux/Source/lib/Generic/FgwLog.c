/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <string.h>
#include <malloc.h>
#include <Fgw/FgwLog.h>
#include <Fgw/FgwGenericType.h>	//----- For debug.

//#pragma pack(1)
typedef struct
{
	char	store[cFGWLOG_MAXSTORENAME];
	char	appName[cFGWLOG_MAXAPPNAME];
} tFgwLogHandle, *pFgwLogHandle;
//#pragma pack()

//================================================
// IMPLEMENT
//================================================

//------------------------------------------------
//------------------------------------------------
LPCTSTR FgwLog_getStoreName(
	HANDLE hLog
	)
{
	if ( hLog == NULL )
		return NULL;
	return ((pFgwLogHandle)hLog)->store;
}
//------------------------------------------------
//------------------------------------------------
LPCTSTR FgwLog_getAppName(
	HANDLE hLog
	)
{
	if ( hLog == NULL )
		return NULL;
	return ((pFgwLogHandle)hLog)->appName;
}
//------------------------------------------------
//------------------------------------------------
HANDLE FgwLog_open(
	const char* store,
	const char* appName
	)
{
	pFgwLogHandle handle = (pFgwLogHandle)malloc(sizeof(tFgwLogHandle));
	if ( handle == NULL )
		return handle;

	handle->store[0] = handle->appName[0] = 0;

	if ( store != NULL )
		strncpy( handle->store, store, sizeof(handle->store));

	if ( appName != NULL )
		strncpy( handle->appName, appName, sizeof(handle->appName));

	return handle;
}
//------------------------------------------------
//------------------------------------------------
VOID FgwLog_close(
	HANDLE hLog
	)
{
	if ( hLog != NULL )
		free(hLog);
}
//------------------------------------------------
//------------------------------------------------
static char* _findMessageForm(
	DWORD id,
	pFgwLogMessageForm messageForms
	)
{
	if ( messageForms == NULL )
		return NULL;

	for(;;messageForms++)
	{
		if ( messageForms->id == cFGWLOG_MSGTERMINATE )
		{
			messageForms = NULL;
			return NULL;
		}

		if ( messageForms->id == id )
			return (char *)messageForms->form;
	}

	return NULL;
}
//------------------------------------------------
//------------------------------------------------
BOOL FgwLog_report(
	HANDLE hLog,
	BYTE type,
	DWORD id,
	pFgwLogMessageForm messageForms,
	void* rawData_nouse,				//Not Avialable, reserved
	size_t rawDataByteSize_nouse,		//Not Avialable, reserved
	...
	)
{
	(void)rawData_nouse;
	(void)rawDataByteSize_nouse;

	//-----------------
	// find a form
	//-----------------
	char* messageForm = _findMessageForm(id, messageForms);
	if ( messageForm != NULL )
	{
		//-----------------
		// make actual message
		//-----------------
		char actualMessage[1024];
		va_list args;

		va_start(args, rawDataByteSize_nouse);
		vsprintf( actualMessage, messageForm, args);
		va_end(args);

		//-----------------
		// call Log Method
		//-----------------
		FgwLog_reportExtQ( hLog, type, id, actualMessage);
	}else{
		FgwLog_reportExtQ( hLog, type, id, NULL);
	}

	return TRUE;
}
//------------------------------------------------
//------------------------------------------------
BOOL FgwLog_reportQ(
	HANDLE hLog,
	BYTE type,
	DWORD id,
	pFgwLogMessageForm messageForms,
	...
	)
{
	//-----------------
	// find a form
	//-----------------
	char* messageForm = _findMessageForm(id, messageForms);
	if ( messageForm != NULL )
	{
		//-----------------
		// make actual message
		//-----------------
		char actualMessage[1024];
		va_list args;

		va_start(args, messageForms);
		vsprintf( actualMessage, messageForm, args);
		va_end(args);

		//-----------------
		// call Log Method
		//-----------------
		FgwLog_reportExtQ( hLog, type, id, actualMessage);
	}else{
		FgwLog_reportExtQ( hLog, type, id, NULL);
	}

	return TRUE;
}
//------------------------------------------------
//------------------------------------------------
EXPORT BOOL FgwLog_reportSimple(
	const char* store,
	const char* appName,
	BYTE type,
	DWORD id,
	pFgwLogMessageForm messageForms,
	void* rawData_nouse,			//Not Avialable, reserved
	size_t rawDataByteSize_nouse,	//Not Avialable, reserved
	...
	)
{
	HANDLE hLog;
	char* messageForm;

	(void)rawData_nouse;
	(void)rawDataByteSize_nouse;
	
	//-----------------
	// open Log
	//-----------------
	hLog = FgwLog_open( store, appName );
	if ( hLog == NULL )
		return FALSE;

	//-----------------
	// find a form
	//-----------------
	messageForm = _findMessageForm(id, messageForms);
	if ( messageForm != NULL )
	{
		//-----------------
		// make actual message
		//-----------------
		char actualMessage[1024];
		va_list args;

		va_start(args, rawDataByteSize_nouse);
		vsprintf( actualMessage, messageForm, args);
		va_end(args);

		//-----------------
		// call Log Method
		//-----------------
		FgwLog_reportExtQ( hLog, type, id, actualMessage);
	}else{
		FgwLog_reportExtQ( hLog, type, id, NULL);
	}

	//-----------------
	// close Log
	//-----------------
	FgwLog_close(hLog);

	return TRUE;
}
//------------------------------------------------
//------------------------------------------------
EXPORT BOOL FgwLog_reportSQ(
	const char* appName,
	BYTE type,
	DWORD id,
	pFgwLogMessageForm messageForms,
	...
	)
{
	HANDLE hLog;
	char* messageForm;

	//-----------------
	// open Log
	//-----------------
	hLog = FgwLog_open( NULL, appName );
	if ( hLog == NULL )
		return FALSE;

	//-----------------
	// find a form
	//-----------------
	messageForm = _findMessageForm(id, messageForms);
	if ( messageForm != NULL )
	{
		//-----------------
		// make actual message
		//-----------------
		char actualMessage[1024];
		va_list args;

		va_start(args, messageForms);
		vsprintf(actualMessage, messageForm, args);
		va_end(args);

		//-----------------
		// call Log Method
		//-----------------
		FgwLog_reportExtQ( hLog, type, id, actualMessage);
	}else{
		FgwLog_reportExtQ( hLog, type, id, NULL);
	}

	//-----------------
	// close Log
	//-----------------
	FgwLog_close(hLog);

	return TRUE;
}

