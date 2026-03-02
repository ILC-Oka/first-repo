/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include	"EvtMemPrivate.h"

//----------------------------------------------------------
static tFgwEmMemoryAccessMethods gmethods =
{
	"EmSRAMAccess",
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL
};
//----------------------------------------------------------
BOOL Method_init(
	pFgwEmMemoryAccessMethods* methods
	)
{
	*methods = &gmethods;

	return TRUE;
}

