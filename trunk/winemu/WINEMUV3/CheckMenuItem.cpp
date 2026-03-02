// @(h) CheckMenuItem.c 
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// CheckMenuItem 
//	The function sets the state of the specified menu item's check mark
//	attribute to either checked or unchecked. 
//===========================================================================
#include "runv3commoninclude.h"
//#include "FgwGenericType.h"
//#include "run_global.h"
//#include "utl_win.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	HMENU hmenu		handle to menu 
//	uIDCheckItem	menu item to check or uncheck 
//	uCheck			menu item flags 
//Return Values
//	The return value specifies the previous state of the menu item
//	(either MF_CHECKED or MF_UNCHECKED).
//	If the menu item does not exist, the return value is 0xFFFFFFFF. 
//---------------------------------------------------------------------------
DWORD	CheckMenuItem(HMENU hmenu, UINT uIDCheckItem, UINT uCheck)
{
	return( 0 );
}

