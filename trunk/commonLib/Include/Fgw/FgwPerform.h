/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifndef _Fgw_perform_h_
#define _Fgw_perform_h_

#pragma message(__FILE__)

#include <time.h>	//for realtime clock
#include <Fgw/FgwGenericType.h>

#ifdef __cplusplus
extern "C" {
#endif

//==================================================
// PERFORMANCE COUNTER
//
extern struct timespec gStartTime, gStopTime;

//-----------------------------------
int FgwPerform_startTimer();

//-----------------------------------
int FgwPerform_stopTimer();

//-----------------------------------
double FgwPerform_calculate();
double FgwPerform_calculateEx(
	struct timespec* startTime,
	struct timespec* stopTime
	);
//-----------------------------------
int FgwPerform_getLocalTimeString(
	char* timeString,
	DWORD timeStringSize,
	char* milisecSeparator
	);
//==================================================
#ifdef __cplusplus
};
#endif

#endif //_Fgw_perform_h_
