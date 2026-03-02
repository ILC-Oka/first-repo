// ============================================================================
// @(h) INPTIM.cpp

//	
//	Žž‚Ì“ü—Í
//	

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/* __NBR__ -- */
#ifdef	_LINUX
#define NSBS_PNL_INPUT_DATA_FMT TEXT("%lu.%lu.%lu")
#define NSBS_PNL_INPUT_DATA_STSCANF(v,w,x,y,z) _stscanf3((v),(w),(x),(y),(z))
#else //_OS9000
#define NSBS_PNL_INPUT_DATA_FMT TEXT("%I64u.%I64u.%I64u")
#define NSBS_PNL_INPUT_DATA_STSCANF(v,w,x,y,z) _stscanf((v),(w),(x),(y),(z))
#endif//_OS9000
/* -- __NBR__ */

// MODULE   : PNLInputTimeDlgProc
// ABSTRACT : Žž“ü—Íƒ_ƒCƒAƒƒOŠÖ”
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-14    •‰Æ_•¶
// UPDATE   : none
LRESULT CALLBACK PNLInputTimeDlgProc(HWND hwnd, UINT msg, 
													WPARAM mp1, LPARAM mp2)
{
	static PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_DATETIME ppdData;
	HWND hItem;
	RECT rErea;
	_TCHAR szPass[STRING_MAX+1];

#ifndef _LINUX
	
	switch (msg)
	{
		case WM_USER_KEY:					//	ƒ_ƒCƒAƒƒOŒo—RƒL[“ü—Íˆ—
			PNLPaswordDialogKey(hwnd, mp1, mp2, pprgGlobal, IDC_EDIT_PASSWORD);
			return(0);
			
      	case WM_INITDIALOG:
			pprgGlobal = (PPANEL_RUN_GLOBAL)mp2;
			ppdData = pprgGlobal->getdatedata();
			
			//	ƒ_ƒCƒAƒƒOˆÊ’u
			PNLSetDlgPos(hwnd, &ppdData->rErea);
			
			//	“ü—Í’·ƒZƒbƒg 
			SendDlgItemMessage(hwnd, IDC_EDIT_PASSWORD, EM_LIMITTEXT, 10, 0L);
			hItem = GetDlgItem(hwnd, IDC_EDIT_PASSWORD);
			SetFocus(hItem);
			pprgGlobal->setdatetimewindow(hwnd);
			break;
			
		case WM_COMMAND:
			ppdData = pprgGlobal->getdatedata();
        	switch(LOWORD(mp1))
			{
				case IDOK:							//	I—¹
					GetDlgItemText(hwnd, IDC_EDIT_PASSWORD, szPass, 
														STRING_MAX);
					if ( (ppdData->wDate & 0x0001) == 1 )
					{
						//	“ú•tƒtƒH[ƒ}ƒbƒgƒ`ƒFƒbƒN
						if ( PNLCheckInputDate(pprgGlobal, &ppdData->stInput,
												szPass ) == 0 )
						{
							//	“ü—ÍƒtƒH[ƒ}ƒbƒg‚ªˆá‚¤
							PNLContinID(hwnd, pprgGlobal->getresourceinstance(), 
										pprgGlobal->getapplicationname(), IDS_DATE_ERR);
							break;
						}
					}
					else
					{
						//	ŽžƒtƒH[ƒ}ƒbƒgƒ`ƒFƒbƒN
						if ( PNLCheckInputTime(pprgGlobal, &ppdData->stInput, 
												szPass ) == 0 )
						{
							//	“ü—ÍƒtƒH[ƒ}ƒbƒg‚ªˆá‚¤
							PNLContinID(hwnd, pprgGlobal->getresourceinstance(), 
										pprgGlobal->getapplicationname(), IDS_TIME_ERR);
							break;
						}
					}
					EndDialog(hwnd, IDOK);
					break;
				case IDCANCEL:						//	ƒLƒƒƒ“ƒZƒ‹
					EndDialog(hwnd, IDCANCEL);
					break;
				case IDC_KEYBOARD:					//	ƒL[ƒ{[ƒh
					hItem = GetDlgItem(hwnd, IDC_EDIT_PASSWORD);
					GetWindowRect(hItem, &rErea);
					if( ((ppdData->wDate >> 8)  & 0x1 ) == 1 )
						PNLPasswordKeyboard(hwnd, pprgGlobal, 
							STRING_KEY_TENKEY1_DEC+100, &rErea, IDC_EDIT_PASSWORD);
					else
						PNLPasswordKeyboard(hwnd, pprgGlobal, 
							STRING_KEY_TENKEY1_DEC, &rErea, IDC_EDIT_PASSWORD);
					break;
			}
			break;
			
		default:
			return(FALSE);
	}
#endif/* _OS9000 */
	return(TRUE);
}

// MODULE   : PNLInputTime
// ABSTRACT : Žž‚Ì“ü—Í
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:“ü—ÍŠ®—¹ 0:ƒLƒƒƒ“ƒZƒ‹
// CREATE   : 98-10-14    •‰Æ_•¶
// UPDATE   : none
int WINAPI PNLInputTime(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType,
				SYSTEMTIME *stNew, rect *prBounds, rect *prectFrame)
{
	int iRet;
	rect rectR;
	POINT *pt;
	PANEL_DATETIME pdData;

	ASSERT(pprgGlobal != NULL);
	
	//	ƒ^[ƒQƒbƒg‹éŒ`
	PNLOffsetRect(prBounds, &rectR, prectFrame);
	PNLGenRect2Rect(&rectR, &pdData.rErea);
	
	//	ƒNƒ‰ƒCƒAƒ“ƒgÀ•W‚ðƒXƒNƒŠ[ƒ“À•W‚Ö
	pt = (POINT *)&pdData.rErea;
	ClientToScreen(hWnd, pt);
	ClientToScreen(hWnd, pt+1);
	
	pprgGlobal->setdatedata(&pdData);				//	“ú•t“ü—Íƒ_ƒCƒAƒƒO—p
	pdData.wDate = wType;						//	0:Žž 1:“ú•t
	
/* XXX */
	if ( (wType & 0x0001) == 0 )
	{
		//	“ü—Íƒ_ƒCƒAƒƒO
		iRet = DialogBoxParam(pprgGlobal->getresourceinstance(), 
					MAKEINTRESOURCE(IDD_TIME), hWnd,					// 00.7.28 Bugfix 
					(DLGPROC)PNLInputTimeDlgProc, (long)pprgGlobal);
	}
	else
	{
		iRet = DialogBoxParam(pprgGlobal->getresourceinstance(), 
					MAKEINTRESOURCE(IDD_DATE), hWnd,					// 00.7.28 Bugfix
					(DLGPROC)PNLInputTimeDlgProc, (long)pprgGlobal);
	}
	
	pprgGlobal->setdatetimewindow(NULL);
	if ( iRet == IDOK )
	{
		*stNew = pdData.stInput;
		return(1);
	}
	return(0);
}



// MODULE   : PNLCheckInputTime
// ABSTRACT : “ü—ÍŽž‚ÌƒtƒH[ƒ}ƒbƒgŠm”F
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:OK 0:NG
// CREATE   : 98-10-14    •‰Æ_•¶
// UPDATE   : none
int WINAPI PNLCheckInputTime(PPANEL_RUN_GLOBAL pprgGlobal, SYSTEMTIME *pstInput, 
											_TCHAR *pszStr)
{
/* XXX */
#ifdef	_LINUX
	unsigned int	inputHour;
	unsigned int	inputMin;
	unsigned int	inputSecond;
#else //_OS9000
	__int64 inputHour;
	__int64 inputMin;
	__int64 inputSecond;
#endif//_OS9000
	size_t i, len;
	int iCount;
	
	len = lstrlen(pszStr);
	
	for ( i = 0, iCount = 0 ; i < len ; i++ )
	{
		if ( pszStr[i] == '\0' )
			break;
		if ( pszStr[i] == '.' )
			iCount++;
	}
	if ( iCount != 2 )
		return(0);
	
/* XXX */
#ifdef	_LINUX
	_stscanf3( pszStr, "%lu.%lu.%lu", &inputHour, &inputMin, 
												&inputSecond );
#else //_OS9000
	_stscanf(pszStr,TEXT("%I64u.%I64u.%I64u"),&inputHour, &inputMin, 
														&inputSecond);
#endif//_OS9000
	if ( inputHour < 0 || inputHour > 23 )
		return(0);
	if ( inputMin < 0 || inputMin > 59 )
		return(0);
	if ( inputSecond < 0 || inputSecond > 59 )
		return(0);
	pstInput->wHour = (WORD)inputHour;
	pstInput->wMinute = (WORD)inputMin;
	pstInput->wSecond = (WORD)inputSecond;
	return(1);
}



// MODULE   : PNLCheckInputDate
// ABSTRACT : “ü—Í“ú•t‚ÌƒtƒH[ƒ}ƒbƒgŠm”F
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:OK 0:NG
// CREATE   : 98-10-14    •‰Æ_•¶
// UPDATE   : none
int WINAPI PNLCheckInputDate(PPANEL_RUN_GLOBAL pprgGlobal, SYSTEMTIME *pstInput, 
											_TCHAR *pszStr)
{
/* XXX */
#ifdef	_LINUX
	unsigned int	inputYear;
	unsigned int	inputMonth;
	unsigned int	inputDay;
#else //_OS9000
	__int64 inputYear;
	__int64 inputMonth;
	__int64 inputDay;
#endif//_OS9000
	size_t i, len;
	int iCount;
	
	len = lstrlen(pszStr);
	
	for ( i = 0, iCount = 0 ; i < len ; i++ )
	{
		if ( pszStr[i] == '\0' )
			break;
		if ( pszStr[i] == '.' )
			iCount++;
	}
	if ( iCount != 2 )
		return(0);

	NSBS_PNL_INPUT_DATA_STSCANF(pszStr, NSBS_PNL_INPUT_DATA_FMT, 
								&inputYear, &inputMonth, &inputDay);
	if ( inputYear < 1970 || inputYear > 65535 )
		return(0);
	if ( inputMonth < 1 || inputMonth > 12 )
		return(0);
	if ( inputDay < 1 || inputDay > 31 )
		return(0);
	pstInput->wYear = (WORD)inputYear;
	pstInput->wMonth = (WORD)inputMonth;
	pstInput->wDay = (WORD)inputDay;
	return(1);
}
