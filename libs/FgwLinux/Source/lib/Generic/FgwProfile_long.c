/*
 *	(c) Copyright OMRON Corporation 2001-99
 *		All Rights Reserved
 */
//--------------------------------------------
//#include <stdio.h>
//#include <stdlib.h>
#include <string.h>

#include "FgwGenlib.h"
#include "FgwProfile.h"

//--------------------------------------------
//--------------------------------------------
int	FgwProfile_getLong(
	char* section,
	char* entry,
	long defaultValue,
	long* valuePtr,
	char* fileName
	)
{
	char buf[cFGWPROFILE_BUFFSIZE];

	FgwProfile_getString(
		section,
		entry,
		NULL,
		buf,
		sizeof( buf ),
		fileName
		);

	if( strlen( buf ) == 0 )
	{
		*valuePtr = defaultValue;
	}
	else
	{
		if ( ! FgwStringToNumeric( buf, (int*)valuePtr, 0) )
			*valuePtr = defaultValue;
	}
	return( strlen( buf ) );
}
//--------------------------------------------
//--------------------------------------------
int	FgwProfile_getUnsignedLong(
	char* section,
	char* entry,
	unsigned long defaultValue,
	unsigned long* valuePtr,
	char* fileName
	)
{
	char buf[cFGWPROFILE_BUFFSIZE];

	FgwProfile_getString(
		section,
		entry,
		NULL,
		buf,
		sizeof( buf ),
		fileName
		);

	if( strlen( buf ) == 0 )
	{
		*valuePtr = defaultValue;
	}
	else
	{
		if ( ! FgwStringToUnsignedNumeric( buf, valuePtr, 0) )
			*valuePtr = defaultValue;
	}
	return( strlen( buf ) );
}
//--------------------------------------------
