/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "FgwConfig.h"
#include "FgwGenlib.h"

//==================================================
//	FgwStringToNumeric
//==================================================
BOOL FgwStringToNumeric(
	LPSTR string,
	int *numeric,
	int base
	)
{
	LPSTR strPtr;

	*numeric = strtol(string, &strPtr, base);

	return ( strPtr != (string+strlen(string)) )? FALSE:TRUE;
}
//==================================================
//	FgwStringToUnsignedNumeric
//==================================================
BOOL FgwStringToUnsignedNumeric(
	LPSTR string,
	unsigned long *numeric,
	int base
	)
{
	LPSTR strPtr;

	*numeric = strtoul(string, &strPtr, base);

	return ( strPtr != (string+strlen(string)) )? FALSE:TRUE;
}
//==================================================
//	FgwStringToXfrData
// convert string FINS data to byte data
// e.g. "0501" -> 0x05, 0x01
//==================================================
int FgwStringToXfrData(
	LPSTR dataStr,
	BYTE* data,
	DWORD dataSize
	)
{
	char tempByteStr[3];
	DWORD stringSize = strlen(dataStr);
	DWORD count;
	int bytes = 0;
	int byteValue;

	if ( dataSize < ( stringSize/2 + stringSize%2) )
		return -1;

	tempByteStr[2] = '\0';

	for ( count = 0; count < stringSize; count += 2)
	{
		tempByteStr[0] = *dataStr++;
		tempByteStr[1] = *dataStr++;
		byteValue = strtol(tempByteStr, NULL, 16);
		*data++ = byteValue;
		bytes++;
	}
	return bytes;
}
//==================================================
//	FgwString_XfrDataToString
// convert byte FINS data to String
// e.g. 0x05, 0x01 -> "0501" 
//==================================================
int FgwString_XfrDataToString(
	BYTE* data,
	DWORD dataSize,
	LPSTR dataStr,
	DWORD dataStrSize
	)
{
	DWORD  count;
	char* strPtr = dataStr;

	if ( dataStrSize < ( dataSize*2+1) )	//+1 for NULL
		return -1;

	for ( count = 0; count < dataSize; count++,data++ )
	{
		strPtr += sprintf(strPtr, "%02x", *data);
	}
	*data = '\0';

	return count*2;
}
