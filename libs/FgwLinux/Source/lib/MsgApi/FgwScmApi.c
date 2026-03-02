/*
 *	(c) Copyright OMRON Corporation 1998,2000
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <signal.h>
//#include <const.h>
#include <time.h>

#include "finsgate.h"
#include "Fgw/FgwShmem.h"
#include "FgwMsgError.h"
#include "FgwProfile.h"


/*--------------------------------------------------
 * GLOBAL VARIABLE
 *--------------------------------------------------*/
#define	cPROFILE_SERVICES_SECTION	"Services"
#define	cPROFILE_SERVICES_ENTRY		"Services"
#define	cPROFILE_STARTTYPE_ENTRY	"StartType"
#define	cPROFILE_STARTTYPE_VALUE	"auto"
#define	cPROFILE_IMAGEPATH_ENTRY	"ImagePath"
#define	cPROFILE_COMMANDLINE_ENTRY	"CommandLine"
#define	TERM_SIGNO					3

static DWORD FgwScm_copySegment(
	pFgwMsgSegment	pCopySegment
)
{
	pFgwShmemHandle		handle;
	tFgwMsgSegment		copySegment;

	/*--------------------------------------------------
	 * open shared memory
	 *--------------------------------------------------*/
	handle = FgwMsgSegment_open();
	if ( handle == NULL ) {
		return 0;
	}

	/*--------------------------------------------------
	 * lock shared memory
	 *--------------------------------------------------*/
	if ( FgwShmem_lock(handle) < 0 ) {
		mFgwError_pushMsgError( GW_ERROR_WAIT_MUTEX_FAILED );
		return 0;
	}

	/*--------------------------------------------------
	 * copy shared memory
	 *--------------------------------------------------*/
	memcpy(pCopySegment, (pFgwMsgSegment)handle->baseAddr->data, sizeof(copySegment));

	/*--------------------------------------------------
	 * unlock shared memory
	 *--------------------------------------------------*/
	if ( FgwShmem_unlock(handle) < 0 ) {
		mFgwError_pushMsgError( GW_ERROR_SHMEM_UNLOCK );
		return 0;
	}

	/*--------------------------------------------------
	 * close shared memory
	 *--------------------------------------------------*/
	FgwMsgSegment_close(handle);
	return	1;
}

/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT DWORD FgwScm_enumServices(
	BYTE* servicesStr,	/* in/out: each service devide by ", " */
	DWORD servicesStrSize
	)
{
	tFgwMsgSegment		copySegment;
	pUnitTableRec		ut;
	char				services[512];
	char*				strPtr;
	int					countServices = 0;
	int					index;
	int					length;

	if ( ! FgwScm_copySegment( &copySegment ) ) {
		return	0;
	}

	ut = copySegment.unitTable;
	memset(services, 0, sizeof(services));
	strPtr = services;
	for ( index=0 ; index<cFGWMSG_MAXUNITS ; index++, ut++ ) {
		if ( !mFgwMsgUnit_isUse(ut) ) {
			continue;
		}

		strPtr += sprintf(strPtr, "%s,", ut->name);
		++countServices;
	}

	/*--------------------------------------------------
	 * remove last delimiter(,)
	 *--------------------------------------------------*/
	length = strlen(services);
	if ( countServices > 0 ) {
		--length;
	}

	if ( length > (int)servicesStrSize ) {
		memcpy(servicesStr, &services[0], servicesStrSize);
	} else {
		memcpy(servicesStr, &services[0], length);
	}

	return countServices;
}


/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT DWORD FgwScm_startService(
	BYTE* name	/* in/out: each service devide by ", " */
	)
{
	char 	imagePath[256];
	char 	commandLine[256];
	char 	unitNames[128];
	char*	argv[100];
	char*	unitName;
	char*	unitNameStr;
	int 	unitNameLength;
	int 	startServiceCount = 0;
	int 	errorCode;

	strcpy(unitNames, (char*)name);
	unitNameStr = &unitNames[0];
	unitNameLength = strlen(unitNameStr);
	unitName = strtok(unitNameStr, ", \n\0");
	while ( unitName != NULL ) {
		/*--------------------------------------------------
		 * get image path from profile
		 *--------------------------------------------------*/
		if ( !GetPrivateProfileString(
				unitName,
				cPROFILE_IMAGEPATH_ENTRY,
				"",
				imagePath,
				sizeof(imagePath),
				cFGWMSGPROFILE_FILENAME
				) ) {
			return 0;
		}

		/*--------------------------------------------------
		 * get command line from profile
		 *--------------------------------------------------*/
		if ( !GetPrivateProfileString(
				unitName,
				cPROFILE_COMMANDLINE_ENTRY,
				"",
				commandLine,
				sizeof(commandLine),
				cFGWMSGPROFILE_FILENAME
				) ) {
			return 0;
		}

		/*--------------------------------------------------
		 * make argv[] for service
		 *--------------------------------------------------*/
		memset(argv, 0, sizeof(argv));
		if ( strlen(commandLine) > 0 ) {
			int index;
			char *token;
			token = strtok(commandLine, " ");
			for ( index=0 ; token != NULL ; index++ ) {
				argv[index] = token;
				token = strtok(NULL, " ");
			}
		}

		if ( argv[0] == NULL ) {
			argv[0] = imagePath;
		}

		/*--------------------------------------------------
		 * excecute service
		 *--------------------------------------------------*/
	    errorCode = execv( imagePath, argv );
	    if ( errorCode < 0 ) {
			printf("execv failed(%d, %s)\n", errorCode, strerror(errorCode));
			mFgwError_pushOsError();
		} else {
			++startServiceCount;
		}

		/*--------------------------------------------------
		 * next unit name
		 *--------------------------------------------------*/
		unitNameStr += strlen(unitName) + 1;
		if ( (unitNameStr - &unitNames[0]) > unitNameLength) {
			break;
		}

		unitName = strtok(unitNameStr, ", \n\0");
	}

	return startServiceCount;
}


/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT DWORD FgwScm_stopService(
	BYTE* name	/* in/out: each service devide by ", " */
	)
{
	tFgwMsgSegment 	copySegment;
	volatile pUnitTableRec	ut;
	char*			unitName;
	char*			unitNameStr;
	char 			unitNames[128];
	int 			unitNameLength;
	int 			index;
	int 			countStopService = 0;

	if ( ! FgwScm_copySegment( &copySegment ) ) {
		return	0;
	}

	strcpy(unitNames, (char*)name);
	unitNameStr = &unitNames[0];
	unitNameLength = strlen(unitNameStr);
	unitName = strtok(unitNameStr, ", \n\0");
	while ( unitName != NULL ) {
		ut = copySegment.unitTable;
		for ( index=0 ; index<cFGWMSG_MAXUNITS ; index++,ut++ ) {
			if ( !strcmp(unitName, ut->name) ) {
				/* send signal */
				if ( ut->receiverProcess > 0 ) {
					kill(ut->receiverProcess, TERM_SIGNO);
					++countStopService;
				}
			}
		}

		/*--------------------------------------------------
		 * next unit name
		 *--------------------------------------------------*/
		unitNameStr += strlen(unitName) + 1;
		if ( (unitNameStr - &unitNames[0]) > unitNameLength) {
			break;
		}
		unitName = strtok(unitNameStr, ", \n\0");
	}

	return countStopService;
}


/*--------------------------------------------------
 *
 *--------------------------------------------------*/
DWORD FgwScm_restartService(
	BYTE* name,	/* in/out: each service devide by ", " */
	int waitTime /* ms */
	)
{
	int stopService = 0;
	int startService = 0;


	/*--------------------------------------------------
	 * stop service
	 *--------------------------------------------------*/
	stopService = FgwScm_stopService(name);

	/*--------------------------------------------------
	 * wait
	 *--------------------------------------------------*/
	if ( waitTime > 0 ) {
		usleep( waitTime * 1000 );
	}

	/*--------------------------------------------------
	 * start service
	 *--------------------------------------------------*/
	startService = FgwScm_startService(name);

	return (startService > stopService) ? stopService : startService;
}


/*----------------------------------------------------------
 * start services
 * read [Services]entry from FgwAPT.ini,
 * and if StartType=auto, start services.
 *
 * FgwAPT.ini
 *   [Services] CPU_UNIT,ETN,....
 *    .....
 *   [CPU_UNIT]
 *   StartType=auto
 *
 *----------------------------------------------------------*/
EXPORT int FgwScm_startServiceFromProfile(
	void
	)
{
	char serviceStr[1024];
	char tmpStr[256];
	char* token, *unitNameStr;
	int unitNameLength;
	int numServices = 0;

	if ( !GetPrivateProfileString(
			cPROFILE_SERVICES_SECTION,
			cPROFILE_SERVICES_ENTRY,
			"",
			serviceStr,
			sizeof(serviceStr),
			cFGWMSGPROFILE_FILENAME 
			) ) {
		return 0;
	}

	unitNameStr = &serviceStr[0];
	unitNameLength = strlen(unitNameStr);
	token = strtok(unitNameStr, ", \n\0");
	while ( token != NULL ) {

		/*----------------------------------------------------------
		 * start type
		 *----------------------------------------------------------*/
		GetPrivateProfileString(
			token,
			cPROFILE_STARTTYPE_ENTRY,
			"",
			tmpStr,
			sizeof(tmpStr),
			cFGWMSGPROFILE_FILENAME 
			);
		if ( !strcmp( tmpStr, cPROFILE_STARTTYPE_VALUE)	) {
			if ( FgwScm_startService((BYTE*)token) > 0 ) {
				++numServices;
			}
		}

		/*--------------------------------------------------
		 * next unit name
		 *--------------------------------------------------*/
		unitNameStr += strlen(token) + 1;
		if ( (unitNameStr - &serviceStr[0]) > unitNameLength) {
			break;
		}
		token = strtok(unitNameStr, ", \n\0");
	}

	return numServices;
}


/*----------------------------------------------------------
 * stop services
 * read [Services]entry from FgwAPT.ini,
 * and start services.
 *
 * FgwAPT.ini
 *   [Services] CPU_UNIT,ETN,....
 *
 *----------------------------------------------------------*/
EXPORT int FgwScm_stopServiceFromProfile(
	void
	)
{
	char	serviceStr[1024];
	char*	token;
	char*	unitNameStr;
	int		unitNameLength;
	int		numServices = 0;

	if ( !GetPrivateProfileString(
			cPROFILE_SERVICES_SECTION,
			cPROFILE_SERVICES_ENTRY,
			"",
			serviceStr,
			sizeof(serviceStr),
			cFGWMSGPROFILE_FILENAME 
			) ) {
		return 0;
	}

	unitNameStr = &serviceStr[0];
	unitNameLength = strlen(unitNameStr);
	token = strtok(unitNameStr, ", \n\0");
	while ( token != NULL ) {

		if ( FgwScm_stopService((BYTE*)token) > 0 ) {
			++numServices;
		}

		/*--------------------------------------------------
		 * next unit name
		 *--------------------------------------------------*/
		unitNameStr += strlen(token) + 1;
		if ( (unitNameStr - &serviceStr[0]) > unitNameLength) {
			break;
		}
		token = strtok(unitNameStr, ", \n\0");
	}

	return numServices;
}
