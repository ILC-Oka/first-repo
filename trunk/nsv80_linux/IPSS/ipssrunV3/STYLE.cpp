// ============================================================================
// @(h) STYLE.cpp

//	
//	画面スタイル変更
//	

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// MODULE   : PNLSetWindowStyle
// ABSTRACT : フレームウィンドウスタイルを変更する
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLSetWindowStyle(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	ULONG ul;
	RECT *prectWin;
	rect rectCln;
	PPANEL_RUN_WINDOW pprwGlobal;
	int x, y;

	ASSERT(pprgGlobal != NULL);

	//	デフォルトのウィンドウスタイル
	if ( pprgGlobal->getdefaultwindowstyle() == 0xffffffff )
		pprgGlobal->setdefaultwindowstyle(
			(WORD)GetWindowLong(pprgGlobal->getframewindow(), GWL_STYLE));
	//	デフォルトの拡張スタイル
#ifndef _LINUX
	if ( pprgGlobal->getextenddefaultwindowstyle() == 0xffffffff )
		pprgGlobal->setextenddefaultwindowstyle(
			(WORD)GetWindowLong(pprgGlobal->getframewindow(), GWL_EXSTYLE));
#endif //_LINUX
	if ( pprgGlobal->gettitle() == 1 )					//	1:タイトル表示
	{
		if ( pprgGlobal->getmenu() == 1 )				//	1:メニュー表示
			pprgGlobal->setwindowstyle(0);
		else
			pprgGlobal->setwindowstyle(2);
	}
	else
	{
		if ( pprgGlobal->getmenu() == 1 )				//	1:メニュー表示
			pprgGlobal->setwindowstyle(1);
		else
			pprgGlobal->setwindowstyle(3);
	}
	if ( pprgGlobal->getfullscreen() == 1 )				//	1:フルスクリーン
		pprgGlobal->setwindowstyle(4);
	
	pprwGlobal = pprgGlobal->getrunwindow();

/* XXX */
	switch(pprgGlobal->getwindowstyle())
	{
		case 0:				//	メニュー：あり	タイトル：あり
			ul = pprgGlobal->getdefaultwindowstyle();
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_STYLE, ul);
			ul = pprgGlobal->getextenddefaultwindowstyle();
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_EXSTYLE, ul);
			
			PNLSetWindowTitle(pprgGlobal);		//	ウィンドウタイトルセット
			SetMenu(pprgGlobal->getframewindow(), pprgGlobal->getmenuwindow());
			break;
		case 1:				//	メニュー：あり	タイトル：なし
			ul = pprgGlobal->getdefaultwindowstyle() & ( ~(WS_CAPTION | WS_MINIMIZE |
						WS_MAXIMIZE | WS_SYSMENU ) );
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_STYLE, ul);
			ul = pprgGlobal->getextenddefaultwindowstyle();
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_EXSTYLE, ul);
			SetMenu(pprgGlobal->getframewindow(), pprgGlobal->getmenuwindow());
			break;
		case 2:				//	メニュー：なし	タイトル：あり
			ul = pprgGlobal->getdefaultwindowstyle();
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_STYLE, ul);
			ul = pprgGlobal->getextenddefaultwindowstyle();
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_EXSTYLE, ul);
			PNLSetWindowTitle(pprgGlobal);		//	ウィンドウタイトルセット
			SetMenu(pprgGlobal->getframewindow(), NULL);
			break;
		case 3:				//	メニュー：なし	タイトル：なし
			ul = pprgGlobal->getdefaultwindowstyle() & ( ~(WS_CAPTION | WS_MINIMIZE |
						WS_MAXIMIZE | WS_SYSMENU ) );
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_STYLE, ul);
			ul = pprgGlobal->getextenddefaultwindowstyle();
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_EXSTYLE, ul);
			SetMenu(pprgGlobal->getframewindow(), NULL);
			break;
		case 4:				//	フルスクリーン
			SetMenu(pprgGlobal->getframewindow(), NULL);
			ul = pprgGlobal->getdefaultwindowstyle() & ( ~(WS_CAPTION | WS_MINIMIZE |
					WS_MAXIMIZE | WS_SYSMENU | WS_BORDER |WS_THICKFRAME) );
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_STYLE, ul);
			ul = pprgGlobal->getextenddefaultwindowstyle() & 
								( ~(WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE));
			ul = SetWindowLong(pprgGlobal->getframewindow(), GWL_EXSTYLE, ul);
			ShowWindow(pprgGlobal->getframewindow(), SW_SHOWMAXIMIZED);
			MoveWindow(pprgGlobal->getframewindow(), - 2, - 2,
					   pprgGlobal->getclientframewidth() + 4, 
					   pprgGlobal->getclientframeheight() + 4, TRUE);
			break;
	}
	if ( pprgGlobal->getchangewindowrect() == 1 )		//	ウィンドウサイズ指定
	{
		pprgGlobal->setchangewindowrect(0);			//	ウィンドウサイズ指定
		prectWin = &pprgGlobal->getprojectdata()->pnlSystem.rectWindow;
		if ( prectWin->left == 0 && prectWin->right == 0 && 
						prectWin->top == 0 && prectWin->bottom == 0 )
		{
			//	クライアントのサイズ指定
			if ( pprwGlobal == NULL )
				return;
			
			//	フレームウィンドウクライアントサイズ
			rectCln.Xmin = 0;
			rectCln.Ymin = 0;
			rectCln.Xmax = pprwGlobal->getpfgpage()->nXScreen + 
				(pprgGlobal->getframewidth() - pprgGlobal->getclientframewidth());
			rectCln.Ymax = pprwGlobal->getpfgpage()->nYScreen + 
				(pprgGlobal->getframeheight() - pprgGlobal->getclientframeheight());
			if ( rectCln.Xmax > pprgGlobal->getdesktopwidth() )
				rectCln.Xmax = pprgGlobal->getdesktopwidth();
			if ( rectCln.Ymax > pprgGlobal->getdesktopheight() )
				rectCln.Ymax = pprgGlobal->getdesktopheight();
			
			//	一旦スクロールバーは非表示にする
			ShowScrollBar(pprwGlobal->getwnd(), SB_BOTH, FALSE);
			
			MoveWindow(pprgGlobal->getframewindow(), rectCln.Xmin, rectCln.Ymin, 
								rectCln.Xmax, rectCln.Ymax, TRUE);
		}
		else
		{
			//	フレームのサイズ指定
			x = rectCln.Xmax - rectCln.Xmin;
			y = rectCln.Ymax - rectCln.Ymin;
			
			if ( x > pprgGlobal->getdesktopwidth() )
				rectCln.Xmax = rectCln.Xmin + pprgGlobal->getdesktopwidth();
			if ( y > pprgGlobal->getdesktopheight() )
				rectCln.Ymax = rectCln.Ymin + pprgGlobal->getdesktopheight();
			
			MoveWindow(pprgGlobal->getframewindow(), prectWin->left, prectWin->top, 
								prectWin->right, prectWin->bottom, TRUE);
		}
	}
}



// MODULE   : PNLSetTitle
// ABSTRACT : タイトルの表示・非表示
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLSetTitle(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, WORD wDo)
{
	WORD wChanged = 0;
	
	ASSERT(pprgGlobal != NULL);
	if ( wMode == TRUE )
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_TITLE, 
										MF_BYCOMMAND | MFS_CHECKED);
	else
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_TITLE, 
										MF_BYCOMMAND | MFS_UNCHECKED);
	
	//	タイトル表示を変更する
	if ( wMode != pprgGlobal->gettitle() )
		wChanged = 1;
	pprgGlobal->settitle(wMode);
	
	//	変更があった
	if ( wChanged == 1 && wDo == 1 )
	{
		PNLSetWindowStyle(hWnd, pprgGlobal);
	}
}



// MODULE   : PNLChangeTitle
// ABSTRACT : フレームウィンドウから"タイトル"が実施された
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLChangeTitle(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	if ( pprgGlobal->gettitle() == 0 )
	{
		//	現在0なので1にする
		PNLSetTitle(hWnd, pprgGlobal, 1, 1);
	}
	else
	{
		//	現在1なので0にする
		PNLSetTitle(hWnd, pprgGlobal, 0, 1);
	}
	
}



// MODULE   : PNLSetMenu
// ABSTRACT : メニューの表示・非表示
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLSetMenu(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, WORD wDo)
{
	WORD wChanged = 0;

	ASSERT(pprgGlobal != NULL);

	if ( wMode == TRUE )
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_MENUBAR, 
										MF_BYCOMMAND | MFS_CHECKED);
	else
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_MENUBAR, 
										MF_BYCOMMAND | MFS_UNCHECKED);
	
	//	メニュー表示を変更する
	if ( wMode != pprgGlobal->getmenu() )
		wChanged = 1;
	pprgGlobal->setmenu(wMode);
	
	//	変更があった
	if ( wChanged == 1 && wDo == 1 )
	{
		PNLSetWindowStyle(hWnd, pprgGlobal);
	}
}



// MODULE   : PNLChangeMenu
// ABSTRACT : フレームウィンドウから"メニュー"が実施された
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLChangeMenu(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	if ( pprgGlobal->getmenu() == 0 )
	{
		//	現在0なので1にする
		PNLSetMenu(hWnd, pprgGlobal, 1, 1);
	}
	else
	{
		//	現在1なので0にする
		PNLSetMenu(hWnd, pprgGlobal, 0, 1);
	}
	
}



// MODULE   : PNLSetFullScreen
// ABSTRACT : フルスクリーンの表示・非表示
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLSetFullScreen(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, 
																WORD wDo)
{
	WORD wChanged = 0;

	ASSERT(pprgGlobal != NULL);

	if ( wMode == TRUE )
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_FULLSCREEN, 
										MF_BYCOMMAND | MFS_CHECKED);
	else
		CheckMenuItem(pprgGlobal->getmenuwindow(), IDM_FULLSCREEN, 
										MF_BYCOMMAND | MFS_UNCHECKED);
	
	//	表示を変更する
	if ( wMode != pprgGlobal->getfullscreen() )
		wChanged = 1;
	pprgGlobal->setfullscreen(wMode);
	
	//	変更があった
	if ( wChanged == 1 && wDo == 1 )
	{
		if ( pprgGlobal->getfullscreen() == 1 )
		{
			//	フルスクリーンのときはメニュータイトルが非表示になる
			PNLSetTitle(hWnd, pprgGlobal, 0, (WORD)-1);
			PNLSetMenu(hWnd, pprgGlobal, 0, (WORD)-1);
		}
		
		PNLSetWindowStyle(hWnd, pprgGlobal);
	}
}



// MODULE   : PNLChangeFullScreen
// ABSTRACT : フレームウィンドウから"全画面"が実施された
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLChangeFullScreen(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	if ( pprgGlobal->getfullscreen() == 0 )
	{
		//	現在0なので1にする
		PNLSetFullScreen(hWnd, pprgGlobal, 1, 1);
	}
	else
	{
		//	現在1なので0にする
		PNLSetFullScreen(hWnd, pprgGlobal, 0, 1);
	}
	
}



// MODULE   : PNLLeftMouseDble
// ABSTRACT : マウスのダブルクリック
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLLeftMouseDble(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nMode)
{
	ASSERT(pprgGlobal != NULL);

	if ( pprgGlobal->gettestmode() == 0 && pprgGlobal->getblockdoubleclick() == 1 && nMode == 0 )
		return;								//	禁止中
	
	if ( nMode == 0 )
	{
		pprgGlobal->setwindowstyle(pprgGlobal->getwindowstyle() + 1);
		if ( pprgGlobal->getwindowstyle() >= 5 )
			pprgGlobal->setwindowstyle(0);
	}
	switch(pprgGlobal->getwindowstyle())
	{
		case 0:				//	メニュー：あり	タイトル：あり
			PNLSetFullScreen(hWnd, pprgGlobal, 0, 0);
			PNLSetMenu(hWnd, pprgGlobal, 1, 0);
			PNLSetTitle(hWnd, pprgGlobal, 1, 0);
			break;
		case 1:				//	メニュー：あり	タイトル：なし
			PNLSetFullScreen(hWnd, pprgGlobal, 0, 0);
			PNLSetMenu(hWnd, pprgGlobal, 1, 0);
			PNLSetTitle(hWnd, pprgGlobal, 0, 0);
			break;
		case 2:				//	メニュー：なし	タイトル：あり
			PNLSetFullScreen(hWnd, pprgGlobal, 0, 0);
			PNLSetMenu(hWnd, pprgGlobal, 0, 0);
			PNLSetTitle(hWnd, pprgGlobal, 1, 0);
			break;
		case 3:				//	メニュー：なし	タイトル：なし
			PNLSetFullScreen(hWnd, pprgGlobal, 0, 0);
			PNLSetMenu(hWnd, pprgGlobal, 0, 0);
			PNLSetTitle(hWnd, pprgGlobal, 0, 0);
			break;
		case 4:				//	フルスクリーン
			PNLSetFullScreen(hWnd, pprgGlobal, 1, 0);
			break;
	}
	
	//	スタイルの変更
	PNLSetWindowStyle(hWnd, pprgGlobal);
}



// MODULE   : PNLSetWindowTitle
// ABSTRACT : ウィンドウタイトルの設定
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-11-04    普家浩文
// UPDATE   : none
void WINAPI PNLSetWindowTitle(PPANEL_RUN_GLOBAL pprgGlobal)
{
	PPANEL_RUN_WINDOW pprwGlobal;
	HINSTANCE hInstanceRC;

	ASSERT(pprgGlobal != NULL);

	pprwGlobal = pprgGlobal->getrunwindow();
	hInstanceRC = pprgGlobal->getresourceinstance();
}
