// @(h) WaitForSingleObject.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
//	The WaitForSingleObject function returns when one of the following occurs: 
//		*The specified object is in the signaled state. 
//		*The time-out interval elapses. 
//===========================================================================

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hHandle				handle of object to wait for 
//	dwMilliseconds		time-out interval in milliseconds 
//Return Values
//	If the function succeeds, the return value indicates the event that caused 
//	the function to return. 
//	If the function fails, the return value is WAIT_FAILED. 
//	To get extended error information, call GetLastError. 
//	The return value on success is one of the following values: 
//
//	 Value				Meaning 
//	 WAIT_ABANDONED		The specified object is a mutex object that was not 
//						released by the thread that owned the mutex object 
//						before the owning thread terminated. Ownership of 
//						the mutex object is granted to the calling thread, 
//						and the mutex is set to nonsignaled. 
//	WAIT_OBJECT_0		The state of the specified object is signaled. 
//	WAIT_TIMEOUT 		The time-out interval elapsed, and the object's state 
//						is nonsignaled. 
//---------------------------------------------------------------------------
DWORD	WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds)
{
	return( 0 );
}
