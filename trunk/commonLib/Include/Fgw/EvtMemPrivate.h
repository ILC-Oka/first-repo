/*
 *	(c) Copyright OMRON Corporation 1998,2003
 *		All Rights Reserved
 */

#ifndef _FGW_EvtMemPrivate_h_
#define _FGW_EvtMemPrivate_h_

#pragma message(__FILE__)

#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)
#include <Fgw/FgwShmem.h>
#include <Fgw/EvtMem.h>

//==========================================================
#ifdef __cplusplus
extern "C" {
#endif
//==========================================================
//#pragma pack(1)

//typedef struct _tagAccessMethods* pFgwEmMemoryAccessMethods;
//==========================================================
// CONDITION
//==========================================================
typedef enum {
	eEmConditionType_Normal = 1,
	eEmConditionType_SoftWire = 2
} tEmConditionType;

typedef struct	_tagEmConditionPrivate
{
	tEmConditionType type;	//condition type for union
	union
	{
		EM_CONDITION normalCondition;
		//tEmSoftWireCondition softWireCondition;
	} u;
	EM_ADDRESS		sInAddr;		//
	BOOL			bIsVolatile;	//
	short			next;
} tEmConditionPrivate, *pEmConditionPrivate;
//==========================================================
/*----------------------------------------------------------
 * typedef FgwEmMemorySegment
 *----------------------------------------------------------*/
typedef struct _tagFgwEmMemorySegment
{
	DWORD 			numConditions;
	DWORD			numMemoryChanels;
	BOOL 			bNeedMapMemory;
	DWORD			memoryAccessType;
	int				conditionFreeList;
} tFgwEmMemorySegment, *pFgwEmMemorySegment;
//==========================================================
//==========================================================
typedef struct _tagFgwEmMemoryHandle
{
	pFgwShmemHandle shmem;
	pFgwEmMemorySegment seg;
	pEmConditionPrivate	conditionBase;
	WORD*			memoryBase;
	short*			conditionMapBase;
	void* accessMethodHandle;
	struct _tagAccessMethods* accessMethod;
	//pFgwEmMemoryAccessMethods accessMethods;
	void* accessMethodHandleData;
} tFgwEmMemoryHandle, *pFgwEmMemoryHandle;
//==========================================================

typedef BOOL (*tFgwEmMemoryAccessMethod_OnInit)(struct _tagAccessMethods*);
typedef BOOL (*tFgwEmMemory_open)();
typedef BOOL (*tFgwEmMemory_read)();
typedef BOOL (*tFgwEmMemory_readVector)();
typedef BOOL (*tFgwEmMemory_write)();
typedef BOOL (*tFgwEmMemory_writeVector)();
typedef BOOL (*tFgwEmMemory_close)();
typedef BOOL (*tFgwEmMemory_controlMethod)();

typedef struct _tagAccessMethods
{
	char name[MAX_PATH];
	tFgwEmMemory_open open;
	tFgwEmMemory_close close;
	tFgwEmMemory_read read;
	tFgwEmMemory_write write;
	tFgwEmMemory_controlMethod controlMethod;
	tFgwEmMemory_readVector readVector;
	tFgwEmMemory_writeVector writeVector;
} tFgwEmMemoryAccessMethods, *pFgwEmMemoryAccessMethods;

typedef struct _tagAccessMethodRec
{
	char* name;
	tFgwEmMemoryAccessMethod_OnInit initProc;
} tFgwEmMemoryAccessMethodRec, *pFgwEmMemoryAccessMethodRec;

//extern tFgwEmMemoryAccessMethodRec gEmMemoryAccessMethods[];

//---------------------------------------------------------
// AccessMethod "EmFinsRemote" control commands
//---------------------------------------------------------
typedef void (*tEmFinsRemoteCallbackFunc)(/*HNET,LPFINSHEAD,LPVOID,DWORD,void* */);
enum eEmFinsRemoteControl{
	eEmFinsRemoteControl_setReadCallback = 1,	//arg:tEmFinsRemoteControlArg
	eEmFinsRemoteControl_getReadCallback = 2,	//arg:tEmFinsRemoteControlArg
	eEmFinsRemoteControl_setWriteCallback = 3,	//arg:tEmFinsRemoteControlArg
	eEmFinsRemoteControl_getWriteCallback = 4,	//arg:tEmFinsRemoteControlArg
	eEmFinsRemoteControl_end
};
typedef struct {
	tEmFinsRemoteCallbackFunc callback;
	void* data;
} tEmFinsRemoteControlArg_Callback,*pEmFinsRemoteControlArg_Callback;
//---------------------------------------------------------
// AccessMethod "EmFinsRemote" control commands (end)
//---------------------------------------------------------

BOOL EmMemory_checkReadWriteMemoryParameters(
	pFgwEmMemoryHandle hmem,
	pEM_ADDRESS	psAddr,
	PVOID		pvBuf,
	DWORD		dwNumberOfBytesBuf
	);
int EmCondition_getFree(
	pFgwEmMemoryHandle handle,
	pFgwEmMemorySegment seg
	);
BOOL EmCondition_removeCondition(
	pFgwEmMemoryHandle handle,
	pFgwEmMemorySegment seg,
	int index
	);

//---------------------------------------------------------
// Internal Socket for sending event on condition evaluation
//---------------------------------------------------------
extern int gSendEventSocket;

//#pragma pack()
//==========================================================
#ifdef __cplusplus
};
#endif
#endif //_FGW_EvtMemPrivate_h_
