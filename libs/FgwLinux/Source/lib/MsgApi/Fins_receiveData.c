/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/poll.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/finshead.h>
#include <Fgw/finsgw.h>
#include <Fgw/FgwMsgError.h>

#include <Fgw/FgwLog.h>
#include <Fgw/FgwMsgLog.h>
#include "finsgate.h"

typedef struct _tagReceiveData
{
	FINSHEAD	head;
	BYTE		message[2048];
} FgwMsgRecvData;

//--------------------------------
// Error Log
//--------------------------------
enum
{
	eLogReceivemxError,
	eLogEnd
};
static tFgwLogMessageForm gLogForms[] = 
{
	{ eLogReceivemxError, "Receive failed: errno %d, %s"},
	{ cFGWLOG_MSGTERMINATE, NULL },
};

static int Fins_receiveData_Error(int saveErrno)
{
	mFgwError_pushOsError();

	switch( saveErrno )
	{
	case EINTR:
	case ENOMSG:	mFgwError_pushMsgError(GW_ERROR_RECEIVE_TIMEOUT);	break;
	case EFAULT:	mFgwError_pushMsgError(GW_ERROR_BUFFER_OVERFLOW);	break;
	default:		mFgwError_pushMsgError(GW_ERROR_UNEXPECTED_FAILED);	break;
	}

	FgwLog_reportSQ( "FGW-MSG", LOG_INFO, eLogReceivemxError, gLogForms, saveErrno, strerror(saveErrno));
	return C_RETURN_CODE_FAILED;
}

/*==========================================================*/
/*==========================================================*/
#ifdef NB_V1//暫定
EXPORT int Fins_getAndRemoveReceivedDataWithNoWait_impl(
#else
EXPORT int Fins_getAndRemoveReceivedDataWithNoWait(
#endif
	HNET argHNet,
	LPFINSHEAD head,
	LPVOID message,
	DWORD messageLength
	)
{
	int				len;
	pid_t			pid;
	FgwMsgRecvData	receiveData;

	pid = recv( ((pFgwMsgHandle)argHNet)->ut->sock, &receiveData, sizeof(receiveData), 0 );
	if ( pid == -1 )
	{
		return	Fins_receiveData_Error( errno );
	}

	if ( pid == 0 )
	{
		return	0;
	}

	len = (int)pid - (int)sizeof(receiveData.head);

	if ( len <= 0 )
	{
		mFgwError_pushMsgError( GW_ERROR_INVALID_MESSAGE );
		return	C_RETURN_CODE_FAILED;
	}

	if ( len != (int)head->gwPci.sizeofData )
	{
		mFgwError_pushMsgError( GW_ERROR_INVALID_MESSAGE );
	}

	*head = receiveData.head;

	if ( len > (int)messageLength )
	{
		mFgwError_pushMsgError( GW_ERROR_DATA_SIZE_TOO_LONG );
		return 0;
	}

	memcpy( message, receiveData.message, len );

	/*-------------------------------
	 * put message log
	 *-------------------------------*/
	{
		UNITID unitId;

		if ( Fins_getMyUnitId(argHNet, &unitId) )
		{
			FgwMsgLog_put( "RECV",  __LINE__,  unitId, head, message, head->gwPci.sizeofData );
		}
	}

	return len;
}

//==========================================================
//==========================================================
EXPORT int Fins_receiveData(
	HNET argHNet,
	LPFINSHEAD head,
	LPVOID message,
	DWORD messageLength,
	DWORD timeout
	)
{
	pFgwMsgHandle	hNet = argHNet;
	DWORD			timeout_cnt = timeout;
	DWORD			timeout_dec;
	int				ret = 0;

#ifdef NB_V1 //暫定対応(hNetがNULLで来ることがあるため、その対応)
	if (!hNet || !hNet->ut)
#else
	if ( ! hNet->ut )
#endif
	{	
		mFgwError_pushMsgError( GW_ERROR_ROUTE_ILLOGICAL );
		return -1;
	}

	if ( timeout < 1000 )
		timeout_dec = timeout;
	else
		timeout_dec = 1000;

	//----- poll receive stream -----
	do
	{
		struct pollfd	pollVec[1];
		DWORD			l_timeout = timeout_dec;

		pollVec[0].fd = hNet->ut->sock;
		pollVec[0].events = POLLIN;

		errno = 0;
		ret = poll( pollVec, 1, l_timeout);
		if ( ret > 0 )
			break;	//success to poll()

		if ( ret < 0 )
		{
			// error on poll()
			mFgwError_pushMsgError( GW_ERROR_NO_RECEIVE_DATA );
//			printf("[%d]poll error: %s\n", getpid(), strerror(errno));
			return -1;
		}


		// timeout on poll()
		if ( timeout_cnt > l_timeout )
			timeout_cnt -= l_timeout;
		else
			timeout_cnt = 0;
	}
	while( timeout_cnt );

	if ( ret )
	{
#ifdef NB_V1//暫定
		return	Fins_getAndRemoveReceivedDataWithNoWait_impl(
#else
		return	Fins_getAndRemoveReceivedDataWithNoWait(
#endif
					argHNet,
					head,
					message,
					messageLength
			);
	}
	else
	{
		// Timeout error
		// we want to return "Timeout error" message, so response lenght =4 and repoonse message as "MCMD.SCMD.02.05".
		// But MCMD,SCMD and SID of finshead are unknown here.
		return	Fins_receiveData_Error(ENOMSG);
	}
}
