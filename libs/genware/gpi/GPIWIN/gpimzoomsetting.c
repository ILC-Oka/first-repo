/*
* $(s)
* ファイル名
*			gpimzoomsetting.c
*
* 機能
*			zoom setting dialog
*
* 主関数
*			GPIMZoomSettingDlg()	- ウィンドウクローズダイアログ
*			InitDialog()		- ダイアログ初期化
*			OnOK()				- OKボタン押下処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.10.09   hanbo          )
*				- zoom in/out process
*
*/
#include <windows.h>
#include <stdio.h>
#include "resource.h"
#include <genifa.h>
#include <gevent.h>
#include <gwin.h>
#include "tchar.h"
#include "gpidefine.h"
#include "gpimenu.h"

int ngZoom;
int ngChangeZoom;
static BOOL s_bAutoAdjust;
static BOOL s_bSpecifyZoom;
extern HWND s_hViewWnd;

static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

extern void SetScale( int nScale );


/*
 *	<summary>		:	
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	
 *						
 */
LRESULT CALLBACK GPIMZoomSettingDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	int nScale = 100;
	TCHAR szZoom[5];
	memset( szZoom, 0, sizeof(TCHAR)  );
	if( !hDlg ){
		return FALSE;
	}
	
	switch( message )
	{
	case WM_INITDIALOG:
		/* タイマイベントでイベントキューがあふれるためダイアログ表示中はタイマを停止 */
		GPIMSetTimerStatus( FALSE );
		return InitDialog( hDlg,message,wParam,lParam );
		break;
		
	case WM_COMMAND:
		switch( LOWORD(wParam) )
		{
		case IDOK:
			if( OnOK( hDlg, message, wParam, lParam ) == FALSE ){
				//EndDialog( hDlg, LOWORD(wParam) );
				/* ダイアログ終了時タイマを再開 */
				GPIMSetTimerStatus( TRUE );
				return FALSE;
			}
			EndDialog( hDlg, LOWORD(wParam) );
			/* ダイアログ終了時タイマを再開 */
			GPIMSetTimerStatus( TRUE );
			return TRUE;			
			break;
		case IDCANCEL:
			EndDialog(hDlg, LOWORD(wParam));
			/* ダイアログ終了時タイマを再開 */
			GPIMSetTimerStatus( TRUE );
			return TRUE;
			break;
		case IDR_AUTO_ADJUST:
			s_bAutoAdjust = TRUE;
			s_bSpecifyZoom = FALSE;
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), FALSE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), FALSE );
			break;
		case IDR_ADJUST_400:
			nScale = 400;
			_itot( nScale, szZoom, 10 );
			SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szZoom );	
			s_bAutoAdjust = FALSE;
			s_bSpecifyZoom = FALSE;
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), FALSE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), FALSE );
			break;
		case IDR_ADJUST_200:
			nScale = 200;
			_itot( nScale, szZoom, 10 );
			SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szZoom );
			s_bAutoAdjust = FALSE;
			s_bSpecifyZoom = FALSE;
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), FALSE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), FALSE );
			break;
		case IDR_ADJUST_100:
			nScale = 100;
			_itot( nScale, szZoom, 10 );
			SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szZoom );
			s_bAutoAdjust = FALSE;
			s_bSpecifyZoom = FALSE;
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), FALSE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), FALSE );
			break;
		case IDR_ADJUST_66:
			nScale = 66;
			_itot( nScale, szZoom, 10 );
			SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szZoom );
			s_bAutoAdjust = FALSE;
			s_bSpecifyZoom = FALSE;
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), FALSE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), FALSE );
			break;
		case IDR_ADJUST_50:
			nScale = 50;
			_itot( nScale, szZoom, 10 );
			SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szZoom );
			s_bAutoAdjust = FALSE;
			s_bSpecifyZoom = FALSE;
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), FALSE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), FALSE );
			break;
		case IDR_ADJUST_33:
			nScale = 33;
			_itot( nScale, szZoom, 10 );
			SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szZoom );
			s_bAutoAdjust = FALSE;
			s_bSpecifyZoom = FALSE;
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), FALSE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), FALSE );
			break;	
		case IDR_SPECIFY_ADJUST:
			EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), TRUE );
			EnableWindow( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), TRUE );
			s_bAutoAdjust = FALSE;
			s_bSpecifyZoom = TRUE;
			break;	
		default:
			return FALSE;
			break;					
		}
		break;
	default:
		return FALSE;
		break;
	}
    return TRUE;
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *						
 *
 *	<description>	:	
 *						
 *						
 */
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	TCHAR szPath[_MAX_PATH];
	TCHAR szDrive[_MAX_DRIVE];
	TCHAR szDir[_MAX_DIR];
	TCHAR szFName[_MAX_FNAME];
	TCHAR szExt[_MAX_EXT];
	TCHAR szFileDirectory[_MAX_PATH];
	TCHAR szSpecifyZoom[4];
	int iZoom = 100;
	int iChange = 5;
	TCHAR szChage[4]; 
	int iSpecficZoom = 100;
	if( !hDlg ){
		return FALSE;
	}
	s_bAutoAdjust = FALSE;
	s_bSpecifyZoom = FALSE;
	//変数初期化
	memset( szPath, 0, _MAX_PATH );
	memset( szDrive, 0, _MAX_DRIVE );
	memset( szDir, 0, _MAX_DIR );
	memset( szFName, 0, _MAX_FNAME );
	memset( szExt, 0, _MAX_EXT );
	memset( szFileDirectory, 0, _MAX_PATH );
	memset( szChage ,0 , 4 );
	
	// GPIMenu.iniのフルパスを生成
	GetModuleFileName( NULL, szPath, _MAX_PATH );
	_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
	_tcscat( szFileDirectory, szPath );
	_tcscat( szFileDirectory, szDrive );
	_tcscat( szFileDirectory, szDir );
	_tmakepath( szPath, szDrive, szDir, _TEXT("GPIMenu"), _TEXT(".ini") );
	
	//GPIMenu.ini読出
	iZoom = GetPrivateProfileInt( SECTION_ZOOM, KEY_ZOOM, DEFAULT_ZOOM, szPath );
	iChange = GetPrivateProfileInt( SECTION_ZOOM, KEY_CHANGE_VALUE, DEFAULT_CHANGE_VALUE, szPath );
	
	switch( iZoom ){
	case 400:
		SendMessage( GetDlgItem(hDlg, IDR_ADJUST_400), BM_SETCHECK, 1, 0);
		break;
	case 200:
		SendMessage( GetDlgItem(hDlg, IDR_ADJUST_200), BM_SETCHECK, 1, 0);
		break;
	case 100:
		SendMessage( GetDlgItem(hDlg, IDR_ADJUST_100), BM_SETCHECK, 1, 0);
		break;
	case 66:
		SendMessage( GetDlgItem(hDlg, IDR_ADJUST_66), BM_SETCHECK, 1, 0);
		break;
	case 50:
		SendMessage( GetDlgItem(hDlg, IDR_ADJUST_50), BM_SETCHECK, 1, 0);
		break;
	case 33:
		SendMessage( GetDlgItem(hDlg, IDR_ADJUST_33), BM_SETCHECK, 1, 0);
		break;
	case -1:
		SendMessage( GetDlgItem(hDlg, IDR_AUTO_ADJUST), BM_SETCHECK, 1, 0);
	SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, _T("100") );
		s_bAutoAdjust = TRUE;
		s_bSpecifyZoom = FALSE;
		break;
	case -2:
		SendMessage( GetDlgItem(hDlg, IDR_SPECIFY_ADJUST), BM_SETCHECK, 1, 0);
		iSpecficZoom = GetPrivateProfileInt( SECTION_ZOOM, KEY_SPECIFY_ZOOM, DEFAULT_ZOOM, szPath );
		_itot( iSpecficZoom, szSpecifyZoom, 10 );
		SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szSpecifyZoom );
		EnableWindow( GetDlgItem(hDlg, IDE_SPECIFY_ZOOM_EDIT), TRUE );
		s_bAutoAdjust = FALSE;
		s_bSpecifyZoom = TRUE;
		break;

	}
	if( iZoom  > 0 ){
		_itot( iZoom , szChage, 10 );
		SetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, szChage );
	}

	_itot( iChange, szChage, 10 );
	SetDlgItemText( hDlg, IDE_SPECIFY_CHANGE_ZOOM, szChage );
	SendMessage( GetDlgItem(hDlg, IDC_ZOOM_EDIT_SPIN), UDM_SETRANGE , 0, MAKELPARAM(800,25) );
	SendMessage( GetDlgItem(hDlg, IDC_CHANGE_ZOOM_SPIN), UDM_SETRANGE , 0, MAKELPARAM(100,5) );
	return TRUE;
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *						
 *
 *	<description>	:	
 *						
 *						
 */
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{	
	TCHAR nScale[5];
	//Mod by shengst 2007/12/30 Unicodeに対応 <<
	TCHAR szError[_MAX_EXT];
	int nZoom = 0;
	int nWidth;
	int nHeight;
	RECT rClient;
	TCHAR szPath[_MAX_PATH];
	TCHAR szDrive[_MAX_DRIVE];
	TCHAR szDir[_MAX_DIR];
	TCHAR szFName[_MAX_FNAME];
	TCHAR szExt[_MAX_EXT];
	TCHAR szTemp[_MAX_PATH];
	unsigned int uiWidthScale = 0;
	unsigned int uiHeightScale = 0;
	
	HWND hChangeZoom = GetDlgItem(hDlg,IDE_SPECIFY_CHANGE_ZOOM);
	HWND hZoomEdit = GetDlgItem(hDlg,IDE_SPECIFY_ZOOM_EDIT);
	
	memset( szPath, 0, _MAX_PATH );
	memset( szDrive, 0, _MAX_DRIVE );
	memset( szDir, 0, _MAX_DIR );
	memset( szFName, 0, _MAX_FNAME );
	memset( szExt, 0, _MAX_EXT );
	memset( szTemp, 0, 4 );
	
	if( !hDlg ){
		return FALSE;
	}

	if( s_bAutoAdjust ){
		
		// Config.iniのフルパスを生成
		GetModuleFileName( NULL, szPath, _MAX_PATH );
		_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
		_tmakepath( szPath, szDrive, szDir, _TEXT("config"), _TEXT(".ini") );
		
		//config.ini読出
		// スクリーンサイズ
		nWidth = GetPrivateProfileInt( SECTION_SCREEN, KEY_WIDTH, DEFAULT_WIDTH, szPath );
		if((nWidth <= 0) || (nWidth > 2560)) {
			nWidth = DEFAULT_WIDTH;
		}
		nHeight = GetPrivateProfileInt( SECTION_SCREEN, KEY_HEIGHT, DEFAULT_HEIGHT, szPath );
		if((nHeight <= 0) || (nHeight > 1920)) {
			nHeight = DEFAULT_HEIGHT;
		}	

		GetClientRect( GetParent(hDlg), &rClient );
		uiWidthScale = ( (rClient.right-rClient.left)*100 ) / nWidth;
		uiHeightScale = ( (rClient.bottom-rClient.top)*100 ) / nHeight;
		if( uiWidthScale > uiHeightScale ){
			ngZoom = uiHeightScale;
		}else{
			ngZoom = uiWidthScale;
		}
		GetDlgItemText( hDlg, IDE_SPECIFY_CHANGE_ZOOM,  nScale, 5 );
		nZoom = _ttoi( nScale );
		if( (nZoom >= 5) && (nZoom <= 100) ){
			ngChangeZoom = nZoom;
		}else{
			LoadString(GPIMGetResourceHandle(),IDS_ZOOM_ADDDEL_ERROR,szError,256);
			if( IDOK == MessageBox(NULL,szError,_T("GENWARE3"),MB_OK|MB_ICONEXCLAMATION) )
			{
				SetFocus( hChangeZoom );
				return FALSE;
			}
			ngChangeZoom = 5;
			SetDlgItemText( hDlg, IDE_SPECIFY_CHANGE_ZOOM, _T("5") );
		}
		SetScale( ngZoom );
		_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
		_tmakepath( szPath, szDrive, szDir, _TEXT("GPIMenu"), _TEXT(".ini") );
		GetPrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, DEFAULT_CAPTURE, szTemp, _MAX_PATH, szPath );
		WritePrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, szTemp, szPath );
		_itot( -1, szTemp, 10 );
		WritePrivateProfileString( SECTION_ZOOM, KEY_ZOOM, szTemp, szPath );
		_itot( ngChangeZoom, szTemp, 10 );
		WritePrivateProfileString( SECTION_ZOOM, KEY_CHANGE_VALUE, szTemp, szPath );
		return TRUE;
	}else if( s_bSpecifyZoom ){
		// 指定の処理
		GetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT, nScale, 5 );
		nZoom = _ttoi( nScale );
		if( (nZoom >= 25) && (nZoom <= 800) ){
			ngZoom = nZoom;
			SetScale( ngZoom );
		}else{
			LoadString(GPIMGetResourceHandle(),IDS_ZOOM_ERROR,szError,256);
			if( IDOK == MessageBox(NULL,szError,_T("GENWARE3"),MB_OK|MB_ICONEXCLAMATION) )
			{
				SetFocus( hZoomEdit );
				return FALSE;
			}
			ngZoom = 100;
			SetScale( ngZoom );
		}
		
		GetDlgItemText( hDlg, IDE_SPECIFY_CHANGE_ZOOM, nScale, 5 );
		nZoom = _ttoi( nScale );
		if( (nZoom >= 5) && (nZoom <= 100) ){
			ngChangeZoom = nZoom;
		}else{
			LoadString(GPIMGetResourceHandle(),IDS_ZOOM_ADDDEL_ERROR,szError,256);
			if( MessageBox(NULL,szError,_T("GENWARE3"),MB_OK|MB_ICONEXCLAMATION) == IDOK )
			{
				SetFocus( hChangeZoom );
				return FALSE;
			}
			ngChangeZoom = 5;
			SetDlgItemText( hDlg, IDE_SPECIFY_CHANGE_ZOOM, _T("5") );
		}
		GetModuleFileName( NULL, szPath, _MAX_PATH );
		_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
		_tmakepath( szPath, szDrive, szDir, _TEXT("GPIMenu"), _TEXT(".ini") );
		GetPrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, DEFAULT_CAPTURE, szTemp, _MAX_PATH, szPath );
		WritePrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, szTemp, szPath );
		_itot( -2, szTemp, 10 );
		WritePrivateProfileString( SECTION_ZOOM, KEY_ZOOM, szTemp, szPath );
		_itot( ngZoom, szTemp, 10 );
		WritePrivateProfileString( SECTION_ZOOM, KEY_SPECIFY_ZOOM, szTemp, szPath );
		_itot( ngChangeZoom, szTemp, 10 );
		WritePrivateProfileString( SECTION_ZOOM, KEY_CHANGE_VALUE, szTemp, szPath );
		return TRUE;

	}else{
		GetDlgItemText( hDlg, IDE_SPECIFY_ZOOM_EDIT,  nScale, 5 );
		nZoom = _ttoi( nScale );
		if( (nZoom >= 25) && (nZoom <= 800) ){
			ngZoom = nZoom;
			SetScale( ngZoom );
		}else{
			LoadString(GPIMGetResourceHandle(),IDS_ZOOM_ERROR,szError,256);
			if( IDOK == MessageBox(NULL,szError,_T("GENWARE3"),MB_OK|MB_ICONEXCLAMATION) )
			{
				SetFocus( hZoomEdit );
				return FALSE;
			}
			ngZoom = 100;
			SetScale( ngZoom );
		}
		
		GetDlgItemText( hDlg, IDE_SPECIFY_CHANGE_ZOOM, nScale, 5 );
		nZoom = _ttoi( nScale );
		if( (nZoom >= 5) && (nZoom <= 100) ){
			ngChangeZoom = nZoom;
		}else{
			LoadString(GPIMGetResourceHandle(),IDS_ZOOM_ADDDEL_ERROR,szError,256);
			if( MessageBox(NULL,szError,_T("GENWARE3"),MB_OK|MB_ICONEXCLAMATION) == IDOK )
			{
				SetFocus( hChangeZoom );
				return FALSE;
			}
			ngChangeZoom = 5;
			SetDlgItemText( hDlg, IDE_SPECIFY_CHANGE_ZOOM, _T("5") );
		}
		GetModuleFileName( NULL, szPath, _MAX_PATH );
		_tsplitpath( szPath, szDrive, szDir, szFName, szExt );
		_tmakepath( szPath, szDrive, szDir, _TEXT("GPIMenu"), _TEXT(".ini") );
		GetPrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, DEFAULT_CAPTURE, szTemp, _MAX_PATH, szPath );
		WritePrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, szTemp, szPath );
		_itot( ngZoom, szTemp, 10 );
		WritePrivateProfileString( SECTION_ZOOM, KEY_ZOOM, szTemp, szPath );
		_itot( ngChangeZoom, szTemp, 10 );
		WritePrivateProfileString( SECTION_ZOOM, KEY_CHANGE_VALUE, szTemp, szPath );
		return TRUE;
	}	
}