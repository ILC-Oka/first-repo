// @(h) CreatePopupMenu.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// CreatePopupMenu 
//	The function creates a drop-down menu, submenu, or shortcut menu.
//	The menu is initially empty. You can insert or append menu items by using
//	the InsertMenuItem function. You can also use the InsertMenu function to
//	insert menu items and the AppendMenu function to append menu items. 
//===========================================================================

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//Parameters
//	This function has no parameters. 
//Return Values
//	If the function succeeds, the return value is the handle to the newly
//	created menu. If the function fails, the return value is NULL. 
//---------------------------------------------------------------------------
#if 0 /* TrackPopupMenu.c へ移動 */
HMENU	CreatePopupMenu(VOID)
{
	return( (HMENU)NULL );
}
#endif
