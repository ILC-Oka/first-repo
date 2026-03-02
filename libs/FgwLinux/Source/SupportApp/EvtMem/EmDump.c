/*
 *	(c) Copyright OMRON Corporation 1998-99
 *		All Rights Reserved.
 */
#ifdef __USAGE
%C [-n <name> -o <offset> -s <size> ...]

%C dumps the EventMemory.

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
#include <Fgw/FgwConfig.h>

#ifdef cFgwPlatform_QNX
#include	<sys/sched.h>
#endif

#include 	<getopt.h>
#include	<Fgw/EvtMem.h>
#include	<Fgw/FgwPerform.h>
#include	<Fgw/vardata.h>
#include	<Fgw/FgwGenlib.h>
#include	<Fgw/FgwError.h>


BOOL bExit = FALSE;

void exitfunc(int signo)
{
	(void)signo;

	bExit = TRUE;
}

//------------------------------------------------------
//
int main(int argc, char** argv)
{
    int			opt;
	char*		memoryName;
	char		memoryNameBuf[256];
    int			offset	= -1;
    int			size	= -1;
	int			time	= -1;
	int			wait	= -1;
	int			prio	= 10;
	int			doller	= -1;
	int			clear	= -1;
	int			quick	= -1;
	short		i;
#ifdef cFgwPlatform_QNX
	short		result;
#endif
	double		accumTime;
    BOOL		quietFlag	= FALSE;
	WORD		buf[1024];
	DWORD		byteSize;
	HANDLE		hMem;
	EM_ADDRESS	addr;

	memoryNameBuf[1]= 0;
	//Analyze the command line options
	while((opt=getopt(argc,argv,"P:o:w:n:s:t:qdDCQ"))!=-1) 
	{
		switch(opt) 
		{
		case 'P':
			sscanf( optarg, "%d", &prio);
			break;
		case 's':
			sscanf( optarg, "%d", &size);
			break;
		case 'o':
			sscanf( optarg, "%d", &offset);
			break;
		case 'n':
			strcpy( memoryNameBuf + 1, optarg );
			break;
		case 't':
			sscanf( optarg, "%d", &time);
			break;
		case 'w':
			sscanf( optarg, "%d", &wait);
			break;
		case 'q':
			quietFlag = TRUE;
			break;
		case 'd':
			// cancel of automatic '$' addition to the top of memory name
			doller = 1;
			break;
		case 'D':
			// ommit some parameters as default
			size = 1;
			offset = 0;
			time = 1;
			wait = 1;
			break;
		case 'C':
			clear = 1;
			break;
		case 'Q':
			quick = 1;
			break;

		default:  /* invalid option */
			exit(EXIT_FAILURE);	
			break;
		}
	}
	errno = 0;

#ifdef cFgwPlatform_QNX
	result = setprio(getpid(),prio );
	if( result == -1 )
	{
		printf(
			"Error:Set priority failed.[%s]\n" ,
			strerror( errno )
		);
		exit(1);
	}
#endif //cFgwPlatform_QNX

	if ( memoryNameBuf[1] == 0 )
	{
		printf("Input Memory Name(e.g.DM)      : ");
		scanf("%s", memoryNameBuf + 1);
	}
	if ( offset == -1 )
	{
		printf("Input Memory Offset(e.g.0)     : ");
		scanf("%d", &offset);
	}
	if ( size == -1 )
	{
		printf("Input Memory Size(channel size): ");
		scanf("%d", &size);
	}
	if ( time == -1 )
	{
		printf("Input times(>10000:Infinity)   : ");
		scanf("%d", &time);
	}
	if ( wait == -1 )
	{
		printf("Wait time(msec)                : ");
		scanf("%d", &wait);
	}

	memoryName = memoryNameBuf;
	if ( doller == -1 )
	{
		// automatic add '$' character on the top of memory name
		if ( memoryNameBuf[1] == '$' )
		{
			memoryName = memoryNameBuf + 1;
		}
		else
		{
			memoryNameBuf[0]= '$';
		}
	}
	else
	{
		// cancel automatic '$' addition
		memoryName = memoryNameBuf + 1;
	}

	//-------------------------------------
	//-------------------------------------
	hMem = Em_openMemory(memoryName, NULL);
	if ( hMem == NULL )
	{
		printf("Error: Em_openMemory(%s) failed\n", memoryName);
		FgwError_simpleDisplayStack();
		exit(1);
	}

	signal(SIGINT, exitfunc);
	time = min( 10001, time );

	memset(
		&addr,
		0x0,
		sizeof( addr )
	);
	addr.byTypeOfFactor		= EM_WORD_TYPE;
	addr.dwWordOffset		= offset;
	addr.dwNumberOfFactors	= size;

ILoop:
	setbuf(stdout, NULL);
	FgwPerform_startTimer();
	for( i = time; i > 0; i-- )
	{
		if( bExit == TRUE )
		{
			break;
		}

		Em_getBytesBuffer(
			&addr,
			&byteSize
		);

		if (! Em_readMemory( (HANDLE)hMem, &addr, buf, byteSize ) )
		{
			FgwError_simpleDisplayStack();
			Em_closeMemory(hMem);
			exit(1);
		}

		if( wait > 0 )
		{
#ifdef cFgwPlatform_QNX
			delay( wait );
#else
			usleep(wait*1000);
#endif //cFgwPlatform_QNX
		}

		if ( quietFlag == TRUE )
		{
			continue;
		}

		if ( time > 1 && clear == -1 )
		{
			printf("\x1b[01;01H");
			printf("\x1b[2J");
		}

		if ( quick < 0 )
		{
			printf(
				"\f----Memory %s(%d) - %d channels ----\n", 
				memoryName,
				offset,
				size
			);
			DumpDataPrint2(
				stdout,
				buf,
				byteSize
				);
		}
		else
		{
			DWORD	s;
			for( s = 0; s < byteSize; s++ )
			{
				printf( "%02X", buf[s] );
			}
			printf( "\n" );
		}
	}
	FgwPerform_stopTimer();
	if ( quick < 0 )
	{
		accumTime = FgwPerform_calculate();
		printf(
			"%lfsec, times:%5d, average:%lfsec\n",
			accumTime,
			( time - i ),
			(accumTime / (double)(time - i ))
		);
	}

	if( time > 10000 && bExit == FALSE )
	{
		goto ILoop;
	}

	//-------------------------------------
	Em_closeMemory(hMem);
	return 0;
}
