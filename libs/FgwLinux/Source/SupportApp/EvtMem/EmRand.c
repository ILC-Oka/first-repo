/*
 *	(c) Copyright OMRON Corportion 1998-1999
 *		All Rights Reserved
 */
#ifdef __USAGE
%C [-n <name> -o <offset> -s <size> ...]

%C writes randomize data on a specified EventMemory.

-n <name>  : specified EventMemory name
-o <offset>: dump data offset
-s <size>  : dump data size (by Channel)
-t <times> : continuous send times
-q         : quite mode for measuring performance
-w <wait>  : transmission wait interval
-r         : redraw screen
-P <prio>  : specify priority for this process
#endif

#include	<errno.h>
#include	<stdio.h>
#include	<stdlib.h>
#include	<signal.h>
#include	<string.h>
#if defined(cFgwPlatform_QNX)
#include	<sys/sched.h>
#endif
#include <getopt.h>
#include	<Fgw/EvtMem.h>
#include	<Fgw/FgwPerform.h>
#include	<Fgw/vardata.h>
#include	<Fgw/FgwGenlib.h>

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
    int				offset;
    int				size;
	int				time;
	int				wait = -1;
	int				prio = 10;
    int				index;
	short			i;
#if defined(cFgwPlatform_QNX)
	short			result;
#endif
	double			accumTime;
    int				opt;
	WORD			*buf;
	HANDLE			hMem;
	EM_ADDRESS		addr;
    char			*memoryName	= NULL;
    char			*offsetStr	= NULL;
    char			*sizeStr	= NULL;
    char			*timeStr	= NULL;
    BOOL			quietFlag	= FALSE;

	setbuf(stdout, 0);

	//Analyze the command line options
	while((opt=getopt(argc,argv,"P:w:t:n:o:s:q"))!=-1) 
	{
		switch(opt) 
		{
		case 'P':
			sscanf( optarg, "%d", &prio );
			break;
		case 's':
			sizeStr = optarg;
			break;
		case 'o':
			offsetStr = optarg;
			break;
		case 'n':
			memoryName = optarg;
			break;
		case 't':
			timeStr = optarg;
			break;
		case 'w':
			sscanf( optarg, "%d", &wait);
			break;
		case 'q':
			quietFlag = TRUE;
			break;
		default:  /* invalid option */
			exit(EXIT_FAILURE);	
			break;
		}
	}

	errno = 0;
#if defined(cFgwPlatform_QNX)
	result = setprio(getpid(),prio );
	if( result == -1 )
	{
		printf(
			"Error:Set priority failed.[%s]\n" ,
			strerror( errno )
		);
		exit(1);
	}
#endif //0

	if ( memoryName == NULL )
	{
		if ( (memoryName = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			exit(-1);
		}

		printf("Input MemoryName(e.g.DM)       : ");
		scanf("%s", memoryName);
	}

	if ( offsetStr == NULL )
	{
		if ( (offsetStr = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			exit(-1);
		}

		printf("Input Memory Offset(e.g.0)     : ");
		scanf("%s", offsetStr);
	}

	if ( sizeStr == NULL )
	{
		if ( (sizeStr = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			exit(-1);
		}

		printf("Input Memory Size(channel size): ");
		scanf("%s", sizeStr);
	}

	if ( timeStr == NULL )
	{
		if ( (timeStr = calloc(1, 300)) == NULL )
		{
			printf("calloc failed\n");
			exit(-1);
		}

		printf("Input times(>10000:Infinity)   : ");
		scanf("%s", timeStr);
	}

	if ( wait == -1 )
	{
		printf("Wait time(msec)                : ");
		scanf("%d", &wait);
	}

	if ( ! FgwStringToNumeric(offsetStr, &offset, 0) )
	{
		printf("invalid memory offset %s\n", offsetStr);
		exit(-1);
	}

	if ( ! FgwStringToNumeric(sizeStr, &size, 0) )
	{
		printf("invalid memory size %s\n", sizeStr);
		exit(-1);
	}

	if ( (buf = (WORD*)calloc(1, size * sizeof(WORD))) == NULL )
	{
		printf("calloc failed\n");
		exit(-1);
	}

	if ( ! FgwStringToNumeric(timeStr, &time, 0) )
	{
		printf("invalid time count %s\n", timeStr );
		exit(-1);
	}

	time = min( 10001, time );

	//-------------------------------------
	//-------------------------------------
	if ( (hMem = Em_openMemory(memoryName, NULL)) == NULL )
	{
		printf("Coudn't open Memory %s\n", memoryName);
		exit(-1);
	}

	signal(SIGINT, exitfunc);

	memset(
		&addr,
		0x0,
		sizeof( addr )
	);
	addr.byTypeOfFactor		= EM_WORD_TYPE;
	addr.dwWordOffset		= offset;
	addr.dwNumberOfFactors	= size;

ILoop:
	FgwPerform_startTimer();
	for( i = time; i > 0; i-- )
	{
		if( bExit == TRUE )
		{
			break;
		}
		if ( quietFlag == FALSE )
		{
			printf("%10d\r", i );
		}
		for ( index = 0; index < size; index++ )
		{
			buf[index] = rand() & 0xffff;
		}
		Em_writeMemory(
			(HANDLE)hMem,
			&addr,
			buf,
			(size*2)
		);
		if( wait > 0 )
		{
			usleep( wait*1000 );
		}
	}
	FgwPerform_stopTimer();
	accumTime = FgwPerform_calculate();
	printf(
		"%lfsec, times:%5d, average:%lfsec\n",
		accumTime,
		(time - i),
		(accumTime / (double)(time - i))
	);

	if( time > 10000 && bExit == FALSE )
	{
		goto ILoop;
	}

	//-------------------------------------
	Em_closeMemory(hMem);
	return 0;
}

