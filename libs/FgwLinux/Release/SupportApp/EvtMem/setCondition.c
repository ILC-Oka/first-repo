/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Fgw/EvtMem.h>

int main()
{
	HANDLE em;
	EM_CONDITION cond;
	EM_ADDRESS addr;
	DWORD condId;
	char* memoryName = NULL;
	char* portName = NULL;
	int tempInt;

	//-----------------------------------------------
	// MemoryName
	//-----------------------------------------------
	if ( memoryName == NULL )
	{
		if ( (memoryName = (char*)calloc(1, 300)) == NULL )
		{
			printf("Error: calloc failed\n");
			exit(1);
		}
		printf("Input MemoryName(e.g. DM):");
		scanf("%s", memoryName);
	}

	if ( (em = Em_openMemory(memoryName, 0)) == NULL )
	{
		printf("openMemory(%s) failed\n", memoryName);
		exit(1);
	}

	//-----------------------------------------------
	// Memory Address
	//-----------------------------------------------
	printf("Input Offset:");
	scanf("%d", &tempInt);
	addr.dwWordOffset = tempInt;
	addr.byTypeOfFactor = EM_WORD_TYPE;
	addr.dwNumberOfFactors = 1;

	cond.sInAddr = addr;

	//-----------------------------------------------
	// EventRequire: Event/Proxy
	//-----------------------------------------------
	printf("Required Event Type(1-Event, 0-Proxy): ");
	scanf("%d", &tempInt);
	if ( tempInt == 1 )
	{
		cond.sSendObj.eventRequireType = eEventRequireType_Event;
	}
	else
	{
		cond.sSendObj.eventRequireType = eEventRequireType_Proxy;
	}

	if ( cond.sSendObj.eventRequireType == eEventRequireType_Event )
	{
		//-----------------------------------------------
		// Application Port
		//-----------------------------------------------
		if ( portName == NULL )
		{
			if ( (portName = (char*)calloc(1, 300)) == NULL )
			{
				printf("Error: calloc failed\n");
				exit(1);
			}
			printf("Input EventPort Name:");
			scanf("%s", portName);
		}
		strcpy(cond.sSendObj.u.sendObject_Event.lpszEventName, portName);

		//-----------------------------------------------
		// Event ID
		//-----------------------------------------------
		printf("Input Event ID:");
		scanf("%d", &tempInt);
		cond.sSendObj.eventRequireType = eEventRequireType_Event;
		cond.sSendObj.u.sendObject_Event.lEventId = tempInt;
		memset(cond.sSendObj.u.sendObject_Event.sSendArea.lpszMemoryName,0,sizeof(cond.sSendObj.u.sendObject_Event.sSendArea.lpszMemoryName));
		memcpy(cond.sSendObj.u.sendObject_Event.sSendArea.lpszMemoryName, "DM",  2);
		cond.sSendObj.u.sendObject_Event.sSendArea.sAddress = addr;
	}
	else
	{
		printf("Input Proxy PID: ");
		scanf("%d", &tempInt);

		cond.sSendObj.u.proxyPid = tempInt;
	}
	//-----------------------------------------------
	// Calcurate logic
	//-----------------------------------------------
	printf("Condition Logic are ;\n");
	printf("|%2d-AND    |%2d-ANDEQ    |%2d-TRUE  |%2d-NOP   |%2d-EQ    |%2d-LT    |\n",
	AND, ANDEQ, AlwaysTRUE, NOP, EQ, LT);
	printf("|%2d-LE     |%2d-GT       |%2d-GE    |%2d-GELE  |%2d-GTLT  |%2d-GELT  |%2d-GTLE  |\n",
	 LE, GT, GE, GELE, GTLT, GELT, GTLE);
	printf("|%2d-PrevAND|%2d-PrevANDEQ|%2d-PrevEQ|%2d-PrevLT|%2d-PrevLE|%2d-PrevGT|%2d-PrevGE|\n",
	PrevAND, PrevANDEQ, PrevEQ, PrevLT, PrevLE, PrevGT, PrevGE);
	printf("Select number of Condition:");
	scanf("%d", &tempInt);
	cond.sEst.sLogic.sLogicType = tempInt;

	//-----------------------------------------------
	// Calcurate Arguments
	//-----------------------------------------------
	printf("Input Arg1 for Condition:");
	scanf("%d", &tempInt);
	cond.sEst.sLogic.dwConst1 = tempInt;
	printf("Input Arg2 for Condition:");
	scanf("%d", &tempInt);
	cond.sEst.sLogic.dwConst2 = tempInt;

	//----- Initial Calcurate Result -----
	printf("Calcurate Initial Value (2-Auto, 1-True, 0-False): ");
	scanf("%d", &tempInt);
	cond.sEst.sPreviousResult = tempInt;

	//-----------------------------------------------
	// Transision
	//-----------------------------------------------
	printf("On FALSE->FALSE, occure Event? (1:event, 0:no-event):");
	scanf("%d", &tempInt);
	cond.sEst.sAction[FtoF] = tempInt == 1 ? ExecuteOnTransit: NothingOnTransit;

	printf("On FALSE->TRUE,  occure Event? (1:event, 0:no-event):");
	scanf("%d", &tempInt);
	cond.sEst.sAction[FtoT] = tempInt == 1 ? ExecuteOnTransit: NothingOnTransit;

	printf("On TRUE->TRUE,   occure Event? (1:event, 0:no-event):");
	scanf("%d", &tempInt);
	cond.sEst.sAction[TtoT] = tempInt == 1 ? ExecuteOnTransit: NothingOnTransit;

	printf("On TRUE->FALSE,  occure Event? (1:event, 0:no-event):");
	scanf("%d", &tempInt);
	cond.sEst.sAction[TtoF] = tempInt == 1 ? ExecuteOnTransit: NothingOnTransit;

	Em_setCondition(em, &condId, &cond);

	printf("Setted Condition ID is %ld\n", condId);

	Em_closeMemory(em);
	return 0;
}

