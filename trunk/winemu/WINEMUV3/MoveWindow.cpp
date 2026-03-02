// @(h) MoveWindow.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// MoveWindow 
//	The function changes the position and dimensions of the specified window. 
//	For a top-level window, the position and dimensions are relative to the 
//	upper-left corner of the screen. For a child window, they are relative to 
//	the upper-left corner of the parent window痴 client area. 
//===========================================================================
#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of window 
//	X			horizontal position 
//	Y			vertical position 
//	nWidth		width 
//	nHeight		height 
//	bRepaint	repaint flag 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//---------------------------------------------------------------------------
BOOL	MoveWindow(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint)
{
	using xw::Display;
	using xw::Window;
		
	// "win"を"hWnd->win"へ変更する予定
	Window win = Display::GetDefault().DefRootWindow();
	win.MoveWindow( X, Y ); 
	
	return( TRUE );
}
 
