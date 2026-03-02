/*
// @(h) SendMessageW.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
*/
#include "runv3commoninclude.h"
#include "MessageQueue.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
BOOL WinEmuWriteParam( HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam, int nPos );
/*
//
//  機能     : メッセージのセンドを行なう
//  
//  機能説明 : 指定画面ハンドルへメッセージをセンドする
//
//  返り値   : 1 ： 成功 ／ 0：失敗
//  
//  備考     : 
//
*/  
/* XXX */ /* no use? */
LRESULT	SendMessageW(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	MessageQueue::MSG msg;
	msg.hWnd = hWnd;
	msg.msg  = Msg;
	msg.wParam = wParam;
	msg.lParam = lParam;
	MessageQueue::GetInstance().Send( msg );
	WinEmuWriteParam( hWnd, Msg, wParam, lParam, 0 );
//====================================================
// [NSV3 Porting] <Planio#107>
//====================================================
#ifdef _LINUX
	using xw::Display;
	Display& display = Display::GetDefault();
	display.Dispatch( msg.hWnd, msg.msg, msg.wParam, msg.lParam );
	return TRUE;
#endif/*_LINUX*/
}
 
#ifndef UNICODE
LRESULT	SendMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	return( SendMessageW( hWnd, Msg, wParam, lParam ) );
}
#endif /* UNICODE */
