/*
 *	(c) Copyright OMRON Corporation 1998, 2000
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwConfig_h_
#define _FGW_FgwConfig_h_

#pragma message(__FILE__)

//#define __LINUX__

//-----------------------------------------------
// Target Platform definition
//-----------------------------------------------
#ifdef _WIN32
#define cFgwPlatform_Windows
#define cFgwPlatform_WNT
#define cFgwPlatform_W98
#ifdef _WIN32_WCE
#define cFgwPlatform_WCE
#endif //ifdef _WIN32_WCE
#include <windows.h>
#endif //ifdef _WIN32

#ifdef __QNX__
#define cFgwPlatform_QNX
#endif //ifdef __QNX__
#ifdef _OS9000
#define cFgwPlatform_OS9
#endif /*ifdef _OS9000 */
#ifdef __linux__
#define cFgwPlatform_Linux
#endif //__linux__

#ifdef cFgwPlatform_Windows
#include <TCHAR.h>
#else
#define	_T(x)	x
#endif //cFgwPlatform_Windows

//--------------------------------------
//#include <Fgw/FgwGenericType.h>
//#include <Fgw/FgwVersion.h>
#include <Fgw/FgwGenericType.h>
#include <Fgw/FgwVersion.h>


//(((((((((((((((((((((((((((((((((((((((((((((((((((((((((
//--------------------------------------
//Limits
//--------------------------------------
#if !defined(MAX_PATH)
#define MAX_PATH _POSIX_PATH_MAX
#endif //!defined(MAX_PATH)

//==================================================
//	Generic Shared Memory
//==================================================
//maximum length of Shared memory name 
//(caution: keep this value for compatibility)
#define cFGWSHAREDMEM_MEMORYNAME_LENGTH	64	//bytes

//--------------------------------------
//Termination procedure support
//
#define cFGWGENERIC_EXITPROCS	32

//==================================================
//	PrivateProfile
//==================================================
#if defined(cFgwPlatform_Linux)
#define	cFGWPROFILE_DEFAULTDIRECTORY "/etc/fgw/"
#define cFGWPROFILE_FILENAME  		_T("FinsGateway.ini")
#endif //defined(cFgwPlatform_Linux)
#define cFGWPROFILE_PRIORITYENTRY	"Priority"
#define cFGWPROFILE_PRIORITYSECTION	"Priority"
#define cFGWPROFILE_SCHEDULESECTION	"Schedule"
#define cFGWPROFILE_LIBMGRSECTION	"FgwLibMgr"
#define cFGWPROFILE_QNXPFLAGSMASK	"QnxPflagMask"
#define cFGWPROFILE_PLUGIN			"PlugIn"
#define cFGWPROFILE_SUBPROFILEENTRY	"SubProfile"
#define cPROFILE_NODEID			"NodeID"
#define cPROFILE_UNITID			"UnitID"
#define cPROFILE_SCHEDULE_FIFO	"FIFO"
#define cPROFILE_SCHEDULE_ROUNDROBIN	"RoundRobin"
#define cPROFILE_SCHEDULE_OTHER	"OTHER"
#define cFGWPROFILE_BUFFSIZE 2048

//==================================================
//	/gwLibMgr
//==================================================
#define cFGWLIBMGR_DATASIZE 1024
#define cFGWLIBMGR_NAME "FgwLibMgr"
#define cFGWLIBMGRPROFILE_ENTRYNAME cFGWLIBMGR_NAME
#define cFGWLIBMGRPROFILE_SECTIONNAME cFGWLIBMGR_NAME
#define cFGWLIBMGRPROFILE_ENTRY_MAXSHMEMCOUNT "ShmemMax"
#define cFgwLIBMGR_MAXSHMEM	100
#define cFgwLibMgr_MinShmem 10
#define cFgwLIBMGR_MAXSHMEMPROC	100
#define cFGWLIBMGR_PLUGIN_ENTRYPROC		"PlugIn_Entry"

#ifdef cFgwPlatform_Linux
//#define cFGWSHMEM_BASEPATH		"/var/fgw/shm"
#define cFGWSHMEM_BASEPATH		"/home/nishi/var/fgw/shm"
//#define cFGWMSG_SOCKLOCALBASEPATH	"/var/fgw/msg"
#define cFGWMSG_SOCKLOCALBASEPATH	"/home/nishi/var/fgw/msg"
//#define cFGWEVENT_SOCKLOCALBASEPATH	"/var/fgw/event"
#define cFGWEVENT_SOCKLOCALBASEPATH	"/home/nishi/var/fgw/event"
#endif //cFgwPlatform_Linux

#if defined(cFgwPlatform_Linux)
#define cFGWLIBMGR_PLUGIN_MAXSIZE	32
#endif //defined(cFgwPlatform_Linux)

//==================================================
//	FgwMsg
//==================================================
#define cFGWMSG_SEGMENTNAME		_T("FgwMsgSegment")
#define cFGWMSG_APPNAMELENGTH	16
#define cFGWMSG_MAXUNITS 		 64		/**/

#define cFGWMSGPROFILE_FILENAME  	cFGWPROFILE_FILENAME
#ifdef cFgwPlatform_Windows
#define cFGWMSGPROFILE_ROUTETABLESECTION _T("FinsGateway\\RouteTable")
#else
#define cFGWMSGPROFILE_ROUTETABLESECTION "RouteTable"
#endif //ifdef cFgwPlatform_Windows
#define cFGWMSGPROFILE_LOCALNETWORKS	_T("LocalNetworks")
#define cFGWMSGPROFILE_RELAYNETWORKS	_T("RelayNetworks")

#define cFGWMSGPROFILE_MAXMSGSIZE	3072
//==================================================
//	EventMemory
//==================================================
#define cEMMEMORYPROFILE_ROOTSECTION	"EventMemory"
#if defined (cFgwPlatform_QNX)||defined(cFgwPlatform_Linux)
#define cEMMEMORYPROFILE_SECTIONPREFIX "EmMemory_"
#else	//cFgwPlatform_QNX
#define cEMMEMORYPROFILE_SECTIONPREFIX _T("FinsGateway\\EventMemory\\")
#endif	//cFgwPlatform_QNX
#define cFGWEM_APPNAMELENGTH cFGWMSG_APPNAMELENGTH
#define cFGWEM_EVENTSEGMENTNAME		_T("FgwEmEventSegment")
#define cFGWEM_MAXEVENTPORT 		 700		/**/
#define cFGWEM_MAXEVENTDATA 		 32		/**/

#define cFGWEMPROFILE_NUMCHANNELS "NumChannels"
#define cFGWEMPROFILE_NUMCONDITIONS "NumConditions"
#define cFGWEMPROFILE_ACCESSMETHOD "AccessMethod"
#define cFGWEMPROFILE_NEEDMAPMEMORY "NeedMapMemory"
#define cFGWEMACTUALMEMORYNAMEFORM	_T("EmMemory_%s")

#define cEMMEMORY_ACCESSMETHOD_SECTION "EventMemory/AccessMethods" 
#define cEMMEMORY_ACCESSMETHOD_DEFAULT	"SharedMemory"
#if defined(cFgwPlatform_Linux)
#define cEMMEMORY_ACCESSMETHOD_DEFAULTLIBRARY	"libEmAccessShmem.so"
#endif //defined(cFgwPlatform_Linux)
#define cEMMEMORY_ACCESSMETHOD_INITPROC	"Method_init"

//==================================================
//	JournalSystem
//==================================================
#define cFGWJOURNAL_ROOTSECTION	"EmJournal"
#if defined (cFgwPlatform_QNX)
#define cFGWJOURNAL_SECTIONPREFIX "Journal_"
#endif	//cFgwPlatform_QNX
#define cFGWJOURNAL_SYSTEMSECTION "JournalSystem"
#define cFGWJOURNAL_PROFILE_DEFAULTDIR "DefaultDirectory"
#define cFGWJOURNAL_NAMEMAX			64
#define cFGWJOURNAL_DESCRIPTIONMAX	MAX_PATH
#define cFGWJOURNAL_METHODNAMEMAX	64

//==================================================
//	CPU_UNIT
//==================================================
#if defined(cFgwPlatform_QNX)||defined(cFgwPlatform_Linux)
#define cCPUUNIT_PROFILESECTION "CPU_UNIT"
#else
#define cCPUUNIT_PROFILESECTION _T("FinsGateway\\CPU_UNIT")
#endif //defined(cFgwPlatform_QNX)||defined(cFgwPlatform_Linux)
#define cCPUUNIT_PROFILEENTRY cCPUUNIT_PROFILESECTION
#define cCPUUNIT_SCHEDULEENTRY cCPUUNIT_PROFILESECTION
#define cCPUUNIT_MEMORYNAME_BYTE cFGWSHAREDMEM_MEMORYNAME_LENGTH
//#define cCPUUNIT_MEMORYALIAS_MAX 20		//obsolete after Version 2.8.4
#define cCPUUNIT_PROFILE_MEMORYALIASES _T("MemoryAliases")
#define cCPUUNIT_PROFILE_HARDWARETYPE "HardwareType"
#define cCPUUNIT_PROFILE_HARDWAREVERSION "HardwareVersion"
#define cCPUUNIT_PROFILE_RTCSETCOMMAND "RtcSetCommand"
#define cCPUUNIT_PROFILE_RTCSETCOMMANDLENGTH 50
#define cCPUUNIT_PROFILE_SENDTIMEOUT "SendTimeout"

//==================================================
//	Service Control Manager
//==================================================
#if defined (cFgwPlatform_QNX) || defined(cFgwPlatform_WCE) || defined (cFgwPlatform_Linux) 
#define SERVICE_AUTO_START 0x02
#define SERVICE_DEMAND_START 0x03
#endif //defined(cFgwPlatform_QNX)

#define cSCM_MAXSERVICES 32
#define cSCM_SERVICENAMEMAX 64	//Bytes
#define cSCM_COMMANDLINEMAX 200	//Bytes
#define cSCM_TERMINATEDATAMAX 50	//Bytes
#define cSCM_SERVICEARGMAX 100

#ifdef cFgwPlatform_Windows
#define cFGWMSGPROFILE_SCMSECTION _T("FinsGateway\\Services")
#else
#define cFGWMSGPROFILE_SCMSECTION "Services"
#endif //ifdef cFgwPlatform_Windows
#define cFGWMSGPROFILE_SCMENTRY _T("Services")
enum {
	eScmTerminate_Signal = 1,
	eScmTerminate_Event = 2
};

//==================================================
//----------------FgwVersion::VersionCompatible------//
//==================================================
#ifndef cRegEntryName_CompatibleVersion
#define	cRegEntryName_CompatibleVersion	("CompatibleVersion")
#endif //cRegEntryName_CompatibleVersion
//----------------FgwVersion::VersionCompatible------//

//==================================================
//	Error Stack
//==================================================
#define cFGWERRORSTACK_DEFAULTSIZE  5

//==================================================
//	FINS Message Log
//==================================================
#define cFgwMsgLog_DataSizeMax 512
#define cFgwMsgLog_MaxRecs 500
#define cFgwMsgLog_MaxCaptureUnit 16

//(((((((((((((((((((((((((((((((((((((((((((((((((((((((((

#endif //_FGW_FgwConfig_h_
