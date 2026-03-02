/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#include <sys/proxy.h>
#endif //defined(__QNX__)

#include <errno.h>
#include <stdio.h>
#include "EvtMemPrivate.h"
#include <Fgw/FgwError.h>
#include "EmEvent.h"


void _printCondition(
	pEmConditionPrivate cond
	);

//-----------------------------------------------------------
//-----------------------------------------------------------
BOOL EmCondition_setNormal(
	pFgwEmMemoryHandle handle,
	pEM_CONDITION cond,
	int freeIndex
	)
{
	int mapOffset = cond->sInAddr.dwWordOffset;
	pEmConditionPrivate freeCond = &handle->conditionBase[freeIndex];
	short* map;

	if  ( handle->conditionMapBase == NULL )
	{
		return FALSE;
	}

	map = &handle->conditionMapBase[mapOffset];

	//setup all member of tEmConditionPrivate
	freeCond->type = eEmConditionType_Normal;
	freeCond->u.normalCondition = *cond;
	freeCond->sInAddr = cond->sInAddr;

	//link this condition to condition-map
	freeCond->next = *map;
	*map = freeIndex;

	return TRUE;
}
#if defined(__QNX__)
//-----------------------------------------------------------
//-----------------------------------------------------------
BOOL EmCondition_setSoftWire(
	pFgwEmMemoryHandle handle,
	pEM_ADDRESS address,
	pEmSoftWireCondition cond,
	int freeIndex
	)
{
	int mapOffset = address->dwWordOffset;
	pEmConditionPrivate freeCond = &handle->conditionBase[freeIndex];
	short* map = &handle->conditionMapBase[mapOffset];

	//setup all member of tEmConditionPrivate
	freeCond->type = eEmConditionType_SoftWire;
	freeCond->u.softWireCondition = *cond;
	freeCond->sInAddr = *address;

	//link this condition to condition-map
	freeCond->next = *map;
	*map = freeIndex;

	return TRUE;
}
#endif //defined(__QNX__)
#if 0
//-----------------------------------------------------------
//-----------------------------------------------------------
BOOL EmCondition_set(
	pFgwEmMemoryHandle handle,
	pEM_CONDITION cond,
	int freeIndex
	)
{
	pFgwEmMemorySegment seg = handle->seg;
	int mapOffset = cond->sInAddr.dwWordOffset;
	pEM_CONDITION freeCond = &handle->conditionBase[freeIndex];
	short* map = &handle->conditionMapBase[mapOffset];

	*freeCond = *cond;
	freeCond->next = *map;
	*map = freeIndex;

	return TRUE;
}
#endif //0
//-----------------------------------------------------------
//-----------------------------------------------------------
void EmCondition_putFree(
	pFgwEmMemoryHandle handle,
	pFgwEmMemorySegment seg,
	int index
	)
{
	int* freeHead = &seg->conditionFreeList;
	pEmConditionPrivate cond = &(handle->conditionBase[index]);
	cond->next = *freeHead;
	*freeHead = index;
}
//-----------------------------------------------------------
//-----------------------------------------------------------
BOOL EmCondition_initialize(
	pFgwEmMemoryHandle handle
	)
{
	DWORD	index;
	//pEM_CONDITION condPtr = handle->conditionBase;
	//pEmConditionPrivate condPtr = handle->conditionBase;
	DWORD numConditions = handle->seg->numConditions;
	int* condHead = &handle->seg->conditionFreeList;

	if ( handle->conditionMapBase == NULL )
	{
		return FALSE;
	}

	*condHead = -1;

	for ( index = 0; index < numConditions; index++)
	{
		EmCondition_putFree( handle, handle->seg, index );
	}

	for( index = 0; index < handle->seg->numMemoryChanels; index++)
	{
		handle->conditionMapBase[index] = -1;
	}

	return TRUE;
}
//-----------------------------------------------------------
//-----------------------------------------------------------
BOOL EmCondition_removeCondition(
	pFgwEmMemoryHandle handle,
	pFgwEmMemorySegment seg,
	int index
	)
{
	pEmConditionPrivate cond = &handle->conditionBase[index];
	int mapOffset = cond->sInAddr.dwWordOffset;
	short* map;
	BOOL bFound = FALSE;

	if ( handle->conditionMapBase == NULL )
	{
		return FALSE;
	}

	map = &handle->conditionMapBase[mapOffset];

	//----------------------------------------
	// remove condition from ConditionMap
	//----------------------------------------
	for ( ; *map != -1; )
	{
		if ( *map == index )
		{
			*map = cond->next;
			bFound = TRUE;
		}
		else
		{
			map = &(handle->conditionBase[*map].next);
		}
	}
	if ( ! bFound )
	{
		mFgwError_pushPoint();
		return FALSE;
	}

	//----------------------------------------
	// put Condition free
	//----------------------------------------
#if defined(__QNX__)
	switch (cond->type)
	{
	case eEmConditionType_Normal:
		{
			pEM_CONDITION condP = &cond->u.normalCondition;
			if ( condP->sSendObj.eventRequireType == eEventRequireType_Proxy )
			{
				qnx_proxy_detach(condP->sSendObj.u.proxyPid);
			}
		}
		break;
	case eEmConditionType_SoftWire:
		{
			pEmSoftWireCondition condP = &cond->u.softWireCondition;
			int index;
			for ( index = 0; index < cWORDBITWIDTH; index++ )
			{
				if ( condP->notify[index].on != 0 )
					qnx_proxy_detach(condP->notify[index].on);
				if ( condP->notify[index].off != 0 )
					qnx_proxy_detach(condP->notify[index].off);
			}
		}
		break;
	}
#endif //defined(__QNX__)

	memset(cond, 0, sizeof(tEmConditionPrivate));
	EmCondition_putFree( handle, seg, index );

	return TRUE;
}
//-----------------------------------------------------------
//-----------------------------------------------------------
int EmCondition_getFree(
	pFgwEmMemoryHandle handle,
	pFgwEmMemorySegment seg
	)
{
	int resultIndex;
	int* freeHead = &seg->conditionFreeList;
	//pEM_CONDITION cond = handle->conditionBase;
	pEmConditionPrivate cond = handle->conditionBase;

	resultIndex = *freeHead;
	if ( resultIndex != -1 )
	{
		*freeHead = cond[resultIndex].next;
		cond[resultIndex].next = -1;
	}
	return resultIndex;
}
//-----------------------------------------------------------
//-----------------------------------------------------------
EXPORT BOOL Em_setCondition(
	HANDLE			hMem,			//
	PDWORD			pdwCndId,		//
	pEM_CONDITION	psCnd
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	int freeCondIndex;
	BOOL bResult = FALSE;

	//-----------------------------------
	//Lock the memory
	//-----------------------------------
	if ( FgwShmem_lock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
		return FALSE;
	}

	//-----------------------------------
	//get a free condition
	//-----------------------------------
	freeCondIndex = EmCondition_getFree( hmem, hmem->seg);
	if ( freeCondIndex == -1 )
	{
		mFgwError_pushPoint();
		goto lUnlock;
	}

	//-----------------------------------
	// set Condition on Condition map
	//-----------------------------------
	EmCondition_setNormal( hmem, psCnd, freeCondIndex);

	*pdwCndId = freeCondIndex;

	bResult = TRUE;

lUnlock:
	//-----------------------------------
	//Unlock the memory
	//-----------------------------------
	if ( FgwShmem_unlock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
		return FALSE;
	}
	return bResult;
}
#if defined(__QNX__)
//-----------------------------------------------------------
//-----------------------------------------------------------
EXPORT BOOL Em_setSoftWireCondition(
	HANDLE			hMem,			//IN: memory handle
	pEM_ADDRESS		address,		//IN: memory address
	pEmSoftWireCondition	cond,	//IN: condition
	PDWORD			pdwCndId		//OUT: condition ID
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	int freeCondIndex;
	BOOL bResult = FALSE;

	//-----------------------------------
	//Lock the memory
	//-----------------------------------
	if ( FgwShmem_lock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
		return FALSE;
	}

	//-----------------------------------
	//get a free condition
	//-----------------------------------
	freeCondIndex = EmCondition_getFree( hmem, hmem->seg);
	if ( freeCondIndex == -1 )
	{
		mFgwError_pushPoint();
		goto lUnlock;
	}

	//-----------------------------------
	// set Condition on Condition map
	//-----------------------------------
	EmCondition_setSoftWire( hmem, address, cond, freeCondIndex);

	*pdwCndId = freeCondIndex;

	bResult = TRUE;

lUnlock:
	//-----------------------------------
	//Unlock the memory
	//-----------------------------------
	if ( FgwShmem_unlock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
		return FALSE;
	}
	return bResult;
}
#endif //defined(__QNX__)
//-----------------------------------------------------------
//-----------------------------------------------------------
EXPORT BOOL Em_clearCondition(
	HANDLE	hMem,
	DWORD	dwCndId
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	pFgwEmMemorySegment seg = hmem->seg;
	BOOL bResult;

	//-----------------------------------
	//Lock the memory
	//-----------------------------------
	if ( FgwShmem_lock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
		return FALSE;
	}

	//-----------------------------------
	//get a free condition
	//-----------------------------------
	bResult = EmCondition_removeCondition( hmem, seg, dwCndId );

	//-----------------------------------
	//Unlock the memory
	//-----------------------------------
	if ( FgwShmem_unlock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
		return FALSE;
	}
	return bResult;
}
