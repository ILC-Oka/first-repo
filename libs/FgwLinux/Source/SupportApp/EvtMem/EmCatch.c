/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
// This is a sample code
#ifdef __USAGE
%C -p <port name> -x -w <timeout>

-x        : wait for tigger (event has no sender data)
-c <clmn> : set display column size(default:10)
%C is a receiver for EmEvent.
This program works as follows;
1) open EventPort as <port name>
2) wait for receive an event from other application
3) display the received event
<port name> : specified portname of this application

#endif

//#include <sys/kernel.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <Fgw/EvtMem.h>
#include <Fgw/vardata.h>
#include <Fgw/FgwError.h>

BOOL bExit = FALSE;

//-------------------------------------
//-------------------------------------
void signal_handler()
{
	bExit = TRUE;
}
//-------------------------------------
//-------------------------------------
int main(int argc, char** argv)
{
	HANDLE hEvent;
	int id;
	DWORD receiveSize;
	BYTE data[2048];
	EM_AREA area;
	char* portName = NULL;
    unsigned opt;
    BOOL bResult;
	unsigned int sendTimes;
	BOOL bTriggerOnly = FALSE;
	DWORD timeout = INFINITE;
	int columns = 10;

	setbuf(stdout, 0);

	//Analyze the command line options
	//while((opt=getopt(argc,argv,"c:xp:w:"))!=-1) 
	while((opt=getopt(argc,argv,"c:p:w:"))!=-1) 
	{
		switch(opt) 
		{
		case 'p':
			portName = optarg;
			break;
//		case 'x':
//			bTriggerOnly = TRUE;
//			break;
		case 'w':
			timeout = atoi(optarg);
			break;
		case 'c':
			sscanf( optarg, "%d", &columns);
			DumpData_columns = columns;
			break;
		default:  /* invalid option */
			exit(EXIT_FAILURE);	
			break;
		}
	}

	signal(SIGINT, signal_handler);

	if ( portName == NULL )
	{
		if ( (portName = calloc(1, 300)) == NULL )
		{
			printf("Error: calloc failed\n");
			exit(1);
		}
		printf("Input EventPort Name(e.g.nisi):");
		scanf("%s", portName);
	}

	//-------------------------------------
	// open EventPort
	//-------------------------------------
	hEvent = Em_openEventEx( 
					portName,
					bTriggerOnly?eEmEventPortAttribute_triggerOnly:eEmEventPortAttribute_eventData ,
					0
					);
	if ( hEvent == NULL )
	{
		printf("Error: Em_openEventEx failed(portName %s)\n", portName);
		FgwError_simpleDisplayStack();
		exit(1);
	}

	//-------------------------------------
	// forever loop
	//-------------------------------------
	for (sendTimes=0;!bExit;)
	{
		//-------------------------------------
		// receive Event
		//-------------------------------------
		bResult = Em_receiveEvent( 
						hEvent,
						&id, 
						&area, 
						data,
						sizeof(data), 
						&receiveSize, 
						timeout 
						);
		if ( ! bResult )
		{
			printf("Em_receiveEvent failed\n");
			continue;
		}

		sendTimes++;

		if ( bTriggerOnly )
		{
			printf("----------------RECEIVED----------------------------------\n");
			printf("Receive(proxy): times:%d\n", sendTimes);
		}
		else
		{
			printf("----------------RECEIVED----------------------------------\n");
			printf("Em_receiveEvent: ID:%d receiveDataSize:%ld\n", id, receiveSize);
			//DumpDataCompactPrint(stdout, &area, sizeof(area) );
			DumpDataPrint2(stdout, &area, sizeof(area) );
			printf("----------------data--------------------------------------\n");
			//DumpDataCompactPrint(stdout, data, receiveSize);
			DumpDataPrint2(stdout, data, receiveSize);
		}
	} //for(;;)

	//-------------------------------------
	// close EventPort
	//-------------------------------------
	Em_closeEvent(hEvent);

	FgwError_simpleDisplayStack();
	return	0;
}

