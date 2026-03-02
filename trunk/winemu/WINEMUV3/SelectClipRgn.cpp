// @(h) SelectClipRgn.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SelectClipRgn 
//	The function selects a region as the current clipping region for the 
//	specified device context. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hdc			handle of device context 
//	hrgn		handle of region to be selected 
//Return Values
//	If the function succeeds, the return value specifies the region's 
//	complexity and can be any one of the following values: 
//
//	 Value			Meaning 
//	 NULLREGION 	Region is empty. 
//	 SIMPLEREGION	Region is a single rectangle. 
//	 COMPLEXREGION	Region is more than one rectangle. 
//	 ERROR			An error occurred. (The previous clipping region is unaffected.) 
//---------------------------------------------------------------------------
int	SelectClipRgn(HDC hdc, HRGN hrgn)
{
	return( NULLREGION );
}

