/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C	[options] &

Where [options] can be:
          -g         Make queue a global network wide queue.
          -d         print debug messages
#endif

//==================================================
// INCLUDE
//==================================================
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <Fgw/EvtMem.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/FgwError.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwVersion.h>
#include "LibMgrPrivate.h"
#include "FgwProfile.h"

#if defined(cFgwPlatform_QNX)
#include <sys/psinfo.h>
#include <sys/kernel.h>
#include <sys/name.h>
#include <sys/sys_msg.h>
#endif // defined(cFgwPlatform_QNX)

#if defined(cFgwPlatform_Linux)
#include <errno.h>
#include <dlfcn.h>				//dlopen/dlsym
#include <Fgw/FgwLibClient.h>
#endif	//defined(cFgwPlatform_Linux)


//==================================================
// GLOBAL VARIABLE
//==================================================
BOOL bGlobalService;
BOOL bDebug;
char** gEnvv;
tShmem gShmem;		//shmemMng structs

//tShmemMng gShmemMng[cFgwLIBMGR_MAXSHMEM];
HANDLE gLog;
HANDLE gEvent = NULL;		//	Request Event handle.
int	gExitFlag=0;
pFgwTimerObj	gTimerObj;

//==================================================
// Prototypes for PumpHandler/Initialize/Termination
//==================================================
#if defined(cFgwPlatform_QNX)
extern void Shmem_OnInit();
extern void Shmem_OnQuit();
void Shmem_new( pid_t client, tFgwLibMgrMsg_Shmem_new* message );
void Shmem_delete(
	pid_t client,
	tFgwLibMgrMsg_Shmem_delete* message
	);
void Shmem_OnProcDeath(pid_t deathProc);
extern void FgwMsg_OnInit();
extern void FgwMsg_OnQuit();
extern void FgwMsg_OnProcDeath(pid_t proc);
extern void FgwEmEvent_OnInit();
extern void FgwEmEvent_OnQuit();
extern void FgwEmEvent_OnProcDeath(pid_t proc);

//void EmEvent_new(
//	pid_t client,
//	tFgwLibMgrMsg_EmEvent_new* message
//	);
//void EmEvent_delete(
//	pid_t client,
//	tFgwLibMgrMsg_EmEvent_delete* message
//	);
void EmEvent_sendSimple(
	pid_t client,
	tFgwLibMgrMsg_EmEvent_send* message
	);
extern void Scm_OnInit();
extern void Scm_OnQuit();
extern void Scm_OnProcDeath(pid_t proc);
extern void Shmem_OnQuit();
extern void CS1Status_OnInit();
void LibScm_enumServices(
	pid_t client,
	pFgwLibMgrMsg_Scm_enum message
	);
void LibScm_startService(
	pid_t client,
	pFgwLibMgrMsg_Scm_start message
	);
void LibScm_stopService(
	pid_t client,
	pFgwLibMgrMsg_Scm_stop message
	);
void LibBeep_beep(
	pid_t client,
	pFgwLibMgrMsg_Beep beepParams
	);
void LibIO_portIn(
	pid_t client,
	pFgwLibMgrMsg_PortIn params
	);
void LibIO_portOut(
	pid_t client,
	pFgwLibMgrMsg_PortOut params
	);
#endif
//==================================================
//==================================================
typedef struct
{
	tFgwLibMgrMessageType messageType;
	tFgwLibMgrOnCommand proc;
} tMsgPump, *pMsgPump;

tMsgPump gMsgPumpTable[] =
{
#if defined(cFgwPlatform_QNX)
	{ eFgwLibMgrCmd_Shmem_new , (tFgwLibMgrOnCommand)Shmem_new },
	{ eFgwLibMgrCmd_Shmem_delete , (tFgwLibMgrOnCommand)Shmem_delete },
//	{ eFgwLibMgrCmd_EmEvent_new, (tFgwLibMgrOnCommand)EmEvent_new },
//	{ eFgwLibMgrCmd_EmEvent_delete , (tFgwLibMgrOnCommand)EmEvent_delete },
	{ eFgwLibMgrCmd_EmEvent_sendSimple , (tFgwLibMgrOnCommand)EmEvent_sendSimple },
	{ eFgwLibMgrCmd_Scm_enum ,	(tFgwLibMgrOnCommand)LibScm_enumServices },
	{ eFgwLibMgrCmd_Scm_start ,	(tFgwLibMgrOnCommand)LibScm_startService },
	{ eFgwLibMgrCmd_Scm_stop ,	(tFgwLibMgrOnCommand)LibScm_stopService },
	{ eFgwLibMgrCmd_Beep , (tFgwLibMgrOnCommand)LibBeep_beep},
	{ eFgwLibMgrCmd_PortIn , (tFgwLibMgrOnCommand)LibIO_portIn},
	{ eFgwLibMgrCmd_PortOut , (tFgwLibMgrOnCommand)LibIO_portOut},
#endif
	{ 0, NULL }		//append a new proc before this line
};

tFgwLibMgrOnInit gOnInitHandlers[] =
{
#if defined(cFgwPlatform_QNX)
	(tFgwLibMgrOnInit)Shmem_OnInit,
	(tFgwLibMgrOnInit)FgwMsg_OnInit,
	(tFgwLibMgrOnInit)FgwEmEvent_OnInit,
	Scm_OnInit,
#endif
	NULL		//append a new proc before this line
};

tFgwLibMgrOnQuit gOnQuitHandlers[] =
{
#if defined(cFgwPlatform_QNX)
	Scm_OnQuit,
	FgwMsg_OnQuit,
	FgwEmEvent_OnQuit,
#endif
	NULL		//append a new proc before this line
};
tFgwLibMgrOnProcDeath gOnProcDeathHandlers[] =
{
#if defined(cFgwPlatform_QNX)
	FgwMsg_OnProcDeath,
	FgwEmEvent_OnProcDeath,
	Shmem_OnProcDeath,
	Scm_OnProcDeath,
#endif
	NULL		//append a new proc before this line
};

tFgwLibMgrPlugInHandle gPlugInFunctions[cFGWLIBMGR_PLUGIN_MAXSIZE];

//==================================================
//==================================================
static void  FgwLibMgr_OnSignal(
	int signo
	)
{
	int	index;
#ifdef DEBUG
	printf("LibMgr: OnSignal %d\n", signo);
#endif //DEBUG
	//------------------------------------------
	//Check ararm[PortCheck interval]
	//------------------------------------------
	switch( signo )
	{
	//case SIGALRM:
		//FgwTimer_setAlarm( gTimerObj, 100 );
		//break;
	case SIGINT:
	case SIGTERM:
	case SIGPWR:
		gExitFlag++;
		break;
	}

	//------------------------------------------
	//Check Signal service
	//------------------------------------------
	for(index = 0; index < cFGWLIBMGR_PLUGIN_MAXSIZE; index++ )
	{
		//------------------------------------------
		// do the all SIGNAL functions.
		//------------------------------------------
		if ( gPlugInFunctions[index].handle == NULL )
		{
			continue;
		}
		if ( gPlugInFunctions[index].pFunc == NULL )
		{
			continue;
		}
		if ( gPlugInFunctions[index].pFunc->sigNo != signo )
		{
			continue;
		}
		if ( gPlugInFunctions[index].pFunc->OnSignal == NULL )
		{
			continue;
		}
		(*gPlugInFunctions[index].pFunc->OnSignal)();
	}
	
	//------------------------------------------
	switch( signo )
	{
	case SIGALRM:
		FgwTimer_setAlarm( gTimerObj, 100 );
		break;
	}
	return;
}
//==================================================
//==================================================
static	void FgwLibMgr_unloadPlugIn(
pFgwLibMgrPlugInHandle	pPlugIn
)
{
	//-----unload shared library-----
	if ( pPlugIn->handle != NULL )
	{
		dlclose(pPlugIn->handle );
		pPlugIn->handle = NULL;
		pPlugIn->pFunc = NULL;
	}
}

//==================================================
//==================================================
static	void	FgwLibMgr_loadPlugIn(void)
{
	int		i;
	char	plugIns[MAX_PATH];
	char	*pError;
	char	*pLibPath;
	tLibMgrClient_OnEntry	entry;

	//----- Initialize buffer
	memset( gPlugInFunctions, 0x0, sizeof( gPlugInFunctions ));

	//----- Load plugin library from profile.
	FgwProfile_getString(
			cFGWPROFILE_LIBMGRSECTION,
			cFGWPROFILE_PLUGIN, 
			"", 
			plugIns,
			sizeof(plugIns),
			cFGWMSGPROFILE_FILENAME
			);

#define	cTokenStr	", \n"

	//----- Load plugin library from profile.
	pLibPath = strtok( plugIns, cTokenStr );
	for(i = 0; pLibPath != NULL && i < cFGWLIBMGR_PLUGIN_MAXSIZE; i++ )
	{
		//----- open library.
		gPlugInFunctions[i].handle = dlopen( pLibPath, RTLD_LAZY);
		if ( gPlugInFunctions[i].handle == NULL )
		{
			mFgwError_pushPoint();
			FgwLog_report(gLog, LOG_WARNING, eLogDlOpen, gLogForms_LibMgr, NULL, 0, pLibPath, dlerror() );
			i--;
			goto lNextLib;
		}

		//-----execute initial proc-----
		entry = dlsym(gPlugInFunctions[i].handle , cFGWLIBMGR_PLUGIN_ENTRYPROC );
		if ( (pError = dlerror()) != NULL )
		{
			mFgwError_pushPoint();
			FgwLog_report(gLog, LOG_WARNING, eLogDlsym, gLogForms_LibMgr, NULL, 0, pLibPath, pError );
			FgwLibMgr_unloadPlugIn(&gPlugInFunctions[i]);
			i--;
			goto lNextLib;
		}
		//----- Call entry function.
		(*entry)((pFgwLibMgrPlugInFunctions)&gPlugInFunctions[i].pFunc );
lNextLib:
		pLibPath = strtok( NULL, cTokenStr );
	}
}

//==================================================
//==================================================
static void FgwLibMgr_initialize()
{
	int index;

	//-----------------------------------------------------
	// open Log
	//-----------------------------------------------------
	gLog = FgwLog_open( NULL, "FGW-MGR");

	printf( "FinsGateway "
#if defined(cFgwPlatform_QNX)
					"QNX"
#elif defined(cFgwPlatform_Linux)
					"Linux" 
#endif
					": %s %s (Build %lu)\n", 
					gFgwRuntimeVersion.versionString,
					gFgwRuntimeVersion.releaseDateString,
					gEmnetBuildNumber
					);
	FgwLog_report(gLog, LOG_INFO, eLogStart, gLogForms_LibMgr, NULL, 0,
					gFgwRuntimeVersion.versionString,
					gFgwRuntimeVersion.releaseDateString,
					gEmnetBuildNumber,
					gFgwRuntimeVersion.targetString,
					gFgwRuntimeVersion.commentString
					);

	//-----------------------------------------------------
	// Register a name so processes can send us messages.
	//-----------------------------------------------------
#if defined(cFgwPlatform_QNX)
	{
		char qname[25];

		if ( bGlobalService ) 
		   sprintf(qname,"/%s", cFGWLIBMGR_NAME);
		else
		   sprintf(qname,"%s",cFGWLIBMGR_NAME);

		if((qnx_name_attach(0, qname)) == -1) 
		{
			FgwLog_report(gLog, LOG_ERR, eLogAttachName, gLogForms_LibMgr, NULL, 0,qname,strerror(errno));
			exit(-1);
		}
	}
#endif

#if defined(cFgwPlatform_Linux)
	gEvent = Em_openEvent( cFGWLIBMGR_NAME );
	if( gEvent == NULL )
	{
		mFgwError_pushPoint();
		FgwLog_report(gLog, LOG_ERR, eLogOpenEvent, gLogForms_LibMgr, NULL,0 );
		exit(-1);
	}
#endif

#if defined(cFgwPlatform_QNX)
	//------------------------------------------
	// set Priority and Schedule Type
	//------------------------------------------
	FgwProfile_setPriority( cFGWPROFILE_FILENAME, cFGWLIBMGRPROFILE_ENTRYNAME);
	FgwProfile_setScheduleType( cFGWPROFILE_FILENAME, cFGWLIBMGRPROFILE_ENTRYNAME);

	//----- set System Tick Size from Profile -----
	FgwProfile_setTickSize(cFGWPROFILE_FILENAME);
#endif

#if defined(cFgwPlatform_QNX)
	{
		int pflags = _PPF_INFORM | _PPF_PRIORITY_REC;
		//_PPF_INFORM freeze this process on spawn
		//pflags = _PPF_PRIORITY_REC;
		if(qnx_pflags(~0L, pflags, 0, 0)) 
		{
			FgwLog_report(gLog, LOG_ERR, eLogSetPflag, gLogForms_LibMgr, NULL, 0, strerror(errno));
			exit(-1);
		}
	}
#endif

	//------------------------------------------
	// umask this process
	//------------------------------------------
	umask(0);

#if defined(cFgwPlatform_QNX)
	//------------------------------------------
	//execute initialize procs
	//------------------------------------------
	for(index = 0;;index++)
	{
		//------------------------------------------
		// do the all init functions on gOnInitHandlers
		//------------------------------------------
		if ( gOnInitHandlers[index] == NULL )
			break;
		(*gOnInitHandlers[index])();
	}
#endif

#if defined(cFgwPlatform_Linux)
	//------------------------------------------
	// Load execute addon procs.
	//------------------------------------------
	FgwLibMgr_loadPlugIn();

	//------------------------------------------
	//execute initialize procs
	//------------------------------------------
	for(index = 0; index < cFGWLIBMGR_PLUGIN_MAXSIZE; index++ )
	{
		BOOL	result;
		//------------------------------------------
		// do the all init functions.
		//------------------------------------------
		if ( gPlugInFunctions[index].handle == NULL )
		{
			continue;
		}
		if ( gPlugInFunctions[index].pFunc == NULL )
		{
			continue;
		}
		if ( gPlugInFunctions[index].pFunc->OnInit == NULL )
		{
			continue;
		}
		result = (*gPlugInFunctions[index].pFunc->OnInit)();
		if( result != TRUE )
		{
			mFgwError_pushPoint();
			FgwLibMgr_unloadPlugIn(&gPlugInFunctions[index]);
			FgwLog_report(gLog, LOG_WARNING, eLogDlInit, gLogForms_LibMgr, NULL, 0, gPlugInFunctions[index].pFunc->name );
		}
	}

	//------------------------------------------
	// Create timer.
	//------------------------------------------
	gTimerObj = FgwTimer_new();
	if( gTimerObj == NULL )
	{
		printf("Tiemr create failed.\n");
	}

	{
		int result;

		result = FgwTimer_setSignalHandler(gTimerObj, FgwLibMgr_OnSignal );
		if( result != TRUE )
		{
			printf("Signal set failed.\n");
		}
		result = FgwTimer_setAlarm(gTimerObj, 100 );
		if( result != TRUE )
		{
			printf("Alarm set failed.\n");
		}
	}
#endif //defined(cFgwPlatform_Linux)
}
//==================================================
//==================================================
static void FgwLibMgr_terminate()
{
	int index;

	//------------------------------------------
	// Delete timer.
	//------------------------------------------
#if defined(cFgwPlatform_Linux)
	FgwTimer_delete( gTimerObj );
#endif

	//------------------------------------------
	//execute terminate procs
	//------------------------------------------
#if defined(cFgwPlatform_QNX)
	for(index = 0;;index++)
	{
		//------------------------------------------
		//do the all terminate functions on gOnQuitHandlers
		//------------------------------------------
		if ( gOnQuitHandlers[index] == NULL )
			break;
		(*gOnQuitHandlers[index])();
	
#endif //defined(cFgwPlatform_QNX)

	//-----------------------------------------------------
	// close event port
	//-----------------------------------------------------
#if defined(cFgwPlatform_Linux)
	if( gEvent != NULL )
	{
		Em_closeEvent( gEvent );
	}
#endif

	//-----------------------------------------------------
	// remove all shmems
	//-----------------------------------------------------
#if defined(cFgwPlatform_QNX)
	Shmem_OnQuit();
#endif

#if defined(cFgwPlatform_Linux)
	//------------------------------------------
	//execute QUIT procs
	//------------------------------------------
	for(index = 0; index < cFGWLIBMGR_PLUGIN_MAXSIZE; index++ )
	{
		//------------------------------------------
		// do the all QUIT functions.
		//------------------------------------------
		if ( gPlugInFunctions[index].handle == NULL )
		{
			continue;
		}
		if ( gPlugInFunctions[index].pFunc == NULL )
		{
			continue;
		}
		if ( gPlugInFunctions[index].pFunc->OnQuit == NULL )
		{
			continue;
		}
		(*gPlugInFunctions[index].pFunc->OnQuit )();
		FgwLibMgr_unloadPlugIn( &gPlugInFunctions[index] );
	}

#endif

	//-----------------------------------------------------
	// close Log
	//-----------------------------------------------------
	FgwLog_report(gLog, LOG_INFO, eLogTerminate, gLogForms_LibMgr, NULL, 0);
	FgwLog_close(gLog);
}
//==================================================
//==================================================
#if defined(cFgwPlatform_QNX)
static void FgwLibMgr_procDeath(pid_t deathClient)
{
	int index;

	//------------------------------------------
	//execute terminate procs
	//------------------------------------------
	for(index = 0;;index++)
	{
		if ( gOnProcDeathHandlers[index] == NULL )
			break;
		(*gOnProcDeathHandlers[index])(deathClient);
	}
}
#endif
//==================================================
//==================================================
void FgwLibMgrRespError_Reply(
	pid_t client,
	short errorCode,
	LPSTR errorMsgStr
	)
{ 
#if defined(cFgwPlatform_QNX)
	tFgwLibMgrRespError resp;
	resp.errorCode = errorCode;
	sprintf( resp.errorMsgStr, errorMsgStr);
	Reply( client, &resp, sizeof(resp));
#endif
}
//==================================================
// main
//==================================================
int	main(
	int argc,
	char **argv,
	char** envv
	)
{
    unsigned opt;
	pid_t client;	     /* Process id of last QNX msg */
#if defined(cFgwPlatform_QNX)
	tFgwLibMgrMsg msg;		/* The message buffer */
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
	tEmEventXfrData		msg;
#endif

#if defined(cFgwPlatform_QNX)
    struct _tagDeathMsg{
        struct _sysmsg_hdr      hdr;
    } *deathmsg = (struct _tagDeathMsg*)&msg;
#endif

    int index;

	bGlobalService = FALSE;
	bDebug = FALSE;
	gEnvv = envv;

	//------------------------------------------
	//Analyze the command line options
	//------------------------------------------
	while((opt=getopt(argc,argv,"gd"))!=-1) 
	{
		switch(opt) 
		{
		case 'g': /* global flag */
			bGlobalService = TRUE;
			break;
		case 'd': /* debug flag */
			bDebug = TRUE;
			break;
		default:  /* invalid option */
			exit(EXIT_FAILURE);	
			break;
		}
	}

	setbuf(stdout, NULL);

	//------------------------------------------
	//do Initialize procs
	//------------------------------------------
	signal(SIGINT,	FgwLibMgr_OnSignal);
	signal(SIGTERM,	FgwLibMgr_OnSignal);
	signal(SIGPWR,	FgwLibMgr_OnSignal);
	signal(SIGCHLD,	FgwLibMgr_OnSignal);
	FgwLibMgr_initialize();

#if 0
	signal(SIGALRM,	FgwLibMgr_OnSignal);
	signal(SIGINT,	FgwLibMgr_OnSignal);
	signal(SIGTERM,	FgwLibMgr_OnSignal);
	signal(SIGPWR,	FgwLibMgr_OnSignal);
#endif

	//------------------------------------------
	// Now we block waiting for a message.
	//------------------------------------------
#if defined(cFgwPlatform_QNX)
	for(; ;) 
#else
	for(;gExitFlag == 0 ;) 
#endif
	{

#if defined(cFgwPlatform_QNX)
getmessage:
#endif
		//------------------------------------------
		// Receive a command from client
		//------------------------------------------
#if defined(cFgwPlatform_QNX)
		client = Receive(0, &msg, sizeof(msg));
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
		client = Em_receiveEventEx( gEvent, &msg );
#endif
		if ( client == FALSE )
		{
#if defined(cFgwPlatform_QNX)
			if ( errno == EINTR )
				break;
#endif
			continue;
		}

		if ( mDebugRunning() )
		{
#if defined(cFgwPlatform_QNX)
			printf("Got message from %d. msg.msgtype=%d\n",
					client, msg.messageType);
			printf("deathmsg-hdr-msgtype=%d, deathmsg-hdr-subtype=%d\n",
					deathmsg->hdr.type, deathmsg->hdr.subtype);
#elif defined(cFgwPlatform_Linux)
			if( msg.eventType == eEmEventType_Memory )
			{
				printf(
					"Got EM message. EventID:%2d  Data:%04X\n",
					msg.eventId,
					msg.u.memory.memoryValue
				);
			}
			else
			{
				printf(
					"Got message. EventID:%2d  MsgSize:%d Msg:%s\n",
					msg.eventId,
					msg.u.ipc.dataSize,
					msg.u.ipc.data+sizeof(int)
				);
			}
#endif
		}

#if defined(cFgwPlatform_QNX)
		//------------------------------------------
		// look for death messages first
		//------------------------------------------
		if ( deathmsg->hdr.type    == _SYSMSG
		&& deathmsg->hdr.subtype == _SYSMSG_SUBTYPE_DEATH )
		{
			Reply(client, 0, 0);
			//------------------------------------------
			// execute OnProcDeath functions
			//------------------------------------------
			FgwLibMgr_procDeath(client);
			goto getmessage;
		}
#endif

#if defined(cFgwPlatform_QNX)
		//------------------------------------------
		// MessagePump
		//------------------------------------------
		for ( index = 0;; index++ )
		{
			//------------------------------------------
			//IF didn't found a procedure, replay error message
			//------------------------------------------
			if (gMsgPumpTable[index].proc == NULL )
			{
				FgwLibMgrRespError_Reply(
						client, 
						eFgwLibMgrResp_COMMAND_NOT_SUPPORT,
						"Unsupport command");
				break;
			}

			//------------------------------------------
			// IF found a procedure, execute it
			//------------------------------------------
			if (gMsgPumpTable[index].messageType == msg.messageType)
			{
				(*gMsgPumpTable[index].proc)(client, msg.u.ipc.data);
				break;
			}
		} //for (punpmessage)
#endif
#if defined(cFgwPlatform_Linux)
		//------------------------------------------
		// Check event code.
		//------------------------------------------
		{
			pFgwLibMgrPlugInHandle hPlugIn;
			for( index = 0; index < cFGWLIBMGR_PLUGIN_MAXSIZE; index++ )
			{
				hPlugIn =  &gPlugInFunctions[index];

				//----- Check plugIn.
//				if( hPlugIn->handle == NULL || hPlugIn->pFunc == NULL )	continue;
				if( hPlugIn->pFunc == NULL )	continue;

				if( hPlugIn->pFunc->commandNo == msg.eventId )
				{
					(*hPlugIn->pFunc->OnService)(client, &msg );
					break;
				}
			}
			if( hPlugIn->pFunc == NULL || index == cFGWLIBMGR_PLUGIN_MAXSIZE )
			{
				FgwLog_report(gLog, LOG_WARNING, eLogIllegalService, gLogForms_LibMgr, NULL, 0,
								msg.eventId
								);
			}
		}
#endif
	} // for(;;)

	//------------------------------------------
	//do Termination procs
	//------------------------------------------
	FgwLibMgr_terminate();
	return	0;
}
