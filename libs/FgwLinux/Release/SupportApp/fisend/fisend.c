/*
 *	(c) Copyright OMRON Corporation 1998-2000
 *		All Rights Reserved
 */
#ifdef __USAGE
%C [-sr -p <peer> -t <times> -n <name> -d <data> -w <wait> -P <prio>]

%C is for sending a FINS message to peer address.
-p <peer> : specified by "net.node.unit".
-t <times>: continuous send times
-d <data> : send data (FINS command)
-n <Name> : specified this application/unit name
-w <wait> : transmission wait interval (unit:ms) 
-T <wait> : timeout limit for receive  (unit:ms)
-P <prio> : specify priority for this process (unavailable on Linux)
-l <unit#>: send LocalMessage to unit#
-e        : dump FINS response with    separator
-x        : dump FINS response without separator
-r        : redraw screen each sending, like watch,top command
-s        : silence mode for measuring performance
-X        : display only FINS result code
-D        : output detail error for debugging
-E        : print error rate at last
#endif

#include	<errno.h>
#include	<stdio.h>
#include	<stdlib.h>
#include	<signal.h>
#include	<string.h>
#if defined(cFgwPlatform_QNX)
#include	<sys/sched.h>
#endif
#include	<getopt.h>
#include	<Fgw/EvtMem.h>
#include	<Fgw/FgwPerform.h>
#include	<Fgw/vardata.h>
#include	<Fgw/FgwGenlib.h>
#include	<Fgw/finsgw.h>
#include	<Fgw/FgwError.h>

//-------------------------------
//-------------------------------
BOOL bExit = FALSE;
//-------------------------------
//-------------------------------
void exitfunc(int singo)
{
	(void)singo;

	bExit = TRUE;
}
//-------------------------------
//-------------------------------
// with Separator
void DumpDataLine1(char* p, int l)
{
	while( l-- > 0 ){
		fprintf( stdout, "%02X.", *p++ );
	}
	fprintf( stdout, "\n" );
}
// without separater
void DumpDataLine2(char* p, int l, int times)
{
	if( l >= 4 ){
		fprintf( stdout, "%02X%02X %02X%02X ", p[0], p[1], p[2], p[3] );
		l -= 4;
	}
	p += 4;
	while( l-- > 0 ){
		fprintf( stdout, "%02X", *p++ );
	}

	if ( times == 1 )
		fprintf( stdout, " " );
	else
		fprintf( stdout, "\n" );
}

int main(int argc, char** argv)
{
    int		 	opt;
	char*		serverStr = NULL;
	char*		nameStr = NULL;
	char*		dataStr = NULL;

	DWORD		rcvWait = INFINITE;
	int			sndWait = 0;
	int			prio = 10;
	int			sendTimes = 1;

#if defined(cFgwPlatform_QNX)
	short		result;
#endif
	int			count;
	BOOL		rflag = FALSE;
	BOOL		sflag = FALSE;
	BOOL		eflag = FALSE;
	BOOL		xflag = FALSE;
	BOOL		Eflag = FALSE;
	BOOL		Dflag = FALSE;
	BOOL		Xflag = FALSE;
	BOOL		qflag = FALSE;

	BYTE		data[8192];
	char		receiveData[8192];
	int			dataSize;
	FINSHEAD 	head;
	FINSADDR 	address;
	HNET		hNet;
	int 		nLocalDU = -1;
	int 		iValue;
	int			EcntOK = 0;
	int			EcntNG = 0;

	setbuf(stdout,0);
	FgwError_new();
	FgwError_setStackSize(20);
	//Analyze the command line options
	while((opt=getopt(argc,argv,"eqrsxDEXp:n:t:d:P:w:l:"))!=-1) 
	{
		switch(opt) 
		{
		case 'e':	eflag = TRUE;						break;
		case 'q':	qflag = TRUE;						break;
		case 'r':	rflag = TRUE;						break;
		case 's':	sflag = TRUE;						break;
		case 'x':	xflag = TRUE;						break;
		case 'D':	Dflag = TRUE;						break;
		case 'E':	Eflag = TRUE;						break;
		case 'X':	Xflag = TRUE;						break;

		case 'd':	dataStr   = optarg;					break;
		case 'n':	nameStr   = optarg;					break;
		case 'p':	serverStr = optarg;					break;

		case 'l':	sscanf(optarg, "%d", &nLocalDU);	break;
		case 't':	sscanf(optarg, "%d", &sendTimes);	break;
		case 'T':	sscanf(optarg, "%ld",&rcvWait);		break;
		case 'w':	sscanf(optarg, "%d", &sndWait);		break;
		case 'P':	sscanf(optarg, "%d", &prio);		break;

		default:  /* invalid option */
			exit(EXIT_FAILURE);	
			break;
		}
	}

	errno = 0;

#if defined(cFgwPlatform_QNX)
	//------------------------------
	//set priority
	//------------------------------
	result = setprio(getpid(),prio );
	if( result == -1 )
	{
		printf(
			"Error:Set priority failed.[%s]\n" ,
			strerror( errno )
		);
		exit(1);
	}
#endif //defined(cFgwPlatform_QNX)

	//-------------------------------
	// server FINS address conversion
	//-------------------------------
	if ( serverStr == NULL )
	{
		serverStr = calloc(1, 50);
		printf("Input peer FINS address(e.g. 0.0.0):");
		scanf("%s", serverStr);
	}
	if ( ! FgwString_convertStringToFinsaddress( serverStr, &address, NULL, NULL) )
		exit(EXIT_FAILURE);

	//-------------------------------
	// FINS command conversion
	//-------------------------------
	if ( dataStr == NULL )
	{
		dataStr = calloc(1, 300);
		printf("Input send data(e.g. 0501):");
		scanf("%s", dataStr);
	}
	memset(data, 0, sizeof(data));
	//---------------------------------------------
	// Convert StringTyped data to BYTE typed data
	//---------------------------------------------
	dataSize = FgwStringToXfrData( dataStr, data, sizeof(data) );
	if ( dataSize < 0 )
	{
		printf("Error: invalid send data\n");
		exit(-1);
	}

	//---------------------------------------------
	// set this application unit name
	//---------------------------------------------
	if ( nameStr == NULL )
		nameStr = argv[0];

	//-------------------------------
	// Open the FINS Port
	//-------------------------------
	hNet = Fins_newReservedUnit(nameStr);
	if ( hNet == NULL )
	{
		printf("Error: Fins_newReservedUnit failed\n");
		FgwError_simpleDisplayStack();
		exit(-1);
	}

	signal(SIGINT, exitfunc );

	sendTimes = min( 10001, sendTimes );
lLoop:
	FgwPerform_startTimer();
	for (count = sendTimes;count;count--)
	{
		int receiveSize;

		if( bExit == TRUE )
		{
			break;
		}
		if ( (!sflag && !eflag && !xflag && !Xflag) || Dflag )
			printf("Send to %d.%d.%d\n", address.byNetAddr, address.byNodeAddr, address.byUnitAddr);

		if(nLocalDU != -1)
		{
			int sid; 
			printf("LocalDU = %d\n", nLocalDU);

			sid = FinsHead_composeLocalMessage(hNet, nLocalDU, &head, 0, &address, -1);
			if(sid == -1)
				printf("FinsHead_coposeLocalMessage failed\n");
		}
		else
		{
			FinsHead_compose(&head, 0, &address, -1);
		}

		iValue = Fins_sendDataEx(hNet, &head, data, dataSize, 2000);
		if ( iValue <= 0 )
		{
			printf("Fins_sendData failed\n");
			if ( Dflag )
				FgwError_simpleDisplayStack();
			continue;
		}

		if ( !sflag && !Xflag )
			printf("%d ", count);

		receiveSize = Fins_receiveData(
							hNet, 
							&head, 
							receiveData, 
							sizeof(receiveData), 
							rcvWait
							);
		if ( receiveSize != C_RETURN_CODE_FAILED)
		{
			if ( !sflag )
			{
				if ( rflag )
					printf("\f");

				if ( Xflag ){
					printf( "%02X%02X", receiveData[2], receiveData[3] );
				}else if ( xflag ){
					DumpDataLine2( receiveData, receiveSize, sendTimes);
				}else if ( eflag ){
					DumpDataLine1( receiveData, receiveSize);
				}else{
					printf("-----RECEIVED------------------\n");
					printf("-----header--------------------\n");
					DumpDataPrint2(stdout, &head, sizeof(head));
					printf("-----message--------------------\n");
					DumpDataPrint2(stdout, &receiveData, receiveSize);
				}
			}

			if ( Eflag ){
				if ( (receiveData[2]) || (receiveData[3] & 0x3F))
					EcntNG++;
				else
					EcntOK++;  
			}
		}
		else
		{
			if ( Dflag )
				FgwError_simpleDisplayStack();
		}

		if( sndWait > 0 )
		{
#if defined(cFgwPlatform_QNX)
			delay( sndWait );
#else
			usleep(sndWait * 1000);
#endif
		}
	}

	FgwPerform_stopTimer();

	(void)qflag;

	//---------------------------------------
	// calculate and display performance data
	//---------------------------------------
	if ( Xflag ){
		printf("\n");
	}else if ( sendTimes == 1 ){
		double accumTime = FgwPerform_calculate();
		printf( "%lfsec\n", accumTime );
	}else{
		double accumTime = FgwPerform_calculate();
		printf( "%lfsec, times:%5d, average:%lfsec\n",
			accumTime,
			( sendTimes - count ),
			accumTime / (double)( sendTimes - count )
		);
	}

	if ( Eflag )
	{
		double	errRate = 0.0;
		int	Ecnt = EcntOK + EcntNG;
		if ( Ecnt != 0)
		{
			errRate = 100.0 * (double)EcntNG / (double)Ecnt;
		}

		printf( "Error rate=%f%% [%d/%d]\n", errRate, EcntNG, Ecnt );
	}

	//-----------------------------------------
	// if senTimes set over 10000,
	// this program send the data continuously.
	//-----------------------------------------
	if ( sendTimes > 10000 && bExit == FALSE )
		goto lLoop;

	//---------------------------------------
	// Delete FINS port
	//---------------------------------------
	Fins_delete(hNet);
	return	0;
}

