// ============================================================================
// @(h) KEYENTER.cpp

//	
//	キー入力処理・入力文字列の確定
//	

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define LOCAL_WRITE_GO		10		// Local device の書き込みが必要

#ifdef _LINUX /* 表でのフォーカス移動対策 2000.08.03 */
extern COMMON_DATA *wincmn;
#endif /*OS9000*/

/////////////////////////////////////////////////////////////////////////////
/**
* 数値・文字列入力の終了処理\n
* NSV6:ﾃﾝﾎﾟﾗﾘ入力中の場合は入力終了を設定する
* @param PPANEL_RUN_WINDOW	I:pprwGlobal	ウィンドウ別共有情報
* @param int				I:nMode			入力決定方法 \n
*											CANCEL_EVENT  :	入力をキャンセル \n
*											CANCEL_EVENT1 :	入力中文字列キャンセル \n
*											CANCEL_EVENT2 :	CANCEL_EVENT1で元の表示で書き直し \n
*											CANCEL_EVENT3 :	CANCEL_EVENTで元の表示で書き直し \n
*											CANCEL_EVENT4 :	CANCEL_EVENTで入力状態を続ける \n
*											WRITE_EVENT	  : 入力確定
* @return int  0 : 入力処理キャンセル \n
*		       1 : 入力確定 \n
*			  -1 : 入力中文字列をキャンセル
* @todo 1. 2004.04.16 [市場不具合対応No???]ON通知をキャンセルされる不具合修正
* @todo 2. 2005.06.24 [V624]V620見直し評価中に発見不具合修正(入力中に通信ｴﾗｰが発生しｼｽﾃﾑﾒﾆｭｰ強制切替時、pprw開放される)
* @todo 3.	2008.07.17 [NSV810] NS15画面切換性能改善対応
*/
int WINAPI PNLStringEnter(PPANEL_RUN_WINDOW pprwGlobal, int nMode)
{
	PPANEL_DATA ppdOrg;
	point ptMouse = {0};
	int i,nNext;
	long lRet;
	PANEL_USER_DLL pudData;
	AGSWINDOW_SYS *agsGS = NULL;
	int iRet=0;
	PROJECT_FILE *pprjfileData;
	PPANEL_RUN_GLOBAL pprgGlobal = pprwGlobal->getrunglobal();
	pprjfileData = pprgGlobal->getprojectdata();
	long lAdrCB = pprjfileData->pnlSystem.lCB;
	int nPC = 0;
	BOOL bDispInputArea = TRUE;
	BOOL bContinue = FALSE;
	PANEL_DATA PartsDmy;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal->setrunwindow(pprwGlobal);
#ifdef _LINUX
	short x = 0;	/* NS_V11-116関連 2001.06.13 */
	short y = 0;
#endif

	//	カーソルモードのときは、書き込み実施のため
	ppdOrg = pprwGlobal->getcursor();
	if( ppdOrg == NULL ) {
		return 0;
	}

	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
	pudData.setpFrame(pprwGlobal->getframepointer());
	pudData.setpdTable(pprwGlobal->gettable());	// 2000.2.13
	pudData.setcellX(pprwGlobal->getcellx());
	pudData.setcellY(pprwGlobal->getcelly());
	pudData.setwnd(pprwGlobal->getwnd());

	/* NSV6:続き有りの場合の処理を追加 */
	if( nMode == CANCEL_EVENT4 ){
		bContinue = TRUE;
	}

	if( (nMode == CANCEL_EVENT2) || (nMode == CANCEL_EVENT4) ){
			bDispInputArea = FALSE;
		nMode = CANCEL_EVENT1;
	}
	if(nMode == CANCEL_EVENT3){
		bDispInputArea = FALSE;
		nMode = CANCEL_EVENT;
	}
	i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
	lRet = 0;
	if(nMode==WRITE_EVENT || nMode==CANCEL_EVENT1){
		if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnEvent != NULL ){
			pprwGlobal->getrunglobal()->setlockpagechange(TRUE);		// 数値入力などのEND処理が終わるまではCWによるページ替えは待たせる
			pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnEvent(&pudData, 
				(nMode==WRITE_EVENT)? IPPI_EVENT_INPUT_END:IPPI_EVENT_INPUT_CANCEL , NULL, &lRet);
			pprwGlobal->getrunglobal()->setlockpagechange(FALSE);
			if(lRet == -1){
				if(pprwGlobal->getrunglobal()->getcursormode() ==1 || pprwGlobal->getcursor()->nInputMode==1){
					// lRet <0 = error カーソルモードなら再度入力する lRet=0 canceled lRet=1 write OK
					pprwGlobal->setoninput(1);
					pprwGlobal->getcursor()->nInput = 1;       //  1:入力中(ラン)
					return -1;		// range error
				} else {
					nMode = CANCEL_EVENT;	// 入力はおしまい
				}
				/* NS_V40DB_5225 上下限異常の時にｼｽﾃﾑｷｰを強制終了する 2003.02.27 T.Shimizu */
				if( wincmn->gethWndEnter() ){
					if( wincmn->gethWndEnter()->nAct == TKEY_WIN_NO ){
						PostMessage(wincmn->gethWndEnter(),WM_CLOSE,NULL,NULL);
					}
				}
			}
			if(lRet == LOCAL_WRITE_GO) iRet=1;
			// [Ver5.0ﾌｫｰｶｽ改善]文字列入力は、lRet=1で返すため成功条件追加
			if(lRet == 1) iRet=1;
		}
	}
#ifdef _LINUX
	// 00.9.10 K.Konomi 入力エラーのMsgBoxから戻った時はButton upをここからpostする
	/// todo 1. 2004.04.16 ON通知がキャンセルされる不具合があり、条件追加
	if(nMode==WRITE_EVENT && wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST){
		if(pprwGlobal->getwnd() == wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd ||
			pprwGlobal->getwnd() == wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd ||
			pprwGlobal->getwnd() == wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd){
			// 00.9.30 K.Konomi system dlgの時はPostしない
			;
		} else {
			///printf("PNLStringEnter getuiEventChkTbl(%d,%d,%d)\n",wincmn->getuiEventChkTbl(0),wincmn->getuiEventChkTbl(1),wincmn->getuiEventChkTbl(2));
			/// [APT04-113] 2008/02/28 修正するには以下の初期化を処理完了後に移動
			///			wincmn->setuiEventChkTbl(0, 0);
			int j;
			for(j=0;j<MSG_WIN_NO;j++){
				if(wincmn->getChild_Dataaddr(j)->child_hwnd == (HWND)wincmn->getuiEventChkTbl(3)){
					TRACE3(("post up2 %d[%d:%d]\n",
							j, wincmn->getuiEventChkTbl(1),
							wincmn->getuiEventChkTbl(2)));
					if(wincmn->getuiEventChkTbl(1)==0xffff && wincmn->getuiEventChkTbl(2)==0xffff){
						// 数値ダイアログを強制的に閉じる
						PostMessage((HWND)wincmn->getuiEventChkTbl(3),WM_CLOSE,NULL,NULL);
					} else {
/* APT02-006 PostMessageの場合、連打によりOFFイベントが別のONイベントの後になるため */
/* SendMessageに置き換えてWM_LBUTTON_UPを発行する 2002.05.27 T.Shimizu              */
						SendMessage((HWND)wincmn->getuiEventChkTbl(3),WM_LBUTTONUP,MK_LBUTTON,
								(wincmn->getuiEventChkTbl(2) << 16)+wincmn->getuiEventChkTbl(1) | 0x80000000);
					}
					break;
				}
			}
			/// [APT04-113] 2008/02/28 修正するには初期化を処理完了後に移動
			wincmn->setuiEventChkTbl(0, 0);
		}
	}
#endif

	PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INPUT,0, nPC);	// 入力終了
	//カーソルモード選択可
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_CURSOR_MODE,MF_ENABLED);

	/* NSV6:ﾃﾝﾎﾟﾗﾘ入力中の場合は終了要求をセットする */
	/*      （初期処理中は終了処理を行わない）       */
#ifdef _LINUX
	if( pprgGlobal->get_nTmpChange() != TMPCHG_INIT ){
		if( (nMode == WRITE_EVENT)  ||
			(nMode == CANCEL_EVENT) ||
			(nMode == CANCEL_EVENT1 && lRet==0 && bContinue==FALSE) ){
			if( pprgGlobal->get_nModeTemp( TMPTYPE_INPUT ) ){
				pprgGlobal->set_nModeTemp( TMPTYPE_INPUT, TMPIN_CALCEL );
			}
			if( pprgGlobal->get_nModeTemp( TMPTYPE_MAX ) ){
				pprgGlobal->set_nModeTemp( TMPTYPE_MAX,   TMPIN_CALCEL );
			}
			if( pprgGlobal->get_nModeTemp( TMPTYPE_MIN ) ){
				pprgGlobal->set_nModeTemp( TMPTYPE_MIN,   TMPIN_CALCEL );
			}
			pprgGlobal->set_nTmpChange( TMPCHG_END );
		}
	}
#else
	if( pprgGlobal->nTmpChange != TMPCHG_INIT ){
		if( (nMode == WRITE_EVENT)  ||
			(nMode == CANCEL_EVENT) ||
			(nMode == CANCEL_EVENT1 && lRet==0 && bContinue==FALSE) ){
			if( pprgGlobal->nModeInput ){
				pprgGlobal->nModeInput = TMPIN_CALCEL;
			}
			if( pprgGlobal->nModeMax ){
				pprgGlobal->nModeMax   = TMPIN_CALCEL;
			}
			if( pprgGlobal->nModeMin ){
				pprgGlobal->nModeMin   = TMPIN_CALCEL;
			}
			pprgGlobal->nTmpChange = TMPCHG_END;
		}
	}
#endif

	if(nMode == CANCEL_EVENT1 && lRet==0 || nMode == CANCEL_EVENT) {
		ppdOrg->nCursor = 0;
		ppdOrg->nInput = 0;
		pprwGlobal->setoninput(0);
// APT20-479 データブロックでその他の入力方法の時ＣＡＮコマンドで入力モードが残る件の対策
//		2002.03.19 add by S.Nakata
		CHAR szPartsName[MAX_PARTSDLL_NAME+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,-1, (LPSTR)szPartsName, MAX_PARTSDLL_NAME*2, NULL, NULL);
		if(nMode == CANCEL_EVENT &&
			strcmp(szPartsName,"DTBL")==0) {
			ppdOrg->nInputMode=0;
		}
	}
	if(nMode == WRITE_EVENT && pprwGlobal->getframepointer()){
		RECT rr;
		PNLGenRect2Rect(pprwGlobal->getframepointer(),&rr);
#ifdef _LINUX /* DB5730(NSV51) 2003.11.18 */
		agsGS = pprwGlobal->getgsGlobal();
		GsLockDctx( agsGS, 1, (short)rr.left, (short)rr.top, (short)(rr.right-rr.left+1), (short)(rr.bottom-rr.top+1) );
#endif
		PNLDispAllPage(pprwGlobal->getwnd(), pprwGlobal, DRAW_ALL,&rr);
#ifdef _LINUX /* DB5730(NSV51) */
		GsUnlockDctx( agsGS );
#endif
		bDispInputArea = FALSE;		// 00.7.29 frame内での数値書込み時はフレームが切り替わるかもしれないので再描画しない
	}
	if(bDispInputArea){
		// 下記操作変更は必要なし
		// 元の表示で描き直す 
		PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(), 
						   pprwGlobal->getframepointer(), pprwGlobal->gettable(), 
						   pprwGlobal->getcellx(), pprwGlobal->getcelly(),0);
		/// todo 2. 2005.06.24 入力中に通信ｴﾗｰが発生しｼｽﾃﾑﾒﾆｭｰ強制切替時、pprw開放される
		if( !pprgGlobal->ischildrunwindow(pprwGlobal) ) {
			return 0;		// pprwGlobalがなくなった場合、この後の処理継続できないため終了する。
		}
		PNLGetAgs(pprwGlobal);
		agsGS = pprwGlobal->getgsGlobal();

#ifdef _LINUX /* NS_V11-116関連 OFFスクリーン描画するように変更 2001.06.13 T.Shimizu */
		if ( pprwGlobal->getframepointer() ){
			x = pprwGlobal->getframepointer()->Xmin;
			y = pprwGlobal->getframepointer()->Ymin;
		}
		GsLockDctx( agsGS, 1, pprwGlobal->getcursor()->rBounds.Xmin+x, pprwGlobal->getcursor()->rBounds.Ymin+y,
					pprwGlobal->getcursor()->rBounds.Xmax-pprwGlobal->getcursor()->rBounds.Xmin,
					pprwGlobal->getcursor()->rBounds.Ymax-pprwGlobal->getcursor()->rBounds.Ymin );
		/* DB6024:ｷｰ入力終了後の再描画時に背景を描画するように修正(OFFｽｸﾘｰﾝ側残骸が表示されることがあるため) */
		PartsDmy.rBounds = pprwGlobal->getcursor()->rBounds;
		PNLDispBak( pprgGlobal->getmessagewindow(), agsGS, &PartsDmy,
					pprwGlobal, pprwGlobal->getframepointer() );
#endif
		/// todo 3. [NSV810]NS15画面切換性能改善：重なり情報を渡す
		PNLDispAllPageRect(pprwGlobal->getwnd(), pprwGlobal, agsGS,
						   &pprwGlobal->getcursor()->rBounds, pprwGlobal->getframepointer(), ppdOrg->pOverLapParts, 0);
#ifdef _LINUX /* NS_V11-116関連 OFFスクリーン描画するように変更 2001.06.13 T.Shimizu */
		GsUnlockDctx( agsGS );
#endif
	}

	if(nMode == CANCEL_EVENT1 && lRet==0 || nMode==CANCEL_EVENT){
		pprwGlobal->setoninput(0);
		pprwGlobal->setcursor(NULL);
		pprwGlobal->setcursorframe(NULL);
		return 0;
	}
	if(nMode == CANCEL_EVENT1 && !bDispInputArea) {	// 2000.2.13
		return 0;
	}
	// 表の中ならば次を捜す
	if (pprwGlobal->gettable() == NULL ) {
		return iRet;									//	表の内部でない
	}
	nNext = pprwGlobal->gettable()->pnlContents.ppnlTableUser->nNext;
	if (nNext == 0 )
		return iRet;									//	次検索禁止
#ifdef _LINUX /* 表でのフォーカス移動対策 2000.08.03 */
	if (nNext == 1 ) wincmn->setulNextCell(VK_RIGHT);
	else			 wincmn->setulNextCell(VK_DOWN);
	if(ppdOrg->nInputMode == 1){	// 00.12.5 K.Konomi 表で仮想キー入力以外のとき
		if (nNext == 1 )			// 仮想キー入力のときはWM_CLOSEのところで次を検索
			PNLCursorKeyDown(VK_RIGHT, pprwGlobal, NEXT_EVENT);
		else
			PNLCursorKeyDown(VK_DOWN, pprwGlobal, NEXT_EVENT);
		wincmn->setulNextCell(0);
	}
#else
	if (nNext == 1 )
		PNLCursorKeyDown(VK_RIGHT, pprwGlobal, NEXT_EVENT);
	else
		PNLCursorKeyDown(VK_DOWN, pprwGlobal, NEXT_EVENT);
#endif
	return iRet;
}
