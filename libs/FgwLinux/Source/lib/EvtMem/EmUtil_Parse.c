/*==========================================================================
 *	(c) Copyright OMRON Corporation 2001
 *	All Rights Reserved
 *==========================================================================*/
/*
 *	EmUtil_Parse.c : parse string for EventMemory
 */
/*---------IMPORTS		------------------------------------------*/
#include <stdlib.h>
#include <string.h>

#include <Fgw/FgwGenlib.h>
#include <Fgw/EvtMemUtil.h>
/*---------CONSTANT		------------------------------------------*/
/*---------VARIABLES	------------------------------------------*/
/*---------IMPLEMENTS	------------------------------------------*/

#ifdef cFgwPlatform_Linux
extern int toupper(int);

static	int	strcmpi(
	const char *pStr1,
	const char *pStr2
)
{
	size_t	i;
	char	str1[255];
	char	str2[255];

	//----- Check NULL
	if( pStr1 == NULL || pStr2 == NULL )
	{
		return( strcmp( pStr1, pStr2 ) );
	}

	//----- Check length
	memcpy( str1, pStr1, min( strlen( pStr1 )+1, sizeof( str1 )));
	memcpy( str2, pStr2, min( strlen( pStr2 )+1, sizeof( str2 )));
	str1[sizeof( str1 )-1]='\0';
	str2[sizeof( str2 )-1]='\0';

	//----- string to upper
	for(i = 0;i < strlen(str1); i++) str1[i]=toupper(str1[i]);
	for(i = 0;i < strlen(str2); i++) str2[i]=toupper(str2[i]);
	return( strcmp( str1, str2 ));
}
#endif

/*----------------------------------------------------------------
 * parseMemoryAddress: 
 *      in: "<name>, <offset>[, <size> [, <factor>, <locate>]] "
 *----------------------------------------------------------------*/
EXPORT BOOL EmUtil_parseMemoryAddress(
	char* addressString,	/*in: address string*/
	char* memoryName,		/*out: memory name */
	DWORD memoryNameSize,	/*in: memory name area size of byte*/
	EM_ADDRESS* address		/*out: parsed address */
	)
{
	char* token;
	char* tmpStr;
	int intValue;
	char copyStr[255];

	/*-----------------------------------
	 * argument check
	 *-----------------------------------*/
	if ( ( addressString == NULL ) || (strlen(addressString) == 0) )
	{
		return FALSE;
	}
	if ( ( memoryName == NULL ) || (memoryNameSize == 0) )
	{
		return FALSE;
	}
	/*-----------------------------------
	 * clone string
	 *-----------------------------------*/
	strncpy(copyStr, addressString, sizeof(copyStr));

	/*-----------------------------------
	 * parse memory name
	 *-----------------------------------*/
	if ( (token = strtok( copyStr, ",")) == NULL )
	{
		return FALSE;
	}
	token = FgwString_cutHeadAndTailSpace(token);
	strncpy(memoryName, token, memoryNameSize);

	if (address == NULL )
	{
		return TRUE;
	}

	address->byTypeOfFactor = EM_WORD_TYPE;
	address->byLocateOnWord = 0;
	address->dwWordOffset = 0;
	address->dwNumberOfFactors = 0;

	/*-----------------------------------
	 * parse offset
	 *-----------------------------------*/
	token = strtok( NULL, ",");
	if ( token == NULL )
	{
		return FALSE;
	}

	tmpStr = FgwString_cutHeadAndTailSpace(token);
	if ( ! FgwStringToNumeric(token, &intValue, 0) )
	{
		return FALSE;
	}
	address->dwWordOffset = intValue;

	/*-----------------------------------
	 * parse size
	 *-----------------------------------*/
	if ( (token = strtok( NULL, ",")) == NULL )
	{
		address->dwNumberOfFactors = 1;
		return TRUE;
	}
	if ( (tmpStr = FgwString_cutHeadAndTailSpace(token)) == NULL )
	{
		address->dwNumberOfFactors = 1;
	}
	else
	{
		if ( ! FgwStringToNumeric(tmpStr, &intValue, 0) )
		{
			return FALSE;
		}
		address->dwNumberOfFactors = intValue;
	}

	/*-----------------------------------
	 * parse factor type
	 *-----------------------------------*/
	if ( (token = strtok( NULL, ",")) == NULL )
	{
		return TRUE;
	}
	if ( (tmpStr = FgwString_cutHeadAndTailSpace(token)) == NULL )
	{
		address->byTypeOfFactor = EM_WORD_TYPE;
	}
	else
	{
		if ( strcmpi( "bit", tmpStr) == 0 )
		{
			address->byTypeOfFactor = EM_BIT_TYPE;
		}
		else if ( strcmpi( "byte", tmpStr) == 0 )
		{
			address->byTypeOfFactor = EM_BYTE_TYPE;
		}
		else if ( strcmpi( "dword", tmpStr) == 0 )
		{
			address->byTypeOfFactor = EM_DWORD_TYPE;
		}
		else if ( strcmpi( "word", tmpStr) == 0 )
		{
			address->byTypeOfFactor = EM_WORD_TYPE;
		}
		else
		{
			return FALSE;
		}
	}

	/*-----------------------------------
	 * parse locate on word
	 *-----------------------------------*/
	if ( (token = strtok( NULL, ",")) == NULL )
	{
		return TRUE;
	}
	tmpStr = FgwString_cutHeadAndTailSpace(token);
	if ( ! FgwStringToNumeric(tmpStr, &intValue, 0) )
	{
		return FALSE;
	}
	address->byLocateOnWord = intValue;

	return TRUE;
}
//----------------------------------------------------------------
//
//----------------------------------------------------------------
EXPORT EM_LOGIC_TYPE EmUtil_parseConditionLogic(
	LPTSTR string
	)
{
	const struct _EmLogicTypeList
	{
		LPCTSTR name;
		EM_LOGIC_TYPE value;
	} _list[] =
	{
		{ "BITOR", 		AND },
		{ "BITAND", 	ANDEQ },
		{ "TRUE", 		AlwaysTRUE },
		{ "AlwaysTRUE", AlwaysTRUE },
		{ "NonZero", 	NOP },
		{ "EQ", 		EQ },
		{ "LT", 		LT },
		{ "LE", 		LE },
		{ "GT", 		GT },
		{ "GE", 		GE },
		{ "GELE", 		GELE },
		{ "GTLT", 		GTLT },
		{ "GTLE", 		GTLE },
		{ "PrevBITOR", 	PrevAND },
		{ "PrevBITAND",	PrevANDEQ },
		{ "PrevEQ", 	PrevEQ },
		{ "PrevLT", 	PrevLT },
		{ "PrevLE", 	PrevLE },
		{ "PrevGT", 	PrevGT },
		{ "PrevGE", 	PrevGE },
		{ "ANDEQ", 		ANDEQ },
		{ "AND",	 	AND },
		{ "PrevAND", 	PrevAND },
		{ "PrevANDEQ", 	PrevANDEQ },
		{ "NOP", 		NOP },
		{ NULL,			LOGIC }
	};
	const struct _EmLogicTypeList* ptr = _list;
	
	if ( string == NULL )
		return LOGIC;

	for ( ; ptr->name != NULL; ptr++ )
	{
		if ( strcmpi( ptr->name, string) == 0 )
			return ptr->value;
	}

	return LOGIC;
}
//----------------------------------------------------------------
//
//----------------------------------------------------------------
EXPORT BOOL EmUtil_parseActions(
	LPTSTR string,
	EM_ACTION action[]
	)
{
	const struct _EmActionList
	{
		LPCTSTR name;
		enum TagEmTransitType value;
	} _list[] =
	{
		{ "FF", 		FtoF },
		{ "FtoF", 		FtoF },
		{ "FT", 		FtoT },
		{ "FtoT", 		FtoT },
		{ "TT", 		TtoT },
		{ "TtoT", 		TtoT },
		{ "TF", 		TtoF },
		{ "TtoF", 		TtoF },
		{ NULL,			TRANSIT }
	};
	const struct _EmActionList* ptr = _list;
	char workStr[150];
	char* token;
	int index;

	if ( string == NULL )
		return TRUE;

	//Linux: sizeof(action)/sizeof(action[0]) --> TRANSIT
	//Linux: The function parameter "action" is not consist size.
//	for ( index = 0; index < sizeof(action)/sizeof(action[0]);index++)
	for ( index = 0; index < TRANSIT;index++)
		action[index] = NothingOnTransit;

	strcpy( workStr, string);

	if ( (token = strtok( workStr, ",")) == NULL )
	{
		return TRUE;
	}

	do
	{
		token = FgwString_cutHeadAndTailSpace( token );
		if ( (token == NULL) || (strlen(token) == 0) )
			goto lNextToken;

		for ( ptr = _list; ptr->name != NULL; ptr++ )
		{
			if ( strcmpi( ptr->name, token) == 0 )
			{
				action[ptr->value] = ExecuteOnTransit;
			}
		}
lNextToken:
		token = strtok( NULL, ",");
	} 
	while (token != NULL );

	return TRUE;
}
//----------------------------------------------------------------
//
//----------------------------------------------------------------
EXPORT BOOL EmUtil_parseEstimation(
	pEM_ESTIMATION estimation,		//out:
	LPTSTR logicStr,				//in :
	DWORD arg1,						//in :
	DWORD arg2,						//in :
	LPTSTR transitionStr,			//in :
	EM_PREVIOUS_RESULT prevResult	//in :	
	)
{
	estimation->sLogic.sLogicType = EmUtil_parseConditionLogic( logicStr );
	if ( estimation->sLogic.sLogicType == LOGIC )
		return FALSE;

	estimation->sLogic.dwConst1 = arg1;
	estimation->sLogic.dwConst2 = arg2;

	EmUtil_parseActions( transitionStr, estimation->sAction);

	estimation->sPreviousResult = prevResult;

	return TRUE;
}
//----------------------------------------------------------------
