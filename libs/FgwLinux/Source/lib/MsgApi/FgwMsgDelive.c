/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)
#include <Fgw/FgwShmem.h>
#include "finshead.h"
#include "finsgate.h"
#include "FgwMsgError.h"

//----------------------------------------------------------
//----------------------------------------------------------
static BOOL FgwMsgDelive_isLocalNetwork(
	pFgwMsgSegment seg,
	NETID netId
	)
{
	if ( netId == 0 )
		return TRUE;

	return (FgwMsgRoute_searchLocalNetworkByNetId(seg, netId) != NULL);
}
//----------------------------------------------------------
//----------------------------------------------------------
static BOOL FgwMsgDelive_isLocalNode(
	pFgwMsgSegment seg,
	NETID netId,
	NODEID nodeId
	)
{
	if ( netId != 0 )
	{
		pFinsPduOwnNetworksRec	localNet = FgwMsgRoute_searchLocalNetworkByNetId( seg, netId );
		if ( localNet == NULL )
			return FALSE;

		if ( nodeId != 0 )
		{
			pUnitTableRec	ut = FgwMsgUnit_searchUnit( seg, localNet->unitId);
			if ( ut == NULL )
				return FALSE;

			return ( ut->nodeId == nodeId );
		}

		return TRUE;
	}

	if ( nodeId == 0 )
		return TRUE;

	if ( FgwMsgUnit_searchNode( seg, nodeId) == NULL )
		return FALSE;

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
static pUnitTableRec FgwMsgDelive_searchNetworkProviderByNetId(
	pFgwMsgSegment seg,
	NETID netId
	)
{
	pFinsPduOwnNetworksRec local;

	if ( netId == 0 )
	{
		return FgwMsgUnit_searchOneNetworkProvider( seg );
	}

	local = FgwMsgRoute_searchLocalNetworkByNetId( seg, netId );
	if( local == NULL)
		return NULL;

	return FgwMsgUnit_searchUnit( seg, local->unitId);
}
//----------------------------------------------------------
//----------------------------------------------------------
static pUnitTableRec FgwMsgDelive_queryOwnNode(
	pFgwMsgSegment seg,
	LPFINSHEAD head
	)
{
#ifdef DEBUG
	printf("Deliver: Local Unit on Local Node\n");
#endif

	//.........................
	// Local node
	//.........................
	mSetProperty(head->gwPci, C_PROPERTY_TO_LOCAL_UNIT);
	mResetProperty(head->gwPci, C_PROPERTY_TO_OTHER_NODE | C_PROPERTY_TO_OTHER_NET);
	if ( head->gwPci.usProtoType == C_PROTOCOL_FINS )
	{
		head->gwPci.u.relay.byNetAddr = 0;
		head->gwPci.u.relay.byNodeAddr = 0;
	}

	if ( (mIsFromApplication(head)&&mIsFinsCommand(head)) && (!mTestProperty(head->gwPci, C_PROPERTY_LOCAL_MESSAGE)))
	{
		mStampSourceAddress(head, 0, 0, head->gwPci.byLocalSU);
	}

	if ( head->finsPci.DA2 != C_FINS_PCI_DA2_NETWORK_UNIT)
	{
		head->gwPci.byLocalDU = head->finsPci.DA2;
	}
	else
	{
		UNITID localDu;

		if ( !mIsFromApplication(head) && head->finsPci.DNA==0 )
		{
			localDu = head->gwPci.byLocalSU;
		}
		else
		{
			pUnitTableRec ut;

			ut = FgwMsgDelive_searchNetworkProviderByNetId( seg, head->finsPci.DNA );
			if ( ut == NULL )
			{
				mFgwError_pushMsgError(GW_ERROR_ROUTE_ILLOGICAL);
				return NULL;
			}
			localDu = ut->unitId;
		}
		head->gwPci.byLocalDU = localDu;
	}

	//find a unit from UnitTable
	return FgwMsgUnit_searchUnit( seg, head->gwPci.byLocalDU);
}
//----------------------------------------------------------
//----------------------------------------------------------
static pUnitTableRec FgwMsgDelive_queryOtherNode(
	pFgwMsgSegment seg,
	LPFINSHEAD head
	)
{
	pUnitTableRec ut;
	UNITID localDu;

#ifdef DEBUG
	printf("Deliver: Other Node on Local Network\n");
#endif

	if ( (head->finsPci.DNA == 0) && (! mIsFinsCommand(head)) )
	{
		localDu = head->gwPci.byLocalDU;
	}
	else
	{
		ut = FgwMsgDelive_searchNetworkProviderByNetId( seg, head->finsPci.DNA);
		if ( ut == NULL )
		{
			mFgwError_pushMsgError(GW_ERROR_ROUTE_ILLOGICAL);
			return NULL;
		}
		localDu = ut->unitId;
	}

	ut =  FgwMsgUnit_searchUnit( seg, localDu);
	if ( ut == NULL )
	{
		//lasterror setted by FgwMsgUnit_searchUnit()
		return NULL;
	}

	mSetProperty(head->gwPci, C_PROPERTY_TO_OTHER_NODE);
	mResetProperty(head->gwPci, C_PROPERTY_TO_LOCAL_UNIT|C_PROPERTY_TO_OTHER_NET);
	head->gwPci.byLocalDU = localDu;

	if ( mIsFromApplication(head) && mIsFinsCommand(head) )
	{
		mStampSourceAddress(head, head->finsPci.DNA, ut->nodeId, head->gwPci.byLocalSU);
	}
	return ut;
}
//----------------------------------------------------------
//----------------------------------------------------------
static pUnitTableRec FgwMsgDelive_queryOtherNetwork(
	pFgwMsgSegment seg,
	LPFINSHEAD head
	)
{
	pFinsPduRelayNetworkRec relay;
	pFinsPduOwnNetworksRec local;
	pUnitTableRec ut;

#ifdef DEBUG
	printf("Deliver: Relay Network\n");
#endif

	relay = FgwMsgRoute_searchRelayNetworkByNetId(seg, head->finsPci.DNA);
	if ( relay == NULL )
	{
		mFgwError_pushMsgError(GW_ERROR_ROUTE_ILLOGICAL);
		return NULL;
	}

	local = FgwMsgRoute_searchLocalNetworkByNetId(seg, relay->relayNetId);
	if ( local == NULL )
	{
		mFgwError_pushMsgError(GW_ERROR_ROUTE_ILLOGICAL);
		return NULL;
	}

	ut =  FgwMsgUnit_searchUnit( seg, local->unitId);
	if ( ut == NULL )
	{
		//lasterror setted by FgwMsgUnit_searchUnit()
		return NULL;
	}

	mSetProperty(head->gwPci, C_PROPERTY_TO_OTHER_NET);
	mResetProperty(head->gwPci, C_PROPERTY_TO_LOCAL_UNIT|C_PROPERTY_TO_OTHER_NODE);
	head->gwPci.byLocalDU = ut->unitId;
	head->gwPci.u.relay.byNetAddr = relay->relayNetId;
	head->gwPci.u.relay.byNodeAddr = relay->relayNodeId;

	if ( mIsFromApplication(head) && mIsFinsCommand(head))
	{
		mStampSourceAddress(head, local->netId, ut->nodeId, head->gwPci.byLocalSU);
	}

	if ( ! mIsFromApplication(head) )
	{
		if ( head->finsPci.GCT == 0 )
		{
			//ERROR consume GCT
			mFgwError_pushMsgError(GW_ERROR_CONSUME_GCT);
			return NULL;
		}
		head->finsPci.GCT--;
	}

	return ut;
}
//----------------------------------------------------------
//----------------------------------------------------------
pUnitTableRec FgwMsgDelive_queryDestination(
	pFgwMsgHandle hNet,
	register LPFINSHEAD head
	)
{
	pFgwShmemHandle handle = hNet->shmem;
	UNITID savedLocalDU = head->gwPci.byLocalDU;

	if ( mTestProperty(head->gwPci, C_PROPERTY_LOCAL_MESSAGE)&&(head->gwPci.usProtoType == C_PROTOCOL_FINS))
	{
		head->gwPci.u.relay.byNetAddr = head->finsPci.DNA;
		head->gwPci.u.relay.byNodeAddr = head->finsPci.DA1;
	}

	if ( hNet->ut->attribute == ATTR_NORMAL_UNIT )
	{
		mSetProperty(head->gwPci, C_PROPERTY_FROM_APPLICATION);
	}
	else
	{	
		mResetProperty(head->gwPci, C_PROPERTY_FROM_APPLICATION);
	}

	head->gwPci.byLocalSU = hNet->ut->unitId;

	//-------------------------
	//Lock the Shared Memory
	//-------------------------
	if ( FgwShmem_lock(handle) < 0 )
	{
		//printf("Lock failed\n");
		mFgwError_pushMsgError(GW_ERROR_WAIT_MUTEX_FAILED);
		return NULL;
	}

	{
		volatile pFgwMsgSegment		seg = (pFgwMsgSegment)handle->baseAddr->data;
		pUnitTableRec	ut;

		//.........................
		// Check DNA as relay network
		//.........................
		if ( ! FgwMsgDelive_isLocalNetwork(seg, head->finsPci.DNA) )
		{
			//.........................
			// Another network(relayed)
			//.........................
			ut = FgwMsgDelive_queryOtherNetwork( seg, head);
			goto lReturn;
		}

		//.........................
		// Check the Broadcast
		//.........................
		if ( head->finsPci.DA1 == C_FINS_PCI_DA1_BROADCAST)
		{
			mSetProperty(head->gwPci, C_PROPERTY_BROADCAST);
			ut = FgwMsgDelive_queryOwnNode( seg, head );
			goto lReturn;
		}

		//.........................
		// other node on Local net
		//.........................
		if ( ! FgwMsgDelive_isLocalNode(seg, head->finsPci.DNA, head->finsPci.DA1) )
		{
			//.........................
			// Another node(loal net)
			//.........................
			ut = FgwMsgDelive_queryOtherNode( seg, head);
			goto lReturn;
		}

		//.........................
		// Local node
		//.........................
		ut = FgwMsgDelive_queryOwnNode( seg, head );

lReturn:
		if ( (mTestProperty(head->gwPci, C_PROPERTY_LOCAL_MESSAGE))
		||   (head->gwPci.usProtoType != C_PROTOCOL_FINS) )
		{
			head->gwPci.byLocalDU = savedLocalDU;
			ut = FgwMsgUnit_searchUnit( seg, head->gwPci.byLocalDU);
		}

		//-------------------------
		//unlock the Shared Memory
		//-------------------------
		if ( FgwShmem_unlock(handle) < 0 )
		{
			return NULL;
		}

		return ut;
	}
}
