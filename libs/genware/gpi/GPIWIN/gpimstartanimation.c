/*
* $(s)
* ファイル名
*			gpimstartanimation.c
*
* 機能
*			アニメーション開始ダイアログ
*
* 主関数
*			GPIMStartAnimationDlg()	- アニメーション開始ダイアログ
*			InitDialog()			- ダイアログ初期化
*			OnSelectChange()		- パネル/ウィンドウコンボボックスの変更処理
*			OnOK()					- OKボタン押下処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.05.16   曽田          )
*				- アニメーション開始処理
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

static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
static void OnSelectChange( HWND hDlg, HWND hSelectPageCombo );
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

/*
 *	<summary>		:	アニメーション開始ダイアログメッセージプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	ウィンドウメッセージに対応した各関数の呼び出し
 *						
 */
LRESULT CALLBACK GPIMStartAnimationDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	int wmId, wmEvent;

	switch( message )
	{
	case WM_INITDIALOG:
		return InitDialog( hDlg,message,wParam,lParam );
		
	case WM_COMMAND:
		wmId    = LOWORD(wParam); 
		wmEvent = HIWORD(wParam); 
		// メニュー選択の解析:
		switch( wmId ) 
		{
			case IDC_SELECT_PAGE_COMBO:
				if( HIWORD(wParam) == CBN_SELCHANGE){
					OnSelectChange( hDlg, (HWND)lParam );
				}
				return TRUE;				
			case IDCANCEL:
				if( OnOK( hDlg, message, wParam, lParam ) == FALSE ){
					return FALSE;
				}	
				EndDialog(hDlg, LOWORD(wParam));
				return TRUE;
			case IDOK:
				EndDialog(hDlg, LOWORD(wParam));
				return TRUE;
		}
		break;
	}
    return FALSE;
}

/*
 *	<summary>		:	ダイアログ初期化
 *
 *	<parameter>		:	-
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	コンボボックスのリストに表示中のパネル/ウィンドウIDを追加
 *						リストの先頭行を選択
 *						
 */
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	HWND hSelectPageCombo = NULL;

	/* コンボボックス取得 */
	hSelectPageCombo = GetDlgItem( hDlg, IDC_SELECT_PAGE_COMBO );
	if( hSelectPageCombo == NULL ){
		return FALSE;
	}

	/* 表示中のパネル/ウィンドウの登録 */
	GPIMAddPanelID( hSelectPageCombo, TRUE );
	GPIMAddWindowID( hSelectPageCombo, TRUE );

	/* 先頭行を選択 */
	SendMessage( hSelectPageCombo , CB_SETCURSEL , 0, 0 );
	OnSelectChange( hDlg, hSelectPageCombo );
	
	return TRUE;
}

/*
 *	<summary>		:	パネル/ウィンドウコンボボックス選択行変更処理
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	変更されたパネル/ウィンドウIDを取得し、アニメーションID
 *						コンボボックスのリストを変更する。
 *						
 */
void OnSelectChange( HWND hDlg, HWND hSelectPageCombo )
{
	/* 変数の宣言 */
	LRESULT lListIndex = 0;
	unsigned long ulPageInfo = 0;
	HWND hSelectAnimationCombo = NULL;
	
	/* コンボボックス取得 */
	hSelectAnimationCombo = GetDlgItem( hDlg, IDC_SELECT_ANIMATION_COMBO );
	if( hSelectAnimationCombo == NULL ){
		return;
	}
	
	/* 選択行の情報を取得 */
	lListIndex = SendMessage( hSelectPageCombo , CB_GETCURSEL , 0, 0 );
	ulPageInfo = SendMessage( hSelectPageCombo , CB_GETITEMDATA , lListIndex, 0 );
	
	/* アニメーションIDの再登録 */
	GPIMResetAnimationID( hSelectAnimationCombo, ISWINDOW(ulPageInfo), GETINDEX(ulPageInfo) );
}

/*
 *	<summary>		:	OKボタン押下処理
 *
 *	<parameter>		:	-
 *
 *	<return>		:	FALSE:	エラーあり
 *						TRUE:	エラーなし
 *
 *	<description>	:	パネル/ウィンドウIDとアニメーションIDを取得し、アニ
 *						メーションの開始処理を行う。
 *						パネル/ウィンドウIDコンボボックス、アニメーションID
 *						コンボボックスに直値が入っている場合がある。
 *						この場合、それぞれパネル/ウィンドウ番号とアニメーシ
 *						ョン番号として処理を行う。
 *						
 */
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	LRESULT lCurSel = 0;
	LRESULT lItemData = 0;
	unsigned short usPageNo = 0;	
	unsigned short usAnimationNo = 0;
	HWND hSelectPageCombo = NULL;
	HWND hSelectAnimationCombo = NULL;
	TCHAR szSelectPage[MAX_ID_LENGTH+1];
	TCHAR szSelectAnimation[MAX_ID_LENGTH+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szSelectPage, 0, sizeof(szSelectPage) );
	memset( szSelectAnimation, 0, sizeof(szSelectAnimation) );
	memset( szSection, 0, sizeof(szSection) );
	
	/* コンボボックス取得 */
	hSelectPageCombo = GetDlgItem( hDlg, IDC_SELECT_PAGE_COMBO );
	hSelectAnimationCombo = GetDlgItem( hDlg, IDC_SELECT_ANIMATION_COMBO );
	if( hSelectPageCombo == NULL ){
		return TRUE;
	}
	if( hSelectAnimationCombo == NULL ){
		return TRUE;
	}

	/* 画面の取得 */
	lCurSel = SendMessage( hSelectPageCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == lCurSel ){
		/* コンボボックスに入力された文字列の取得 */
		GetDlgItemText( hDlg, IDC_SELECT_PAGE_COMBO, szSelectPage, MAX_ID_LENGTH );
		
		/* 入力された文字列が10進数値か確認 */
		if( GPIMIsDigitString( szSelectPage ) == FALSE ){
			GPIMMessageBox( hDlg, IDS_ERR_INVALID_PAGE, MB_OK | MB_ICONEXCLAMATION );
			SetFocus( hSelectPageCombo );
			return FALSE;
		}
		
		/* 直接入力の場合は画面番号として取得 */
		usPageNo = GetDlgItemInt( hDlg, IDC_SELECT_PAGE_COMBO, NULL, FALSE );
	}else{
		ulPageInfo = SendMessage( hSelectAnimationCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );

		/* 画面番号を取得 */
		usPageNo = GPIMGetPageNo( ulPageInfo );
	}


	lCurSel = SendMessage( hSelectAnimationCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == lCurSel ){
		/* コンボボックスに入力された文字列の取得 */
		GetDlgItemText( hDlg, IDC_SELECT_ANIMATION_COMBO, szSelectAnimation, MAX_ID_LENGTH );
		
		/* 入力された文字列が10進数値か確認 */
		if( GPIMIsDigitString( szSelectAnimation ) == FALSE ){
			/* 表示するウィンドウを選択するか画面番号を入力してください */
			GPIMMessageBox( hDlg, IDS_ERR_INVALID_ANIMATION, MB_OK | MB_ICONEXCLAMATION );
			SetFocus( hSelectAnimationCombo );
			return FALSE;
		}
		
		/* 直接入力の場合は画面番号として取得 */
		usAnimationNo = GetDlgItemInt( hDlg, IDC_SELECT_ANIMATION_COMBO, NULL, FALSE );
	}else{
		usAnimationNo = (unsigned short)SendMessage( hSelectAnimationCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );
	}

	/* アニメーション開始処理 */	
	GPIMSStartAnimation( usPageNo, usAnimationNo );
	
	return TRUE;
}

