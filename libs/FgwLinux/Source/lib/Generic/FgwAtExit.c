/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
#include <stdlib.h>
#include "FgwConfig.h"

//==================================================
//	Fgw_atexit: Termination procedure support
//==================================================
static tExitProc gFgwExitProcs[cFGWGENERIC_EXITPROCS];
static int gNumProcs = 0;
static BOOL bRegistered = FALSE;

//-----------------------------------
//-----------------------------------
static void Fgw_exit(void)
{
	int index;

	//do all procs on exit this process
	for ( index = 0; index < gNumProcs; index++)
	{
		if ( gFgwExitProcs[index] != NULL)
		{
			(*gFgwExitProcs[index])();
			gFgwExitProcs[index] = NULL;
		}
	}
	gNumProcs = 0;
}
//-----------------------------------
//-----------------------------------
int EXPORT Fgw_atexit(
	tExitProc proc
	)
{
	int iRetVal;

	//if didn't register the Termination proc, register now
	if ( ! bRegistered )
	{
		if ( (iRetVal = atexit(Fgw_exit)) != 0 )
		{
			return iRetVal;
		}
		bRegistered = TRUE;
	}

	//search the room of exit proc table
	if ( gNumProcs >= cFGWGENERIC_EXITPROCS )
	{
		//error: no room for registration the exit proc
		return -1;
	}
	gFgwExitProcs[gNumProcs] = proc;
	gNumProcs++;
	return 0;
}
