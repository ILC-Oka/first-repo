/*****************************************************************************
(c) Copyright OMRON Corporation 1996-99
	All Rights Reserved

TITLE:			EvtMem.h
******************************************************************************/
#ifndef _EVENT_MEMORY_SYSTEM_H_
#define _EVENT_MEMORY_SYSTEM_H_

#include <stdlib.h>			//pid_t

#ifndef _LINUX
#include <Fgw/FgwConfig.h>
#include <Fgw/FgwGenericType.h>
#include <Fgw/FgwTimer.h>
#else //_LINUX
#include <Fgw/FgwConfig.h>
#include <Fgw/FgwGenericType.h>
#include <Fgw/FgwTimer.h>
#endif //_LINUX

//#include "utl_win.h" //seedsware

#define _EXPORT EXPORT
#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(1)

//=========================================================================
//
typedef struct TagEmVersion {
	BYTE	byMajor; 	//
	BYTE	byMinor; 	//
	BYTE	byRevision; //
	BYTE	byReserved; //
} EM_VERSION, *pEM_VERSION;

//
#define EM_CURRENT_MAJOR_VERSION	1
#define EM_CURRENT_MINOR_VERSION	0

//================================================================
//
typedef struct TagEmAddress {
	BYTE	byTypeOfFactor;		//
	BYTE	byLocateOnWord;		//
	DWORD	dwWordOffset;		//
	DWORD	dwNumberOfFactors;	//
} EM_ADDRESS, *pEM_ADDRESS;
//
//
enum TagTypeOfFactor {
	EM_NO_DATA,		//
	EM_BIT_TYPE,	//
	EM_BYTE_TYPE,	//
	EM_WORD_TYPE,	//
	EM_DWORD_TYPE,	//
};

//
#define EM_BYTE_LOW		(1)	//
#define EM_BYTE_HIGH	(0)	//
//
//
typedef BYTE	EM_BYTE, *pEM_BYTE;
typedef WORD	EM_WORD, *pEM_WORD;
typedef DWORD	EM_DWORD, *pEM_DWORD;

//==================================================================
//
#define EM_NAME_LENGTH_MAX	(16)
typedef struct TagEmMemoryArea {
	char		lpszMemoryName[EM_NAME_LENGTH_MAX];	//
	EM_ADDRESS	sAddress;							//
} EM_AREA, *pEM_AREA;
//-----EmMemory Vector-----
typedef struct _tagEmMemoryVector
{
	EM_ADDRESS address;
	PVOID base;
	DWORD length;
} tEmMemoryVector, *pEmMemoryVector;
//==========================================================
// EventData
//==========================================================
enum EmEventTypeEnum {
	eEmEventType_Empty = 0,
	eEmEventType_Memory = 1,
	eEmEventType_Ipc = 2
};
typedef struct 
{
	INT eventId;
	BYTE eventType;
	union {
		struct {
			EM_AREA area;
			WORD memoryValue;
		} memory;
		struct {
			char sendPortName[cFGWMSG_APPNAMELENGTH+1];
			pid_t replyProxy;
			USHORT dataSize;
			BYTE data[cFGWEM_MAXEVENTDATA];
		} ipc;
	} u;
} tEmEventXfrData, *pEmEventXfrData;

//
//
#define EM_NO_ADDR_INFO	(0)	
//============================================================
//
typedef enum TagEmArithmeticLogicType {
	AND,		//
	ANDEQ,		//
	AlwaysTRUE,	//
	NOP,		//
	EQ,			//
	LT,			//
	LE,			//
	GT,			//
	GE,			//
	GELE,		//
	GTLT,		//
	GELT,		//
	GTLE,		//
	PrevAND,	//
	PrevANDEQ,	//
	PrevEQ,		//
	PrevLT,		//
	PrevLE,		//
	PrevGT,		//
	PrevGE,		//
	LOGIC,
} EM_LOGIC_TYPE;
//
//
typedef struct TagEmAlithmeticLogicParameter {
	EM_LOGIC_TYPE	sLogicType;	//
	DWORD	dwConst1;	//
	DWORD	dwConst2;	//
} EM_LOGIC, *pEM_LOGIC;

//
typedef enum TagEmActionParameter {
	NothingOnTransit,	//
	ExecuteOnTransit,	//
} EM_ACTION;

//
enum TagEmTransitType {
	FtoF,	//
	FtoT,	//
	TtoT,	//
	TtoF,	//
	TRANSIT,
};

//
typedef enum TagEmPreviousResult {
#ifndef _LINUX
	False,	//FALSE
	True,	//TRUE
#else
	_False,
	_True,
#endif 	
	Auto,	///
} EM_PREVIOUS_RESULT;
//
//
typedef struct TagEmEstimation {
	EM_LOGIC			sLogic;				//
	EM_ACTION			sAction[TRANSIT];	//
	EM_PREVIOUS_RESULT	sPreviousResult;	//
} EM_ESTIMATION, *pEM_ESTIMATION;

//
//
typedef enum {
	eEventRequireType_Event = 0,
	eEventRequireType_Proxy = 1
} tEventRequireType;

typedef struct TagEmObjectSend {
	tEventRequireType eventRequireType;
	union
	{
		struct _tagSendObject_Event
		{
			char	lpszEventName[EM_NAME_LENGTH_MAX];	//destination event name
			INT		lEventId;	//
			EM_AREA	sSendArea;	//
		} sendObject_Event;
		pid_t proxyPid;
	} u;
} EM_SEND_OBJECT, *pEM_SEND_OBJECT;

//
typedef struct	TagEmMem_innerCondition {
	EM_ESTIMATION		sEst;		//
	EM_SEND_OBJECT	sSendObj;		//
	EM_ADDRESS		sInAddr;		//
	//BOOLEAN			bIsSet;			//
	//BOOLEAN			bIsVolatile;	//
	//short			next;
} EM_CONDITION, *pEM_CONDITION;

#if 0
//------ Soft Wire Condition ------------
typedef struct 
{
	pid_t on;
	pid_t off;
} tEmSoftWireNotify;
#define cWORDBITWIDTH (16)
typedef struct _tagEmSoftWireCondition
{
	EM_WORD evaluationMask;
	EM_WORD previousValue;
	tEmSoftWireNotify notify[cWORDBITWIDTH];
} tEmSoftWireCondition, *pEmSoftWireCondition;
#endif //0

//================================================
//
typedef struct TagEmConditionInfo {
	DWORD			dwCndId;		//
	EM_ADDRESS		sAddress;		//
	EM_CONDITION	sCondition;		//
	BOOL			bIsVolatile;	//
} EM_CND_INFO, *pEM_CND_INFO;
//========================================================
//
typedef struct TagMemoryPortUsed {
	char	lpszMemoryName[EM_NAME_LENGTH_MAX];	//
	DWORD	dwProcess;							//
} EM_MEMORY_PORT_USED, *pEM_MEMORY_PORT_USED;
//
typedef struct TagEventPortUsed {
	char	lpszEventName[EM_NAME_LENGTH_MAX];	//
} EM_EVENT_PORT_USED, *pEM_EVENT_PORT_USED;
//
typedef struct TagEventMemorySystemInformation {
	DWORD	dwTotalNumberOfSharedMemories;	//
	DWORD	dwTotalNumberOfEventPorts;		//
	DWORD	dwTotalNumberOfEvents;			//
	DWORD	dwTotalNumberOfLostEventLogs;	//
} EM_SYSTEM_INFO, *pEM_SYSTEM_INFO;

//
typedef struct TagMemorySizeInformation {
	DWORD	dwWordSizeOfMemory;					//
	DWORD	dwTotalNumberOfNormalConditions;	//
	//DWORD	dwTotalNumberOfWideConditions;		//
} EM_MEMORY_SIZE_INFO, *pEM_MEMORY_SIZE_INFO;

//
typedef struct TagMemoryMappedFilePathInformation {
	char	lpszPathOfMemoryDataFile[MAX_PATH];			//
	char	lpszPathOfNormalConditionFile[MAX_PATH];	//
	//char	lpszPathOfWideConditionFile[MAX_PATH];		//
} EM_FILE_PATH_INFO, *pEM_FILE_PATH_INFO;

//
typedef struct TagMemoryInformation {
	EM_MEMORY_SIZE_INFO	sMemorySizeInfo;	//
	EM_FILE_PATH_INFO	sFilePathInfo;		//
} EM_MEMORY_INFO, *pEM_MEMORY_INFO;

//
#define EM_STARTUP()	Em_requestVersion(EM_CURRENT_MAJOR_VERSION, EM_CURRENT_MINOR_VERSION)

//
EXPORT BOOL WINAPI Em_requestVersion(	//:TRUE,
	BYTE	byMajor,	//		 
	BYTE	byMinor);	//

//
EXPORT EM_VERSION WINAPI Em_getVersion(void);

//Em_openMemory():
//				  
_EXPORT HANDLE WINAPI Em_openMemory(	//, :NULL
	LPSTR	lpszMemName,	//
	PVOID	pvBaseAddr);	//

//
_EXPORT BOOL WINAPI Em_readMemory(	//:TRUE, :FALSE
	HANDLE		hMem,					//
	pEM_ADDRESS	psAddr,					//
	PVOID		pvBuf,					//
	DWORD		dwNumberOfBytesBuf);	//

_EXPORT BOOL WINAPI EmMemory_readVector(	//:TRUE, :FALSE
	HANDLE		hMem,					//
	pEmMemoryVector vector,
	DWORD vectorCount
	);

//
_EXPORT BOOL WINAPI Em_writeMemory(	//:TRUE, :FALSE
	HANDLE		hMem,					//
	pEM_ADDRESS	psAddr,					//
	PVOID		pvData,					//
	DWORD		dwNumberOfBytesData);	//

_EXPORT BOOL WINAPI EmMemory_writeVector(	//:TRUE, :FALSE
	HANDLE		hMem,					//
	pEmMemoryVector vector,
	DWORD vectorCount
	);

//Em_closeMemory():
_EXPORT BOOL WINAPI Em_closeMemory(	//:TRUE, :FALSE
	HANDLE	hMem);	//

_EXPORT BOOL EmMemory_controlMethod(
	HANDLE hMem,
	DWORD command,
	void* arg,
	DWORD argSize
	);
//

//
EXPORT HANDLE WINAPI Em_openEvent(		//, :NULL
	LPCTSTR	lpszEvtName);	//

enum EmEventPortAttribute {
	eEmEventPortAttribute_eventData = 0,
	eEmEventPortAttribute_triggerOnly = 1
};
EXPORT HANDLE WINAPI Em_openEventEx(	//QNX only
	LPCTSTR	portName,
	BYTE attribute,		//enum EmEventPortAttribute
	pid_t proxy			//IF 0, auto attach on library
	);

//
_EXPORT BOOL WINAPI Em_sendEvent(	//, :FALSE
	HANDLE		hEvt,					//
	LPCTSTR		lpszEvtName,			//
	INT			lEvtId,					//
	pEM_AREA	psAreaInformed,			//
	PVOID		pvData,					//
	DWORD		dwNumberOfBytesData);	//
enum EmSendEventReturnValue {
	eEmSendEventReturnValue_Success = 1,
	eEmSendEventReturnValue_Fail = 2,
	eEmSendEventReturnValue_BufferBusy = 3
};
EXPORT int Em_sendEventEx(
	HANDLE		hEvt,
	LPCTSTR		lpszEvtName,
	pEmEventXfrData sendData
	);
EXPORT BOOL Em_receiveEventEx(
	HANDLE		hEvt,
	pEmEventXfrData receiveData
	);
EXPORT BOOL Em_receiveEventEx2(
	HANDLE		hEvt,
	pEmEventXfrData receiveData,
	DWORD timeout
	);
//
_EXPORT BOOL WINAPI Em_receiveEvent(	//, :
	HANDLE		hEvt,						//
	PINT		plEvtId,					//
	pEM_AREA	psAreaInformed,				//
	PVOID		pvBuf,						//
	DWORD		dwNumberOfBytesBuf,			//
	PDWORD		pdwNumberOfBytesReceive,	//
	DWORD		dwTimeout);					//

//Em_closeEvent():
_EXPORT BOOL WINAPI Em_closeEvent(	//, :
	HANDLE	hEvt);	//

//
_EXPORT BOOL WINAPI Em_setCondition(	//:, 					
	HANDLE			hMem,			//
	PDWORD			pdwCndId,		//
	pEM_CONDITION	psCnd
	);	//
//-----------------------------------------------------------
//-----------------------------------------------------------
#if 0
_EXPORT BOOL Em_setSoftWireCondition(
	HANDLE			hMem,			//IN: memory handle
	pEM_ADDRESS		address,		//IN: memory address
	pEmSoftWireCondition	cond,	//IN: condition
	PDWORD			pdwCndId		//OUT: condition ID
	);
#endif //0

//
_EXPORT BOOL WINAPI Em_clearCondition(	// 
	HANDLE	hMem,		//
	DWORD	dwCndId);	//

//
_EXPORT BOOL WINAPI Em_getCondition(	//:
	HANDLE			hMem,		//
	pEM_CND_INFO	psCndInfo,	//
	DWORD			dwCndId);	//

//================================================
#if 0
//
_EXPORT BOOL WINAPI Em_setMessageOnArrival(	//::
	HANDLE	hEvt,	//
	HWND	hWnd,	//
	UINT	uMsg);	//

//
_EXPORT BOOL WINAPI Em_setThreadMessageOnArrival(	//::
	HANDLE	hEvt,		//
	DWORD	dwThreadId,	//
	UINT	uMsg);		//

//
_EXPORT BOOL WINAPI Em_clearMessageOnArrival(	//:
	HANDLE	hEvt);	//
#endif //0

//
_EXPORT BOOL WINAPI Em_getConditionList(	//
	HANDLE			hMem,				//
	pEM_CND_INFO	psCndInfo,			//
	DWORD			dwNumberOfCndBufs,	//
	PDWORD			pdwNumberOfCnds);	//			


//
_EXPORT BOOL WINAPI Em_getMemoryPortUsage(
	pEM_MEMORY_PORT_USED	psUsedMemPort,			//
	DWORD					dwNumberOfPortBufs,		//
	PDWORD					pdwNumberOfUsedPorts);	//


//
_EXPORT BOOL WINAPI Em_getEventPortUsage(
	pEM_EVENT_PORT_USED	psUsedEvtPort,			//
	DWORD				dwNumberOfUsedPortBufs,	//
	PDWORD				pdwNumberOfUsedPorts);	//

//
_EXPORT BOOL WINAPI Em_getMemoryInfo(
	HANDLE			hMem,		//
	pEM_MEMORY_INFO	psMemInfo);	//

//================================================================
#if defined(cFgwPlatform_Windows)
//
typedef struct TagEmLostEvent {
	SYSTEMTIME	sSystemTime;						//
	char		lpszEventName[EM_NAME_LENGTH_MAX];	//
	INT			lEventId;							//
	DWORD		dwErrorCode;						//
} EM_LOST_EVENT, *pEM_LOST_EVENT;

//
_EXPORT BOOL WINAPI Em_getLostEventLogs(	//
	pEM_LOST_EVENT	psLostEvents,				//
	DWORD			dwNumberOfEventBufs,		//
	PDWORD			pdwNumberOfEventLogs);		//			
//
_EXPORT BOOL WINAPI Em_getSystemInfo(	//
	pEM_SYSTEM_INFO	psSystemInfo);	//

//
_EXPORT HANDLE WINAPI Em_getEventHandle(	//, :NULL
	HANDLE	hEvt);	//

//
_EXPORT HANDLE WINAPI Em_getMutexHandle(	//, :NULL
	HANDLE	hMem);	//

//
_EXPORT PVOID WINAPI Em_getBaseAddress(	//, :NULL
	HANDLE	hMem);	//

#endif /* ifndef __QNX__*/
//
_EXPORT BOOL WINAPI Em_swapBytes(
	PWORD	pwData,				//
	DWORD	dwNumberOfWords);	//

#if defined(cFgwPlatform_Windows)
//
_EXPORT int WINAPI Em_getLastErrorMessage(	//
	DWORD	dwErrorCode,			//
	LPTSTR	lpBuffer,				//
	int		lNumberOfBytesBuffer);	//

//
_EXPORT BOOL WINAPI Em_flushFile(	//: 
	HANDLE	hMem);	//

#endif /*ifndef __QNX__*/
//
_EXPORT BOOL WINAPI Em_getBytesBuffer(	//:TRUE, :FALSE
	pEM_ADDRESS	psAddress,				//
	PDWORD		pdwNumberOfBytesBuf);	//

#if defined(cFgwPlatform__QNX)
//===============================================
// 
//===============================================
BOOL EmEvent_receiveAndRemoveEvent( 
	HANDLE hEvt,
	pEmEventXfrData event
	);
pid_t EmEvent_getReceiveProxy(
	HANDLE		hEvt
	);
BOOL EmEvent_lockAll(
	HANDLE hEvt
	);
BOOL EmEvent_unlockAll(
	HANDLE hEvt
	);
EXPORT BOOL EmMemory_lockForRead(
	HANDLE hMem
	);
EXPORT BOOL EmMemory_unlockForRead(
	HANDLE hMem
	);
EXPORT BOOL EmMemory_lockForWrite(
	HANDLE hMem
	);
EXPORT BOOL EmMemory_unlockForWrite(
	HANDLE hMem
	);
EXPORT void FgwEmMemory_getMemoryProfileSectionName(
	const char* memoryName,
	char* actualSectionBuffer,
	DWORD actualSectionBufferSize
	);
EXPORT pFgwTimerObj EmEvent_getTimerObject(
	HANDLE argHandle
	);
EXPORT BOOL EmEvent_setTimerObject(
	HANDLE argHNet,
	pFgwTimerObj timerObj
	);
#endif //ifdef __QNX__

#undef _EXTERN
#undef _EXPORT

//#include <EmError.h>

#pragma pack()

#ifdef __cplusplus
}
#endif

#endif //_EVENT_MEMORY_SYSTEM_H_
