// ============================================================================
// @(h) Captn.cpp

//	
//	INTAPANEL キャプションモード切り替え
//	

#ifdef _OS9000 //機能制限[植田]
#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


// MODULE   : PNLSetCaptionMode
// ABSTRACT : キャプションモードセット／リセット
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLSetCaption(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, WORD wMode)
{
	WORD wChanged = 0;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int nPC = 0;
	static ULONG ul = 0;
	
	if ( pprwGlobal == NULL )
		return;
	pprgGlobal = pprwGlobal->getrunglobal();
	
	//	チェック
	if ( wMode == TRUE )
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_CAPTION_MODE, 
										MF_BYCOMMAND | MFS_CHECKED);
	else
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_CAPTION_MODE, 
										MF_BYCOMMAND | MFS_UNCHECKED);
	
	//	現在のCAPTIONモードを共有メモリに通知
	if ( PNLSetCB(pprgGlobal, 
		pprgGlobal->getprojectdata()->pnlSystem.lCB + PANEL_SYSCB_CAPTIONOUT, 
		wMode, nPC) == -1 )
		return;
	
	ul++;
	if ( ul >= 5 )
		ul=0;
	
	//	キャプションモードを変更する
	if ( wMode != pprgGlobal->getcaption() )
		wChanged = 1;
	pprgGlobal->setcaption(wMode);
	
	//	変更があった
	if ( wChanged == 1 )
	{
		int nWcnt;
		for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
			if(pprgGlobal->getchildrunwindow(nWcnt) != NULL){
				//	再描画要求
				InvalidateRect(pprgGlobal->getchildrunwindow(nWcnt)->getwnd(), NULL, TRUE);
#ifndef	 _LINUX
				SendMessage(pprgGlobal->getchildrunwindow(nWcnt)->hWnd, WM_PAINT, 0, 0);
#endif//!_OS9000
			}
		}
	}
}



#ifndef	 _LINUX
// MODULE   : PNLChangeCaptionMode
// ABSTRACT : カーソルモード切り替え(トグル)
// FUNCTION : none
// NOTE     : none
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLChangeCaptionMode(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	if ( pprwGlobal == NULL )
		return;
	pprgGlobal = pprwGlobal->getrunglobal();
	
	if ( pprgGlobal->getcaption() == 0 )
	{
		//	現在0なので1にする
		PNLSetCaption(hWnd, pprwGlobal, 1);
	}
	else
	{
		//	現在1なので0にする
		PNLSetCaption(hWnd, pprwGlobal, 0);
	}
}
#endif
#endif
