/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwLibMgr_h_
#define _FGW_FgwLibMgr_h_
//==================================================
#pragma message(__FILE__)
//==================================================
#include <Fgw/FgwConfig.h>
#include <Fgw/EvtMem.h>
//==================================================
#ifdef __cplusplus
extern "C" {
#endif

//==================================================
#pragma pack(1)

//(((((((((((((((((((((((((((((((((((((((((((((((((((((((((
//==================================================
// Send message codes
//
enum
{
	eFgwLibMgrCmd_TEST = 0,
#if defined(cFgwPlatform_QNX)
	eFgwLibMgrCmd_Shmem_new = 1,
	eFgwLibMgrCmd_Shmem_delete = 2,
	eFgwLibMgrCmd_EmEvent_new = 3,
	eFgwLibMgrCmd_EmEvent_delete = 4,
	eFgwLibMgrCmd_EmEvent_sendSimple = 5,
	eFgwLibMgrCmd_Scm_enum = 6,
	eFgwLibMgrCmd_Scm_start = 7,
	eFgwLibMgrCmd_Scm_stop = 8,
	//eFgwLibMgrCmd_Scm_restart = 9,
	eFgwLibMgrCmd_Beep = 10,
	eFgwLibMgrCmd_PortIn = 11,
	eFgwLibMgrCmd_PortOut = 12,
	eFgwLibMgrCmd_CS1Status= 13,
	eFgwLibMgrCmd_CS1LedCntl= 14,
	eFgwLibMgrCmd_End
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
	eFgwLibMgrCmd_Scm,
	eFgwLibMgrCmd_CS1Status,
	eFgwLibMgrCmd_CS1LedCntl,
	eFgwLibMgrCmd_End
#endif //defined(cFgwPlatform_Linux)
};
#if defined(cFgwPlatform_Linux)
enum
{
	eFgwLibMgrCmd_Scm_enum,
	eFgwLibMgrCmd_Scm_start,
	eFgwLibMgrCmd_Scm_stop,
	eFgwLibMgrCmd_Scm_end
};
#endif //defined(cFgwPlatform_Linux)
#if defined(cFgwPlatform_Linux)
enum
{
	eFgwLibMgrCmd_CS1Status_ReadStatus,
	eFgwLibMgrCmd_CS1Status_LED_Cntl
};
#endif //defined(cFgwPlatform_Linux)

//==================================================
// Return message codes
//
enum
{
	eFgwLibMgrResp_OK = 0,
	eFgwLibMgrResp_COMMAND_NOT_SUPPORT = 1,
	eFgwLibMgrResp_NO_SYSTEM_RESOURCE = 1450L,
	eFgwLibMgrResp_SEM_NOT_FOUND = 187,
	eFgwLibMgrResp_LOCK_FAILED = 167,
	eFgwLibMgrResp_OPEN_FAILED = 110,
	eFgwLibMgrResp_PROC_NOT_FOUND = 127,
	eFgwLibMgrResp_WRITE_FAULT = 29,
	eFgwLibMgrResp_SERVICE_NOT_FOUND = 1243,
	eFgwLibMgrResp_SERVICE_START_HANG = 1070,
	eFgwLibMgrResp_End
};

typedef signed short tFgwLibMgrMessageType;

//==================================================
// All messages received have this structure
//==================================================
typedef struct _tagFgwLibMgrMsg
{
	tFgwLibMgrMessageType messageType;
	char data[cFGWLIBMGR_DATASIZE];
} tFgwLibMgrMsg, *pFgwLibMgrMsg;

typedef struct _tagFgwLibMgrRespError
{
	tFgwLibMgrMessageType errorCode;
	char errorMsgStr[cFGWLIBMGR_DATASIZE];
} tFgwLibMgrRespError, *pFgwLibMgrRespError;

//--------------------------------------------------
// Shmem_new(Server-side)
//--------------------------------------------------
typedef struct
{
	size_t size;
	int lockType;
	char name[cFGWSHAREDMEM_MEMORYNAME_LENGTH];
} tFgwLibMgrMsg_Shmem_new, *pFgwLibMgrMsg_Shmem_new;

typedef struct
{
	DWORD size;
} tFgwLibMgrResp_Shmem_new, *pFgwLibMgrResp_Shmem_new;

//--------------------------------------------------
// Shmem_delete(Server-side)
//--------------------------------------------------
typedef struct
{
	char name[cFGWSHAREDMEM_MEMORYNAME_LENGTH];
} tFgwLibMgrMsg_Shmem_delete;

//--------------------------------------------------
// EmEvent_new(Server-side)
//--------------------------------------------------
typedef struct
{
	char name[EM_NAME_LENGTH_MAX];
} tFgwLibMgrMsg_EmEvent_new, *pFgwLibMgrMsg_EmEvent_new;

//--------------------------------------------------
// EmEvent_delete(Server-side)
//--------------------------------------------------
typedef struct
{
	char name[EM_NAME_LENGTH_MAX];
} tFgwLibMgrMsg_EmEvent_delete, *pFgwLibMgrMsg_EmEvent_delete;

//--------------------------------------------------
// EmEvent_send(Server-side)
//--------------------------------------------------
typedef struct
{
	char name[EM_NAME_LENGTH_MAX];
	tEmEventXfrData event;
} tFgwLibMgrMsg_EmEvent_send, *pFgwLibMgrMsg_EmEvent_send;

//--------------------------------------------------
// Scm_enumServices(Server-side)
//--------------------------------------------------
typedef struct
{
	BYTE dummy[1];
} tFgwLibMgrMsg_Scm_enum, *pFgwLibMgrMsg_Scm_enum;

typedef struct
{
	DWORD numServices;
	char servicesStr[1];
} tFgwLibMgrResp_Scm_enum, *pFgwLibMgrResp_Scm_enum;

typedef struct
{
#if defined(cFgwPlatform_Linux)
	int commandNo;
#endif //defined(cFgwPlatform_Linux)
	BYTE name[cSCM_SERVICENAMEMAX];
} tFgwLibMgrMsg_Scm_start, *pFgwLibMgrMsg_Scm_start;

//--------------------------------
//scm_stop
//--------------------------------
typedef tFgwLibMgrMsg_Scm_start tFgwLibMgrMsg_Scm_stop;
typedef pFgwLibMgrMsg_Scm_start pFgwLibMgrMsg_Scm_stop;

//--------------------------------
//scm_restart
//--------------------------------
//typedef pFgwLibMgrMsg_Scm_start pFgwLibMgrMsg_Scm_restart;

//--------------------------------
//Beep
//--------------------------------
typedef struct
{
	DWORD frequency;
	DWORD delayMillisec;
} tFgwLibMgrMsg_Beep, *pFgwLibMgrMsg_Beep;

//--------------------------------
//PortIn: INPUT IO Port
//--------------------------------
typedef struct
{
	DWORD address;
	DWORD size;
} tFgwLibMgrMsg_PortIn, *pFgwLibMgrMsg_PortIn;

typedef struct
{
	tFgwLibMgrMsg_PortIn port;
	DWORD value;
} tFgwLibMgrResp_PortIn, *pFgwLibMgrResp_PortIn;

//--------------------------------
//PortOut: OUTPUT IO Port
//--------------------------------
typedef struct
{
	DWORD address;
	DWORD size;
	DWORD value;
} tFgwLibMgrMsg_PortOut, *pFgwLibMgrMsg_PortOut;

//==================================================

#pragma pack()
#ifdef __cplusplus
};
#endif
#endif //_FGW_FgwLibMgr_h_
