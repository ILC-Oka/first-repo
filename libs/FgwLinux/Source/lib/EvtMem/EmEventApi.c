/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <fcntl.h>
#include <Fgw/FgwError.h>
#include "EvtMemPrivate.h"
#include "EmEvent.h"
//#include <Fgw/FgwLibClient.h>

#include "FgwLog_Em.h"

//==========================================================
//	PROTOTYPES
//==========================================================
extern BOOL EmEventPort_remove(
	pFgwEmEventSegment seg,
	pEmEventPortRec port
	);

//==========================================================
//	GLOBAL VARIABLE
//==========================================================

//----------------------------------------------------------
// 
//----------------------------------------------------------
pFgwShmemHandle FgwEmEventSegment_open()
{
	BOOL isCreate;

	return FgwShmem_new(
		cFGWEM_EVENTSEGMENTNAME,
		sizeof(tFgwEmEventSegment),
		eFgwSyncObj_Type_monitor,
		&isCreate
		);
}
//----------------------------------------------------------
// 
//----------------------------------------------------------
void FgwEmEventSegment_close(
	pFgwShmemHandle handle
	)
{
	FgwShmem_delete(handle);
}
//----------------------------------------------------------
BOOL EmEvent_getInternalAddress(
	LPCTSTR portName,
	struct sockaddr_un* sockAddr
	)
{
	memset( sockAddr, 0, sizeof(*sockAddr));
	sockAddr->sun_family = AF_UNIX;
	sprintf( 
			sockAddr->sun_path, 
			cFGWEVENT_SOCKLOCALBASEPATH "/%s", 
			portName
			);
	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
EXPORT HANDLE WINAPI Em_openEventEx(	//QNX only
	LPCTSTR	portName,
	BYTE attribute,		//enum EmEventPortAttribute
	pid_t proxy_nouse			//IF 0, auto attach on library
	)
{
	pFgwEmEventHandle handle;
	volatile pFgwEmEventSegment seg;
	struct sockaddr_un sockAddr;
	int iValue;

	(void)proxy_nouse;

	//---------------------------------
	// create Global ErrorStack
	//---------------------------------
	FgwError_new();

	//------------------------------------
	// Allocate Handle area
	//------------------------------------
	handle = (pFgwEmEventHandle)calloc( 1, sizeof(tFgwEmEventHandle));
	if ( handle == NULL )
	{
		mFgwError_pushOsError();
		FgwLog_reportSQ( "FGW-EVT", LOG_ERR, eLogHandleAllocError, gLogForms_Em );
		return NULL;
	}

	//------------------------------------
	// get the Shmem for EventPort
	//------------------------------------
	handle->shmem = FgwEmEventSegment_open();
	if ( handle->shmem == NULL )
	{
		mFgwError_pushPoint();
		free(handle);
		return NULL;
	}
	seg = (pFgwEmEventSegment)handle->shmem->baseAddr->data;

	//-----open and bind socket-----
	EmEvent_getInternalAddress( portName, &sockAddr);
	handle->socket = socket(AF_LOCAL, SOCK_DGRAM, 0);
	if ( handle->socket == -1 )
	{
		mFgwError_pushOsError();
		FgwEmEventSegment_close(handle->shmem);
		free(handle);
		return NULL;
	}
	//-----set Non-Blocking-----
	{
		int flags;
		flags = fcntl(handle->socket, F_GETFL, 0);
		flags |= O_NONBLOCK;
		if ( fcntl(handle->socket, F_SETFL, flags) < 0 )
		{
			mFgwError_pushOsError();
			FgwEmEventSegment_close(handle->shmem);
			free(handle);
			return NULL;
		}
	}
	unlink(sockAddr.sun_path);
	iValue = bind( handle->socket, (struct sockaddr*)&sockAddr, sizeof(sockAddr) );
	if ( iValue == -1 )
	{
		mFgwError_pushOsError();
		close(handle->socket);
		FgwEmEventSegment_close(handle->shmem);
		free(handle);
		return NULL;
	}

	//------------------------------------
	// Lock the Shmem
	//------------------------------------
	if ( FgwShmem_lock(handle->shmem) < 0 )
	{
		mFgwError_pushPoint();
		goto lError;
	}

	//------------------------------------
	// Add this process on EventPort
	//------------------------------------
	handle->port = EmEventPort_add( seg, portName, &sockAddr );
	if ( handle->port != NULL )
	{
		//------------------------------------
		// set the Attribute for this port
		//------------------------------------
		handle->port->attribute = attribute;
	}

	//------------------------------------
	// Unlock Shmem
	//------------------------------------
	if ( FgwShmem_unlock(handle->shmem) < 0 )
	{
		mFgwError_pushPoint();
		goto lError;
	}
	if ( handle->port == NULL )
	{
		mFgwError_pushPoint();
		goto lError;
	}

	if ( (handle->timerObj = FgwTimer_new()) == NULL )
	{
		mFgwError_pushPoint();
		goto lError;
	}

	return (HANDLE)handle;

lError:
	FgwEmEventSegment_close(handle->shmem);
	free(handle);
	return NULL;
}
//----------------------------------------------------------
// Em_openEvent: 
//----------------------------------------------------------
EXPORT HANDLE Em_openEvent(
	LPCSTR		portName
	)
{
	return Em_openEventEx( portName, eEmEventPortAttribute_eventData, 0);
}
//----------------------------------------------------------
// Em_closeEvent:
//----------------------------------------------------------
EXPORT BOOL	Em_closeEvent(
	HANDLE argHandle
	)
{
	pFgwEmEventHandle handle = argHandle;
	volatile pFgwEmEventSegment seg;
//	BOOL bResult;
//	BOOL isReceiverClose = FALSE;

	if ( argHandle == NULL )
		return FALSE;

	seg = (pFgwEmEventSegment)handle->shmem->baseAddr->data;

	/*----------------------------------------
	 * delete timer for sendData/receiveData
	 *----------------------------------------*/
	if ( handle->timerObj != NULL )
	{
		FgwTimer_delete( handle->timerObj);
		handle->timerObj = NULL;
	}

	//--------------------------------------------
	// Lock the Shmem for EventPort
	//--------------------------------------------
	if ( FgwShmem_lock(handle->shmem) < 0 )
	{
		return -1;
	}

//	bResult = 
		EmEventPort_remove( seg, handle->port );
	close(handle->socket);
//	isReceiverClose = TRUE;

	//--------------------------------------------
	// Unlock the Shmem for EventPort
	//--------------------------------------------
	if ( FgwShmem_unlock(handle->shmem) < 0 )
	{
		return -1;
	}

	FgwEmEventSegment_close(handle->shmem);

	free(handle);

	return 0;
}
#if defined(cFgwPlatform_QNX)
//==========================================================
//==========================================================
EXPORT int Em_sendMemoryEventExOnLibMgr(
	pEmEventPortRec peerPort,
	pEmEventXfrData sendData
	)
{
	if ( peerPort == NULL )
		return eEmSendEventReturnValue_Fail;

	//--------------------------
	//IF peerPort required Trigger only,
	//Trigger it now.
	//--------------------------
	if ( peerPort->attribute == eEmEventPortAttribute_triggerOnly )
	{
		Trigger(peerPort->proxy);
		return eEmSendEventReturnValue_Success;
	}

	if ( peerPort->event.eventType != eEmEventType_Empty )
		return eEmSendEventReturnValue_BufferBusy;

	peerPort->event.eventType = eEmEventType_Memory;
	sendData->eventType = eEmEventType_Memory;

	//--------------------------
	//setup event data
	//--------------------------
	peerPort->event = *sendData;

	//--------------------------
	// trigger event
	//--------------------------
	Trigger(peerPort->proxy);

	return eEmSendEventReturnValue_Success;
}
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_QNX)
//==========================================================
EXPORT int EmEvent_searchPortFromProxy(
	HANDLE hEvt,
	pid_t proxy,
	char* name,
	DWORD nameSize
	)
{
	pFgwEmEventHandle handle = hEvt;
	pFgwEmEventSegment seg;
	pEmEventPortRec peerPort;
	int iValue;

	if ( handle == NULL )
		return -1;

	seg = (pFgwEmEventSegment)handle->shmem->baseAddr->data;

	if ( FgwShmem_lock(handle->shmem) < 0 )
	{
		return -1;
	}

	//--------------------------
	// search destination port
	//--------------------------
	peerPort = EmEventPort_searchFromProxy( seg, proxy);

	if ( peerPort == NULL )
	{
		//ERROR: coundn't find the application
		FgwShmem_unlock(handle->shmem);
		return -1;
	}

	if ( FgwShmem_unlock(handle->shmem) < 0 )
	{
		return -1;
	}

	iValue = strlen( peerPort->name);

	if ( name != NULL )
	{
		strncpy( name, peerPort->name, min(nameSize, iValue) );
	}

	return iValue;
}
#endif //defined(cFgwPlatform_QNX)
//==========================================================
//==========================================================
EXPORT int Em_sendEventEx(
	HANDLE		hEvt,
	LPCTSTR		lpszEvtName,
	pEmEventXfrData sendData
	)
{
	pFgwEmEventHandle handle = hEvt;
	pFgwEmEventSegment seg;
	pEmEventPortRec peerPort;
	int iValue;

	seg = (pFgwEmEventSegment)handle->shmem->baseAddr->data;

	if ( FgwShmem_lock(handle->shmem) < 0 )
	{
		//printf("Error: lock failed\n");
		return eEmSendEventReturnValue_Fail;
	}

	//--------------------------
	// search destination port
	//--------------------------
	peerPort = EmEventPort_searchPort( seg, lpszEvtName);

	if ( peerPort == NULL )
	{
		//ERROR: coundn't find the application
		FgwLog_reportSQ( "FGW-EVT", LOG_ERR, eLogPeerPortNotFound, gLogForms_Em, lpszEvtName);
		FgwShmem_unlock(handle->shmem);
		return eEmSendEventReturnValue_Fail;
	}

#if 0
	//--------------------------
	//IF peerPort required Trigger only,
	//Trigger it now.
	//--------------------------
	if ( peerPort->attribute == eEmEventPortAttribute_triggerOnly)
	{
		FgwShmem_unlock(handle->shmem);
		Trigger(peerPort->proxy);
		return eEmSendEventReturnValue_Success;
	}
#endif //0

	//peerPort->event.eventType = eEmEventType_Ipc;
	sendData->eventType = eEmEventType_Ipc;
	memcpy( sendData->u.ipc.sendPortName, handle->port->name, sizeof(handle->port->name) );

	if ( FgwShmem_unlock(handle->shmem) < 0 )
	{
		return eEmSendEventReturnValue_Fail;
	}

	//--------------------------
	// send event
	//--------------------------
	iValue = sendto( handle->socket, sendData, sizeof(*sendData), 0,
					(struct sockaddr*)&(peerPort->sockAddr), sizeof(peerPort->sockAddr)
					);

	if ( iValue == -1)
	{
		mFgwError_pushOsError();
		return eEmSendEventReturnValue_Fail;
#if 0
		if ( peerPort->event.eventType != eEmEventType_Empty )
		{
			FgwShmem_unlock(handle->shmem);
			return eEmSendEventReturnValue_BufferBusy;
		}
#endif //0
	}

	return eEmSendEventReturnValue_Success;
}
//==========================================================
//==========================================================
EXPORT BOOL Em_sendEvent(
	HANDLE		hEvt,					//
	LPCTSTR		lpszEvtName,			//
	INT			lEvtId,					//
	pEM_AREA	psAreaInformed_nouse,	//
	PVOID		pvData,					//
	DWORD		dwNumberOfBytesData
	)
{
	tEmEventXfrData sendData;

	(void)psAreaInformed_nouse;

	//--------------------------
	//setup event data
	//--------------------------
	sendData.eventType = eEmEventType_Ipc;
	sendData.eventId = lEvtId;
	//sendData.area = *psAreaInformed;
	sendData.u.ipc.dataSize = min(dwNumberOfBytesData, sizeof(sendData.u.ipc.data));
	memcpy( sendData.u.ipc.data, pvData, sendData.u.ipc.dataSize);

	if ( Em_sendEventEx( hEvt, lpszEvtName, &sendData ) != eEmSendEventReturnValue_Success )
		return FALSE;
	return TRUE;
}
#if defined(cFgwPlatform_QNX)
//==========================================================
//==========================================================
pid_t EmEvent_getReceiveProxy(
	HANDLE		hEvt
	)
{
	return ((pFgwEmEventHandle)hEvt)->port->proxy;
}
#endif //defined(cFgwPlatform_QNX)
//==========================================================
//==========================================================
BOOL EmEvent_lockAll(
	HANDLE hEvt
	)
{
	return !( FgwShmem_lock(((pFgwEmEventHandle)hEvt)->shmem) < 0 );
}
//==========================================================
//==========================================================
BOOL EmEvent_unlockAll(
	HANDLE hEvt
	)
{
	return !( FgwShmem_unlock(((pFgwEmEventHandle)hEvt)->shmem) < 0 );
}
#if defined(cFgwPlatform_QNX)
//==========================================================
//==========================================================
BOOL EmEvent_receiveAndRemoveEvent( 
	HANDLE hEvt,
	pEmEventXfrData event
	)
{
	pEmEventXfrData myEvent = &(((pFgwEmEventHandle)hEvt)->port->event);
	*event = *myEvent;
	myEvent->eventType = eEmEventType_Empty;

	return TRUE;
}
#endif //defined(cFgwPlatform_QNX)
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT pFgwTimerObj EmEvent_getTimerObject(
	HANDLE argHandle
	)
{
	pFgwEmEventHandle handle = argHandle;

	if (handle == NULL)
		return NULL;

	return handle->timerObj;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL EmEvent_setTimerObject(
	HANDLE argHandle,
	pFgwTimerObj timerObj
	)
{
	pFgwEmEventHandle handle = argHandle;

	if (handle == NULL)
		return FALSE;

	handle->timerObj = timerObj;

	return TRUE;
}
