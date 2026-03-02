// @(h) GetForegroundWindow.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetForegroundWindow
//  The GetForegroundWindow function returns the handle of the foreground window
//  (the window with which the user is currently working). The system ass  igns 
//  a slightly higher priority to the thread that creates the foreground window 
//  than it does to other threads. 
//===========================================================================
#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;
//=========================================================
// [NSV3 Porting] <used for Popup window display control>
//=========================================================
#ifdef _LINUX
bool btn_release = false;
#endif/*_LINUX*/
//---------------------------------------------------------------------------
//Parameters
//	This function has no parameters. 
//Return Values
//	The return value is the handle of the foreground window. 
//---------------------------------------------------------------------------
#ifdef _LINUX
HWND GetForegroundWindow(VOID)
{
//	using xw::Window;

	::Window currWindow = 0;
	int revert_to_return = -1;
	HWND rootHwnd = wincmn->getroot_hwnd();

	rootHwnd->win.GetFocus(&currWindow, &revert_to_return);

	for(int i=0; i < wincmn->getchild_wc_cnt(); i++)
	{
		if( wincmn->getChild_Dataaddr(i)->child_hwnd != NULL ){
			if (wincmn->getChild_Dataaddr(i)->child_hwnd->win.get() == currWindow)
				return wincmn->getChild_Dataaddr(i)->child_hwnd;
		}
	}
	return((HWND)NULL);
	
}

#else

HWND GetForegroundWindow(VOID)
{
	for(int i=0; i < wincmn->getchild_wc_cnt(); i++)
	{
		if( wincmn->getChild_Dataaddr(i)->child_hwnd != NULL ){
			wincmn->getChild_Dataaddr(i)->child_hwnd->win.RaiseWindow();
			wincmn->getChild_Dataaddr(i)->child_hwnd->win.MapWindow();
		}
	}
	return((HWND)NULL);

}

#endif
//=========================================================
// [NSV3 Porting] <used for Popup window display control>
//=========================================================

#ifdef _LINUX

BOOL SetForegroundWindow(HWND hWnd)
{
	using xw::Display;
	using xw::Window;

	if(!btn_release)
	{
		if( !hWnd->win.RaiseWindow() )
		{
			return FALSE;
		}
		hWnd->win.SetFocus();
	}
	btn_release = false;

	return(TRUE);
}

#else
BOOL SetForegroundWindow(HWND hWnd)
{
	Window win = hWnd->win;
	if( !win.RaiseWindow() )
	{
		return FALSE;
	}
	
	return(TRUE);
}
#endif/*_LINUX*/
