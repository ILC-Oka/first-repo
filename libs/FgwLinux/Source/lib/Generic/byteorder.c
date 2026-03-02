/*
 * (c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <Fgw/FgwGenericType.h>
#include <Fgw/finspdu.h>

//-----------------------------------------------------------
//-----------------------------------------------------------
DWORD convertIntelDwordToNbDword(
	DWORD intelDword
	)
{
	DWORD nbDword;
	BYTE* src = (BYTE*)&intelDword;
	BYTE* dest = (BYTE*)&nbDword;

	dest[3] = src[0];
	dest[2] = src[1];
	dest[1] = src[2];
	dest[0] = src[3];

	return nbDword;
}

