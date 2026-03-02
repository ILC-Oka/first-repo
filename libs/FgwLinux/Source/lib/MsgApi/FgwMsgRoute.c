/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights REserved
 */
#include <stdlib.h>

#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)

#include <string.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/FgwGenlib.h>
#include "finshead.h"
#include "finsgate.h"
#include "FgwProfile.h"

#include "FgwLog_MsgApi.h"

//local function
int readTwoNumericTableFileOnProfile( 
		const char* profileName,
		const char* section, 
		const char *entry, 
		int (*func)( pFgwMsgSegment seg, int arg1, int arg2), 
		void * seg
	);
int readThreeNumericTableFileOnProfile( 
		const char* profileName,
		const char* section, 
		const char *entry, 
		int (*func)( pFgwMsgSegment seg, int arg1, int arg2, int arg3), 
		void * seg
	);

//----------------------------------------------------------
//----------------------------------------------------------
pFinsPduOwnNetworksRec FgwMsgRoute_searchLocalNetworkByNetId(
	pFgwMsgSegment seg,
	NETID netId
	)
{
	pFinsPduOwnNetworksRec	rec = seg->routeTable.ownNetworks.rec;
	pFinsPduOwnNetworksRec	reE = rec + seg->routeTable.ownNetworks.numberOfNetworks;

	while( rec != reE )
	{
		if ( rec->netId == netId )
		{
			return rec;
		}

		rec++;
	}
	return NULL;
}
//----------------------------------------------------------
//----------------------------------------------------------
pFinsPduOwnNetworksRec FgwMsgRoute_searchLocalNetworkByUnitId(
	pFgwMsgSegment seg,
	UNITID unitId
	)
{
	pFinsPduOwnNetworksRec	rec = seg->routeTable.ownNetworks.rec;
	pFinsPduOwnNetworksRec	reE = rec + seg->routeTable.ownNetworks.numberOfNetworks;

	while( rec != reE )
	{
		if ( rec->unitId == unitId )
		{
			return rec;
		}

		rec++;
	}
	return NULL;
}
//----------------------------------------------------------
//----------------------------------------------------------
pFinsPduRelayNetworkRec FgwMsgRoute_searchRelayNetworkByNetId(
	pFgwMsgSegment seg,
	NETID netId
	)
{
	pFinsPduRelayNetworkRec		rec = seg->routeTable.relayNetworks.rec;
	pFinsPduRelayNetworkRec		reE = rec + seg->routeTable.relayNetworks.numberOfNetworks;

	while( rec != reE )
	{
		if ( rec->destNetId == netId )
		{
			return rec;
		}

		rec++;
	}
	return NULL;
}
/*----------------------------------------------------------
 * FgwMsgRoute_addLocalNetworkByProfile(); 
 *		CAUTION: segment must be locked
 *----------------------------------------------------------*/
static int FgwMsgRoute_addLocalNetworkByProfile(
	pFgwMsgSegment seg,
	int arg1,
	int arg2
	)
{
	pFinsPduOwnNetworksRec	rec  = seg->routeTable.ownNetworks.rec;
	int 					imax = seg->routeTable.ownNetworks.numberOfNetworks;

	//printf("Local_add(%d, %d)\n", arg1, arg2);

	//---------------------------------
	//check the duplication of NetIDs
	//---------------------------------
	while ( imax-- > 0 )
	{
		if (rec->netId == arg1)
		{
			FgwLog_reportSQ( "FGW-MSG", LOG_WARNING, eLogDuplicateNetOnLocalTable, gLogForms_MsgApi, arg1 );
			return 0;
		}
		rec++;
	}

	//---------------------------------
	//put on a new record
	//---------------------------------
	rec->netId  = arg1;
	rec->unitId = arg2;
	(seg->routeTable.ownNetworks.numberOfNetworks)++;
	return 1;
}
/*----------------------------------------------------------
 * FgwMsgRoute_addRelayNetworkByProfile(); 
 *		CAUTION: segment must be locked
 *----------------------------------------------------------*/
static int FgwMsgRoute_addRelayNetworkByProfile(
	pFgwMsgSegment seg,
	int arg1,
	int arg2,
	int arg3
	)
{
	pFinsPduRelayNetworks relay = &(seg->routeTable.relayNetworks);
	pFinsPduRelayNetworkRec rec = &(relay->rec[relay->numberOfNetworks++]);
	//printf("Relay_add(%d, %d, %d)\n", arg1, arg2, arg3);

	rec->destNetId   = arg1;
	rec->relayNetId  = arg2;
	rec->relayNodeId = arg3;

	return 1;
}

//----------------------------------------------------------
//----------------------------------------------------------
static void FgwMsgRoute_initialize(
	pFgwMsgSegment seg
	)
{
	memset( &(seg->routeTable), 0, sizeof(tFinsPduRouteTable) );
	seg->routeTable.ownNetworks.GCT = C_FINS_PCI_GCT_DEFAULT_VALUE;
}

/*----------------------------------------------------------
 * FgwMsgRoute_loadFromProfile(); 
 *----------------------------------------------------------*/
BOOL FgwMsgRoute_loadFromProfile(
	pFgwMsgSegment seg
	)
{
	int countEntry;
	
	/**/
	FgwMsgRoute_initialize(seg);

	/**/
	readTwoNumericTableFileOnProfile( cFGWMSGPROFILE_FILENAME, 
						cFGWMSGPROFILE_ROUTETABLESECTION,
						cFGWMSGPROFILE_LOCALNETWORKS,
						FgwMsgRoute_addLocalNetworkByProfile, seg);

	countEntry =  readThreeNumericTableFileOnProfile( cFGWMSGPROFILE_FILENAME, 
						cFGWMSGPROFILE_ROUTETABLESECTION,
						cFGWMSGPROFILE_RELAYNETWORKS,
						FgwMsgRoute_addRelayNetworkByProfile, seg);

///////////////DEBUG
#ifdef DEBUG
	{
		int indexTemp;
		pFinsPduOwnNetworks local;
		pFinsPduRelayNetworks relay;

		printf("RouteTable loaded from profile\n");

		local = &seg->routeTable.ownNetworks;
		printf("LocalNetworks #%d:", local->numberOfNetworks);
		for(indexTemp = 0; indexTemp < local->numberOfNetworks;indexTemp++)
		{
			printf("(%d,%d)", 
					local->rec[indexTemp].netId, 
					local->rec[indexTemp].unitId);
		}
		printf("\n");

		relay = &seg->routeTable.relayNetworks;
		printf("RelayNetworks #%d:", relay->numberOfNetworks);
		for(indexTemp = 0; indexTemp < relay->numberOfNetworks;indexTemp++)
		{
			printf("(%d,%d, %d)", 
					relay->rec[indexTemp].destNetId, 
					relay->rec[indexTemp].relayNetId, 
					relay->rec[indexTemp].relayNodeId
					);
		}
		printf("\n");
	}
#endif //DEBUG
///////////////DEBUG

	return ( countEntry >= 0 ) ? TRUE: FALSE;
}

#if 0
/*----------------------------------------------------------
 * FinsGateRoute_convertRelayToFinsPdu():
 *		 
 *----------------------------------------------------------*/
BOOLEAN FinsGateRoute_convertRelayToFinsPdu( 
		pFinsPduRelayNetworks relayNet,
		pApiError error
	)
{
	pFinsGateSegment seg;
	BYTE count = 0;
	tIndex index;
	pRouteTableRec route;
	pFinsPduReleayNetworkRec rec = relayNet->rec;
	WORD status;

	/**/
	if ( (seg = FinsGateSegment_get(&status)) == NULL){
		mApiError_set( error, eApiErrorFinsGate, eApiErrorSystem, status);
		return cBoolFalse;
	}

	if ( ! FinsGateMutex_enter( error ) )
		return cBoolFalse;

	route = seg->routeTable;
	
	/**/
	for ( index = seg->routeMax; index; index--, route++){
		if ( mFinsGateRoute_isUse(route) ) {
			rec->destNetId = route->destNetId;
			rec->relayNetId = route->relayNode.netId;
			rec->relayNodeId = route->relayNode.nodeId;
			rec++;
			count++;
		}
	}
	relayNet->numberOfNetworks = count;

	FinsGateMutex_leave();
	return cBoolTrue;
}
/*----------------------------------------------------------
 * FinsGateRoute_convertFromFinsPdu():
 *		
 *		
 *----------------------------------------------------------*/
BOOLEAN FinsGateRoute_convertFromFinsPdu( 
		pFinsPduRelayNetworks relayNet,
		pApiError error 
	)
{
	pFinsGateSegment seg;
	pFinsPduReleayNetworkRec rec;
	int count;
	WORD status;

	/**/
	if ( (seg = FinsGateSegment_get(&status)) == NULL){
		mApiError_set( error, eApiErrorFinsGate, eApiErrorSystem, status);
		return cBoolFalse;
	}

	if ( ! FinsGateMutex_enter( error ) )
		return cBoolFalse;

	/**/
	//FinsGateRoute_initialize(seg);

	/**/
	rec = relayNet->rec;
	for ( count = relayNet->numberOfNetworks; count ; count--, rec++)
		FinsGateRoute_set( seg,(int)rec->destNetId,(int)rec->relayNetId,
					(int)rec->relayNodeId);

	FinsGateMutex_leave();

	return cBoolTrue;
}
#endif //0
/*--------------------------------------------------
 * getThreeNumericPair()
 *			action(arg, num1, num2, num3)
 *--------------------------------------------------*/
static int getThreeNumericPair(
		char* string,		/*, ','*/
		int (*action)(),	/**/
		void* arg			/* */
	)
{
#define SEPARATOR	",.)( \t\n"
	uint_t numeric1;
	uint_t numeric2;
	uint_t numeric3;
	char *bp = string;
	int count = 0;
	
	if (( string == NULL ) || (strlen(string) == 0) )
		return count;

	bp = strtok( bp, SEPARATOR );
	do {
		/* */
		if ( ! FgwStringToNumeric( bp, (int*)&numeric1, 0 ) )
			goto OlSyntaxError;
		/* */
		if ( (bp = strtok(NULL, SEPARATOR)) == NULL )
			goto OlSyntaxError;
		if ( ! FgwStringToNumeric( bp, (int*)&numeric2, 0 ) )
			goto OlSyntaxError;
		/* */
		if ( (bp = strtok(NULL, SEPARATOR)) == NULL )
			goto OlSyntaxError;
		if ( ! FgwStringToNumeric( bp, (int*)&numeric3, 0 ) )
			goto OlSyntaxError;
		count++;
		(*action)(arg, numeric1, numeric2, numeric3);
	} while((bp = strtok(NULL, SEPARATOR)) != NULL);
	
	return count;

OlSyntaxError:
	FgwLog_reportSQ( "FGW-MSG", LOG_WARNING, eLogSyntaxErrorThreePair, gLogForms_MsgApi, bp );
	return count;
}
/*----------------------------------------------------------
 * readThreeNumericTableFileOnProfile():
 *----------------------------------------------------------*/
int readThreeNumericTableFileOnProfile( 
		const char* profileName,
		const char* section, 
		const char *entry, 
		int (*func)(), 
		void * seg
	)
{
	char str[256];
	int ret;

	/**/
	ret = GetPrivateProfileString(section,entry,"",str,sizeof str,profileName);
	if ( ret == -1)
	{
		FgwLog_reportSQ( "FGW-MSG", LOG_WARNING, eLogNotFoundRouteTable, gLogForms_MsgApi, profileName );
		return -1;
	}

	return	getThreeNumericPair(str, func, seg);
}
/*--------------------------------------------------
 * getTwoNumericPair()
 *			action(arg, num1, num2)
 *--------------------------------------------------*/
static int getTwoNumericPair(
		char* string,		/*, ','*/
		int (*action)(),	/**/
		void* arg			/* */
	)
{
#define SEPARATOR	",.)( \t\n"
	uint_t numeric1;
	uint_t numeric2;
	char *bp = string;
	int count = 0;
	
	if (( string == NULL ) || (strlen(string) == 0) )
		return count;
	bp = strtok( bp, SEPARATOR );
	do {
		/* */
		if ( ! FgwStringToNumeric( bp, (int*)&numeric1, 0 ) )
			goto OlSyntaxError;
		/* */
		if ( (bp = strtok(NULL, SEPARATOR)) == NULL )
			goto OlSyntaxError;
		if ( ! FgwStringToNumeric( bp, (int*)&numeric2, 0 ) )
			goto OlSyntaxError;
		count++;
		(*action)(arg, numeric1, numeric2);
	} while((bp = strtok(NULL, SEPARATOR)) != NULL);
	
	return count;

OlSyntaxError:
	FgwLog_reportSQ( "FGW-MSG", LOG_WARNING, eLogSyntaxErrorTwoPair, gLogForms_MsgApi, bp );
	return count;
}
/*----------------------------------------------------------
 * readTwoNumericTableFileOnProfile():
 *----------------------------------------------------------*/
int readTwoNumericTableFileOnProfile( 
		const char* profileName,
		const char* section, 
		const char *entry, 
		int (*func)(), 
		void * seg
	)
{
	char str[256];
	int ret;

	/**/
	ret = GetPrivateProfileString(section,entry,"",str,sizeof str,profileName);
	if ( ret == -1)
	{
		FgwLog_reportSQ( "FGW-MSG", LOG_WARNING, eLogNotFoundRouteTable, gLogForms_MsgApi, profileName );
		return -1;
	}

	return getTwoNumericPair(str, func, seg);
}
