/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights REserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)

#include <Fgw/FgwShmem.h>
#include <Fgw/FgwGenlib.h>
#include "finshead.h"
#include "finsgate.h"
#include "FgwProfile.h"
#include "FgwLog_MsgApi.h"

/*----------------------------------------------------------
 * FinsGateRoute_storeToProfile(); 
 *		
 *----------------------------------------------------------*/
BOOL FgwMsgRoute_storeToProfile(
	HNET hFins
	)
{
	char str[512];
	char* strPtr;
	tIndex index;
	pFinsPduRouteTable route;
	pFgwShmemHandle handle = ((pFgwMsgHandle)(hFins))->shmem;
	volatile pFgwMsgSegment seg = (pFgwMsgSegment)handle->baseAddr->data;

	if ( FgwShmem_lock( handle) < 0 )
	{
		return FALSE;
	}

	route = &(seg->routeTable);
	
	/**/
	//Write LocalNetworks entry
	memset(str, 0, sizeof(str));
	strPtr = str;
	for ( index = 0; index < route->ownNetworks.numberOfNetworks; index++)
	{
		strPtr += sprintf(strPtr,"(%d,%d)", 
					route->ownNetworks.rec[index].netId,
					route->ownNetworks.rec[index].unitId);
	}
	if ( strlen(str) > 0 )
	{
		//Write to Profile
		WritePrivateProfileString(
				cFGWMSGPROFILE_ROUTETABLESECTION,
				cFGWMSGPROFILE_LOCALNETWORKS,
				str,
				cFGWMSGPROFILE_FILENAME);
	}

	//Write RelayNetworks entry
	memset(str, 0, sizeof(str));
	strPtr = str;
	for ( index = 0; index < route->relayNetworks.numberOfNetworks; index++)
	{
		strPtr += sprintf(strPtr,"(%d,%d,%d)", 
					route->relayNetworks.rec[index].destNetId,
					route->relayNetworks.rec[index].relayNetId,
					route->relayNetworks.rec[index].relayNodeId);
	}
	if ( strlen(str) > 0 )
	{
		//Write to Profile
		WritePrivateProfileString(
				cFGWMSGPROFILE_ROUTETABLESECTION,
				cFGWMSGPROFILE_RELAYNETWORKS,
				str,
				cFGWMSGPROFILE_FILENAME);
	}

	if ( FgwShmem_unlock( handle) < 0 )
	{
		FgwLog_reportSQ( "FGW-MSG", LOG_ERR, eLogUnlockError, gLogForms_MsgApi, __FILE__, __LINE__);
	}

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
BOOL FgwMsgRoute_getRouteTable(
	HNET hFins,
	pFinsPduRouteTable route
	)
{
	pFgwShmemHandle handle = ((pFgwMsgHandle)hFins)->shmem;
	pFgwMsgSegment seg = (pFgwMsgSegment)handle->baseAddr->data;

	if ( FgwShmem_lock( handle) < 0 )
	{
		return FALSE;
	}

	*route = seg->routeTable;

	if ( FgwShmem_unlock( handle) < 0 )
	{
		FgwLog_reportSQ( "FGW-MSG", LOG_ERR, eLogUnlockError, gLogForms_MsgApi, __FILE__, __LINE__);
	}

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
BOOL FgwMsgRoute_setRouteTable(
	HNET hFins,
	DWORD offset,
	DWORD size,
	BYTE* newRoute
	)
{
	pFgwShmemHandle handle = ((pFgwMsgHandle)hFins)->shmem;
	pFgwMsgSegment seg = (pFgwMsgSegment)handle->baseAddr->data;

	if ( FgwShmem_lock( handle) < 0 )
	{
		return FALSE;
	}

	memcpy( ((BYTE*)&(seg->routeTable))+offset, newRoute, size);

	if ( FgwShmem_unlock( handle) < 0 )
	{
		FgwLog_reportSQ( "FGW-MSG", LOG_ERR, eLogUnlockError, gLogForms_MsgApi, __FILE__, __LINE__);
	}

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
BOOL FgwMsgRoute_clearRouteTable(
	HNET hFins,
	tRouteClearDirection clearDirection
	)
{
	pFgwShmemHandle handle = ((pFgwMsgHandle)hFins)->shmem;
	pFgwMsgSegment seg = (pFgwMsgSegment)handle->baseAddr->data;

	if ( FgwShmem_lock( handle) < 0 )
	{
		return FALSE;
	}

	{
		volatile pFinsPduRouteTable route = &(seg->routeTable);

		switch( clearDirection )
		{
		case eRouteClear_Both:
			memset( route, 0, sizeof(tFinsPduRouteTable));
			break;
		case eRouteClear_Local:
			memset( &route->ownNetworks, 0, sizeof(tFinsPduOwnNetworks));
			break;
		case eRouteClear_Relay:
			memset( &route->relayNetworks, 0, sizeof(tFinsPduRelayNetworks));
			break;
		default:
			break;
		}
	}

	if ( FgwShmem_unlock( handle) < 0 )
	{
		FgwLog_reportSQ( "FGW-MSG", LOG_ERR, eLogUnlockError, gLogForms_MsgApi, __FILE__, __LINE__);
	}

	return TRUE;
}
