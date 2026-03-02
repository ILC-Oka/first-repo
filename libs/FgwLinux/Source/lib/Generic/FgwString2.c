/*
 *	(c) Copyright OMRON Corporation 2001
 *		All Rgihts Reserved
 */
#include <stdlib.h>
#include <string.h>
#include "FgwConfig.h"
#include "FgwGenlib.h"
//==================================================
// FgwString_getBaseName
//==================================================
char* FgwString_getBaseName(
	char* string,
	char* separators
	)
{
	char* workPtr ;
	char* workPtr2;

	for ( workPtr = string; workPtr != NULL;)
	{
		workPtr2 = strpbrk( workPtr, separators);
		if ( workPtr2 == NULL )
		{
			return workPtr;
		}
		workPtr = workPtr2+1;
	}
	return NULL;
}

