// ============================================================================
// @(h) CONTIN.cpp

//	
//	各種確認ダイアログ
//	

// 修正履歴
// T.Shimizu 2001.11.05 メッセージボックスのLock-Unlock追加

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define CHK_MSGBOX_DISP		4		/* MSGBOX表示確認 */
int CheckSystemDialog( short nmode );

#ifdef _LINUX
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
extern PPANEL_RUN_GLOBAL pprgGlobalData;	//	アプリケーション共通外部変数
#endif// _LINUX

/* __NBR__ -- */
#ifndef _WIN32_WCE
#define __SM_CXSCREEN__ SM_CXFULLSCREEN
#define __SM_CYSCREEN__ SM_CYFULLSCREEN
#else
#define __SM_CXSCREEN__ SM_CXSCREEN
#define __SM_CYSCREEN__ SM_CYSCREEN
#endif
/* -- __NBR__ */

// MODULE   : PNLFrameYesNoIDTchar
// ABSTRACT : 文字列IDを指定してYES/NOボタンの確認メッセージを表示します
//            文字列には必ず%sが必要です。
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : 
//      1     YES
//      0     NO
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLFrameYesNoIDTchar(PPANEL_RUN_GLOBAL pprgGlobal, 
												ULONG dwMsg, _TCHAR *ptcStr)
{
	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];
	int iRet;
	
	PNLLoadStringGlobal(pprgGlobal, dwMsg, szBuf);
#ifdef _LINUX
	CHAR szMC1[STRING_MAX+1], szMC2[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, (LPSTR)szMC1, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ptcStr,
						-1, (LPSTR)szMC2, STRING_MAX_CHAR + 1, NULL, NULL);
	_stprintf(szMes, szMC1, szMC2);
#else /* _LINUX */
	_stprintf(szMes, szBuf, ptcStr);
#endif /* _LINUX */
	iRet = PNLFrameMessageStr(pprgGlobal, szMes, 
			MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION, MB_ICONQUESTION);
	if ( iRet == IDYES )
		return(TRUE);
	return(FALSE);
}

// MODULE   : PNLFrameContinIDTchar2
// ABSTRACT : 文字列IDを指定してＯＫボタンのみの確認メッセージを表示します
//            文字列には必ず%sが２つ必要です。
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLFrameContinIDTchar2(PPANEL_RUN_GLOBAL pprgGlobal, 
							ULONG dwMsg, _TCHAR *ptcStr1, _TCHAR *ptcStr2)
{
	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];
	
	PNLLoadStringGlobal(pprgGlobal, dwMsg, szBuf);
#ifdef _LINUX
	CHAR szMC1[STRING_MAX+1], szMC2[STRING_MAX+1], szMC3[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, (LPSTR)szMC1, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ptcStr1,
						-1, (LPSTR)szMC2, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ptcStr2,
						-1, (LPSTR)szMC3, STRING_MAX_CHAR + 1, NULL, NULL);
	_stprintf(szMes, szMC1, szMC2, szMC3);
#else /* _LINUX */
	_stprintf(szMes, szBuf, ptcStr1, ptcStr2);
#endif /* _LINUX */
	PNLFrameMessageStr(pprgGlobal, szMes, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}

// MODULE   : PNLFrameContinIDTchar
// ABSTRACT : 文字列IDを指定してＯＫボタンのみの確認メッセージを表示します
//            文字列には必ず%sが必要です。
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLFrameContinIDTchar(PPANEL_RUN_GLOBAL pprgGlobal, 
												ULONG dwMsg, _TCHAR *ptcStr)
{
	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];
	
	PNLLoadStringGlobal(pprgGlobal, dwMsg, szBuf);
#ifdef _LINUX
	CHAR szMC1[STRING_MAX+1],szMC2[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, (LPSTR)szMC1, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ptcStr,
						-1, (LPSTR)szMC2, STRING_MAX_CHAR + 2, NULL, NULL);
	_stprintf(szMes, szMC1, szMC2);
#else /* _LINUX */
	_stprintf(szMes, szBuf, ptcStr);
#endif /* _LINUX */
	PNLFrameMessageStr(pprgGlobal, szMes, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}

// MODULE   : PNLFrameContinIDUlong
// ABSTRACT : 文字列IDを指定してＯＫボタンのみの確認メッセージを表示します
//            文字列には必ず%d(u)が必要です。
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLFrameContinIDUlong(PPANEL_RUN_GLOBAL pprgGlobal, 
												ULONG dwMsg, ULONG ulCode)
{
	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];

#ifdef _LINUX
	/* プロジェクト読み出しエラー時は強制的に英語で起動する 2001.12.18 T.Shimizu */
	if ( (dwMsg==IDS_PROJECT_ERR) && (ulCode!=PLACE_BACK_NORMAL) ){
		/* APT20-143 起動時のみシステム言語を英語にする 2002.02.27 T.Shimizu */
		if ( pprgGlobal->getprojectload() == 0 ){
			/// [NSV670] 2006.07.08 : 多言語化リソース切り替え
			PNLSetLangResource( pprgGlobal, LANG_ENG );
		}
	}	
#endif /* LINUX */
	PNLLoadStringGlobal(pprgGlobal, dwMsg, szBuf);
#ifdef _LINUX
	CHAR szBuffer[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, (LPSTR)szBuffer, STRING_MAX_CHAR + 2, NULL, NULL);
	_stprintf(szMes, szBuffer, ulCode);
#else /* _LINUX */
	_stprintf(szMes, szBuf, ulCode);
#endif /* _LINUX */
	PNLFrameMessageStr(pprgGlobal, szMes, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}

// MODULE   : PNLFrameContinIDUlong2
// ABSTRACT : 文字列IDを指定してＯＫボタンのみの確認メッセージを表示します
//            文字列には必ず%d(%u)が２つ必要です。
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLFrameContinIDUlong2(PPANEL_RUN_GLOBAL pprgGlobal, 
									ULONG dwMsg, ULONG ulCode, ULONG ulCOde2)
{
	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];
	
	PNLLoadStringGlobal(pprgGlobal, dwMsg, szBuf);
#ifdef _LINUX
	CHAR szBuffer[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, (LPSTR)szBuffer, STRING_MAX_CHAR + 2, NULL, NULL);
	_stprintf(szMes, szBuffer, ulCode, ulCOde2);
#else /* _LINUX */
	_stprintf(szMes, szBuf, ulCode, ulCOde2);
#endif /* _LINUX */
	PNLFrameMessageStr(pprgGlobal, szMes, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}

// MODULE   : PNLFrameContinID
// ABSTRACT : 文字列IDを指定してＯＫボタンのみの確認メッセージを表示します
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLFrameContinID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg)
{
	PNLFrameMessageID(pprgGlobal, dwMsg, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}


// MODULE   : PNLContinID
// ABSTRACT : 文字列IDを指定してＯＫボタンのみの確認メッセージを表示します
// FUNCTION : 任意のウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLContinID(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, ULONG dwMsg)
{
	PNLMessageID(hWnd, hInst, pszTitle, dwMsg, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}


// MODULE   : PNLChildContinID
// ABSTRACT : 文字列IDを指定してＯＫボタンのみの確認メッセージを表示します
// FUNCTION : 小ウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLChildContinID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg)
{
	PNLChildMessageID(pprwGlobal, dwMsg, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}


// MODULE   : PNLFrameContinStr
// ABSTRACT : 文字列を指定してＯＫボタンのみの確認メッセージを表示します
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLFrameContinStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr)
{
	PNLFrameMessageStr(pprgGlobal, pszStr, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}


// MODULE   : PNLChildContiStr
// ABSTRACT : 文字列を指定してＯＫボタンのみの確認メッセージを表示します
// FUNCTION : 小ウィンドウから呼び出します
// NOTE     : none
// RETURN   : none
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLChildContinStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr)
{
	PNLChildMessageStr(pprwGlobal, pszStr, 
			MB_OK | MB_APPLMODAL | MB_ICONINFORMATION, MB_ICONASTERISK);
}


// MODULE   : PNLFrameYesNoID
// ABSTRACT : 文字列IDを指定してYES/NO確認メッセージを表示します
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// RETURN   : 
//      1     YES
//      0     NO
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLFrameYesNoID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg)
{
	int iRet;
	iRet = PNLFrameMessageID(pprgGlobal, dwMsg, 
			MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION, MB_ICONQUESTION);
	if ( iRet == IDYES )
		return(TRUE);
	return(FALSE);
}
// No をデフォルトにする
int WINAPI PNLFrameYesNoID2(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg)
{
	int iRet;
	iRet = PNLFrameMessageID(pprgGlobal, dwMsg, 
			MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION | MB_DEFBUTTON2, MB_ICONQUESTION);
	if ( iRet == IDYES )
		return(TRUE);
	return(FALSE);
}


// MODULE   : PNLChildYesNoID
// ABSTRACT : 文字列IDを指定してYES/NO確認メッセージを表示します
// FUNCTION : 小ウィンドウから呼び出します
// NOTE     : 
// RETURN   : 
//      1     YES
//      0     NO
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLChildYesNoID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg)
{
	int iRet;
	
	iRet = PNLChildMessageID(pprwGlobal, dwMsg, 
			MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION, MB_ICONQUESTION);
	if ( iRet == IDYES )
		return(TRUE);
	return(FALSE);
}


// MODULE   : PNLFrameYesNoStr
// ABSTRACT : 文字列を指定してYES/NO確認メッセージを表示します
// FUNCTION : フレームウィンドウから呼び出します
// NOTE     : none
// NOTE     : 
// RETURN   : 
//      1     YES
//      0     NO
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLFrameYesNoStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr)
{
	int iRet;
	
	iRet  = PNLFrameMessageStr(pprgGlobal, pszStr, 
			MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION, MB_ICONQUESTION) ;
	if ( iRet == IDYES )
		return(TRUE);
	return(FALSE);
}


// MODULE   : PNLChildYesNoStr
// ABSTRACT : 文字列を指定してYES/NO確認メッセージを表示します
// FUNCTION : 小ウィンドウから呼び出します
// NOTE     : none
// RETURN   : 
//      1     YES
//      0     NO
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLChildYesNoStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr)
{
	int iRet;
	
	iRet = PNLChildMessageStr(pprwGlobal, pszStr, 
			MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION, MB_ICONQUESTION);
	if ( iRet == IDYES )
		return(TRUE);
	return(FALSE);
}


// MODULE   : PNLFrameMessageID
// ABSTRACT : 文字列IDを指定してメッセージを表示します
// FUNCTION : フレームウィンドウから呼び出します
//            ボタンスタイル
//            ビープ音の指定が可能です
// NOTE     : none
// RETURN   : MessageBox APIの戻り値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLFrameMessageID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, 
										UINT uiStyle, UINT uiBeep)
{
	_TCHAR szStr[STRING_MAX+1];
	
	LoadString(pprgGlobal->getresourceinstance(), dwMsg, szStr,
									       sizeof(szStr)/sizeof(_TCHAR));
	
	return ( PNLFrameMessageStr(pprgGlobal, szStr, uiStyle, uiBeep) );
}


// MODULE   : PNLMessageID
// ABSTRACT : 文字列IDを指定してメッセージを表示します
// FUNCTION : 任意のウィンドウから呼び出します
//            ボタンスタイル
//            ビープ音の指定が可能です
// NOTE     : none
// RETURN   : MessageBox APIの戻り値
// CREATE   : 98-10-14    普家浩文
int WINAPI PNLMessageID(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, ULONG dwMsg,
										UINT uiStyle, UINT uiBeep)
{
	_TCHAR szStr[STRING_MAX+1];
	
	LoadString(hInst, dwMsg, szStr, sizeof(szStr)/sizeof(_TCHAR));

	return ( PNLMessageStr(hWnd, hInst, pszTitle, szStr, uiStyle, uiBeep) );
}


// MODULE   : PNLChildMessageID
// ABSTRACT : 文字列IDを指定してメッセージを表示します
// FUNCTION : 小ウィンドウから呼び出します
//            ボタンスタイル
//            ビープ音の指定が可能です
// NOTE     : none
// RETURN   : MessageBox APIの戻り値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLChildMessageID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg, 
										UINT uiStyle, UINT uiBeep)
{
	_TCHAR szStr[STRING_MAX+1];
	
	LoadString(pprwGlobal->getrunglobal()->getresourceinstance(), dwMsg, szStr,
									       sizeof(szStr)/sizeof(_TCHAR));

	return ( PNLChildMessageStr(pprwGlobal, szStr, uiStyle, uiBeep) );
}


// MODULE   : PNLFrameMessageStr
// ABSTRACT : 文字列を指定してメッセージを表示します
// FUNCTION : フレームウィンドウから呼び出します
//            ボタンスタイル
//            ビープ音の指定が可能です
// NOTE     : none
// RETURN   : MessageBox APIの戻り値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLFrameMessageStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr, 
										UINT uiStyle, UINT uiBeep)
{
	P_VIDEO_CAPT		pVideoInfo; // ビデオ情報 2002.01.04
	int rc;
	
#ifndef _LINUX		// 00.10.25 K.Konomi Buzzerを勝手に鳴らさない
	if ( uiBeep != 0 )
		MessageBeep(uiBeep);
#endif

	TRACE_W2M0(cTemp, 256, pszStr, -1, ("[CHK] (flg=%d) MesageBox : %s\n",
										pprgGlobal->getexpandmessagebox(), cTemp));

	/* APT20-301 起動時にメッセージボックス表示済みならCANCELする 2002.02.07 T.Shimizu */
	if( wincmn->getnInitMsgbox() == 1 ){
		wincmn->setnInitMsgbox(2);
	} else if( wincmn->getnInitMsgbox() == 2 ){
		return(IDCANCEL);
	}

/* 2001.11.10 add by S.Nakata (S) */
/* MSGBOX表示中は、フラグをクリアしてはいけない */
	if( CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
		/* 表示中 */
		return(IDCANCEL);
	} 
/* 2001.11.10 add by S.Nakata (E) */
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↓ */
	pprgGlobal->setlockquit(1);
	pprgGlobal->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↑ */

	// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo ){
		if( pVideoInfo->display == 1 ){
			video_through( 0 );
		}
	}

	pprgGlobal->setmessageboxopend(TRUE);		// 00.8.1 MsgBoxが開いているフラグON
	if(pprgGlobal->getexpandmessagebox() != 0){
		rc = PNLMessageBox(pprgGlobal->getframewindow(),pprgGlobal->getresourceinstance(),pszStr,pprgGlobal->getapplicationname() ,uiStyle,pprgGlobal->getexpandmessagebox());
	} else {
		rc = MessageBox(pprgGlobal->getframewindow(), pszStr, pprgGlobal->getapplicationname(), uiStyle);
	}
	pprgGlobal->setmessageboxopend(FALSE);		// 00.8.1 MsgBoxが開いているフラグOFF

	// ビデオの一時停止処理追加(再表示) 2002.01.04 T.Shimizu
	PNLReDispVideo( pprgGlobal );

/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↓ */
	pprgGlobal->setlockquit(0);
	pprgGlobal->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく end
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↑ */

	TRACE0(("[CHK] MesageBox OK!\n"));
	return(rc);
}


// MODULE   : PNLMessageStr
// ABSTRACT : 文字列を指定してメッセージを表示します
// FUNCTION : 任意のウィンドウから呼び出します
//            ボタンスタイル
//            ビープ音の指定が可能です
// NOTE     : none
// RETURN   : MessageBox APIの戻り値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLMessageStr(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, 
							_TCHAR *pszStr, UINT uiStyle, UINT uiBeep)
{
	int rc;
	
#ifdef _LINUX
	P_VIDEO_CAPT		pVideoInfo; // ビデオ情報 2002.01.04

	/* APT20-301 起動時にメッセージボックス表示済みならCANCELする 2002.02.07 T.Shimizu */
	if( wincmn->getnInitMsgbox() == 1 ){
		wincmn->setnInitMsgbox(2);
	} else if( wincmn->getnInitMsgbox() == 2 ){
		return(IDCANCEL);
	}

	/* MSGBOX表示中は、フラグをクリアしてはいけない */
	if( CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
		/* 表示中 */
		return(IDCANCEL);
	} 

/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↓ */
	pprgGlobalData->setlockquit(1);
	pprgGlobalData->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↑ */

	// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo ){
		if( pVideoInfo->display == 1 ){
			video_through( 0 );
		}
	}

	pprgGlobalData->setmessageboxopend(TRUE);		// 00.8.1 MsgBoxが開いているフラグON
	rc = MessageBox(hWnd, pszStr, pszTitle, uiStyle);
	pprgGlobalData->setmessageboxopend(FALSE);		// 00.8.1 MsgBoxが開いているフラグOFF

	// ビデオの一時停止処理追加(再表示) 2002.01.04 T.Shimizu
	PNLReDispVideo( pprgGlobalData );

/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↓ */
	pprgGlobalData->setlockquit(0);
	pprgGlobalData->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく end
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↑ */
#else
	if ( uiBeep != 0 )
		MessageBeep(uiBeep);

	rc = MessageBox(hWnd, pszStr, pszTitle, uiStyle);
#endif

	return(rc);
}

// MODULE   : PNLChildMessageStr
// ABSTRACT : 文字列IDを指定してメッセージを表示します
// FUNCTION : 小ウィンドウから呼び出します
//            ボタンスタイル
//            ビープ音の指定が可能です
// NOTE     : none
// RETURN   : MessageBox APIの戻り値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLChildMessageStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr, 
										UINT uiStyle, UINT uiBeep)
{
	P_VIDEO_CAPT		pVideoInfo; // ビデオ情報 2002.01.04
	int rc;
	
#ifndef _LINUX		// 00.10.25 K.Konomi Buzzerを勝手に鳴らさない
	if ( uiBeep != 0 )
		MessageBeep(uiBeep);
#endif
/* 2001.11.10 add by S.Nakata (S) */
/* MSGBOX表示中は、フラグをクリアしてはいけない */
	if( CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
		/* 表示中 */
		return(IDCANCEL);
	} 
/* 2001.11.10 add by S.Nakata (E) */
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↓ */
	pprwGlobal->getrunglobal()->setlockquit(1);
	pprwGlobal->getrunglobal()->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↑ */

	// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo ){
		if( pVideoInfo->display == 1 ){
			video_through( 0 );
		}
	}

	pprwGlobal->getrunglobal()->setmessageboxopend(TRUE);		// 00.8.1 MsgBoxが開いているフラグON
	if(pprwGlobal->getrunglobal()->getexpandmessagebox() != 0){
		rc = PNLMessageBox(pprwGlobal->getrunglobal()->getframewindow(),pprwGlobal->getrunglobal()->getresourceinstance(),pszStr,
						   pprwGlobal->getrunglobal()->getapplicationname(),uiStyle,pprwGlobal->getrunglobal()->getexpandmessagebox());
	} else {
		rc = MessageBox(pprwGlobal->getrunglobal()->getframewindow(), pszStr, 
						pprwGlobal->getrunglobal()->getapplicationname(), uiStyle);
	}
	pprwGlobal->getrunglobal()->setmessageboxopend(FALSE);		// 00.8.1 MsgBoxが開いているフラグOFF

	// ビデオの一時停止処理追加(再表示) 2002.01.04 T.Shimizu
	PNLReDispVideo( pprwGlobal->getrunglobal() );

/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↓ */
	pprwGlobal->getrunglobal()->setlockquit(0);
	pprwGlobal->getrunglobal()->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく end
/* 他のメッセージボックス表示処理と合わせる 2001.11.05 T.Shimizu↑ */
	return(rc);
}
#ifndef _LINUX
struct MsgDlgArg {
	_TCHAR szMessage[257];
	_TCHAR szTitle[257];
	UINT uiStyle;
	short nButtonType;
};

// MODULE   : MessageDlgProc
// ABSTRACT : 専用メッセージダイアログ関数
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 00-02-25    K.Konomi
// UPDATE   : none
static LRESULT CALLBACK MessageDlgProc(HWND hwnd, UINT msg, 
													WPARAM mp1, LPARAM mp2)
{
	HWND hItem,hIcon[4];
	RECT rArea,rArea1;
	static struct MsgDlgArg arg;
	int x,y,left,top;

	switch (msg)
	{
      	case WM_INITDIALOG:
			memcpy(&arg,(void*)mp2,sizeof(arg));
			//	ダイアログ位置
			GetWindowRect(hwnd,&rArea);

			x = GetSystemMetrics(__SM_CXSCREEN__);
			y = GetSystemMetrics(__SM_CYSCREEN__);

			left = (x - (rArea.right-rArea.left))/2;
			top = (y - (rArea.bottom-rArea.top))/2;
			SetWindowPos(hwnd,NULL,left,top,0,0,SWP_NOZORDER | SWP_NOSIZE);

			// メッセージセット
			hItem = GetDlgItem(hwnd, IDC_STATIC_MSG);
			SetWindowText(hItem,arg.szMessage);
			// タイトルセット
			SetWindowText(hwnd,arg.szTitle);
			// アイコンセット
			hIcon[0] = GetDlgItem(hwnd,IDC_STATIC_ICON_QUESTION);
			GetWindowRect(hIcon[0],&rArea1);
			GetWindowRect(hwnd,&rArea);
			x = rArea1.left - rArea.left;
			y = rArea1.top - rArea.top - GetSystemMetrics(SM_CYCAPTION);
			if((arg.uiStyle & 0xf0) == MB_ICONEXCLAMATION){
				ShowWindow(hIcon[0],SW_HIDE);
				hIcon[1] = GetDlgItem(hwnd,IDC_STATIC_ICON_EXCLAMATION);
				SetWindowPos(hIcon[1],NULL,x,y,0,0,SWP_NOZORDER | SWP_NOSIZE);
				ShowWindow(hIcon[1],SW_SHOW);
			} else if((arg.uiStyle & 0xf0) == MB_ICONHAND){
				ShowWindow(hIcon[0],SW_HIDE);
				hIcon[1] = GetDlgItem(hwnd,IDC_STATIC_ICON_STOP);
				SetWindowPos(hIcon[1],NULL,x,y,0,0,SWP_NOZORDER | SWP_NOSIZE);
				ShowWindow(hIcon[1],SW_SHOW);
			} else if((arg.uiStyle & 0xf0) == MB_ICONASTERISK){
				ShowWindow(hIcon[0],SW_HIDE);
				hIcon[1] = GetDlgItem(hwnd,IDC_STATIC_ICON_INFORMATION);
				SetWindowPos(hIcon[1],NULL,x,y,0,0,SWP_NOZORDER | SWP_NOSIZE);
				ShowWindow(hIcon[1],SW_SHOW);
			}
			if((arg.uiStyle & 0xf) == MB_OK){
				hItem = GetDlgItem(hwnd, IDCANCEL);
				ShowWindow(hItem,SW_HIDE);
				hItem = GetDlgItem(hwnd, IDOK);
				GetWindowRect(hItem,&rArea1);
				left = ((rArea.right-rArea.left)-(rArea1.right-rArea1.left))/2;
				top = rArea1.top-rArea.top-GetSystemMetrics(SM_CYCAPTION);
				SetWindowPos(hItem,NULL,left,top,0,0,SWP_NOZORDER | SWP_NOSIZE);
				SetWindowText(hItem,_T("OK"));
			} else {
				if(arg.uiStyle & MB_DEFBUTTON2){
					hItem = GetDlgItem(hwnd,IDCANCEL);
					SetFocus(hItem);
					return FALSE;
				}
			}
			break;
			
		case WM_COMMAND:
        	switch(LOWORD(mp1))
			{
				case IDOK:							//	終了
					if(arg.uiStyle & (MB_OK | MB_OKCANCEL))
						EndDialog(hwnd, IDOK);
					else
						EndDialog(hwnd, IDYES);
					break;
				case IDCANCEL:						//	キャンセル
					if(arg.uiStyle & (MB_OK | MB_OKCANCEL))
						EndDialog(hwnd, IDCANCEL);
					else
						EndDialog(hwnd, IDNO);
					break;
			}
			break;
		default:
			return(FALSE);
	}
	return(TRUE);
}
#endif /*!LINUX*/
// MODULE   : PNLMessageBox
// ABSTRACT : 専用のメッセージボックスを表示します
// FUNCTION : 
// NOTE     : none
// RETURN   : MessageBox APIの戻り値
// CREATE   : 00-02-25    K.Konomi
// UPDATE   : none
int WINAPI PNLMessageBox(HWND hwnd,HINSTANCE hInst,_TCHAR *pszMessage,_TCHAR *pszTitle,UINT uiStyle,short nButtonType)
{
	int iRet;
#ifndef _LINUX /* OS-9版ではダイアログ機能のサポートは無い(この処理に来ないようにする) */
	struct MsgDlgArg arg;

	_tcscpy(arg.szMessage,pszMessage);
	_tcscpy(arg.szTitle,pszTitle);
	arg.uiStyle = uiStyle;
	arg.nButtonType = nButtonType;

	iRet = DialogBoxParam(hInst,(nButtonType==2)? MAKEINTRESOURCE(IDD_USR_MESSAGE_DLG2):MAKEINTRESOURCE(IDD_USR_MESSAGE_DLG), hwnd, 
					(DLGPROC)MessageDlgProc, (long)&arg);
#endif /*!LINUX*/
	return iRet;
}
