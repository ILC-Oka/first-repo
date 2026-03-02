/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <Fgw/FgwGenlib.h>
#include "EvtMemPrivate.h"
#include <Fgw/FgwError.h>

#include "FgwLog_Em.h"
/*----------------------------------------------------------*/
/**/
/*----------------------------------------------------------*/
EXPORT BOOL Em_writeMemory(	/*:TRUE, :FALSE*/
	HANDLE		hMem,					/**/
	pEM_ADDRESS	psAddr,					/**/
	PVOID		pvData,					/**/
	DWORD		dwNumberOfBytesData
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	BOOL returnValue = FALSE;

	if ( (hmem == NULL) || (hmem->accessMethod==NULL)  || (hmem->shmem==NULL))
	{
		mEmError_push(0);
		return TRUE;
	}

	/*-------------------------------------*/
	/*if no write data, return immediately*/
	/*-------------------------------------*/
	if ( psAddr->dwNumberOfFactors == 0 )
	{
		mEmError_push(0);
		return TRUE;
	}

	/*-----------------------------------------------------*/
	/*check the data size*/
	/*-----------------------------------------------------*/
	returnValue = EmMemory_checkReadWriteMemoryParameters( 
								hmem, 
								psAddr, 
								pvData, 
								dwNumberOfBytesData
								);
	if ( ! returnValue )
	{
		mEmError_push(0);
		return FALSE;
	}

	/*----------------------------------------------------*/
	/*Lock the memory*/
	/*----------------------------------------------------*/
	if ( FgwSyncObjMonitor_enter(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	/*----------------------------------------------------*/
	/* call AccessMethod.write*/
	/*----------------------------------------------------*/
	if ( hmem->accessMethod->write != NULL )
	{
		//----- call AccessMethod -----
		returnValue = (*hmem->accessMethod->write)(
							hmem, 
							psAddr, 
							pvData, 
							dwNumberOfBytesData
							);
		
	}

	/*----------------------------------------------------*/
	/*Unlock the memory*/
	/*----------------------------------------------------*/
	if ( FgwSyncObjMonitor_exit(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	return returnValue;
}
//----------------------------------------------------
EXPORT BOOL EmMemory_writeVector(
	HANDLE hMem,
	pEmMemoryVector vector,
	DWORD vectorCount
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	BOOL returnValue = FALSE;
	pEmMemoryVector tmpVector;
	DWORD count;

	/*-----------------------------------------------------*/
	/*if no read data, return immediately*/
	/*-----------------------------------------------------*/
	if ( (vectorCount == 0)||(vector == NULL) )
	{
		mEmError_push(0);
		return TRUE;
	}

	if ( (hmem == NULL) || (hmem->accessMethod==NULL)  || (hmem->shmem==NULL))
	{
		mEmError_push(0);
		return TRUE;
	}

	/*-----------------------------------------------------*/
	/*check the data size*/
	/*-----------------------------------------------------*/
	tmpVector = vector;
	for ( count = vectorCount; count-- ; )
	{
		returnValue = EmMemory_checkReadWriteMemoryParameters( 
									hmem, 
									&(tmpVector->address), 
									tmpVector->base, 
									tmpVector->length
									);
		if ( ! returnValue )
		{
			mEmError_push(0);
			return FALSE;
		}

		tmpVector++;
	}

	/*----------------------------------------------------*/
	/*Lock the memory*/
	/*----------------------------------------------------*/
	if ( FgwSyncObjMonitor_enter(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	//----- call AccessMethod -----
	if ( hmem->accessMethod->writeVector != NULL )
	{

		returnValue = (*hmem->accessMethod->writeVector)( 
												hmem, 
												vector, 
												vectorCount
												);
	}
	else
	{
		for ( count = vectorCount; count-- ; vector++)
		{
			returnValue = (*hmem->accessMethod->write)(
									hmem, 
									&vector->address, 
									vector->base, 
									vector->length
									);
			if ( !returnValue )
				break;
		}
	}

	/*----------------------------------------------------*/
	/*Unlock the memory*/
	/*----------------------------------------------------*/
	if ( FgwSyncObjMonitor_exit(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	return returnValue;
}

