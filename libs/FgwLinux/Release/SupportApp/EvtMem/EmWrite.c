/*
 *	(c) Copyright OMRON Corportion
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <getopt.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwPerform.h>
#include <Fgw/EvtMem.h>

BOOL bExit = FALSE;

void exitfunc(int signo)
{
	(void)signo;

	bExit = TRUE;
}
//------------------------------------------------------
//
int main(int argc, char**argv)
{
	HANDLE hMem;
	WORD* buf;
    int opt;
    int count;
    char* memoryName = NULL;
    char* offsetStr = NULL;
    char* sizeStr = NULL;
    char* dataStr = NULL;
    int offset;
    int size;
    int writeTimes = 1;
	int fn = 0;
	int fo = 0;
	int fs = 0;
	int fd = 0;

	setbuf(stdout, 0);

	//Analyze the command line options
	while((opt=getopt(argc,argv,"n:o:s:d:"))!=-1) 
	{
		switch(opt) 
		{
		case 'n':	memoryName = optarg;	break;
		case 'o':	offsetStr = optarg;		break;
		case 's':	sizeStr = optarg;		break;
		case 'd':	dataStr = optarg;		break;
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
		fn = 1;
		printf("Input MemoryName(e.g.DM):");
		scanf("%s", memoryName);
	}

	if ( offsetStr == NULL )
	{
		if ( (offsetStr = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			if ( fn )
				free( memoryName );
			exit(-1);
		}
		fo = 1;
		printf("Input Memory Offset(e.g.0):");
		scanf("%s", offsetStr);
	}

	if ( sizeStr == NULL )
	{
		if ( (sizeStr = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			if ( fn )	free( memoryName );
			if ( fo )	free( offsetStr );
			exit(-1);
		}
		fs = 1;
		printf("Input Memory Size(e.g.100):");
		scanf("%s", sizeStr);
	}

	if ( ! FgwStringToNumeric(sizeStr, &size, 0) )
	{
		printf("invalid memory size %s\n", sizeStr);
		if ( fn )	free( memoryName );
		if ( fo )	free( offsetStr );
		if ( fs )	free( sizeStr );
		exit(-1);
	}


	if ( dataStr == NULL )
	{
		if ( (dataStr = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			if ( fn )	free( memoryName );
			if ( fo )	free( offsetStr );
			if ( fs )	free( sizeStr );
			exit(-1);
		}
		fd = 1;
		printf("Input Data (e.g.12ef):");
		scanf("%s", dataStr);
	}

	if ( ! FgwStringToNumeric(offsetStr, &offset, 0) )
	{
		printf("invalid memory offset %s\n", offsetStr);
		if ( fn )	free( memoryName );
		if ( fo )	free( offsetStr );
		if ( fs )	free( sizeStr );
		if ( fd )	free( dataStr );
		exit(-1);
	}

	if ( (buf = (WORD*)calloc(1, size * sizeof(WORD))) == NULL )
	{
		printf("calloc failed\n");
		if ( fn )	free( memoryName );
		if ( fo )	free( offsetStr );
		if ( fs )	free( sizeStr );
		if ( fd )	free( dataStr );
		exit(-1);
	}

	if ( ! FgwStringToNumeric(sizeStr, &size, 0) )
	{
		printf("invalid memory size %s\n", sizeStr);
		if ( fn )	free( memoryName );
		if ( fo )	free( offsetStr );
		if ( fs )	free( sizeStr );
		if ( fd )	free( dataStr );
		exit(-1);
	}

	//-------------------------------------
	//-------------------------------------
	if ( (hMem = Em_openMemory(memoryName, NULL)) == NULL )
	{
		printf("Coudn't open Memory %s\n", memoryName);
		if ( fn )	free( memoryName );
		if ( fo )	free( offsetStr );
		if ( fs )	free( sizeStr );
		if ( fd )	free( dataStr );
		exit(-1);
	}

	signal(SIGINT, exitfunc);

	FgwPerform_startTimer();

	FgwStringToXfrData( dataStr, (BYTE*)buf, size*sizeof(WORD) );

	//for ( count = 0; /*! bExit*/count < 10000000; count++)
	for ( count = 0;(count < writeTimes)&&(! bExit);count++)
	{
		EM_ADDRESS addr;

		printf("%010d\r", count);

		addr.byTypeOfFactor = EM_WORD_TYPE;
		addr.dwWordOffset = offset;
		addr.dwNumberOfFactors = size;

		Em_writeMemory( hMem, &addr, buf, size*sizeof(WORD));
	}

	FgwPerform_stopTimer();
	{
		double accumTime;
		accumTime = FgwPerform_calculate();
		printf("%lf, times:%d, average:%lf\n", accumTime, count, accumTime / count);
	}
	//-------------------------------------
	if ( fn )	free( memoryName );
	if ( fo )	free( offsetStr );
	if ( fs )	free( sizeStr );
	if ( fd )	free( dataStr );
	Em_closeMemory(hMem);
	return 0;
}

