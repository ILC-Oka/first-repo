#ifndef _GPIMENU_H
#define _GPIMENU_H

#include "commctrl.h"

/* GPIメニュー機能用定義 */ 
#ifdef	__cplusplus
extern "C" {
#endif/* __cplusplus */

/* INIファイル関連 */	
#define SECTION_GPANEL			_TEXT("GSCREEN%03d_GPANEL%03d")
#define SECTION_GWINDOW			_TEXT("GSCREEN%03d_GWINDOW%03d")
#define SECTION_CAPTURE			_TEXT("CAPTURE")
#define SECTION_GSCREEN			_TEXT("SCREEN")
	
#define KEY_USE_ANIMATION		_TEXT("USE_ANIMATION")
#define KEY_GPANEL_NUM			_TEXT("GPANEL_NUM")
#define KEY_GWINDOW_NUM			_TEXT("GWINDOW_NUM")
#define KEY_ANIMATION_NUM		_TEXT("ANIMATION_NUM")
#define KEY_ID					_TEXT("ID")
#define KEY_NO					_TEXT("NO")
#define KEY_IDVALUE				_TEXT("IDVALUE")
#define KEY_ANIMATION_ID		_TEXT("ANIMATION_ID%03d")
#define KEY_ANIMATION_NO		_TEXT("ANIMATION_NO%03d")
#define KEY_SCENARIO_NUM        _TEXT("GUISCENARIO_NUM")
#define KEY_SCENARIO_ID 		_TEXT("GUISCENARIO_ID%03d")
#define KEY_SCENARIO_NO	    	_TEXT("GUISCENARIO_NO%03d")
#define KEY_LOCALE_NUM          _TEXT("LOCALE_NUM")
#define KEY_LOCALE_NAME         _TEXT("LOCALE_NAME%02d")
#define KEY_FILEPREFIX			_TEXT("FILEPREFIX")
#define KEY_FILENUMBER			_TEXT("FILENUMBER")
#define KEY_SAVEFOLDER			_TEXT("SAVEFOLDER")

#define SUBKEY_INVOKE_VPANEL	_TEXT("SOFTWARE\\ILC\\GENWARE3\\Info")

#define MAX_ID_LENGTH			32
#define MAX_SECTION_LENGTH		32
#define MAX_KEY_LENGTH			32
#define MAX_FILEPREFIX_LENGTH	16
#define MAX_FILENUMBER_LENGTH	16
#define MAX_SAVEFOLDER_LENGTH	200
#define DEFAULT_FILEPREFIX		_TEXT("Capture")
#define DEFAULT_FILENUMBER		0
#define DEFAULT_SAVEFOLDER		_TEXT("Capture\\")
#define INVALID_PAGENO			0xFFFFFFFF
	
#define MAX_PAGE_NO				65535
#define MIN_PAGE_NO				0
#define MAX_ANIMATION_NO				65535
#define MIN_ANIMATION_NO				1

#define MAX_FILENUMBER			65535
#define MIN_FILENUMBER			0

#define MAX_MESSAGE_LENGTH		1024
#define MAX_VALUE_LENGTH		64
	
#define MAKEPAGEINFO( ulWindow, ulIndex)\
	((( 0x0000FFFF & ulWindow ) << 16) | ( 0x0000FFFF & ulIndex ))
	
#define ISWINDOW( pageinfo ) (HIWORD(pageinfo))
#define GETINDEX( pageinfo ) (LOWORD(pageinfo))

#define GPIM_NO_ERROR						0
#define GPIM_ERR_INVALID_STRING				1
#define GPIM_ERR_INVALID_STRING_LENGTH		2
#define GPIM_ERR_OUT_OF_RANGE				3

#define GPIM_MENU_ANIMATION_INDEX				2
#define GPIM_SUBMENU_ANIMATION_SELECT_INDEX		0
#define GPIM_SUBMENU_ANIMATION_START_INDEX		1
#define GPIM_SUBMENU_ANIMATION_STOP_INDEX		2

// スクリーン情報
typedef struct tagGPIScreen{
	HBITMAP hScreenDibSection;
}GPIScreen;
	
BOOL GPIMInitMenuFunction( HINSTANCE hInstance );
void GPIMExitMenuFunction( void );
BOOL GPIMIsEnableMenuFunction( void );
HWND GPIMCreateMainFrame( LPCTSTR lpszTitle, short nWidth, short nHeight, DWORD dwStyle );
void GPIMSetChildWindow( HWND hChild );

void GPIMSetMenu( HWND hWnd );
void GPIMSetToolBar( HWND hWnd );
long FAR PASCAL GPIMMenuWindowProc( HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam );
long GPIMGetMenuHeight( void );
long GPIMGetToolBarHeight( void );
void GPIMSetUpToolTipText( LPTOOLTIPTEXT lpToopTipText );
signed short GPIMImplementGUIScenario( unsigned short usPageNo, unsigned short usScenarioNo, short bDependPanel );

void GPIMSetTimerStatus( BOOL bEanble );
BOOL GPIMIsTimerEnable();


/* メッセージボックス関数 */
int GPIMMessageBox( HWND hWnd, unsigned int nResourceID, UINT uType );

/* リソースDLL関連 */
BOOL GPIMLoadResourceModule( void );
void GPIMFreeResourceModule( void );
HINSTANCE GPIMGetResourceHandle( void );

/* スクリーンキャプチャ関連 */
BOOL GPIMInitCaptureScreen( void );
void GPIMExitCaptureScreen( void );
void GPIMCaptureScreen( void );

/* スクリーン情報 */
BOOL GPIMInitScreen( void );
BOOL GPIMSetActiveScreenIndex( int nIndex );
int GPIMGetActiveScreenIndex( void );
BOOL GPIMSetScreenBitmap( int nIndex, const HBITMAP hScreenDibSection );
const HBITMAP GPIMGetScreenBitmap( int nIndex );

/* 内部関数 */
LPCTSTR GPIMGetWorkFolder( void );
LPCTSTR GPIMGetConfigPath( void );
BOOL GPIMIsDigitString( LPCTSTR lpszString );
void GPIMAddPanelID( HWND hSelectPageCombo, BOOL bOnlyShowPanel  );
void GPIMAddWindowID( HWND hSelectPageCombo, BOOL bOnlyShowWindow );
unsigned short GPIMGetPageNo( unsigned long ulPageInfo );
void GPIMResetAnimationID( HWND hSelectAnimationCombo, BOOL bWindow, unsigned int uiIndex );
void GPIMResetScenarioID( HWND hSelectScenarioCombo, BOOL bWindow, unsigned int uiIndex );
short GPIMCheckValue( LPCTSTR lpszValue, unsigned long ulMinValue, unsigned long ulMaxValue );
void GPIMAddLocaleID( HWND hSelectPageCombo );

/* GPIMenuサポート関数*/
/* 本関数はメニュー実現のために、GCWin/GWinに組み込んでいる関数である。*/
short GPIMSShowPanel( unsigned short usPanelNo );
void GPIMSCreateGWindow( unsigned short usWindowNo );
signed short GPIMSCloseGWindow( unsigned short usWindowNo );
signed short GPIMSIsShowPanel( unsigned short usPageNo );
signed short GPIMSIsShowWindow( unsigned short usPageNo );
signed short GPIMSSelectPanelAnimation( unsigned short usPageID, unsigned short usAnimationNo );
signed short GPIMSSelectWindowAnimation( unsigned short usPageNo, unsigned short usAnimationNo );
signed short GPIMSStartAnimation( void );
signed short GPIMSStopAnimation( void );
signed short GPIMSPauseAnimation( void );
signed short GPIMSSingleFramePlayAnimation( void );
signed short GPIMStartupVpanel( void );
short GRCSetLocale( unsigned char ucNewLocale );
signed short GPIMUpdate( unsigned short ucNewLocale );
unsigned short GPIMGetCurrentLocale( void );
BOOL LoadGpimenuInfo();
void OnCloseGUIController(void);

	
#ifdef	__cplusplus
};
#endif/* __cplusplus */


#endif /* _GPIMENU_H */