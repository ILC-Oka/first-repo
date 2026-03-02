// @(h) SetLocalTime.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SetLocalTime 
//	The function set the current local date and time. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	lpSystemTime		address of system time structure 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//---------------------------------------------------------------------------
BOOL	SetLocalTime( CONST SYSTEMTIME *lpSystemTime )
{
	if( !lpSystemTime )
	{
		ASSERT(0);
		return FALSE;
	}
	
	struct tm 	gmt;
	gmt.tm_year = lpSystemTime->wYear - 1900;
	gmt.tm_mon  = lpSystemTime->wMonth - 1;
	gmt.tm_wday = 0;
	gmt.tm_mday = lpSystemTime->wDay;
	gmt.tm_hour = lpSystemTime->wHour;
	gmt.tm_min  = lpSystemTime->wMinute;
	gmt.tm_sec  = lpSystemTime->wSecond;
#ifdef NB_V1
	// HMIIMP-2409 システムメニュー対応
	// DSTの指定が抜けていたので追加
	// 以下、確認。（いずれも tm_isdst = 0)
	// (NS-V3)
	// bcdtotimet関数（trunk/FINSAPT/cpp/FINSAP_MPR.cpp）
	// (NS-V2)
	// _hw_ck_rtc関数(HWtest/API/hw_ck_rtc.c)
	// main関数(timeadj_nsj/timeadjnsj.c)
	gmt.tm_isdst = 0;
#endif

	// ﾛｰｶﾙﾀｲﾑに変換
	time_t time;
	time = mktime( &gmt );
	if ( time == -1 ) return(FALSE);// 00/08/30

	// ｼｽﾃﾑ時計を取得
	struct timeval val;
	val.tv_sec = time;
	val.tv_usec = 0;
	int res = settimeofday( &val, NULL );
	if( 0 != res )
	{
		ASSERT(0);
		return FALSE;	
	}
//=========================================================================
//[NSV3 Porting] system call to register system time to RTC hardware clock
//=========================================================================
#ifdef _LINUX
	system("ln -s /bin/busybox.nosuid /sbin/hwclock");		//[NSV3 Porting] creating link for hwclock
	system("hwclock --systohc");
	system("rm -rf /sbin/hwclock");							//[NSV3 Porting] removing link 
    sync();
#endif
	
	return TRUE;
}
