/*
* $(s)
* ファイル名
*			gpimshowanimation.c
*
* 機能
*			GPIメニュー関数群
*
* 主関数
*			GPIMMenuWindowProc()		- メニュー処理メッセージプロシージャ
*			GPIMInitMenuFunction()		- メニュー機能初期化処理
*			GPIMExitMenuFunction()		- メニュー機能終了処理
*			GPIMIsEnableMenuFunction()	- メニュー機能有効無効確認処理
*			GPIMSetMenu()				- ウィンドウへのメニュー追加処理
*			GPIMGetWorkFolder()			- EXEがあるフォルダ取得処理
*			GPIMGetConfigPath()			- CONIFIN.INI絶対パス取得処理
*			GPIMIsDigitString()			- 文字列が10進数値かどうか確認
*			GPIMAddPanelID()			- コンボボックスリストへパネルID追加
*			GPIMAddWindowID()			- コンボボックスリストへウィンドウID追加
*			GPIMResetAnimationID()		- コンボボックスリストへアニメーションID追加
*			GPIMMessageBox()			- リソースメッセージ表示処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.05.16   曽田          )
*				- ウィンドウオープン処理
*
*/
#ifndef _DEBUG
#define _SECURE_SCL 0
#endif

#include <windows.h>
#include <commctrl.h>
#include <tchar.h>
#include <genifa.h>
#include <gevent.h>
#include <io.h>
#include <list>
#include "stdio.h"
#include "resource.h"
#include "gpidefine.h"
#include "gpimenu.h"
#include <algorithm>


#pragma comment(lib, "comctl32.lib")

// ▼ 2007.10.30 A.Kaneda : GUIデータベース作成
#include "gwdb.h"
#include "GuiControllerSupport.h"
// ▲ 2007.10.30 A.Kaneda : GUIデータベース作成

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

static TCHAR szWorkFolder[_MAX_PATH+1];	/* 実行モジュールの存在するフォルダ */
static TCHAR szConfigPath[_MAX_PATH+1];	/* 環境設定ファイルのフルパス */
static HWND s_hToolBar = NULL;
static HWND s_hMainFrame = NULL;
static HWND s_hChildWnd = NULL;
static HINSTANCE s_ghInstance = NULL;

static  std::list<DWORD> VPanelList;

//hanbo
extern int ngZoom;
extern int ngChangeZoom;
extern void SetScale( int nScale );
extern TCHAR szProjectFile[MAX_PATH+1];
extern HWND     s_hViewWnd;
extern BOOL bDependPanel;

static BOOL bEnableTimer = TRUE;

/* GUI制御ツールウィンドウハンドル */
HWND g_GUICtrlWnd = 0;

//-----------------------------------------------
LRESULT CALLBACK GPIMShowPanelDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMOpenWindowDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMCloseWindowDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMSelectAnimationDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMStartAnimationDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMStopAnimationDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMZoomSettingDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMScenarioImplementDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
LRESULT CALLBACK GPIMExchangeLocaleDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

LRESULT CALLBACK GPIMCapturScreenSettingDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

BOOL CALLBACK EnumWindowsForCloseVPanels( HWND hwnd, LPARAM lParam )
{
	std::list<DWORD> *handle = (std::list<DWORD> *)lParam;
	std::list<DWORD>::iterator iter;

	TCHAR szVpanel[MAX_PATH];
	TCHAR szWindowText[256];
	
	memset( szVpanel, 0, MAX_PATH );
	memset( szWindowText, 0, sizeof(szWindowText));
	
	_tcscpy( szVpanel, TEXT("VPanel ClassName") );	
	DWORD dwProcessid;
	GetWindowThreadProcessId(hwnd,&dwProcessid);
	iter = std::find(handle->begin(), handle->end(), dwProcessid);
	if (iter != handle->end()) {
		int i=::GetClassName( hwnd, szWindowText, 100 );
		
		if( _tcsncmp(szVpanel, szWindowText, _tcslen(szVpanel)) == 0 ){
			::PostMessage( hwnd, WM_CLOSE, 0, 0 );		
		}
	}
	return TRUE;
}
extern short GPIMenuService_SizeOfGDBType( const wchar_t* szTypeName, unsigned int* nSize );

/*
 *	<summary>		:	メニュー処理メッセージプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	メニュー操作のメッセージを受け取り対応する処理を呼び出す。
 *						
 */
long FAR PASCAL  GPIMMenuWindowProc( HWND hWnd, UINT message, 
                            WPARAM wParam, LPARAM lParam )
{
	HDC hDC = NULL;
	PAINTSTRUCT ps;
	int wmId = 0;
	int wmEvent = 0;
	RECT rcWindow;
	long lWidth = 0;
	long lHeight = 0;
	int nScale;
	static HINSTANCE hDllInstance = NULL;
	TCHAR szPath[_MAX_PATH];
	std::list<DWORD>::iterator iterHandle;
	static unsigned int uiMsgShellFileOpened = 0;	/* ShellFileOpenedメッセージID */

	switch( message ) 
	{
	    case WM_CREATE:
			GPIMSetMenu( hWnd );
			GPIMSetToolBar( hWnd );

			/* メニューとツールバーがついたためウィンドウのサイズ変更 */
			GetWindowRect( hWnd, &rcWindow );
			lWidth = rcWindow.right - rcWindow.left;
			lHeight = rcWindow.bottom - rcWindow.top;
			lHeight += GPIMGetMenuHeight();
			lHeight += GPIMGetToolBarHeight();

			/* スクリーンサイズを最大とする */
			if( lHeight > GetSystemMetrics( SM_CYSCREEN ) ){
				lHeight = GetSystemMetrics( SM_CYSCREEN );
			}
			SetWindowPos( hWnd, NULL, 0, 0, lWidth, lHeight,SWP_NOMOVE | SWP_NOZORDER );
			/* ShellFileOpenedメッセージID取得 */
			uiMsgShellFileOpened = ::RegisterWindowMessage( TEXT("ShellFileOpened") );
			break;
		case WM_DESTROY:
			EnumWindows( EnumWindowsForCloseVPanels, (LPARAM)&VPanelList);

			break;
		case WM_CLOSE:
			GPIMExitMenuFunction();
			break;
		case WM_PAINT:
			hDC = BeginPaint (hWnd, &ps);
			EndPaint( hWnd, &ps );
			break;
		case WM_COMMAND:
			wmId    = LOWORD(wParam); 
			wmEvent = HIWORD(wParam); 
			if( GPIMIsEnableMenuFunction() == FALSE ){
				break;
			}
			
			// メニュー選択の解析:
			switch( wmId ) 
			{
			case IDM_SHOWPANEL:
				DialogBox(GPIMGetResourceHandle(), (LPCTSTR)IDD_SHOWPANEL_DIALOG, hWnd, (DLGPROC)GPIMShowPanelDlg);
				break;
			case IDM_OPENWINDOW:
				DialogBox(GPIMGetResourceHandle(), (LPCTSTR)IDD_OPENWINDOW_DIALOG, hWnd, (DLGPROC)GPIMOpenWindowDlg);
				break;
			case IDM_CLOSEWINDOW:
				DialogBox(GPIMGetResourceHandle(), (LPCTSTR)IDD_CLOSEWINDOW_DIALOG, hWnd, (DLGPROC)GPIMCloseWindowDlg);
				break;
			case IDM_SELECTANIMATION:
				DialogBox(GPIMGetResourceHandle(), (LPCTSTR)IDD_SELECTANIMATION_DIALOG, hWnd, (DLGPROC)GPIMSelectAnimationDlg);
				break;
			case IDM_STARTANIMATION:
//				DialogBox(GPIMGetResourceHandle(), (LPCTSTR)IDD_STARTANIMATION_DIALOG, hWnd, (DLGPROC)GPIMStartAnimationDlg);
				GPIMSStartAnimation();
				break;
			case IDM_STOPANIMATION:
//				DialogBox(GPIMGetResourceHandle(), (LPCTSTR)IDD_STOPANIMATION_DIALOG, hWnd, (DLGPROC)GPIMStopAnimationDlg);
				GPIMSStopAnimation();
				break;
				
			case IDM_PAUSEANIMATION:
				GPIMSPauseAnimation();
				break;
			case IDM_ANIMATION_SINGLE_FRAME_PLAY:
				GPIMSSingleFramePlayAnimation();
				break;
			case IDM_CAPTURESCREEN:
				GPIMCaptureScreen();
				break;
			case IDM_CAPTURESCREEN_SETTING:
				DialogBox(GPIMGetResourceHandle(), (LPCTSTR)IDD_CAPTURESCREEN_SETTING_DIALOG, hWnd, (DLGPROC)GPIMCapturScreenSettingDlg);
				break;
			case IDM_EXEC_VPANEL:
				GPIMStartupVpanel();
				break;

			case IDM_ZOOM:
				DialogBox( GPIMGetResourceHandle(), (LPCTSTR)IDD_ZOOM_DIALOG, hWnd, (DLGPROC)GPIMZoomSettingDlg );
				break;
			case ID_ZOOM_IN:
				nScale = ngZoom + ngChangeZoom;
				ngZoom = nScale;
				if( (ngZoom >= 25) && (ngZoom <= 800) ){
					SetScale( ngZoom );
				}else{
					if( ngZoom > 800 ){
						ngZoom = 800;
						SetScale( ngZoom );
					}else{
						ngZoom = 25;
						SetScale( ngZoom );
					}
				}				
				break;
			case ID_ZOOM_OUT:
				nScale = ngZoom - ngChangeZoom;
				ngZoom = nScale;
				if( (ngZoom >= 25) && (ngZoom <= 800) ){
					SetScale( ngZoom );
				}else{
					if( ngZoom > 800 ){
						ngZoom = 800;
						SetScale( ngZoom );
					}else{
						ngZoom = 25;
						SetScale( ngZoom );
					}
				}
				break;

			case IDM_SCENARIO_PLAY:
				DialogBox( GPIMGetResourceHandle(), (LPCTSTR)IDD_GUI_SCENARIO_IMPLEMENT_DIALOG, hWnd, (DLGPROC)GPIMScenarioImplementDlg );
				break;

			case IDM_GUICONTROL_TOOL:
				
				/* 変数の初期化 */
				memset( szPath, 0, sizeof(szPath));
				/* GUI制御ツールDLL */
				_stprintf( szPath, TEXT("%sGUIControllerTool.dll"), GPIMGetWorkFolder() );
				/* モジュールのロード */
				hDllInstance = LoadLibrary( szPath );
				if( hDllInstance ){
					// GUIデータベース作成
					//int (*DispGuiController)( HWND hWnd ) = 0;
					//DispGuiController = (int (*)( HWND))GetProcAddress( hDllInstance, TEXT("DispGuiController") );
					HWND (*ShowGUIController)(HWND, GPIFUNCLIST, void*) = 0;
					ShowGUIController = (HWND (*)(HWND, GPIFUNCLIST, void*))GetProcAddress( hDllInstance, "ShowGUIController" );
					if( ShowGUIController ){
						//DispGuiController(NULL);
						GPIFUNCLIST stGPIFuncList;
						memset( &stGPIFuncList, 0, sizeof(GPIFUNCLIST) );
						
						stGPIFuncList.pGWDBReadData = GWDBReadData;
						stGPIFuncList.pGWDBWriteData = GWDBWriteData;
						stGPIFuncList.pGWScenarioPlay = GPIMImplementGUIScenario;
						stGPIFuncList.pSizeOfGDBType = GPIMenuService_SizeOfGDBType;
						
						g_GUICtrlWnd = ShowGUIController(hWnd, stGPIFuncList, OnCloseGUIController);
					}
				}
				break;

			case IDM_LOCALE_EXCHANGE:
				DialogBox(  GPIMGetResourceHandle(), (LPCTSTR)IDD_LOCALE_EXCHANGE_DIALOG, hWnd, (DLGPROC)GPIMExchangeLocaleDlg );
				break;

			case IDM_EXIT:
	            PostMessage(hWnd, WM_CLOSE, 0, 0);
				break;
			}
			break;
		case WM_SIZE:
			SendMessage( s_hToolBar, message, wParam, lParam );
			if( s_hChildWnd ){
				RECT rcClient;
				GetClientRect( hWnd, &rcClient );
				MoveWindow( s_hChildWnd, rcClient.left, rcClient.top + GPIMGetToolBarHeight(), rcClient.right - rcClient.left, rcClient.bottom - rcClient.top - GPIMGetToolBarHeight(), FALSE );
			}
			break;
		case WM_NOTIFY:
            switch (((LPNMHDR)lParam)->code) {
                case TTN_NEEDTEXT:
					/* ツールチップ表示用文字列設定 */
					GPIMSetUpToolTipText( (LPTOOLTIPTEXT)lParam );
                break;
            }
			break;
		case WM_SETFOCUS:
			{
				// フォーカスを受け取った場合、子ウィンドウへフォーカスを渡す。
				if( s_hChildWnd ){
					SetFocus( s_hChildWnd );
				}
			}
			break;
		default:
#ifdef __GPI_USE_EVENT__
			// [WM_USER以上のメッセージが送られてきた場合にユーザイベントとみなし ]
			// [メッセージ送信する             ]
			if( message >= WM_USER && uiMsgShellFileOpened != message ) {
				// [WM_USERはオフセットなので引く]
				message-=WM_USER;
				// [イベント発行]
				GESetEvent( GECreateEventMessage( message, NULL, wParam, lParam ), FALSE );
			}
#endif//__GPI_USE_EVENT__
			break;
    }

    return DefWindowProc(hWnd, message, wParam, lParam);
	
}

/*
 *	<summary>		:	メニュー処理初期化処理
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	メニュー処理の初期化処理
 *						- EXEが存在するフォルダの設定
 *						- Config.iniのパス設定
 *						- リソースDLLのロード
 *						- スクリーン情報の初期化
 *						- キャプチャ処理の初期化
 *						
 */
BOOL GPIMInitMenuFunction( HINSTANCE hInstance )
{
	TCHAR szDrive[_MAX_DRIVE],szDir[_MAX_DIR],szFName[_MAX_FNAME],szExt[_MAX_EXT];
	
	/* 変数の初期化 */
	memset( szWorkFolder, 0, sizeof(szWorkFolder) );
	memset( szConfigPath, 0, sizeof(szConfigPath) );
	memset( szDrive, 0, sizeof(szDrive) );
	memset( szDir, 0, sizeof(szDir) );
	memset( szFName, 0, sizeof(szFName) );
	memset( szExt, 0, sizeof(szExt) );

	/* アプリケーションインスタンス */
	s_ghInstance = hInstance;
	
	/* 作業フォルダを取得 */
	GetModuleFileName( NULL, szWorkFolder, _MAX_PATH );
	_tsplitpath( szWorkFolder, szDrive, szDir, szFName, szExt );
	_tmakepath( szWorkFolder, szDrive, szDir, NULL, NULL );
	
	/* Configファイルのパス取得 */
	_tmakepath( szConfigPath, szDrive, szDir, TEXT("Config"), TEXT(".ini") );
	
	GPIMLoadResourceModule();
	GPIMInitScreen();
	GPIMInitCaptureScreen();
	
	return TRUE;
}

HWND GPIMCreateMainFrame( LPCTSTR lpszTitle, short nWidth, short nHeight, DWORD dwStyle )
{
    WNDCLASS            wc;

	/* メニュー機能が無効の場合はウィンドウを生成しない */
	if( GPIMIsEnableMenuFunction() == FALSE ){
		return NULL;
	}

	/* ウィンドウクラスの登録 */
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = GPIMMenuWindowProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = s_ghInstance;
    wc.hIcon = LoadIcon( s_ghInstance, IDI_APPLICATION );
    wc.hCursor = LoadCursor( NULL, IDC_ARROW );
    wc.hbrBackground = CreateSolidBrush( 0x00000000 );
    wc.lpszMenuName = NULL;
    wc.lpszClassName = MAINFRAME;
    RegisterClass( &wc );

	/* メインフレームの設定 */
    s_hMainFrame = CreateWindowEx(
        0,
        MAINFRAME,
        lpszTitle,
        dwStyle,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
		nWidth,
		nHeight,
        NULL,
        NULL,
        s_ghInstance,
        NULL );

	return s_hMainFrame;
}

void GPIMSetChildWindow( HWND hChild )
{
	// 子ウィンドウにフォーカスを当てるよう修正
	if( s_hChildWnd && s_hChildWnd == GetFocus() ){
		SetFocus(hChild); 
	}else if( s_hMainFrame == GetFocus() ){
		SetFocus(hChild); 
	}
	s_hChildWnd = hChild;
}


/*
 *	<summary>		:	メニュー処理有効無効確認
 *
 *	<parameter>		:	-
 *
 *	<return>		:	FALSE:無効
 *						TRUE:有効
 *
 *	<description>	:	メニュー処理の有効無効確認
 *						リソースDLLの有無で判断
 *						
 */
BOOL GPIMIsEnableMenuFunction( void )
{
	if( !GPIMGetResourceHandle() ){
		return FALSE;
	}
	return TRUE;
}

/*
 *	<summary>		:	メニュー処理終了処理
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	メニュー処理の終了処理
 *						
 */
void GPIMExitMenuFunction( void )
{
	GPIMExitCaptureScreen();
	GPIMFreeResourceModule();
}


/* ツールバーのアイコンのテーブル */
/* 追加時の注意 */
/* バルーンヘルプ表示は、GPIMSetUpToolTipText 関数にて対応すること */
/* アイコンが増えたときには、s_hToolBar設定のイメージの数を変更すること  */

TBBUTTON tbb[] = {
    {0, IDM_SHOWPANEL, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
	{ 0 , 0 , TBSTATE_ENABLED , TBSTYLE_SEP , 0 , 0 , 0 } ,
    {1, IDM_OPENWINDOW, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
    {2, IDM_CLOSEWINDOW, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
	{ 0 , 0 , TBSTATE_ENABLED , TBSTYLE_SEP , 0 , 0 , 0 } ,
    {3, IDM_SELECTANIMATION, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
    {4, IDM_STARTANIMATION, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
    {5, IDM_STOPANIMATION, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
    {6, IDM_PAUSEANIMATION, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
    {7, IDM_ANIMATION_SINGLE_FRAME_PLAY, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
	{ 0 , 0 , TBSTATE_ENABLED , TBSTYLE_SEP , 0 , 0 , 0 } ,
    {8, IDM_CAPTURESCREEN, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
    {9, IDM_CAPTURESCREEN_SETTING, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0},
	{ 0 , 0 , TBSTATE_ENABLED , TBSTYLE_SEP , 0 , 0 , 0 } ,
	{10, IDM_EXEC_VPANEL, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0 },
	{11, IDM_GUICONTROL_TOOL, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0 },
	{ 0 , 0 , TBSTATE_ENABLED , TBSTYLE_SEP , 0 , 0 , 0 } ,
	{12, ID_ZOOM_IN, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0 },
	{13, ID_ZOOM_OUT, TBSTATE_ENABLED, TBSTYLE_BUTTON, 0, 0 },
};

/*
 *	<summary>		:	ウィンドウへのメニュー追加処理
 *
 *	<parameter>		:	hWnd: メニューを追加するウィンドウハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	メニュー処理が有効の場合、メニューを追加する
 *						
 */
void GPIMSetMenu( HWND hWnd )
{
	HMENU hMenu = NULL;
	HMENU hSubMenu = NULL;
	
	if( GPIMIsEnableMenuFunction() == FALSE ){
		return;
	}

	/* メニュー設定 */
	hMenu = LoadMenu( GPIMGetResourceHandle(), MAKEINTRESOURCE(IDR_GENWARE) );
	SetMenu( hWnd, hMenu );

	/* アニメーション関連メニュー無効処理 */
	if( GetPrivateProfileInt( SECTION_SCREEN, KEY_USE_ANIMATION, 0, GPIMGetConfigPath() ) != 1 ){
		hSubMenu = GetSubMenu( hMenu, GPIM_MENU_ANIMATION_INDEX );
		if( hSubMenu ){
			MENUITEMINFO mi;

			memset( &mi, 0, sizeof(MENUITEMINFO) );
			mi.cbSize = sizeof(MENUITEMINFO);

			mi.fMask = MIIM_STATE;
			mi.fState = MFS_DISABLED;
			SetMenuItemInfo( hSubMenu, IDM_SELECTANIMATION, FALSE, &mi );
			SetMenuItemInfo( hSubMenu, IDM_STARTANIMATION, FALSE, &mi );  
			SetMenuItemInfo( hSubMenu, IDM_STOPANIMATION, FALSE, &mi );  
			SetMenuItemInfo( hSubMenu, IDM_PAUSEANIMATION, FALSE, &mi );
			SetMenuItemInfo( hSubMenu, IDM_ANIMATION_SINGLE_FRAME_PLAY, FALSE, &mi );
		}
	}
}

void GPIMSetToolBar( HWND hWnd )
{
	if( GPIMIsEnableMenuFunction() == FALSE ){
		return;
	}

	/* ツールバー設定 */
	InitCommonControls();
	s_hToolBar = CreateToolbarEx(
		hWnd, //親ウィンドウ
		WS_CHILD | WS_VISIBLE | TBSTYLE_TOOLTIPS, //ウィンドウスタイル
		IDR_GENWARE, // コントロールID
		14, //イメージの数 テーブルを変えたときに変更すること
		GPIMGetResourceHandle(),
		IDR_GENWARE,
		tbb,
		sizeof(tbb)/sizeof(TBBUTTON), // ボタンの数
		0, //ボタンの幅
		0, //ボタンの高さ
		17, //イメージの幅
		16, //イメージの高さ
		sizeof(TBBUTTON));

   SendMessage(s_hToolBar, TB_AUTOSIZE, 0, 0);

	/* アニメーション関連メニュー無効処理 */
	if( GetPrivateProfileInt( SECTION_SCREEN, KEY_USE_ANIMATION, 0, GPIMGetConfigPath() ) != 1 ){
		SendMessage(s_hToolBar, TB_SETSTATE,
			(WPARAM)IDM_SELECTANIMATION, (LPARAM)MAKELONG(0, 0));
		SendMessage(s_hToolBar, TB_SETSTATE,
			(WPARAM)IDM_STARTANIMATION, (LPARAM)MAKELONG(0, 0));
		SendMessage(s_hToolBar, TB_SETSTATE,
			(WPARAM)IDM_STOPANIMATION, (LPARAM)MAKELONG(0, 0));
		SendMessage(s_hToolBar, TB_SETSTATE,
			(WPARAM)IDM_PAUSEANIMATION, (LPARAM)MAKELONG(0, 0));
		SendMessage(s_hToolBar, TB_SETSTATE,
			(WPARAM)IDM_ANIMATION_SINGLE_FRAME_PLAY, (LPARAM)MAKELONG(0, 0));
	}

} 


long GPIMGetMenuHeight( void )
{
	if( GPIMIsEnableMenuFunction() == FALSE ){
		return 0;
	}

	return GetSystemMetrics( SM_CYMENU );
}

long GPIMGetToolBarHeight( void )
{
	RECT rcToolBar;

	memset( &rcToolBar, 0, sizeof(rcToolBar) );

	if( GPIMIsEnableMenuFunction() == FALSE ){
		return 0;
	}

	if( s_hToolBar ){
		GetWindowRect( s_hToolBar, &rcToolBar);
	}

	return rcToolBar.bottom  - rcToolBar.top;
}

/*
 *	<summary>		:	EXEが存在するフォルダ取得処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	EXEが存在するフォルダの絶対パス
 *
 *	<description>	:	EXEが存在するフォルダを取得する。
 *						
 */
LPCTSTR GPIMGetWorkFolder( void )
{
	return szWorkFolder;
}

/*
 *	<summary>		:	CONIFIN.INI取得処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	EXEが存在するフォルダの絶対パス
 *
 *	<description>	:	CONIFIN.INIの絶対パスを取得する。
 *						
 */
LPCTSTR GPIMGetConfigPath( void )
{
	return szConfigPath;
}

/*
 *	<summary>		:	文字列が10進数値かどうか確認
 *
 *	<parameter>		:	lpszString:確認する文字列
 *
 *	<return>		:	FALSE:10進数値の文字列ではない
 *						TRUE:10進数値の文字列
 *
 *	<description>	:	指定した文字列が10進数値のみでできているかする
 *						
 */
BOOL GPIMIsDigitString( LPCTSTR lpszString )
{
	unsigned int nIndex = 0;
	unsigned int nLength = 0;
	
	nLength = _tcslen(lpszString);
	if( nLength == 0 ){
		return FALSE;
	}
	
	for( nIndex = 0; nIndex < nLength; nIndex++ ){
		if( !_istdigit( lpszString[nIndex] ) ){
			return FALSE;
		}
	}
	
	return TRUE;
}

/*
 *	<summary>		:	コンボボックスリストへパネルID追加
 *
 *	<parameter>		:	hSelectPageCombo:追加対象のコンボボックス
 *						bOnlyShowPanel:追加対象が表示中のパネルかどうか
 *							FALSE:すべてのパネル
 *							TRUE:表示中のパネル
 *
 *	<return>		:	なし
 *
 *	<description>	:	指定したコンボボックスのリストにパネルIDを追加する。
 *						すべてのパネルIDを登録するか表示中のパネルIDを登録
 *						するかが選択可能。
 *						各行に付加情報としてパネル/ウィンドウの区分とINIの
 *						インデックス番号を格納
 *						
 */
void GPIMAddPanelID( HWND hSelectPageCombo, BOOL bOnlyShowPanel  )
{
	/* 変数の宣言 */
	UINT uiIndex = 0;
	UINT uiPanelNum = 0;
	UINT uiPageID = 0;
	LRESULT lListIndex = 0;
	TCHAR szIDString[MAX_ID_LENGTH+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szIDString, 0, sizeof(szIDString) );
	memset( szSection, 0, sizeof(szSection) );
	
	/* セクションを生成 */
	_stprintf( szSection, SECTION_SCREEN, GPIMGetActiveScreenIndex() );
	uiPanelNum = GetPrivateProfileInt( szSection, KEY_GPANEL_NUM, 0, GPIMGetConfigPath() );
	
	/* コンボボックスのリストに表示中のパネルIDを登録 */
	for( uiIndex = 0; uiIndex < uiPanelNum; uiIndex++ ){
		/* セクションを生成 */
		_stprintf( szSection, SECTION_GPANEL, GPIMGetActiveScreenIndex(), uiIndex );
		
		/* パネルID文字列とパネル番号を取得 */
		GetPrivateProfileString( szSection, KEY_ID, TEXT(""), szIDString, MAX_ID_LENGTH, GPIMGetConfigPath() );
		uiPageID = GetPrivateProfileInt( szSection, KEY_IDVALUE, 0, GPIMGetConfigPath() );
		
		/* ID文字列がない場合は登録しない */
		if( _tcslen(szIDString) == 0 ){
			continue;
		}
		
		/* 表示中のパネル以外は登録しない */
		if( ( bOnlyShowPanel == TRUE ) && ( GPIMSIsShowPanel( uiPageID ) == FALSE ) ){
			continue;
		}
		
		/* ID文字列の登録処理。 */
		lListIndex = SendMessage( hSelectPageCombo , CB_ADDSTRING , 0 , (LPARAM)szIDString );
		if( CB_ERR != lListIndex ){
			SendMessage( hSelectPageCombo , CB_SETITEMDATA , (WPARAM)lListIndex , (LPARAM)MAKEPAGEINFO( 0L, uiIndex ) );
		}
		
		if( bOnlyShowPanel == TRUE ){
			break;
		}
	}

	if( 0 == SendMessage( hSelectPageCombo , CB_GETCOUNT , (WPARAM)0L , (LPARAM)0L ) ){//1項目もない場合
		/* 空白を登録しておく */
		lListIndex = SendMessage( hSelectPageCombo , CB_ADDSTRING , 0 , (LPARAM)szIDString );
	}

}

/*
 *	<summary>		:	コンボボックスリストへウィンドウID追加
 *
 *	<parameter>		:	hSelectPageCombo:追加対象のコンボボックス
 *						bOnlyShowPanel:追加対象が表示中のウィンドウかどうか
 *							FALSE:すべてのウィンドウ
 *							TRUE:表示中のウィンドウ
 *
 *	<return>		:	なし
 *
 *	<description>	:	指定したコンボボックスのリストにウィンドウIDを追加する。
 *						すべてのウィンドウIDを登録するか表示中のウィンドウIDを登録
 *						するかが選択可能。
 *						各行に付加情報としてパネル/ウィンドウの区分とINIの
 *						インデックス番号を格納
 *						
 */
void GPIMAddWindowID( HWND hSelectPageCombo, BOOL bOnlyShowWindow )
{
	/* 変数の宣言 */
	UINT uiIndex = 0;
	UINT uiWindowNum = 0;
	UINT uiPageNo = 0;
	LRESULT lListIndex = 0;
	TCHAR szIDString[MAX_ID_LENGTH+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szIDString, 0, sizeof(szIDString) );
	memset( szSection, 0, sizeof(szSection) );
	
	/* セクションを生成 */
	_stprintf( szSection, SECTION_SCREEN, GPIMGetActiveScreenIndex() );
	uiWindowNum = GetPrivateProfileInt( szSection, KEY_GWINDOW_NUM, 0, GPIMGetConfigPath() );
	
	/* コンボボックスのリストに表示中のウィンドウIDを登録 */
	for( uiIndex = 0; uiIndex < uiWindowNum; uiIndex++ ){
		/* セクションを生成 */
		_stprintf( szSection, SECTION_GWINDOW, GPIMGetActiveScreenIndex(), uiIndex );
		
		/* パネルID文字列とパネル番号を取得 */
		GetPrivateProfileString( szSection, KEY_ID, TEXT(""), szIDString, MAX_ID_LENGTH, GPIMGetConfigPath() );
		uiPageNo = GetPrivateProfileInt( szSection, KEY_NO, 0, GPIMGetConfigPath() );
		
		/* ID文字列がない場合は登録しない */
		if( _tcslen(szIDString) == 0 ){
			continue;
		}
		
		if( (bOnlyShowWindow == TRUE) && (GPIMSIsShowWindow( uiPageNo ) == FALSE) ){
			continue;
		}	
		
		/* ID文字列の登録処理。パネル番号は各Itemの付加情報として管理 */
		lListIndex = SendMessage( hSelectPageCombo , CB_ADDSTRING , 0 , (LPARAM)szIDString );
		if( CB_ERR != lListIndex ){
			SendMessage( hSelectPageCombo , CB_SETITEMDATA , (WPARAM)lListIndex , (LPARAM)MAKEPAGEINFO( 1L, uiIndex ) );
		}
	}

	if( 0 == SendMessage( hSelectPageCombo , CB_GETCOUNT , (WPARAM)0L , (LPARAM)0L ) ){//1項目もない場合
		/* 空白を登録しておく */
		memset( szIDString, 0, sizeof(szIDString) );
		lListIndex = SendMessage( hSelectPageCombo , CB_ADDSTRING , 0 , (LPARAM)szIDString );
	}

}

/*
 *	<summary>		:	コンボボックスリストへアニメーションID追加
 *
 *	<parameter>		:	hSelectPageCombo:追加対象のコンボボックス
 *						bWindow:対象がウィンドウかどうか
 *						uiIndex:INIのインデックス番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	指定したコンボボックスのリストにパネル/ウィンドウが持つ
 *						アニメーションIDを追加する。
 *						
 */
void GPIMResetAnimationID( HWND hSelectAnimationCombo, BOOL bWindow, unsigned int uiIndex )
{
	/* 変数の宣言 */
	LRESULT lListIndex = 0;
	unsigned int uiAnimationNum = 0;
	unsigned int uiAnimationNo = 0;
	TCHAR szIDString[MAX_ID_LENGTH];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	TCHAR szKey[MAX_KEY_LENGTH];

	/* 変数の初期化 */
	memset( szIDString, 0, sizeof(szIDString) );
	memset( szSection, 0, sizeof(szSection) );
	memset( szKey, 0, sizeof(szKey) );
	
	/* コンボボックスのリストクリア */
	SendMessage( hSelectAnimationCombo , CB_RESETCONTENT , 0, 0 );
	
	/* セクションを生成 */
	if( bWindow == FALSE ){
		/* パネル */
		_stprintf( szSection, SECTION_GPANEL, GPIMGetActiveScreenIndex(), uiIndex );
	}else{
		/* ウィンドウ */
		_stprintf( szSection, SECTION_GWINDOW, GPIMGetActiveScreenIndex(), uiIndex );
	}
	uiAnimationNum = GetPrivateProfileInt( szSection, KEY_ANIMATION_NUM, 0, GPIMGetConfigPath() );

	/* コンボボックスのリストにアニメーションIDを登録 */
	for( uiIndex = 0; uiIndex < uiAnimationNum; uiIndex++ ){

		/* アニメーションID文字列とアニメーション番号を取得 */
		_stprintf( szKey , KEY_ANIMATION_ID, uiIndex);
		GetPrivateProfileString( szSection, szKey, TEXT(""), szIDString, MAX_ID_LENGTH, GPIMGetConfigPath() );
		
		_stprintf( szKey , KEY_ANIMATION_NO, uiIndex);
		uiAnimationNo = GetPrivateProfileInt( szSection, szKey, 0, GPIMGetConfigPath() );
		
		/* ID文字列がない場合は登録しない */
		if( _tcslen(szIDString) == 0 ){
			continue;
		}
		
		/* ID文字列の登録処理。アニメーション番号は各Itemの付加情報として管理 */
		lListIndex = SendMessage( hSelectAnimationCombo , CB_ADDSTRING , 0 , (LPARAM)szIDString );
		if( CB_ERR != lListIndex ){
			SendMessage( hSelectAnimationCombo , CB_SETITEMDATA , (WPARAM)lListIndex , uiAnimationNo );
		}
	}

	if( 0 == SendMessage( hSelectAnimationCombo , CB_GETCOUNT , (WPARAM)0L , (LPARAM)0L ) ){//1項目もない場合
		/* 空白を登録しておく */
		lListIndex = SendMessage( hSelectAnimationCombo , CB_ADDSTRING , 0 , (LPARAM)szIDString );
	}

}

unsigned short GPIMGetPageNo( unsigned long ulPageInfo )
{
	unsigned short usPageNo = 0;
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szSection, 0, sizeof(szSection) );

	/* 画面番号を取得 */
	if( ISWINDOW( ulPageInfo ) == 0 ){
		/* パネル */
		_stprintf( szSection, SECTION_GPANEL, GPIMGetActiveScreenIndex(), GETINDEX(ulPageInfo) );
	}else{
		/* ウィンドウ */
		_stprintf( szSection, SECTION_GWINDOW, GPIMGetActiveScreenIndex(), GETINDEX(ulPageInfo) );
	}
	usPageNo = GetPrivateProfileInt( szSection, KEY_NO, INVALID_PAGENO, GPIMGetConfigPath() );

	return usPageNo;
}

void GPIMSetUpToolTipText( LPTOOLTIPTEXT lpToopTipText )
{
	lpToopTipText->hinst = GPIMGetResourceHandle();

	switch( lpToopTipText->hdr.idFrom ){
		case IDM_SHOWPANEL:
		case IDM_OPENWINDOW:
		case IDM_CLOSEWINDOW:
		case IDM_SELECTANIMATION:
		case IDM_STARTANIMATION:
		case IDM_STOPANIMATION:
		case IDM_CAPTURESCREEN:
		case IDM_CAPTURESCREEN_SETTING:
		case IDM_PAUSEANIMATION:
		case IDM_ANIMATION_SINGLE_FRAME_PLAY:
		case IDM_EXEC_VPANEL:
		case IDM_GUICONTROL_TOOL:
		case ID_ZOOM_IN:
		case ID_ZOOM_OUT:
			lpToopTipText->lpszText 
				= MAKEINTRESOURCE( lpToopTipText->hdr.idFrom );
			break;
		default:
			break;
	}

}

short GPIMCheckValue( LPCTSTR lpszValue, unsigned long ulMinValue, unsigned long ulMaxValue )
{
	/* 変数の宣言 */
	unsigned long ulValue = 0;
	TCHAR szMaxValue[MAX_VALUE_LENGTH+1];

	/* 変数の初期化 */
	memset( szMaxValue, 0, sizeof(szMaxValue) );

	/* 入力された文字列が10進数値か確認 */
	if( GPIMIsDigitString( lpszValue ) == FALSE ){
		return GPIM_ERR_INVALID_STRING;
	}

	/* 入力された文字数を確認 */
	_itot(ulMaxValue,szMaxValue,10);
	if( _tcslen( lpszValue ) > _tcslen(szMaxValue) ){
		return GPIM_ERR_INVALID_STRING_LENGTH;
	}

	/* 入力された文字数を確認 */
	ulValue = _ttol( lpszValue );
	if( ulValue < ulMinValue || ulValue > ulMaxValue ){
		return GPIM_ERR_OUT_OF_RANGE;
	}

	return GPIM_NO_ERROR;
}

/*
 *	<summary>		:	リソースメッセージ表示処理
 *
 *	<parameter>		:	hWnd:ウィンドウハンドル
 *						nResourceID:文字列リソースID
 *						uType:メッセージボックスの各種設定
 *
 *	<return>		:	MessageBox関数の戻り値
 *
 *	<description>	:	指定したリソースDLLの文字列をロードしメッセージを表示する。
 *						メッセージの最大文字数はMAX_MESSAGE_LENGTHにて定義　
 *						
 */
int GPIMMessageBox( HWND hWnd, unsigned int nResourceID, UINT uType )
{
	/* 変数の宣言 */
	TCHAR szMessage[MAX_MESSAGE_LENGTH+1];

	/* 変数の初期化 */
	memset( szMessage, 0, sizeof(szMessage) );
	
	/* リソース文字列のロード */
	if( !LoadString( GPIMGetResourceHandle(), nResourceID, szMessage, MAX_MESSAGE_LENGTH ) ){
		return 0;
	}
	
	/* メッセージの表示 */
	return MessageBox( hWnd, szMessage, TITLE, uType );
}

/*
 *	<summary>		:	コンボボックスリストへシナリオID追加
 *
 *	<parameter>		:	hSelectPageCombo:追加対象のコンボボックス
 *						bWindow:対象がウィンドウかどうか
 *						uiIndex:INIのインデックス番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	指定したコンボボックスのリストにパネル/ウィンドウが持つ
 *						シナリオIDを追加する。
 *						
 */
void GPIMResetScenarioID( HWND hSelectScenarioCombo, BOOL bWindow, unsigned int uiIndex )
{
	/* 変数の宣言 */
	LRESULT lListIndex = 0;
	unsigned int uiScenarioNum = 0;
	unsigned int uiScenarioNo = 0;
	TCHAR szIDString[MAX_ID_LENGTH*2+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	TCHAR szKey[MAX_KEY_LENGTH];

	/* 変数の初期化 */
	memset( szIDString, 0, sizeof(szIDString) );
	memset( szSection, 0, sizeof(szSection) );
	memset( szKey, 0, sizeof(szKey) );
	
	/* コンボボックスのリストクリア */
	SendMessage( hSelectScenarioCombo, CB_RESETCONTENT, 0, 0 );
	
	/* セクションを生成 */
	if( bWindow == FALSE ){
		
		/* パネル */
		_stprintf( szSection, SECTION_GPANEL, GPIMGetActiveScreenIndex(), uiIndex );
	}else{

		/* ウィンドウ */
		_stprintf( szSection, SECTION_GWINDOW, GPIMGetActiveScreenIndex(), uiIndex );
	}
	uiScenarioNum = GetPrivateProfileInt( szSection, KEY_SCENARIO_NUM, 0, GPIMGetConfigPath() );
	if( !bDependPanel ){
		uiScenarioNum = GetPrivateProfileInt( SECTION_GSCREEN, KEY_SCENARIO_NUM, 0, GPIMGetConfigPath() );

		/* コンボボックスのリストにシナリオIDを登録 */
		for( uiIndex = 0; uiIndex < uiScenarioNum; uiIndex++ ){
			
			/* シナリオID文字列とシナリオ番号を取得 */
			_stprintf( szKey , KEY_SCENARIO_ID, uiIndex);
			GetPrivateProfileString( SECTION_GSCREEN, szKey, TEXT(""), szIDString, MAX_ID_LENGTH*2+1, GPIMGetConfigPath() );
			_stprintf( szKey , KEY_SCENARIO_NO, uiIndex);
			uiScenarioNo = GetPrivateProfileInt( SECTION_GSCREEN, szKey, 0, GPIMGetConfigPath() );
			
			/* ID文字列がない場合は登録しない */
			if( _tcslen(szIDString) == 0 ){
				continue;
			}
			
			/* ID文字列の登録処理。シナリオ番号は各Itemの付加情報として管理 */
			lListIndex = SendMessage( hSelectScenarioCombo, CB_ADDSTRING, 0 , (LPARAM)szIDString );
			if( CB_ERR != lListIndex ){
				SendMessage( hSelectScenarioCombo , CB_SETITEMDATA , (WPARAM)lListIndex , uiScenarioNo );
			}
		}		
	}else{

		/* コンボボックスのリストにシナリオIDを登録 */
		for( uiIndex = 0; uiIndex < uiScenarioNum; uiIndex++ ){
			
			/* シナリオID文字列とシナリオ番号を取得 */
			_stprintf( szKey , KEY_SCENARIO_ID, uiIndex);
			GetPrivateProfileString( szSection, szKey, TEXT(""), szIDString, MAX_ID_LENGTH*2+1, GPIMGetConfigPath() );
			_stprintf( szKey , KEY_SCENARIO_NO, uiIndex);
			uiScenarioNo = GetPrivateProfileInt( szSection, szKey, 0, GPIMGetConfigPath() );
			
			/* ID文字列がない場合は登録しない */
			if( _tcslen(szIDString) == 0 ){
				continue;
			}
			
			/* ID文字列の登録処理。シナリオ番号は各Itemの付加情報として管理 */
			lListIndex = SendMessage( hSelectScenarioCombo, CB_ADDSTRING, 0 , (LPARAM)szIDString );
			if( CB_ERR != lListIndex ){
				SendMessage( hSelectScenarioCombo , CB_SETITEMDATA , (WPARAM)lListIndex , uiScenarioNo );
			}
		}
	}

	

	if( 0 == SendMessage( hSelectScenarioCombo , CB_GETCOUNT , (WPARAM)0L , (LPARAM)0L ) ){//1項目もない場合
		
		/* 空白を登録しておく */
		lListIndex = SendMessage( hSelectScenarioCombo , CB_ADDSTRING , 0 , (LPARAM)szIDString );
	}
}


/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *						
 */
signed short GPIMStartupVpanel( void )
{	
	STARTUPINFO si;	
	PROCESS_INFORMATION pi;
	int iCretP;
	TCHAR szPath[_MAX_PATH];
//	TCHAR szDrive[_MAX_DRIVE];
//	TCHAR szDir[_MAX_DIR];
	TCHAR szCommandLine[_MAX_PATH];
	BOOL bExistMenu = false;
	HKEY hKey;
	TCHAR szSubKey[MAX_KEY_LENGTH];
	DWORD dLength = MAX_PATH;
	
	//変数初期化
	memset( szPath, 0, _MAX_PATH );
//	memset( szDrive, 0, _MAX_DRIVE );
//	memset( szDir, 0, _MAX_DIR );
	memset( szSubKey, 0, MAX_KEY_LENGTH );
	_tcscpy( szSubKey, SUBKEY_INVOKE_VPANEL );
	ZeroMemory(&si,sizeof(si));
	ZeroMemory(&pi,sizeof(pi));	
	
	RegOpenKeyEx( HKEY_LOCAL_MACHINE, szSubKey, 0, KEY_READ, &hKey );
	RegQueryValueEx( hKey, TEXT("VpanelPath"), NULL, NULL, (LPBYTE)szPath, &dLength );
	_tcscat( szPath, TEXT("\\Vpanel.exe") );
	//Module CurrentPath取得用
	TCHAR currentPath[MAX_PATH+1];
	
	//Module CurrentPath Split用
	TCHAR szDrive[_MAX_DRIVE+1];
	TCHAR szDir[_MAX_DIR+1];
	TCHAR szFName[_MAX_FNAME+1];
	TCHAR szExt[_MAX_EXT+1];
	
	GetModuleFileName(NULL,currentPath,MAX_PATH);
	_tsplitpath( currentPath, szDrive, szDir, szFName, szExt );
	memset( currentPath, 0, _MAX_PATH+1 );
	// GPIMenu.iniのフルパスを生成
	_tmakepath( currentPath, szDrive, szDir, _TEXT("GPIMenu"), _TEXT(".ini") );
	

	_tcscpy( szCommandLine, TEXT("OpenVpanel") );
	_tcscat( szCommandLine, TEXT(" -f ") );

	_tcscat( szCommandLine, TEXT(" \"") );

	_tcscat( szCommandLine, currentPath );

	_tcscat( szCommandLine, TEXT("\"") );

	iCretP = ::CreateProcess( szPath, szCommandLine, NULL, NULL, false, 0, NULL, NULL, &si, &pi );
	
	VPanelList.push_back(pi.dwProcessId);

	return iCretP;
}

void GPIMAddLocaleID( HWND hSelectPageCombo )
{
	/* 変数の宣言 */
	UINT uiIndex = 0;
	UINT uiLocaleNum = 0;
	LRESULT lListIndex = 0;
	TCHAR szNameString[MAX_ID_LENGTH+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	TCHAR szKey[MAX_KEY_LENGTH];
	
	/* 変数の初期化 */
	memset( szNameString, 0, sizeof(szNameString) );
	memset( szSection, 0, sizeof(szSection) );
	memset( szKey, 0, sizeof(szKey) );
	
	/* セクションを生成 */
	_stprintf( szSection, SECTION_SCREEN, GPIMGetActiveScreenIndex() );
	uiLocaleNum = GetPrivateProfileInt( szSection, KEY_LOCALE_NUM, 0, GPIMGetConfigPath() );
	
	for( uiIndex = 0; uiIndex < uiLocaleNum; uiIndex++ ){
		
		/* ロケールの名前を取得 */
		_stprintf( szKey , KEY_LOCALE_NAME, uiIndex);
		GetPrivateProfileString( szSection, szKey, TEXT(""), szNameString, MAX_ID_LENGTH, GPIMGetConfigPath() );
		
		/* 名前がない場合は登録しない */
		if( _tcslen(szNameString) == 0 ){
			continue;
		}
		
		/* 名前の登録処理。*/
		lListIndex = SendMessage( hSelectPageCombo, CB_ADDSTRING, 0 , (LPARAM)szNameString );
	}
}

void GPIMSetTimerStatus( BOOL bEanble )
{
	bEnableTimer = bEanble;
}

BOOL GPIMIsTimerEnable( void )
{
	return bEnableTimer;
}

/* GUI制御ツールClose時のコールバック */
void OnCloseGUIController(void)
{
	g_GUICtrlWnd=0;
}

#ifdef	__cplusplus
};
#endif//__cplusplus


