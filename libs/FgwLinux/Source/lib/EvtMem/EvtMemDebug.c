/*
 * (c) Copyright OMRON Corporation 1998
 *	All Rights Reserved
 */
#include <Fgw/FgwShmem.h>
#include "EvtMem.h"
#include "EmEvent.h"
#include "EvtMemPrivate.h"
#include <Fgw/FgwError.h>

extern void swab(const void *from, void *to, ssize_t n);

/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
void EmEventPort_peepPorts()
{
	short index;
	pFgwShmemHandle handle;
	volatile pFgwEmEventSegment seg;
	volatile pEmEventPortRec port;
	extern pFgwShmemHandle FgwEmEventSegment_open();
	void FgwEmEventSegment_close( pFgwShmemHandle handle );

	handle = FgwEmEventSegment_open();
	seg = (pFgwEmEventSegment)handle->baseAddr->data;

	port = seg->ports;

	for ( index = 0; index < cFGWEM_MAXEVENTPORT; index++, port++)
	{
		if ( ! mEmEventPort_isUse(port) )
			continue;
		printf("%s(pid pid%d) attr:%x\n", 
					port->name,
					port->receiverProcess,
					port->attribute
					);
	}
	FgwEmEventSegment_close(handle);
}
//-----------------------------------------------------------
void _printCondition(
	pEmConditionPrivate cond
	)
{
	printf("type:%d,offset %ld -> %d",
			cond->type, cond->sInAddr.dwWordOffset, cond->next);
}
//-----------------------------------------------------------
void _printConditionList(
	pFgwEmMemoryHandle handle
	)
{
	DWORD index;
	pEmConditionPrivate cond;
	for(index = 0; index < handle->seg->numConditions; index++)
	{
		cond = &handle->conditionBase[index];
		printf("[%lu->%d]", index, cond->next);
	}
	printf("\n");
}
//-----------------------------------------------------------
EXPORT void Em_peepCondition(
	HANDLE hMem
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	pEmConditionPrivate cond;
	int condIndex;
	DWORD mapIndex;

	//-----------------------------------
	//Lock the memory
	//-----------------------------------
	if ( FgwShmem_lock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
		return;
	}

	//-----------------------------------
	//show condition map
	//-----------------------------------
	if ( hmem->conditionMapBase == NULL )
	{
		goto lEnd;
	}
	printf("----CONDITION MAP ------------\n");
	for ( mapIndex = 0; mapIndex < hmem->seg->numMemoryChanels; mapIndex++)
	{
		condIndex = hmem->conditionMapBase[mapIndex];
		if ( condIndex != -1 )
		{
			int index = condIndex;
			cond = &hmem->conditionBase[index];
			printf("Offset %4lx:", mapIndex); 
			printf("%4d(%d)", index, cond->type); 
			_printCondition( cond);
			while ( hmem->conditionBase[index].next != -1 )
			{
				index = hmem->conditionBase[index].next;
				cond = &hmem->conditionBase[index];
				printf("%4d(%d)", index, cond->type); 
				_printCondition( cond);
			}
		}
	}
lEnd:
	printf("\n");

//_printConditionList(hmem);
//DumpDataPrint2(stdout, &(hmem->conditionBase[4]), sizeof(tEmConditionPrivate)+50);

	//-----------------------------------
	//Unlock the memory
	//-----------------------------------
	if ( FgwShmem_unlock(hmem->shmem) < 0 )
	{
		mFgwError_pushPoint();
	}
}
