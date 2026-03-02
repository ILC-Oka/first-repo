/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */

#include <signal.h>
#include <sys/types.h>	//for wait pid
#include <sys/wait.h>	//for wait pid

#if defined(__QNX__)
#include <sys/mman.h>	//for PROT_READ
#include <conio.h>		//for outp()
#include <process.h>
#include <sys/kernel.h>
#endif

#if defined(__linux__)
#include <spawn.h>		//for posix_spawn
#include <unistd.h>		//for environ
#endif

#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/FgwLibMgr.h>
#include <Fgw/FgwLibClient.h>
#include "LibMgrPrivate.h"
#include "FgwProfile.h"

//#pragma pack(1)
typedef struct _tagScmMng
{
	pid_t pid;
	BYTE displayName[cSCM_SERVICENAMEMAX];
	BYTE startType;
	BYTE terminateType;
	BYTE terminateData[cSCM_TERMINATEDATAMAX];
	DWORD startWaitTime;	// millisec
	DWORD terminateWaitTime;	// millisec
} tScmManageRec, *pScmManageRec;

tScmManageRec gScmManage[cSCM_MAXSERVICES];

#define mScmManage_offUse(rec) ((rec)->pid = -1)
#define mScmManage_isUse(rec) ((rec)->pid != -1)
#if defined(cFgwPlatform_QNX)
#define mScmManage_isAbsent(rec)	((rec)->displayName[0] == NULL)
#else
#define mScmManage_isAbsent(rec)	((rec)->displayName[0] == 0 )
#endif

//#pragma pack()
//----------------------------------------------------------
// PROTOTYPE
//----------------------------------------------------------
pScmManageRec Scm_findByName(
	LPSTR displayName
	);
BOOL Scm_startService(
	pScmManageRec rec
	);
BOOL Scm_terminateService(
	pScmManageRec rec
	);

//----------------------------------------------------------
//
//----------------------------------------------------------
void LibScm_enumServices(
	pid_t client,
	pFgwLibMgrMsg_Scm_enum message
	)
{
	int index;
	int countServices = 0;
	char* strPtr;
	BOOL bAtFirst = TRUE;
#if defined(cFgwPlatform_QNX)
	tFgwLibMgrMsg response;
	pFgwLibMgrResp_Scm_enum enumStruct = (pFgwLibMgrResp_Scm_enum)&response.data;

	memset( &response, 0, sizeof(response));
	strPtr = enumStruct->servicesStr;
#endif

	for ( index = 0; index < cSCM_MAXSERVICES; index++)
	{
		//if ( !mScmManage_isAbsent(&gScmManage[index]))
		if ( mScmManage_isUse(&gScmManage[index]))
		{
			if ( bAtFirst )
			{
				strPtr += sprintf(strPtr, "%s", gScmManage[index].displayName);
				bAtFirst = FALSE;
				countServices++;
				continue;
			}
			strPtr += sprintf(strPtr, ",%s", gScmManage[index].displayName);
			countServices++;
		}
	}

#if defined(cFgwPlatform_QNX)
	enumStruct->numServices = countServices;

	response.messageType = eFgwLibMgrResp_OK;
	Reply(client, &response, sizeof(response));
#endif
}

//----------------------------------------------------------
//
//----------------------------------------------------------
void LibScm_startService(
	pid_t client,
	pFgwLibMgrMsg_Scm_start message
	)
{
	pScmManageRec rec;
#if defined(cFgwPlatform_QNX)
	tFgwLibMgrMsg response;
#endif

	rec =  Scm_findByName( (LPSTR) message->name);
	if ( rec != NULL )
	{
#if defined(cFgwPlatform_QNX)
		response.messageType = eFgwLibMgrResp_OK;
#endif

		if ( rec->pid == -1 )
		{
			if ( ! Scm_startService(rec))
			{
#if defined(cFgwPlatform_QNX)
				response.messageType = eFgwLibMgrResp_SERVICE_START_HANG;
#endif
			}
		}
	}
	else
	{
#if defined(cFgwPlatform_QNX)
		response.messageType = eFgwLibMgrResp_SERVICE_NOT_FOUND;
#endif
	}

#if defined(cFgwPlatform_QNX)
	Reply(client, &response, sizeof(response));
#endif
}

//----------------------------------------------------------
//
//----------------------------------------------------------
void LibScm_stopService(
	pid_t client,
	pFgwLibMgrMsg_Scm_stop message
	)
{
	pScmManageRec rec;
#if defined(cFgwPlatform_QNX)
	tFgwLibMgrMsg response;
#endif

	rec =  Scm_findByName( (LPSTR) message->name);
	if ( rec != NULL )
	{
		if ( rec->pid != -1 )
			Scm_terminateService(rec);

#if defined(cFgwPlatform_QNX)
		response.messageType = eFgwLibMgrResp_OK;
#endif
	}
	else
	{
#if defined(cFgwPlatform_QNX)
		response.messageType = eFgwLibMgrResp_SERVICE_NOT_FOUND;
#endif
	}

#if defined(cFgwPlatform_QNX)
	Reply(client, &response, sizeof(response));
#endif
}

//----------------------------------------------------------
//
//----------------------------------------------------------
BOOL Scm_startService(
	pScmManageRec rec
	)
{
	char pgmName[MAX_PATH];
	char imagePath[MAX_PATH];
	char commandLine[MAX_PATH+1];
	char initialPath[MAX_PATH+1];
	char currentPath[MAX_PATH+1];
	char* argv[100];

	memset(argv, 0, sizeof(argv));

	if ( getcwd( currentPath, sizeof(currentPath)) == NULL )
	{
		currentPath[0] = '\0';
	}

	//----------------------------------------------------------
	// get the image path from Profile
	//----------------------------------------------------------
	GetPrivateProfileString(
		(char*) rec->displayName,
		"ImagePath",
		"",
		imagePath,
		sizeof(imagePath),
		cFGWMSGPROFILE_FILENAME 
		);
	if ( strlen(imagePath) <= 0 )
	{
//		FgwLog_report(
//					sLog, 
//					LOG_WARNING, 
//					eLogImagePath, 
//					gLogForms_LibMgr, 
//					NULL, 
//					0, 
//					rec->displayName
//					);
		return FALSE;
	}


	//----------------------------------------------------------
	// get the initial path from Profile
	//----------------------------------------------------------
	GetPrivateProfileString(
		(char*) rec->displayName,
		"InitialPath",
		".",
		initialPath,
		sizeof(initialPath),
		cFGWMSGPROFILE_FILENAME 
		);

	//----------------------------------------------------------
	// get the command line from Profile
	//----------------------------------------------------------
	GetPrivateProfileString(
		(char*) rec->displayName,
		"CommandLine",
		"",
		commandLine,
		sizeof(commandLine),
		cFGWMSGPROFILE_FILENAME 
		);

	//----------------------------------------------------------
	// make argv[] for service
	//----------------------------------------------------------
	if ( strlen(commandLine) > 0 )
	{
		int index;
		char* token;
		token = strtok(commandLine, " ");
		for( index = 0; token != NULL ; index++ )
		{
			argv[index] = token;
			token = strtok(NULL, " ");
		}
	}
	if ( argv[0] == NULL )
	{
		strcpy( pgmName, imagePath );
		argv[0] = pgmName;
	}

	if ( chdir(initialPath) == -1 )
	{
//		FgwLog_report(
//						sLog, 
//						LOG_WARNING, 
//						eLogChdir, 
//						gLogForms_LibMgr, 
//						NULL, 
//						0, 
//						rec->displayName
//						);
	}

	//----------------------------------------------------------
	// Backgroud exec.
	//----------------------------------------------------------
#if defined(cFgwPlatform_QNX)
	rec->pid = spawnvp(P_NOWAITO, imagePath, argv);
	//rec->pid = spawnvp(P_NOWAIT, imagePath, argv);
#else
	(void)posix_spawn(
			&rec->pid,
			imagePath,
			NULL,
			NULL,
			argv,
			__environ 
			);
#endif
	if ( rec->pid == -1 )
	{
//		FgwLog_report(sLog, LOG_WARNING, eLogSpawn, gLogForms_LibMgr, NULL, 0, errno, strerror(errno));
	}
#ifdef DEBUG
	printf(
			"pid:%3d Name:%s ImagePath:%s\n",
			rec->pid,
			rec->displayName,
			imagePath
		);
#endif

	//---------------------------------------------------
	// wait 
	//---------------------------------------------------
#if defined(cFgwPlatform_QNX)
	delay(rec->startWaitTime);
#endif
#if defined(cFgwPlatform_Linux)
	usleep(rec->startWaitTime  * 1000);
#endif

	if ( chdir(currentPath) == -1 )
	{
//		FgwLog_report(sLog, LOG_WARNING, eLogChdir, gLogForms_LibMgr, NULL, 0, rec->displayName);
	}

	return (rec->pid == -1 )? FALSE : TRUE;
}
//----------------------------------------------------------
//
//----------------------------------------------------------
BOOL Scm_terminateService(
	pScmManageRec rec
	)
{
	pid_t pid;

	switch( rec->terminateType )
	{
	case eScmTerminate_Signal:
		{
			int i;
			int signo = atoi( (char*) rec->terminateData);
			pid = rec->pid;
			kill(pid, signo);
#ifdef DEBUG
			printf("LibMgrScm: kill %s:%d, pid %d\n", rec->displayName, signo, pid);
#endif //DEBUG
			//Why? waitpid() could not catch the child death
			//so, busy waiting for rec->pid equal -1
			//rec->pid setted by OnProcDeath
			for ( i = 0; i < 1; i++)
			{
				if ( rec->pid == -1 )
					break;

#if defined(cFgwPlatform_QNX)
				delay(rec->terminateWaitTime);
#endif
#if defined(cFgwPlatform_Linux)
				usleep( rec->terminateWaitTime * 1000 );
#endif
			} 
			mScmManage_offUse(rec);
		}
		break;
	case eScmTerminate_Event:
		break;
	default:
		break;
	}
	return TRUE;
}
//----------------------------------------------------------
//
//----------------------------------------------------------
pScmManageRec Scm_findByName(
	LPSTR displayName
	)
{
	int index;
	for ( index = 0; index < cSCM_MAXSERVICES; index++)
	{
		if ( mScmManage_isAbsent(&gScmManage[index]))
			continue;
		if ( !strcmp( (char*) gScmManage[index].displayName, displayName ))
			return &gScmManage[index];
	}
	return NULL;
}
//----------------------------------------------------------
//
//----------------------------------------------------------
BOOL Scm_loadOneServiceFromProfile(
	pScmManageRec rec
	)
{
	char tmpStr[500];

	//----------------------------------------------------------
	// start type
	//----------------------------------------------------------
	GetPrivateProfileString(
		(char*) rec->displayName,
		"StartType",
		"",
		tmpStr,
		sizeof(tmpStr),
		cFGWMSGPROFILE_FILENAME 
		);
	if ( !strcmp( tmpStr, "auto"))
		rec->startType = SERVICE_AUTO_START;
	else
		rec->startType = SERVICE_DEMAND_START;

	//----------------------------------------------------------
	// terminate type
	//----------------------------------------------------------
	GetPrivateProfileString(
		(char*) rec->displayName,
		"TerminateType",
		"Signal",
		tmpStr,
		sizeof(tmpStr),
		cFGWMSGPROFILE_FILENAME 
		);
	if ( !strcmp(tmpStr, "Signal") )
		rec->terminateType = eScmTerminate_Signal;
	else if ( !strcmp(tmpStr, "Event"))
		rec->terminateType = eScmTerminate_Event;

	//----------------------------------------------------------
	// terminate data
	//----------------------------------------------------------
	GetPrivateProfileString(
		(char*) rec->displayName,
		"TerminateData",
		"",
		(char*) rec->terminateData,
		sizeof(rec->terminateData),
		cFGWMSGPROFILE_FILENAME 
		);

	//----------------------------------------------------------
	// wait time for starting a service
	//----------------------------------------------------------
	FgwProfile_getLong(
		(char*) rec->displayName,
		"StartWaitTime",
		50,
		(long*)&rec->startWaitTime,
		cFGWMSGPROFILE_FILENAME 
		);

	//----------------------------------------------------------
	// wait time for terminate a service
	//----------------------------------------------------------
	FgwProfile_getLong(
		(char*) rec->displayName,
		"TerminateWaitTime",
		900,
		(long*)&rec->terminateWaitTime,
		cFGWMSGPROFILE_FILENAME 
		);
	return TRUE;
}
//----------------------------------------------------------
//
//----------------------------------------------------------
void	Scm_loadFromProfile(void)
{
	char serviceStr[1024];
	char* token;
	int index;
	int maxServices;

	GetPrivateProfileString(
		cFGWMSGPROFILE_SCMSECTION,
		cFGWMSGPROFILE_SCMENTRY,
		"",
		serviceStr,
		sizeof(serviceStr),
		cFGWMSGPROFILE_FILENAME 
		);

	token = strtok(serviceStr, " ,\n");
	for( index = 0;token != NULL ;index++)
	{
		strcpy( (char*) gScmManage[index].displayName, token);
		token = strtok(NULL, " ,\n");
	}

	maxServices = index;

	for ( index = 0; index < maxServices; index++)
	{
		Scm_loadOneServiceFromProfile(&gScmManage[index]);
	}
}
//----------------------------------------------------------
//
//----------------------------------------------------------
static	BOOL Scm_OnInit(void)		//FgwLibMgr Server Side procedure
{
	int index;

	//--------------------------------------------------
	// initialize the SCM Manage Struct
	//--------------------------------------------------
	memset( gScmManage, 0, sizeof(gScmManage));
	for ( index = 0; index < cSCM_MAXSERVICES; index++)
		mScmManage_offUse(&gScmManage[index]);

	//--------------------------------------------------
	// load Initial services from Profile
	//--------------------------------------------------
	Scm_loadFromProfile();

	//--------------------------------------------------
	// Start the auto run services
	//--------------------------------------------------
	for ( index = 0; index < cSCM_MAXSERVICES; index++)
	{
		if ( gScmManage[index].startType == SERVICE_AUTO_START )
		{
			Scm_startService(&gScmManage[index]);
		}
	}
#if defined(cFgwPlatform_QNX)
	{
		char str[100];
		char* token;
		int port;
		BOOL bitDirection;
		int bitValue;

		GetPrivateProfileString(
			cFGWMSGPROFILE_SCMSECTION,
			"AutoStartIndicatePort",
			"",
			str,
			sizeof(str),
			cFGWMSGPROFILE_FILENAME 
			);
		if ( (str[0] == '\0') || (strlen(str) == 0) )
		{
			return;
		}
		if ( (token = strtok( str, ":") ) == NULL )
			return;

		if (! FgwStringToNumeric( token, &port, 0) )
			return;

		if ( (token = strtok( NULL, ":") ) == NULL )
			return;
		if ( strcmp("byte", token) != 0 )
		{
			printf("Sorry, Option AutoStartIndicatePort supprots byte only\n");
			return;
		}

		if ( (token = strtok( NULL, ":") ) == NULL )
			return;
		if ( strcmp("ON", token )== 0 )
			bitDirection = TRUE;	//ON
		else if ( strcmp("OFF", token) == 0 )
			bitDirection = FALSE;	//OFF
		else
			return;

		if ( (token = strtok( NULL, "") ) == NULL )
			return;
		if (! FgwStringToNumeric( token, &bitValue, 0) )
			return;

		if ( bitDirection == TRUE )
			outp(port, inp(port) | bitValue);
		else if (bitDirection == FALSE )
			outp(port, inp(port) & (~bitValue));
	}
#endif
	return TRUE;
}
//----------------------------------------------------------
//
//----------------------------------------------------------
static BOOL Scm_OnQuit(void)
{
	int index;
	//--------------------------------------------------
	// Terminate all Services
	//--------------------------------------------------
	for ( index = 0; index < cSCM_MAXSERVICES; index++)
	{
		if ( mScmManage_isUse(&gScmManage[index]))
		{
			Scm_terminateService(&gScmManage[index]);
		}
	}
	return TRUE;
}
//----------------------------------------------------------
//
//----------------------------------------------------------
void Scm_OnProcDeath(
	pid_t pid
	)
{
	int index;

	//--------------------------------------------------
	// find the process on ScmManage
	//--------------------------------------------------
	for ( index = 0; index < cSCM_MAXSERVICES; index++)
	{
		if ( gScmManage[index].pid == pid )
		{
			mScmManage_offUse(&gScmManage[index]);
		}
	}
}

//----------------------------------------------------------
//
//----------------------------------------------------------
static BOOL Scm_OnService(
	pid_t client,
	pEmEventXfrData	pMsg
)
{
	pFgwLibMgrMsg_Scm_start	message;
	message = (pFgwLibMgrMsg_Scm_start)pMsg->u.ipc.data;

	if( message->commandNo == eFgwLibMgrCmd_Scm_start )
	{
		LibScm_startService( client, message );
	}

	if( message->commandNo == eFgwLibMgrCmd_Scm_stop )
	{
		LibScm_stopService( client, message );
	}
	return TRUE;
}

//----------------------------------------------------------
//
//----------------------------------------------------------
static BOOL	Scm_OnSignal(void)
{
	int	status;

	//----- Free children resources.
	waitpid( -1, &status, WNOHANG | WUNTRACED );
	return TRUE;
}
//----------------------------------------------------------
//
//----------------------------------------------------------
static	tFgwLibMgrPlugInFunctions	gPlugIn =
{
	"ScmSercices",
	eFgwLibMgrCmd_Scm,
	SIGCHLD,
	Scm_OnInit,
	Scm_OnQuit,
	Scm_OnSignal,
	Scm_OnService
};

//----------------------------------------------------------
//
//----------------------------------------------------------
BOOL PlugIn_Entry(
	pFgwLibMgrPlugInFunctions *pFunc
)
{
	*pFunc = &gPlugIn;
	return TRUE;
}

