// @(h) GetKeyState.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetKeyState 
//	The function retrieves the status of the specified virtual key. 
//	The status specifies whether the key is up, down, or toggled (on, off - 
//	alternating each time the key is pressed). 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	nVirtKey			virtual-key code 
//Return Values
//	If the function succeeds, the return value specifies the status of the 
//	given virtual key. If the high-order bit is 1, the key is down; otherwise, 
//	it is up. If the low-order bit is 1, the key is toggled. A key, such as 
//	the CAPS LOCK key, is toggled if it is turned on. The key is off and 
//	untoggled if the low-order bit is 0. A toggle key痴 indicator light (if 
//	any) on the keyboard will be on when the key is toggled, and off when the 
//	key is untoggled. 
//---------------------------------------------------------------------------
SHORT	GetKeyState(int nVirtKey)
{
	return( 0x0000 );
}
