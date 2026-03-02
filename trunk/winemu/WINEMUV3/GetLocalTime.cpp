// @(h) GetLocalTime.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetLocalTime 
//	The function retrieves the current local date and time. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	lpSystemTime		address of system time structure 
//Return Values
//	This function does not return a value. 
//---------------------------------------------------------------------------
VOID	GetLocalTime(LPSYSTEMTIME lpSystemTime)
{
	if( !lpSystemTime )
	{
		ASSERT(0);
		return;	
	}

	// ｼｽﾃﾑ時計を取得
	struct timeval val;
	if( 0 != gettimeofday( &val, NULL ) )
	{
		ASSERT(0);
		return;	
	}
	
	// ﾛｰｶﾙﾀｲﾑに変換
	struct tm *	gmt;
	gmt = localtime( &(val.tv_sec) );

	lpSystemTime->wYear         = gmt->tm_year+1900;
	lpSystemTime->wMonth        = gmt->tm_mon+1;
	lpSystemTime->wDayOfWeek    = gmt->tm_wday;
	lpSystemTime->wDay          = gmt->tm_mday;
	lpSystemTime->wHour         = gmt->tm_hour;
	lpSystemTime->wMinute       = gmt->tm_min;
	lpSystemTime->wSecond       = gmt->tm_sec;
	lpSystemTime->wMilliseconds = 0;

	return;
}
