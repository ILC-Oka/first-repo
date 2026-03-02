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
#include <sys/socket.h>
#include <dlfcn.h>				//dlopen/dlsym
#include <Fgw/FgwGenlib.h>
//#include <Fgw/FgwMsgError.h>
#include <Fgw/FgwError.h>
#include "EvtMemPrivate.h"
#include "FgwProfile.h"

#include "FgwLog_Em.h"

//-----GLOBAL VARIABLE-----
int gSendEventSocket = -1;
/*----------------------------------------------------------*/
#define cOnSegmentErrorJumpback	1
/*----------------------------------------------------------*/
extern void swab(const void *from, void *to, ssize_t n);

BOOL EmCondition_initialize(
	pFgwEmMemoryHandle handle
	);

//-----------------------------------------------------------
static sigjmp_buf gSegvRollbackStack;
//-----------------------------------------------------------
static void onSegmentError()
{
	//----- when Segmentation Violation, jump to rollback stack -----
	siglongjmp( gSegvRollbackStack, cOnSegmentErrorJumpback);
}
//-----------------------------------------------------------
static void AccessMethod_unload(
	pFgwEmMemoryHandle hmem
	)
{
	//-----unload shared library-----
	if ( hmem->accessMethodHandle != NULL )
	{
		dlclose(hmem->accessMethodHandle);
		hmem->accessMethodHandle = NULL;
	}
}
//-----------------------------------------------------------
static BOOL AccessMethod_load(
	pFgwEmMemoryHandle hmem,
	LPSTR methodName
	)
{
//	void* libHandle;
	tFgwEmMemoryAccessMethod_OnInit initProc;
	char* error;
	char dllPath[MAX_PATH];

	//-----get Library path from profile-----
	FgwProfile_getString(
			cEMMEMORY_ACCESSMETHOD_SECTION,
			methodName, 
			cEMMEMORY_ACCESSMETHOD_DEFAULTLIBRARY, 
			dllPath,
			sizeof(dllPath),
			cFGWMSGPROFILE_FILENAME
			);

	//-----open Library-----
	CHECKPOINT
#ifdef DEBUG
	printf("%s->dllPath:%s\n", methodName,dllPath);
#endif
	hmem->accessMethodHandle = dlopen( dllPath, RTLD_LAZY);
	if ( ! hmem->accessMethodHandle )
	{
		CHECKPOINT
		mFgwError_pushPoint();
		FgwLog_reportSQ( "FGW-EVT", LOG_ERR, eLogdlopen, gLogForms_Em, dlerror() );
		return FALSE;
	}

	//-----execute initial proc-----
	initProc = dlsym( hmem->accessMethodHandle, cEMMEMORY_ACCESSMETHOD_INITPROC );
	if ( (error = dlerror()) != NULL )
	{
		mFgwError_pushPoint();
		AccessMethod_unload(hmem);
		FgwLog_reportSQ( "FGW-EVT", LOG_ERR, eLogdlsym, gLogForms_Em, strerror( errno ));
		return FALSE;
	}
	(*initProc)( (pFgwEmMemoryAccessMethods)&hmem->accessMethod );
	if ( hmem->accessMethod == NULL)
	{
		mFgwError_pushPoint();
		AccessMethod_unload(hmem);
		return FALSE;
	}
	return TRUE;
}
/*----------------------------------------------------------*/
/**/
/*----------------------------------------------------------*/
void EmMemory_getProfileSectionName(
	const char* memoryName,
	char* actualSectionBuffer,
	DWORD actualSectionBufferSize
	)
{
	int iValue;
	char buf[1024];

	snprintf(
			actualSectionBuffer, actualSectionBufferSize,
			cEMMEMORYPROFILE_SECTIONPREFIX "%s", 
			memoryName
			);

	//-----try open section on root profile-----
	iValue = FgwProfile_getString(
				actualSectionBuffer,
				NULL,				//read all entry
				NULL,
				buf,
				sizeof(buf),
				cFGWMSGPROFILE_FILENAME
				);
	//-----if section not found in root profile-----
	if ( iValue == 0 )
	{
		snprintf(
				actualSectionBuffer, actualSectionBufferSize,
				cEMMEMORYPROFILE_ROOTSECTION "/" cEMMEMORYPROFILE_SECTIONPREFIX "%s", 
				memoryName
				);
	}
}
/*----------------------------------------------------------*/
/**/
/*----------------------------------------------------------*/
BOOL EmMemory_getInfoByProfile(
	pFgwEmMemoryHandle hmem,
	LPSTR memoryName,
	pFgwEmMemorySegment seg
	)
{
	char actualSection[MAX_PATH];

	EmMemory_getProfileSectionName(
					memoryName, 
					actualSection, 
					sizeof(actualSection)
					);
	{
		char numChannelsStr[MAX_PATH];
		int numChannels;

		FgwProfile_getString(
				actualSection, 
				cFGWEMPROFILE_NUMCHANNELS, 
				"###", 
				numChannelsStr,
				sizeof(numChannelsStr),
				cFGWMSGPROFILE_FILENAME
				);
		if ( ! FgwStringToNumeric( numChannelsStr, &numChannels, 0))
		{
		//	numChannels = 2048;
			mFgwError_pushPoint();
			return	FALSE;
		}
		seg->numMemoryChanels = numChannels;
	}
	{
		char numConditionsStr[MAX_PATH];
		int numConditions;

		FgwProfile_getString(
				actualSection, 
				cFGWEMPROFILE_NUMCONDITIONS, 
				"100", 
				numConditionsStr,
				sizeof(numConditionsStr),
				cFGWMSGPROFILE_FILENAME
				);
		if ( ! FgwStringToNumeric( numConditionsStr, &numConditions, 0))
		{
			numConditions = 100;
		}
		seg->numConditions = numConditions;
	}
	{
		char accessMethodName[MAX_PATH];

		FgwProfile_getString(
				actualSection, 
				cFGWEMPROFILE_ACCESSMETHOD, 
				cEMMEMORY_ACCESSMETHOD_DEFAULT, 
				accessMethodName,
				sizeof(accessMethodName),
				cFGWMSGPROFILE_FILENAME
				);
		
		//-----load AccessMethod shared library-----
		if ( ! AccessMethod_load(hmem, accessMethodName) )
		{
			mFgwError_pushPoint();
			return FALSE;
		}
	}
	{
		char needMapMemory[MAX_PATH];

		FgwProfile_getString(
				actualSection, 
				cFGWEMPROFILE_NEEDMAPMEMORY, 
				"TRUE", 
				needMapMemory,
				sizeof(needMapMemory),
				cFGWMSGPROFILE_FILENAME
				);
		if ( strcmp(needMapMemory, "FALSE" ) == 0 )
		{
			seg->bNeedMapMemory = FALSE;
		}
		else
		{
			seg->bNeedMapMemory = TRUE;
		}
	}

#if 0
	FgwLog_reportSQ( "FGW-EVT", LOG_INFO, eLogSegmentInfo, gLogForms_Em,
						memoryName, 
						seg->numMemoryChanels, 
						seg->numConditions, 
						seg->bNeedMapMemory);
#endif

	return TRUE;
}
/*----------------------------------------------------------*/
/*----------------------------------------------------------*/
static BOOL FgwEmMemorySegment_open(
	pFgwEmMemoryHandle hmem,
	LPSTR memoryName
	)
{	
	tFgwEmMemorySegment segTemp;
	DWORD	size;
	BOOL isCreate;

	/*-------------------------------------------*/
	/* read MemoryArea configuration from Profile*/
	/*-------------------------------------------*/
	if ( ! EmMemory_getInfoByProfile( hmem, memoryName, &segTemp) )
	{
		mEmError_push(0);
		return FALSE;
	}

	/*------------------------------*/
	size = sizeof(tFgwEmMemorySegment);
	if ( segTemp.numMemoryChanels != 0 )
	{
		size += sizeof(WORD)*(segTemp.numMemoryChanels); /*condition map*/
	}
	if ( segTemp.bNeedMapMemory )
	{
		size += sizeof(WORD)*(segTemp.numMemoryChanels);
	}
	size += sizeof(tEmConditionPrivate)*(segTemp.numConditions);

	hmem->shmem = FgwShmem_new(
						memoryName,
						size,
						eFgwSyncObj_Type_monitor,
						&isCreate
						);
	if ( hmem->shmem == NULL )
	{
		mEmError_push(0);
		return FALSE;
	}

	hmem->seg = (pFgwEmMemorySegment)(hmem->shmem->baseAddr->data);

	if ( segTemp.numMemoryChanels != 0 )
	{
		hmem->conditionMapBase = (short*)((char*)hmem->shmem->baseAddr->data+sizeof(tFgwEmMemorySegment));
	}
	else
	{
		hmem->conditionMapBase = NULL;
	}

	if ( segTemp.bNeedMapMemory )
	{
		hmem->memoryBase = (WORD*)(hmem->conditionMapBase + segTemp.numMemoryChanels);
		hmem->conditionBase = (pEmConditionPrivate)(hmem->memoryBase + segTemp.numMemoryChanels);
	}
	else
	{
		hmem->memoryBase = NULL;
		hmem->conditionBase = (pEmConditionPrivate)(hmem->conditionMapBase + segTemp.numMemoryChanels);
	}

	if ( isCreate )
	{
		/*-------------------*/
		/*Lock the memory*/
		/*-------------------*/
		if ( FgwShmem_lock(hmem->shmem) < 0 )
		{
			mEmError_push(0);
			return FALSE;
		}

		hmem->seg->numConditions = segTemp.numConditions;
		hmem->seg->numMemoryChanels = segTemp.numMemoryChanels;
		hmem->seg->bNeedMapMemory = segTemp.bNeedMapMemory;
		hmem->seg->memoryAccessType = segTemp.memoryAccessType;
		EmCondition_initialize( hmem );

		/*-------------------*/
		/*Unlock the memory*/
		/*-------------------*/
		if ( FgwShmem_unlock(hmem->shmem) < 0 )
		{
			mEmError_push(0);
			return FALSE;
		}
	}

	FgwLog_reportSQ( "FGW-EVT", LOG_INFO, eLogSegmentInfo, gLogForms_Em,
						memoryName, 
						hmem->seg->numMemoryChanels, 
						hmem->seg->numConditions, 
						hmem->seg->bNeedMapMemory);

	//-----open socket for sending event on evaluateion condition-----
	gSendEventSocket = socket(AF_LOCAL, SOCK_DGRAM, 0);

	return TRUE;
}
/*----------------------------------------------------------*/
/*----------------------------------------------------------*/
static void FgwEmMemorySegment_close(
	pFgwShmemHandle handle
	)
{
	FgwShmem_delete(handle);
}
/*----------------------------------------------------------*/
/* Em_requestVersion: On QNX, it's a dummy function*/
/*----------------------------------------------------------*/
EXPORT BOOL WINAPI Em_requestVersion(
	BYTE	byMajor_nouse,
	BYTE	byMinor_nouse
	)
{
	(void)byMajor_nouse;
	(void)byMinor_nouse;
	return TRUE;
}
/*----------------------------------------------------------*/
/* Em_getVersion: On QNX, it's a dummy function*/
/*----------------------------------------------------------*/
EXPORT EM_VERSION WINAPI Em_getVersion(void)
{
	EM_VERSION version;
	memset(&version, 0, sizeof(version));
	version.byMajor = EM_CURRENT_MAJOR_VERSION;
	version.byMinor = EM_CURRENT_MINOR_VERSION;
	return version;
}
/*----------------------------------------------------------*/
/*Lock the memory for Read Access*/
/*----------------------------------------------------------*/
EXPORT BOOL EmMemory_lockForRead(
	HANDLE hMem
	)
{
	if ( FgwSyncObjMonitor_enter(((pFgwEmMemoryHandle)hMem)->shmem->syncObj) == -1 )
		return FALSE;
	return TRUE;
}
/*----------------------------------------------------------*/
/*Unlock the memory for Read Access*/
/*----------------------------------------------------------*/
EXPORT BOOL EmMemory_unlockForRead(
	HANDLE hMem
	)
{
	if ( FgwSyncObjMonitor_exit(((pFgwEmMemoryHandle)hMem)->shmem->syncObj) == -1 )
		return FALSE;
	return TRUE;
}
/*----------------------------------------------------------*/
/*Lock the memory for Write Access*/
/*----------------------------------------------------------*/
EXPORT BOOL EmMemory_lockForWrite(
	HANDLE hMem
	)
{
	if ( FgwSyncObjMonitor_enter(((pFgwEmMemoryHandle)hMem)->shmem->syncObj) == -1 )
		return FALSE;
	return TRUE;
}
/*----------------------------------------------------------*/
/*Unlock the memory for Write Access*/
/**/
/*----------------------------------------------------------*/
EXPORT BOOL EmMemory_unlockForWrite(
	HANDLE hMem
	)
{
	if ( FgwSyncObjMonitor_exit(((pFgwEmMemoryHandle)hMem)->shmem->syncObj) == -1 )
		return FALSE;
	return TRUE;
}
/*----------------------------------------------------------*/
/**/
/*----------------------------------------------------------*/
EXPORT BOOL WINAPI Em_getBytesBuffer(
	pEM_ADDRESS	psAddress,
	PDWORD		pdwNumberOfBytesBuf
	)
{
	BOOL bReturn = TRUE;

	switch( psAddress->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		*pdwNumberOfBytesBuf = psAddress->dwNumberOfFactors;
		break;
	case EM_BYTE_TYPE:
		*pdwNumberOfBytesBuf = psAddress->dwNumberOfFactors;
		break;
	case EM_WORD_TYPE:
		*pdwNumberOfBytesBuf = psAddress->dwNumberOfFactors*sizeof(EM_WORD);
		break;
	case EM_DWORD_TYPE:
		*pdwNumberOfBytesBuf = psAddress->dwNumberOfFactors*sizeof(EM_DWORD);
		break;
	default:
		mEmError_push(0);
		return FALSE;
	}
	return bReturn;
}
static inline DWORD WINAPI Em_getBytesBuffer_Local(
	pEM_ADDRESS	psAddress
	)
{
	switch( psAddress->byTypeOfFactor)
	{
	case EM_BIT_TYPE:	return	psAddress->dwNumberOfFactors;
	case EM_BYTE_TYPE:	return	psAddress->dwNumberOfFactors;
	case EM_WORD_TYPE:	return	psAddress->dwNumberOfFactors * sizeof(EM_WORD);
	case EM_DWORD_TYPE:	return	psAddress->dwNumberOfFactors * sizeof(EM_DWORD);
	default:	break;
	}

	mEmError_push(0);
	return 0;
}
//----------------------------------------------------------
BOOL EmMemory_checkReadWriteMemoryParameters(
	pFgwEmMemoryHandle hmem,
	pEM_ADDRESS	psAddr,
	PVOID		pvBuf_nouse,
	DWORD		dwNumberOfBytesBuf
	)
{
	int	readNumChanels;
	DWORD needDataBytes;

	(void)pvBuf_nouse;

	/*check the data size*/
	needDataBytes = Em_getBytesBuffer_Local( psAddr );
	if ( needDataBytes == 0 )
	{
		mEmError_push(0);
		return FALSE;
	}

	if ( dwNumberOfBytesBuf < needDataBytes )
	{
		/*ERROR: data size is too small */
		mEmError_push(0);
		return FALSE;
	}

	/*-----------------------------------------------------*/
	/*check the area for reading contained in this memory*/
	/*-----------------------------------------------------*/
	if ( hmem->seg->numMemoryChanels <= psAddr->dwWordOffset )
	{
		mEmError_push(0);
		return FALSE;
	}

	switch( psAddr->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		readNumChanels = 1;
		break;
	case EM_BYTE_TYPE:
	case EM_WORD_TYPE:
	case EM_DWORD_TYPE:
		readNumChanels = needDataBytes/sizeof(WORD);
		break;
	default:
		mEmError_push(0);
		return FALSE;
	}
	if ( hmem->seg->numMemoryChanels < (psAddr->dwWordOffset+readNumChanels) )
	{
		mEmError_push(0);
		return FALSE;
	}

	return TRUE;
}
/*------------------------------------------------------*/
/*Em_openMemory():*/
/*----------------------------------------------------------*/
EXPORT HANDLE WINAPI Em_openMemory(
	LPSTR	lpszMemName,
	PVOID	pvBaseAddr_nouse
	)
{
	pFgwEmMemoryHandle hmem;

	(void)pvBaseAddr_nouse;

	//---------------------------------
	// create Global ErrorStack
	//---------------------------------
	FgwError_new();

	/*----------------------------------------------------*/
	/* Alloc the handle*/
	/*----------------------------------------------------*/
	hmem = (pFgwEmMemoryHandle)calloc(1, sizeof(tFgwEmMemoryHandle));
	if ( hmem == NULL )
	{
		mFgwError_pushOsError();
		return NULL;
	}

	/*-------------------------------------*/
	if( ! FgwEmMemorySegment_open(hmem, lpszMemName) )
	{
		mFgwError_pushPoint();
		free( hmem );
		return NULL;
	}

	/*----------------------------------------------------*/
	/* call AccessMethod.open*/
	/*----------------------------------------------------*/
	if ( hmem->accessMethod != NULL )
	{
		if ( hmem->accessMethod->open != NULL )
		{
			struct sigaction action;
			struct sigaction oldAction;
			BOOL bResult;

			if ( sigsetjmp( gSegvRollbackStack, 1) == cOnSegmentErrorJumpback )
			{
				//----- restore sigaction -----
				sigaction( SIGSEGV, &oldAction, NULL);
				goto lError;
			}

			//----- set Action when Segmentation Violation -----
			action.sa_handler = onSegmentError;
			sigfillset( &action.sa_mask);
			action.sa_flags = 0;
			sigaction( SIGSEGV, &action, &oldAction);

			bResult = (*hmem->accessMethod->open)(hmem, lpszMemName);

			//----- restore sigaction -----
			sigaction( SIGSEGV, &oldAction, NULL);

			if ( ! bResult )
			{
				goto lError;
			}
		}
	}

	return (HANDLE)hmem;
lError:
	mEmError_push(0);
	FgwEmMemorySegment_close(hmem->shmem);
	free(hmem);
	return NULL;
}
/*------------------------------------------------------*/
/*Em_closeMemory():*/
/*----------------------------------------------------------*/
EXPORT BOOL WINAPI Em_closeMemory(	/*:TRUE, :FALSE*/
	HANDLE	hMem
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;

	if ( (hMem == NULL)||(hmem->accessMethod==NULL) )
	{
		mEmError_push(0);
		return FALSE;
	}

	/*----------------------------------------------------*/
	/* call AccessMethod.close*/
	/*----------------------------------------------------*/
	if ( hmem->accessMethod->close != NULL )
	{
		struct sigaction action;
		struct sigaction oldAction;

		if ( sigsetjmp( gSegvRollbackStack, 1) == cOnSegmentErrorJumpback )
		{
			//----- restore sigaction -----
			sigaction( SIGSEGV, &oldAction, NULL);
			mEmError_push(0);
			goto lExit;
		}

		//----- set Action when Segmentation Violation -----
		action.sa_handler = onSegmentError;
		sigfillset( &action.sa_mask);
		action.sa_flags = 0;
		sigaction( SIGSEGV, &action, &oldAction);

		//----- call AccessMethod -----
		(*hmem->accessMethod->close)(hmem);

		//----- restore sigaction -----
		sigaction( SIGSEGV, &oldAction, NULL);
	}

	AccessMethod_unload(hmem);

lExit:

	/*-------------------------------------*/
	FgwEmMemorySegment_close(hmem->shmem);

	free(hmem);

	return TRUE;
}
/*------------------------------------------------------*/
/*Em_swapBytes():*/
/*----------------------------------------------------------*/
EXPORT BOOL WINAPI Em_swapBytes(
	PWORD	pwData,
	DWORD	dwNumberOfWords
	)
{
	swab((char*)pwData, (char*)pwData, sizeof(WORD)*dwNumberOfWords);
	return TRUE;
}
//---------------------------------------------
//
//---------------------------------------------
EXPORT BOOL WINAPI Em_getMemoryInfo(
	HANDLE hMem,
	pEM_MEMORY_INFO	psMemInfo
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;

	if ( hmem == NULL || hmem->seg == NULL )
	{
		mEmError_push(0);
		return FALSE;
	}

	//--------------------------------
	// clear buffer
	//--------------------------------
	memset( psMemInfo, 0, sizeof(*psMemInfo));

	psMemInfo->sMemorySizeInfo.dwWordSizeOfMemory = hmem->seg->numMemoryChanels;
	psMemInfo->sMemorySizeInfo.dwTotalNumberOfNormalConditions = hmem->seg->numConditions;

	return TRUE;
}
//---------------------------------------------
//
//---------------------------------------------
EXPORT BOOL EmMemory_controlMethod(
	HANDLE hMem,
	DWORD command,
	void* arg,
	DWORD argSize
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;

	if (( hmem == NULL )||( hmem->accessMethod == NULL ))
	{
		mEmError_push(0);
		return FALSE;
	}

	/*-----------------------------------------------------*/
	/* call AccessMethod.controlMethod*/
	/*-----------------------------------------------------*/
	if ( hmem->accessMethod->controlMethod == NULL )
	{
		return FALSE;
	}

	{
		struct sigaction action;
		struct sigaction oldAction;
		BOOL bResult;

		if ( sigsetjmp( gSegvRollbackStack, 1) == cOnSegmentErrorJumpback )
		{
			//----- restore sigaction -----
			sigaction( SIGSEGV, &oldAction, NULL);
			mEmError_push(0);
			return FALSE;
		}

		//----- set Action when Segmentation Violation -----
		action.sa_handler = onSegmentError;
		sigfillset( &action.sa_mask);
		action.sa_flags = 0;
		sigaction( SIGSEGV, &action, &oldAction);

		//----- call AccessMethod -----
		bResult = (*hmem->accessMethod->controlMethod)( hmem, command, arg, argSize );
		//----- restore sigaction -----
		sigaction( SIGSEGV, &oldAction, NULL);

		return bResult;
	}
}
//------------------------------------------------------------------------
