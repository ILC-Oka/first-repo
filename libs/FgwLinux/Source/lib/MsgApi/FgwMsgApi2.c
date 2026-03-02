/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)
#include <malloc.h>
#include <sys/ioctl.h>

#include <Fgw/FgwShmem.h>
#include "FgwMsgError.h"
#include "finshead.h"
#include "finsgate.h"
#include "FgwMsgLog.h"

//==========================================================
//==========================================================
EXPORT HNET WINAPI	Fins_duplicateHandleForSender(
	UNITID		unitId, 
	LPCSTR		nameStr
	)
{
	pFgwMsgHandle hNet;
	volatile pFgwMsgSegment seg;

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

	hNet->shmem = FgwMsgSegment_open();
	if (hNet->shmem == NULL )
	{
		free(hNet);
		return NULL;
	}

	if ( FgwShmem_lock(hNet->shmem) < 0 )
	{
		//Error: lock failed
		mFgwError_pushMsgError(GW_ERROR_WAIT_MUTEX_FAILED);
		return NULL;
	}

	seg = (pFgwMsgSegment)hNet->shmem->baseAddr->data;
	hNet->ut = FgwMsgUnit_duplicateForSender(
					seg,
					unitId,
					nameStr
					);

	if ( FgwShmem_unlock(hNet->shmem) < 0 )
	{
		//Error: lock/unlock failed
		mFgwError_pushMsgError(GW_ERROR_SHMEM_UNLOCK);
		return NULL;
	}
	if ( hNet->ut == NULL )
	{
		FgwMsgSegment_close(hNet->shmem);
		free(hNet);
		return NULL;
	}

	/*----------------------------------------
	 * create timer for sendData/receiveData
	 *----------------------------------------*/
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
EXPORT int Fins_changeNetworkProvider(
	HNET hNet,
	BYTE nodeId,
	DWORD messageSize
	)
{
	pFgwMsgHandle handle = (pFgwMsgHandle)hNet;

	//Lock the Shared Memory
	if ( FgwShmem_lock(handle->shmem) < 0 )
	{
		//Error: lock failed
		mFgwError_pushMsgError(GW_ERROR_WAIT_MUTEX_FAILED);
		return C_RETURN_CODE_FAILED;
	}

	handle->ut->attribute = ATTR_NETWORK_PROVIDER;
	handle->ut->nodeId = nodeId;
	handle->ut->messageSize = messageSize;

	if ( FgwShmem_unlock(handle->shmem) < 0 )
	{
		//Error: lock/unlock failed
		mFgwError_pushMsgError(GW_ERROR_SHMEM_UNLOCK);
	}

	return C_RETURN_CODE_SUCCESS;
}
//==========================================================
//==========================================================
static BOOL IsOwnUnitAddress(
	HNET hNet,
	LPFINSHEAD head
	)
{
	pUnitTableRec  ut = ((pFgwMsgHandle)hNet)->ut;

	if ( ut->unitId == head->finsPci.DA2 )
	{
		return TRUE;
	}

	if ( (ut->attribute == ATTR_NETWORK_PROVIDER) && (head->finsPci.DA2 == C_FINS_PCI_DA2_NETWORK_UNIT) )
	{
		return TRUE;
	}

	return FALSE;
}

#if defined(cFgwPlatform_QNX)
//==========================================================
// Fins_queryLocalDestination (FinsGateway QNX only)
//==========================================================
EXPORT BOOL Fins_queryLocalDestinationSystemId(	//QNX only
	HNET argHNet,			//in:
	LPFINSHEAD head,	//in/out:caution! function changes this var.
	pid_t* destProcess,	//out: peer receiver process
	char** const destName	//out: peer unit name(static area on this function)
	)
{
	pUnitTableRec  ut;

	//-------------------------------------------------------
	//find up the destination unit (change some head members)
	//-------------------------------------------------------
	ut = FgwMsgDelive_queryDestination( (pFgwMsgHandle)argHNet, head);
	if ( ut == NULL )
	{
		return FALSE;
	}

	if ( destProcess != NULL )
		*destProcess = ut->receiverProcess;

	if ( destName != NULL )
	{
		static char	name[cFGWMSG_APPNAMELENGTH+1];	//application name

		memcpy( name, ut->name, sizeof(ut->name) );
		*destName = name;
	}

	return TRUE;
}
#endif //defined(cFgwPlatform_QNX)

//==========================================================
//==========================================================
EXPORT BOOL Fins_IsOwnMessage(
	HNET hNet,
	LPFINSHEAD head
	)
{
	FINSHEAD tempHead;
	pUnitTableRec ut;

	//-------------------------------------------
	// IF not FINS Protocol, return TRUE
	//-------------------------------------------
	if ( head->gwPci.usProtoType != C_PROTOCOL_FINS)
		return TRUE;

	tempHead = *head;

	mResetProperty(tempHead.gwPci, C_PROPERTY_LOCAL_MESSAGE);

	if ( mTestProperty(tempHead.gwPci, C_PROPERTY_BROADCAST) &&
		 mTestProperty(tempHead.gwPci, C_PROPERTY_FROM_APPLICATION) )
	{
		return FALSE;
	}

	ut = FgwMsgDelive_queryDestination(hNet, &tempHead);
	if ( ut != NULL)
	{
		if ( mTestProperty(tempHead.gwPci, C_PROPERTY_TO_LOCAL_UNIT))
		{
			if ( IsOwnUnitAddress(hNet, &tempHead))
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}
//==========================================================
//==========================================================
EXPORT int WINAPI Fins_getNetworkInfo(
	HNET		argHNet, 
	PNETINFO	pNetInfo, 
	DWORD		cbNetworks
	)
{
	pFgwMsgHandle hNet = argHNet;
	volatile pFgwMsgSegment seg;
	volatile pUnitTableRec ut;
	pUnitTableRec utEnd;
	int numUnits = 0;

	if ( hNet == NULL )
		return C_RETURN_CODE_FAILED;

	if ( hNet->shmem == NULL )
		return C_RETURN_CODE_FAILED;

	if ( hNet->shmem->baseAddr == NULL )
		return C_RETURN_CODE_FAILED;

	seg = (pFgwMsgSegment)hNet->shmem->baseAddr->data;
	ut = seg->unitTable;
	utEnd = ut + cFGWMSG_MAXUNITS;

	if ( (pNetInfo == NULL) || (cbNetworks == 0) )
	{
		for ( ; ut != utEnd; ut++)
		{
			if ( mFgwMsgUnit_isUse(ut) && (ut->attribute == ATTR_NETWORK_PROVIDER) )
				numUnits++;
		}
		return numUnits;
	}

	for ( ; ut != utEnd; ut++)
	{
		if ( mFgwMsgUnit_isUse(ut) && (ut->attribute == ATTR_NETWORK_PROVIDER) )
		{
			strcpy(pNetInfo[numUnits].szName, ut->name);
			pNetInfo[numUnits].transport.byUnitAddr = ut->unitId;
			pNetInfo[numUnits].transport.byNodeAddr = ut->nodeId;

			{
				pFinsPduOwnNetworksRec	routeRec = FgwMsgRoute_searchLocalNetworkByUnitId(seg, ut->unitId);
				pNetInfo[numUnits].transport.byNetAddr = (routeRec!=NULL) ? routeRec->netId : 0;
			}

			pNetInfo[numUnits].dwMessageSize = ut->messageSize;
			numUnits++;

			if ( numUnits >= (int)cbNetworks )
				break;
		}
	}

	return numUnits;
}
//==========================================================
//==========================================================
EXPORT int WINAPI Fins_getConnectUnits( 
	HNET argHNet, 
	PCONNECTINFO pConnectInfo, 
	DWORD cbUnits
	) 
{
	volatile pUnitTableRec ut;
	pUnitTableRec utEnd;
	int numUnits = 0;

	ut = ((pFgwMsgSegment)((pFgwMsgHandle)argHNet)->shmem->baseAddr->data)->unitTable;
	utEnd = ut + cFGWMSG_MAXUNITS;

	for ( ; ut != utEnd ; ut++)
	{
		if ( ! mFgwMsgUnit_isUse(ut) )
			continue;

		numUnits ++;

		//--------------------------------------------
		// IF pConnectInfo is NULL, only count the num of Units
		//--------------------------------------------
		if (( pConnectInfo == NULL )||(cbUnits <= 0 ))
			continue;

		//--------------------------------------------
		// put a Unit Info on user argument
		//--------------------------------------------
		pConnectInfo->byUnitAddr = ut->unitId;
		strcpy(pConnectInfo->szUnitName, ut->name);

		pConnectInfo++;
		cbUnits--;
	}

	return numUnits;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL Fins_getMyUnitId(
	HNET argHNet,
	UNITID* unitId
	)
{
	pFgwMsgHandle hNet = argHNet;
	if ( (hNet == NULL) || (unitId == NULL ) )
		return FALSE;

	*unitId = hNet->ut->unitId;
	return TRUE;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT pFgwTimerObj Fins_getTimerObject(
	HNET argHNet
	)
{
	pFgwMsgHandle hNet = argHNet;

	if (hNet == NULL)
		return NULL;

	return hNet->timerObj;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL Fins_setTimerObject(
	HNET argHNet,
	pFgwTimerObj timerObj
	)
{
	pFgwMsgHandle hNet = argHNet;

	if (hNet == NULL)
		return FALSE;

	hNet->timerObj = timerObj;

	return TRUE;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL WINAPI Fins_cancelReceivedDataFromQueue( 
	HNET argHNet, 
	UNITID cancelUnitId
	) 
{
	pFgwShmemHandle		shmem = ((pFgwMsgHandle)argHNet)->shmem;
	pFgwMsgSegment		seg   = (pFgwMsgSegment) shmem->baseAddr->data;
	pUnitTableRec		ut;
	int					val;
	char				dumm[2048];

	/*Lock the Shared Memory*/
	if ( FgwShmem_lock(shmem) < 0 )
	{
		return FALSE;
	}

	/*search peer unit from UnitTable */
	ut = FgwMsgUnit_searchUnit( seg, cancelUnitId );
	if ( ut == NULL )
	{
		/*could'nt find peerUnit*/
		FgwShmem_unlock(shmem);
		return FALSE;
	}

	//flush socket
	if ( ut->sock < 0 )
	{
		FgwShmem_unlock(shmem);
		return FALSE;
	}

	// set unblocking mode
	val = 1;
	ioctl( ut->sock, FIONBIO, &val );

	// receive all available message for flushing
	while( recv( ut->sock, dumm, sizeof(dumm), 1 ) > 0 );

	/*Unlock*/
	FgwShmem_unlock(shmem);

	return TRUE;
}


