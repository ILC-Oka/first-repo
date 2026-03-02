/*
 *	(c) Copyright OMRON Corporation 1998,2000
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwScm_h_
#define _FGW_FgwScm_h_

#pragma message(__FILE__)

#include <FgwGenericType.h>
#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------
 * Service Control Manager
 *----------------------------------------------------------*/
EXPORT DWORD FgwScm_enumServices(
	BYTE* servicesStr,	/* in/out: each service devide by ", " */
	DWORD servicesStrSize
	);
EXPORT DWORD FgwScm_startService(
	BYTE* name
	);
EXPORT DWORD FgwScm_stopService(
	BYTE* name
	);
EXPORT DWORD FgwScm_restartService(
	BYTE* name,
	int waitTime
	);
EXPORT int FgwScm_startServiceFromProfile(
	void
	);
EXPORT int FgwScm_stopServiceFromProfile(
	void
	);

#ifdef __cplusplus
};
#endif

#endif /* _FGW_FgwScm_h_ */
