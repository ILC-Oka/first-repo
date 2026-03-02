// @(h) EnableMenuItem.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
//	EnableMenuItem
//	The function enables, disables, or grays the specified menu item. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	hMenu			handle to menu 
//	uIDEnableItem	menu item to enable, disable, or gray 
//	uEnable			menu item flags 
//Return Values
//	The return value specifies the previous state of the menu item 
//	(it is either MF_DISABLED, MF_ENABLED, or MF_GRAYED). 
//	If the menu item does not exist, the return value is 0xFFFFFFFF. 
//---------------------------------------------------------------------------
BOOL	EnableMenuItem(HMENU hMenu, UINT uIDEnableItem, UINT uEnable)
{
	return( TRUE );
}
