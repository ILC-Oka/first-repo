/*
* $(s)
* ファイル名
*			gpimscenarioimplement.c
*
* 機能
*			GUIScenarioの実行
*
* 主関数
*			GPIMScenarioImplementDlg()	- ウィンドウクローズダイアログ
*			InitDialog()		- ダイアログ初期化
*			OnOK()				- OKボタン押下処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.10.15   hanbo          )
*				- set and implement GUIScenario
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


BOOL bDependPanel;

static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
static void OnSelectChange( HWND hDlg, HWND hSelectPageCombo );
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );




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
LRESULT CALLBACK GPIMScenarioImplementDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	int wmId, wmEvent;
	
	switch( message )
	{
	case WM_INITDIALOG:
		/* タイマイベントでイベントキューがあふれるためダイアログ表示中はタイマを停止 */
		GPIMSetTimerStatus( FALSE );
		return InitDialog( hDlg,message,wParam,lParam );
		
	case WM_COMMAND:
		wmId    = LOWORD(wParam); 
		wmEvent = HIWORD(wParam); 
		
		// メニュー選択の解析:
		switch( wmId ) 
		{
		case IDC_SELECT_PANEL_COMBO:
			if( HIWORD(wParam) == CBN_SELCHANGE ){
				OnSelectChange( hDlg, (HWND)lParam );
			}
			return TRUE;				
		case IDOK:
			if( OnOK( hDlg, message, wParam, lParam ) == FALSE ){
				EndDialog( hDlg, LOWORD(wParam) );
				/* ダイアログ終了時タイマを再開 */
				GPIMSetTimerStatus( TRUE );
				return FALSE;
			}	
			EndDialog( hDlg, LOWORD(wParam) );
			/* ダイアログ終了時タイマを再開 */
			GPIMSetTimerStatus( TRUE );
			return TRUE;
		case IDCANCEL:
			/* ダイアログ終了時タイマを再開 */
			GPIMSetTimerStatus( TRUE );
			EndDialog( hDlg, LOWORD(wParam) );
			return TRUE;
		default:
			return FALSE;
		}
		break;
	default:
		break;
	}
    return FALSE;
}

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
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	HWND hSelectPageCombo = NULL;	
	BOOL bDependPanel = TRUE;
	long lListIndex;
	TCHAR szIDString[MAX_ID_LENGTH+1];
	int iIndex;
	
	/* コンボボックス取得 */
	hSelectPageCombo = GetDlgItem( hDlg, IDC_SELECT_PANEL_COMBO );
	if( hSelectPageCombo == NULL ){
		return FALSE;
	}
	
	/* 表示中のパネル/ウィンドウの登録 */
	GPIMAddPanelID( hSelectPageCombo, FALSE );
	GPIMAddWindowID( hSelectPageCombo, FALSE );

	/* 「画面に依存しないGUIシナリオ」文字列の登録処理。 */
	LoadString( GPIMGetResourceHandle(), IDS_NO_PANEL_SCENARIO, szIDString, MAX_ID_LENGTH+1 );
	iIndex = SendMessage( hSelectPageCombo , CB_GETCOUNT, 0 , 0 );
	lListIndex = SendMessage( hSelectPageCombo , CB_ADDSTRING , iIndex , (LPARAM)szIDString );
	if( CB_ERR != lListIndex ){
		SendMessage( hSelectPageCombo , CB_SETITEMDATA , (WPARAM)lListIndex , (LPARAM)MAKEPAGEINFO( 0L, iIndex ) );
	}
	
	/* 先頭行を選択 */
	SendMessage( hSelectPageCombo , CB_SETCURSEL , 0, 0 );
	OnSelectChange( hDlg, hSelectPageCombo );
	
	return TRUE;
}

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
static void OnSelectChange( HWND hDlg, HWND hSelectPageCombo )
{
	/* 変数の宣言 */
	LRESULT lListIndex = 0;
	unsigned long ulPageInfo = 0;
	HWND hSelectScenarioCombo = NULL;
	long ulIndex;
	
	/* コンボボックス取得 */
	hSelectScenarioCombo = GetDlgItem( hDlg, IDC_SELECT_SCENARIO_COMBO );
	if( hSelectScenarioCombo == NULL ){
		return;
	}
	
	/* 選択行の情報を取得 */
	lListIndex = SendMessage( hSelectPageCombo, CB_GETCURSEL, 0, 0 );
	ulPageInfo = SendMessage( hSelectPageCombo, CB_GETITEMDATA, lListIndex, 0 );
	ulIndex = SendMessage( hSelectPageCombo, CB_GETCOUNT, 0, 0 );
	if( ulIndex == lListIndex+1 ){
		bDependPanel = FALSE;
	}else{
		bDependPanel = TRUE;
	}
	GPIMResetScenarioID( hSelectScenarioCombo, ISWINDOW(ulPageInfo), GETINDEX(ulPageInfo) );
	
	
	/* 先頭行を選択 */
	SendMessage( hSelectScenarioCombo , CB_SETCURSEL , 0, 0 );
}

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
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	LRESULT lCurSel = 0;
	unsigned long ulPageInfo = 0;
	unsigned short usPageNo = 0;	
	unsigned short usScenarioNo = 0;
	HWND hSelectPageCombo = NULL;
	HWND hSelectScenarioCombo = NULL;
	TCHAR szSelectPage[MAX_ID_LENGTH+1];
	TCHAR szSelectScenario[MAX_ID_LENGTH*2+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szSelectPage, 0, sizeof(szSelectPage) );
	memset( szSelectScenario, 0, sizeof(szSelectScenario) );
	memset( szSection, 0, sizeof(szSection) );
	
	/* コンボボックス取得 */
	hSelectPageCombo = GetDlgItem( hDlg, IDC_SELECT_PANEL_COMBO );
	hSelectScenarioCombo = GetDlgItem( hDlg, IDC_SELECT_SCENARIO_COMBO );
	if( hSelectPageCombo == NULL ){
		return TRUE;
	}
	if( hSelectScenarioCombo == NULL ){
		return TRUE;
	}

	/* 画面の取得 */
	lCurSel = SendMessage( hSelectPageCombo, CB_GETCURSEL, 0, 0 );
	if( CB_ERR == lCurSel ){

		GPIMMessageBox( hDlg, IDS_ERR_INVALID_PAGE, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( hSelectPageCombo );
		return FALSE;
	}else{

		/* リストの文字列の取得 */
		 SendMessage( hSelectPageCombo, CB_GETLBTEXT, (WPARAM)lCurSel, (LPARAM)(LPCSTR)szSelectPage );		
		if( _tcslen(szSelectPage) == 0 ){

			/* メッセージを表示せずに無処理とする */
			return TRUE;
		}
		ulPageInfo = SendMessage( hSelectPageCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );

		/* 画面番号を取得 */
		usPageNo = GPIMGetPageNo( ulPageInfo );
	}

	lCurSel = SendMessage( hSelectScenarioCombo, CB_GETCURSEL, 0, 0 );
	if( CB_ERR == lCurSel ){
		GPIMMessageBox( hDlg, IDS_ERR_INVALID_SCENARIO, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( hSelectScenarioCombo );
		return FALSE;
	}else{

		/* リストの文字列の取得 */
		 SendMessage( hSelectScenarioCombo, CB_GETLBTEXT, (WPARAM)lCurSel, (LPARAM) (LPCSTR)szSelectScenario );		
		if( _tcslen( szSelectScenario ) == 0 ){

			/* メッセージを表示せずに無処理とする */
			return TRUE;
		}
		usScenarioNo = (unsigned short)SendMessage( hSelectScenarioCombo, CB_GETITEMDATA , (WPARAM)lCurSel , 0 );
	}	
	GPIMImplementGUIScenario( usPageNo, usScenarioNo, (short)bDependPanel );
	return TRUE;
}
