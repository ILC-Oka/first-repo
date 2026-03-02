/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <Fgw/EvtMem.h>
#include <Fgw/FgwError.h>

int main(int argc, char**argv)
{
	HANDLE em;
	char* memoryName=NULL;
	int condId;

	if ( memoryName == NULL )
	{
		if ( (memoryName = (char*)calloc(1, 300)) == NULL )
		{
			printf("Error: calloc failed\n");
			exit(1);
		}
		printf("Input Memory Name(e.g.DM):");
		scanf("%s", memoryName);
	}

	em = Em_openMemory(memoryName, 0);

	printf("Inpur ConditionID for remove:");
	scanf("%d", &condId);

	Em_clearCondition(em, condId);

	Em_closeMemory(em);

	FgwError_simpleDisplayStack();
	return 0;
}

