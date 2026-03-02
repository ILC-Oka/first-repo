// ============================================================================
// @(h) CE.cpp

//	
//	CE特化処理
//	

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// MODULE   : PLNCreateCommand
// ABSTRACT : コマンドバーを作成する
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLCreateCommand(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	BOOL bFg;

	ASSERT(pprgGlobal != NULL);
	
#ifdef _WIN32_WCE
	if ( pprgGlobal->getcommandbarwindow() != NULL )
		return;									//	作成済み
	
	//	Windows CE用のコマンドバーを作成
	pprgGlobal->setcommandbarwindow(
		CommandBar_Create(pprgGlobal->getresourceinstance(),
						  hWnd, COMMAND_BAR_ID));
	//	コマンドバーにメニューを追加
	if ( pprgGlobal->getdebugmode() == 1 )
		CommandBar_InsertMenubar(pprgGlobal->getcommandbarwindow(),
				pprgGlobal->getresourceinstance(), IDR_MENU2, 0);
	else
		CommandBar_InsertMenubar(pprgGlobal->getcommandbarwindow(), 
				pprgGlobal->getresourceinstance(), IDR_MENU1, 0);
	//	コマンドバーのメニューハンドルを取得
	pprgGlobal->setmenuwindow(CommandBar_GetMenu(pprgGlobal->getcommandbarwindow(), 0));
	//	コマンドバーの高さ
	pprgGlobal->setcommandbarheight(CommandBar_Height(pprgGlobal->getcommandbarwindow()));
	
#endif
	
	//	NTでも一発目はセットする必要があるのでここでセットする
	
	//	メニューを削除したのでチェックをもう一度つける
	PNLSetTitle(hWnd, pprgGlobal, pprgGlobal->gettitle(), 0);
	PNLSetMenu(hWnd, pprgGlobal, pprgGlobal->getmenu(), 0);
	PNLSetFullScreen(hWnd, pprgGlobal, pprgGlobal->getfullscreen(), 0);
	
	//	CEは、WM_INITMENUがないので、メニューのON/OFFは必要に応じておこなう
	//	プロジェクトがロードされていなければ画面選択は不可
	bFg = (pprgGlobal->getprojectload() == 1 ? MF_ENABLED : MF_GRAYED);
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_PAGE, bFg);
	//	プロジェクトがロードされていなければカーソルモード選択は不可
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_CURSOR_MODE, bFg);
	//	プロジェクトがロードされていなければ銘板選択は不可
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_CAPTION_MODE, bFg);
	//	トレース実行は不可
	if ( pprgGlobal->getdebugstop() == 0 || pprgGlobal->getdebugwindow() == 0 ||
		 pprgGlobal->getdebugwindow() == (ULONG)-1 )
		bFg = MF_GRAYED;
	else
		bFg = MF_ENABLED;
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_TRACE_START, bFg);
	//	トレース停止は不可
	if ( pprgGlobal->getdebugstop() == 1 || pprgGlobal->getdebugwindow() == 0 ||
		 pprgGlobal->getdebugwindow() == (ULONG)-1 )
		bFg = MF_GRAYED;
	else
		bFg = MF_ENABLED;
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_TRACE_STOP, bFg);
}

// MODULE   : PLNCloseCommand
// ABSTRACT : コマンドバーを破棄する
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLCloseCommand(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
#ifdef _WIN32_WCE
	if ( pprgGlobal->getcommandbarwindow() != NULL )
    	CommandBar_Destroy(pprgGlobal->getcommandbarwindow());
	pprgGlobal->setcommandbarwindow(NULL);
#endif
}






// MODULE   : PNLSetWindowOrgEx
// ABSTRACT : SetWindowOrgEx
// FUNCTION : none
// NOTE     : CEにはSetWindowOrgExがいないので
//            その代替関数
// RETURN   : 
// CREATE   : 98-11-09    普家浩文
// UPDATE   : none
BOOL WINAPI PNLSetWindowOrgEx(HDC hdc, int x, int y, LPPOINT lppt)
{
	BOOL b=1;
	
//	CEでは実現の方法が無い
#ifndef _WIN32_WCE
	b = SetWindowOrgEx(hdc, x, y, lppt);
#endif
	return(b);
}
