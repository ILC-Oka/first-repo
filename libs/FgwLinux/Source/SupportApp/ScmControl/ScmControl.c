/*
 * (c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C -s -t -e -n <service name>

%C is for sending a FINS message to peer address.
-s : start a service
-t : terminate a service
-r : restart a service
-e : enum services
-n : specify the service
#endif

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <Fgw/FgwScm.h>

//void main(int argc, char**argv)
int	main(int argc, char**argv)
{
    unsigned opt;
	char services[1024];
	DWORD numServices;
	char* nameStr = NULL;
	BOOL sflag = FALSE;
	BOOL eflag = FALSE;
	BOOL tflag = FALSE;
	BOOL rflag = FALSE;

	setbuf(stdout,0);

	//Analyze the command line options
	while((opt=getopt(argc,argv,"stren:"))!=-1) 
	{
		switch(opt) 
		{
		case 's':
			sflag = TRUE;
			break;
		case 't':
			tflag = TRUE;
			break;
		case 'r':
			rflag = TRUE;
			break;
		case 'e':
			numServices = FgwScm_enumServices( services, sizeof(services));
			printf("num Services %ld: %s\n", numServices, services);
			eflag = TRUE;
			return 0;
			break;
		case 'n':
			nameStr = optarg;
			break;
		default:  /* invalid option */
			exit(-1);	
			break;
		}
	}

	//-------------------------------
	//
	//-------------------------------
	if ( (nameStr == NULL)&&(sflag || tflag) )
	{
		nameStr = calloc(1, 50);
		printf("Input SERVICE NAME(e.g. CPU_UNIT):");
		scanf("%s", nameStr);
	}

	if ( sflag )
	{
		FgwScm_startService(nameStr);
	}
	else if ( tflag )
	{
		FgwScm_stopService(nameStr);
	}
	else if ( rflag )
	{
		FgwScm_restartService(nameStr);
	}
	else
	{
		numServices = FgwScm_enumServices( services, sizeof(services));
		printf("num Services %ld: %s\n", numServices, services);
	}

	return 0;
}
