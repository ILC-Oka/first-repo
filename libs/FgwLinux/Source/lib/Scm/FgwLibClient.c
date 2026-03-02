/*
 *	(c) Copyright OMRON Corporation 1998,2003
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#if defined(__QNX__)
#include <sys/kernel.h>
#include <sys/name.h>
#endif //defined(__QNX__)

#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwError.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/FgwLibMgr.h>
#include <Fgw/FgwLibClient.h>

//--------------------------------------------------
// GLOBAL VARIABLE
//--------------------------------------------------


//--------------------------------------------------
//	Send SCM request to Mgr.
//--------------------------------------------------
#if defined(cFgwPlatform_QNX)
int	FgwLib_call( tFgwLibMgrMsg	*pMessage )
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
int	FgwLib_call( tFgwLibMgrMsg	*pMessage, int dataSize )
#endif //defined(cFgwPlatform_Linux)
{
	int		i;
	int		result;
	char	portName[32];
	HANDLE	hEvent;
	tEmEventXfrData	sendData;
	
	//--------------------------------------------------
	// Check name.
	//--------------------------------------------------
#if defined(cFgwPlatform_QNX)
	if( strlen( pMessage->data ) == 0 )
	{
		return TRUE;
	}
#endif //defined(cFgwPlatform_QNX)

	//--------------------------------------------------
	// Open event port.
	//--------------------------------------------------
	for( i = 64; i > 0 ; i-- )
	{
		sprintf( portName, cFGWLIBMGR_NAME "%02d", i);
		hEvent = Em_openEvent( portName );
		if (hEvent != NULL )
		{
			break;
		}
	}
	if( i == 0 )
	{
		mFgwError_pushPoint();
		return FALSE;
	}

	//--------------------------------------------------
	// Send event to Mgr.
	//--------------------------------------------------
	memset( &sendData, 0x0, sizeof( sendData ));
	sendData.eventId = pMessage->messageType;
#if defined(cFgwPlatform_QNX)
	sendData.u.ipc.dataSize = strlen( pMessage->data );
	strcpy(
		sendData.u.ipc.data,
		pMessage->data
	);
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux )
	sendData.u.ipc.dataSize = dataSize;
	memcpy(
		sendData.u.ipc.data,
		pMessage->data,
		dataSize
	);
#endif //defined(cFgwPlatform_Linux )
	result = Em_sendEventEx(
		hEvent,
		cFGWLIBMGR_NAME,
		&sendData
	);
	Em_closeEvent( hEvent );
	return (result==eEmSendEventReturnValue_Success?TRUE:FALSE);
}
