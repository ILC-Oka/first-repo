/*
 *	(c) Copyright OMRON Corporation 1995
 *		All Rights Reserved.
 */
/*
 *	finsgate.h;
 */
#ifndef _finsgate_h_
#define _finsgate_h_

//#pragma message(__FILE__)

#include	<stdio.h>
#include	<errno.h>
#include	<string.h>
#include	<signal.h>
#include	<time.h>
#include <sys/socket.h>
#include <sys/un.h>

#include	<Fgw/FgwConfig.h>
#include	<Fgw/FgwShmem.h>
#include	<Fgw/FgwTimer.h>
#include	"finsgw.h"
#include	"finspdu.h"

//typedef char tIndex;		/**/

/*=====================================================================
 *			UnitTable: 
 *=====================================================================*/
/*----------------------------------------------------------
 * typedef UnitTableRec; 
 *----------------------------------------------------------*/
typedef struct
{
	UNITID unitId;			/**/
	int sock;
	struct sockaddr_un sockAddr;
	pid_t receiverProcess;
	pid_t senderProcess;
	BOOL asyncEventRequire;
	int signalNumber;		//Signal number for asynchronous event
	char 	name[cFGWMSG_APPNAMELENGTH+1];	//application name
	DWORD attribute;
	NODEID nodeId;
	DWORD messageSize;
	DWORD supportProtocol;
} tUnitTableRec, *pUnitTableRec;

#define ATTR_NORMAL_UNIT	(0x01)
#define ATTR_NETWORK_PROVIDER (0x02)
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
#define mFgwMsgUnit_offUse(uNIT)		((uNIT)->receiverProcess = (pid_t)0x00)
#define mFgwMsgUnit_isUse(uNIT)		((uNIT)->receiverProcess != (pid_t)0x00)
/*=====================================================================
 *			FgwMsgSegment: 
 *=====================================================================*/
//static BYTE vFgwMsgSegmentCatalogName[] = {11,"FinsSegment"};		
#define cFgwMsgSegmentName "FgwMsgSegment"

#define cFinsGate_DuMax			25		/**/
#define cFinsGate_IoMax 		 3		/**/
#define cFinsGate_RouteMax		20		/**/
/*----------------------------------------------------------
 * typedef FgwMsgSegment; 
 *----------------------------------------------------------*/
typedef struct
{
	//WORD 			duMax;			/**/
	WORD			unitMax;		/**/
	//WORD			ioMax;			/**/
	//WORD			routeMax;		/**/
	tUnitTableRec	unitTable[cFGWMSG_MAXUNITS];	/**/
	tFinsPduRouteTable routeTable;
} tFgwMsgSegment, *pFgwMsgSegment;
/*=====================================================================
 *=====================================================================*/
//==========================================================
//==========================================================
typedef struct _tagFgwMsgHandle
{
	pFgwShmemHandle shmem;
	pUnitTableRec ut;
	pFgwTimerObj timerObj;
} tFgwMsgHandle, *pFgwMsgHandle;

#define mStampSourceAddress(pHead, net, node, unit)		\
			{\
				(pHead)->finsPci.SNA = (net);\
				(pHead)->finsPci.SA1 = (node);\
				(pHead)->finsPci.SA2 = (unit);\
			}

/*=====================================================================
 * 			API : 
 *=====================================================================*/
/*=====================================================================
 *			Function Prototypes
 *=====================================================================*/
/*----------------------------------------------------------
 * (FgwMsgSegment_)
 *----------------------------------------------------------*/
pFgwShmemHandle FgwMsgSegment_open();
void FgwMsgSegment_close(
	pFgwShmemHandle handle
	);
/*----------------------------------------------------------
 * 	(FgwMsgUnit_)
 *----------------------------------------------------------*/
pUnitTableRec FgwMsgUnit_searchUnit(
	pFgwMsgSegment seg,
	UNITID unitId
	);
pUnitTableRec FgwMsgUnit_searchNode(
	pFgwMsgSegment seg,
	NODEID nodeId
	);
pUnitTableRec FgwMsgUnit_searchOneNetworkProvider(
	pFgwMsgSegment seg
	);
BOOL FgwMsgUnit_remove(
	pFgwMsgSegment seg,
	pUnitTableRec ut
	);
void FgwMsgUnit_removeByPid(
	pFgwMsgSegment seg,
	pid_t pid
	);
pUnitTableRec FgwMsgUnit_duplicateForSender(
	pFgwMsgSegment seg,
	UNITID unitId,
	const char* name
	);
pUnitTableRec FgwMsgUnit_add(
	pFgwMsgSegment seg,
	UNITID unitId,
	const char* name
	);
void FgwMsgUnit_initUnitTable();
void FgwMsgUnit_peepUnitTable();
/*----------------------------------------------------------
 * (FinsGateRoute_)
 *----------------------------------------------------------*/
pFinsPduOwnNetworksRec FgwMsgRoute_searchLocalNetworkByNetId(
	pFgwMsgSegment seg,
	NETID netId
	);
pFinsPduOwnNetworksRec FgwMsgRoute_searchLocalNetworkByUnitId(
	pFgwMsgSegment seg,
	UNITID unitId
	);
pFinsPduRelayNetworkRec FgwMsgRoute_searchRelayNetworkByNetId(
	pFgwMsgSegment seg,
	NETID netId
	);
BOOL FgwMsgRoute_loadFromProfile(
	pFgwMsgSegment seg
	);
BOOL FgwMsgRoute_storeToProfile(
	HNET hFins
	);
BOOL FgwMsgRoute_getRouteTable(
	HNET hFins,
	pFinsPduRouteTable route
	);
BOOL FgwMsgRoute_setRouteTable(
	HNET hFins,
	DWORD offset,
	DWORD size,
	BYTE* newRoute
	);
BOOL FgwMsgRoute_clearRouteTable(
	HNET hFins,
	tRouteClearDirection clearDirection
	);
/*----------------------------------------------------------
 * (FgwMsgDelive_)
 *----------------------------------------------------------*/
pUnitTableRec FgwMsgDelive_queryDestination(
	pFgwMsgHandle hNet,
	LPFINSHEAD head
	);
#if 0
/*----------------------------------------------------------
 * (FgwMsgSegment_)
 *----------------------------------------------------------*/
void 				FgwMsgSegment_initialize(pFgwMsgSegment);
pFgwMsgSegment	FgwMsgSegment_get(WORD*);
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
BOOLEAN 			FinsGate_sendData(pFinsGateIf, pFinsHead, char *, 
							uint_t, pApiError);
BOOLEAN 			FinsGate_receiveData(pFinsGateIf, pFinsHead, void *, 
							uint_t*, WORD, pApiError);
pUnitTableRec 		FinsGateDeliver_queryDestination( pFgwMsgSegment, 
							pFinsGatePci, pFinsPci, WORD*);

#endif //0
#endif /*_finsgate_h_*/
