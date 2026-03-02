//==========================================================================
// VLINKS/WINDOWS 
// Copyright(C) 1997 by International Laboratory Corporation
// All Rights Reserved.
// Created by M.Sago
// Modified by K.Konomi
//--------------------------------------------------------------------------
// Include file for OS/2 functions
//==========================================================================
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
#ifndef ___OS2_H___
#define ___OS2_H___

//#include	<windows.h>			//[NSV3 Porting]

typedef unsigned long  APIRET;
typedef unsigned short APIRET16;
typedef unsigned long  APIRET32;

typedef unsigned short   SHANDLE;
typedef unsigned long    LHANDLE;
typedef unsigned int     UNIT;

#define NULLHANDLE    ( (LHANDLE) 0)
#define NULLSHANDLE   ( (SHANDLE) 0)

/* unsigned long  -> void *	96-06-14 */
typedef	unsigned long HPIPE;

typedef LHANDLE	HAB;       /* HAB		*/
typedef LHANDLE HMQ;       /* hmq */
typedef LHANDLE *PHMQ;


typedef LHANDLE PID;            /* pid  */
typedef LHANDLE TID;            /* tid  */
typedef PID *PPID;
typedef TID *PTID;

typedef VOID *MRESULT;   /* mres  */
typedef VOID *MPARAM;    /* mp    */

/* BSEMEMF.H からやってきた	*/
#define PAG_READ          0x00000001U      /* read access					*/
#define PAG_WRITE         0x00000002U      /* write access					*/
#define PAG_EXECUTE       0x00000004U      /* execute access				*/
#define PAG_GUARD         0x00000008U      /* guard protection				*/
#define PAG_DEFAULT       0x00000400U      /* default (initial) access		*/
/* Commit					*/
#define PAG_COMMIT        0x00000010U      /* commit storage				*/
#define PAG_DECOMMIT      0x00000020U      /* decommit storage				*/
/* Allocation attributes	*/
#define OBJ_TILE          0x00000040U      /* tile object					*/
#define OBJ_PROTECTED     0x00000080U      /* protect object
                                            NOTE: This flag is NOT available
                                            at the api level 				*/
#define OBJ_GETTABLE      0x00000100U      /* gettable by other processes	*/
#define OBJ_GIVEABLE      0x00000200U      /* giveable to other processes	*/


typedef struct _DDEINIT    /* ddei */
{
	ULONG   cb;         /* sizeof(DDEINIT) */
	PSZ     pszAppName;
	PSZ     pszTopic;
	ULONG   offConvContext;
} DDEINIT;
typedef DDEINIT *PDDEINIT;

typedef struct _DDESTRUCT    /* dde */
{
	ULONG   cbData;
	USHORT  fsStatus;
	USHORT  usFormat;
	USHORT  offszItemName;
	USHORT  offabData;
} DDESTRUCT;
typedef DDESTRUCT *PDDESTRUCT;

/* From bsedos.h	*/

#define EXIT_THREAD        0
#define EXIT_PROCESS       1

#define DC_SEM_SHARED   0x01   /* DosCreateMutex, DosCreateEvent, and     */

#define SEM_INDEFINITE_WAIT     -1L
#define SEM_IMMEDIATE_RETURN     0L

typedef PVOID  *PPVOID;

   typedef struct _DATETIME      /* date */
   {
      UCHAR   hours;
      UCHAR   minutes;
      UCHAR   seconds;
      UCHAR   hundredths;
      UCHAR   day;
      UCHAR   month;
      USHORT  year;
      SHORT   timezone;
      UCHAR   weekday;
   } DATETIME;
   typedef DATETIME *PDATETIME;

#ifndef __HEV__            /* INCL_SEMAPHORE may also define HEV */
#define __HEV__
      typedef  HANDLE    HEV;             /* hev */
      typedef  HEV      *PHEV;
#endif

   typedef  HANDLE    HMTX;            /* hmtx */
   typedef  HANDLE    HMUX;            /* hmux */

   /* Priority deltas */

   #define PRTYD_MINIMUM     -31
   #define PRTYD_MAXIMUM      31


/* From os2def.h	*/
/* NOINC */
#define BOOL32    BOOL
#define PBOOL32   PBOOL
#define SHORT1FROMMP(mp)           ((USHORT)(ULONG)(mp))
#define SHORT2FROMMP(mp)           ((USHORT)((ULONG)mp >> 16))


/* From bseerr.h	*/
#ifndef ERROR_TIMEOUT
	#define ERROR_TIMEOUT   640     /* MSG%none */
#endif
#define ERROR_INTERRUPT 95      /* MSG%none */


/* From pmwin.h	*/
#define DDEPM_RETRY     0x00000001L
#define DDEPM_NOFREE    0x00000002L

#define MPFROMSHORT(s)			((WPARAM)(USHORT)(s))
#define HLOCALFROMMP(mp)		((HLOCAL)(mp))
#define PVOIDFROMMP(mp)			((VOID *)(mp))
#define MPFROMHLOCAL(hl)		((WPARAM)(HLOCAL)(hl))
#define MPFROM2SHORT(s1, s2)	((MPARAM)MAKELONG(s1, s2))
#define HWNDFROMMP(mp)			((HWND)(mp))

#define DDES_PSZITEMNAME(pddes)		\
		(((PSZ)pddes) + ((PDDESTRUCT)pddes)->offszItemName)
#define DDES_PABDATA(pddes)			\
		(((PBYTE)pddes) + ((PDDESTRUCT)pddes)->offabData)
#define DDEI_PCONVCONTEXT(pddei)	\
		((PCONVCONTEXT)((PBYTE)pddei + pddei->offConvContext))
      
#define	_Optlink	WINAPI			/* 96-08-17 DLL call from VB	*/

typedef struct _QMSG    /* qmsg */
   {
      HWND    hwnd;
      ULONG   msg;
      MPARAM  mp1;
      MPARAM  mp2;
      ULONG   time;
      POINTL  ptl;
      ULONG   reserved;
} QMSG;
typedef QMSG *PQMSG;

typedef	unsigned int HSEM;
typedef	unsigned int HTIMER;
typedef	unsigned int *	PHTIMER;

typedef VOID FNEXITLIST(ULONG);
typedef FNEXITLIST *PFNEXITLIST;

#define	DCWW_WAIT	0
#define	DCWW_NOWAIT	1

typedef int (_PFN)  ();
typedef _PFN    *PFN;

extern BOOL fWin95Mode;		/* Windows95 or NT mode */

/**** prottype definitions ****/
#ifdef __cplusplus
extern "C" {
#endif

VOID	DosCheckWinType(VOID);
APIRET	DosRead(HFILE FileHandle,PVOID pBufferArea,ULONG ulBufferLength,PULONG	pByteRead);
APIRET	DosWrite(HFILE FileHandle,PVOID	pBufferArea,ULONG ulBufferLength,PULONG	pByteRead);
APIRET	DosClose(HFILE	FileHandle);
APIRET	DosReadNp(HFILE	FileHandle,PVOID pBufferArea,ULONG ulBufferLength,PULONG pByteRead);
APIRET	DosWriteNp(HFILE FileHandle,PVOID pBufferArea,ULONG	ulBufferLength,PULONG pByteRead);
APIRET	DosGetDateTime(PDATETIME ppPDateTime);
APIRET	DosSetDateTime(PDATETIME ppPDateTime);
VOID	DosExit(ULONG ulActionCode, ULONG ulResultCode);
APIRET	DosBeep(ULONG ulFrequency, ULONG ulDuration);
APIRET	DosSleep(ULONG ulTimeInterval);
APIRET	DosAllocSharedMem(PPVOID ppBaseAddress, PSZ pszName, ULONG ulObjectSize, ULONG ulFlags, HANDLE *hFileMap);
APIRET	DosGetNamedSharedMem(PPVOID ppBaseAddress, PSZ pszSharedMemName, ULONG ulAttributeFlags, HANDLE *hFileMap);
APIRET	DosAllocMem(PPVOID ppBaseAddress, ULONG ulObjectSize, ULONG ulAllocationFlags);
APIRET	DosFreeMem(PPVOID ppBaseAddress);
APIRET	DosFreeSharedMem(PPVOID ppBaseAddress, HANDLE hFileMap);
APIRET	DosCreateEventSem(PSZ pszName, HEV *phev, ULONG ulflattr, BOOL32 f32fState);
APIRET	DosOpenEventSem(PSZ pszName, HEV *phev);
APIRET	DosCloseEventSem(HEV hev);
APIRET	DosResetEventSem(HEV hev, PULONG ppulPostCt);
APIRET	DosPostEventSem(HEV hev);
APIRET	DosWaitEventSem(HEV hev, ULONG ulTimeout);
APIRET	DosCreateMutexSem(PSZ pszName, HMTX *phmtx, ULONG ulflattr, BOOL32 f32fState);
APIRET	DosOpenMutexSem(PSZ pszName, HMTX *phmtx);
APIRET	DosCloseMutexSem(HMTX hmtx);
APIRET	DosReleaseMutexSem(HMTX hmtx);
APIRET	DosRequestMutexSem(HMTX hmtx, ULONG ulTimeout);
APIRET	DosEnterCritSec(void);
APIRET	DosExitCritSec(void);
BOOL	WinDdePostMsg(HWND hwndTo, HWND hwndFrom, USHORT usMsgId, PDDESTRUCT pData, ULONG ulOption);
BOOL	WinPostMsg(HWND hwnd, USHORT usMsgId, MPARAM mpParam1, MPARAM mpParam2);
BOOL	WinGetMsg(HAB hab, PQMSG pqmsg, HWND hwndFilter, ULONG uFirst, ULONG uLast );
APIRET	DosStartTimer(ULONG ulTimeInterval, HSEM hsemSemHandle, PHTIMER ppHandle);
APIRET	DosStopTimer(HTIMER hTimerHandle);
APIRET	DosExitList(ULONG ulFunctionOrder, PFNEXITLIST ppRtnAddress);
APIRET	DosWaitThread(PTID ppThread, ULONG ulWaitOption);

ULONG w95CreateNPipe(PSZ pszFileName,HPIPE *hpipeHandle,ULONG ulOpenMode,ULONG ulPipeMode,ULONG ulOutBufSize,ULONG ulInBufSize,ULONG ulTimeOut);
ULONG w95ConnectNPipe(HPIPE hpipeHandle);
ULONG w95CloseNPipe(HPIPE hpipeHandle);
ULONG w95OpenNPipe(PSZ pszFileName,HPIPE *hpipeHandle,ULONG *ulActionTaken,ULONG ulFileSize,ULONG ulFileAttribute,ULONG ulOpenFlag,ULONG ulOpenMode,PVOID pEABuf);
ULONG w95ReadNPipe(HPIPE hpipeHandle,PVOID pBufferArea,ULONG ulBufferLength,ULONG *ulBytesRead);
ULONG w95WriteNPipe(HPIPE hpipeHandle,PVOID pBufferArea,ULONG ulBufferLength,ULONG *ulBytesWritten);

#ifdef __cplusplus
}
#endif

#endif //___OS2_H___
