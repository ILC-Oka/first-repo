// @(h) GetClipBox.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetClipBox 
//	The function retrieves the dimensions of the tightest bounding rectangle 
//	that can be drawn around the current visible area on the device. 
//	The visible area is defined by the current clipping region or clip path, 
//	as well as any overlapping windows. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hdc			handle of the device context 
//	lprc		address of structure with rectangle 
//Return Values
//	If the function succeeds, the return value specifies the clipping box's 
//	complexity and can be any one of the following values: 
//	Value				Meaning 
//	NULLREGION			Region is empty.
//	SIMPLEREGION		Region is a single rectangle. 
//	COMPLEXREGION		Region is more than one rectangle. 
//	ERROR				An error occurred. 
//---------------------------------------------------------------------------
/* XXX */
int	GetClipBox(HDC hdc, LPRECT lprc)
{
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}
