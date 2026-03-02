/*
 * (c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <stdio.h>
#include <string.h>
#include <Fgw/FgwGenericType.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/finspdu.h>

//-----------------------------------------------------------
//-----------------------------------------------------------
int FgwMsgManip_makeResponse(
	BYTE* command,
	BYTE* response,
	BYTE mres,
	BYTE sres
	)
{
	pFinsPduResponseCode responsePtr = (pFinsPduResponseCode)response;

	responsePtr->command = *(pFinsPduCommandCode)command;
	responsePtr->MRES = mres;
	responsePtr->SRES = sres;
	return sizeof(tFinsPduResponseCode);
}
//-----------------------------------------------------------
//-----------------------------------------------------------
int FgwMsgManip_makeResponse2(
	BYTE* command,
	BYTE* response,
	USHORT responseCode
	)
{
	pFinsPduResponseCode responsePtr = (pFinsPduResponseCode)response;

	responsePtr->command = *(pFinsPduCommandCode)command;
	responsePtr->MRES = HIBYTE(responseCode);
	responsePtr->SRES = LOBYTE(responseCode);
	return sizeof(tFinsPduResponseCode);
}
//==================================================
//	FgwString_convertStringToFinsaddress
// convert string FINS address to FINSADDR
// e.g. "0.0.0" -> net 0, node 0, unit 0
//==================================================
BOOL FgwString_convertStringToFinsaddress( 
	char *string,
	LPFINSADDR addr,
	BOOL* useLocalUnit,
	UNITID* localUnitId_nouse
	)
{
	int count = 0;
	int size = strlen(string);
	char *c_p = string;
	char *numHead = string;
	enum { __NET, __NODE, __PORT, __END};
	unsigned int addr_tmp[__END]; /*net, node, port*/
	unsigned int *addr_p = addr_tmp;

	(void)localUnitId_nouse;
	
	for ( ; count < size; c_p++,count++ ){
		if ( *c_p == '.' ){
			*c_p = '\0';
			FgwStringToNumeric(numHead, (int*)addr_p, 0);
			addr_p++;
			numHead = c_p + 1;
		}
	}
	FgwStringToNumeric(numHead, (int*)addr_p, 0);
	if ( addr_p != &(addr_tmp[((int)__END)-1]) )
	{
		//invalid number of '.'
		return FALSE;
	}
	addr->byNetAddr = addr_tmp[(int)__NET];
	addr->byNodeAddr = addr_tmp[(int)__NODE];
	addr->byUnitAddr = addr_tmp[(int)__PORT];

	if ( useLocalUnit != NULL )
		*useLocalUnit = FALSE;	//Currently not supported

	return TRUE;
}
