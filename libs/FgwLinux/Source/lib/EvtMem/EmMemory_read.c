/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <setjmp.h>
#include <Fgw/FgwGenlib.h>
#include "EvtMemPrivate.h"
#include <Fgw/FgwError.h>

#include "FgwLog_Em.h"

/*----------------------------------------------------------*/
/**/
/*----------------------------------------------------------*/
EXPORT BOOL Em_readMemory(	/*:TRUE, :FALSE*/
	HANDLE		hMem,
	pEM_ADDRESS	psAddr,
	PVOID		pvBuf,
	DWORD		dwNumberOfBytesBuf
	)
{
	register pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	BOOL returnValue;

	if ( (hmem == NULL) || ( hmem->accessMethod == NULL ) )
	{
		mEmError_push(0);
		return TRUE;
	}

	/*-----------------------------------------------------*/
	/*if no read data, return immediately*/
	/*-----------------------------------------------------*/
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
								pvBuf, 
								dwNumberOfBytesBuf
								);
	if ( ! returnValue )
	{
		mEmError_push(0);
		return FALSE;
	}

	if ( hmem->shmem == NULL )
	{
		mEmError_push(0);
		return TRUE;
	}

	/*-----------------------------------------------------*/
	/*Lock the memory*/
	/*-----------------------------------------------------*/
	if ( FgwSyncObjMonitor_enter(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	/*-----------------------------------------------------*/
	/* call AccessMethod.read*/
	/*-----------------------------------------------------*/
	if ( hmem->accessMethod->read != NULL )
	{
		//----- call AccessMethod -----
		returnValue = (*hmem->accessMethod->read)( 
												hmem, 
												psAddr, 
												pvBuf,
												dwNumberOfBytesBuf
												);
	}

	/*-----------------------------------------------------*/
	/*Unlock the memory*/
	/*-----------------------------------------------------*/
	if ( FgwSyncObjMonitor_exit(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	return returnValue;
}
//----------------------------------------------------
EXPORT BOOL EmMemory_readVector(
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

	/*-----------------------------------------------------*/
	/*check the data size*/
	/*-----------------------------------------------------*/
	tmpVector = vector;
	count = vectorCount;
	while ( count-- )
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

	if ( (hmem == NULL) || ( hmem->accessMethod == NULL ) || ( hmem->shmem == NULL ) )
	{
		mEmError_push(0);
		return TRUE;
	}

	/*-----------------------------------------------------*/
	/*Lock the memory*/
	/*-----------------------------------------------------*/
	if ( FgwSyncObjMonitor_enter(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	//----- call AccessMethod -----
	if ( hmem->accessMethod->readVector != NULL )
	{

		returnValue = (*hmem->accessMethod->readVector)( 
												hmem, 
												vector, 
												vectorCount
												);
	}
	else
	{
		for ( count = vectorCount; count--; vector++)
		{
			returnValue = (*hmem->accessMethod->read)(
											hmem, 
											&vector->address, 
											vector->base, 
											vector->length
											);
			if ( !returnValue )
				break;
		}
	}

	/*-----------------------------------------------------*/
	/*Unlock the memory*/
	/*-----------------------------------------------------*/
	if ( FgwSyncObjMonitor_exit(hmem->shmem->syncObj) == -1 )
	{
		mEmError_push(0);
		return FALSE;
	}

	return returnValue;
}
/*----------------------------------------------------------*/
/**/
/*----------------------------------------------------------*/
BOOL Em_readMemoryWithoutLock(	/*:TRUE, :FALSE*/
	pFgwEmMemoryHandle hmem,
	pEM_ADDRESS	psAddr,
	PVOID		pvBuf,
	DWORD		dwNumberOfBytesBuf
	)
{
	BOOL returnValue = FALSE;

	if ( (hmem == NULL) || ( hmem->accessMethod == NULL ) )
	{
		mEmError_push(0);
		return TRUE;
	}

	/*-----------------------------------------------------*/
	/*if no read data, return immediately*/
	/*-----------------------------------------------------*/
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
								pvBuf, 
								dwNumberOfBytesBuf
								);
	if ( ! returnValue )
	{
		mEmError_push(0);
		return FALSE;
	}

	/*-----------------------------------------------------*/
	/* call AccessMethod.read*/
	/*-----------------------------------------------------*/
	if ( hmem->accessMethod->read != NULL )
	{
		returnValue = (*hmem->accessMethod->read)( 
												hmem, 
												psAddr, 
												pvBuf,
												dwNumberOfBytesBuf
												);
	}

	return returnValue;
}
