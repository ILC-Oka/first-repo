/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwShmem_h_
#define _FGW_FgwShmem_h_

#include <Fgw/FgwConfig.h>
#include <Fgw/FgwSyncObj.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma message(__FILE__)

//#pragma pack(1)
//(((((((((((((((((((((((((((((((((((((((((((((((((((((((((
/*
	SharedMemory layout
	+-----------------------+
	| tFgwSyncObj           |
	+-----------------------+
	| name                  |
	+-----------------------+
	| sizeOfBytes(for data) |
	+-----------------------+
	| data                  |
	| ................      |
	+-----------------------+
 */
//-----------------------------------
//	SharedSpace Manager struct
//-----------------------------------
typedef struct _tagSharedSpaceManagerStruct
{
	unsigned short syncType;	//enum value
	DWORD magic;
	int key;				//semaphore
} tFgwSharedSpaceManagerStruct, *pFgwSharedSpaceManagerStruct;

typedef struct _tagFgwShmem
{
	tFgwSharedSpaceManagerStruct syncManage;

	//name(global)
	char name[cFGWSHAREDMEM_MEMORYNAME_LENGTH];

	//size of data (bytes)
	DWORD sizeOfBytes;

	//
	//volatile BOOL bSpecInitialized;

	//actual data
	//For SH4.
	//volatile BYTE data[1];		//opaqueue data
	/*volatile*/ DWORD data[1];		//opaqueue data
} tFgwShmem, *pFgwShmem;

//#define mSizeOfFgwShmemHead	(sizeof(tFgwShmem)-1) //-1 means data[1];
#define mSizeOfFgwShmemHead	(sizeof(tFgwShmem))

typedef struct _tagFgwShmemHandle
{
	//handle of OS shared memory(local)
	int hShm;

	//address of actual shared memroy(local)
	/*volatile*/ pFgwShmem baseAddr;

	//size of data (bytes)
	DWORD sizeOfBytes;

	//pointer to synchronize object
	pFgwSyncObj syncObj;

} tFgwShmemHandle, *pFgwShmemHandle;


//==================================================
//	METHODS
//==================================================
EXPORT pFgwShmemHandle FgwShmem_new(
	//name
	LPSTR name,
	//size of memory
	DWORD sizeOfMemory,
	//type of lock
	int typeOfLock,
	BOOL *pIsCreate
	);
EXPORT void FgwShmem_delete(
	pFgwShmemHandle shmem
	);
//FgwShmem_flush(
//	);
EXPORT int FgwShmem_lock(
	pFgwShmemHandle shmem
	);
EXPORT int FgwShmem_unlock(
	pFgwShmemHandle shmem
	);
EXPORT char* FgwShmem_getName(
	pFgwShmemHandle shmem
	);
//(((((((((((((((((((((((((((((((((((((((((((((((((((((((((

//#pragma pack()

#ifdef __cplusplus
};
#endif

#endif //_FGW_FgwShmem_h_
