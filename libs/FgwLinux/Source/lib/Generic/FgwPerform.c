/*
 *	(c) Copyright OMRON Corporation 1998,1999-2001
 *		All Rights Reserved
 */
#include <stdlib.h>
#include <stdio.h>

#include <Fgw/FgwGenericType.h>
#include "FgwPerform.h"

//==================================================
// PERFORMANCE COUNTER
//
struct timespec gStartTime, gStopTime;
#define BILLION  1000000000L

//-----------------------------------
int FgwPerform_startTimer()
{
	//get current time
	return clock_gettime(CLOCK_REALTIME, &gStartTime);
}
//-----------------------------------
int FgwPerform_stopTimer()
{
	//get current time
	return clock_gettime(CLOCK_REALTIME, &gStopTime);
}
//-----------------------------------
double FgwPerform_calculate()
{
	return FgwPerform_calculateEx( &gStartTime, &gStopTime );
}
//-----------------------------------
double FgwPerform_calculateEx(
	struct timespec* startTime,
	struct timespec* stopTime
	)
{
	double accumTime;

	double tempAccum = stopTime->tv_nsec - startTime->tv_nsec;
	tempAccum /= BILLION;
	accumTime = ( stopTime->tv_sec - startTime->tv_sec ) + tempAccum;

	return accumTime;
} 
//-----------------------------------
int FgwPerform_getLocalTimeString(
	char* timeString,
	DWORD timeStringSize,
	char* milisecSeparator
	)
{
	struct timespec timespec;
	struct tm	*ptm;
	int ret;

	clock_gettime(CLOCK_REALTIME, &timespec);
	ptm = localtime(&timespec.tv_sec);
	ret = snprintf(
			timeString,
			timeStringSize,
			"%04d-%02d-%02d %02d:%02d:%02d%s%03ld",
			ptm->tm_year+1900,
			ptm->tm_mon+1,
			ptm->tm_mday,
			ptm->tm_hour,
			ptm->tm_min,
			ptm->tm_sec,
			(milisecSeparator!=NULL)?milisecSeparator:".",
			timespec.tv_nsec/(1000*1000)
			);

	return ret;
}
//==================================================
