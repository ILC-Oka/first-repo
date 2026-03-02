/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include "EvtMemPrivate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <Fgw/FgwGenlib.h>
#include <FgwProfile.h>

//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((
// FINS Remote Memory
//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((
#define cProfile_FileName "FileName"

//==========================================================
//	
//==========================================================
typedef struct 
{
	FILE* file;
	char fileName[MAX_PATH];
} tSpecData, *pSpecData;

extern void EmMemory_getProfileSectionName(
	const char* memoryName,
	char* actualSectionBuffer,
	DWORD actualSectionBufferSize
	);

//----------------------------------------------------------
//----------------------------------------------------------
static BOOL _open(
	pFgwEmMemoryHandle hmem,
	LPCTSTR memoryName_nouse
	)
{
	pSpecData specData;
	char profileSection[MAX_PATH];

	(void)memoryName_nouse;
	hmem->accessMethodHandleData = (void*)malloc(sizeof(tSpecData));
	if ( hmem->accessMethodHandleData == NULL )
	{
		return FALSE;
	}

	specData = hmem->accessMethodHandleData;

	//---------------------------------
	//get EM profile name
	//---------------------------------
	EmMemory_getProfileSectionName( 
					FgwShmem_getName(hmem->shmem), 
					profileSection, 
					sizeof(profileSection));

	//---------------------------------
	//get filename from profile
	//---------------------------------
	{
		FgwProfile_getString(
			profileSection,
			cProfile_FileName,
			NULL,
			specData->fileName,
			sizeof(specData->fileName),
			cFGWPROFILE_FILENAME 
			);

		if ( strlen(specData->fileName) <= 0 )
		{
			goto lError;
		}
	}

	//---------------------------------
	//open file 
	//---------------------------------
	specData->file = fopen( specData->fileName, "r+b" );
	if ( specData->file == NULL )
	{
		printf("fopen error\n");
		goto lError;
	}

	return TRUE;

lError:
	if ( hmem->accessMethodHandleData != NULL )
	{
		free(hmem->accessMethodHandleData);
		hmem->accessMethodHandleData = NULL;
	}
	return FALSE;
}
//----------------------------------------------------------
//----------------------------------------------------------
static BOOL _close(
	pFgwEmMemoryHandle hmem
	)
{
	pSpecData specData = hmem->accessMethodHandleData;

	//---------------------------------
	//close port for FINS Messaging
	//---------------------------------
	if ( specData->file != NULL )
	{
		fclose(specData->file);
	}
	free(specData);
	hmem->accessMethodHandleData = NULL;
	return TRUE;
}
//----------------------------------------------------------
static BOOL _read(
	pFgwEmMemoryHandle hmem,
	pEM_ADDRESS	psAddr,
	PVOID		pvBuf,
	DWORD		dwNumberOfBytesBuf
	)
{
	pSpecData specData = hmem->accessMethodHandleData;

	//----------------------------
	// move to offset
	//----------------------------
	if ( fseek(specData->file, (psAddr->dwWordOffset*sizeof(WORD)), SEEK_SET) )
	{
		printf("fseek error\n");
		return FALSE;
	}

	switch( psAddr->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		break;
	case EM_BYTE_TYPE:
		//NOT IMPLEMENT
		break;
	case EM_WORD_TYPE:
	case EM_DWORD_TYPE:
		fread( pvBuf, dwNumberOfBytesBuf, 1, specData->file);
		break;
	default:
		return FALSE;
	}

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
static BOOL _write(
	pFgwEmMemoryHandle hmem,
	pEM_ADDRESS	psAddr,					//
	PVOID		pvData,					//
	DWORD		dwNumberOfBytesData)	//
{
	pSpecData specData = hmem->accessMethodHandleData;

	//----------------------------
	// move to offset
	//----------------------------
	if ( fseek(specData->file, (psAddr->dwWordOffset*sizeof(WORD)), SEEK_SET) )
	{
		printf("fseek error\n");
		return FALSE;
	}

	switch( psAddr->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
	case EM_BYTE_TYPE:
		//NOT IMPLEMENT
		break;
	case EM_WORD_TYPE:
	case EM_DWORD_TYPE:
		{
			int writeSize;

			writeSize = fwrite( pvData, dwNumberOfBytesData, 1, specData->file);
			if ( writeSize == 0 )
			{
				printf("fwrite error: %d %s\n",errno, strerror(errno));
				return FALSE;
			}
			fflush(specData->file);
		}
		break;
	default:
		return FALSE;
	}

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
//----------------------------------------------------------
static tFgwEmMemoryAccessMethods gMethods =
{
	"EmFileAccess",
	_open,
	_close,
	_read,
	_write,
	NULL,
	NULL,
	NULL
};

//----------------------------------------------------------
BOOL Method_init(
	pFgwEmMemoryAccessMethods* methods
	)
{
	*methods = &gMethods;

	return TRUE;
}
