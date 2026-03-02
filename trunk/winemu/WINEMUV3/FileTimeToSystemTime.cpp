// @(h) FileTimeToSystemTime.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: T. Shimizu (1999/09/29)
//===========================================================================
// FileTimeToSystemTimeal 
//	The function timeconverts a TIMESTAMP to system time format. 
//===========================================================================

#include "runv3commoninclude.h"
//#include <time.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	lptstmp				INTACORE for OS-9 TIMESTAMP structure
//	lpSystemTime		address of system time structure 
//Return Values
//	This function return TRUE. 
//---------------------------------------------------------------------------
BOOL FileTimeToSystemTime( TIMESTAMP * lptstmp, LPSYSTEMTIME lpSystemTime)
{	
	struct tm *	gmt;
//
	ASSERT((lptstmp != NULL) && (lpSystemTime != NULL));
//
//	/* ﾛｰｶﾙﾀｲﾑに変換 */
	gmt = localtime( &lptstmp->time );
//
//	/* ｼｽﾃﾑﾀｲﾑに変換 */
	lpSystemTime->wYear         = ((gmt->tm_year >= 90)? (1900+gmt->tm_year):
														 (2000+gmt->tm_year));
	lpSystemTime->wMonth        = gmt->tm_mon+1;
	lpSystemTime->wDayOfWeek    = gmt->tm_wday;
	lpSystemTime->wDay          = gmt->tm_mday;
	lpSystemTime->wHour         = gmt->tm_hour;
	lpSystemTime->wMinute       = gmt->tm_min;
	lpSystemTime->wSecond       = gmt->tm_sec;
	lpSystemTime->wMilliseconds = ((DWORD)lptstmp->tick&0xFFFF)*CLOCKS_PER_SEC/1000;

	return(TRUE);
}


LONG CompareFileTime( TIMESTAMP * t1, TIMESTAMP * t2 )
{
	ASSERT((t1 != NULL) && (t2 != NULL));

	if ( t1->time > t2->time ) return( 1 );
	if ( t1->time < t2->time ) return( -1 );
	if ( t1->time == t2->time ){
		if ( t1->tick > t2->tick ) return( 1 );
		if ( t1->tick < t2->tick ) return( -1 );
	}
	return( 0 );
}
