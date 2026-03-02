// @(h) SendDlgItemMessageW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// SendDlgItemMessage 
//	The function sends a message to the specified control in a dialog box. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//Parameters
//	hDlg			handle of dialog box 
//	nIDDlgItem		identifier of control 
//	Msg				message to send 
//	wParam			first message parameter 
//	lParam			second message parameter 
//Return Values
//	The return value specifies the result of the message processing and 
//	depends on the message sent. 
//---------------------------------------------------------------------------
LONG	SendDlgItemMessageW(HWND hDlg, int nIDDlgItem, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	return( 0L );
}
