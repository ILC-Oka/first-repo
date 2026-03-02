/*==========================================================================
 *	(c) Copyright OMRON Corporation 2001
 *	All Rights Reserved
 *==========================================================================*/
/*---------IMPORTS		------------------------------------------*/
#include <stdio.h>

#include <Fgw/EvtMemUtil.h>
#include "EvtMemPrivate.h"
/*---------CONSTANT		------------------------------------------*/
/*---------VARIABLES	------------------------------------------*/
/*---------IMPLEMENTS	------------------------------------------*/
EXPORT BOOL _EmUtil_sprintMemoryAddress(
	EM_ADDRESS* address,
	char* string,
	DWORD stringSize_nouse
	)
{
	char* str = string;

	(void)stringSize_nouse;
	//----- offset -----
	str += sprintf( str, "%ld,", address->dwWordOffset);
	//----- size -----
	str += sprintf( str, "%ld,", address->dwNumberOfFactors);
	//----- factor -----
	switch( address->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		str += sprintf( str, "bit,");
		break;
	case EM_BYTE_TYPE:
		str += sprintf( str, "byte,");
		break;
	case EM_WORD_TYPE:
		str += sprintf( str, "word,");
		break;
	case EM_DWORD_TYPE:
		str += sprintf( str, "dword,");
		break;
	case EM_NO_DATA:
	default:
		str += sprintf( str, "non,");
		break;
	}
	//----- locate -----
	str += sprintf( str, "%d", address->byLocateOnWord);

	return TRUE;
}
//----------------------------------------
EXPORT BOOL EmUtil_sprintMemoryAddress(
	HANDLE hMem,
	EM_ADDRESS* address,
	char* string,
	DWORD stringSize
	)
{
	pFgwEmMemoryHandle hmem = (pFgwEmMemoryHandle)hMem;
	char* str = string;

	str += sprintf( str, "%s,", hmem->shmem->baseAddr->name);
	_EmUtil_sprintMemoryAddress( address, str, stringSize - (str - string));

	return TRUE;
}
/*---------END OF FILE	------------------------------------------*/
