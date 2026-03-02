/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
//#include <sys/kernel.h>		//for Reply
#include <malloc.h>

#include <fcntl.h>				// For check "FgwMsgSeg"

#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/FgwError.h>
#include "finshead.h"
#include "finsgate.h"
#include "FgwMsgError.h"
#include <Fgw/FgwMsgLog.h>

#include "FgwLog_MsgApi.h"

#if 0
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT void Fins_defaultSigalrmHandler()
{
	/*do nothing*/
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL Fins_resetTimer(
	HNET argHNet
	)
{
	pFgwMsgHandle hNet = argHNet;
	struct itimerspec value;
	int iValue;

	memset( &value, 0, sizeof(value);

	//------------------------------
	// if TimerObject not created
	//------------------------------
	if ( hNet->timerObject == -1 )
		return FALSE;

	//------------------------------
	// reset OS timer
	//------------------------------
	value.it_value.tv_sec = 0;
	value.it_value.tv_nsec = 0;
	value.it_interval.tv_sec = 0;
	value.it_interval.tv_nsec = 0;

	iValue = timer_settime( hNet->timerObject, TIMER_ADDREL, &value, NULL );
	if ( iValue == -1 )
	{
		//ERROR: timer_settime
		mFgwError_pushOsError();
	}

	//------------------------------
	// restore Signal handler
	//------------------------------
	if ( hNet->sigalrmPrevFunc != SIG_DFL )
	{
		signal(SIGALRM, hNet->sigalrmPrevFunc);
		hNet->sigalrmPrevFunc = SIG_DFL;
	}

	return iValue != -1 ? TRUE : FALSE;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL Fins_setTimer(
	HNET argHNet,
	DWORD milisecond
	)
{
	pFgwMsgHandle hNet = argHNet;
	struct itimerspec value;

	memset( &value, 0, sizeof(value);

	//------------------------------
	// if TimerObject not created
	//------------------------------
	if ( hNet->timerObject == -1 )
		return FALSE;

	//-------------------------------
	//IF waitTime eq INFINITE, clear timer
	//-------------------------------
	if ( milisecond == INFINITE )
	{
		return Fins_resetTimer( argHNet );
	}
	//-------------------------------
	//ELSE IF waitTime eq 0, 
	//-------------------------------
	else if (milisecond == 0 )
	{
		return TRUE;
	}
	//-------------------------------
	//ELSE
	//-------------------------------
	else
	{
		int iValue;

		//-------------------------------
		//save signale handler proc
		//-------------------------------
		hNet->sigalrmPrevFunc = signal(SIGALRM, SIG_IGN);

		//-------------------------------
		//set signale handler proc
		//-------------------------------
		signal(SIGALRM, Fins_defaultSigalrmHandler);

		//-------------------------------
		//set OS timer
		//-------------------------------
		value.it_value.tv_sec = milisecond / 1000;
		value.it_value.tv_nsec = (milisecond % 1000)*1000*1000;
		value.it_interval.tv_sec = 0;
		value.it_interval.tv_nsec = 0;
		iValue = timer_settime(  hNet->timerObject, TIMER_ADDREL, &value, NULL );
		if ( iValue == -1 )
			mFgwError_pushOsError();

		return iValue != -1 ? TRUE : FALSE;
	}
}
#endif //0
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL WINAPI Fins_requestVersion(
	BYTE		byMajor_nouse, 
	BYTE		byMinor_nouse
	)
{
	(void)byMajor_nouse;
	(void)byMinor_nouse;

	return TRUE;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
pFgwShmemHandle FgwMsgSegment_open(void)
{
	pFgwShmemHandle handle;
	BOOL isCreate = FALSE;

	CHECKPOINT
	handle = FgwShmem_new( cFGWMSG_SEGMENTNAME, sizeof(tFgwMsgSegment), eFgwSyncObj_Type_monitor, &isCreate );
	if ( handle == NULL)
	{
		CHECKPOINT
		mFgwError_pushMsgError( GW_ERROR_MEMORY_ATTACH_FAILED);
		return handle;
	}

	CHECKPOINT
	//----- Load route table from profile. if you need.
	if( isCreate == TRUE )
	{
		FgwMsgRoute_loadFromProfile((pFgwMsgSegment) handle->baseAddr->data );
	}

	return handle;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
void FgwMsgSegment_close(
	pFgwShmemHandle handle
	)
{
	FgwShmem_delete(handle);
}
//==========================================================
//==========================================================
EXPORT HNET WINAPI	Fins_new(
	UNITID		unitId, 
	LPCSTR		nameStr
	)
{
	pFgwMsgHandle hNet;

	//---------------------------------
	// create Global ErrorStack
	//---------------------------------
	FgwError_new();

	hNet = (pFgwMsgHandle)calloc( 1, sizeof(tFgwMsgHandle));
	if ( hNet == NULL )
	{
		//Error: alloc handle failed
		mFgwError_pushOsError();
		mFgwError_pushMsgError( GW_ERROR_NOT_ENOUGH_MEMORY);
		return NULL;
	}

	CHECKPOINT
	hNet->shmem = FgwMsgSegment_open();
	if (hNet->shmem == NULL )
	{
		CHECKPOINT
		free(hNet);
		return NULL;
	}
	CHECKPOINT
	if ( FgwShmem_lock(hNet->shmem) < 0 )
	{
		//Error: lock failed
		mFgwError_pushMsgError(GW_ERROR_WAIT_MUTEX_FAILED);
		return NULL;
	}

	CHECKPOINT
	{
		volatile pFgwMsgSegment		seg = (pFgwMsgSegment)hNet->shmem->baseAddr->data;
		hNet->ut = FgwMsgUnit_add(
					seg,
					unitId,
					nameStr
					);
	}

	CHECKPOINT
	if ( FgwShmem_unlock(hNet->shmem) < 0 )
	{
		CHECKPOINT
		//Error: lock/unlock failed
		mFgwError_pushMsgError(GW_ERROR_SHMEM_UNLOCK);
		return NULL;
	}
	CHECKPOINT
	if ( hNet->ut == NULL )
	{
		FgwMsgSegment_close(hNet->shmem);
		free(hNet);
		return NULL;
	}
	CHECKPOINT

	hNet->ut->attribute = ATTR_NORMAL_UNIT;
	if ( (hNet->timerObj = FgwTimer_new()) == NULL )
	{
		free(hNet);
		mFgwError_pushMsgError(GW_ERROR_TIMER_CREATE);
		return NULL;
	}

	/*----------------------------------------
	 * create Message Log
	 *----------------------------------------*/
	FgwMsgLog_new();

	return (HNET)hNet;
}
//==========================================================
//==========================================================
EXPORT HNET Fins_newReservedUnit(
	LPCSTR name
	)
{
	UNITID unitId;
	HNET hNet;

	for ( unitId = C_FINS_RESERVE_MAX_UNIT; unitId >= C_FINS_RESERVE_MIN_UNIT; unitId--)
	{
		hNet = Fins_new(unitId, name);
		if ( hNet != NULL )
		{
			//clear previous error
			mFgwError_pushMsgError(GW_ERROR_SUCCESS);
			return hNet;
		}
	}
	//Error: no room for new reserved unit
	mFgwError_pushMsgError(GW_ERROR_NO_MORE_ENTRY_UNITS);
	return NULL;
}
//==========================================================
EXPORT int	WINAPI Fins_delete(
	HNET argHNet
	)
{
	pFgwMsgHandle hNet = argHNet;

	/*----------------------------------------
	 * delete Message Log
	 *----------------------------------------*/
	FgwMsgLog_delete();
	if ( FgwShmem_lock(hNet->shmem) < 0 )
	{
		mFgwError_pushMsgError(GW_ERROR_WAIT_MUTEX_FAILED);
		return C_RETURN_CODE_FAILED;
	}

	if ( hNet->ut->senderProcess == getpid() )
		hNet->ut->senderProcess = 0;

	if ( hNet->ut->receiverProcess == getpid() )
	{
		volatile pFgwMsgSegment		seg = (pFgwMsgSegment)hNet->shmem->baseAddr->data;
		BOOL	bResult = FgwMsgUnit_remove( seg, hNet->ut );
		if ( ! bResult)
			mFgwError_pushMsgError(GW_ERROR_DETACH_FREE_UNIT);
	}

	if ( FgwShmem_unlock(hNet->shmem) < 0 )
	{
		mFgwError_pushMsgError(GW_ERROR_SHMEM_UNLOCK);
		return C_RETURN_CODE_FAILED;
	}

	FgwMsgSegment_close(hNet->shmem);

	/*----------------------------------------
	 * delete timer for sendData/receiveData
	 *----------------------------------------*/
	if ( hNet->timerObj != NULL )
	{
		FgwTimer_delete( hNet->timerObj);
		hNet->timerObj = NULL;
	}

	free(hNet);

	return C_RETURN_CODE_SUCCESS;
}
//==========================================================
static tSidEnhance FinsHead_makeSid( tSidEnhance sid )
{
	static SID internalSID = 0x00;

	if ( sid == -1 )
	{
		sid = (tSidEnhance)internalSID;
	}
	else if ( (sid < -1) || ( sid > 0xff) )
	{
		mFgwError_pushMsgError(GW_ERROR_ILLEGAL_SID);
		return -1;
	}
	else
	{
		internalSID = (SID)sid;
	}
	internalSID++;
	return sid;
}
//==========================================================
EXPORT int FinsHead_compose(
	LPFINSHEAD head,
	BYTE icfBits,
	LPFINSADDR address,
	int nSid
	)
{
	if ( (nSid = FinsHead_makeSid(nSid)) == -1 )
		//Error: invalid SID
		return C_RETURN_CODE_FAILED;

	head->gwPci.usProtoType = C_PROTOCOL_FINS;
	head->gwPci.uProperty  = 0;

	head->finsPci.ICF = (C_FINS_PCI_ICF_DEFAULT_VALUE|icfBits) & C_FINS_PCI_ICF_FIXED_MASK;
	head->finsPci.RSV = C_FINS_PCI_RSV_DEFAULT_VALUE;
	head->finsPci.GCT = C_FINS_PCI_GCT_DEFAULT_VALUE;

	head->finsPci.SID = nSid;
	head->finsPci.DNA = address->byNetAddr;
	head->finsPci.DA1 = address->byNodeAddr;
	head->finsPci.DA2 = address->byUnitAddr;
	
	return nSid;
}
//==========================================================
EXPORT int FinsHead_composeResponse(
	LPFINSHEAD response,
	LPFINSHEAD command
	)
{
	FINSHEAD tmpHead;
	BYTE icfBits;

	//IF same address points, copy a tmporary buffer
	if ( response == command )
	{
		tmpHead = *command;
		command = &tmpHead;
	}

	icfBits = command->finsPci.ICF;

	//IF make a response by the response, error return
	if ( icfBits & C_FINS_PCI_ICF_RESPONSE_DATA)
		return C_RETURN_CODE_FAILED;

	//IF command isn't need response, return error
	if ( icfBits & C_FINS_PCI_ICF_NO_ACK_RESPONSE )
		return C_RETURN_CODE_FAILED;

	icfBits |= (C_FINS_PCI_ICF_RESPONSE_DATA | C_FINS_PCI_ICF_DEFAULT_VALUE);
	icfBits &= C_FINS_PCI_ICF_FIXED_MASK;
	response->finsPci.ICF = icfBits;

	response->finsPci.RSV = C_FINS_PCI_RSV_DEFAULT_VALUE;
	response->finsPci.GCT = C_FINS_PCI_GCT_DEFAULT_VALUE;

	//swap the Destination <-> Source
	response->finsPci.DNA = command->finsPci.SNA;
	response->finsPci.DA1 = command->finsPci.SA1;
	response->finsPci.DA2 = command->finsPci.SA2;

	response->finsPci.SNA = command->finsPci.DNA;
	response->finsPci.SA1 = command->finsPci.DA1;
	response->finsPci.SA2 = command->finsPci.DA2;

	response->finsPci.SID = command->finsPci.SID;

	response->gwPci.uProperty = command->gwPci.uProperty;
	mResetProperty(response->gwPci, C_PROPERTY_BROADCAST);

	response->gwPci.usProtoType = C_PROTOCOL_FINS;
	response->gwPci.byLocalDU = command->gwPci.byLocalSU;
	response->gwPci.byLocalSU = command->gwPci.byLocalDU;

	return C_RETURN_CODE_SUCCESS;
}
//==========================================================
// FinsHead_composeLocalMessage
//==========================================================
EXPORT int WINAPI FinsHead_composeLocalMessage(
	HNET		argHNet,
	BYTE		byLocalDU, 
	LPFINSHEAD	lpHead, 
	BYTE		icfBits, 
	LPFINSADDR	lpAddr, 
	int			nSid
	)
{
	pFgwMsgHandle hNet = argHNet;
	BYTE	byLocalSU = hNet->ut->unitId;
	int 	sid = FinsHead_compose(lpHead, icfBits, lpAddr, nSid);

	if(sid == C_RETURN_CODE_FAILED)
		return C_RETURN_CODE_FAILED;

	mSetProperty(lpHead->gwPci, C_PROPERTY_TO_LOCAL_UNIT | C_PROPERTY_LOCAL_MESSAGE);
	lpHead->gwPci.byLocalDU = byLocalDU;
	lpHead->gwPci.byLocalSU = byLocalSU;

	if ( FgwShmem_lock(hNet->shmem) < 0 )
		return C_RETURN_CODE_FAILED;

	{
		pUnitTableRec ut;

		ut = FgwMsgUnit_searchUnit( (pFgwMsgSegment)hNet->shmem->baseAddr->data, byLocalDU );
		if ( FgwShmem_unlock(hNet->shmem) < 0 )
		{
			//printf("Error: installUnit failed\n");
			mFgwError_pushMsgError(GW_ERROR_SHMEM_UNLOCK);
			return C_RETURN_CODE_FAILED;
		}

		if(ut != NULL) 
		{
			mStampSourceAddress(lpHead, 0, ut->nodeId, byLocalSU);
		}
		else
		{
			mStampSourceAddress(lpHead, 0, 0, byLocalSU);
		}
	}	

	return sid;
}	
//==========================================================
EXPORT int Fins_sendData(
	HNET argHNet,
	LPFINSHEAD head,
	LPVOID message,
	DWORD messageLength
	)
{
	return Fins_sendDataEx( argHNet, head, message, messageLength, INFINITE );
}
//==========================================================
EXPORT int Fins_sendDataEx(
	HNET argHNet,
	LPFINSHEAD head,
	LPVOID message,
	DWORD messageLength,
	DWORD timeout_nouse
	)
{
	pUnitTableRec  ut;
	pFgwMsgHandle hNet = argHNet;
	int iValue;

	(void)timeout_nouse;

//#pragma pack(1)
	struct _tagSendData 
	{
		FINSHEAD 	head;
		BYTE 		message[2048];
	} sendData;
//#pragma pack()

	//-------------------------------------------------------
	//find up the destination unit (change some head members)
	//-------------------------------------------------------
	ut = FgwMsgDelive_queryDestination( hNet, head);
	if ( ut == NULL )
	{
		//ERROR: peer unit not found
		mFgwError_pushMsgError(GW_ERROR_BAD_NETPATH);
		FgwLog_reportSQ( "FGW-MSG", LOG_INFO, eLogDeliveError, gLogForms_MsgApi);
		return 0;	//C_RETURN_CODE_FAILED;
	}

	//setup the data length
	head->gwPci.sizeofData = messageLength;

	//Send the data
	memcpy( &sendData.head, head, sizeof(FINSHEAD));
	memcpy( sendData.message, message, messageLength);

#if 0
	if ( ! FgwTimer_setAlarm( hNet->timerObj, timeout ) )
	{
	}
#endif

	iValue = sendto( hNet->ut->sock, &sendData, messageLength + sizeof(FINSHEAD), 0, (struct sockaddr*)&ut->sockAddr, sizeof(ut->sockAddr) );
	if ( iValue == -1 )
	{
		mFgwError_pushOsError();
		return 0;
	}

#if 0
	FgwTimer_resetAlarm( hNet->timerObj);
#endif

	if ( iValue == -1 )
	{
		mFgwError_pushMsgError(GW_ERROR_UNEXPECTED_FAILED);
		FgwLog_reportSQ( "FGW-MSG", LOG_INFO, eLogSendError, gLogForms_MsgApi, errno, strerror(errno));
		return C_RETURN_CODE_FAILED;
	}
#if 1
	else
	{
		/*-----------------------------------
		 * put message log
		 *-----------------------------------*/
		FgwMsgLog_put( "SEND", __LINE__, hNet->ut->unitId, head, message, messageLength );
	}
#endif

	return messageLength;
}
//-----------------------------------------------------------------------------
// Fins_sendEventData()
//-----------------------------------------------------------------------------
EXPORT int WINAPI Fins_sendEventData(
	HNET		argHNet,
	USHORT		usEventType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen
	)
{
	return Fins_sendEventDataEx( argHNet, usEventType, byLocalDU, lpvMessage, dwMesLen, INFINITE );
}
//-----------------------------------------------------------------------------
// Fins_sendEventData()
//-----------------------------------------------------------------------------
EXPORT int WINAPI Fins_sendEventDataEx(
	HNET		argHNet,
	USHORT		usEventType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen,
	DWORD		timeout
	)
{
	FINSHEAD	EventHead;
	pFgwMsgHandle hNet = argHNet;
	
	//if(!Fins_IsValidHandle(hNet))
	//	return C_RETURN_CODE_FAILED;

//	memset(&EventHead, 0, sizeof(FINSHEAD));

	mPutProperty(EventHead.gwPci, C_PROPERTY_LOCAL_MESSAGE);
	EventHead.gwPci.usProtoType = C_PROTOCOL_EVENT;
	EventHead.gwPci.byLocalDU = byLocalDU;
	EventHead.gwPci.byLocalSU = hNet->ut->unitId;
	EventHead.gwPci.sizeofData = 0;
	EventHead.gwPci.u.event.usType = usEventType;
	
	return  Fins_sendDataEx(hNet, &EventHead, lpvMessage, dwMesLen, timeout);
}
//-----------------------------------------------------------------------------
// Fins_sendIoctlData()
//-----------------------------------------------------------------------------
EXPORT int WINAPI Fins_sendIoctlData(
	HNET 		argHNet,
	USHORT		usIoctlType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen
	)
{
	return Fins_sendIoctlDataEx( argHNet, usIoctlType, byLocalDU, lpvMessage, dwMesLen, INFINITE );
}
//-----------------------------------------------------------------------------
// Fins_sendIoctlData()
//-----------------------------------------------------------------------------
EXPORT int WINAPI Fins_sendIoctlDataEx(
	HNET 		argHNet,
	USHORT		usIoctlType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen,
	DWORD		timeout
	)
{
	FINSHEAD	ioctlHead;
	pFgwMsgHandle hNet = argHNet;
	
	//if(!Fins_IsValidHandle(hNet))
	//	return C_RETURN_CODE_FAILED;

//	memset(&ioctlHead, 0, sizeof(FINSHEAD));

	mPutProperty(ioctlHead.gwPci, C_PROPERTY_LOCAL_MESSAGE);
	ioctlHead.gwPci.usProtoType = C_PROTOCOL_IOCTL;
	ioctlHead.gwPci.byLocalDU = byLocalDU;
	ioctlHead.gwPci.byLocalSU = hNet->ut->unitId;
	ioctlHead.gwPci.sizeofData = 0;
	ioctlHead.gwPci.u.ioctl.usType = usIoctlType;
		
	return  Fins_sendDataEx(hNet, &ioctlHead, lpvMessage, dwMesLen, timeout);
}

