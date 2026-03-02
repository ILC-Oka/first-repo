/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwScm_h_
#define _FGW_FgwScm_h_

#pragma message(__FILE__)

#include <Fgw/FgwLibMgr.h>
#include <Fgw/FgwLibClient.h>

#ifdef __cplusplus
extern "C" {
#endif

//----------------------------------------------------------
// LIBMGR Scm(Service Control Manager)
//----------------------------------------------------------
int FgwScm_enumServices(
	BYTE* servicesStr,	//in/out: each service devide by ", "
	DWORD servicesStrSize
	);
int FgwScm_enumRunningServices(
	BYTE* servicesStr,	//in/out: each service devide by ", "
	DWORD servicesStrSize
	);
DWORD FgwScm_startService(
	BYTE* name
	);
DWORD FgwScm_stopService(
	BYTE* name
	);
DWORD FgwScm_restartService(
	BYTE* name
	);
DWORD FgwCs1_LedCntl(
	WORD	mode,
	WORD	addr,
	BYTE	*pCntl
	);
#ifdef __cplusplus
};
#endif

#endif //_FGW_FgwScm_h_
