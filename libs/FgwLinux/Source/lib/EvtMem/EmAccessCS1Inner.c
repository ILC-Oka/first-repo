/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include	"EvtMemPrivate.h"

//----------------------------------------------------------
static tFgwEmMemoryAccessMethods gMethods  =
{
	"CS1Inner",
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
	*methods = &gMethods ;

	return TRUE;
}
