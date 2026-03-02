/** 
	@file	FrameWndProc.cpp
	@brief	メインウインドウプロシージャ処理
	@note	2008.04.02 main.cppから分割
*/

////////////////////////////////////////////////////////////
// インクルードファイル
////////////////////////////////////////////////////////////
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.18	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "runv3commoninclude.h"
#include "t_buzzer.h"			/* ブザーAPI追加       2001.05.14 T.Shimizu */
#include "AptComDef.h"
#include "page_list_utilities.h"
#include "apt2api.h"			/* APT小型版対応時追加 2001.03.07 T.Shimizu */

#if DEBUGMASK & DEBUG0
#include <memory.h>
#ifndef NB_V1 //デバック用
#include <types.h>
#endif
#endif /* DEBUGMASK & DEBUG0 */
#include "img_cache.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef _CURSOR_ON
void CreateCursor(HWND hWnd);
void ShowCursor(HWND hWnd, BOOLEAN fact);
#endif//_CURSOR_ON

////////////////////////////////////////////////////////////
// グローバル変数定義
////////////////////////////////////////////////////////////
HWND hFrameWnd = NULL;		// 00.9.26 K.Konomi Frame windowのhandleを記憶するため
extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
extern COMMON_DATA *wincmn;			// OS-9専用共通データモジュール

#ifndef _LINUX
BOOL bPaletteChanged = FALSE;
#endif

//NSv3 :[NSV3 Porting]
//Added for Two touch point detection
#ifdef _LINUX
extern bool SysMenuStartTwoPntTouch(::WIN_MSG maui_msg, PPANEL_RUN_GLOBAL pprgGlobal);
#endif

//NSv3: [NSV3 Porting]
//Added for Transparent image handling
#ifdef _LINUX
extern int img_trans_init();
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* メインフレームウィンドウのメッセージ処理を行う関数である。 <BR>
* @param const WIN_MSG *message <BR>
*         I: メッセージ
* @param void *user_data <BR>
*         I:CallBack関数に渡されたユーザデータのポインタ(現在未使用)
* @return	TRUE  メッセージを処理した <BR>
*			FALSE メッセージを処理しなかった <BR>
* @see		WinMain() <BR>
* @note 	本来、Windowsの考え方では、メインフレームに <BR>
*			クライアントウィンドウを作成し、その下に子ウィンドウを作成する <BR>
*			しかし、CEではクライアントウィンドウが作成できないようなので <BR>
*			子ウィンドウはメインウィンドウの子供として作成している <BR>
*			将来的にクライアントウィンドウの子供になっても困らないように <BR>
*			子ウィンドウの処理関するものは、子ウィンドウ用構造体を設け <BR>
*			それを引き数に呼び出しをおこなっている。 <BR>
*			そのために、共通外部変数構造体に、子ウィンドウ構造体へのポインタ <BR>
*			がある。 <BR>
* @see GetMessageW()
* @note 2003.10.23 NSV6:ラン終了処理組込みを行う
* @note 2005.09.08 NSV6243A:2点押しで切り換えるシステム画面を特殊画面に変更
* @todo 1. バーコードで自動確定しない件暫定対策
*        （本来フォーカスの問題でここに来ることが間違い）
* @todo 2. [NSV800] 性能改善 BMPキャッシュの初期化・終了処理
* @todo 3. [NSV810] NS15 ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
* @todo 4. 2008.03.25	[NSV700M]ﾗﾀﾞｰﾓﾆﾀｰ強化 画面切換・ﾗﾀﾞｰﾓﾆﾀ(ﾌﾟﾛｺﾝ)同時切り換え時のﾌﾘｰｽﾞ対応
* @todo 5. 2009.05.25	[NSV820]画面ｷｬﾌﾟﾁｬ実行時のﾌﾘｰｽﾞ対応
* @todo 6. 2011.03.07	[NSV850]NEXトラブルシュータからの再起動時対応
* @todo 7. 2011.07.01	[NSV850]NEXトラブルシュータからEtherNet/IPタグ照合結果画面に移動するとコマンドボタンが動作しなくなる不具合対応
* @todo 8. 2011.11.29	[APT11-019]NEXTS起動中にNEX電源OFFして、RUNに戻ると画面データがありませんとエラーが出る件を修正
*/
void FrameWndProc(const WIN_MSG *message,
				  void *user_data)
{

	PPANEL_RUN_GLOBAL pprgGlobal = pprgGlobalData;		//	アプリケーション共通外部変数
	HWND 	hWnd = hFrameWnd;		// 00.9.26 K.Konomi Frame windowのhandleを記憶する
	WPARAM	uParam = 0;
	LPARAM	lParam = 0;
	static BOOL fCreateFlag = TRUE;

	RECT rc = {0};
	int iHeight = 0,i = 0;
	SYSTEMTIME stNow = {0};
	HINSTANCE hInst = 0;
	_TCHAR pszDll[MAX_PATH] = {0};
#ifdef _INACTIVE_
	HWND hActiveWnd = NULL;
	HWND hParentWnd = NULL;
#endif
	BOOL nOnEvent = FALSE;	// 00.11.22 K.Konomi 追加
	short nOnCursor = 0;	// Sony No12 2001.09.29 T.Shimizu */
	
	// todo 1. 
	IMG_CACHE_BOOL	ret=0;
	const u_int32	color	= 0x8000;			/**< [in] このメモリカラーからメモリを確保します */
	
	TRACE16(("FrameWndProc:wtype=%x\n",message->any_win.wtype));

	//	ウィンドウハンドルのセット
	pprgGlobal->setmessagewindow(hWnd);

	ASSERT(message != NULL);
	
	// MAUIからのメッセージ処理
	switch (message->any_win.wtype) {
	case WIN_MSG_CREATE:
		break;
	case WIN_MSG_EXPOSE:
		break;
	case WIN_MSG_BUTTON_DOWN:
		if ( pprgGlobal->getrunwindow() == NULL ) break;
		//NSv3 :[NSV3 Porting]
		//Removed since sysmenu startup is handled in GetMessageW function
		#ifdef _LINUX
				PNLStartSysMenu( message ,pprgGlobal);
		#else
				//[NSV3 Porting] remove if not used
				SysMenuStartTwoPntTouch((::WIN_MSG)*message, pprgGlobal);
		#endif
		break;
	case WIN_MSG_BUTTON_UP:
		if ( pprgGlobal->getrunwindow() == NULL ) break;
	//NSv3 :[NSV3 Porting]
	//Removed since sysmenu startup is handled in GetMessageW function
	#ifdef _LINUX
			PNLStartSysMenu( message ,pprgGlobal);
	#else
			//[NSV3 Porting] remove if not used
			SysMenuStartTwoPntTouch((::WIN_MSG)*message, pprgGlobal);
	#endif
		break;

	case WIN_MSG_KEY_DOWN:
		uParam = message->winkey.keysym;
		if(uParam & 0xff00) {			/* バーコードのコード調べる必要あり */
	//================================================================
	//NSv3 :[NSV3 Porting]
	//================================================================
	//Removed since sysmenu startup is handled in GetMessageW function
	#ifdef _LINUX
				/// @todo 5. 2008.07.25 NSV810:NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
				if( PNLStartSysMenu( message ,pprgGlobal) ) {
					/// システムメニュー画面切換え実行
					return;
				}
	#else
				//[NSV3 Porting] remove if not used
				if(SysMenuStartTwoPntTouch((::WIN_MSG)*message, pprgGlobal))
					return;
	#endif
			/// @todo 5. 2008.07.25 NSV810:NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
			/// ﾌｧﾝｸｼｮﾝｷｰでの書き込みがあった場合は、書き込みから処理させる
			int iRet = PNLKeyDown(hWnd, uParam, KEYMETHOD_BCR_FK, pprgGlobal->getrunwindow());
			short sType=(iRet == LOCAL_WRITE_GO) ? 1:0;								// Local Device書込み実施かどうか
			PNLMessTimerProc(pprgGlobal->getframewindow(), pprgGlobal->getrunwindow(),sType);	// [NSV620]書込み済みなので描画から
		} else {
			/* todo 1 */
			if(uParam < 0x20){		// 00.9.28 K.Konomi Barcode readerからのEnter入力
				if(PNLKeyDown(hWnd, uParam, KEYMETHOD_BCR_FK, pprgGlobal->getrunwindow()) > 0)		// Ver3
					PNLMessTimerProc(pprgGlobal->getframewindow(), pprgGlobal->getrunwindow(),0);	// [NSV620]書込み済みなので描画から
			} else {
				PNLChar(hWnd, uParam, KEYMETHOD_BCR_FK, pprgGlobal->getrunwindow());
			}
			/* todo 1 */
		}
		return;
	case WIN_MSG_KEY_UP:
		/// @todo 5. 2008.07.25 NSV810:NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
		if(uParam & 0xff00) {
			if(PNLKeyUp(hWnd, uParam, KEYMETHOD_BCR_FK, pprgGlobal->getrunwindow()) > 0)	{
				/// ﾌｧﾝｸｼｮﾝｷｰ処理実行された場合、書き込み処理実施
				PNLMessTimerProc(pprgGlobal->getframewindow(), pprgGlobal->getrunwindow(),0);		// [NSV620]書込み済みなので描画から
			}
		}
		return;

	case WIN_MSG_DESTROY:
		break;
	default:
		break;
	}


	/************************************************************************************/
	/*  ユーザーメッセージ処理															*/
	/************************************************************************************/
	if((message->any.type&0xff000000)) {
		// 00/08/13 mod by naka (S) : パラメータ全てキューイングするように変更
		if(!WinEmuReadParam( hWnd, message->any.type, &uParam, &lParam))
			return;
		// 00/08/13 mod by naka (E)
		TRACE0(("FrameWndProc "
			"2 type=0x%x(0x%x):USER_PAGE=0x%x/USER_KEY=0x%x\n",
			message->any.type, message->any.type & 0xff000000,
			WM_USER_PAGE, WM_USER_KEY));
		TRACE0(("msg=0x%X,uParam=0x%X, lParam=0x%X \n",
			(message->any.type & 0xff000000), uParam, lParam));
	} else {
		return;
	}
	ULONG	ultype=message->any.type&0xff000000;
	
	/// ユーザーメッセージ処理
	switch (ultype)
	{
	case WM_CREATE:
		/* APT20-301 起動時にメッセージボックス表示済みをセットする 2002.02.07 T.Shimizu */
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
		get_free_mem_all( "Main WM_CREATE(S)" );
#endif
		/// @todo 6. 2009/05/25 MAUIのアドレス初期化orchid_get_memory_baseを強制的に動作させる
		///                   ために円弧描画を行う
		{
		AGSWINDOW_SYS	*agsGS = begin_paint( hWnd, 0, NULL );
		_rect rDraw = {0,0,1,1};

		draw_oval( agsGS, &rDraw, 0, 0, 0, NOFILL, agsREP );
		end_paint( agsGS );
		}
		wincmn->setnInitMsgbox(1);
		
		wincmn->setnNowPage(-1);			// 呼び先ページ番号（システム設定用）
		wincmn->setnBackPage(-1);			// 呼び元ページ番号（システム設定用）
		
		//	現在のスタイルセット
		pprgGlobal->setwindowstyle(0);		//	現在のウィンドウスタイル
		pprgGlobal->setcursormode(0);		//	1:カーソルモード
		pprgGlobal->settitle(1);			//	1:タイトル表示
		pprgGlobal->setmenu(1);			//	1:メニュー表示
		pprgGlobal->setfullscreen(0);		//	1:フルスクリーン
		
		pprgGlobal->setframewindow(hWnd);		//	フレームWindowハンドル
		
		//	イベント無監視時間に現在時間セット
#ifdef	_LINUX
		(void)_os_getime( &pprgGlobal->getlastevent()->time, &pprgGlobal->getlastevent()->tick );
#else //_OS9000
		GetSystemTime(&stNow);
		SystemTimeToFileTime(&stNow, pprgGlobal->ftLastEvent);
#endif//_OS9000
		
		//	共有メモリに接続(自PC)
		if ( PNLOpenVlinks(pprgGlobal, 1, 0, PLACE_OPEN) != NO_ERROR )
		{
			/* APT20-301 起動時にメッセージボックス表示済みをクリアする 2002.02.07 T.Shimizu */
			wincmn->setnInitMsgbox(0);
			return;
		}
		
		//	T.Sota '99.02.04 
		//	部品DLLの読み出し
		TRACE0(("PNLLoadPartsDll Start!!\n"));
		if ( PNLLoadPartsDll( pprgGlobal, 0 ) != NO_ERROR )
		{
			/* APT20-301 起動時にメッセージボックス表示済みをクリアする 2002.02.07 T.Shimizu */
			wincmn->setnInitMsgbox(0);
			return;
		}
		
#ifndef	_LINUX
		PNLLoadOemDll( pprgGlobal );
#endif /* !_OS9000 */
		
		//	起動引き数で指定があればプロジェクトのロード
		TRACE3(("PNLGetOpenProject Start hWnd=%p!!\n", hWnd));
		pprgGlobal->setchangewindowsize(1);		//	ウィンドウ作成時にサイズ変更
		//KIMURA 2000/08/10 IPP読み込み異常処理 start
		wincmn->setfErrorReadIPP(FALSE);
		
		/// ﾌｫﾝﾄ初期化のみを行うこととした 00/08/15 mod by naka
		/* RUN初期処理 */
		ForOmronRunInitProcs (pprgGlobal);

#ifdef _LINUX
		// todo 2. BMPキャッシュライブラリの初期化
#ifndef _LINUX
		ret = img_cache_init( hWnd->gfxdev, color );
#else
		ret = img_trans_init();
#endif
		if( !ret ){
			printf("img_cache_init ERROR\n");
		}
#endif
printf("\nPNLGetOpenProject start\n");
		PNLGetOpenProject(hWnd, pprgGlobal, pprgGlobal->getdefaultproject());
printf("\nPNLGetOpenProject end\n");		
		//エラーなら /fr0/run/project.ippを読む
		if( wincmn->getfErrorReadIPP() ){
			PNLGetOpenProject(hWnd, pprgGlobal, pprgGlobal->getdefaultproject());
		}
		
		/* システム設定用画面でのポップアップ画面の属性を指定しておく */
		/* Ver3 先頭と数を定義して使用するように変更 */
		for(i=SYS_MENU_POPUP_PAGE_TOP;i<(SYS_MENU_POPUP_PAGE_TOP+SYS_MENU_POP_CNT);i++)
		{
			pprgGlobal->getprojectdata()->ulPopupAttr[i/32] |= (1<<(i%32));
		}
		
		/// todo . 2007.08.01 [NSV700] ページ番号の存在情報を作成
		make_existing_page_list ( pprgGlobal->getprojectdata()->page_flags, PAGE_USER_MAX );
		
		//	Ver.1.00B	[VLINKSから起動した場合ウィンドウ形状変更が正しく行えない]
		//				これはVLINKSが最小化起動を行っているため
#ifndef _WIN32_WCE
		ShowWindow(hWnd, SW_RESTORE);
		if(pprgGlobal->getdefaultproject(0) && pprgGlobal->getprojectdata() && pprgGlobal->getprojectdata()->pnlSystem.wRunWindow==RUN_WINDOW_MAX)
			ShowWindow(hWnd,SW_SHOWMAXIMIZED);		// 自動起動で最大化の時 2000.1.27
#endif
#ifndef _STOP_MAIN_TIMER
		
		TRACE0(("Main SetTimer Start FRAME_TIMER=%d,USER_TIMER=%d!!\n",
			pprgGlobal->getvsmeminterval(), USER_TIME_INTERVAL));
		//	タイマを起動
		if (pprgGlobal->getcomminterval() >= pprgGlobal->getvsmeminterval()){
			pprgGlobal->addvsmeminterval(100);		// ﾓﾆﾀがSB/SW監視ﾀｲﾏより大きいとき100msずらす
		}
		
		//================================================================
		//NSv3 :[NSV3 Porting]:comment user timer , set frametimer to 50ms
		//================================================================
		SetTimer(hWnd, FRAME_TIMER, pprgGlobal->getvsmeminterval()/2, NULL);
#if 0		
		if (pprgGlobal->getcomminterval() >= USER_TIME_INTERVAL) {
			SetTimer(hWnd, USER_TIMER, USER_TIME_INTERVAL+50, NULL);// ﾓﾆﾀがSB/SW監視ﾀｲﾏより大きいとき50msずらす
		} else {
			SetTimer(hWnd, USER_TIMER, USER_TIME_INTERVAL, NULL);
		}
#endif			

		///	初期設定読み出し及び設定
		ForOmronSystemCheck(1,pprgGlobal);

#endif //_STOP_TIMER
		
		TRACE0(("Main WM_CREATE End!! %x\n", hWnd));
		//KIMURA 2000/08/10 IPP読み込み異常処理 start
		//エラーなら システムメニューへ
		if( wincmn->getfErrorReadIPP() ){
			/// [NSV670] 言語が英語でなければ、リソースを開放し英語リソースロードする
			/* IPP読み込み異常時は言語を強制的に英語に設定 2001.12.14 T.Shimizu -> PNLSetLangResource関数内で実施*/
			PNLSetLangResource( pprgGlobal, LANG_ENG );
			/// NSV6:通信開始＆SB/SW監視登録
			PANEL_USER_DLL pudData;
			pudData.setprgGlobal(pprgGlobal);
			pprgGlobal->getstartcommand(0)( &pudData, 0, 0 );
			PostMessage(hWnd, WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
		}
		
		/* APT20-301 起動時にメッセージボックス表示済みをクリアする 2002.02.07 T.Shimizu */
		wincmn->setnInitMsgbox(0);
		break;
		
		case WM_CLOSE:
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
			get_free_mem_all( "Main WM_CLOSE(S)");
#endif
			//	終了を確認
			if ( PNLCloseProjConfirm(hWnd, pprgGlobal, 1) == 0 ) {
				return;
			}
			//	Windows CE用のコマンドバーを削除
			PNLCloseCommand(hWnd, pprgGlobal);

			if( pprgGlobal->getesmmanageinstance() != 0 ){
				FreeLibrary( pprgGlobal->getesmmanageinstance() );
				pprgGlobal->setesmmanageinstance(0);
			}
			//	共有メモリ接続を解除(自PC)
			PNLCloseVlinks(pprgGlobal, 0);

			//	共有メモリ通信バッファの開放
			PNLReleaseVlinksBuf(pprgGlobal, 0);

#ifndef	_LINUX
			//	キーボード用DLLの開放
			if ( pprgGlobal->getkeyboardinstance() != 0 )
				FreeLibrary(pprgGlobal->getkeyboardinstance());
			pprgGlobal->setkeyboardinstance(0);
			if ( pprgGlobal->gettenkeyinstance() != 0 )
				FreeLibrary(pprgGlobal->gettenkeyinstance());
			pprgGlobal->settenkeyinstance(0);
#endif /* !_OS9000 */
			// 部品ＤＬＬリソースの開放
			if(pprgGlobal->getpartsdllinfo()){
#ifndef	_LINUX
				for(i=0;i<(int)pprgGlobal->getmaxparts();i++){
					if(pprgGlobal->getpartsdllinfoaddr(i)->hInstanceDll)
						FreeLibrary(pprgGlobal->getpartsdllinfoaddr(i)->hInstanceDll);
				}
#endif /* !_OS9000 */
				free(pprgGlobal->getpartsdllinfo());
			}

#ifndef	_LINUX
			PNLReleaseOemDll( pprgGlobal );
#endif /* !_OS9000 */

			//	メニューを切り離す
#ifndef _WIN32_WCE
			SetMenu(pprgGlobal->getframewindow(), NULL);
#endif
			//printf("KillTimer \n");
			// 2003.10.24 NVS6:メッセージループを終了させラン終了する
			//	タイマを終了
			KillTimer(pprgGlobal->getframewindow(), FRAME_TIMER);
			KillTimer(pprgGlobal->getframewindow(), USER_TIMER);

			// todo 2. BMPキャッシュライブラリ終了
			img_cache_term();

			// 2003.10.24 NSV6:メッセージループを終了させラン終了する
			PostQuitMessage(0);

#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
			get_free_mem_all( "Main WM_CLOSE(E)");
#endif
			return;

		case WM_KEYDOWN:					//	キー入力
#ifndef _LINUX	// 00/06/13 反映 (S)
			if ( prgGlobal.getcursormode() == 1){			//	もしカーソルモードなら
				POINT pt;
				GetCursorPos(&pt);
				if(uParam == VK_RETURN && prgGlobal.pprwGlobal->getoninput() == 0){
					//	スクリーン座標系からクライアント位置へ変換
					ScreenToClient(prgGlobal.pprwGlobal->hWnd, &pt);
					PostMessage(prgGlobal.pprwGlobal->hWnd,WM_LBUTTONDOWN,0,pt.x+(pt.y<<16));
					return(0);
				}
				if(uParam == VK_LEFT){
					if(pt.x > 0) pt.x -= (GetKeyState(VK_CONTROL)<0)? 1:16;
					if(pt.x < 0) pt.x = 0;
					SetCursorPos(pt.x,pt.y);
					return(0);
				}
				if(uParam == VK_RIGHT){
					pt.x += (GetKeyState(VK_CONTROL)<0)? 1:16;
					SetCursorPos(pt.x,pt.y);
					return(0);
				}
				if(uParam == VK_UP){
					if(pt.y > 0) pt.y -= (GetKeyState(VK_CONTROL)<0)? 1:16;
					if(pt.y < 0) pt.y = 0;
					SetCursorPos(pt.x,pt.y);
					return(0);
				}
				if(uParam == VK_DOWN){
					pt.y += (GetKeyState(VK_CONTROL)<0)? 1:16;
					SetCursorPos(pt.x,pt.y);
					return(0);
				}
			}
#endif /* _OS9000 00/06/13 反映 (E) */

			// [NSV830] BCR入力改善
			if(PNLKeyDown(hWnd, uParam, KEYMETHOD_USRTSW, pprgGlobal->getrunwindow()) > 0){		// Ver3
				PNLMessTimerProc(pprgGlobal->getframewindow(), pprgGlobal->getrunwindow(),0);		// [NSV620]書込み済みなので描画から
			}
			return;
#ifndef	_LINUX
			// 00/06/13 反映 (S)
		case WM_KEYUP:					//	キー入力
			if ( prgGlobal.getcursormode() == 1 && prgGlobal.pprwGlobal->getoninput() == 0){			//	もしカーソルモードなら
				if(uParam == VK_RETURN){
					POINT pt;
					GetCursorPos(&pt);
					//	スクリーン座標系からクライアント位置へ変換
					ScreenToClient(prgGlobal.pprwGlobal->hWnd, &pt);
					PostMessage(prgGlobal.pprwGlobal->hWnd,WM_LBUTTONUP,0,pt.x+(pt.y<<16));
					return(0);
				}
			}
			break;
			// 00/06/13 反映 (E)
#endif /* !_OS9000 */
		case WM_CHAR:						//	キー入力処理
			// [NSV830] BCR入力改善
			PNLChar(hWnd, uParam, KEYMETHOD_USRTSW, pprgGlobal->getrunwindow());
			return;

			/********************************************************************/
			/* WM_USER_XXXXメッセージ処理                                       */
			/********************************************************************/
		case WM_USER_KEY:					//	ダイアログ経由キー入力処理
#ifndef NB_V1 //デバック用:有効化するとエラー発生
#if DEBUGMASK & DEBUG0
			{
				MSG_MBOX_STATUS stat;
				if(msg_get_mbox_status(&stat,hWnd->mbox)==SUCCESS){
					printf("M get status max=%d now=%d size=%d\n",
						stat.num_entries, stat.free_entries, stat.entry_size);
				} else {
					printf("M get status error\n");
				}
			}
#endif /* DEBUGMASK & DEBUG0 */
#endif /* NB_V1 */
			if( pprgGlobal->getonremote()){ return; }
			if( pprgGlobal->getpadonevent() != NULL ){
				(pprgGlobal->getpadonevent())();
			}
			/* APT04-080:値変化時ﾏｸﾛのﾀｲﾐﾝｸﾞが変わるのでここでPNLMessTimerProcは呼ばない */
			/*           RET入力後とENTｷｰでﾌｫｰｶｽ移動後に呼び出すように変更               */
			PNLDialogKey(hWnd, uParam, lParam, pprgGlobal->getrunwindow());
			return;
		case WM_USER_HWND:		//  Keyboard dialogのWindow handle登録
			// OS9ではここが呼ばれることはない
			pprgGlobal->setkeypadwindow((HWND)lParam);
			break;

		case WM_USER_PAGE:					//	ページ切り替え
			/*todo 4. 2008.03.25 [NSV700M]画面切換・ﾗﾀﾞｰﾓﾆﾀ(ﾌﾟﾛｺﾝ)同時切り換え時のﾌﾘｰｽﾞ対応*/
			if (NULL == pprgGlobal->getchildrunwindow(0)) {
				/*ﾍﾞｰｽ画面ｸﾛｰｽﾞ済みの場合、終了中のため画面切換中止*/
				return;
			}
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
			get_free_mem_all( "Main WM_USER_PAGE (S)");
#endif
			/* 2点押しでｼｽﾃﾑﾒﾆｭｰ切り替え要求中は他の画面に切り替えをしない */
			if( wincmn->get_nReqSysMenu() ){
				if( (lParam == SYS_MENU_PAGE)    ||
					(lParam == SYS_MENU_SPECIAL) ){	/* NSV6243A:2点押しの切り換え先を特殊画面に変更 */
					wincmn->set_nReqSysMenu( FALSE );
				}else{
					return;
				}
			}

			if ( pprgGlobal->getrunwindow() == NULL ){
				// 00.9,21 K.Konomi Page Changeの多重要求のロック解除
				wincmn->setPageChangePostedFlag(FALSE);
				/* 起動時画面がない場合、ｼｽﾃﾑﾒﾆｭｰ移行時ﾀﾌﾞが効かなくなる不具合修正 */
				/* NSV6243A:2点押しの切り換え先を特殊画面に変更 */
				if ( (lParam == SYS_MENU_PAGE)    ||
					(lParam == SYS_MENU_SPECIAL) ){
					wincmn->setnSysMenuFlag(lParam);
				}
				if( pprgGlobal->getchildrunwindow(0) == NULL ){
					return;					//	画面未作成
				}else{
					pprgGlobal->setrunwindow( pprgGlobal->getchildrunwindow(0) );
				}
			}
			// 00.11.22 K.Konomi どのWindowかで入力中かをチェックする。入力中でも切り替わることがある
			nOnEvent = 0;
			for(i = 0; i < pprgGlobal->getmaxopen(); i++){
				if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getonevent() == 1){
					nOnEvent = 1;
					break;
				}
			}
			// 00/08/21 mod by naka (S) : ﾀﾞｲｱﾛｸﾞ表示時、pprgGlobal->pprwGlobal->nOnEvent=1となっている
			// 00.10.12 K.Konomi ｼｽﾃﾑ画面4000番以降へ移動に伴い修正
			if( (lParam != SYS_DATETIME_PAGE     && lParam != (SYS_DATETIME_PAGE+1)  &&
				lParam != (SYS_DATETIME_PAGE+2) && lParam != (SYS_DATETIME_PAGE+3)  &&
				lParam != SYS_PASSWORD_PAGE     && lParam != SYS_KEY_FULL_PASSWORD) &&
				(nOnEvent == 1  || pprgGlobal->getlockpagechange()) ||
				(pprgGlobal->getpanelstatus() & MAC_ERR_RUN_FLAG) )
			{
				
				if ( (pprgGlobal->getpanelstatus()&MAC_ERR_RUN_FLAG) )
					pprgGlobal->setpanelstatus(pprgGlobal->getpanelstatus() & ~(MAC_ERR_RUN_FLAG));	/* 00/11/10 add by nakata */
				
				//	ダイアログによる入力中なので待ち
				if(nOnEvent == 1 && pprgGlobal->getrunwindow()->getonevent()==0)	// 00.11.22 K.Konomi 入力中のWindowにPageをセット
					pprgGlobal->getchildrunwindow(i)->setwaitpage(1 + (int)lParam);
				else
					pprgGlobal->getrunwindow()->setwaitpage(1 + (int)lParam);
				if(pprgGlobal->getkeypadwindow())
					PostMessage(pprgGlobal->getkeypadwindow(),WM_CLOSE,0,0);		// force to close
			}
			else
			{
#ifdef _LINUX
				/* Sony No12 入力のあるウィンドウを検索して、そのウィンドウにキャンセルを送付する 2001.09.29 T.Shimizu↓ */
				for(i = 0; i < pprgGlobal->getmaxopen(); i++){
					if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcursor() != NULL){
						nOnCursor = 1;
						break;
					}
				}
				if ( nOnCursor == 1 &&
					pprgGlobal->getchildrunwindow(i)->getoninput() == 1 &&
					(pprgGlobal->getcursormode() ==0 &&
					pprgGlobal->getchildrunwindow(i)->getcursor()->nInputMode==0 &&
					lParam >=0 &&
					(PNLIsPopupPage(pprgGlobal->getprojectdata(),lParam)==0) ))
					/* Sony No12 入力のあるウィンドウを検索して、そのウィンドウにキャンセルを送付する 2001.09.29 T.Shimizu↑ */
#else /* _OS9000 */
					if ( pprgGlobal->getrunwindow()->getoninput() == 1 &&
						pprgGlobal->getrunwindow()->getcursor() != NULL &&
						(pprgGlobal->getcursormode() ==0 &&
						pprgGlobal->getrunwindow()->getcursor()->nInputMode==0 ||
						lParam >=0 &&
						(PNLIsPopupPage(pprgGlobal->getprojectdata(),lParam)==0) ))
#endif /* _OS9000 */
						/* テンキー入力中もしくはﾍﾞｰｽ画面切換時は入力をキャンセル */
					{
						//	カーソルモードによる文字入力中
						/* Sony No12 入力のあるウィンドウを検索して、そのウィンドウにキャンセルを送付する 2001.09.29 T.Shimizu↓ */
#ifdef _LINUX
						pprgGlobal->getchildrunwindow(i)->getcursor()->nInput = 0;
						PNLStringEnter(pprgGlobal->getchildrunwindow(i), CANCEL_EVENT);
#else
#endif
						/* Sony No12 入力のあるウィンドウを検索して、そのウィンドウにキャンセルを送付する 2001.09.29 T.Shimizu↑ */
					}
					//	ページ切り替え
					
					TRACE0(("Main PNLSelectPage %ld(%ld), Back=%d, Now=%d\n",
						lParam, pprgGlobal->getrunwindow()->getcrntpage(),
						wincmn->getnBackPage(), wincmn->getnNowPage()));

#ifdef	_LINUX
					// 00/08/09 mod by naka (S) : いろいろシステムメニュー用にチェックしてたものを以下の関数で吸収
					// todo 6. NEXTSからの再起動時は不要
					// todo 7. NEXTSからの再起動時でもEtherNet/IPタグ照合画面の場合は処理を通るように修正
					if( !pprgGlobal->getNexTSPLCCheck() ||(pprgGlobal->getrunwindow()->getcrntpage() ==SYS_MENU_EIP_TAG_CHECK)){
						lParam = SystemMenuPageCheck( pprgGlobal, lParam );
					}
					/* 2001.12.27 add by S.Nakata : 品質改善ｼｽﾃﾑﾒﾆｭｰ上にﾎﾟｯﾌﾟｱｯﾌﾟ画面が表示される
					不具合防止策 */
					if(lParam<-1) {
						/* エラーの場合は、何もしない。－１は初期画面に戻るので有効とする */
						wincmn->setPageChangePostedFlag(FALSE);
						return;
					}

					// todo 6.
					// todo 8. 現在の画面がConnecting画面で、かつこれから切り換える画面lParamがシステムメニューではない場合、
					// トラブルシュータ起動後に通常画面に戻る時なので、ここでトラブルシュータ起動後フラグを落とす
					if( pprgGlobal->getNexTSPLCCheck()
						&& pprgGlobal->getrunwindow()->getcrntpage() == IDOL_PANEL_NO
						&& lParam < IDOL_PANEL_NO ) {
						pprgGlobal->setNexTSPLCCheck( 0 );
					}
					
					// 画面切換
					PNLSelectPage( hWnd, message->any.type, uParam, lParam, pprgGlobal, ( int )lParam );

#else //_OS9000
					PNLSelectPage(hWnd, message, uParam, lParam,
						pprgGlobal, (int)lParam);
#endif//_OS9000
			}
			// 00.9,21 K.Konomi Page Changeの多重要求のロック解除
			wincmn->setPageChangePostedFlag(FALSE);
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
			get_free_mem_all( "Main WM_USER_PAGE(E)");
#endif
			return;
			
			/* 2002.01.15 add by S.Nakata (品質改善対応) */
		case WM_USER_MSGBOX:
			/* 通信ｴﾗｰ発生時にMSGBOXが表示されていた場合,CLOSEした後、			*/
			/* ここで再度表示させる仕組みを追加(PNLCommTimerProcからPostされる)	*/
#ifdef CHK0115
			printf("Main WM_USER_MSGBOX uParam=%d msgbox=%d, page=%d\n",
				uParam, wincmn->getnNowMsgBox(),
				pprgGlobal->getrunwindow()->getcrntpage());
#endif
			// 2002.04.03 add by S.Nakata : 書込みでエラーとなる場合、システムメニュー上で通信エラーださない対策
			if (pprgGlobal->getrunwindow()->getcrntpage() == SYS_MENU_PAGE ) break;

			/* ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示中に通信エラー表示時の対応 */
			PNLRetryConfirmOM((char *)lParam,(short)uParam);

			break;

			/* 表で次のセルに移動する処理 (ChildのWM_CLOSEから呼び出される) 2002.10.03 T.Shimizu */
		case WM_USER_NEXTCELL:
			if ( wincmn->getpprwNextCell() != NULL && wincmn->getulNextCell() != 0 ){
				ULONG ulNext = wincmn->getulNextCell();
				wincmn->setulNextCell(0);
				PNLCursorKeyDown((ULONG)ulNext, (PPANEL_RUN_WINDOW)wincmn->getpprwNextCell(), NEXT_EVENT);
			}
			break;

#ifndef _LINUX
		case WM_RBUTTONDOWN:
			break;

		case WM_DESTROY:
			//	タイマを終了
			KillTimer(hWnd, FRAME_TIMER);
			KillTimer(hWnd, USER_TIMER);

			PostQuitMessage(0);
			break;

		case WM_USER:
			switch(LOWORD(uParam))
			{
			case IDM_CHANGE_STYLE:	//	スタイル変更(マウスダブルクリック)
				PNLLeftMouseDble(hWnd, pprgGlobal, 0);
				break;
			}
			break;
			case WM_COMMAND:
				switch(LOWORD(uParam))
				{
				case IDM_PROJECT:		//	プロジェクト選択
					PNLGetOpenProject(hWnd, pprgGlobal, NULL);
					//	プロジェクト読みだし時にサイズ変更
					if ( pprgGlobal->getchangewindowrect() == 1 )
					{
						//	指定のウィンドウサイズに変更
						PNLSetWindowStyle(hWnd, pprgGlobal);
					}
					break;
				case IDM_PAGE:			//	画面選択
					PNLSelectPage(hWnd, message, uParam, lParam,
						pprgGlobal, -1);
					break;
				case IDM_EXIT:			//	終了
					SendMessage(hWnd, WM_CLOSE, 0, 0L);
					break;
				case IDM_TITLE:			//	タイトル表示変更
					PNLChangeTitle(hWnd, message, uParam, lParam,
						pprgGlobal);
					break;
				case IDM_MENUBAR:		//	メニュー表示変更
					PNLChangeMenu(hWnd, message, uParam, lParam,
						pprgGlobal);
					break;
				case IDM_FULLSCREEN:	//	全画面表示変更
					PNLChangeFullScreen(hWnd, message, uParam, lParam,
						pprgGlobal);
					break;
				case IDM_CURSOR_MODE:	//	カーソルモード変更
					PNLChangeCursorMode(hWnd, message, uParam, lParam,
						pprgGlobal->getrunwindow());
					break;
				case IDM_CAPTION_MODE:	//	キャプションモード変更
					PNLChangeCaptionMode(hWnd, message, uParam, lParam,
						pprgGlobal->getrunwindow());
					break;
				case IDM_TRACE_SET:		//	デバッグ設定
					PNLTraceSetting(hWnd, pprgGlobal);
					break;
				case IDM_TRACE:			//	デバッグウィンドウを起動する
					PNLDebugWindow(pprgGlobal);
					break;
				case IDM_TRACE_START:	//	デバッグ開始
					PNLTraceStart(pprgGlobal, 1);
					break;
				case IDM_TRACE_STOP:	//	デバッグ停止
					PNLTraceStart(pprgGlobal, 0);
					break;
				case IDM_ABOUT:			//	製品情報
					PNLDebugWindowText(pprgGlobal, TEXT("ABOUT"));
					PNLDialogAbout(hWnd, message, uParam, lParam,
						pprgGlobal);
					break;
				}

				break;

				case WM_TIMER:
					if ( uParam == FRAME_TIMER )
						PNLCommTimerProc(hWnd, pprgGlobal);
					if ( uParam == USER_TIMER )
						PNLUserTimerProc(hWnd, pprgGlobal);
					break;
				case WM_PALETTECHANGED:		// 2000.2.19
					if(hWnd !=  (HWND) uParam){
						bPaletteChanged = TRUE;
					}
					break;
				case WM_ACTIVATE:
					if(bPaletteChanged && LOWORD(uParam) != WA_INACTIVE){
						bPaletteChanged = FALSE;
						for(i = 0; i < pprgGlobal->getmaxopen(); i++){
							if(pprgGlobal->getchildrunwindow(i)){
								// パレットが変わった後に再描画する
								PNLReleaseAgs(pprgGlobal->getchildrunwindow(i));
								pprgGlobal->getchildrunwindow(i)->getloaddwg(0);
								PNLGetAgs(pprgGlobal->getchildrunwindow(i));
								InvalidateRect(pprgGlobal->getchildrunwindow(i)->hWnd,NULL,TRUE);
							}
						}
					}
					break;
				case WM_PROJ_MACRO:
					{
						if(pprgGlobal->cyclicthreadquit()
							|| pprgGlobal->gettimeeventthreadquit())
							break;
						PANEL_USER_DLL udData;
						memset(&udData,0,sizeof(udData));
						udData.setprgGlobal(pprgGlobal);
						udData.setwnd(hWnd);
						if(uParam == 0)		// 一定周期のマクロ(test mode)
							IPSSCallMacroProgram(&udData,&pprgGlobal->getprojectdata()->dMacro.data[2][1],-1,-1,IPSS_MACRO_PROJECT_CYCLIC,NULL);
						if(uParam == 1)		// 指定時刻から一定周期のマクロ(test mode)
							IPSSCallMacroProgram(&udData,&pprgGlobal->getprojectdata()->dMacro.data[3][1],-1,-1,IPSS_MACRO_PROJECT_TIMEEVENT,NULL);
					}
					break;
#endif //!_OS9000
#ifdef _INACTIVE_
				case WM_ACTIVATE:
					if( prgGlobal.pprwGlobal != NULL ){
						int fActive;
						fActive = LOWORD(uParam);
						switch( fActive ){
						case WA_ACTIVE:
							prgGlobal.pprwGlobal->setinactive(0);
							PNLSetSB( &prgGlobal, 2046, 0, 0);
							break;
						case WA_CLICKACTIVE :
							prgGlobal.pprwGlobal->setinactive(0);
							PNLSetSB( &prgGlobal, 2046, 0, 0);
							break;
						case WA_INACTIVE :
							hActiveWnd = GetActiveWindow();
							if( hActiveWnd != NULL ){
								hParentWnd = GetParent( hActiveWnd );
								if( hWnd == hParentWnd ) break;
								if( prgGlobal.pprwGlobal->hWnd == hParentWnd ) break;
							}
							prgGlobal.pprwGlobal->setinactive(1);
							PNLSetSB( &prgGlobal, 2046, 1, 0);
							break;
						}
					}
					break;
#endif	// _INACTIVE_
				default:
					TRACE0(("Main Default msg=0x%X!!\n", message->any.type));
					return ;
    }
    return ;
}
