/*
 * (c) Copyright OMRON Corporation 1998,2001-2002
 * ALl Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)

#include <sys/ioctl.h>

#include <Fgw/FgwShmem.h>
#include "finshead.h"
#include "finsgate.h"
#include "FgwMsgError.h"

/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pUnitTableRec FgwMsgUnit_searchUnit(
	pFgwMsgSegment seg,
	UNITID unitId
	)
{
	pUnitTableRec ut = seg->unitTable;
	pUnitTableRec uE = ut + cFGWMSG_MAXUNITS;

	while ( ut != uE )
	{
		if ( mFgwMsgUnit_isUse(ut) && (ut->unitId == unitId) )
			return ut;
		ut++;
	}

	mFgwError_pushMsgError(GW_ERROR_NO_PEER_UNIT);
	return NULL;
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pUnitTableRec FgwMsgUnit_searchNode(
	pFgwMsgSegment seg,
	NODEID nodeId
	)
{
	pUnitTableRec ut = seg->unitTable;
	pUnitTableRec uE = ut + cFGWMSG_MAXUNITS;

	while ( ut != uE )
	{
		if ( mFgwMsgUnit_isUse(ut) && (ut->nodeId == nodeId) )
			return ut;
		ut++;
	}

	return NULL;
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pUnitTableRec FgwMsgUnit_searchFree(
	pFgwMsgSegment seg
	)
{
	pUnitTableRec ut = seg->unitTable;
	pUnitTableRec uE = ut + cFGWMSG_MAXUNITS;

	while ( ut != uE )
	{
		if ( ! mFgwMsgUnit_isUse(ut) )
			return ut;
		ut++;
	}

	return NULL;
}
//----------------------------------------------------------
//----------------------------------------------------------
pUnitTableRec FgwMsgUnit_searchOneNetworkProvider(
	pFgwMsgSegment seg
	)
{
	pUnitTableRec utResult = NULL;
	pUnitTableRec ut = seg->unitTable;
	pUnitTableRec uE = ut + cFGWMSG_MAXUNITS;

	while ( ut != uE )
	{
		if ( mFgwMsgUnit_isUse(ut) && (ut->attribute == ATTR_NETWORK_PROVIDER) )
		{
			 if ( utResult != NULL )
				return NULL;

			 utResult = ut;
		}

		ut++;
	}

	return utResult;
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
BOOL FgwMsgUnit_remove(
	pFgwMsgSegment seg_nouse,
	pUnitTableRec ut
	)
{
	(void)seg_nouse;

	if ( ut->sock != -1 )
	{
		unlink(ut->sockAddr.sun_path);
		close(ut->sock);
		ut->sock = -1;
	}

	mFgwMsgUnit_offUse(ut);

	return TRUE;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
void FgwMsgUnit_removeByPid(
	pFgwMsgSegment seg,
	pid_t pid
	)
{
	pUnitTableRec ut = seg->unitTable;
	pUnitTableRec uE = ut + cFGWMSG_MAXUNITS;
	
	if ( pid == 0 )
		return;

	while ( ut != uE )
	{
		if ( ut->receiverProcess == pid )
		{
			FgwMsgUnit_remove(seg, ut);
		}

		ut++;
	}
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pUnitTableRec FgwMsgUnit_duplicateForSender(
	pFgwMsgSegment seg,
	UNITID unitId,
	const char* name_nouse
	)
{
	(void)name_nouse;

	//IF no exist the unit, return error
	pUnitTableRec	ut = FgwMsgUnit_searchUnit(seg, unitId);
	if ( ut == NULL )
		return NULL;

	//setup data
	ut->senderProcess = getpid();

	return ut;
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pUnitTableRec FgwMsgUnit_add(
	pFgwMsgSegment seg,
	UNITID unitId,
	const char* name
	)
{
	//IF already exist the unit, return error
	pUnitTableRec	ut = FgwMsgUnit_searchUnit(seg, unitId);
	if ( ut != NULL )
	{
		//Error: unit already exists
		mFgwError_pushMsgError(GW_ERROR_ENTRY_ALREADY_EXISTS);
		return NULL;
	}

	//Search free unit
	ut = FgwMsgUnit_searchFree(seg);
	if ( ut == NULL )
	{
		//Error: no room for new unit
		mFgwError_pushMsgError(GW_ERROR_NO_MORE_ENTRY_UNITS);
		return NULL;
	}

	//setup data
	ut->unitId = unitId;
	ut->receiverProcess = ut->senderProcess = getpid();
	ut->asyncEventRequire = FALSE;
	strncpy(ut->name, name, sizeof(ut->name));
	ut->name[sizeof(ut->name)-1] = '\0'; //fail safe

	//----- prepare socket address -----
	ut->sockAddr.sun_family = AF_UNIX;
	sprintf( ut->sockAddr.sun_path, cFGWMSG_SOCKLOCALBASEPATH "//%d", unitId);
	unlink(ut->sockAddr.sun_path);

	//----- open and bind socket -----
	ut->sock = socket(PF_UNIX, SOCK_DGRAM, 0);
	if ( ut->sock == -1 )
	{
		mFgwError_pushOsError();
		FgwMsgUnit_remove(seg, ut);
		return NULL;
	}

	{
		unsigned long	val = 1;
		ioctl( ut->sock, FIONBIO, &val );
	}
	
	if ( bind ( ut->sock, (struct sockaddr*)&ut->sockAddr, sizeof(ut->sockAddr)) == -1 )
	{
		mFgwError_pushOsError();
		FgwMsgUnit_remove(seg, ut);
		return NULL;
	}

	return ut;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
void FgwMsgUnit_initialize(
	pFgwMsgSegment seg
	)
{
	pUnitTableRec ut = seg->unitTable;
	pUnitTableRec uE = ut + cFGWMSG_MAXUNITS;

	while ( ut != uE )
	{
		mFgwMsgUnit_offUse(ut);
		ut++;
	}
}

