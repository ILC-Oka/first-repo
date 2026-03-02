/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
//------------------------------------------------------
#ifndef _FgwTimer_h_
#define _FgwTimer_h_
//------------------------------------------------------
#ifndef _LINUX
#include <Fgw/FgwGenericType.h>
#else //_LINUX
#include <Fgw/FgwGenericType.h>
#endif //_LINUX

#include <time.h>
#include <signal.h>
#ifdef cFgwPlatform_Linux
typedef __sighandler_t  __sig_func;
#endif //ifdef cFgwPlatform_Linux


//------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif

#pragma message(__FILE__)

//#pragma pack(1)
//------------------------------------------------------
typedef struct {
	timer_t timerId;
	struct itimerspec spec;
	__sig_func handler;
	__sig_func prevHandler;
} tFgwTimerObj, *pFgwTimerObj;
//------------------------------------------------------
pFgwTimerObj FgwTimer_new();
void FgwTimer_delete(
	pFgwTimerObj timerObj
	);
BOOL FgwTimer_setSignalHandler(
	pFgwTimerObj timerObj,
	__sig_func handler
	);
EXPORT BOOL FgwTimer_resetAlarm(
	pFgwTimerObj timerObj
	);
EXPORT BOOL FgwTimer_setAlarm(
	pFgwTimerObj timerObj,
	DWORD milisecond
	);

//------------------------------------------------------
//#pragma pack()

#ifdef __cplusplus
};
#endif

//------------------------------------------------------
#endif //_FgwTimer_h_
//------------------------------------------------------
