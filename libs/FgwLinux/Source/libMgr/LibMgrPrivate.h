/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>			//for strerror()
#include <unistd.h>
#include <syslog.h>
#include "FgwLibMgr.h"

#include "FgwLog_LibMgr.h"

//#pragma pack(1)
//=========================================================
//	CS1 CPU MONITOR INTERFACE
//=========================================================
typedef struct {
	union{
		struct{
			WORD	mm_ss;
			WORD	dd_hh;
			WORD	yy_mm;
			WORD	re_ww;
		}word;
		struct{
			BYTE	sec;
			BYTE	min;
			BYTE	hour;
			BYTE	day;
			BYTE	mon;
			BYTE	year;
			BYTE	week; 
			BYTE	reserved; 
		}byte;
	}u_data;
} T_SMI_CLOCK;

typedef struct {
	WORD			cpu_status;
	T_SMI_CLOCK		t_clock_info;
	WORD			em_bank_info_H;
	WORD			em_bank_info_L;
	WORD			reserved[3];
} T_SMI_MONI_AREA;

//=========================================================
//	PORT IO
//=========================================================
typedef	struct
{
	int			portDevFd;		//	Device FD(/dev/port)
	int			inbusDevFd;		//	Device FD(/dev/inbus )
	DWORD		condId;			//	LED update contidion ID.
	BYTE		emName[64];		//	EM name.
	HANDLE		hMem;			//	"SystemStatus" memory handle
	WORD		interval;		//	Check interval(msec)
	WORD		syncInterval;	//	Date sync interval( /interval )
	WORD		readPortAdr;	//	Batt/PushSW address
	WORD		ledPortAdr;		//	LED port address
	WORD		runModeOffset;
	WORD		battOffset;
	WORD		pushSwOffset;
	WORD		ledOffset;
}	tPortIoMng, *pPortIoMng;

//=========================================================
//	SHARED MEMORY
//=========================================================
typedef struct
{
	BOOL bUse;
	int hShm;		//handle for OS SharedMemory
	WORD numProcs;	//num of procs using this SharedMemory
	size_t size;
	pid_t procs[cFgwLIBMGR_MAXSHMEMPROC];
	char name[cFGWSHAREDMEM_MEMORYNAME_LENGTH];	//name of this SharedMemory
	BOOL bVolatile;	//volatile/non-volatile this memory values
} tShmemMng, *pShmemMng;
//=====================================
typedef struct
{
	DWORD maxCount;
	pShmemMng shmemMngs;
} tShmem,*pShmem;
//=========================================================
// FUNCTION PROTOTYPE
//=========================================================
void FgwLibMgrRespError_Reply(
	pid_t client,
	short errorCode,
	LPSTR errorMsgStr
	);
//=========================================================
// DEBUG
//=========================================================
extern BOOL bDebug;
#define mDebugRunning()	(bDebug)

extern char** gEnvv;

extern tShmem gShmem;
//extern tShmemMng gShmemMng[cFgwLIBMGR_MAXSHMEM];

//#pragma pack()

extern HANDLE gLog;
