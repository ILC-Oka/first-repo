// ============================================================================
// @(h) KEYIN.cpp

//	
//	キー入力処理
//	
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.03	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "IPSSCommonInclude.h"
#include "resource.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define INP_KEY_DOWN    1        /* Key down (pressed) */
#define INP_KEY_UP      2        /* Key up (released) */
#define INP_KEY_R1          0xffd2
#define INP_KEY_R2          0xffd3
#define INP_KEY_R3          0xffd4
//===============================================================
//[NSV3 Porting]:: keyboard implementation
//===============================================================
#ifdef _LINUX							//NSV3 Porting: Keyboard Implementation
extern COMMON_DATA *wincmn;
#endif
// MODULE   : PNLKeyDown
////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * WIN_MSG_KEY_UP/WM_KEYUPメッセージ処理関数です \n
 * 渡されたキーコードを調べて各処理を行う。
 * @param HWND hWnd \n
 *         I: ウィンドウハンドル \n
 * @param WPARAM uParam \n
 * 			I: メッセージパラメータ１(キーコード) \n
 *             INP_KEY_R1(0xffd2)/INP_KEY_R2(0xffd3)/INP_KEY_R3(0xffd3)/INP_KEY_R15+1(0xffe1)のみ対応\n
 * @param LPARAM lParam \n
* 			I: メッセージパラメータ２(未使用)
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 *
 * @return int  0 : ﾌｧﾝｸｼｮﾝキー以外０固定 \n
 *		       10 : ﾌｧﾝｸｼｮﾝｷｰ実行：\n
 *
 * @see FrameWndProc(),PNLChildWndProc() 
 * @todo 1. 2008/07/25 [NSV810] NS15 ﾌｧﾝｸｼｮﾝｷｰのﾒｯｾｰｼﾞ処理を追加する
 */
int WINAPI PNLKeyUp(HWND hWnd, WPARAM uParam, LPARAM lParam, 
										PPANEL_RUN_WINDOW pprwGlobal)
{
	int 				iRet 		= 0;
	PPANEL_RUN_GLOBAL 	pprgGlobal	= NULL;

	if ( pprwGlobal == NULL ) {
		return 0;									//	画面未ロード
	}
	
	pprgGlobal = pprwGlobal->getrunglobal();
	short nWcnt;
	for(nWcnt = pprgGlobal->getmaxopen() - 1; nWcnt >= 0; nWcnt--){/* popupの入力を優先 */
		if(pprgGlobal->getchildrunwindow(nWcnt)){
			if(pprgGlobal->getchildrunwindow(nWcnt)->getoninput()==1){
				pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
				pprgGlobal->setrunwindow(pprwGlobal);
				break;
			}
		}
	}
	if ( pprwGlobal->getoninput() == 1 ) {
		/// 入力モード
		;
	} else {
		/// ﾌｧﾝｸｼｮﾝｷｰは、入力モード中処理しない
		/// ﾌｧﾝｸｼｮﾝｷｰｺｰﾄﾞならﾌｧﾝｸｼｮﾝｷｰ処理実施して抜ける
		if ( ( uParam == INP_KEY_R1 ) || ( uParam == INP_KEY_R2 ) ||
			 ( uParam == INP_KEY_R3 ) ) {
			return PNLFunctionKeyEvent( uParam, INP_KEY_UP, pprwGlobal) ;
		}
	}
	return iRet;
}
////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * WIN_MSG_KEY_DOWN/WM_KEYDOWNメッセージ処理関数です \n
 * 渡されたキーコードを調べて各処理を行う。
 * @param HWND hWnd \n
 *         I: ウィンドウハンドル \n
 * @param WPARAM uParam \n
 * 			I: メッセージパラメータ１(キーコード) \n
 *             VK_BACK(0x08)/VK_CLEAR(0x0C)/VK_HOME(0x24)/VK_ESCAPE(0x1B)/VK_RETURN(0x0D)のみ対応\n
 *             NSV5:VK_LEFT(0x25)/VK_RIGHT(0x27)でのカーソル移動に対応
 * @param LPARAM lParam \n
 * 			I: メッセージパラメータ２(0:バーコード入力/1:仮想キー入力) \n
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 *
 * @return int  0 : ENTERキー以外０固定 \n
 *              0 : ENTERキーのみ：入力処理キャンセル \n
 *		        1 : ENTERキーのみ：入力確定(バーコード入力の場合、連続入力オプション処理を行う) \n
 *		       10 : ファンクションキー入力(NSV810 NS15対応で追加) \n
 *			   -1 : ENTERキーのみ：入力中文字列をキャンセル \n
 *
 * @see FrameWndProc(),PNLChildWndProc() 
 * @todo 1. 2008/07/25 [NSV810] NS15 ﾌｧﾝｸｼｮﾝｷｰのﾒｯｾｰｼﾞ処理を追加する
 * @todo 2. 2011.04.06 [APT10-050] NS15でENTERキー押下後ファンクションキーが効かなくなる件を修正
 */
int WINAPI PNLKeyDown(HWND hWnd, WPARAM uParam, LPARAM lParam, 
											PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	ULONG ulHotKey = 0;
	WORD wShift;
	WORD wCtrl;
	WORD wTemp;
#ifndef	 _LINUX
	SYSTEMTIME stNow;
#endif//!_OS9000
	int iRet = 0;

	if ( pprwGlobal == NULL )
		return 0;									//	画面未ロード
	
	pprgGlobal = pprwGlobal->getrunglobal();
	short nWcnt;
	for(nWcnt = pprgGlobal->getmaxopen() - 1; nWcnt >= 0; nWcnt--){/* popupの入力を優先 */
		if(pprgGlobal->getchildrunwindow(nWcnt)){
			if(pprgGlobal->getchildrunwindow(nWcnt)->getoninput()==1){
				pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
				pprgGlobal->setrunwindow(pprwGlobal);
				break;
			}
		}
	}
	
	//	イベント無監視時間に現在時間セット
#ifdef	_LINUX
	(void)_os_getime( &pprgGlobal->getlastevent()->time, &pprgGlobal->getlastevent()->tick );
#else //_OS9000
	GetSystemTime(&stNow);
	SystemTimeToFileTime(&stNow, &pprgGlobal->ftLastEvent);
#endif//_OS9000
	
	if ( ( GetKeyState(VK_LSHIFT) & 0x8000 ) != 0 || 
					( GetKeyState(VK_RSHIFT) & 0x8000 ) != 0  )
		wShift = 1;
	else
		wShift = 0;
	if ( ( GetKeyState(VK_CONTROL) & 0x8000 ) != 0 )
		wCtrl = 1;
	else
		wCtrl = 0;
	
	if ( pprwGlobal->getoninput() == 1 )
	{
		//	入力中

		// [NSV820] CB56 : パスワード入力中はパスワードダイアログに対してのみキーを通知
		if ( IPSSKeyIgnorePWD_POP(nWcnt) ){
			MessageBeep(MB_ICONASTERISK);
			return 0;
		}

		// [NSV830] 入力方法制限(BCR/機能部品)
		short	nLimitOtherInput = pprwGlobal->getnLimitOtherInput();
		if ( nLimitOtherInput == LMT_OTHER_INP_ONLY_BCR ){
			// 機能部品で入力＝禁止、BCR入力＝許可
			if ( lParam != KEYMETHOD_BCR_FK ){
				// BCRからの入力ではない
				MessageBeep(MB_ICONASTERISK);
				return 0;
			}
		}else if (nLimitOtherInput == LMT_OTHER_INP_ONLY_TSW ){			
			// 機能部品で入力＝許可、BCR入力＝禁止
			if ( lParam != KEYMETHOD_USRTSW ){
				// 機能部品からの入力ではない
				MessageBeep(MB_ICONASTERISK);
				return 0;
			}
		}

		switch(uParam)
		{
			case VK_LEFT:						//	NSV5:LEFT
				// 先頭にカーソルがある時は処理しない
				if ( pprwGlobal->getcursorpos() == 0 ){
					break;
				}
				/* カーソル位置を変更する */
				pprwGlobal->decrementcursorpos();

				//	位置が変わったので再表示
				PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						pprwGlobal->getcellx(), pprwGlobal->getcelly(),1);
				break;
				
			case VK_RIGHT:						//	NSV5:RIGHT
				// 最後にカーソルがある時は処理しない
				if ( pprwGlobal->getcursorpos() >= pprwGlobal->getinputlen() ){
					break;
				}
				/* カーソル位置を変更する */
				pprwGlobal->incrementcursorpos();

				//	位置が変わったので再表示
				PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						pprwGlobal->getcellx(), pprwGlobal->getcelly(),1);
				break;
				
			case VK_BACK:					//	BS
				// 先頭にカーソルがある時は処理しない
				if ( pprwGlobal->getcursorpos() == 0 ){
					break;
				}
				pprwGlobal->setnoinput(0);		//	入力モード後未入力OFF(入力した)
#ifdef _UNICODE
				wTemp = pprwGlobal->getinputlen()-pprwGlobal->getcursorpos()+1;
				pprwGlobal->moveinput(pprwGlobal->getcursorpos()-1, pprwGlobal->getcursorpos(), wTemp * sizeof(_TCHAR));
				pprwGlobal->decrementcursorpos();
				pprwGlobal->addinputlen(-1);	//	現在の文字列入力長
#else
				{
					// 最後の文字しか削除できない
					WCHAR szBuf[STRING_MAX_CHAR + 2];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)pprwGlobal->getinput(), 
								pprwGlobal->getinputlen() + 1, szBuf, sizeof(szBuf) );
					szBuf[wcslen(szBuf) - 1] = L'\0';
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
								-1, (LPSTR)pprwGlobal->getinput(), STRING_MAX_CHAR + 2, NULL, NULL);
					pprwGlobal->setcursorpos(_tcslen(pprwGlobal->getinput()));
					pprwGlobal->setinputlen(pprwGlobal->getcursorpos());
				}
#endif
				
				//	文字が変わったので表示
				PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						pprwGlobal->getcellx(), pprwGlobal->getcelly(),1);
				break;
				
			/* NSV5:カーソル移動できるようになったので[DEL]キーサポートを追加 */
			case VK_DELETE:	
				// 最後にカーソルがある時は処理しない
				if ( pprwGlobal->getcursorpos() >= pprwGlobal->getinputlen() ){
					break;
				}
				pprwGlobal->setnoinput(0);		//	入力モード後未入力OFF(入力した)
#ifdef _UNICODE
				wTemp = pprwGlobal->getinputlen()-pprwGlobal->getcursorpos();
				pprwGlobal->moveinput(pprwGlobal->getcursorpos(),
									  pprwGlobal->getcursorpos()+1,
									  wTemp * sizeof(_TCHAR));
				pprwGlobal->addinputlen(-1);	//	現在の文字列入力長
#else
				/* Win9X系の時は全角の場合に2文字分変更するのでﾁｪｯｸする */
				nLen = (short)strlen( &pprwGlobal->szInput[pprwGlobal->wCursorPos] );
				strcpy( cWork, &pprwGlobal->szInput[pprwGlobal->wCursorPos] );
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED,cWork,-1,szWork,1024);
				szWork[1] = 0x00;
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK,(WCHAR*)szWork, -1,
									cWork, sizeof(cWork),NULL, NULL);
				nBSLen = (short)strlen( cWork );	/* 1=半角 or 2=全角 */
				memmove(&pprwGlobal->szInput[nLen],
						&pprwGlobal->szInput[nLen+nBSLen],
						(nLen - nBSLen + 1) );
				pprwGlobal->wInputLen -= nBSLen;	//	現在の文字列入力長
#endif
// Y.Tsuji 95対応 <<
				//	文字が変わったので表示
				PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						pprwGlobal->getcellx(), pprwGlobal->getcelly(),1);
				break;

			case VK_HOME:					//	HOME
			case VK_CLEAR:					//	CLR
				pprwGlobal->setnoinput(0);		//	入力モード後未入力
												//	入力文字列クリア
				pprwGlobal->setinputall(0);
				pprwGlobal->setcursorpos(0);	//	入力文字列カーソル位置
				pprwGlobal->setinputlen(0);		//	現在の文字列入力長

				if(pprgGlobal->getduringnewinput())
					break;		// 拡張数字入力中の時は不要

				//	文字が変わったので表示
				PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						pprwGlobal->getcellx(), pprwGlobal->getcelly(),1);
				break;
				
			case VK_ESCAPE:					//	ESC
				//	入力の中止
				pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
				pprwGlobal->setoninput(0);
		
				//	入力文字列の確定(何も入力なし)
				PNLStringEnter(pprwGlobal, CANCEL_EVENT);
//===============================================================================================
// [NSV3 Porting] Keyboard Implementation, post "CLOSE" if system dialog/pop up screen are active
//===============================================================================================
#ifdef _LINUX
				if(lParam == KEYMETHOD_BCR_FK && (CheckSystemDialog( CHK_SYSDLG_DISP )||CheckSystemDialog( CHK_POPUP_DISP )))
				{
					wincmn-> setbEndFlag (0); // added for Cancel button of K. Konomi Dialog
					PostMessage(hWnd,WM_CLOSE,0,0L);
				}
#endif
				break;
			case VK_RETURN:					//	Enter
				//	入力の終了
				//  [Ver5.0ﾌｫｰｶｽ改善]ﾊﾞｰｺｰﾄﾞによる入力で、ｼｽﾃﾑﾀﾞｲｱﾛｸﾞが表示されている場合は、確定しない
//====================================================
// [NSV3 Porting] not required, may have TBD for barcode support
//====================================================
#ifndef _LINUX
				if( lParam==0 && CheckSystemDialog( CHK_SYSDLG_DISP ) ) {

					break;
				}
#endif /* _LINUX */
				pprwGlobal->setoninput(0);
				//	入力文字列の確定
				iRet = PNLStringEnter(pprwGlobal, WRITE_EVENT);
//====================================================
// [NSV3 Porting] Keyboard Implementation, post "CLOSE" if system dialog/pop up screen are active
//====================================================
#ifdef _LINUX
				if(lParam == KEYMETHOD_BCR_FK && (CheckSystemDialog( CHK_SYSDLG_DISP )||CheckSystemDialog( CHK_POPUP_DISP )))
				{
							PostMessage(hWnd,WM_CLOSE,0,0L);
				}
#endif /* _LINUX */

				// [Ver5.0ﾌｫｰｶｽ改善]バーコード入力で入力が確定された場合、連続入力設定時処理を行う。
				if( iRet==1 && lParam==0 && 					// 入力確定&ﾊﾞｰｺｰﾄﾞ入力時
				    pprwGlobal->gettable() == NULL &&			// 表はPNLStringEnter関数内で実施
//=======================================================================
// [NSV3 Porting] continuous input status as set in barcode input order
//=======================================================================
#ifndef _LINUX
					PNLGetBarcodeInputMode(pprwGlobal)==1 ) {	// 連続入力指定
#else
					PNLGetBarcodeInputOrder()==0){
#endif

					/// 連続入力のため、入力位置を次順序位置にする
					PPANEL_DATA ppdOrg = pprwGlobal->getcursor();
					if( ppdOrg == NULL ) {
						return -1;								// 入力ｷｬﾝｾﾙで抜ける
					}
					pprwGlobal->setoninput(1);					// 入力ﾓｰﾄﾞ
					pprwGlobal->setcursor(ppdOrg);				// ｶｰｿﾙﾓｰﾄﾞｾｯﾄ
					if(PNLSearchInputPos(pprwGlobal,5)){		// 入力位置検索(順序順)
						/* 次が見つからず */
						pprwGlobal->setsendmacro(1);			// SEND** macro実行あり
						// todo 2. NS15で入力中状態になるとファンクションキーが動作しなくなるため、ここでOFF
						pprwGlobal->setoninput( 0 );

						return -1;								// 入力ｷｬﾝｾﾙで抜ける
					}
				}
				break;
			default :
				break;
		}
	}
	else
	{
		/// todo 1. [NSV810] ﾌｧﾝｸｼｮﾝｷｰｺｰﾄﾞならﾌｧﾝｸｼｮﾝｷｰ処理実施して抜ける
		/// ﾌｧﾝｸｼｮﾝｷｰは、入力モード中処理しない
		if ( ( uParam == INP_KEY_R1 ) || ( uParam == INP_KEY_R2 ) ||
			 ( uParam == INP_KEY_R3 ) ) {
			return PNLFunctionKeyEvent( uParam, INP_KEY_DOWN, pprwGlobal) ;
		}
		
		//	非入力中(部品ホットキー入力モード)
		switch(uParam)
		{
			case VK_RETURN:					//	Enter
				//	もしカーソルモードなら入力中へ移行
				if ( pprgGlobal->getcursormode() == 1 )
				{
					//	もっとも左上の部品を選択する
				}
				break;
			case VK_F1:		
			case VK_F2:		
			case VK_F3:		
			case VK_F4:		
			case VK_F5:		
			case VK_F6:		
			case VK_F7:		
			case VK_F8:		
			case VK_F9:		
			case VK_F10:	
			case VK_F11:	
			case VK_F12:	
			case VK_INSERT:	
			case VK_DELETE:	
			case VK_HOME:	
			case VK_END:	
			case VK_NEXT:	
			case VK_PRIOR:	
				ulHotKey = PANEL_VK + uParam + 
									wShift * PANEL_SHIFT + 
									wCtrl  * PANEL_CTRL;
				
#ifndef	_LINUX
				//	ホットキー実行
				PNLHotkey(pprwGlobal, ulHotKey);
#endif//!_OS9000
				break;
			default :	
				if ( wCtrl == 1 )
				{
					//	Ctrl+英数のときはWM_CHARが発行されてもキーコードが違う
					if ( uParam >= 0x30 && uParam < 0x70 )
					{
						if ( uParam >= 0x60 && uParam <= 0x69 )
							uParam = uParam - 0x60 + '0';
						ulHotKey = uParam + 
										wShift * PANEL_SHIFT + 
										wCtrl  * PANEL_CTRL;
						
#ifndef	_LINUX
						//	ホットキー実行
						PNLHotkey(pprwGlobal, ulHotKey);
#endif//!_OS9000
					}
				}
		}
	}
	
	//	カーソルキーによる移動
	switch(uParam)
	{
//case VK_LEFT:
//case VK_RIGHT:
		case VK_UP:
		case VK_DOWN:
			 PNLCursorKeyDown((ULONG)uParam, pprwGlobal, CURSOR_EVENT);
	}
	return iRet;
}


// MODULE   : PNLChar
// ABSTRACT : WM_CHARメッセージ処理
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
void WINAPI PNLChar(HWND hWnd, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	ULONG ulHotKey = 0;
	WORD wShift;
	WORD wCtrl;
	
	if ( pprwGlobal == NULL )
		return;									//	画面未ロード
	
	pprgGlobal = pprwGlobal->getrunglobal();
	short nWcnt;
	short bFound=FALSE;
	for(nWcnt = pprgGlobal->getmaxopen() - 1; nWcnt >= 0; nWcnt--){		/* popupの入力を優先 */
		if(pprgGlobal->getchildrunwindow(nWcnt)){
			if(pprgGlobal->getchildrunwindow(nWcnt)->getoninput()==1 && pprgGlobal->getchildrunwindow(nWcnt)->getcursor() && 
			   pprgGlobal->getchildrunwindow(nWcnt)->getcursor()->nInput){		// 00.11.1 K.Konomi 入力中であるかの判断条件変更
				pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
				pprgGlobal->setrunwindow(pprwGlobal);
				bFound = TRUE;
				break;
			}
		}
	}
	if(!bFound) pprwGlobal->setoninput(0);		// 00.11.1 K.Konomi 入力中の部品無し
	
	//	イベント無監視時間に現在時間セット
#ifdef	_LINUX
	(void)_os_getime( &pprgGlobal->getlastevent()->time, &pprgGlobal->getlastevent()->tick );
#else //_OS9000
	SYSTEMTIME stNow;
	GetSystemTime(&stNow);
	SystemTimeToFileTime(&stNow, &pprgGlobal->ftLastEvent);
#endif//_OS9000
	
	TRACE0(("PNLChar GetKeyState Call\n"));
	if ( ( GetKeyState(VK_LSHIFT) & 0x8000 ) != 0 || 
					( GetKeyState(VK_RSHIFT) & 0x8000 ) != 0  )
		wShift = 1;
	else
		wShift = 0;
	if ( ( GetKeyState(VK_CONTROL) & 0x8000 ) != 0 )
		wCtrl = 1;
	else
		wCtrl = 0;
	
	TRACE0(("PNLChar uParam=%d,wCtrl=%d,StringInput=%d,nNum16=%d flag=%d\n",
			uParam, wCtrl, pprwGlobal->getstringinput(),
			pprwGlobal->getnum16(), pprwGlobal->getoninput()));

	// [NSV820] CB56 : パスワード入力中はパスワードダイアログに対してのみキーを通知
	if ( bFound && IPSSKeyIgnorePWD_POP(nWcnt) ){
		MessageBeep(MB_ICONASTERISK);
		return;
	}

	if ( pprwGlobal->getoninput() )
	{
		//	入力中

		// [NSV830] 入力方法制限(BCR/機能部品)
		short	nLimitOtherInput = pprwGlobal->getnLimitOtherInput();
		if ( nLimitOtherInput == LMT_OTHER_INP_ONLY_BCR ){
			// 機能部品で入力＝禁止、BCR入力＝許可
			if ( lParam != KEYMETHOD_BCR_FK ){
				// BCRからの入力ではない
				MessageBeep(MB_ICONASTERISK);
				return;
			}
		}else if (nLimitOtherInput == LMT_OTHER_INP_ONLY_TSW ){
			// 機能部品で入力＝許可、BCR入力＝禁止
			if ( lParam != KEYMETHOD_USRTSW ){
				// 機能部品からの入力ではない
				MessageBeep(MB_ICONASTERISK);
				return ;
			}
		}

		switch(uParam)
		{
			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
				if ( pprwGlobal->getstringinput() == 0 &&		//	数値入力
					pprwGlobal->getnum16() == 2 ){				//	8進数
					if(uParam >= '8'){
						MessageBeep(MB_ICONASTERISK);
						break;
					}
				}
				if ( pprwGlobal->getstringinput() == 0 &&	//	数値入力
					pprwGlobal->getnum16() == 3 ){			//	2進数
					if(uParam >= '2'){
						MessageBeep(MB_ICONASTERISK);
						break;
					}
				}
				PNLInputString(pprwGlobal, uParam);
				break;
			case 'a':
			case 'A':
			case 'b':
			case 'B':
			case 'c':
			case 'C':
			case 'd':
			case 'D':
			case 'e':
			case 'E':
			case 'f':
			case 'F':
				if ( pprwGlobal->getstringinput() == 1 ||	//	文字入力
					pprwGlobal->getnum16() == 1 )			//	16進数
					PNLInputString(pprwGlobal, uParam);
				else
					MessageBeep(MB_ICONASTERISK);
				break;
			case '.':
				if ( pprwGlobal->getstringinput() == 1 )	//	文字入力
				{
					PNLInputString(pprwGlobal, uParam);
					break;
				}
				if ( pprwGlobal->getdecsize() > 0 )				//	小数桁指定あり
				{
					if ( PNLCheckPriod(pprwGlobal) == 0 )
					{
						//	小数点がなければOK
						PNLInputString(pprwGlobal, uParam);
						break;
					}
					//	小数点があれば、警告音
				}
				MessageBeep(MB_ICONASTERISK);
				break;
			case '+':
			case '-':
				//	文字入力
				if ( pprwGlobal->getstringinput() == 1 )
				{
					PNLInputString(pprwGlobal, uParam);
					break;
				}
				
				//	10進数符号ありか浮動小数
				// DB5646不具合対応：FloatはもともとnNum16=DEC＋nSigned=1となっている
				if ( ( pprwGlobal->getnum16() == 0 && pprwGlobal->getsigned() == 1 ) )
				{
					PNLSetSign(pprwGlobal, uParam);
					break;
				}
				
				MessageBeep(MB_ICONASTERISK);
				break;
			case VK_RETURN:					//	Enter
				break;
			default:
				if ( uParam < ' ' )			//	特殊キー
					break;
				if ( pprwGlobal->getstringinput() == 1 )	//	文字入力
					PNLInputString(pprwGlobal, uParam);
				else
					MessageBeep(MB_ICONASTERISK);
				break;
		}
	}
	else
	{
#ifndef	_LINUX
		//	ここで処理するのは英数字
		if (uParam >=256 || isalnum((int)uParam) == 0 )		// 2000.2.7 全角入力ははねる
			return;
		
		uParam = (WPARAM)toupper((int)uParam);
		
		//	非入力中(部品ホットキー入力モード)
		//	ホットキー実行
		ulHotKey = uParam +	(wShift * PANEL_SHIFT) + (wCtrl  * PANEL_CTRL);
		PNLHotkey(pprwGlobal, ulHotKey);
#endif//!_OS9000
	}
}


// MODULE   : PNLDialogKey
// ABSTRACT : WM_USER+100メッセージ処理
// FUNCTION : 仮想キーボードダイアログによる入力処理
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
int WINAPI PNLDialogKey(HWND hWnd, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_WINDOW pprwGlobal)
{
	int iRet;

	// [NSV830] BCR入力改善
	if ( lParam == 1 ){								//	VK_xxx
		iRet = PNLKeyDown(hWnd, uParam, KEYMETHOD_USRTSW, pprwGlobal);
	} else {										//	通常キー
		PNLChar(hWnd, uParam, KEYMETHOD_USRTSW, pprwGlobal);
		iRet = 0;
	}
	return iRet;
}



// MODULE   : PNLSetInputMode
// ABSTRACT : 文字・数値入力モードへ切り替え
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
void WINAPI PNLSetInputMode(PPANEL_RUN_WINDOW pprwGlobal)
{
	ASSERT(pprwGlobal != NULL);

	pprwGlobal->setoninput(1);		//	入力中
	pprwGlobal->setnoinput(1);		//	入力モード後未入力
									//	入力文字列クリア
	pprwGlobal->setcursorpos(_tcslen(pprwGlobal->getinput()));	//	入力文字列カーソル位置
	pprwGlobal->setinputlen(_tcslen(pprwGlobal->getinput()));	//	現在の文字列入力長
	/* NSV6:ﾃﾝﾎﾟﾗﾘ入力用のｶｰｿﾙ位置保存 */
#ifdef _LINUX
	pprwGlobal->getrunglobal()->set_wCursor( pprwGlobal->getcursorpos() );
#else
	pprwGlobal->pprgGlobal->wCursor = pprwGlobal->wCursorPos;
#endif
}



// MODULE   : PNLInputString
// ABSTRACT : 文字・数値の入力
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
// Y.Tsuji 95対応 >>
/**
 * 入力中文字列を更新する関数 \n
 * 渡された文字コードを入力中文字列に追加する
 * NSV5:カーソルが文字列の途中の場合に挿入する仕組みをサポートする
 * @param HWND hWnd \n
 *         I: ウィンドウハンドル \n
 * @param _TCHAR tckey \n
 *         I: 追加／挿入する文字コード\n
 *
 * @return なし\n
 *
 * @see PNLChar(),PNLDispInputString()
 *
 */
#ifdef _UNICODE
void WINAPI PNLInputString(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR tcKey)
#else
void WINAPI PNLInputString(PPANEL_RUN_WINDOW pprwGlobal, WORD tcKey)
#endif
// << Y.Tsuji 95対応
{
	int nDec,nInt,fPeriod,nMax,i;
	_TCHAR cc;

#ifdef UNICODE
	WCHAR	szWork[1024];
#else
	char	cWork[1024];
#endif

	ASSERT(pprwGlobal != NULL);
	// 2008.12.04 [NSV9.0]文字列入力改善
	if (pprwGlobal->getinputlen() >= pprwGlobal->getmaxinput()){
		if (pprwGlobal->getrunglobal()->getStrIOInput() == 0) {
			MessageBeep(MB_ICONASTERISK);
			return;
		}
	}else { // 数値入力
		if ( pprwGlobal->getstringinput() == 0 &&		//	数値入力
			(pprwGlobal->getnum16() == 0 && pprwGlobal->getsigned() == 1 )){	//	10進数(符号付き)
			if(pprwGlobal->getinput(0) !='+' && pprwGlobal->getinput(0) !='-'){
				if ( pprwGlobal->getinputlen() >= pprwGlobal->getmaxinput()-1 ){
					MessageBeep(MB_ICONASTERISK);		// 符号が付いていないときは１桁少ない入力まで
					return;
				}
			}
		}
		if ( pprwGlobal->getstringinput() == 0 &&	//	数値入力
			pprwGlobal->getdecsize() > 0 &&			//  小数点桁指定あり
			(tcKey>='0' && tcKey<='9')){			//  数字入力
			nDec=0;
			nInt=0;
			fPeriod = 0;
			for(i=0;i<pprwGlobal->getinputlen();i++){	// DB6133:ﾁｪｯｸ範囲は入力文字列長で行う
				cc = pprwGlobal->getinput(i);
				if(cc>='0' && cc<='9'){
					if(fPeriod) nDec++;
					else nInt++;
				} else if(cc=='.'){
					fPeriod = 1;
				}
			}
			// 小数部オーバーチェック (DB6133:カーソル位置が小数点部分の入力の場合のみチェックする)
			if( (pprwGlobal->getcursorpos() > pprwGlobal->getinputlen()-nDec-1) && nDec >= pprwGlobal->getdecsize() ){
				MessageBeep(MB_ICONASTERISK);
				return;
			}
			// 整数部オーバーチェック（DB6133:カーソル位置が小数点より前の入力の場合のみチェックする）
			if( (pprwGlobal->getcursorpos() <= pprwGlobal->getinputlen()-nDec-1) || (fPeriod == 0) ){
				nMax = pprwGlobal->getmaxinput()-pprwGlobal->getdecsize()-1;	// 小数点以下分減らす
				if(pprwGlobal->getfloat() == 1 && pprwGlobal->getsigned() == 1) nMax--;	// 符号分減らす
				if(nInt >= nMax){
					MessageBeep(MB_ICONASTERISK);
					return;
				}
			}
		}
	}
#ifdef _UNICODE
	// 2008.12.04 [NSV9.0]文字列入力改善
	if (pprwGlobal->getstringinput() == 1) {/*文字入力*/
		WCHAR	wBuf[STRING_MAX_CHAR + 2] = {0};
		char	szBuf[(STRING_MAX_CHAR + 2) + 1] = {0};	// UTF8の場合、1文字が3byteの場合があるので、単位を3とする。WCHARの後ろで定義しているので、アラインメントはWCHARと同じになるはず。
		if (pprwGlobal->getrunglobal()->getStrIOInput() == 1) {
			if (pprwGlobal->getcursorpos() >= pprwGlobal->getmaxinput()) {	
			/*最大文字数で、最後にカーソルがある時は処理しない*/
				return;
			}
			WORD	wStrLen = 0;
			switch(pprwGlobal->getinpunicodeid())
			{
				default:
				case PARTS_CHARCODE_UTF16:		// 入力先の文字列表示部品設定がUTF16
				case PARTS_CHARCODE_UTF8:		// 入力先の文字列表示部品設定がUTF8
					// UTF8の場合、文字数で入力内容をチェックするので、処理的にはUTF16と同じ扱いとする。内部データは常時UTF16で持っているので、UTF8に変換して文字数チェックする必要は無い。
					/*文字数ﾁｪｯｸ*/
					if (pprwGlobal->getinputlen() >= pprwGlobal->getmaxinput()) {
						/*現在の文字列取得*/
						pprwGlobal->getinput(wBuf);
						/*文字列の末尾削除*/
						wBuf[pprwGlobal->getinputlen() - 1] = '\0';
						/*減らした文字列を設定*/
						pprwGlobal->setinput(wBuf);
						/*現在の文字列長ﾃﾞｸﾘﾒﾝﾄ*/
						pprwGlobal->addinputlen(-1);
					}
					break;
				case PARTS_CHARCODE_MULTIBYTE:	// 入力先の文字列表示部品設定がマルチバイト
				{
					/*現在の文字列取得*/
					pprwGlobal->getinput(wBuf);
					/*入力後の文字列長取得のため、入力文字を追加*/
					wBuf[pprwGlobal->getinputlen()]=tcKey;
					wBuf[pprwGlobal->getinputlen()+1]=NULL;
					/*WideChar→MultiByte変換*/
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wBuf, -1, szBuf, STRING_MAX_CHAR+1,  NULL, NULL);
					/*入力後文字列長ﾁｪｯｸ*/
					wStrLen = (WORD)strlen(szBuf);
					if (wStrLen > pprwGlobal->getmaxinput()){
						/*末尾に追加する場合は処理しない*/
						if (pprwGlobal->getcursorpos() >= pprwGlobal->getinputlen()) {
							return;
						}
						/*現在の文字列取得*/
						wBuf[pprwGlobal->getinputlen()] = '\0';
						/*ﾊﾞｯﾌｧ初期化*/
						memset(szBuf, '\0', sizeof(szBuf));
						/*WideChar→MultiByte変換*/
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wBuf, -1, szBuf, STRING_MAX_CHAR+1,  NULL, NULL);
						/*文字列長ｵｰﾊﾞｰの場合、ｵｰﾊﾞｰ分の文字数取得*/
						WORD		wSLen = pprwGlobal->getinputlen(),			/*文字数*/
							wBLen = strlen(szBuf);						/*バイト数*/
						WORD		wSCnt = 0;									/*文字数ｶｳﾝﾀ*/
						for (WORD i = 0; i < (WORD)(wStrLen - pprwGlobal->getmaxinput()); i++) {
							/*後ろから検索し、ﾏﾙﾁﾊﾞｲﾄとWCHARが同じなら半角、違うなら全角と判断してｶｳﾝﾀを増やす*/
							if (wBuf[(wSLen - 1) - wSCnt] != (WCHAR)(szBuf[(wBLen - 1) - i])) {
								i++;
							}
							/*文字ｶｳﾝﾀｲﾝｸﾘﾒﾝﾄ*/
							wSCnt++;
						}
						/*文字列の末尾削除*/
						memset(&wBuf[pprwGlobal->getinputlen() - wSCnt], '\0', sizeof(WCHAR) * wSCnt);
						/*減らした文字列を設定*/
						pprwGlobal->setinput(wBuf);
						/*現在の文字列長ﾃﾞｸﾘﾒﾝﾄ*/
						pprwGlobal->addinputlen(wSCnt * -1);
						/*ｶｰｿﾙ位置補正*/
						if (pprwGlobal->getcursorpos() > pprwGlobal->getinputlen()) {
							pprwGlobal->setcursorpos(pprwGlobal->getinputlen());
						}
					}
					break;
				}
			}
		}else {
			switch(pprwGlobal->getinpunicodeid())
			{
				default:
				case PARTS_CHARCODE_UTF16:		// 入力先の文字列表示部品設定がUTF16
				case PARTS_CHARCODE_UTF8:		// 入力先の文字列表示部品設定がUTF8
					// UTF8の場合、文字数だけで入力内容をチェックするので、UTF16と同じ扱いとなる。
					// ちなみに、ここにくるまでに文字数チェックは既に行われており、文字数がオーバーする場合は、ここまでくることは無いはず。
					break;
				case PARTS_CHARCODE_MULTIBYTE:	// 入力先の文字列表示部品設定がマルチバイト
					memcpy(wBuf,pprwGlobal->getinput(),pprwGlobal->getinputlen()*sizeof(WCHAR));
					/* NSV5:長さのﾁｪｯｸだけなので入力文字列の長さでﾁｪｯｸする */
					wBuf[pprwGlobal->getinputlen()]=tcKey;
					wBuf[pprwGlobal->getinputlen()+1]=0;
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wBuf,-1, szBuf, STRING_MAX_CHAR+1,  NULL, NULL);
					if(strlen(szBuf) > pprwGlobal->getmaxinput()){		// これ以上はNG
						MessageBeep(MB_ICONASTERISK);
						return;
					}
					break;
			}
		}
	}
	/* NSV5:追加する位置を空ける */
	pprwGlobal->getinput( szWork );
	pprwGlobal->setszInput( pprwGlobal->getcursorpos()+1, &szWork[pprwGlobal->getcursorpos()] );
	pprwGlobal->setinput(pprwGlobal->getcursorpos(), tcKey);
	pprwGlobal->incrementinputlen();		//	現在の文字列入力長
	pprwGlobal->setinput(pprwGlobal->getinputlen(), '\0');
	pprwGlobal->incrementcursorpos();
#else
	// ２バイト目がゼロではなかったら
	if(((unsigned short)tcKey >> 8) != 0) {
		if (pprwGlobal->nInpUnicode == 0){  // マルチバイトのとき
			if (( pprwGlobal->wInputLen + 1) >= pprwGlobal->wMaxInput )
			{
				MessageBeep(MB_ICONASTERISK);
				return;
			}
		}else{
			memcpy(szBuf,pprwGlobal->szInput,pprwGlobal->wInputLen*sizeof(CHAR));
			szBuf[pprwGlobal->wCursorPos]=(unsigned short)tcKey & 0xFF;
			szBuf[pprwGlobal->wCursorPos+1]=((unsigned short)tcKey >> 8) & 0xFF;
			szBuf[pprwGlobal->wCursorPos+2]=0;
			MultiByteToWideChar(CP_ACP, WC_COMPOSITECHECK, szBuf,-1, wBuf, STRING_MAX_CHAR+1);
			if(wcslen(wBuf) > pprwGlobal->wMaxInput){		// これ以上はNG
				MessageBeep(MB_ICONASTERISK);
				return;
			}
		}
		/* NSV5:追加する位置を空ける */
		strcpy( cWork, pprwGlobal->szInput );
		strcpy( &pprwGlobal->szInput[pprwGlobal->wCursorPos+2], &cWork[pprwGlobal->wCursorPos] );
		pprwGlobal->szInput[pprwGlobal->wCursorPos] = (unsigned short)tcKey & 0xFF;
		pprwGlobal->szInput[pprwGlobal->wCursorPos + 1] = ((unsigned short)tcKey >> 8) & 0xFF;
		pprwGlobal->wInputLen += 2;		//	現在の文字列入力長
		pprwGlobal->szInput[pprwGlobal->wInputLen] = '\0';
		pprwGlobal->wCursorPos += 2;
	} else {
		if (pprwGlobal->nInpUnicode == 0){  // マルチバイトで入力の時
			if (( pprwGlobal->wInputLen + 1) > pprwGlobal->wMaxInput ){
				if( pprwGlobal->wInputLen > 1 ){
					// 2Byteｺｰﾄﾞの1Byte目が入力済みならば1文字分詰める
					WORD wMBC;
					wMBC = MAKEWORD(((unsigned short)tcKey & 0xff), (pprwGlobal->szInput[pprwGlobal->wCursorPos-1] & 0xff));
					if(_ismbclegal(wMBC) != 0){
						strcpy( cWork, &pprwGlobal->szInput[pprwGlobal->wCursorPos] );
						pprwGlobal->wInputLen--;		//	現在の文字列入力長
						pprwGlobal->wCursorPos--;
						strcpy( &pprwGlobal->szInput[pprwGlobal->wCursorPos], cWork );
					}
				}
				MessageBeep(MB_ICONASTERISK);
				return;
			}
		}
		/* NSV5:追加する位置を空ける */
		strcpy( cWork, pprwGlobal->szInput );
		strcpy( &pprwGlobal->szInput[pprwGlobal->wCursorPos+1], &cWork[pprwGlobal->wCursorPos] );
		pprwGlobal->szInput[pprwGlobal->wCursorPos] = (unsigned short)tcKey & 0xFF;
		pprwGlobal->wInputLen++;		//	現在の文字列入力長
		pprwGlobal->szInput[pprwGlobal->wInputLen] = '\0';
		pprwGlobal->wCursorPos++;
	}
#endif
	if(pprwGlobal->getrunglobal()->getduringnewinput()) return;		// 拡張数字入力中の時は不要
	
	//	文字が変わったので表示
	PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						pprwGlobal->getcellx(), pprwGlobal->getcelly(),1);
}



// MODULE   : PNLCheckPriod
// ABSTRACT : 文字列中の小数点チェック
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-11-17    普家浩文
// UPDATE   : none
int WINAPI PNLCheckPriod(PPANEL_RUN_WINDOW pprwGlobal)
{
	int i;

	ASSERT(pprwGlobal != NULL);

	for ( i = 0 ; i < pprwGlobal->getinputlen() ; i++ )
	{
		if ( pprwGlobal->getinput(i) == '\0' )
			return(0);
		if ( pprwGlobal->getinput(i) == '.' )
			return(1);
	}
	return(0);
}


// MODULE   : PNLSetSign
// ABSTRACT : 数値入力符号セット
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-11-17    普家浩文
// UPDATE   : none
void WINAPI PNLSetSign(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR tcKey)
{
	WORD wTemp;

	ASSERT(pprwGlobal != NULL);

	if ( pprwGlobal->getinput(0) != '+' && pprwGlobal->getinput(0) != '-' )
	{
		wTemp = pprwGlobal->getinputlen() + 1;
		wTemp = wTemp * sizeof(_TCHAR);
		pprwGlobal->moveinput(1, 0, wTemp);
		pprwGlobal->incrementcursorpos();	//	現在の入力位置
		pprwGlobal->incrementinputlen();	//	現在の文字列入力長
	}
	pprwGlobal->setinput(0, tcKey);
	
	if(pprwGlobal->getrunglobal()->getduringnewinput()) return;		// 拡張数字入力中の時は不要

	//	再表示
	PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						pprwGlobal->getcellx(), pprwGlobal->getcelly(),1);
}
