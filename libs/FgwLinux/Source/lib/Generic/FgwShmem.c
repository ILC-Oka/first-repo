/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <malloc.h>
#include <fcntl.h>

#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "FgwErrorGen.h"

#include <Fgw/FgwGenlib.h>
//#include <Fgw/FgwLibClient.h>
#include "FgwShmem.h"

#include "FgwLog_Gen.h"

//-------------------------------------------------------
int FgwShm_open(
	char* name,
	int oflag,
	mode_t mode
	)
{
	char actualPath[MAX_PATH];
	sprintf( actualPath, cFGWSHMEM_BASEPATH "/%s", name);

#ifdef	DEBUG
	printf("FgwShm_open:%s\n", actualPath);
#endif

	return open( actualPath, oflag, mode);
}
//-------------------------------------------------------
void * FgwShm_mmap(
	void *__addr, 
	size_t __len, 
	int __prot,
	int __flags, 
	int __fd, 
	__off_t __offset
	)
{
	struct stat status;

	if ( fstat( __fd, &status) == -1 )
	{
		mFgwError_pushOsError();
		return MAP_FAILED;
	}

	if ( ((size_t)status.st_size) < __len )
	{
		if ( ftruncate( __fd, __len) == -1 )
		{
			mFgwError_pushOsError();
			return MAP_FAILED;
		}
	}

	return  mmap( 
				__addr,
				__len,
				__prot,
				__flags,
				__fd,
				__offset
				);
}
//--------------------------------------------
// FgwShmem_new:
//	create and map a shared memory
//--------------------------------------------
EXPORT pFgwShmemHandle FgwShmem_new(
	LPSTR name,
	DWORD size,
	int lockType_unused,
	BOOL *pIsCreate
	)
{
	pFgwShmemHandle handle;
	DWORD			actualShmemSize = size + mSizeOfFgwShmemHead;
	BOOL 			initialCreation = FALSE;

	(void)lockType_unused;

	//allocate tFgwShmemHandle
	handle = (pFgwShmemHandle)calloc(1, sizeof(tFgwShmemHandle));
	if ( handle == NULL )
	{
		//FATAL:
		mFgwError_pushOsError();
		return NULL;
	}

//	CHECKPOINT
	//open the shared memory for exclusive creation
	handle->hShm = FgwShm_open(name, O_RDWR|O_CREAT|O_EXCL, 0666);
	if ( handle->hShm != -1 )
	{
		//----- need SyncObject initialization
		initialCreation = TRUE;
	}
	else
	{
		//----- open exist shmem -----
		handle->hShm = FgwShm_open(name, O_RDWR|O_CREAT, 0664);
		if ( handle->hShm == -1 )
		{
	//		CHECKPOINT
#ifdef	DEBUG
			printf("FgwShm_open: error: %s\n", name);
#endif
			mFgwError_pushOsError();
			free(handle);
			return NULL;
		}
	}

	//Copy create status.
	if ( pIsCreate )
		*pIsCreate = initialCreation;

	//map the shared memory on this process
	CHECKPOINT
	handle->baseAddr = FgwShm_mmap(
						0, 				//map address
						actualShmemSize,
						PROT_READ|PROT_WRITE,
						MAP_SHARED,
						handle->hShm,
						0				//offset (unknown parameter)
						);
	if ( handle->baseAddr == MAP_FAILED )
	{
//		CHECKPOINT
#ifdef	DEBUG
		printf("FgwShm_mmap: error: %s\n", name);
#endif
		mFgwError_pushOsError();
		FgwLog_reportSQ( "FGW-GEN", LOG_ERR, eLogMmap, gLogForms_Gen, errno, strerror(errno) );
		close(handle->hShm);
		free(handle);
		return NULL;
	}

	CHECKPOINT
	//----- if created shmem -----
	if ( initialCreation )
	{
		//--------------------------------------------
		// setup some menbers on shmem
		//--------------------------------------------
		handle->baseAddr->sizeOfBytes = size;
		strcpy(handle->baseAddr->name, name);

		//----- create SyncObj -----
		{
			char actualPath[MAX_PATH];
			sprintf( actualPath, cFGWSHMEM_BASEPATH "/%s", name);
			handle->baseAddr->syncManage.key = FgwSyncObj_getKeyFromFile( actualPath);
			if( handle->baseAddr->syncManage.key < 0 )
			{
				mFgwError_pushPoint();
				free(handle);
				return NULL;
			}
		}
	}

//	CHECKPOINT
	handle->syncObj =  FgwSyncObjMonitor_open( handle->baseAddr->syncManage.key );

		//----- Check semaphore get failed.
	if( handle->syncObj == NULL )
	{
//		CHECKPOINT
		mFgwError_pushPoint();
		free(handle);
		return NULL;
	}

	handle->sizeOfBytes = handle->baseAddr->sizeOfBytes;
	return handle;
}
//--------------------------------------------
// FgwShmem_delete:
//	delete the shared memory
//--------------------------------------------
EXPORT void FgwShmem_delete(
	pFgwShmemHandle handle
	)
{
	//----- remove SyncObj -----
	FgwSyncObjMonitor_delete(handle->syncObj);

	//unmap the shared memory
	munmap(handle->baseAddr, handle->sizeOfBytes+mSizeOfFgwShmemHead);
	handle->baseAddr = NULL;

	//close the shared memory
	close( handle->hShm);
	handle->hShm = 0;

	//free tFgwShmemHandle
	free( handle);
}
//--------------------------------------------
// FgwShmem_lock:
//	lock the shared memory
//--------------------------------------------
EXPORT int FgwShmem_lock(
	pFgwShmemHandle shmem
	)
{
	return FgwSyncObjMonitor_enter(shmem->syncObj);
}
//--------------------------------------------
// FgwShmem_unlock:
//	unlock the shared memory
//--------------------------------------------
EXPORT int FgwShmem_unlock(
	pFgwShmemHandle shmem
	)
{
	return FgwSyncObjMonitor_exit(shmem->syncObj);
}
//--------------------------------------------
// FgwShmem_getName:
//--------------------------------------------
EXPORT char* FgwShmem_getName(
	pFgwShmemHandle shmem
	)
{
	if ( shmem == NULL )
		return NULL;

	if ( shmem->baseAddr == NULL )
		return NULL;

	return shmem->baseAddr->name;
}

