/*
 *	(c) Copyright OMRON Corporation 1998,2003
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwLibClient_h_
#define _FGW_FgwLibClient_h_

#pragma message(__FILE__)

#include <Fgw/FgwLibMgr.h>
#include <Fgw/EvtMem.h>

#ifdef __cplusplus
extern "C" {
#endif

//(((((((((((((((((((((((((((((((((((((((((((((((((((((((((

//==================================================
//==================================================
//-----------------------------------
//-----------------------------------
extern EXPORT pid_t FgwLib_findLibraryServer(BOOL isGlobal);
#if defined(cFgwPlatform_QNX)
extern EXPORT int FgwLib_call(pFgwLibMgrMsg message );
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
extern EXPORT int FgwLib_call(pFgwLibMgrMsg message, int size);
#endif //defined(cFgwPlatform_Linux)

typedef BOOL	(*tLibMgrClient_OnInit )();
typedef BOOL	(*tLibMgrClient_OnQuit )();
typedef BOOL	(*tLibMgrClient_OnSignal )();
typedef BOOL	(*tLibMgrClient_OnServices )( pid_t, pEmEventXfrData );

typedef struct _tagLibMgrPlugInFunctions
{
	char name[MAX_PATH];		//	AddOn name
	int	commandNo;				//	Command no.
	int	sigNo;					//	Catch signal No.
	tLibMgrClient_OnInit		OnInit;
	tLibMgrClient_OnQuit		OnQuit;
	tLibMgrClient_OnSignal		OnSignal;
	tLibMgrClient_OnServices	OnService;
} tFgwLibMgrPlugInFunctions, *pFgwLibMgrPlugInFunctions;

typedef struct	{
	void	*handle;
	struct	_tagLibMgrPlugInFunctions	*pFunc;
} tFgwLibMgrPlugInHandle, *pFgwLibMgrPlugInHandle;

typedef	BOOL	(*tLibMgrClient_OnEntry )( struct _tagLibMgrPlugInFunctions* );

#ifdef __cplusplus
};
#endif

#endif //_FGW_FgwLibClient_h_
