//
// (c) Copyright OMRON Corporation 1994,1995-2001
// All Rights Reserved
//

#include "FgwGenlib.h"
#include "FgwProfile.h"

//--------------------------------------------
// 
//--------------------------------------------
BOOL FgwProfile_getUnitId(
	LPSTR fileName,
	LPSTR entryName,
	int* unitId
	)
{
	char tmpStr[cFGWPROFILE_BUFFSIZE];
	int iResult;

	iResult = GetPrivateProfileString( 
			cPROFILE_UNITID,
			entryName,
			NULL,
			tmpStr,
			sizeof(tmpStr),
			fileName
			);
	if ( iResult == 0 )
		return FALSE;

	if ( ! FgwStringToNumeric( tmpStr, unitId, 0) )
		return FALSE;

	return TRUE;
}
//--------------------------------------------
