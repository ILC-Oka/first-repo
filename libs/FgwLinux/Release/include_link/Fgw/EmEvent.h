/*
 *	(c) Copyright OMRON Corporation 1995
 *		All Rights Reserved.
 */
/*
 *	finsgate.h;
 */
#ifndef _FGW_EmEvent_h_
#define _FGW_EmEvent_h_

//#pragma message(__FILE__)

#include	<stdio.h>
#include	<errno.h>
#include	<string.h>
#include	<sys/socket.h>
#include	<sys/un.h>
#include	<Fgw/FgwConfig.h>
#include	"EvtMemPrivate.h"

//#pragma pack(1)

//----------------------------------------------------------
// typedef EmEventPortRec; 
//----------------------------------------------------------
typedef struct
{
	pid_t receiverProcess;
	struct sockaddr_un sockAddr;
	char 	name[cFGWMSG_APPNAMELENGTH+1];	//application name
	BYTE attribute;
	//tEmEventXfrData event;
} tEmEventPortRec, *pEmEventPortRec;

#define mEmEventPort_isUse(port) ((port)->receiverProcess != (pid_t)0)
#define mEmEventPort_offUse(port) ((port)->receiverProcess = (pid_t)0)
//----------------------------------------------------------
// typedef EmEventHandle; 
//----------------------------------------------------------
typedef struct _tagEmEventPortHandle
{
	pFgwShmemHandle shmem;
	pEmEventPortRec port;
	int socket;
	pFgwTimerObj timerObj;
} tFgwEmEventHandle, *pFgwEmEventHandle;
//----------------------------------------------------------
// typedef EmEventSegment; 
//----------------------------------------------------------
typedef struct _tagEmEventSegment
{
	tEmEventPortRec ports[cFGWEM_MAXEVENTPORT];
} tFgwEmEventSegment, *pFgwEmEventSegment;

//==========================================================
// PROTOTYPES
//==========================================================
pEmEventPortRec EmEventPort_add( 
	pFgwEmEventSegment seg, 
	char* name,
	struct sockaddr_un* sockAddr
	);
pEmEventPortRec EmEventPort_searchPort(
	pFgwEmEventSegment seg,
	LPSTR appName
	);
#if defined(cFgwPlatform_QNX)
pEmEventPortRec EmEventPort_searchFromProxy(
	pFgwEmEventSegment seg,
	int proxy
	);
#endif //defined(cFgwPlatform_QNX)

//#pragma pack()
#endif /*_FGW_EmEvent_h_*/
