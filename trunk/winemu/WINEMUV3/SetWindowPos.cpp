// @(h) SetWindowPos.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SetWindowPos
//	The function sets the window origin of the device context by using the 
//	specified coordinates. 
//===========================================================================
#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//---------------------------------------------------------------------------
BOOL	SetWindowPos( HWND hWnd, HWND hWndInsertAfter , int X, int Y, int cx, int cy, UINT uFlags)
{
	if(hWnd == NULL) return(FALSE);
	
	using xw::Display;
	using xw::Window;
	
	// "win"��"hWnd->win"�֕ύX���܂�
	Window win = Display::GetDefault().DefRootWindow();

	if(!(uFlags & SWP_NOMOVE))
	{
		// ﾍﾞｰｽｳｨﾝﾄﾞｳから指定ｳｨﾝﾄﾞｳがはみ出さないように仕様変更
	::XWindowAttributes attr;
	hWnd->win.GetWindowAttributes( &attr );					// [NSV3 Porting]: Using hWnd window handle
		
		if ( X >= 0 )
		{
		if( (X+attr.width) > GetSystemMetrics(SM_CXSCREEN) ) {
			X = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-attr.width);
			if (X < 0 ) X = 0;	/* 2001.06.30 座標がﾏｲﾅｽになった場合、0原点にする */
		}
		}
		else
		{
			X = 0;	/* 2001.07.02 座標がﾏｲﾅｽになった場合、0原点にする */
		}
		
		
		if ( Y >= 0 )
		{
		if( (Y+attr.height) > GetSystemMetrics(SM_CYSCREEN) ) {
			Y = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-attr.height);
			if (Y < 0 ) Y = 0;	/* 2001.06.30 座標がﾏｲﾅｽになった場合、0原点にする */
		}
		}
		else
		{
			Y = 0;	/* 2001.07.02 座標がﾏｲﾅｽになった場合、0原点にする */
		}
				
		hWnd->win.MoveWindow( X, Y );						// [NSV3 Porting]: Using hWnd window handle
	}
	
	if( !(uFlags & SWP_NOSIZE) )
	{
		// �����̃P�[�X�͂��Ȃ��͂�
		ASSERT(0);
	}
	
	if(!(uFlags & SWP_NOZORDER))
	{
		if(hWndInsertAfter == HWND_TOP)
		{
			win.RaiseWindow();
		}
		else if(hWndInsertAfter == HWND_BOTTOM)
		{
			win.LowerWindow();
		}
		else if(hWndInsertAfter == HWND_TOPMOST || hWndInsertAfter == HWND_NOTOPMOST)
		{
			return(FALSE);
		}
		else
		{
			// Xlib�ł͒P��֐��ł͏o���Ȃ��̂ŁA��荇���������͍l���Ȃ� 
			// win_restack_win(hWnd->win,WIN_BACK_OF,hWndInsertAfter->win);
		}
	}
	return( TRUE );
}

