// ============================================================================
// @(h) DBGWIND.cpp

//	
//	デバッグウィンドウ表示
//	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/* __NBR__ -- */
#ifdef _WIN32_WCE
#define WS_CREATE_WINDOW_PROPERTY   WS_VISIBLE | WS_CAPTION | WS_SYSMENU | \
									WS_CLIPCHILDREN | WS_HSCROLL | WS_VSCROLL
#else
#define WS_CREATE_WINDOW_PROPERTY   WS_VISIBLE | WS_OVERLAPPEDWINDOW | \
									WS_CLIPCHILDREN | WS_HSCROLL | WS_VSCROLL
#endif
/* XXX */

#ifndef	_LINUX
// MODULE   : PNLDebugWindowProc
// ABSTRACT : デバッグウィンドウメッセージ処理
// FUNCTION : none
// NOTE     : デバッグウィンドウメッセージ処理
// RETURN   : 
// CREATE   : 98-10-27    普家浩文
// UPDATE   : none
LRESULT CALLBACK PNLDebugWindowProc(HWND hWnd, UINT message, 
									WPARAM wParam, LPARAM lParam)
{
	static PPANEL_RUN_GLOBAL pprgGlobal;
#ifndef _WIN32_WCE
	WINDOWPLACEMENT lpW;
	DWORD sz;
#endif
    PAINTSTRUCT ps;
	RECT rectClient;
    HDC hdc;
	ULONG ul;
	int iHscrollInc, iVscrollInc ;
	int iLine, iPaintBeg, iPaintEnd;
	_TCHAR *ptc;
	int i;
	POINT ptl;
#ifdef _WIN32_WCE
	TEXTMETRIC tm;
#endif
	
    switch (message) 
	{
		case WM_CREATE:
			memmove(&ul, (void *)lParam, sizeof(void *));
			pprgGlobal = (PPANEL_RUN_GLOBAL)ul;
			pprgGlobal->setdebughandler(hWnd);
			//	フォントサイズを取得する
			hdc = GetDC(hWnd);
#ifdef _WIN32_WCE
			GetTextMetrics(hdc, &tm);
			pprgGlobal->setcharwidth(tm.tmMaxCharWidth);
			pprgGlobal->getcharheight(tm.tmHeight + pprgGlobal->getdscoffset());
#else
			sz = GetTabbedTextExtent(hdc, _TEXT("W"), 1, 0, NULL);
			pprgGlobal->setcharwidth(sz & 0xffff);			//	1文字幅
														//	1文字高さ 
			pprgGlobal->setcharheight((sz >> 16) + pprgGlobal->getdscoffset());
#endif
			pprgGlobal->setlineheight(pprgGlobal->getcharheight() + pprgGlobal->getdscoffset());
			ReleaseDC(hWnd, hdc);
			
			pprgGlobal->setcaps(pprgGlobal->getcharwidth());
			pprgGlobal->settotaltext(PNL_DEBUG_COLUMN * pprgGlobal->getcaps());
			
			break;
		
		case WM_CLOSE:
			return (DefWindowProc(hWnd, message, wParam, lParam));
		
		case WM_SIZE:
#ifdef _WIN32_WCE
			GetClientRect(hWnd, (LPRECT)&rectClient);
			pprgGlobal->setxclient(rectClient.right-rectClient.left);
			pprgGlobal->setyclient(rectClient.bottom-rectClient.top);
#else
			pprgGlobal->setxclient(LOWORD(lParam));
			pprgGlobal->setyclient(HIWORD(lParam));
#endif
			
			pprgGlobal->sethscrollmax(max(0, pprgGlobal->gettotaltext() - 
										  pprgGlobal->getxclient()));
			pprgGlobal->sethscrollposition(min (pprgGlobal->gethscrollposition(), 
												pprgGlobal->gethscrollmax()));

			SetScrollRange(hWnd, SB_HORZ, 0, pprgGlobal->gethscrollmax(), TRUE);
			SetScrollPos(hWnd, SB_HORZ, pprgGlobal->gethscrollposition(), TRUE);

			pprgGlobal->setvscrollmax(max(0, pprgGlobal->getbuffernow() + 1 - 
										  pprgGlobal->getyclient() / pprgGlobal->getcharheight()));
			pprgGlobal->setvscrollposition(
				min (pprgGlobal->getvscrollposition(),
					 pprgGlobal->getvscrollmax()));
			
			SetScrollRange(hWnd, SB_VERT, 0, pprgGlobal->getvscrollmax(), TRUE);
			SetScrollPos(hWnd, SB_VERT, pprgGlobal->getvscrollposition(), TRUE);
			
			return 0 ;
		
		case WM_PAINT:
		    hdc = BeginPaint(hWnd, &ps);
			
			//	画面消去
			GetClientRect(hWnd, (LPRECT)&rectClient);
			Rectangle(hdc, rectClient.left-1, rectClient.top-1,
								rectClient.right+1, rectClient.bottom+1);
			iPaintBeg = max (0, pprgGlobal->getvscrollposition() +
			            (pprgGlobal->getyclient() - rectClient.bottom) 
						/ pprgGlobal->getcharheight()) ;
			iPaintEnd = min (pprgGlobal->getbuffernow(), 
					pprgGlobal->getvscrollposition() +
		            (pprgGlobal->getyclient() - rectClient.top) 
						/ pprgGlobal->getcharheight() + 1) ;


			
#ifndef _WIN32_WCE
			SetTextAlign(hdc, TA_BASELINE);	//	テキストの表示位置 
#endif
			SetBkMode(hdc, TRANSPARENT);
			
			//	メッセージ表示
			for ( iLine = iPaintBeg ; iLine < iPaintEnd ; iLine++)
			{
				i = ( pprgGlobal->getbufferstart() + iLine )%pprgGlobal->getbufferlineson();
				ptl.x = pprgGlobal->getcaps() - 
						pprgGlobal->gethscrollposition() * DRAW_PITCHX;
				ptl.y = pprgGlobal->getcharheight() * 
					(iLine - pprgGlobal->getvscrollposition()) + pprgGlobal->getlineheight();
				ptc = pprgGlobal->getdebugbuffer(i*PNL_DEBUG_COLUMN);
#ifdef _WIN32_WCE
				ExtTextOut(hdc, ptl.x, ptl.y, 0, 
							NULL, ptc, lstrlen(ptc), NULL);
#else
				TextOut(hdc, ptl.x, ptl.y, ptc, lstrlen(ptc));
#endif
			}
			
		    EndPaint(hWnd, &ps);
			break;
		
		case WM_HSCROLL:
			switch (LOWORD(wParam))
			{
				case SB_LINELEFT:
				     iHscrollInc = -pprgGlobal->getcaps() ;
				     break ;
				case SB_LINERIGHT:
				     iHscrollInc = pprgGlobal->getcaps() ;
				     break ;
				case SB_PAGELEFT:
				     iHscrollInc = -DRAW_PITCHX * pprgGlobal->getcaps() ;
				     break ;
				case SB_PAGERIGHT:
				     iHscrollInc = DRAW_PITCHX * pprgGlobal->getcaps() ;
				     break ;
				case SB_THUMBPOSITION:
				     iHscrollInc = HIWORD(wParam) - pprgGlobal->gethscrollposition();
				     break ;
				default:
				     iHscrollInc = 0 ;
				     break ;
			}
			iHscrollInc = max (-pprgGlobal->gethscrollposition(),
							   min (iHscrollInc, pprgGlobal->gethscrollmax() -
									pprgGlobal->gethscrollposition()));
			
			if (iHscrollInc != 0)
			{
				pprgGlobal->addhscrollposition(iHscrollInc);
				SetScrollPos(hWnd, SB_HORZ, pprgGlobal->gethscrollposition(), TRUE);
				InvalidateRect(hWnd, NULL, TRUE);
			}
			break;
		
		case WM_VSCROLL:
			switch (LOWORD (wParam))
			{
				case SB_LINEUP:
					iVscrollInc = -1 ;
			        break ;
				case SB_LINEDOWN:
			    	iVscrollInc = 1 ;
					break ;
				case SB_PAGEUP:
			    	iVscrollInc = min (-1, -pprgGlobal->getyclient() / 
													pprgGlobal->getcharheight()) ;
					break ;
				case SB_PAGEDOWN:
			    	iVscrollInc = max (1, pprgGlobal->getyclient() / 
													pprgGlobal->getcharheight()) ;
			    	break ;
				case SB_THUMBPOSITION:
					iVscrollInc = HIWORD (wParam) - pprgGlobal->getvscrollposition();
					break ;
				default:
			    	iVscrollInc = 0 ;
			    	break ;
			}
			iVscrollInc = max (-pprgGlobal->getvscrollposition(), 
								min (iVscrollInc, pprgGlobal->getvscrollmax() -
								pprgGlobal->getvscrollposition())) ;
			
			if (iVscrollInc != 0)
			{
				pprgGlobal->addvscrollposition(iVscrollInc);
				SetScrollPos(hWnd, SB_VERT, pprgGlobal->getvscrollposition(), TRUE);
				InvalidateRect(hWnd, NULL, TRUE);
			}
			break;
		
		case WM_DESTROY:
			PostQuitMessage(0);
			break;
		
		case WM_USER:
			switch(LOWORD(wParam))
			{
				case 1:		//	バッファへ追加
					if ( pprgGlobal->getdebugstop() == 1 )
						break;
					if ( pprgGlobal->getbuffernow() < pprgGlobal->getbufferlineson() )
					{
						i = pprgGlobal->getbuffernow();
						pprgGlobal->setbuffernow(pprgGlobal->getbuffernow() + 1);
					}
					else
					{
						i = pprgGlobal->getbufferstart() % pprgGlobal->getbufferlineson();
						pprgGlobal->setbufferstart(pprgGlobal->getbufferstart() + 1);
					}
					ptc = pprgGlobal->getdebugbuffer(i*PNL_DEBUG_COLUMN);
					lstrcpy(ptc, (_TCHAR*)lParam);
					InvalidateRect(hWnd, NULL, TRUE);
					SendMessage(hWnd,WM_SIZE,0,MAKELPARAM(pprgGlobal->getxclient(),
						pprgGlobal->getyclient()));
					break;
				case 2:		//	バッファクリア
					pprgGlobal->setbuffernow(0);
					pprgGlobal->setbufferstart(0);
					InvalidateRect(hWnd, NULL, TRUE);
					break;
				case 0:		//	アクティブにする
				default:
					//	フォーカスセット
#ifdef _WIN32_WCE
					SetActiveWindow(hWnd);
#else
					lpW.length = sizeof(WINDOWPLACEMENT);
					GetWindowPlacement(hWnd, &lpW);
					ShowWindow(hWnd, SW_SHOWMINIMIZED);
					if ( lpW.showCmd == SW_SHOWMAXIMIZED )
						ShowWindow(hWnd, SW_SHOWMAXIMIZED);
					else
						ShowWindow(hWnd, SW_RESTORE);
#endif
					break;
			}
			break;
		
		default:
		    return (DefWindowProc(hWnd, message, wParam, lParam));
    }
	return(1);
}
#endif//!_LINUX

#ifndef	_LINUX
// MODULE   : PNLDebugWindowThread
// ABSTRACT : デバッグウィンドウスレッド
// FUNCTION : none
// NOTE     : デバッグウィンドウスレッド
// RETURN   : 
// CREATE   : 98-10-27    普家浩文
// UPDATE   : none
void __cdecl PNLDebugWindowThread(LPVOID pParam)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	_TCHAR szBuf1[STRING_MAX+1];
	_TCHAR szBuf[STRING_MAX+1];
	MSG   msg;
	WNDCLASS  wc;
	HWND hWnd;
	static ATOM atm = (ATOM)NULL;

	ASSERT(pParam != NULL);

	pprgGlobal = (PPANEL_RUN_GLOBAL)pParam;
	PNLLoadStringGlobal(pprgGlobal, IDS_DEBUGWINDOW, szBuf1);
	_stprintf(szBuf, szBuf1, pprgGlobal->getapplicationname());
	
	//	ウィンドウを作成する
	if ( atm == (ATOM)NULL )
	{
		//	ウィンドウクラスを作成する
		wc.style = 0;
    	wc.lpfnWndProc = (WNDPROC)PNLDebugWindowProc;
    	wc.cbClsExtra = 0;
    	wc.cbWndExtra = 0;
    	wc.hInstance = pprgGlobal->getpanelinstance();
	    wc.hIcon = LoadIcon(pprgGlobal->getresourceinstance(), 
										MAKEINTRESOURCE(IDI_ICON2));
#ifdef _WIN32_WCE 
    	wc.hCursor = NULL;
#else
    	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
#endif
    	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    	wc.lpszMenuName =  NULL;
    	wc.lpszClassName = szBuf;
		atm = RegisterClass(&wc);
		if ( atm == (ATOM)NULL )
		{
			pprgGlobal->setdebugwindow(0);
			_endthread() ;
		}
	}
	
	//	ウィンドウ作成
	hWnd = CreateWindow(szBuf, szBuf,
                        WS_CREATE_WINDOW_PROPERTY,
	                    0,0,CW_USEDEFAULT,CW_USEDEFAULT,
	                    NULL, NULL, pprgGlobal->getpanelinstance(),
						(void *)pprgGlobal);
	if ( hWnd == (HWND)NULL )
	{
		pprgGlobal->setdebugwindow(0);
		_endthread() ;
	}
	pprgGlobal->setdebughandler(hWnd);
	
	//	メッセージループ
	while ( GetMessage(&msg,NULL, 0,0) )
	{
        TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	
	free(pprgGlobal->getdebugbuffer());
	pprgGlobal->setdebugwindow(0);
	PNLTraceStart(pprgGlobal, 0);
	_endthread();
}
#endif//!_LINUX


#ifndef	_LINUX
// MODULE   : PNLDebugWindow
// ABSTRACT : デバッグウィンドウ
// FUNCTION : none
// NOTE     : デバッグウィンドウを作成する
// RETURN   : 
// CREATE   : 98-10-27    普家浩文
// UPDATE   : none
int WINAPI PNLDebugWindow(PPANEL_RUN_GLOBAL pprgGlobal)
{
	size_t sz;

	ASSERT(pprgGlobal != NULL);

	if ( pprgGlobal->getdebugwindow() != 0
		 && pprgGlobal->getdebugwindow() != (ULONG)-1 )
	{
		//	すでにウィンドウが起動されている。
		//	そのウィンドウをアクティブにする
		PostMessage(pprgGlobal->getdebughandler(), WM_USER, 0, 0);
		return(0);
	}
	
	//	デバッグ用のスレッドを起動する
	if ( pprgGlobal->getbufferlines() < 1 || 
		 pprgGlobal->getbufferlines() > PNL_DEBUG_LINES_MAX)
		pprgGlobal->setbufferlines(PNL_DEBUG_LINES);
	pprgGlobal->setdscoffset(2);
	pprgGlobal->setbuffernow(0);				//	デバッグウィンドウ現在行
	pprgGlobal->setbufferstart(0);
	pprgGlobal->setdebugstop(1);
	pprgGlobal->setbufferlineson(pprgGlobal->getbufferlines());
	sz = pprgGlobal->getbufferlines() * PNL_DEBUG_COLUMN*sizeof(_TCHAR);
											//	デバッグ文字列へのポインタ
	pprgGlobal->setdebugbuffer((_TCHAR *)malloc(sz));
	if ( pprgGlobal->getdebugbuffer() == NULL )
		return(0);
	pprgGlobal->cleardebugbuffer(0, sz);
	
#ifdef __WCE211__
	pprgGlobal->setdebugwindow(
		_beginthread((LPTHREAD_START_ROUTINE)PNLDebugWindowThread, 8192, pprgGlobal));
#else
	pprgGlobal->setdebugwindow(
		_beginthread(PNLDebugWindowThread, 8192, pprgGlobal));
#endif
	
	if ( pprgGlobal->getdebugwindow() == (ULONG)-1 )
	{
		//	失敗
		free(pprgGlobal->getdebugbuffer());
		return(0);
	}
	
	//	ウィンドウが作成されるのを待つ
	for ( ; pprgGlobal->getdebughandler() == NULL && pprgGlobal->getdebugwindow() != 0 ; )
		Sleep(10);
	
	PNLTraceStart(pprgGlobal, 0);
	return(1);
}
#endif//!_LINUX



#ifndef	_LINUX
// MODULE   : PNLTraceStart
// ABSTRACT : トレース開始
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-31    普家浩文
// UPDATE   : none
void WINAPI PNLTraceStart(PPANEL_RUN_GLOBAL pprgGlobal, int nMode)
{
	BOOL bFg;

	ASSERET(pprgGlobal != NULL);

	if ( nMode == 1 )				//	開始
	{
		if ( pprgGlobal->getdebugwindow() == 0 || 
						pprgGlobal->getdebugwindow() == (ULONG)-1 )
			pprgGlobal->setdebugstop(1);
		else
			pprgGlobal->setdebugstop(0);
	}
	else							//	停止
	{
		pprgGlobal->setdebugstop(1);
	}
	
	//	トレース実行は不可？
	if ( pprgGlobal->getdebugstop() == 0 || pprgGlobal->getdebugwindow() == 0 ||
							pprgGlobal->getdebugwindow() == (ULONG)-1 )
		bFg = 0;
	else
		bFg = 1;
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_TRACE_START,
								bFg == 1 ? MF_ENABLED : MF_GRAYED);
	
	//	トレース停止は不可？
	if ( pprgGlobal->getdebugstop() == 1 || pprgGlobal->getdebugwindow() == 0 ||
							pprgGlobal->getdebugwindow() == (ULONG)-1 )
		bFg = 0;
	else
		bFg = 1;
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_TRACE_STOP,
								bFg == 1 ? MF_ENABLED : MF_GRAYED);

}
#endif//!_LINUX



// MODULE   : PNLDebugWindowText
// ABSTRACT : デバッグウィンドウへテキストをセット
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-27    普家浩文
// UPDATE   : none
int WINAPI PNLDebugWindowText(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcString)
{
#ifndef	_LINUX
	ASSERT(pprgGlobal != NULL);

	if( !pprgGlobal->getdebugstop() )
		SendMessage(pprgGlobal->getdebughandler(), WM_USER, 1, (LPARAM)ptcString);
#endif//!_LINUX
	return(1);
}

// MODULE   : PNLDebugWindowText
// ABSTRACT : デバッグウィンドウへテキストをセット
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-27    普家浩文
// UPDATE   : none
int WINAPI PNLDebugWindowTextTime(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcString)
{
#ifndef	_LINUX
	_TCHAR szBuf1[STRING_MAX+1];

	ASSERT(pprgGlobal != NULL);

	if( !pprgGlobal->getdebugstop()){
		_stprintf(szBuf1,TEXT("Debug %s Time = %u"),ptcString,GetTickCount());
		SendMessage(pprgGlobal->getdebughandler(), WM_USER, 1, (LPARAM)szBuf1);
	}
#endif//!_LINUX
	return(1);
}


// MODULE   : PNLDebugWindowTextID
// ABSTRACT : デバッグウィンドウへテキストをセット
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-27    普家浩文
// UPDATE   : none
int WINAPI PNLDebugWindowTextID(PPANEL_RUN_GLOBAL pprgGlobal, int nMode, int iRet, 
	_TCHAR *pszProc, char *pcLib, SYSTEMTIME *pstNow, SYSTEMTIME *pstOld,
	ULONG ulSequence)
{
#ifndef	_LINUX
	_TCHAR *pszForm1 = TEXT("%02u:%02u:%02u.%03u [%u]START %s%s");
	_TCHAR *pszForm2 = TEXT("%02u:%02u:%02u.%03u [%u]END   %s%s RET:%d (%I64umsec)");
	_TCHAR szBuf1[STRING_MAX+1];
	_TCHAR *pszBuf2 = TEXT("");
	unsigned __int64 i64One;
	FILETIME ftNow;
	FILETIME ftOld;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体

	ASSERT(pprgGlobal != NULL);
	ASSERT(pstNow != NULL);

	if ( pprgGlobal->getdebughandler() == (HWND)NULL )
		return(0);
	
	if ( pcLib != NULL )
	{
		memmove(&ppdaAction, pcLib, sizeof(void*));
		if ( ppdaAction == NULL )
			return(0);					//	DLLなし
		pszBuf2 = ppdaAction->szActName;
	}
	
	if ( nMode == 0 )
	{
		//	START
		_stprintf(szBuf1, pszForm1, pstNow->wHour, pstNow->wMinute, 
							pstNow->wSecond, pstNow->wMilliseconds,
							ulSequence, pszBuf2, pszProc);
	}
	else
	{
		//	END
		SystemTimeToFileTime(pstNow, &ftNow);
		SystemTimeToFileTime(pstOld, &ftOld);
		i64One = PNLTimeMinus(&ftNow, &ftOld);
		_stprintf(szBuf1, pszForm2, pstNow->wHour, pstNow->wMinute, 
							pstNow->wSecond, pstNow->wMilliseconds,
							ulSequence, pszBuf2, pszProc, iRet, i64One);
	}
	
	SendMessage(pprgGlobal->getdebughandler(), WM_USER, 1, (LPARAM)&szBuf1[0]);
#endif//!LINUX
	return(1);
}
