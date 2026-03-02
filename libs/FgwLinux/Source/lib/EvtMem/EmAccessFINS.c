/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "EvtMemPrivate.h"
#include <Fgw/FgwGenlib.h>
#include <Fgw/finsgw.h>
#include <Fgw/finspdu.h>
#include <Fgw/FinsResp.h>
#include <Fgw/FgwError.h>
#include "FgwLog_Em.h"
#include <FgwProfile.h>

//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((
// FINS Remote Memory
//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((
#define cProfile_FinsAddress "FinsAddress"
#define cProfile_Timeout "TimeoutSecond"
#define cProfile_VariableType "VariableType"
#define cProfile_VariableOffset "VariableOffset"

//==========================================================
//	
//==========================================================
//-----------------------------------------
typedef struct {
	tEmFinsRemoteCallbackFunc callback;
	void* data;
} tEmFinsRemoteCallback, *pEmFinsRemoteCallback;

typedef struct 
{
	HNET hFins;
	FINSADDR peerFinsAddr;
	BYTE variableType;
	WORD variableOffset;
	int timeoutSecond;
	tEmFinsRemoteCallback readCallback;
	tEmFinsRemoteCallback writeCallback;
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
		mFgwError_pushOsError();
		return FALSE;
	}

	specData = hmem->accessMethodHandleData;
	specData->readCallback.callback = NULL;
	specData->writeCallback.callback = NULL;

	//---------------------------------
	//open new port for FINS Messaging
	//---------------------------------
	specData->hFins = Fins_newReservedUnit( "EmFinsRemoteMemory");
	if ( specData->hFins == NULL )
	{
		mEmError_push(0);
		goto lError;
	}

	//---------------------------------
	//get EM profile name
	//---------------------------------
	EmMemory_getProfileSectionName( 
					FgwShmem_getName(hmem->shmem), 
					profileSection, 
					sizeof(profileSection));

	//---------------------------------
	//get peer address from profile
	//---------------------------------
	{
		char addressString[50];
		BOOL bResult;

		FgwProfile_getString(
			profileSection,
			cProfile_FinsAddress,
			NULL,
			addressString,
			sizeof(addressString),
			cFGWPROFILE_FILENAME 
			);

#ifdef DEBUG
		printf("FinsAddress = %s\n", addressString);
#endif //DEBUG

		bResult = FgwString_convertStringToFinsaddress( 
							addressString, 
							&specData->peerFinsAddr,
							NULL,
							NULL
							);
		if ( ! bResult )
		{
			mEmError_push(0);
			goto lError;
		}
	}

	//---------------------------------
	//get timeout second from profile
	//---------------------------------
	{
		char timeoutString[50];
		int timeoutValue;
		BOOL bResult;

		FgwProfile_getString(
			profileSection,
			cProfile_Timeout,
			NULL,
			timeoutString,
			sizeof(timeoutString),
			cFGWPROFILE_FILENAME 
			);

		bResult = FgwStringToNumeric(timeoutString, &timeoutValue, 0);
		if ( ! bResult )
		{
			mEmError_push(0);
			goto lError;
		}
		specData->timeoutSecond = timeoutValue;
	}

	//---------------------------------
	//get variable type
	//---------------------------------
	{
		char variableTypeString[50];
		int variableType;
		BOOL bResult;

		FgwProfile_getString(
			profileSection,
			cProfile_VariableType,
			NULL,
			variableTypeString,
			sizeof(variableTypeString),
			cFGWPROFILE_FILENAME 
			);

		bResult = FgwStringToNumeric(variableTypeString, &variableType, 0);
		if ( ! bResult )
		{
			mEmError_push(0);
			goto lError;
		}
		specData->variableType = (BYTE)variableType;
	}

	/*---------------------------------
	 * get variable offset
	 *---------------------------------*/
	{
		char variableOffsetString[50];
		int variableOffset;
		BOOL bResult;

		FgwProfile_getString(
			profileSection,
			cProfile_VariableOffset,
			NULL,
			variableOffsetString,
			sizeof(variableOffsetString),
			cFGWPROFILE_FILENAME 
			);
		bResult = FgwStringToNumeric(
					variableOffsetString,
					&variableOffset,
					0
					);
		if ( ! bResult )
		{
			mEmError_push(0);
			goto lError;
		}
		specData->variableOffset = (WORD)variableOffset;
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
	if ( specData->hFins != NULL )
	{
		Fins_delete(specData->hFins);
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
	DWORD		dwNumberOfBytesBuf_nouse
	)
{
	pSpecData specData = hmem->accessMethodHandleData;
	FINSHEAD head;
	tFinsPduReadCommand  finsCommand;
	BYTE response[2048];
	pFinsPduReadResponse finsResponse = (pFinsPduReadResponse)response;
	int responseSize;
	int iValue;
	BYTE sendSID;
	UNITID myUnitId;

	(void)dwNumberOfBytesBuf_nouse;
	/*---------------------------------*
	 * compose FINS message
	 *---------------------------------*/
	FinsHead_compose( &head, 0, &specData->peerFinsAddr, -1);
	memset(&finsCommand, 0, sizeof(finsCommand));
	finsCommand.code.MRC = 0x01;
	finsCommand.code.SRC = 0x01;
	switch( psAddr->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		finsCommand.var.type = specData->variableType | 0x00;
		break;
	case EM_BYTE_TYPE:
		finsCommand.var.type = specData->variableType | 0x40;
		break;
	case EM_WORD_TYPE:
		finsCommand.var.type = specData->variableType | 0x80;
		break;
	case EM_DWORD_TYPE:
		finsCommand.var.type = specData->variableType | 0xc0;
		break;
	}
	SETCHANNEL(finsCommand.factor, psAddr->dwNumberOfFactors);
	SETCHANNEL(
		finsCommand.var.offset, 
		psAddr->dwWordOffset + specData->variableOffset
		);
	finsCommand.var.relay = psAddr->byLocateOnWord;
		
	/*---------------------------------*
	 * send FINS message
	 *---------------------------------*/
	iValue = Fins_sendDataEx( 
				specData->hFins, 
				&head, 
				&finsCommand, 
				sizeof(finsCommand), 
				specData->timeoutSecond*1000
				);
	if (! iValue )
	{
		mEmError_push(0);
		return FALSE;
	}
	
	sendSID = head.finsPci.SID;
	Fins_getMyUnitId(specData->hFins, &myUnitId);

	for(;;) 
	{
#if 0
		pid_t pid = peerPid;

		//----- receive message -----
		responseSize = Fins_receiveDataEx2(
							specData->hFins, 
							&head, 
							response, 
							sizeof(response), 
							specData->timeoutSecond*1000,
							&pid
							);
#else
		//----- receive message -----
		responseSize = Fins_receiveData(
							specData->hFins, 
							&head, 
							response, 
							sizeof(response), 
							specData->timeoutSecond*1000
							);
#endif
		//----- if some error occurred, return
		if (responseSize <= 0 )
		{
			mEmError_push(0);
			return FALSE;
		}

		//----- check response -----
		if ( (myUnitId == head.finsPci.DA2)
		&& (sendSID == head.finsPci.SID) 
		&& (memcmp(&finsCommand.code, &finsResponse->code.command, sizeof(finsCommand.code)) == 0))
		{
			//----- if matched correctly, escape the loop -----
			break;	//for(;;)
		}

		//----- when illogical response message received -----

		//----- if user callback specified, call here -----
		if ( specData->readCallback.callback != NULL )
		{
			(*specData->readCallback.callback)(
								specData->hFins,
								&head, 
								response, 
								responseSize,
								specData->readCallback.data
								);
		}
	} //for(;;)

	// error check
	if ((finsResponse->code.MRES & 0x7F) != MRES_OK ||
		(finsResponse->code.SRES & 0x3F) != SRES_OK )
	{ 
		mEmError_push(0);
		return FALSE;
	}

	memcpy(pvBuf, response+sizeof(tFinsPduResponseCode), 
	       responseSize-sizeof(tFinsPduResponseCode));

	return TRUE;
}
//----------------------------------------------------------
static BOOL _readVector(
	pFgwEmMemoryHandle hmem,
	pEmMemoryVector vector,
	DWORD vectorCount
	)
{
	pSpecData specData = hmem->accessMethodHandleData;
	FINSHEAD head;
	BYTE command[2048];
	pFinsPduComplexReadCommand finsCommand = (void*)command;
	BYTE response[2048];
	pFinsPduComplexReadResponse finsResponse = (void*)response;
	int responseSize;
	int iValue;
	BYTE sendSID;
	UNITID myUnitId;
	DWORD count;
	pFinsPduVarInfo	var;
	pEmMemoryVector tmpVector;
	int sendSize = 0;

	/*---------------------------------*
	 * compose FINS message
	 *---------------------------------*/
	FinsHead_compose( &head, 0, &specData->peerFinsAddr, -1);
	memset(command, 0, sizeof(command));
	finsCommand->code.MRC = 0x01;
	finsCommand->code.SRC = 0x04;
	sendSize += sizeof(finsCommand->code);

	var = finsCommand->aVar;
	tmpVector =  vector;
	for ( count = 0; count < vectorCount; count++, var++, tmpVector++)
	{
		switch( tmpVector->address.byTypeOfFactor)
		{
		case EM_BIT_TYPE:
			var->type = specData->variableType | 0x00;
			break;
		case EM_BYTE_TYPE:
			var->type = specData->variableType | 0x40;
			break;
		case EM_WORD_TYPE:
			var->type = specData->variableType | 0x80;
			break;
		case EM_DWORD_TYPE:
			var->type = specData->variableType | 0xc0;
			break;
		}
		SETCHANNEL(
			var->offset, 
			tmpVector->address.dwWordOffset + specData->variableOffset
			);
		var->relay = tmpVector->address.byLocateOnWord;
		sendSize += sizeof(var);
	}
		
	/*---------------------------------*
	 * send FINS message
	 *---------------------------------*/
	iValue = Fins_sendDataEx( 
				specData->hFins, 
				&head, 
				command, 
				sendSize,
				specData->timeoutSecond*1000
				);
	if (! iValue )
	{
		mEmError_push(0);
		return FALSE;
	}
	
	sendSID = head.finsPci.SID;
	Fins_getMyUnitId(specData->hFins, &myUnitId);

	for(;;) 
	{
		//----- receive message -----
		responseSize = Fins_receiveData(
							specData->hFins, 
							&head, 
							response, 
							sizeof(response), 
							specData->timeoutSecond*1000
							);
		//----- if some error occurred, return
		if (responseSize <= 0 )
		{
			mEmError_push(0);
			return FALSE;
		}

		//----- check response -----
		if ( (myUnitId == head.finsPci.DA2)
		&& (sendSID == head.finsPci.SID) 
		&& (memcmp(&finsCommand->code, &finsResponse->code.command, sizeof(finsCommand->code)) == 0))
		{
			//----- if matched correctly, escape the loop -----
			break;	//for(;;)
		}

		//----- when illogical response message received -----

		//----- if user callback specified, call here -----
		if ( specData->readCallback.callback != NULL )
		{
			(*specData->readCallback.callback)(
								specData->hFins,
								&head, 
								response, 
								responseSize,
								specData->readCallback.data
								);
		}
	} //for(;;)

	// error check
	if ((finsResponse->code.MRES & 0x7F) != MRES_OK ||
		(finsResponse->code.SRES & 0x3F) != SRES_OK )
	{ 
		mEmError_push(0);
		return FALSE;
	}

	//----- stuff data on Vector -----
	{
		BYTE* rspPtr = finsResponse->data;
		size_t dataSize = 0;
		tmpVector =  vector;
		for ( count = 0; count < vectorCount; count++, var++, tmpVector++)
		{
			rspPtr += sizeof(BYTE);	// Variable Type

			switch( tmpVector->address.byTypeOfFactor)
			{
			case EM_BIT_TYPE:
			case EM_BYTE_TYPE:
				dataSize = sizeof(BYTE);
				break;
			case EM_WORD_TYPE:
				dataSize = sizeof(WORD);
				break;
			case EM_DWORD_TYPE:
				dataSize = sizeof(DWORD);
				break;
			}
			if ( vector->length < dataSize )
			{
				mEmError_push(0);
				return FALSE;
			}
			memcpy(tmpVector->base, rspPtr, dataSize);
			rspPtr += dataSize;
		}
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
	BYTE buffer[2048];
	pFinsPduWriteCommand finsCommand = (pFinsPduWriteCommand)buffer;
	FINSHEAD head;
	int responseSize;
	BYTE response[2048];
	pFinsPduResponseCode finsResponse = (pFinsPduResponseCode)response;
	int iValue;
//	pid_t peerPid = 0;

	WORD writeDataSize = 0;
	BYTE sendSID;
	UNITID myUnitId;

	FinsHead_compose( &head, 0, &specData->peerFinsAddr, -1);
	memset(finsCommand, 0, sizeof(*finsCommand));
	finsCommand->code.MRC = 0x01;
	finsCommand->code.SRC = 0x02;
	switch( psAddr->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		finsCommand->var.type = specData->variableType | 0x00;
		writeDataSize = psAddr->dwNumberOfFactors;
		break;
	case EM_BYTE_TYPE:
		finsCommand->var.type = specData->variableType | 0x40;
		writeDataSize = psAddr->dwNumberOfFactors;
		break;
	case EM_WORD_TYPE:
		finsCommand->var.type = specData->variableType | 0x80;
		writeDataSize = psAddr->dwNumberOfFactors * sizeof(WORD);
		break;
	case EM_DWORD_TYPE:
		finsCommand->var.type = specData->variableType | 0xc0;
		writeDataSize = psAddr->dwNumberOfFactors * sizeof(DWORD);
		break;
	}
	SETCHANNEL(finsCommand->factor, psAddr->dwNumberOfFactors);
	SETCHANNEL(
		finsCommand->var.offset, 
		psAddr->dwWordOffset + specData->variableOffset
		);
	writeDataSize = min(dwNumberOfBytesData, writeDataSize);
	memcpy(finsCommand->data, pvData, writeDataSize);

	/*---------------------------------*
	 * send FINS message
	 *---------------------------------*/
#if 0
	iValue = Fins_sendDataEx2( 
				specData->hFins, 
				&head, 
				finsCommand, 
				sizeof(*finsCommand)+writeDataSize-1,
				specData->timeoutSecond*1000,
				&peerPid
				);
#else
	iValue = Fins_sendDataEx( 
				specData->hFins, 
				&head, 
				finsCommand, 
				sizeof(*finsCommand)+writeDataSize-1,
				specData->timeoutSecond*1000
				);
#endif //0
	if (! iValue )
	{
		mEmError_push(0);
		return FALSE;
	}
	
	sendSID = head.finsPci.SID;
	Fins_getMyUnitId(specData->hFins, &myUnitId);

	for(;;) 
	{
#if 0
		pid_t pid = peerPid;

		//----- receive message -----
		responseSize = Fins_receiveDataEx2(
							specData->hFins, 
							&head, 
							response, 
							sizeof(response), 
							specData->timeoutSecond*1000,
							&pid
							);
#else
		//----- receive message -----
		responseSize = Fins_receiveData(
							specData->hFins, 
							&head, 
							response, 
							sizeof(response), 
							specData->timeoutSecond*1000
							);
#endif //0

		//----- if some error occurred, return
		if (responseSize <= 0 )
		{
			mEmError_push(0);
			return FALSE;
		}

		//----- check response -----
		if ( (myUnitId == head.finsPci.DA2)
		&& (sendSID == head.finsPci.SID) 
		&& (memcmp(&finsCommand->code, &finsResponse->command, sizeof(finsCommand->code)) == 0))
		{
			//----- if matched correctly, escape the loop -----
			break;	//for(;;)
		}

		//----- when illogical response message received -----

		//----- if user callback specified, call here -----
		if ( specData->writeCallback.callback != NULL )
		{
			(*specData->writeCallback.callback)(
								specData->hFins,
								&head, 
								response, 
								responseSize,
								specData->writeCallback.data
								);
		}
	} //for(;;)

	// error check
	if ((finsResponse->MRES & 0x7F) != MRES_OK ||
		(finsResponse->SRES & 0x3F) != SRES_OK )
	{
		mEmError_push(0);
		return FALSE;
	}

	return TRUE;
}
//----------------------------------------------------------
static BOOL _control(
	pFgwEmMemoryHandle hmem,
	DWORD command,
	void* arg,
	DWORD argSize_nouse
	)
{
	pSpecData specData = hmem->accessMethodHandleData;

	(void)argSize_nouse;
	switch(command)
	{
	case eEmFinsRemoteControl_setReadCallback:
		{
			pEmFinsRemoteControlArg_Callback params = arg;
			specData->readCallback.callback = params->callback;
			specData->readCallback.data = params->data;
		}
		break;
	case eEmFinsRemoteControl_getReadCallback:
		{
			pEmFinsRemoteControlArg_Callback params = arg;
			params->callback = specData->readCallback.callback;
			params->data = specData->readCallback.data;
		}
		break;
	case eEmFinsRemoteControl_setWriteCallback:
		{
			pEmFinsRemoteControlArg_Callback params = arg;
			specData->writeCallback.callback = params->callback;
			specData->writeCallback.data = params->data;
		}
		break;
	case eEmFinsRemoteControl_getWriteCallback:
		{
			pEmFinsRemoteControlArg_Callback params = arg;
			params->callback = specData->writeCallback.callback;
			params->data = specData->writeCallback.data;
		}
		break;
	default:
		return FALSE;
	}
	return TRUE;
}
//----------------------------------------------------------
static tFgwEmMemoryAccessMethods gMethods =
	{
		"EmFinsRemote",
		_open,
		_close,
		_read,
		_write,
		_control,
		_readVector,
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
//----------------------------------------------------------
