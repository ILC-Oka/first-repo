//---------------------------------------------------------------
// (c) Copyright OMRON Corporation 2001
//	All Rights Reserved
//---------------------------------------------------------------
#ifndef _FgwJournal_h_
#define _FgwJournal_h_
//---------------------------------------------------------------
#include <time.h>
#include <stdio.h>
#include <Fgw/FgwShmem.h>
//---------------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif
//---------------------------------------------------------------
#define	C_RING_FILE_VERSION	(WORD)0x0101	//Version 1.1
enum {
	eFgwJournal_PublishType_PlainText = 0,
	eFgwJournal_PublishType_XML = 1,
};
//---------------------------------------------------------------
#pragma pack(1)
//---------------------------------------------------------------
typedef struct _FgwJournalControl_head
{
	char name[cFGWJOURNAL_NAMEMAX];
	char description[MAX_PATH];
	WORD version;
	time_t createTime;
	DWORD recordSize;
	DWORD numRecords;
	char methodName[cFGWJOURNAL_METHODNAMEMAX];
	char lockId[MAX_PATH];
	char dataFile[MAX_PATH];
} tFgwJournalControl_head, *pFgwJournalControl_head;

typedef struct _FgwJournalControl_record
{
	DWORD count;
	DWORD overwriteCount;
	DWORD maxDataSize;
	int firstRecord;
	int	lastRecord;
} tFgwJournalControl_record,*pFgwJournalControl_record;

typedef struct _RingControl
{
	tFgwJournalControl_head head;
	tFgwJournalControl_record record;
} tFgwJournalControl, *pFgwJournalControl;

typedef struct _tagFgwJournalMethods* pFgwJournalMethods;

typedef struct 
{
	pFgwShmemHandle shmem;	//lock/unlock
	BYTE* recordData;	//alloced area
	char name[cFGWJOURNAL_NAMEMAX];
	char controlFilePath[MAX_PATH];
	char dataFilePath[MAX_PATH];
	pFgwJournalMethods method;
	FILE* dataFile;
	FILE* controlFile;
} tFgwJournal, *pFgwJournal;

typedef BOOL (*tFgwJournalMethod_OnInit)(pFgwJournalMethods*);
typedef BOOL (*tFgwJournalMethod_openControl)();
typedef BOOL (*tFgwJournalMethod_closeControl)();
typedef BOOL (*tFgwJournalMethod_openData)();
typedef BOOL (*tFgwJournalMethod_closeData)();
typedef BOOL (*tFgwJournalMethod_getControl)();
typedef BOOL (*tFgwJournalMethod_putControl)();
typedef BOOL (*tFgwJournalMethod_publishControl)();
typedef BOOL (*tFgwJournalMethod_clearControl)();
typedef int (*tFgwJournalMethod_putData)();
typedef BOOL (*tFgwJournalMethod_callbackOnFullRec)();

typedef struct _tagFgwJournalMethods
{
	char name[cFGWJOURNAL_METHODNAMEMAX];
	//----- -----
	tFgwJournalMethod_openControl openControl;
	tFgwJournalMethod_closeControl closeControl;
	tFgwJournalMethod_openData openData;
	tFgwJournalMethod_closeData closeData;
	//----- -----
	tFgwJournalMethod_getControl getControl;
	tFgwJournalMethod_putControl putControl;
	tFgwJournalMethod_clearControl clearControl;
	//----- -----
	tFgwJournalMethod_publishControl publishControl;
	//----- -----
	tFgwJournalMethod_putData putData;
	//----- -----
	tFgwJournalMethod_callbackOnFullRec callbackOnFullRec;
} tFgwJournalMethods, *pFgwJournalMethods;

typedef struct _tagFgeJournalMethodRec
{
	char name[cFGWJOURNAL_METHODNAMEMAX];
	tFgwJournalMethod_OnInit initProc;
} tFgwJournalMethodRec, *pFgwJournalMethodRec;
//-----------------------------------------------
//---------------------------------------------------------------
pFgwJournal FgwJournal_open(
	char *name
	);
void FgwJournal_close(
	pFgwJournal handle
	);
#if 0
void FgwJournal_getControl(
	pFgwJournal handle,
	pFgwJournalControl control,
	DWORD controlDataSize
	);
#endif //0
int FgwJournal_put(
	pFgwJournal handle,
	BYTE* data,
	DWORD dataSize
	);
void FgwJournal_getProfileSectionName(
	const char* journalName,
	char* actualSectionBuffer,
	DWORD actualSectionBufferSize
	);
void FgwJournal_publishControl(
	pFgwJournal handle,
	FILE* stream,
	int publishType
	);
FgwJournal_getControlFromProfile(
	char* name,
	pFgwJournalControl control,
	DWORD sizeofControl
	);
BOOL FgwJournal_initializeControl(
	char* name,
	pFgwJournalControl control,
	DWORD controlSize
	);
BOOL FgwJournal_clear(
	pFgwJournal handle
	);

//---------------------------------------------------------------
//-----Error Stack Code-----
enum {
	eFgwJournalError_checkPoint = 0,
	eFgwJournalError_getMethod = 0,
};
#define mFgwErrorStack_pushJournalError( stack, code )	\
			mFgwErrorStack_push( \
						(stack),\
						eFgwErrorType_Journal, \
						(code), \
						NULL \
						)
#define mFgwError_pushJournalError(code)	\
			mFgwErrorStack_pushJournalError(gFgwError, (code))
//---------------------------------------------------------------
#pragma pack()
//---------------------------------------------------------------
#ifdef __cplusplus
};
#endif
//---------------------------------------------------------------
#endif //_FgwJournal_h_
