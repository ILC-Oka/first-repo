// ============================================================================
// @(h) PASSWORD.cpp

//	
//	パスワード入力
//	

#include "IPSSCommonInclude.h"
#include "TagUtl.h"
#include "RCDLLH.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif


// [NSV820] NS本体で未使用部分を#if 0で切り出す
#ifndef	_LINUX
// MODULE   : PNLPasswordKeyboard
// ABSTRACT : 仮想キーボードの表示(パスワード用)
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-22    普家浩文
// UPDATE   : none
void WINAPI PNLPasswordKeyboard(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType, RECT *prErea, DWORD dwID)
{
	HINSTANCE hInstanceRK = 0;
	VIRTUALKEYPROC RKDLLKeyboard;
#ifdef _WIN32_WCE
	TCHAR szPath[_MAX_PATH+1];
#endif
	//	仮想キーボードDLLをロードしたことがあるか？
	if ( pprgGlobal->getkeyboardinstance() == 0 ){
		//	仮想キーボードDLLをロードする
#ifdef _WIN32_WCE
		_stprintf(szPath,TEXT("%s\\%s"),pprgGlobal->getsystemdirectory(),RKDLL);
		hInstanceRK = LoadLibrary(szPath);
#else
		//	仮想キーボードDLLをロードする
		hInstanceRK = LoadLibrary(RKDLL);
#endif
		if ( hInstanceRK == 0 )
		{
			//	DLLのロードに失敗
			PNLFrameContinID(pprgGlobal, IDS_NO_RKDLL);
			return;
		}

		//	仮想キーボード関数エントリポイントを取得する
#ifdef _WIN32_WCE
		RKDLLKeyboard = (VIRTUALKEYPROC)GetProcAddress(hInstanceRK, TEXT(RKDLLKEYBOARD));
#else
		RKDLLKeyboard = (VIRTUALKEYPROC)GetProcAddress(hInstanceRK, RKDLLKEYBOARD);
#endif

		if ( RKDLLKeyboard == NULL )
		{
			//	関数エントリポイントが無い
			FreeLibrary(hInstanceRK);
			PNLFrameContinID(pprgGlobal, IDS_NO_RKEY);
			return;
		}

		//	一度ロードしたのでおぼえておく
		//	開放は最後におこなう
		pprgGlobal->setkeyboardinstance(hInstanceRK);
		pprgGlobal->setkeyboardfunc(RKDLLKeyboard);
	}
	else
	{
		//	一度ロードしている
		hInstanceRK = pprgGlobal->getkeyboardinstance();
		RKDLLKeyboard = pprgGlobal->getkeyboardfunc();
	}

	//	現在の入力文字を取得
	GetDlgItemText(hWnd, dwID, pprgGlobal->getinput(),
								PASSWORD_LEN+1);
	pprgGlobal->setmaxinputlength(PASSWORD_LEN);
	pprgGlobal->setinputlength(lstrlen(pprgGlobal->getinput()));
	pprgGlobal->setcursorposition(pprgGlobal->getinputlength());
	
	//	仮想キーボード呼び出し
	if ( (*RKDLLKeyboard)(hWnd, hInstanceRK, wType, prErea) == -1 )
	{
		//	ダイアログ表示に失敗
		PNLFrameContinID(pprgGlobal, IDS_ERR_RKEY);
		return;
	}
}
#endif


#ifndef _LINUX
// MODULE   : PNLPasswordDialogKey
// ABSTRACT : WM_USER+100メッセージ処理
// FUNCTION : 仮想キーボードダイアログによる入力処理
//            パスワード入力と日付・時刻入力処理で利用
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
/* XXX */
void WINAPI PNLPaswordDialogKey(HWND hWnd, WPARAM uParam, LPARAM lParam, PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID)
{
	if ( lParam == 1 ){							//	VK_xxx
		switch(uParam)
		{
		case VK_BACK:						//	BS
			if ( pprgGlobal->getcursorposition() == 0 ){
				break;						//	入力なし
			}
			pprgGlobal->setcursorposition(-1);
			pprgGlobal->shiftinput();
			pprgGlobal->addinputlength(-1);		//	現在の文字列入力長

			//	文字が変わったので表示
			SendDlgItemMessage(hWnd, dwID, WM_SETTEXT, 0, (LPARAM)pprgGlobal->getinput());
			break;

		case VK_HOME:						//	HOME
		case VK_CLEAR:						//	CLR
			pprgGlobal->clearinput(0);
			pprgGlobal->setcursorposition(0);		//	入力文字列カーソル位置
			pprgGlobal->setinputlength(0);		//	現在の文字列入力長

			//	文字が変わったので表示
			SendDlgItemMessage(hWnd, dwID, WM_SETTEXT, 0, (LPARAM)pprgGlobal->getinput());
			break;

		case VK_ESCAPE:					//	ESC
			pprgGlobal->setinput(0, '\0');
			//	文字が変わったので表示
			SendDlgItemMessage(hWnd, dwID, WM_SETTEXT, 0, (LPARAM)pprgGlobal->getinput());
			break;

		case VK_RETURN:					//	Enter
			//	入力文字列の確定
			break;
		}
	}else{											//	通常キー
		if ( pprgGlobal->getinputlength() >= pprgGlobal->getmaxinputlength() ){
			MessageBeep(MB_ICONASTERISK);
			return;
		}
		
		pprgGlobal->setinput(pprgGlobal->getcursorposition(), uParam);
		if ( pprgGlobal->getcursorposition() == pprgGlobal->getinputlength() ){
			pprgGlobal->addinputlength(1);		//	現在の文字列入力長
			pprgGlobal->setinput(pprgGlobal->getinputlength(), '\0');
		}
		pprgGlobal->addcursorposition(1);
		SendDlgItemMessage(hWnd, dwID, WM_SETTEXT, 0, (LPARAM)pprgGlobal->getinput());
	}
}
#endif


// MODULE   : PNLPasswordDlgProc
// ABSTRACT : パスワード入力ダイアログ関数
// FUNCTION : none
// NOTE     : ３回間違えたら、失敗
// RETURN   : 
// CREATE   : 98-09-21    普家浩文
// UPDATE   : none
LRESULT CALLBACK PNLPasswordDlgProc(HWND hwnd, UINT msg, WPARAM mp1, LPARAM mp2)
{
#ifndef _LINUX
	static PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_PASSWORD_DATA pppasswordData;
	_TCHAR szPass[PASSWORD_LEN+2];
	HWND hItem;
	RECT rErea;

	switch (msg)
	{
	case WM_USER_KEY:					//	ダイアログ経由キー入力処理
		PNLPaswordDialogKey(hwnd, mp1, mp2, pprgGlobal, IDC_EDIT_PASSWORD);
		return(0);

  	case WM_INITDIALOG:
		pprgGlobal = (PPANEL_RUN_GLOBAL)mp2;
		pppasswordData = pprgGlobal->getpassworddata();

		//	ダイアログ位置
		PNLSetDlgPos(hwnd, &pppasswordData->rErea);

		//	パスワード長セット
		SendDlgItemMessage(hwnd, IDC_EDIT_PASSWORD, EM_LIMITTEXT, (WPARAM)PASSWORD_LEN, 0L);
		hItem = GetDlgItem(hwnd, IDC_EDIT_PASSWORD);
		SetFocus(hItem);
		pprgGlobal->setdatetimewindow(hwnd);		// 00.7.29
		break;

	case WM_COMMAND:
		pppasswordData = pprgGlobal->getpassworddata();
    	switch(LOWORD(mp1))
		{
			case IDOK:							//	終了
				//	入力パスワード取得
				GetDlgItemText(hwnd, IDC_EDIT_PASSWORD, szPass, PASSWORD_LEN+1);
				if ( lstrcmp(szPass, pppasswordData->pszPassword) != 0 ){
					//	間違えた
					PNLContinID(hwnd, pprgGlobal->getresourceinstance(), pprgGlobal->getapplicationname(), IDS_PASSWORD_ERR);
					SetDlgItemText(hwnd, IDC_EDIT_PASSWORD, NULL);
					pppasswordData->wInputNum++;
					if ( pppasswordData->wInputNum >= PASSWORD_RETRY ){
						//	3回間違えた
						PNLContinID(hwnd, pprgGlobal->getresourceinstance(), pprgGlobal->getapplicationname(), IDS_PASSWORD_ERR3);
						EndDialog(hwnd, 0);
					}
					hItem = GetDlgItem(hwnd, IDC_EDIT_PASSWORD);
					SetFocus(hItem);
					break;
				}
				EndDialog(hwnd, IDOK);
				break;
			case IDCANCEL:						//	キャンセル
				EndDialog(hwnd, IDCANCEL);
				break;
			case IDC_KEYBOARD:					//	キーボード
				hItem = GetDlgItem(hwnd, IDC_EDIT_PASSWORD);
				GetWindowRect(hItem, &rErea);
				PNLPasswordKeyboard(hwnd, pprgGlobal, STRING_KEY_FULL, &rErea, IDC_EDIT_PASSWORD);
				break;
		}
		break;

	default:
		return(FALSE);
	}
#endif /*_OS9000*/
	return(TRUE);
}

// MODULE   : PNLInputPassword
// ABSTRACT : パスワードダイアログを呼び出す
// FUNCTION : 
// NOTE     : 
// RETURN   : 0:キャンセル(入力３回間違え)
//            1:正しいパスワード入力
// CREATE   : 98-09-21    普家浩文
// UPDATE   : none
int WINAPI PNLInputPassword(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wLevel, rect *prBounds, rect *prectFrame)
{
	{
		RECT rErea;
		rect rectR;
		POINT*	pt = (POINT *)&rErea;

		ASSERT(pprgGlobal != NULL);

		//	ターゲット矩形
		PNLOffsetRect(prBounds, &rectR, prectFrame);
		PNLGenRect2Rect(&rectR, &rErea);
	
		//	クライアント座標をスクリーン座標へ
		ClientToScreen(hWnd, pt);
		ClientToScreen(hWnd, pt+1);
	
		static PANEL_PASSWORD_DATA ppasswordData;	//	パスワード入力ダイアログ用
	
		ppasswordData.pszPassword = pprgGlobal->getprojectdata()->szPassword[wLevel];	//	チェックするパスワード
		ppasswordData.wInputNum = 0;				//	パスワード入力失敗回数
		ppasswordData.wLevel = wLevel;				//	パスワードのレベル番号
		ppasswordData.rErea = rErea;				//	部品の矩形
		pprgGlobal->setpassworddata(&ppasswordData);
	}

	int	iRet = DialogBoxParam(pprgGlobal->getresourceinstance(),
				MAKEINTRESOURCE(IDD_PASSWORD), hWnd,						// 00.7.28 bugfix
				(DLGPROC)PNLPasswordDlgProc, (long)pprgGlobal);

	pprgGlobal->setpassworddata(NULL);

	#ifndef _LINUX
	pprgGlobal->setdatetimewindow(NULL);		// 00.7.29
	#endif

	return	( iRet == IDOK ) ? 1 : 0;
}

/* 2014.09.16 パスワードの間接指定対応 */
/**
 * PNLGetIndirectPasswordData \n
 * 間接指定したパスワードアドレスのパスワードデータ取得 \n
 *
 * @param void 					*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
 *
 * @return	BOOL	正常時はTRUEを返す \n
 *					不正時はFALSEを返す \n
 */
BOOL WINAPI PNLGetIndirectPasswordData(void *pHandle, PPANEL_RUN_GLOBAL pprgGlobal){

	TCHAR szIndirectPassWord[PASSWORD_LEN+1] = {0};
	//param チェック
	if (NULL == pprgGlobal) {
		return FALSE;
	}
#ifdef _OS9000
	ASSERT(pHandle != NULL);
#endif /* OS9000 */

//パスワードが間接指定かどうか確認
	if (1 != pprgGlobal->getIndirectPasswordFlag()) {
		return FALSE;
	}

//間接指定したレベル有効かどうか確認
	if (((pprgGlobal->getIndirectPWInfo())->wLevel < 1)&&((pprgGlobal->getIndirectPWInfo())->wLevel > PASSWORD_MAX)) {
		return FALSE;
	}

//間接指定のパスワード取得

	if (IPSSGetMemData(pHandle,
						&(pprgGlobal->getIndirectPWInfo()->addrIndirectPassword),
						szIndirectPassWord,
						(PASSWORD_LEN)>>1,
						0,
						CHECK_CHANNEL,
						false) < 0){

		memset(pprgGlobal->getprojectdata()->szPassword[pprgGlobal->getIndirectPWInfo()->wLevel-1],
				0x00,
				sizeof(pprgGlobal->getprojectdata()->szPassword[pprgGlobal->getIndirectPWInfo()->wLevel-1]));

		return FALSE;

	}
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)szIndirectPassWord,
				-1, (LPWSTR)pprgGlobal->getprojectdata()->szPassword[pprgGlobal->getIndirectPWInfo()->wLevel-1], sizeof(TCHAR)*PASSWORD_LEN );

	return TRUE;
}
