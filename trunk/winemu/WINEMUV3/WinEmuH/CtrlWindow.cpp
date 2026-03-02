// ============================================================================
// @(h) CtrlWindow.c

//	
//	ウィンドウ制御関連の関数群
//	
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.18	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 			*wincmn;
extern PPANEL_RUN_GLOBAL    pprgGlobalData;		//	アプリケーション共通外部変数
//====================================================
// [NSV3 Porting]
//====================================================
#ifdef _LINUX
extern bool bTouchCheck;		//extern variable to get mouse move touch check
#endif/*_LINUX*/

// ==========================================================================
//	関数宣言
// ==========================================================================
extern int Chk1CycleFlags(void);
extern short IPSSPNLConvBcd2BinShortForSW(WORD wBCD, short *psResult);
extern short IPSSPNLConvBin2BcdShortForSW(short sBIN, WORD *pwResult);
//==================================
// [NSV3 Porting] Added for planio Planio 594
//==================================
extern int GetCornersTouched(int x, int y); 

/* 01/11/10-----------------------------------------------------------------
//
//  機能     : ダイアログ表示確認
//  
//  機能説明 : 現在表示中のダイアログは何が開いているかを返す
//  
//  返り値   : １以上：表示中個数／０：表示していない
//  
//  備考     :
// 
---------------------------------------------------------------------------*/
/**
 * システムダイアログおよびポップアップ画面が表示されているかどうか確認する関数です \n
 * @param short nmode  \n
 * 			I: 終了モード(0:全て検査/1:ｼｽﾃﾑのみ/2:ﾎﾟｯﾌﾟｱｯﾌﾟのみ/4:MSGBOX)  \n
 *
 * @return int １以上：表示中個数／０：表示していない
 *
 * @see PNLChildWndProc()
 * @todo 
 * @note Ver6:ForOmron.cppから移動。
 *
 */
int CheckSystemDialog( short nmode )	/* 0:全て検査/1:ｼｽﾃﾑのみ   */
 										/* 2:ﾎﾟｯﾌﾟｱｯﾌﾟのみ/4:MSBOX */
{
	int 	i;
	int		ncnt=0;
	switch(nmode){
	case CHK_ALL_DISP		:		/* すべてのウィンドウ画面表示確認（ベース含む） */
		/*-------------------------------------------------------------------------- 
		   1(PopUp画面用配列ｾｯﾄ位置)
		   ＜MAX_CHILD=(MAX_WIN_BASE+MAX_CHILD_WIN+MAX_KEY_WIN+MAX_MSG_WIN+MAX_POP_MENU+MAX_SYS_DLG)
		----------------------------------------------------------------------------*/
		for( i=MAX_WIN_BASE,ncnt=0; i<MAX_CHILD;i++ ){
			if( wincmn->getChild_Dataaddr(i)->nstatus == WINDISP_ON){
				ncnt++;
			}
		}
		break;
	case CHK_SYSDLG_DISP	:		/* ｼｽﾃﾑ系ﾀﾞｲｱﾛｸﾞ表示確認 */
		/*-------------------------------------------------------------------------- 
		   TKEY_WIN_NO=4(TenKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置)
		   ＜MAX_CHILD=(MAX_WIN_BASE+MAX_CHILD_WIN+MAX_KEY_WIN+MAX_MSG_WIN+MAX_POP_MENU+MAX_SYS_DLG)
		----------------------------------------------------------------------------*/
		for( i=TKEY_WIN_NO,ncnt=0; i<MAX_CHILD;i++ ){
			if( wincmn->getChild_Dataaddr(i)->nstatus == WINDISP_ON){
				ncnt++;
			}
		}
		break;
	case CHK_POPUP_DISP		:		/* ﾎﾟｯﾌﾟｱｯﾌﾟ画面表示確認 */
		/*-------------------------------------------------------------------------- 
		   MAX_WIN_BASE=1(ﾎﾟｯﾌﾟｱｯﾌﾟｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置)
		   ＜TKEY_WIN_NO=(TenKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置)
		----------------------------------------------------------------------------*/
		for( i=MAX_WIN_BASE,ncnt=0; i<TKEY_WIN_NO;i++ ){
			if( wincmn->getChild_Dataaddr(i)->nstatus == WINDISP_ON){
				ncnt++;
			}
		}
		break;
	case CHK_MSGBOX_DISP:		/* MSGBOX表示確認 */
		/*-------------------------------------------------------------------------- 
		   MSG_WIN_NO=8(ﾒｯｾｰｼﾞBOX最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置)
		   ＜TKEY_WIN_NO=(TenKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置)
		----------------------------------------------------------------------------*/
		for( i=MSG_WIN_NO,ncnt=0; i<MAX_CHILD;i++ ){
			if( wincmn->getChild_Dataaddr(i)->nstatus == WINDISP_ON){
				ncnt++;
			}
		}
		break;
	default:
		/* 現状使用していないのでまだ作成しない */
		ncnt=0;
		break;
	}
	return ncnt;
	
}

/* 00/10/16-----------------------------------------------------------------
//
//  機能     : システムダイアログクローズ処理
//  
//  機能説明 : 現在表示中のシステムダイアログをすべてクローズする
//  
//  備考     :
// 
---------------------------------------------------------------------------*/
/**
 * システムダイアログおよびポップアップ画面をＣＬＯＳＥする関数です \n
 * @param short nmode  \n
 * 			I: 終了モード(0:全て閉じる/1:ｼｽﾃﾑのみ/2:ﾎﾟｯﾌﾟｱｯﾌﾟのみ/4:強制終了/5:通信ｴﾗｰのみ)  \n
 *
 * @return NONE
 *
 * @see PNLChildWndProc()
 * @todo 
 * @note Ver6:ForOmron.cppから移動。
 *
 */
void SystemDialogClose( short nmode )	/* 0:全て閉じる/1:ｼｽﾃﾑのみ/2:ﾎﾟｯﾌﾟｱｯﾌﾟのみ: */
										/* 4:強制終了/5:通信ｴﾗｰのみ					*/
{
	int 	i;
	static void 	*pWinCmn;						/* 00.12.1 add by Nakata 		*/
	static void 	*pGlobal;						/* 00.11.6 add by Nakata 		*/

	PROJECT_FILE	*pprjfileData;					/* プロジェクトデータ           */
	long 			lAdrCB;							/* $SBｱﾄﾞﾚｽｵﾌｾｯﾄ                */

	/* 画面きり変えフラグをOFFにする */
	if(wincmn->getPageChangePostedFlag() || nmode!=2 ) {
		wincmn->setPageChangePostedFlag(false);
	}

	if ( nmode == 0 || nmode == 1 || nmode == 4 || nmode == 5 ) {
		/*
		/// 現在開いているPopup,Dialog,MsgBoxをすべて閉じる
		*/
		/* V110_2-1 [暫定]キーパッド表示途中のシステムメニュー移行設定 2001.06.15 T.Shimizu↓ */
		for(i = 0; i < pprgGlobalData->getmaxopen();i++){
			if(pprgGlobalData->getchildrunwindow(i)){
				if ( pprgGlobalData->getchildrunwindow(i)->getoninput() ){
					pprgGlobalData->getchildrunwindow(i)->setoninput(0);       //  1:入力中(ラン)
					pprgGlobalData->getchildrunwindow(i)->getcursor()->nInput = 0;       //  1:入力中(ラン)
			}
		  }
		}
		/* V110_2-1 [暫定]キーパッド表示途中のシステムメニュー移行設定 2001.06.15 T.Shimizu↑ */
		for(i=MSG_WIN_NO+MAX_MSG_WIN-1;i>=MSG_WIN_NO;i--){	// Close MsgBox
			if(wincmn->getChild_Dataaddr(i)->child_hwnd) {
				pWinCmn = wincmn;				/* 00.12.1 add by Nakata Sendmessage後にwincmn=NULL防止策 */
				SendMessage(wincmn->getChild_Dataaddr(i)->child_hwnd,WM_CLOSE,0,0);
				wincmn = (PCOMMON_DATA)pWinCmn;	/* 00.12.1 add by nakata 	*/
			}
		}
		if ( nmode == 5 ) {
	return ;
}
		/* Closeの順番を変更 */
		if(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd && wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd){
			/* password 入力中はまずテンキーを閉じる */
			pWinCmn = wincmn;				/* 00.12.1 add by Nakata Sendmessage後にwincmn=NULL防止策 */
			SendMessage(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd,WM_CLOSE,0,0);
			wincmn = (PCOMMON_DATA)pWinCmn;	/* 00.12.1 add by nakata 	*/
		} else if(wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd && wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd){
			/* 漢字入力中はまず漢字テンキーを閉じる */
			pWinCmn = wincmn;				/* 00.12.1 add by Nakata Sendmessage後にwincmn=NULL防止策 */
			SendMessage(wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd,WM_CLOSE,0,0);
			wincmn = (PCOMMON_DATA)pWinCmn;	/* 00.12.1 add by nakata 	*/
		}
		/* Close dialog & tenkey */
		for(i=TKEY_WIN_NO;i<MSG_WIN_NO;i++){
			if(wincmn->getChild_Dataaddr(i)->child_hwnd) {
				wincmn->setbEndFlag(0);			/* 00.12.02 add by Nakata clear OK/Cancel flag */
				pWinCmn = wincmn;				/* 00.12.1 add by Nakata Sendmessage後にwincmn=NULL防止策 */
				SendMessage(wincmn->getChild_Dataaddr(i)->child_hwnd,WM_CLOSE,0,0);
				wincmn = (PCOMMON_DATA)pWinCmn;	/* 00.12.1 add by nakata 	*/
			}
		}
	}

	if ( nmode != 4 ) {
		/*
		/// 00.12.07 add by Nakata どのWindowかで入力中かをチェックする。
		/// 入力中の場合は、後でCLOSEする
		*/
		for(i = 0; i < pprgGlobalData->getmaxopen(); i++){
			if(pprgGlobalData->getchildrunwindow(i) && pprgGlobalData->getchildrunwindow(i)->getonevent() == 1){
				pprgGlobalData->setpanelstatus(pprgGlobalData->getpanelstatus() | MAC_ERR_RUN_FLAG);

				return;
			}
		}
	}
	
	if ( nmode == 0 || nmode == 2 || nmode == 4 ) {
		/* 2001.12.28 mod by S.Nakata : 画面切替不可のﾌﾗｸﾞが立っている場合は、ﾎﾟｯﾌﾟｱｯﾌﾟ画面を閉じない
		   タイマーでシステムメニュー初期画面表示時に再度処理する */
		if( !pprgGlobalData->getlockquit() ||
			!pprgGlobalData->getlockpagechange() ||
			!pprgGlobalData->getmessageboxopend() ||
		     (pprgGlobalData->getpanelstatus()&MAC_ERR_RUN_FLAG)) {
			/* close popup window */
			pprgGlobalData->setlockquit(0);
			for(i = 1; i < pprgGlobalData->getmaxopen(); i++){
				if(pprgGlobalData->getchildrunwindow(i)){
					pprgGlobalData->getchildrunwindow(i)->setonevent(0);
					pGlobal = pprgGlobalData;		/* 00.12.1 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
					SendMessage(pprgGlobalData->getchildrunwindow(i)->getwnd(),WM_CLOSE,0,0);
					pprgGlobalData = (PPANEL_RUN_GLOBAL)pGlobal;	/* 00.12.1 add by nakata */
		
					/* 00.12.14 add by Nakata :通信ｴﾗｰ時は、通信ｴﾗｰﾀﾞｲｱﾛｸﾞよりCLOSE処理実行 */
					if ( wincmn->getnNowMsgBox() ) {
						/* フラグのクリアは再呼び出し前に実施する 2001.09.29 T.Shimizu */
						wincmn->setnNowMsgBox(0);
						SystemDialogClose( nmode );
					}
				}
			}
		}
	}

	/* 入力中の場合があるので$SB5をクリアする 2000.12.08 */
	pprjfileData = pprgGlobalData->getprojectdata();
    lAdrCB = pprjfileData->pnlSystem.lCB;
	PNLSetCB( pprgGlobalData, lAdrCB + PANEL_SYSCB_INPUT, 0, 0 );	// 入力終了
}
#ifdef _LINUX
/****************************************************/
/* PNLClearPartTouchCheckFlag		  		    	*/
/* when there is mouse release event while modal window display (System keypads, tenkey etc.) */
/* clear the mouse move touch check flags. Since the release event is not processed while */
/* Modal window display								*/
/* @Parameters Function parameters description		*/
/* @return return value								*/
/* @note Date(YYYY.MM.DD) [NSV3]					*/
/****************************************************/
short PNLClearPartTouchCheckFlag(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_DATA 		ppdOnData	= NULL;
	if ( pprwGlobal == NULL )
		return(0);
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(0);
	for ( int i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL ){
			break;
		}
		ppdOnData = pppdTemp[i];
		if(ppdOnData->bTouchCheck)
		{
			PnlSetTouchFlags(ppdOnData,false);
		}
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}
#endif/*_LINUX*/

/**
 * ポップアップ画面のタイトルバーを操作したかどうか検査する関数です \n
 * 対象画面：タイトルバー付きポップアップ画面、システムテンキー、システムダイアログの\n
 * タイトルバーのタッチ移動、「×」操作によるポップアップ画面ＣＬＯＳＥの制御を行う。
 * @param HWND hWnd \n
 * 			I: 対象ウィンドウ・ハンドル \n
 * @param WIN_MSG_TYPE wtype \n
 * 			I: メッセージ・タイプ(WIN_MSG_BUTTON_DOWN/WIN_MSG_BUTTON_UPのみ処理する) \n
 * @param LPARAM lParam \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標) \n
 * @param LPARAM lParam2 \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標：ベース画面からの相対座標)  \n
 *
 * @return int  0 : 無処理⇒呼び出し元処理継続可
 *		        1 : 正常終了⇒呼び出し元処理継続
 *		        2 : 正常終了⇒呼び出し元処理継続不可（処理中断）
 *		       -1 : 異常終了⇒呼び出し元処理継続不可（処理中断）
 *
 * @see PopupWindowCtrl()
 * @todo 1.2003.12.05 NSV6:ON残り対策 ﾀｯﾁOFF時ﾓｰﾄﾞﾚｽ画面なら下の画面に対してOFF通知を行う
 * @todo 2.2004.02.23 No5795修正:ON残り対策 画面移動時ﾓｰﾄﾞﾚｽ画面なら下の画面全てに対してOFF通知を行う
 * @todo 3.2004.03.03 不正ｱｸｾｽ修正:ｼｽﾃﾑﾃﾝｷｰを移動時不正ｱｸｾｽでﾛｯｸする不具合修正
 * @todo 4.2004.04.07 XﾎﾞﾀﾝでPopUp画面CLOSE時、ｲﾍﾞﾝﾄﾌﾗｸﾞ初期化しておくように修正
 * @note Ver6ON残り対策用に追加する。
 *
 */
int	DragWindowTitleBar(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2,PPANEL_RUN_WINDOW pprwGlobal)
{
	static short 	nTouchedPage;
#ifdef _LINUX
	xw::Rect winstat;
#else
	WIN_STATUS 	winstat;
#endif
	point 	ptMouse;
	rect  	rectR;
	short 	nPage;
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	WORD 	wNum;
	int		i,j;
	int 	nPopNo, nAdrsX, nAdrsY;
	int 	nPC = 0;

	/*------------------------------------------------------------------------------
	/// 事前検査
	--------------------------------------------------------------------------------*/
	/// null pointer check
	if( !pprwGlobal ) {
		wincmn->setnDragOn(0);				// 画面未ＯＰＥＮのため処理なし
		return(-1);
	}
	if( !pprwGlobal->getpfgpage()) {		// 画面ﾌｧｲﾙﾍｯﾀﾞがｾｯﾄされているか
		wincmn->setnDragOn(0);				// されていなければ、画面未ＯＰＥＮのため処理なし
		return(-1);
	}
	if( (pprgGlobalData->getmovewindow()) ||	// コマンドボタンによるポップアップ画面移動中状態
		(wincmn->gethWnd4MoveMsgBox()) ){		// 00.10.2 K.Konomi MsgBoxの移動
		return (0);
	}
	/*------------------------------------------------------------------------------
	/// タイトルバータッチ検査
	--------------------------------------------------------------------------------*/
	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);

	if(wtype==WIN_MSG_BUTTON_DOWN) {
		/*------------------------------------------------------------------------------
		/// タッチ押下
		--------------------------------------------------------------------------------*/
		if (wincmn->getdrag_win() == NULL) {			// 最初にタイトルバータッチされた

			/// 操作しない画面検査
			if(pprwGlobal->getwindowid()==0 ||		// ベース画面
			   pprwGlobal->getwindowid() && pprwGlobal->getpfgpage()->nNoTitleBar) {	// タイトルバー無し
				return(0);
			}
			/// Window情報取得
#ifdef _LINUX
			hWnd->win.GetRect(winstat);
#else
			win_get_win_status(&winstat, hWnd->win);
#endif
			rectR.Xmin = 0; rectR.Xmax = winstat.width;
			rectR.Ymin = 0; rectR.Ymax = GetSystemMetrics(SM_CYMINIMIZED);

			/// タイトルバーにタッチ？
			if ( point_in_rect(&ptMouse, &rectR) != 1) {
				return (0);							// タイトルバー以外
			}

			/// 移動制限フラグの確認
			if(wincmn->getnNoMoveMsgBox()){		// 00.12.6 K.Konomi MsgBoxが移動禁止時はpopupも移動禁止
				TRACE2(("DragWindowTitleBar wincmn->getnNoMoveMsgBox()=%d\n",wincmn->getnNoMoveMsgBox()));
				return (2);
			}
			if(wincmn->getpprwNextCell() != NULL && wincmn->getpprwNextCell()==pprwGlobal ){
				// 00.12.12 K.Konomi 数値・文字入力と同時に×やタイトルバーを押したときは無視する
				TRACE2(("DragWindowTitleBar 数値・文字入力と同時に×やタイトルバーを押したときは無視する\n"));
				return(2);
			}
			if(wincmn->getnDlgFlag() && pprwGlobal->getcrntpage() < IDOL_PANEL_NO){
				// 00.12.12 K.Konomi 時計・パスワード入力と同時に×やタイトルバーを押したときは無視する
				TRACE2(("DragWindowTitleBar 時計・パスワード入力と同時に×やタイトルバーを押したときは無視する\n"));
				return(2);
			}

			/// ポップアップ画面にポップアップメニューを表示中に移動するとポップアップメニューが
			/// 消えない不具合対策
			if(wincmn->getChild_Dataaddr(POP_MENU_NO)->nstatus == WINDISP_ON){
				if( wincmn->getfTouchSound()) {			// ﾀｯﾁON鳴らすかどうか
					wincmn->setwParam(1);				// wParam=1
					MessageBeep(MB_ICONASTERISK);		// ﾀｯﾁONを鳴らす
				}
				wincmn->setnPopTouchCnt( 0 );		// ﾀｯﾁｶｳﾝﾄﾘｾｯﾄ
				wincmn->setnDragOn( 0 );			// ﾀｯﾁﾌﾗｸﾞﾘｾｯﾄ
				PostMessage(wincmn->getChild_Dataaddr(POP_MENU_NO)->child_hwnd,WM_CLOSE,0,0);
				/// todo 4. Xボタン押下でﾎﾟｯﾌﾟｱｯﾌﾟCLOSEするとき、以下のﾌﾗｸﾞをﾘｾｯﾄしていなかったためｸﾘｱする
				/* APT04-053:ONｲﾍﾞﾝﾄ終了時にｸﾘｱするのでPOST時はここではｸﾘｱ禁止 */
				if( (wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST) == 0 ){
					wincmn->setuiEventChkTbl(0, 0);
				}
				for(i=0;i<pprgGlobalData->getmaxopen();i++) {
					if(pprgGlobalData->getchildrunwindow(i)) {
						PNLEventClearCheck(pprgGlobalData->getchildrunwindow(i)->getwnd(),
											pprgGlobalData, pprgGlobalData->getchildrunwindow(i), 2 );
					}
				}
				return(2);								// ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰを閉じる
			}

			/// タイトルバーのクローズボタン[×]にタッチ？
			rectR.Xmin = winstat.width-GetSystemMetrics(SM_CYMINIMIZED);
			rectR.Xmax = winstat.width;
			rectR.Ymin = 0;
			rectR.Ymax = GetSystemMetrics(SM_CYMINIMIZED);
			if ( point_in_rect(&ptMouse, &rectR) == 1) {
				/*--------------------------------------------------------------------
				/// 「×」をタッチしたため、ポップアップ画面をＣＬＯＳＥする
				----------------------------------------------------------------------*/
				if( wincmn->getfTouchSound()) {			// ﾀｯﾁON鳴らすかどうか
					wincmn->setwParam(1);				// wParam=1
					MessageBeep(MB_ICONASTERISK);		// ﾀｯﾁONを鳴らす
				}
				/// 2004.05.11 日付/時刻等を閉じるときﾀｯﾁｶｳﾝﾀが残るのでｸﾘｱｰしておく
				if( CheckSystemDialog( CHK_SYSDLG_DISP ) ) {
					for(i=0;i<pprgGlobalData->getmaxopen();i++) {
						if(pprgGlobalData->getchildrunwindow(i)) {
							PNLEventClearCheck(pprgGlobalData->getchildrunwindow(i)->getwnd(),
													pprgGlobalData, pprgGlobalData->getchildrunwindow(i), 2 );
						}
					}
				}
				wincmn->setnPopTouchCnt( 0 );		// ﾀｯﾁｶｳﾝﾄﾘｾｯﾄ
				wincmn->setnDragOn( 0 );			// ﾀｯﾁﾌﾗｸﾞﾘｾｯﾄ
				if ( wincmn->getnDlgFlag() ) {		// 00.10.11 K.Konomi Dialog中ではCancelとする
					wincmn->setbEndFlag(0);			// 日付・時刻終了ﾌﾗｸﾞﾘｾｯﾄ
				}

				if(hWnd != wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd){	// 00.10.11 K.Konomi 漢字キーダイアログの時はEscを送信しない
					PostMessage( pprwGlobal->getrunglobal()->getframewindow(),WM_USER_KEY,VK_ESCAPE,1);	// 00.9.9 K.Konomi Esc keyを送信
				}
//====================================================
// [NSV3 Porting] clearing mouse move touch flags
//====================================================
#ifdef _LINUX
				PNLClearPartTouchCheckFlag(pprwGlobal);
#endif/*_LINUX*/				
				PostMessage( hWnd, WM_CLOSE, NULL, NULL );

				/// todo 4. Xボタン押下でﾎﾟｯﾌﾟｱｯﾌﾟCLOSEするとき、以下のﾌﾗｸﾞをﾘｾｯﾄしていなかったためｸﾘｱする
				/* APT04-053:ONｲﾍﾞﾝﾄ終了時にｸﾘｱするのでPOST時はここではｸﾘｱ禁止 */
				if( (wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST) == 0 ){
					wincmn->setuiEventChkTbl(0, 0);
				}

				/* 2001.12.26 add by S.Nakata : APT01-188不具合修正
					ｼｽﾃﾑﾀﾞｲｱﾛｸﾞでCANCEL、「×」でｼｽﾃﾑﾒﾆｭｰに移行してしまう
				*/
				if(pprwGlobal->getwaitpage() == (SYS_MENU_PAGE+1)) {
					pprwGlobal->setwaitpage(0);
				}
				for(i = 0; i < pprgGlobalData->getmaxopen(); i++){
					if(pprgGlobalData->getchildrunwindow(i) && pprgGlobalData->getchildrunwindow(i)->getwaitpage() == (SYS_MENU_PAGE+1)){
						pprgGlobalData->getchildrunwindow(i)->setwaitpage(0);
						break;
					}
				}


      			return (2);
			} else {
				/*--------------------------------------------------------------------
				/// タイトルをタッチしたため、ポップアップ画面を移動中モードに
				----------------------------------------------------------------------*/
				/* 各種フラグセット */
				wincmn->setnDragOn( 1 ) ;					// ﾀｯﾁonﾌﾗｸﾞ=最初にﾀｯﾁされた
				wincmn->setnPopTouchCnt(1);					// ﾀｯﾁｶｳﾝﾄ1回目
				wincmn->setdrag_win(&hWnd->win);			// 移動するｳｨﾝﾄﾞｳID保持
				nTouchedPage = pprwGlobal->getcrntpage();	// 00.9.18 K.Konomi タッチされたWindowのPage No.を記憶
				if( wincmn->getfTouchSound()) {				// ﾀｯﾁを鳴らすかどうか
					wincmn->setwParam(1);					// wParam1=1
					MessageBeep(MB_ICONASTERISK);			// ﾀｯﾁON鳴らす
				}
				SetForegroundWindow(hWnd);		// 00.11.23 K.Konomi タッチされたウィンドウを表にする
		      	return (2);
			}
		} else {
			/* 最初にタイトルバーをタッチされた場合のタッチメッセージカウント : 1 */
			/* 移動位置をタッチされた場合のタッチメッセージカウント :2 */
			if (wincmn->getnDragOn() == 1 || wincmn->getnDragOn()==2) {
				wincmn->setnPopTouchCnt((wincmn->getnPopTouchCnt()+1));	// ﾀｯﾁｶｳﾝﾄを加算
      			return (2);						// ﾀｯﾁｶｳﾝﾄ中
			}
			TRACE2(("DragWindowTitleBar() このケースない？\n"));
			return (-1);							// このケースない？
		}
	} else {
		/*------------------------------------------------------------------------------
		/// タッチ離した
		--------------------------------------------------------------------------------*/
		if(wincmn->getnDragOn()==0) {				// ﾀｲﾄﾙﾊﾞｰ触っていない
			return (0);								// 移動中でないので通常処理を行う
		} else if(wincmn->getnDragOn()==1) {		// 最初にﾀｲﾄﾙﾊﾞｰ触った
			wincmn->setnPopTouchCnt((wincmn->getnPopTouchCnt()-1));	// ﾀｯﾁｶｳﾝﾄを減算
			if ( wincmn->getnPopTouchCnt() <= 0 ) {
				wincmn->setnDragOn( 2 ) ;			// ﾀｯﾁonﾌﾗｸﾞ=移動中モード
				wincmn->setnPopTouchCnt(0);			// ﾀｯﾁｶｳﾝﾄﾘｾｯﾄ
			}
			/// todo 1. NSV6:ON残り対策 ﾀｯﾁOFF時ﾓｰﾄﾞﾚｽ画面なら下の画面に対してOFF通知を行う
			PNLOFFEventCheck(hWnd, WIN_MSG_BUTTON_UP,lParam,lParam2, pprgGlobalData);
			return (2);
		} else if ( wincmn->getnDragOn()==2 ) {		// 移動中⇒指定位置へ
			wincmn->setnPopTouchCnt((wincmn->getnPopTouchCnt()-1));	// ﾀｯﾁｶｳﾝﾄを減算
			if ( wincmn->getnPopTouchCnt() <= 0 ) {

				if( wincmn->getfTouchSound()) {		// ﾀｯﾁを鳴らすかどうか
					wincmn->setwParam(1);			// wParam1=1
					MessageBeep(MB_ICONASTERISK);	// ﾀｯﾁON鳴らす
				}
//====================================================
// [NSV3 Porting] Move window double tap and drag tap 
//====================================================
#ifdef _LINUX
				/* 子画面移動(親ウィンドウからの相対位置) */
				ptMouse.X = (short)LOWORD(lParam2);
				ptMouse.Y = (short)HIWORD(lParam2);
#else /*_LINUX*/
				/* 子画面移動(親ウィンドウからの相対位置) */
				ptMouse.X = (short)LOWORD(lParam);			//[NSV3 Porting]: to drag popup
				ptMouse.Y = (short)HIWORD(lParam);
#endif /*_LINUX*/
				/* 2001.06.29 S.Nakata -----------------------------------------
				/// 子画面は、ベース画面からはみ出さないように仕様変更
				----------------------------------------------------------------*/
#ifdef _LINUX
				//=================================
				// [NSV3 Porting] Resolved Planio issue 594
				// If PT corners are touched while user popup or error popup is displayed
				// the system menu doesnot displayed, to avoid this checked corner touch and set
				// darg_win to NULL and return. and also checked if drag_win is NULL or not based on
				// the condition we return from the function
				//=================================
				if(GetCornersTouched(ptMouse.X, ptMouse.Y)!=-1){
					wincmn->setdrag_win(NULL);
					return;
				}

				if(wincmn->getdrag_win() == NULL){
				return;
				}

				wincmn->getdrag_win()->GetRect(winstat);
#else
				win_get_win_status(&winstat, wincmn->getdrag_win());
#endif
				if( (ptMouse.X+winstat.width) > GetSystemMetrics(SM_CXSCREEN) ) {
					ptMouse.X = (short)GetSystemMetrics(SM_CXSCREEN)-winstat.width;
					if (ptMouse.X < 0 ) ptMouse.X = 0;
				}
				if( (ptMouse.Y+winstat.height) > GetSystemMetrics(SM_CYSCREEN) ) {
					ptMouse.Y = (short)GetSystemMetrics(SM_CYSCREEN)-winstat.height;
					if (ptMouse.Y < 0 ) ptMouse.Y = 0;
				}

				/// ポップアップ画面を移動する
#ifdef _LINUX
				wincmn->getdrag_win()->MoveWindow(ptMouse.X, ptMouse.Y);
#else
				win_move_win(wincmn->getdrag_win(), ptMouse.X, ptMouse.Y);
#endif

				/// 座標通知(システムメニュー画面は、監視しない)
				for (nPopNo =1; nPopNo < pprgGlobalData->getmaxopen(); nPopNo++) {
					if(pprgGlobalData->getchildrunwindow(nPopNo) &&
					   (pprgGlobalData->getchildrunwindow(nPopNo)->getwnd()->win == *wincmn->getdrag_win())) {
						break;					/// 通知するポップアップの窓を検索し発見！
					}
				}
				if( nPopNo<pprgGlobalData->getmaxopen() &&
					pprgGlobalData->getchildrunwindow(nPopNo)->getcrntpage() < IDOL_PANEL_NO ) {
					if (nPopNo < pprgGlobalData->getmaxopen()) {
						switch (nPopNo) {
						case 1:
							nAdrsX = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X;
							nAdrsY = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y;
							break;
						case 2:
							nAdrsX = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X;
							nAdrsY = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y;
							break;
						case 3:
							nAdrsX = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X;
							nAdrsY = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y;
							break;
						}
// 2004-04-27	$SWのBCD／バイナリ対応
						wNum = ptMouse.X;
						PNLCnvSWBcdBin(pprgGlobalData, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
						PNLSetCWWord(pprgGlobalData, nAdrsX, wNum, nPC);
						wNum = ptMouse.Y;
						PNLCnvSWBcdBin(pprgGlobalData, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
						PNLSetCWWord(pprgGlobalData, nAdrsY, wNum, nPC);
					}
				}// ｼｽﾃﾑﾒﾆｭｰ画面でない
				wincmn->setdrag_win(NULL);			// 移動用WinIDﾘｾｯﾄ
				wincmn->setnDragOn( 0 ) ;			// ﾀｯﾁonﾌﾗｸﾞﾘｾｯﾄ
				wincmn->setnPopTouchCnt(0);			// ﾀｯﾁｶｳﾝﾄﾘｾｯﾄ
				// todo 1.NSV6:ON残り対策 ﾀｯﾁOFF時ﾓｰﾄﾞﾚｽ画面なら下の画面に対してOFF通知を行う
				PNLOFFEventCheck(hWnd, WIN_MSG_BUTTON_UP,lParam,lParam2, pprgGlobalData);
				if( nPopNo<pprgGlobalData->getmaxopen() ) {
					// todo 1. 2003.12.05(追加修正)ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動時、自分の画面に対して強制OFF通知処理実施
					// todo 2. 2004.02.23(追加修正)ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動時、自分の画面とその下すべての画面に対して強制OFF通知処理実施
					for(i=0;i<=nPopNo;i++) {
						if(pprgGlobalData->getchildrunwindow(i)) {	// todo 3. TENKEY移動時不正ｱｸｾｽしていたので修正
							PNLEventClearCheck(pprgGlobalData->getchildrunwindow(i)->getwnd(),
													pprgGlobalData, pprgGlobalData->getchildrunwindow(i), 2 );
						}
					}
				}
			}//ﾀｯﾁｶｳﾝﾄ減算中
   			return (2);
      	}//移動中
	}//ﾀｯﾁON/OFF
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}

/**
 * タイトルバー付きポップアップ画面の移動およびCLOSE制御を行う関数です \n
 * 対象画面：タイトルバー付きポップアップ画面、システムテンキー、メッセージボックス\n
 * システムダイアログの制御を行う。
 * @param HWND hWnd \n
 * 			I: 対象ウィンドウ・ハンドル \n
 * @param WIN_MSG_TYPE wtype \n
 * 			I: メッセージ・タイプ(WIN_MSG_BUTTON_DOWN/WIN_MSG_BUTTON_UPのみ処理する) \n
 * @param LPARAM lParam \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標) \n
 * @param LPARAM lParam2 \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標：ベース画面からの相対座標)  \n
 *
 * @return int  0 : 無処理⇒呼び出し元処理継続可
 *		        1 : 正常終了⇒呼び出し元処理継続
 *		        2 : 正常終了⇒呼び出し元処理継続不可（処理中断）
 *		       -1 : 異常終了⇒呼び出し元処理継続不可（処理中断）
 *
 * @see PNLChildWndProc()
 * @todo 1. 2007.12.26 [NSV710]日本電産ｷｮｰﾘ向けﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定対応
 * @note Ver6ON残り対策用に追加する。
 *
 */
int	PopupWindowCtrl(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2)
{
	int 	nPopNo, nAdrsX, nAdrsY;
	GFX_POS XX,YY;
#ifdef _LINUX
	xw::Rect winstat;
#else
	WIN_STATUS 	winstat;
#endif
	point 	root_pos;
	WORD 	wNum;
	int		ec;
	int 	i,nPC = 0;
	PPANEL_RUN_WINDOW pprwGlobal;

	//タッチＯＮ／ＯＦＦのメッセージ以外は、処理しない
	if ( wtype != WIN_MSG_BUTTON_DOWN && wtype != WIN_MSG_BUTTON_UP ) {
		return (0);
	}
	/*todo 1. [NSV710] 2007.12.26*/
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞONなら処理終了*/
	if (0 < PNLGetTouchCtrlFlg(pprgGlobalData)) {
		return (0);
	}
//====================================================
// [NSV3 Porting] Move window double tap and drag tap 
//====================================================
#ifdef _LINUX
	XX = (GFX_POS)LOWORD(lParam2);
	YY = (GFX_POS)HIWORD(lParam2);
#else /*_LINUX*/
	XX = (GFX_POS)LOWORD(lParam);		//[NSV3 Porting]: for drag and move popup
	YY = (GFX_POS)HIWORD(lParam);
#endif /*_LINUX*/
	root_pos.X  = (GFX_POS)LOWORD(lParam2);
	root_pos.Y  = (GFX_POS)HIWORD(lParam2);
	for(i=0;i<wincmn->getchild_cnt();i++){
		if( pprgGlobalData->getchildrunwindow(i) &&
		    pprgGlobalData->getchildrunwindow(i)->getwnd() == hWnd) {	// 該当ウィンドウが見つかった場合
			pprwGlobal = pprgGlobalData->getchildrunwindow(i);			// 該当PPRWGLOBAL構造体のﾎﾟｲﾝﾀを取得
			break;
		}
	}

	if(i >= wincmn->getchild_cnt()){							// 対象画面見つからず
		TRACE2(("PopupWindowCtrl() このケースない？:%d(i)>%d(wincmn->getchild_cnt()) max:%d?\n",i,
						wincmn->getchild_cnt(),pprgGlobalData->getmaxopen()));
		return (-1);
	}

	/*------------------------------------------------------------------------------
	/// タイトルバーのタッチ確認処理
	/// (ポップアップ画面のみ)
	--------------------------------------------------------------------------------*/
	if( (ec=DragWindowTitleBar(hWnd ,wtype,	lParam, lParam2, pprwGlobal)) != 0 ) {
		return (ec);								// ﾀｲﾄﾙﾊﾞｰを操作したor処理中断
	}

	/*------------------------------------------------------------------------------
	/// ポップアップ画面移動状態中から次にタッチされたところへ画面を移動させる処理
	/// (ｺﾏﾝﾄﾞﾎﾞﾀﾝ制御：自ﾎﾟｯﾌﾟｱｯﾌﾟ画面を移動 - IPSSPnlCommandButton()でｾｯﾄ)
	--------------------------------------------------------------------------------*/
	if(pprgGlobalData->getmovewindow()){			// ポップアップ画面移動中状態
		if(wtype == WIN_MSG_BUTTON_UP){
			wincmn->setnCmdTouchCnt( (wincmn->getnCmdTouchCnt()-1) );		// ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動時ﾀｯﾁｶｳﾝﾄ減算
			if ( wincmn->getnCmdTouchCnt() <= 0 ){							// ﾀｯﾁｶｳﾝﾄが0となった時点で画面移動
				wincmn->setnCmdTouchCnt( 0 );
				/// ﾍﾞｰｽｳｨﾝﾄﾞｳからMSGBOXがはみ出さないように仕様変更
#ifdef _LINUX
				pprgGlobalData->getmovewindow()->win.GetRect(winstat);
#else
				win_get_win_status(&winstat, pprgGlobalData->getmovewindow()->win);
#endif
				if ( (root_pos.X+winstat.width) > (GetSystemMetrics(SM_CXSCREEN)) ) {
					XX = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-winstat.width);
					/* 2001.06.30 座標がﾏｲﾅｽになった場合、0原点にする */
					if (XX < 0 ) XX = 0;
				}
				if ( (root_pos.Y+winstat.height) > (GetSystemMetrics(SM_CYSCREEN)) ) {
					YY = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-winstat.height);
					/* 2001.06.30 座標がﾏｲﾅｽになった場合、0原点にする */
					if (YY < 0 ) YY = 0;
				}
				/// ﾎﾟｯﾌﾟｱｯﾌﾟ画面を移動する
#ifdef _LINUX
				pprgGlobalData->getmovewindow()->win.MoveWindow(XX, YY);
#else
				win_move_win(pprgGlobalData->getmovewindow()->win, XX, YY);
#endif

				/// 移動した座標をSWへの通知処理
				for (nPopNo =1; nPopNo < pprgGlobalData->getmaxopen(); nPopNo++) {
					if(pprgGlobalData->getchildrunwindow(nPopNo) &&
					   (pprgGlobalData->getchildrunwindow(nPopNo)->getwnd() == pprgGlobalData->getmovewindow())) {
						break;				/* 通知するポップアップの窓を検索し発見	*/
					}
				}
				if (nPopNo < pprgGlobalData->getmaxopen()) {
					switch (nPopNo) {
					case 1:
						nAdrsX = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X;
						nAdrsY = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y;
						break;
					case 2:
						nAdrsX = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X;
						nAdrsY = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y;
						break;
					case 3:
						nAdrsX = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X;
						nAdrsY = PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y;
						break;
					}
// 2004-04-27	$SWのBCD／バイナリ対応
#ifndef _LINUX
					wNum = root_pos.X;
#else
					wNum = XX;		//[NSV3 Porting]: for drag and move popup
#endif
					PNLCnvSWBcdBin(pprgGlobalData, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
					PNLSetCWWord(pprgGlobalData, nAdrsX, wNum, nPC);
#ifndef _LINUX
					wNum = root_pos.Y;
#else
					wNum = YY;		//[NSV3 Porting]: for drag and move popup
#endif
					PNLCnvSWBcdBin(pprgGlobalData, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
					PNLSetCWWord(pprgGlobalData, nAdrsY, wNum, nPC);
				}
				pprgGlobalData->setmovewindow(NULL);	// 移動中フラグリセット
				if( wincmn->getfTouchSound()) {			// ﾀｯﾁを鳴らす設定かどうか
					wincmn->setwParam(1);				// wParam=1
					MessageBeep(MB_ICONASTERISK);		// ﾀｯﾁONを鳴らす
				}
				/// NSV6:ON残り対策 ﾀｯﾁOFF時ﾓｰﾄﾞﾚｽ画面なら下の画面に対してOFF通知を行う
				PNLOFFEventCheck(hWnd, WIN_MSG_BUTTON_UP,lParam,lParam2, pprgGlobalData);
				return (2);
			}
		} else if(wtype == WIN_MSG_BUTTON_DOWN) {
			wincmn->setnCmdTouchCnt( (wincmn->getnCmdTouchCnt()+1) );		// ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動時ﾀｯﾁｶｳﾝﾄ加算
			return (2);
		}
	}
	/*------------------------------------------------------------------------------
	/// メッセージボックス移動状態中から次にタッチされたところへ画面を移動させる処理
	/// (ここでの処理は、MSGBOX矩形範囲外の箇所をタッチし移動する場合）
	--------------------------------------------------------------------------------*/
	if(wincmn->gethWnd4MoveMsgBox()){	// 00.10.2 K.Konomi MsgBoxの移動
		if(wtype == WIN_MSG_BUTTON_UP){
			wincmn->setnMsgTouchCnt( (wincmn->getnMsgTouchCnt()-1) );	// MSBBOX移動時ﾀｯﾁｶｳﾝﾄ減算
			if ( wincmn->getnMsgTouchCnt() <= 0 ){						// ﾀｯﾁｶｳﾝﾄが0となった時点で画面移動
				wincmn->setnMsgTouchCnt( 0 );

				/* 2001.06.29 S.Nakata ------------------------------------
				/// ﾍﾞｰｽｳｨﾝﾄﾞｳからMSGBOXがはみ出さないように仕様変更
				------------------------------------------------------------*/
				/* Window情報取得 */
				/// ﾍﾞｰｽｳｨﾝﾄﾞｳからMSGBOXがはみ出さないように仕様変更
#ifdef _LINUX
				//=================================
				// [NSV3 Porting] Resolved Planio issue 594
				// If PT corners are touched while user popup or error popup is displayed
				// the system menu doesnot displayed, to avoid this checked corner touch and set
				// hWnd4MoveMsgBox to NULL and return. and also checked if hWnd4MoveMsgBox is NULL or not based on
				// the condition we return from the function
				//=================================
				if(GetCornersTouched(XX, YY)!=-1){
					wincmn->sethWnd4MoveMsgBox(NULL);
					return;
				}

				if(wincmn->gethWnd4MoveMsgBox() == NULL){
					return;
				}
				
				wincmn->gethWnd4MoveMsgBox()->win.GetRect(winstat);
#else
				win_get_win_status(&winstat, wincmn->gethWnd4MoveMsgBox()->win);
#endif
				if( (root_pos.X+winstat.width) > GetSystemMetrics(SM_CXSCREEN) ) {
					XX = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-winstat.width);
					/* 2001.06.30 座標がﾏｲﾅｽになった場合、0原点にする */
					if (XX < 0 ) XX = 0;
				}
				if( (root_pos.Y+winstat.height) > GetSystemMetrics(SM_CYSCREEN) ) {
					YY = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-winstat.height);
					/* 2001.06.30 座標がﾏｲﾅｽになった場合、0原点にする */
					if (YY < 0 ) YY = 0;
				}
				/// MSGBOXを移動する
#ifdef _LINUX
				wincmn->gethWnd4MoveMsgBox()->win.MoveWindow(XX, YY);
#else
				win_move_win(wincmn->gethWnd4MoveMsgBox()->win, XX,YY);
#endif
				wincmn->sethWnd4MoveMsgBox(NULL);			// 移動中フラグリセット
				if( wincmn->getfTouchSound() && !wincmn->getnNowErrorBeep()) {	// ﾀｯﾁを鳴らす設定かどうか
					wincmn->setwParam(1);					// wParam=1
					MessageBeep(MB_ICONASTERISK);			// ﾀｯﾁONを鳴らす
				}
			}
			/// NSV6:ON残り対策 ﾀｯﾁOFF時ﾓｰﾄﾞﾚｽ画面なら下の画面に対してOFF通知を行う
			PNLOFFEventCheck(hWnd, WIN_MSG_BUTTON_UP,lParam,lParam2, pprgGlobalData);
			return(2);
		} else if(wtype == WIN_MSG_BUTTON_DOWN) {
			wincmn->setnMsgTouchCnt( (wincmn->getnMsgTouchCnt()+1) );		// MSGBOX移動時ﾀｯﾁｶｳﾝﾄ加算
			return(2);
		}
	}
	return (0);
}

/**
 * モーダルに設定されたポップアップ画面に対して制御を行う関数です \n
 * 対象画面：モーダルポップアップ画面、システムテンキー、メッセージボックス\n
 * システムダイアログの制御を行う。
 * @param HWND hWnd \n
 * 			I: 対象ウィンドウ・ハンドル \n
 * @param WIN_MSG_TYPE wtype \n
 * 			I: メッセージ・タイプ(WIN_MSG_BUTTON_DOWN/WIN_MSG_BUTTON_UPのみ処理する) \n
 * @param LPARAM lParam \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標) \n
 * @param LPARAM lParam2 \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標：ベース画面からの相対座標)  \n
 *
 * @return int  0 : 無処理
 *		        1 : 正常終了⇒呼び出し元処理継続可
 *		        2 : 正常終了⇒呼び出し元処理継続不可（処理中断）
 *		       -1 : 異常終了⇒呼び出し元処理継続不可（処理中断）
 *
 * @see PNLChildWndProc()
 * @todo 1. 2003.12.05 APT02-091不具合対策(ﾓｰﾄﾞﾚｽ画面のON/OFF押下中にﾓｰﾀﾞﾙ画面を押下しﾓｰﾀﾞﾙ画面を前面に移動する場合)
 * @todo 2. 2004.02.17 APT01-181不具合対策(No5777)確認ﾀﾞｲｱﾛｸﾞ操作でON残りする対策
 * @todo 3. 2004.04.07 XﾎﾞﾀﾝでPopUp画面CLOSE時、ｲﾍﾞﾝﾄﾌﾗｸﾞ初期化しておくように修正
 * @note Ver6ON残り対策用に追加する。
 *
 */
int	ModalWindowCtrl(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2)
{
	int 	i,j;
	bool	bFound;
	int 	nModalCnt;
	point	win_pos;
#ifdef _LINUX
	xw::Rect winstat;
#else
	WIN_STATUS 	winstat;
#endif
	PPANEL_RUN_WINDOW pprwGlobal;

	win_pos.X = (GFX_POS)LOWORD(lParam);
	win_pos.Y = (GFX_POS)HIWORD(lParam);
	/*------------------------------------------------------------------------------
	/// 事前検査
	--------------------------------------------------------------------------------*/
	//タッチＯＮ／ＯＦＦのメッセージ以外は、処理しない
	if ( wtype != WIN_MSG_BUTTON_DOWN && wtype != WIN_MSG_BUTTON_UP ) {
		return (0);
	}
	// 00.9,21 K.Konomi Page Changeの多重要求のロック(Page changeのメッセージをMainが受け取るまでイベントは捨てる)
	if( wincmn->getPageChangePostedFlag() && wtype == WIN_MSG_BUTTON_DOWN) {
		TRACE2(("ModalWindowCtrl 画面切替中は、タッチ押下イベントを捨てる\n"));
		return(2);				// 画面切替中は、タッチ押下イベントを捨てる
	}
	// 00.11.2 K.Konomi Password入力中OKからMsgBoxが表示されるまでの間は入力は無視
	if(wincmn->getnDlgFlag() == IN_DIALOG_FUNCTION){
		TRACE2(("ModalWindowCtrl Password入力中OKからMsgBoxが表示されるまでの間は入力は無視\n"));
		return(2);
	}
	// ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動制御中なら、ﾓｰﾀﾞﾙ制御不必要
	if ( wincmn->getnDragOn() ) {			// 移動中⇒指定位置へ
		return (0);
	}
	if( (pprgGlobalData->getmovewindow()) ||	// コマンドボタンによるポップアップ画面移動中状態
		(wincmn->gethWnd4MoveMsgBox()) ){		// 00.10.2 K.Konomi MsgBoxの移動
		return (0);
	}

	for(i=0;i<wincmn->getchild_cnt();i++){
		if( pprgGlobalData->getchildrunwindow(i) &&
		    pprgGlobalData->getchildrunwindow(i)->getwnd() == hWnd) {// 該当ウィンドウが見つかった場合
			pprwGlobal = pprgGlobalData->getchildrunwindow(i);		// 該当PPRWGLOBAL構造体のﾎﾟｲﾝﾀを取得
			break;
		}
	}
	if( i >= wincmn->getchild_cnt() ){							// 対象画面見つからず
		TRACE2(("ModalWindowCtrl このケースない？:%d(i)>%d(wincmn->getchild_cnt()) max:%d?\n",i,
				wincmn->getchild_cnt(),pprgGlobalData->getmaxopen()));
		return (-1);
	}
	/// todo 2. OFFｲﾍﾞﾝﾄ処理がある場合は、ONｲﾍﾞﾝﾄ処理しない
	/// 確認ﾀﾞｲｱﾛｸﾞ後にOFF処理する場合の対策
	if( wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus != WINDISP_ON ) {
		if( (wtype==WIN_MSG_BUTTON_DOWN) && (wincmn->getuiEventChkTbl(0)&TOUCH_ON_EVENT_POST) ){
			return(2);					// ﾀｯﾁON処理中は、ﾀｲｯﾁON処理しない
		}
	}
	/*-------------------------------------------------------------------------------------------
	///  ポップアップメニュー制御
	---------------------------------------------------------------------------------------------*/
	bFound = FALSE;
	for(j=POP_MENU_NO;j<MSG_WIN_NO+MAX_MSG_WIN;j++){
		if(wincmn->getChild_Dataaddr(j)->child_hwnd == hWnd){
			bFound = TRUE;					// ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰorｼｽﾃﾑﾀﾞｲｱﾛｸﾞへのﾒｯｾｰｼﾞ処理中
			break;
		}
	}
	if(!bFound){							// hWndがsystem modalではない
		/*  ﾒｯｾｰｼﾞBOX、PopUpﾒﾆｭｰ､ﾀﾞｲｱﾛｸﾞ(system modal window)表示時、他の画面を触れないようにする */
		for(j=POP_MENU_NO;j<MSG_WIN_NO+MAX_MSG_WIN;j++){
			if( wincmn->getChild_Dataaddr(j)->nstatus == WINDISP_ON){
				bFound = TRUE;	// system modal画面が開いている
				break;
			}
		}
		if(bFound){					// system modal画面が開いている時
		    if( wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus == WINDISP_ON &&
				wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd == hWnd) {
				// 処理中画面がﾊﾟｽﾜｰﾄﾞ入力時のテンキーダイアログはﾌｫｰｶｽを当てる
				;
			} else if(wincmn->getChild_Dataaddr(POP_MENU_NO)->nstatus == WINDISP_ON){
				// ポップアップメニュー表示中制御
				// (popup menu以外の位置をタッチした時はmenuを閉じる)
				if(wtype == WIN_MSG_BUTTON_UP){
					/* NS15用処理 */
					/* タッチカウントが0の場合はポップアップメニューを開いた直後のため、 */
					/* タッチカウントの減算は行わず、タッチカウントを1にする。 */
					if( IPSSIsAnalogTouchPanel() && ( wincmn->getnMenuTouchCnt() == 0 ) ) {
						wincmn->setnMenuTouchCnt( 1 );
					}
					else {
						// ﾀｯﾁ押下時、ﾀｯﾁｶｳﾝﾄ加算
						wincmn->setnMenuTouchCnt((wincmn->getnMenuTouchCnt()-1));
						if(wincmn->getnMenuTouchCnt() <= 0 ) {
							wincmn->setnMenuTouchCnt(0);
							rect rOrg;
							point pt;
							set_rect(&rOrg,win_pos.X-32,win_pos.Y-32,win_pos.X+32,win_pos.Y+32);
							pt.X = wincmn->getuiEventChkTbl(1); pt.Y = wincmn->getuiEventChkTbl(2);
							if(point_in_rect(&pt,&rOrg) != 1){
								if( wincmn->getfTouchSound()) {		// ﾀｯﾁON鳴らすかどうか
									wincmn->setwParam(1);			// wParam1=1
									MessageBeep(MB_ICONASTERISK);	// ﾀｯﾁON鳴らす
								}
								PostMessage(wincmn->getChild_Dataaddr(POP_MENU_NO)->child_hwnd,WM_CLOSE,0,0);
								/// todo 3. Xボタン押下でﾎﾟｯﾌﾟｱｯﾌﾟCLOSEするとき、以下のﾌﾗｸﾞをﾘｾｯﾄしていなかったためｸﾘｱする
								/* APT04-053:ONｲﾍﾞﾝﾄ終了時にｸﾘｱするのでPOST時はここではｸﾘｱ禁止 */
								if( (wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST) == 0 ){
									wincmn->setuiEventChkTbl(0, 0);
								}
								for(i=0;i<pprgGlobalData->getmaxopen();i++) {
									if(pprgGlobalData->getchildrunwindow(i)) {
										PNLEventClearCheck(pprgGlobalData->getchildrunwindow(i)->getwnd(),
																pprgGlobalData, pprgGlobalData->getchildrunwindow(i), 2 );
									}
								}
							}
							else {
								/* NS15の場合はポップアップメニュー外の場合、 */
								/* タッチカウントを戻す。 */
								if( IPSSIsAnalogTouchPanel() ) {
									wincmn->setnMenuTouchCnt( 1 );
								}
							}
						}
					}
				}else {
					/* NS15の場合イベントの発生が別機種と異なるため、タッチカウントが */
					/* うまくカウントできない。そのためカウント処理を別の箇所に移動するため、 */
					/* ここではカウント処理を行わない。 */
					if( IPSSIsAnalogTouchPanel() ) {
						// NOP
					}
					else {
						// ﾀｯﾁ押下時、ﾀｯﾁｶｳﾝﾄ加算
						wincmn->setnMenuTouchCnt((wincmn->getnMenuTouchCnt()+1));
					}
				}
				return(2);
			} else {
				// MsgBox,System Dialogが開いているのでそれ以外の位置でのｲﾍﾞﾝﾄは無視する
			 	return(2);
			}
		}
	}

	/*-------------------------------------------------------------------------------------------
	///  モーダルウィンドウ制御
	---------------------------------------------------------------------------------------------*/
	if( pprwGlobal->getrunglobal()->getmodalwindow() != NULL &&
		pprwGlobal->getrunglobal()->getmodalwindow() != hWnd){
		// 自分以外がモーダルの時
//====================================================
// [NSV3 Porting] clearing mouse move touch flags
//====================================================
#ifdef _LINUX
				PNLClearPartTouchCheckFlag(pprwGlobal);
#endif/*_LINUX*/
		return (2);
	}

	if( pprgGlobalData->getmodalwindow() ) {
		if(pprgGlobalData->getmodalwindow() != hWnd){		// hWndはmodal window handleではない
			for(j = 1; j < pprgGlobalData->getmaxopen(); j++){
				if( pprgGlobalData->getchildrunwindow(j) && pprgGlobalData->getchildrunwindow(j)->getwnd() == pprgGlobalData->getmodalwindow()){
					if(!pprgGlobalData->getchildrunwindow(j)->getpfgpage()->nModeless){
						SetForegroundWindow(pprgGlobalData->getmodalwindow());	// 00.9.8 K.Konomi modal windowは最前面へ
						return(2);		// いまのtop windowはmodalのためイベントは捨てる
					} else
						break;			// いまのtop windowはmodelessのため選択されたwindowの入力は許可する
				}
			}
			if(j >= pprgGlobalData->getmaxopen()){
				TRACE2(("ModalWindowCtrl このケースない？(2):%d(i)>%d(wincmn->getchild_cnt()) max:%d?\n",i,
						wincmn->getchild_cnt(),pprgGlobalData->getmaxopen()));
			 	return(-1);				// 見つからないため、異常で抜ける
			}
			if(i > 0){	// popupの位置が選ばれていれば自分を表にする
				SetForegroundWindow(hWnd);
				if(!pprwGlobal->getpfgpage()->nModeless) {	// 自分はmodalのためハンドルをセットしておく
					pprgGlobalData->setmodalwindow(hWnd);
				}
			}
		}
	} else { /* 最前面にあるウィンドウを変更する処理追加 2000.08.06 */

#ifdef _LINUX
		hWnd->win.GetRect(winstat);
#else
		win_get_win_status(&winstat, hWnd->win);
#endif
		if ( !hWnd->win.GetBackSibling().IsNull() )
		{
			// 00.9.4 K.Konomi Tenkey dialogが後ろに移動するのを防ぐ
			// 00.9.8 K.Konomi 複数MsgBox対応
			bFound = FALSE;
			for(j=TKEY_WIN_NO;j<MSG_WIN_NO+MAX_MSG_WIN;j++){
				if(wincmn->getChild_Dataaddr(j)->child_hwnd){
					bFound = TRUE;	// テンキーやsystem modal画面がある
					break;
				}
			}
			if(bFound){// テンキーやsystem modal画面が開いているので
				SetForegroundWindow(wincmn->getChild_Dataaddr(j)->child_hwnd);	// テンキーやsystem modal画面を表にする
			} else {	// modal windowがいないので自分を表にする
				/* todo 9.[NSV810] */
				/* 最前面画面が切り替わるので一度ファンクションキーのON状態をクリアする。 */
				PNLFunctionKeyClearEvent( pprgGlobalData );

				SetForegroundWindow(hWnd);
				if(i > 0 && !pprwGlobal->getpfgpage()->nModeless){	// 自分はmodal popupのためハンドルをセットしておく
					pprgGlobalData->setmodalwindow(hWnd);
					/// todo 1.ﾓｰﾀﾞﾙﾎﾟｯﾌﾟｱｯﾌﾟ画面前面に表示する時、すべての画面に対して強制OFF通知処理実施
					PNLEventClearCheck(hWnd, pprgGlobalData, pprwGlobal, 0 );
				}
			}
		}

	}
	return (0);
}

int Set1CycleFlags( short nport, BOOL bFlag )		//[NSV3 Porting]: dummy function
{
	return 0;
}
