// @(h) GetWindowRect.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// GetWindowRect 
//	The function retrieves the dimensions of the bounding rectangle of the 
//	specified window. The dimensions are given in screen coordinates that are 
//	relative to the upper-left corner of the screen. 
//===========================================================================
#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of window 
//	lpRect		address of structure for window coordinates 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. To get extended error 
//	information, call GetLastError. 
//---------------------------------------------------------------------------
BOOL	GetWindowRect(HWND hWnd, LPRECT lpRect)
{
	using xw::Display;
	using xw::Window;
	
	// �ȉ��A�q�E�B���h�E�𐶐����邽�߂̎b�菈��
	Display& display = Display::GetDefault();
	Window win = display.DefRootWindow();
	
	// �X�e�[�^�X�擾
	// "win"��"hWnd->now_win"�ɂ���\��
	XWindowAttributes attr;
	if( hWnd->win.GetWindowAttributes( &attr ) == false )		// [NSV3 Porting]: Using hWnd window handle
	{
		return FALSE;
	}

	lpRect->left  = attr.x;
	lpRect->right = attr.x + attr.width;
	lpRect->top   = attr.y;
	lpRect->bottom= attr.y + attr.height;
	
	return( TRUE );
}



