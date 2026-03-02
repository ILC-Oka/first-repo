/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
#ifndef _FGW_FgwSyncObj_h_
#define _FGW_FgwSyncObj_h_

#pragma message(__FILE__)

#include <Fgw/FgwGenericType.h>

#ifdef __cplusplus
extern "C" {
#endif

#define cFGWSYNCOBJ_MAGIC	((DWORD)3366201)

enum {
	eFgwSyncObj_Type_unknown = 0,
	eFgwSyncObj_Type_monitor = 1,
	eFgwSyncObj_Type_End
};

typedef struct _tagSyncObj
{
	unsigned short syncType;	//enum value
	int semaphore;
} tFgwSyncObj, *pFgwSyncObj;

#define mFgwSyncObj_isKindOf(objPtr,kind)	\
	( (objPtr)->syncType == (kind) )

extern int FgwSyncObj_getKeyFromFile(
	char* filePath
	);
extern pFgwSyncObj FgwSyncObjMonitor_open(
	int key
	);
void FGwSyncObjMonitor_delete(
	pFgwSyncObj syncObj
	);
extern int FgwSyncObjMonitor_init(
	pFgwSyncObj syncObj
	);
extern int FgwSyncObjMonitor_enter(
	pFgwSyncObj syncObj
	);
extern int FgwSyncObjMonitor_exit(
	pFgwSyncObj syncObj
	);
#define mFgwSyncObj_isKindOf(objPtr,kind)	\
	( (objPtr)->syncType == (kind) )


#ifdef __cplusplus
};
#endif

#endif //_FGW_FgwSyncObj_h_
