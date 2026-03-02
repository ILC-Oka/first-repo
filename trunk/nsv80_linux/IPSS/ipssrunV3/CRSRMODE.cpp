// ============================================================================
// @(h) CRSRMODE.cpp

//	
//	INTAPANEL カーソルモード切り替え
//	

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#ifndef _LINUX
// MODULE   : PNLSetCursorMode
// ABSTRACT : カーソルモードセット／リセット
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLSetCursorMode(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, WORD wMode)
{
	WORD wChanged = 0;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int nPC = 0;
	
	if ( pprwGlobal == NULL )
		return;
	pprgGlobal = pprwGlobal->getrunglobal();
	
	//	チェック
	if ( wMode == TRUE )
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_CURSOR_MODE, 
										MF_BYCOMMAND | MFS_CHECKED);
	else
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_CURSOR_MODE, 
										MF_BYCOMMAND | MFS_UNCHECKED);
	
	//	現在のカーソルモードを共有メモリに通知
	if ( PNLSetCB(pprgGlobal, 
			pprgGlobal->getprojectdata()->pnlSystem.lCB + PANEL_SYSCB_CURCOROUT, 
			wMode, nPC) == -1 )
		return;
	
	//	カーソルモードを変更する
	if ( wMode != pprgGlobal->getcursormode() )
		wChanged = 1;
	pprgGlobal->setcursormode(wMode);
	
	//	変更があった
	if ( wChanged == 1 )
	{
		//	カーソルモードでなくなった
		if ( pprgGlobal->getcursormode() == 0 )
		{
			int nWcnt;
			for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
				if(pprgGlobal->getchildrunwindow(nWcnt) != NULL){
					pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
					if ( pprwGlobal->getoninput() == 0 )	//	現在カーソルを持っていない
						continue;
					if ( pprwGlobal->getcursor() == NULL )
						continue;							//	カーソル非表示
					//	入力をキャンセル
					pprwGlobal->getcursor()->nInput = 0;  //  1:入力中(ラン)
					pprgGlobal->setcursormode(1);		//	消去のため一旦セット
					PNLStringEnter(pprwGlobal, CANCEL_EVENT);
					pprgGlobal->setcursormode(0);		//	再度リセット
				}
			}
		}
		
		//	カーソルモードになったときは特に何もしない
	}
}
#endif



#ifndef _LINUX
// MODULE   : PNLChangeCursorMode
// ABSTRACT : カーソルモード切り替え(トグル)
// FUNCTION : none
// NOTE     : none
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLChangeCursorMode(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	if ( pprwGlobal == NULL )
		return;
	pprgGlobal = pprwGlobal->getrunglobal();
	
	if ( pprgGlobal->getcursormode() == 0 )
	{
		//	現在0なので1にする
		PNLSetCursorMode(hWnd, pprwGlobal, 1);
	}
	else
	{
		//	現在1なので0にする
		PNLSetCursorMode(hWnd, pprwGlobal, 0);
	}
}
#endif
