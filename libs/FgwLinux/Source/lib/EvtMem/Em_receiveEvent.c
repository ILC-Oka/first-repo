/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/poll.h>
#include <Fgw/FgwError.h>
#include <Fgw/EvtMem.h>
#include "EmEvent.h"

//==========================================================
//==========================================================
EXPORT BOOL Em_receiveEventEx(
	HANDLE		hEvt,
	pEmEventXfrData receiveData
	)
{
	return Em_receiveEventEx2( hEvt, receiveData, INFINITE);
}
//==========================================================
EXPORT BOOL Em_receiveEventEx2(
	HANDLE		hEvt,
	pEmEventXfrData receiveData,
	DWORD timeout
	)
{
	pid_t pid;
#if 0
	BYTE dummyBuffer[512];
	int iValue;
#endif
	pFgwEmEventHandle handle = hEvt;

	//----- poll receive stream -----
	{
		struct pollfd pollVec[1];
		pollVec[0].fd = handle->socket,
		pollVec[0].events = POLLIN;

		if ( poll( pollVec, 1, timeout) < 1 )
		{
			mFgwError_pushOsError();
			return FALSE;
		}
		else
		{
			pid = recv(
						handle->socket,
						receiveData, 
						sizeof(*receiveData),
						0
						);
			if ( pid == -1 )
			{
				mFgwError_pushOsError();
				return FALSE;
			}
		}
	}

#if 0
	if ( timeout != 0 )
	{
		if ( ! FgwTimer_setAlarm(EmEvent_getTimerObject(hEvt), timeout) )
		{
		}

		//--------------------------------
		//Receive/Wait Proxy tiggered
		//--------------------------------
		receivePid = Receive(
						EmEvent_getReceiveProxy(hEvt), 
						dummyBuffer, 
						sizeof(dummyBuffer)
						);
		if (receivePid < 0 )
		{
			mFgwError_pushOsError();
			return FALSE;
		}

		FgwTimer_resetAlarm(EmEvent_getTimerObject(hEvt));
	}
	else
	{
		receivePid = Creceive( 
					EmEvent_getReceiveProxy(hEvt), 
					dummyBuffer, 
					sizeof(dummyBuffer)
					);
		if ( receivePid == -1 )
		{
			mFgwError_pushOsError();
			return FALSE;
		}
	}
#endif //0

#if 0
	//--------------------------------
	// get the event data
	//--------------------------------
	if ( EmEvent_getReceiveProxy(hEvt) == receivePid )
	{
		EmEvent_receiveAndRemoveEvent( hEvt, receiveData );

		//--------------------------------
		//IF sender require reply, Trigger it.
		//--------------------------------
		if ( receiveData->eventType == eEmEventType_Ipc )
		{
			if ( receiveData->u.ipc.replyProxy != 0 )
				Trigger(receiveData->u.ipc.replyProxy);
		}
	}
#endif //0

	return TRUE;
}
//==========================================================
//==========================================================
EXPORT BOOL Em_receiveEvent(
	HANDLE		hEvt,						//
	PINT		plEvtId,					//
	pEM_AREA	psAreaInformed,				//
	PVOID		pvBuf,						//
	DWORD		dwNumberOfBytesBuf_nouse,	//
	PDWORD		pdwNumberOfBytesReceive,	//
	DWORD		dwTimeout					//
	)
{
	tEmEventXfrData receiveData;

	(void)dwNumberOfBytesBuf_nouse;

	if ( ! Em_receiveEventEx2( hEvt, &receiveData, dwTimeout ) )
	{
		return FALSE;
	}

	*plEvtId = receiveData.eventId;
	if ( receiveData.eventType == eEmEventType_Memory)
	{
		*psAreaInformed = receiveData.u.memory.area;
		memcpy( pvBuf, &receiveData.u.memory.memoryValue, sizeof(receiveData.u.memory.memoryValue));
		*pdwNumberOfBytesReceive = sizeof(receiveData.u.memory.memoryValue);
	}
	else
	{
		memcpy( pvBuf, receiveData.u.ipc.data, receiveData.u.ipc.dataSize);
		*pdwNumberOfBytesReceive = receiveData.u.ipc.dataSize;
	}

	return TRUE;
}
