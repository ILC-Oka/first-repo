/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C	-n <memoryname>

%C is for peeping the Conditions on FinsGateway EventMemory.
#endif

#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>		//getopt
#include <Fgw/EvtMem.h>

EXPORT void Em_peepCondition(
	HANDLE hMem
	);

BOOL bExit = FALSE;
HANDLE hMem;
void	signal_handler()
{
	bExit = TRUE;
}

int main(
	int argc,
	char** argv
	)
{
    char* memoryName = NULL;
    unsigned opt;

	setbuf(stdout, 0);

	//Analyze the command line options
	while((opt=getopt(argc,argv,"n:"))!=-1) 
	{
		switch(opt) 
		{
		case 'n':
			memoryName = optarg;
			break;
		default:  /* invalid option */
			exit(EXIT_FAILURE);	
			break;
		}
	}

	if ( memoryName == NULL )
	{
		if ( (memoryName = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			exit(-1);
		}

		printf("Input MemoryName(e.g.DM):");
		scanf("%s", memoryName);
	}

	signal(SIGINT, signal_handler);
	signal(SIGPWR, signal_handler);

	hMem = Em_openMemory(memoryName, 0);

	for (;!bExit;)
	{
		Em_peepCondition(hMem);
		sleep(2);
	}
	Em_closeMemory(hMem);
	return 0;
}

