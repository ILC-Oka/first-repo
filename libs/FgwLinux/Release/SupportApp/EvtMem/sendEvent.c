/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE

%C [-T] [-p <portName>] [-n <peerName>]
%C [-p <portName>] [-n <peerName>] [-d <data>]

%C send Event 

option
-T             	: eEmEventPortAttribute_triggerOnly
-p <portName>  	: Event port name (default is "SendEvent")
-n <peerName>  	: peerName of target Event port.	
-d <data>	   	: Event data (e.g. -d TestString)
-c <count> 		: send count (default is infinity)	
-w <time>		: delay time between each sending (msec)

#endif


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
//#include <i86.h>	//for delay()
#include <Fgw/EvtMem.h>
#include <Fgw/FgwError.h>

BOOL bExit = FALSE;

void exitfunc(int signo)
{
	bExit = TRUE;
}
//---------------------------------------------
int main(int argc, char** argv)
{
	HANDLE hEvent;
	EM_AREA area;
	char* portName = NULL;
	char* peerName = NULL;
	char* data = NULL;
	int eventId = 0;
	unsigned int sendTimes;
	int wait = 0;
    unsigned opt;
    int sw = 0;
	int cnt = 0;

	setbuf(stdout,0);

	//Analyze the command line options
	//while((opt=getopt(argc,argv,"Tc:w:p:n:d:"))!=-1) 
	while((opt=getopt(argc,argv,"c:w:p:n:d:"))!=-1) 
	{
		switch(opt) 
		{
		case 'c':
			sscanf(optarg, "%d", &cnt);
			break;
		case 'w':
			sscanf(optarg, "%d", &wait);
			break;
//		case 'T':
//			sw = 1;
//			break;
		case 'p':
			portName = optarg;
			break;
		case 'n':
			peerName = optarg;
			break;
		case 'd':
			data = optarg;
			break;
		default:  /* invalid option */
			exit(EXIT_FAILURE);	
			break;
		}
	}
	if ( portName == NULL )
	{
		if ( (portName = (char*)calloc(1, 300)) == NULL )
		{
			printf("Error: calloc failed\n");
			exit(1);
		}
		sprintf(portName, "SendEvent");
		//printf("Input My PortName:");
		//scanf("%s", portName);
	}
	
	if ( peerName == NULL )
	{
		if ( (peerName = (char*)calloc(1, 300)) == NULL )
		{
			printf("Error: calloc failed\n");
			exit(1);
		}
		printf("Input PeerApplication Name:");
		scanf("%s", peerName);
	}

	signal(SIGINT, exitfunc);
	
	if(sw == 0)
	{
		if ( (hEvent = Em_openEvent( portName )) == NULL )
		{
			printf("Error: Em_openEvent failed\n");
			FgwError_simpleDisplayStack();
			exit(1);
		}

		printf("Input EventID:");
		scanf("%d", &eventId);

		if ( data == NULL )
		{
			if ( (data = (char*)calloc(1, 300)) == NULL )
			{
				printf("Error: calloc failed\n");
				FgwError_simpleDisplayStack();
				exit(1);
			}
			printf("Input Send Data:");
			scanf("%s", data);
		}

		for(sendTimes = 0;!bExit;)
		{
			Em_sendEvent( hEvent, peerName , eventId, &area, data , strlen(data));
			sendTimes++;
			printf("%8d\r", sendTimes);
			if (cnt != 0 && sendTimes == cnt)
				break;
			if ( wait > 0 )
				usleep(wait*1000);
		}

		Em_closeEvent(hEvent);
	}
	else
	{

		if ( (hEvent = Em_openEventEx(portName,eEmEventPortAttribute_triggerOnly,0)) == NULL )
		{
			printf("Error: Em_openEvent failed\n");
			FgwError_simpleDisplayStack();
			exit(1);
		}
		
		for(sendTimes = 0;!bExit;)
		{
			Em_sendEventEx( hEvent,peerName,NULL);
			sendTimes++;
			printf("%8d\r", sendTimes);
			if (cnt != 0 && sendTimes == cnt)
				break;
			if ( wait > 0 )
				usleep(wait*1000);
		}
		printf("\n");	
		Em_closeEvent(hEvent);
	}

	return	0;		
}

