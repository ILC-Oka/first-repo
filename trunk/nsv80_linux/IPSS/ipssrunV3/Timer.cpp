// ============================================================================
// @(h) TIMER.cpp		    ( '00.10.04 S.Nakamura )
// @(h) TIMER.cpp		    ( '00.09.10 S.Nakata )
// @(h) TIMER.cpp		    ( '00.09.08 S.Nakata )
// @(h) TIMER.cpp

//	
// @(s) タイマ処理
//  
// 修正履歴: 2001.07.30 T.Shimizu ビデオ制御のキャプチャ中フラグ監視処理追加
// 修正履歴: 2000.12.07 S.Nakata 転送画面へ移行時、ﾎﾟｯﾌﾟｱｯﾌﾟ画面等のｸﾛｰｽﾞする順番を守るように修正
// 修正履歴: 2000.12.05 S.Nakata 画面切り替え待機処理でSystemDialogCloseを呼び出す場合をｼｽﾃﾑﾒﾆｭｰ移行時に限定する
// 修正履歴: 2000.12.01 S.Nakata SystemDialogCloseを使用する場合pprgGlobalを一時待避する処理追加
// 修正履歴: 2000.11.28 S.Nakata SendMessageでWM_CLOSEを行うときpprgGlobalを一時待避する処理追加
// 修正履歴: 2000.11.22 T.Shimizu ｼｽﾃﾑﾒﾆｭｰ画面番号を$SW0に反映しないためのﾁｪｯｸを追加
// 修正履歴: 2000.10.28 T.Shimizu 画面ページ切替待ち時にMAIN同様のｼｽﾃﾑﾒﾆｭｰﾁｪｯｸを行うように変更
// 修正履歴: 2000.10.19 s.nakamura 通信エラー中もスクリーンセーバ解除が処理できるようスクリーンセーバ処理をForOmronSystemCheck()から分離
// 修正履歴: 2000.10.12 S.Nakata 異常ﾀﾞｲｱﾛｸﾞ表示中でも転送画面切替え監視を行う
// 修正履歴: 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知(履歴関係)
// 修正履歴: 2000.10.4 s.nakamura ここでの生存信号生成はを削除
// 修正履歴: 2000.10.4 s.nakamura 一定時間イベント無し信号機能を削除
// 修正履歴: 00/10/03 SWをBCDに変更
// 修正履歴: 00/09/08 一括処理の場合、すべてのポートが完全に受信完了後実行するように修正
// 修正履歴: 00/09/10 仮想キーで画面番号を入力した場合、切替ができない不具合修正
// 修正履歴: 00/09/19 $SW0でｼｽﾃﾑﾒﾆｭｰ番号指定の場合、全てのﾎﾟｯﾌﾟｱｯﾌﾟｳｨﾝﾄﾞｳを閉じるように修正
//	

#include "PerformanceTimer.h"

#include "IPSSCommonInclude.h"
#include "PnlDlog.h"
#include "pnltrend.h"		/* NSV6:データログの最大グループ数取得用 */
#include "PnlOpelog.h"/*[NSV720]2008.3.18*/
#include "nsconst.h"
#include "RCDLLH.h"
#include "C200com.h"

#ifdef NB_V1
//extern "C" int syncFRAM(int force);
extern "C" void FramSync_OnTimer(PPANEL_RUN_GLOBAL);
#endif
#ifdef	_LINUX
//#include <Video_API.h>	/* winemu内で指定済み */
#endif//_LINUX

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef CHK_STOP
VOID		Dm_MemTerm();
#endif

#ifndef	_LINUX
void PNLCheckCmStatus( PPANEL_RUN_WINDOW pprwGlobal );
#endif

int Chk1CycleFlags(void);

#ifndef ALARM_ON

#ifdef _LINUX
int		ForOmronSystemCheck(short nmode, PPANEL_RUN_GLOBAL pprgGlobal);
BOOL VLA_GetSBUpdateFlag( int nNo );

extern 	COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

PPANEL_RUN_WINDOW pprwPage;

// 2006.06.06	[NSV6266A]イビデン対応
extern SHORT 	WINAPI VLA_TR1001( VOID );

#endif//_LINUX

extern 	C200HCM_GLOBALS *pC200Hg;			/* C200H用ｸﾞﾛｰﾊﾞﾙ構造体			*/

/* function prototypes for BCD Conversion(see also ipssapi.cpp) 2000.10.4 s.nakamura */
short IPSSPNLConvBcd2BinShortForSW(WORD wBCD, short *psResult);
short IPSSPNLConvBin2BcdShortForSW(short sBIN, WORD *pwResult);
short IPSSChkScreenExist(short nNumber);

/* ======================================================================== */
/**
* $SBによるログ保存エラーチェックの説明\n
* システムメニュー内でログ保存終了した後のメッセージを表示する\n
* 本来、システムメニュー処理で実施すべき内容であるが、処理簡略化のため  \n
* IPSS内で実施とした。\n
* NSV5にて追加\n
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I/O:ラン共通構造体
*							(NS用共通構造体)
* @param int				nLogRet		I:ログ保存結果\n
*
* @return なし
*
* @see PNLCommTimerProc() 
*/
void  WINAPI PNLLogErrChk( PPANEL_RUN_GLOBAL pprgGlobal, int nLogRet )
{
	/* システムメニュー画面内のみ処理する */
	if ( pprgGlobal->getchildrunwindow(0)->getcrntpage() <  SYS_MENU_PAGE ||
		pprgGlobal->getchildrunwindow(0)->getcrntpage() >= SYS_MENU_POPUP_PAGE_TOP ){
		return;
	}

	/* 正常終了メッセージ表示 */
	if( nLogRet == 0 ){
		PNLFrameMessageID( pprgGlobal, IDS_MSG_LOGSAVE, MB_OK | MB_ICONINFORMATION, MB_ICONASTERISK );
	}
	/* $SB47がONした場合のメッセージ表示 */
	else if( nLogRet == -2 ){
		PNLFrameMessageID( pprgGlobal, IDS_MSG_LOGERROR, MB_OK | MB_ICONSTOP, MB_ICONASTERISK );
		PNLSetCB(pprgGlobal, (PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_LOG_ERR_OM), 0, 0);
	}
}


/* ======================================================================== */
/**
* PNLIsChangeBasePageの説明\n
* ベース画面切換可/不可の判定を行う
*　NT30/620とその他で判定条件が異なり、かつ条件が複雑なため、判定を関数化
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通構造体
* @param WORD				wScrNo		I:切換ようとしている画面番号
* @param WORD				wBefNo		I:前回切換した画面番号(NT30/620のみ使用)\n
* @param BOOL				bChangeFlg	I:システムメニュー切換可/不可フラグ\n
*
* @return	BOOL			TRUE	:切換可
*							FALSE	:切換不可
*
* @see PNLCommTimerProc()
*
* @note	2007.10.03 新規作成 \n
*/
static BOOL PNLIsChangeBasePage(PPANEL_RUN_GLOBAL pprgGlobal, WORD wScrNo, WORD wBefNo, BOOL bChangeFlg)
{
	BOOL	bRet = FALSE;

	if (NULL != pprgGlobal) {
		if (pprgGlobal->getntcompatible() == 1) {
			if (
				!(VLA_GetSBUpdateFlag(PANEL_SYSCB_PAGECHANGE))	&&
				(wScrNo != wBefNo)								&&
				(
				PNLChkChgSysPage(pprgGlobal, (short)pprgGlobal->getrunwindow()->getcrntpage(), CHG_SYSMENU_SW0) ||
				bChangeFlg
				)
				) {
				bRet = TRUE;
			}
		}
		else {
			if (
				(wScrNo != pprgGlobal->getrunwindow()->getcrntpage())	&&
				(
				PNLChkChgSysPage(pprgGlobal, (short)pprgGlobal->getrunwindow()->getcrntpage(), CHG_SYSMENU_SW0) ||
				bChangeFlg
				)
				) {
				bRet = TRUE;
			}
		}
	}
	return(bRet);
}

/* ======================================================================== */
/**
* PNLCommTimerProc（ＳＢ／ＳＷタイマー処理）の説明\n
* 100ms周期でSB/SWを監視し、必要に応じて処理を実行する\n
* ビデオキャプチャの終了の監視を行なう\n
* NSV6:$SB36によるﾃﾞｰﾀﾛｸﾞ保存処理時にｸﾞﾙｰﾌﾟ番号を指定できるように変更
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I/O:ラン共通構造体
* @param PPANEL_RUN_GLOBAL	wincmn		I/O:外部変数\n
*							(NS用共通構造体)
*
* @return なし
*
* @see MessageSignalProc()
* @todo 1. 2004.04.16 [市場不具合対応No???]ﾎﾟｯﾌﾟｱｯﾌﾟ画面表示時、通信ｴﾗｰが発生する場合がある不具合対応
* @todo 2. 2004.11.17 [NSV603C]通信性能改善対応
* @todo 3. 2005.12.01 [NSV660] 自動ﾛｸﾞｱｳﾄ監視処理を追加
* @todo 4. 2006.06.01 [NSV6266A]イビデン対応
* @todo 5. 2007.09.27 [NSV700]NT30にてPLCからの連続画面変更通知を取りこぼす件対応 \n
* @todo 6. 2008.08.23 [NSV810]画面切換時の描画は別ﾀｲﾏで行う（先書きを有効にするため） \n
* @todo 7. 2010.02.06 [NSV823B]文字列テーブル描画高速化 銘板切換時にコンテンツオフセット情報を読み直す
* @todo 8. 2010.10.27 [NSV850]NEXトラブルシュータ対応 $SW0のみイビデン対応と同様の動作をする
*
* @note	2004.04.26 NSV60 :BCD／BIN対応 \n
* 			2005.09.06 NSV6243A:$SW0でﾗﾀﾞｰﾓﾆﾀとPLCﾃﾞｰﾀﾄﾚｰｽに切り換えできるように変更 \n
* 			2005.12.02 [NSV660] ﾛｸﾞｱｳﾄ監視機能処理を組み込む。
*/
/* XXX */
DllExport void WINAPI PNLCommTimerProc(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	int nPC = 0;
	int iRet;
	WORD wLang;
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	PPANEL_RUN_WINDOW pprwGlobal;
	long lAdrsCB;
	long lAdrsCW;
	int rc;
	static int nEnter = 0;			//[NSV3 Porting]
	short	sNum  = 0;				/* BCD/BIN変換ワーク		*/
	WORD	wNum;					/* BCD/BIN変換ワーク		*/
	short	sRet;					/* 関数戻り値一時受け		*/
	short	sMaxNum;
	int		nLogRet;				/* $SBでのﾛｸﾞ保存結果       */
	short	nGroup;					/* ﾃﾞｰﾀﾛｸﾞのｸﾞﾙｰﾌﾟNo		*/
	
	static void  *pGlobal;			/* 00.11.28 add by Nakata 	*/

	//todo 5. 2007.09.27 >>
	static WORD nSetReadDataSave	 = 0xFFFF;	///<前回値
	//todo 5. 2007.09.27 <<

	/*[NSV720]2008.2.28 START*/
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_dloghead	= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	int					nCnt;

	char*				pmname			= PANEL_OPELOG_COMMON_DATA_NAME;// ﾕｰｻﾞ操作ﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	PPANEL_OPELOG_DATA	pData			= NULL;
	short				sTemp;
	/*[NSV720]2008.2.28 END*/
	
	pprjfileData = pprgGlobal->getprojectdata() ;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	if(pprwGlobal==NULL) return;
	pprgGlobal->setrunwindow(pprwGlobal);

#ifdef NB_V1
	//syncFRAM(0);  // force=0: dirty時のみ
	FramSync_OnTimer(pprgGlobal);
#endif

	// ----------------------------------------------------
	//	プロジェクトがロードされていれば通信(PCは0番)
	// ----------------------------------------------------
	if ( pprgGlobal->getprojectload() == 0 )
		return;
	
#ifdef _LINUX
		/*
		// ----------------------------------------------------
		/// 異常ﾀﾞｲｱﾛｸﾞ表示時でも、転送処理ができるように下から移動
		/// FGWとの同期をとるための監視を行う。
		/// リターン値が０以外は、処理無効
		// ----------------------------------------------------
	*/
	/* 00.12.06 add by Nakata Sendmessage後にpprgGlobal=NULLとなって	*/
	/* しまうので記憶しておく 											*/
	pGlobal = pprgGlobal;
	if( StartRunCheck( pprgGlobal ) ) {
		pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;/* 00.12.01 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
		/* 各種フラグを初期化する */
		pprgGlobal->setonerror(0);
		pprwGlobal->setontimer(0);
		nEnter = 0;
		return;
	}

	/* 00.12.06 add by Nakata Sendmessage後にpprgGlobal=NULLとなって	*/
	/* しまうので記憶しておく 											*/
	pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;

	// ----------------------------------------------------
	///	スクリーンセーバ処理
	///  通信エラー中もスクリーンセーバ解除が処理できるよう
	///  ForOmronSystemCheck()から分離
	// 00.10.19 s.nakamura 
	// ----------------------------------------------------
	if (CheckScreenSaver(pprgGlobal) != 0) {
		nEnter = 0;
		return;				/* スクリーンセーバの切り換え実施	*/
	}

	/// 2004.09.09(DB6360不具合対応):転送画面中は、SB/SW監視しない
	if( pprgGlobal->getpanelstatus() == TEN_RUN_FLAG ) {
		nEnter = 0;
		return;
	}

	/// todo 2. [NSV603C]１サイクルフラグが立たない間 or
	///                  画面切り換え後一回目の描画が完了していないならタイマ処理しない
	if( !Chk1CycleFlags() || !pprgGlobal->getcompletefirstdraw() ){
		return;
	}

	/// todo 2. [NSV603C]１サイクルフラグが立たない間処理しない
	/// [NSV660] ログアウト検査をココで行う。
	PNLLogoutCheck(pprgGlobal) ;

	// ----------------------------------------------------
	//	ビデオ関連処理 01.07.30 T.Shimizu
	//  ビデオキャプチャー終了を監視する
	//  $SB24によるキャプチャ処理を追加 2002.10.02
	// ----------------------------------------------------
	// ビデオキャプチャ中を監視
	if ( wincmn->getnVideoCapture() == 1 ){
		rc = video_cap_writeStatus();
		if ( rc != 0 ){
			wincmn->setnVideoCapture(0);				/* キャプチャー中フラグクリア */
			/* キャプチャ失敗 */
			if ( rc == 2 ){
				/* $SBで実行した場合は$SB47をON 2002.10.02 */
				if( wincmn->getnSysCaptureStat() == VDO_CAPDOING ){
					PNLSetCB(pprgGlobal, (PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_LOG_ERR_OM), 1, nPC);
				}
				/* コマンドボタンで実行した場合はエラーメッセージ表示 */
				else {
					PNLVideoError( pprgGlobal, IDS_VIDEO_CAP_ERR, 1 );
				}
			}
			wincmn->setnSysCaptureStat(VDO_CAPEND);	/* キャプチャ終了状態に変更 2002.10.02 */
			PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
		}
	}
#endif

	/* 2002.01.16 add by S.Nakata (品質改善対応) */
	if(	wincmn->getnWaitMsgbox() > 0 && wincmn->getnNowMsgBox() == 0 ) {
		/* 通信ｴﾗｰ発生時にMSGBOXが表示されていた場合CLOSEした後、				*/
		/* 通信異常を表示させるため完全にMSGBOXがCLOSEしたか監視し再度表示させる*/
		/* 仕組みを追加 														*/
		/* 本関数パラメータそのままメインにPostしておく */
		PostMessage(pprgGlobal->getframewindow(), WM_USER_MSGBOX, 
			wincmn->getnWaitMsgboxuParam(), wincmn->getnWaitMsgboxlParam());
		wincmn->setnWaitMsgbox(0);
		wincmn->setnWaitMsgboxuParam(0);
		wincmn->setnWaitMsgboxlParam(NULL);
	}
	
	/* 00/10/20 ここでは、共有ﾒﾓﾘへのｱｸｾｽのみなのでｴﾗｰが発生していても以下の処理を行っても影響なし */
#ifndef _LINUX
	// ----------------------------------------------------
	//	通信エラー中は処理しない
	// ----------------------------------------------------
	if ( pprgGlobal->getonerror() == 1 )
		return;
	//	通信実行OK中以外は処理しない
	if ( pprwGlobal->getoncommok() == 0 )
		return;
#endif /* _LINUX */

#ifdef _INACTIVE_
	if ( pprwGlobal->getinactive() )
		return;
#endif

	if ( nEnter == 1 )						//	進入フラグ
		return;								//	再入禁止
	nEnter = 1;								//	進入フラグ
	static short sLDevChgFlag=0;
	if ( (rc=PNLReadVlinks(pprgGlobal, nPC)) < 0 )
	{
		nEnter = 0;							//	進入フラグ
		sLDevChgFlag = 0;					//	通信エラーが発生した場合は、フラグを0クリアする。
		return;								//	通信エラー
	}
	if(rc == 2 || sLDevChgFlag == 1){	// local device index changed
		short nWcnt;
		if(pprgGlobal->getmessageboxopend()){
				sLDevChgFlag = 1;
			}else{
				sLDevChgFlag = 0;	// ローカルデバイスのインデックス更新に伴い、フラグを0クリアする。
		PNLCommEnd(pprgGlobal->getrunwindow());			// stop message comm.
		/// todo. 2005.01.12 APT03-079不具合修正(ﾎﾟｯﾌﾟｱｯﾌﾟも再登録する)
		for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){		// 00.10.19 K.Konomi popupも含めて全部一旦初期化する
			if(pprgGlobal->getchildrunwindow(nWcnt)){
				PNLRecalcLocalDev(hWnd,pprgGlobal,pprgGlobal->getchildrunwindow(nWcnt));	// recalc local device
			}
		}
		PNLFrameStart(pprgGlobal->getrunwindow());			// start new message comm.
			}
	}


	// ----------------------------------------------------
	//	システムデータ処理
	// ----------------------------------------------------
	lAdrsCB = pprjfileData->pnlSystem.lCB;
	lAdrsCW = pprjfileData->pnlSystem.lCW;

	// ----------------------------------------------------
	//	言語番号を取得 ($SW10)
	// ----------------------------------------------------
	wLang = PNLGetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_LANGOUT, nPC);
	// 2004-04-27	$SWのBCD／バイナリ対応
	sNum = wLang;
	sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BCD2BIN, &sNum);
	switch (sRet) {
	case 0:		/* 変換エラー */
		wNum = pprgGlobal->getlanguage();
		PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_LANGOUT, wNum, nPC);
		wLang = pprgGlobal->getlanguage();
								/* 現在の番号を書き戻す	*/
		break;
	case 1: 	/* 変換成功 */
		if ((sNum <0) || (sNum >= pprjfileData->pnlSystem.wLangNum)) {
			/* セットされている数値が範囲外の場合	*/
			wNum = pprgGlobal->getlanguage();
			PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BIN2BCD, &wNum);
			PNLSetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_LANGOUT, wNum, nPC);
			wLang = pprgGlobal->getlanguage();
			/* 現在の番号を書き戻す	*/
		}
		else {
			wLang = (WORD)sNum;
		}
		break;
	}

	if ( wLang < pprjfileData->pnlSystem.wLangNum && pprgGlobal->getlanguage() != wLang)
	{
		pprgGlobal->setlanguage(wLang);
		// 2004-04-27	$SWのBCD／バイナリ対応
		wNum = pprgGlobal->getlanguage();
		PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, 
			pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_LANGOUT, wNum, nPC);
		//	指定の言語番号が範囲内なら画面の再描画(直接子ウィンドウ)
		if ( pprwGlobal != NULL )
		{
			pprgGlobal->setlangchanged(1);
			short nWcnt;
			// 言語切換時にはモニタ登録をやり直す（文字列部品の再登録のため）
			pprwGlobal->setframechange(1);
			PNLFrameEnd(pprwGlobal);		// stop message comm.
			for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){		// 00.10.19 K.Konomi popupも含めて全部一旦初期化する
				if(pprgGlobal->getchildrunwindow(nWcnt)){
					PNLRecalcLocalDev(hWnd,pprgGlobal,pprgGlobal->getchildrunwindow(nWcnt));	// recalc local device
				}
			}
			PNLFrameStart(pprwGlobal);		// start new message comm.

			for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
				if(pprgGlobal->getchildrunwindow(nWcnt)){
					pprgGlobal->setrunwindow(pprgGlobal->getchildrunwindow(nWcnt));
					//	データをセット(リストの文字列セットが目的)
					PNLSetDataAllProj(hWnd, pprgGlobal);
					// 強制再表示
					InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
#ifndef	 _LINUX	// 00.9.20 K.Konomi OS9ではInvalidateRectにてPAINT Messageを送信するので不要
					SendMessage(pprgGlobal->getrunwindow()->hWnd, WM_PAINT, 0, 0);
#endif
				}
			}
			if(pprgGlobal->isalarmclear()){		// 00.12.19 K.Konomi アラーム変化フラグを落とす
				PANEL_USER_DLL udData;// = {0};/* XXX */ /* MMM *//* delete */
				udData.setprgGlobal(pprgGlobal);
				pprgGlobal->alarmclear(&udData, 4);
			}

			// todo 7.
			PNLReadAgainContents( pprgGlobal, wLang );

			pprgGlobal->setlangchanged(0);
		}
	}


#ifdef _LINUX
	// ----------------------------------------------------
	// オムロン専用制御
	// ----------------------------------------------------
	iRet = ForOmronSystemCheck(0,pprgGlobal);
	if( iRet != NO_ERROR)
	{
		nEnter = 0;								//	進入フラグ
		return;
	}
#endif//_LINUX

	// ----------------------------------------------------
	// base画面切換要求
	// ----------------------------------------------------
	/* 2000.10.5 BCD対応		*/
	wLang = PNLGetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_PAGEOUT, nPC);
	// 2004-04-27	$SWのBCD／バイナリ対応
	sNum = wLang;
	sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BCD2BIN, &sNum);
	switch (sRet) {
	case 0:		/* 変換エラー */
		if ( pprgGlobal->getrunwindow()->getcrntpage() < IDOL_PANEL_NO ||
			/* 00.12.01 ｼｽﾃﾑﾒﾆｭｰの先頭ﾍﾟｰｼﾞは、入れる仕様 */
			pprgGlobal->getrunwindow()->getcrntpage() == SYS_MENU_PAGE){ /* 00.12.01 add by nakata */
			wNum = pprgGlobal->getrunwindow()->getcrntpage();
			PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wNum);
			PNLSetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_PAGEOUT, wNum, nPC);
			wLang = pprgGlobal->getrunwindow()->getcrntpage();
			/* 現在の番号を書き戻す	*/
		}
		break;
	case 1: 	/* 変換成功 */
		/* ｼｽﾃﾑﾒﾆｭｰの場合は元のまま 2000.11.22 */
		if ( pprgGlobal->getrunwindow()->getcrntpage() >= IDOL_PANEL_NO ) {
			wLang = (WORD)sNum;
			break;
		}
		sMaxNum = (short)pprgGlobal->getprojectdata()->wMaxPage;
		/* $SW0にセットされている数値が範囲外の場合	または */
		/* POPUP属性の場合						           */
		if (((PNLChkChgSysPage(pprgGlobal, sNum, CHG_SYSMENU_SW0)==0) &&
			((sNum < 0) || (sNum >= sMaxNum)) ) ||
			(PNLIsPopupPage(pprjfileData,sNum)>0) ) {
			/* 現在のベース画面番号に書き戻す	*/
			wNum = pprgGlobal->getrunwindow()->getcrntpage();
			PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wNum);
			PNLSetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_PAGEOUT, wNum, nPC);
			wLang = pprgGlobal->getrunwindow()->getcrntpage();
			break;
		}
		wLang = (WORD)sNum;
		break;
	}

	/* 00/09/10 仮想キーで画面番号を入力した場合、切替ができない */
	/* システムメニュー時には入らないようにする                  */

	// 2006.06.01	todo 4. ｲﾋﾞﾃﾞﾝ対応時、Connecting画面表示時は無効な画面の場合もかねている
	BOOL bChange = TRUE;
	if(pprgGlobal->getsbswinit() == 1  && VLA_TR1001() == NO_ERROR){
		if (pprgGlobal->getrunwindow()->getcrntpage() > IDOL_PANEL_NO || wLang == 0xFFFF) {
			bChange = FALSE;
		}
	}else if( pprgGlobal->getNexTSPLCCheck() && VLA_TR1001() == NO_ERROR ){
		if (pprgGlobal->getrunwindow()->getcrntpage() > IDOL_PANEL_NO ) {
			bChange = FALSE;
		}
	}else{
		if ( pprgGlobal->getrunwindow()->getcrntpage() >= IDOL_PANEL_NO ) {
			bChange = FALSE;
		}
	}
	if(bChange == FALSE){

		;	/* ｼｽﾃﾑﾒﾆｭｰ内の場合は$SW0での切り換えはなし */
	}
	//todo 5. 2007.10.03 >>
	else if (PNLIsChangeBasePage(pprgGlobal, wLang, nSetReadDataSave, bChange)) {
		nSetReadDataSave = wLang;
		//todo 5. 2007.10.03 <<
		// DEBUG	連続運転テスト 画面＝４で終了する
#ifdef CHK_STOP
		if( wLang==4 ) {
			// 開いているウィンドウすべて閉じてから終了させる。
			pGlobal = pprgGlobal;
			SystemDialogClose( 0 );
			pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
			PostMessage(wincmn->getChild_Dataaddr(0)->child_hwnd,WM_CLOSE,0,0);	// ﾍﾞｰｽ画面にWM_CLOSEﾒｯｾｰｼﾞ送信
			nEnter = 0;								//	進入フラグ
			return;
		}
#endif
		// DEBUG
		if(pprgGlobal->getrunwindow()->getpageload() == 0){	
			// 00.11.28 K.Konomi Page errorのMessage表示中は元の画面に勝手に切り替えない
			nEnter = 0;
			return;
		}
		/* 2000.10.6 s.nakamura 存在しない画面の場合、画面番号を元に戻す		*/
		if (IPSSChkScreenExist((short)wLang) == 0) {
			// 2004-04-27	$SWのBCD／バイナリ対応
			wNum = pprgGlobal->getrunwindow()->getcrntpage();

			// 2006.06.09	todo 4.
			if(wNum < IDOL_PANEL_NO){
				PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_PAGEOUT, wNum, nPC);
			}

		}
		else if( (PNLIsPopupPage(pprjfileData,wLang)==0) ){
			// if base window
			/* 00.12.19 add by Nakata ｼｽﾃﾑﾒﾆｭｰ番号の場合、全てのﾎﾟｯﾌﾟｱｯﾌﾟｳｨﾝﾄﾞｳを閉じてから */
			/* NSV625:VGA,SVGAの場合はラダーモニタとPLCデータトレースの切り換えを許可 */
			if ( PNLChkChgSysPage(pprgGlobal,(short)wLang, CHG_SYSMENU_SW0) ){
				pGlobal = pprgGlobal;
				SystemDialogClose( 0 );
				pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
			}
			//	画面ヒストリに登録
			PNLSetHistory(pprwGlobal, wLang);
			// NSV6243A:システム画面切り換え前処理を行う。戻り値でラン終了か継続かを判定する
			if( PNLPrepareSysPage(pprgGlobal, (short)wLang, CHG_SYSMENU_SW0) == 0 ){
				// ベース画面のクローズ
				PostMessage(pprgGlobal->getchildrunwindow(0)->getwnd(), WM_CLOSE, 0, 0);
			}else{
				//	ページ切り替え
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)wLang);
			}
			/* 暫定00/03/15 */
			nEnter = 0;								//	進入フラグ
			return;
		}
	}
	else if ( wLang == pprgGlobal->getrunwindow()->getcrntpage() && pprgGlobal->getinit() == 1 ){
		pprgGlobal->setinit(0);
	}


	// 00.10.16 K.Konomi OMRON仕様に対応
	// ----------------------------------------------------
	//	popup画面切替要求
	// ----------------------------------------------------
	int i, j, k;
#ifdef _LINUX
	int bSystemOpened=FALSE;
	for(i=TKEY_WIN_NO;i<MSG_WIN_NO+MAX_MSG_WIN;i++){
		if(wincmn->getChild_Dataaddr(i)->child_hwnd){
			// Msgboxやシステム設定が開いている
			bSystemOpened = TRUE;
			break;
		}
	}
#endif
	for (i=PANEL_SYSCW_POPPAGE0; i <= PANEL_SYSCW_POPPAGE2; i++) {
		j = i - PANEL_SYSCW_POPPAGE0 + 1;
		wLang = PNLGetCWWord(pprgGlobal, lAdrsCW + i, nPC);

		/* BCD 変換処理			*/
		// 2004-04-27	$SWのBCD／バイナリ対応
		sNum = wLang;
		sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
		switch(sRet){
		case 0:		/* BCDモードでBCDとして異常な値(AAAA等)が指定された		*/
			if (pprgGlobal->getchildrunwindow(j)) {	/* 当該SWですでに開かれているウィンドウ番号がある	*/
				wNum = pprgGlobal->getchildrunwindow(j)->getcrntpage();
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, wNum, nPC);		/* 現在の番号を書き戻す	*/
			} else {								/* 当該SWでウィンドウ番号は通知されていない			*/
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, 0, nPC);		/* 0(無し)を書き戻す	*/
			}
			continue;
		case 1: 	/* BCDモードでBCDとして正しいが指定された		*/
			sMaxNum = (short)pprgGlobal->getprojectdata()->wMaxPage;
			if ((sNum < 0) || (sNum >= sMaxNum)) {
				/* セットされている数値が範囲外の場合	*/
				if (pprgGlobal->getchildrunwindow(j)) {	/* 当該SWですでに開かれているウィンドウ番号がある	*/
					wNum = pprgGlobal->getchildrunwindow(j)->getcrntpage();
					PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
					PNLSetCWWord(pprgGlobal, lAdrsCW + i, wNum, nPC);		/* 現在の番号を書き戻す	*/
				} else {								/* 当該SWでウィンドウ番号は通知されていない			*/
					PNLSetCWWord(pprgGlobal, lAdrsCW + i, 0, nPC);		/* 0(無し)を書き戻す	*/
				}
				continue;
			}
			wLang = (WORD)sNum;
			break;
		}

		/* ウィンドウを閉じる動作への対応 */
		if (wLang == 0) {
			if (pprgGlobal->getchildrunwindow(j)) {		// Close popup -> 2000.10.16 0でクローズに変更
				if (pprgGlobal->getchildrunwindow(j)->getcrntpage() < pprgGlobal->getprojectdata()->wMaxPage) {	/* テンキー等が開かれた場合の対策	*/
#ifdef _LINUX
					if(pprgGlobal->getchildrunwindow(j)->getonevent() || pprgGlobal->getchildrunwindow(j)->getoninput() ||
						wincmn->getnModalParentID() == j && wincmn->getnNowMsgBox()  ) {	/* 00.12.15 書込み確認のMSGBOXが表示されている時も対応 	*/
						// 閉じようとするポップアップでシステムダイアログ、仮想キーが開いているとき
						pGlobal = pprgGlobal;	/* 00.12.01 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
						SystemDialogClose(1);	// 00.11.23 K.Konomi Close all system dialog
						pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;/* 00.12.01 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
						/* 00.12.15 add by Nakata : ｸﾛｰｽﾞするのでｲﾍﾞﾝﾄ待機ﾌﾗｸﾞは落としておく */
						if ( (pprgGlobal->getpanelstatus()&MAC_ERR_RUN_FLAG) )
							pprgGlobal->setpanelstatus(pprgGlobal->getpanelstatus() & ~(MAC_ERR_RUN_FLAG));
					}

#endif
					pGlobal = pprgGlobal;					/* 00.11.28 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
					SendMessage(pprgGlobal->getchildrunwindow(j)->getwnd(),WM_CLOSE,0,0L);
					pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;/* 00.11.28 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
#ifdef _LINUX
					// 00.11.23 K.Konomi 他のpopupでシステムダイアログ、仮想キーが開いているときはWindow topへ
					if(wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd){	// 漢字キー
						if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd)
							SetForegroundWindow(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd);
						SetForegroundWindow(wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd);
					} else if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd){	// 文字・数字キー
						if(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd)	// password
							SetForegroundWindow(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd);
						SetForegroundWindow(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd);
					} else if(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd){	// password,time,date
						SetForegroundWindow(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd);
					}
#endif
				}
			}
			continue;
		}

		/* 指定画面はベース画面の時はエラー	*/
		if ( (PNLIsPopupPage(pprjfileData,wLang)==0) ){
			if (pprgGlobal->getchildrunwindow(j)) {	/* 当該SWですでに開かれているウィンドウ番号がある	*/
				// 2004-04-27	$SWのBCD／バイナリ対応
				wNum = pprgGlobal->getchildrunwindow(j)->getcrntpage();
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, wNum, nPC);		/* 現在の番号を書き戻す	*/
			} else {							/* 当該SWでウィンドウ番号は通知されていない			*/
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, 0, nPC);	/* 0(無し)を書き戻す	*/
			}
			continue;
		}

		/* 今すでに開かれているものと同じウィンドウの場合		*/
		if(pprgGlobal->getchildrunwindow(j)){
			if(wLang == pprgGlobal->getchildrunwindow(j)->getcrntpage()) {
				continue;
			}
		}
		/* XXX */
#ifdef _LINUX		// 00.10.16 K.Konomi OMRON仕様対応
		/* 他のSWですでにオープンされているか検査	*/
		for (k = 1; k < 1+MAX_POPUP_CNT; k++) { 
			if (k != j && pprgGlobal->getchildrunwindow(k)) {
				if (wLang == pprgGlobal->getchildrunwindow(k)->getcrntpage())	//既にOpenされてる
					break;
			}
		}
		if (k < 1+MAX_POPUP_CNT || bSystemOpened){	//既にOpenされてる or system dialogが開いているのでもとの状態に戻す
#else
		/* 他のSWですでにオープンされているか検査	*/
		for (k = 1; k < j; k++) {		// 00.8.9 bugfix
			if (pprgGlobal->getchildrunwindow(k)) {
				if (wLang == pprgGlobal->getchildrunwindow(k)->getcrntpage())	//既にOpenされてる
					break;
			}
		}
		if (k < j){	//既にOpenされてるのでもとの状態に戻す
#endif
			// 2004-04-27	$SWのBCD／バイナリ対応
			if (pprgGlobal->getchildrunwindow(j)) {	/* 当該SWですでに開かれているウィンドウ番号がある	*/
				wNum = pprgGlobal->getchildrunwindow(j)->getcrntpage();
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, wNum, nPC);		/* 現在の番号を書き戻す	*/
			} else {								/* 当該SWでウィンドウ番号は通知されていない			*/
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, 0, nPC);		/* 0(無し)を書き戻す	*/
			}
			continue;
		}

		/* 画面ファイルが存在しないケース	*/
		/// todo 1. 2004.04.16 毎回画面有無をチェックしていたので変化があったら確認するように場所移動
		if (IPSSChkScreenExist((short)wLang) == 0) {
			// 2004-04-27	$SWのBCD／バイナリ対応
			if (pprgGlobal->getchildrunwindow(j)) {	/* 当該SWですでに開かれているウィンドウ番号がある	*/
				wNum = pprgGlobal->getchildrunwindow(j)->getcrntpage();
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, wNum, nPC);		/* 現在の番号を書き戻す	*/
			} else {								/* 当該SWでウィンドウ番号は通知されていない			*/
				PNLSetCWWord(pprgGlobal, lAdrsCW + i, 0, nPC);		/* 0(無し)を書き戻す	*/
			}
			continue;
		}

		/* ウィンドウポップアップ		*/
		if(pprgGlobal->getchildrunwindow(j)){
			if(wLang == pprgGlobal->getchildrunwindow(j)->getcrntpage()) continue;
			// まず指定位置のウィンドウを閉じる
			pGlobal = pprgGlobal;					/* 00.11.28 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
			SendMessage(pprgGlobal->getchildrunwindow(j)->getwnd(),WM_CLOSE,0,0L);
			pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;/* 00.11.28 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
		}

		//	画面ヒストリに登録
		PNLSetHistory(pprwGlobal, wLang);

		//	ページ切り替え
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)wLang);
		break;
	}

	// ----------------------------------------------------
	//	Alarm save要求
	// ----------------------------------------------------
	/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
	iRet = PNLGetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_ALARMLOG, nPC);
	if ( iRet == 1 ){
		if(pprgGlobal->isalarmsave()){
			PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
			pudData.setprgGlobal(pprgGlobal);
			nLogRet = pprgGlobal->alarmsave(&pudData, -1);		/* save alarm & event log */
			PNLLogErrChk( pprgGlobal, nLogRet );
		}
		PNLSetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_ALARMLOG, 0, nPC);
	}

	// ----------------------------------------------------
	//	データログ save要求
	// ----------------------------------------------------
	/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
	iRet = PNLGetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_DATALOG, nPC);
	if ( iRet == 1 ){
		if(pprgGlobal->istrendaccess()){
			PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
			/* NSV6:ｸﾞﾙｰﾌﾟ指定の保存を可能とする */
			if( PNLGetNsdVersion(pprgGlobal) >= 0x600 ){
				nGroup = (short)PNLGetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_LOG_GROUP, nPC);

				// 2004-04-27	$SWのBCD／バイナリ対応
				short sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_DATALOG, CNVTYPE_BCD2BIN, &nGroup);
				if(sRet == 0){
					nGroup = -100;

				}else if( (nGroup > 0) && (nGroup <= DLOG_GROUP_MAX) ){
					nGroup -= 1;	/* 指定ｸﾞﾙｰﾌﾟNoは0～なので-1する */
				}else{
					nGroup = -1;
				}
			}else{
				nGroup = -1;
			}
			if(nGroup != -100){
				pudData.setprgGlobal(pprgGlobal);
				nLogRet = pprgGlobal->trendaccess(&pudData, 4, nGroup);		/* save data log */
				PNLLogErrChk( pprgGlobal, nLogRet );
			}
		}
		PNLSetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_DATALOG, 0, nPC);
	}

	// ----------------------------------------------------
	//	[NSV720]ロギング情報保存 2008.3.14
	// ----------------------------------------------------
	pData = ( PPANEL_OPELOG_DATA )pprgGlobal->getoperationlog();
	if( !pData ){
		/* データモジュールとリンクしてない場合、リンクする */
		ec = _os_link( &pmname, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			pData = NULL;
			pprgGlobal->setoperationlog( NULL );
		}else{
			pData = ( PPANEL_OPELOG_DATA )pmod_exec;
			/* データモジュールのポインタをセット */
			pprgGlobal->setoperationlog( pData );
		}
	}
	if( pData ){
		long lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB + PANEL_SYSCB_OPELOG0;
		sTemp = PNLGetCB(pprgGlobal, lAdrCB, nPC);
		pData->nLog = sTemp;
		/*トレンド側でバージョン取得すると異常終了することがある為、対策としてここでセット*/
		pData->wVersion = PNLGetNsdVersion(pprgGlobal);
	}

	// ----------------------------------------------------
	//	操作ログ save要求
	// ----------------------------------------------------
	/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
	iRet = PNLGetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_OPELOG, nPC);
	if ( iRet == 1 ) {
		nLogRet = PNLSaveDatalog(pprgGlobal,OPERATION_LOG_TYPE);
		PNLLogErrChk( pprgGlobal, nLogRet );
		PNLSetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_OPELOG, 0, nPC);
	}

	// ----------------------------------------------------
	//	マクロエラーログ save要求
	// ----------------------------------------------------
	/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
	iRet = PNLGetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_ERRLOG, nPC);
	if ( iRet == 1 ) {
		nLogRet = PNLSaveDatalog(pprgGlobal,MACROERROR_LOG_TYPE);
		PNLLogErrChk( pprgGlobal, nLogRet );
		PNLSetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_SAVE_ERRLOG, 0, nPC);
	}

	nEnter = 0;								//	進入フラグ

	// ----------------------------------------------------
	// 拡張SBSWMNG呼び出し
	// ----------------------------------------------------
	if( pprgGlobal->getesmmanage() != 0 ){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		pudData.setwnd(hWnd);
		pudData.setprgGlobal(pprgGlobal);
		(pprgGlobal->getesmmanage())( hWnd, pprgGlobal->getesmmanageinstance(), &pudData );
	}

	if(pprwGlobal->getduringpageinit())		// 00.7.27 Page初期化処理実行中は処理しない
		return;

	//-----------------------------------------------
	//	画面再描画処理
	if( pprgGlobal->getCompleteNormalDraw() ){
		//すべてのウインドウの描画ステータスがDRAWSTATUS_NORMALのとき再描画を行う.
		short nWcnt;
		for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
			if(pprgGlobal->getchildrunwindow(nWcnt)){
				pprgGlobal->setrunwindow(pprgGlobal->getchildrunwindow(nWcnt));
				/// todo 6. [NSV810]画面切換時の描画は別ﾀｲﾏ
				//	データをセット
				if(PNLSetDataAllProj(hWnd, pprgGlobal) == 2) return;
				//	画面再描画
				PNLDispAllProj(hWnd, pprgGlobal, DRAW_CHANGED);
			}
		}
	}

	if(pprgGlobal->isalarmclear()){		// 00.12.19 K.Konomi アラーム変化フラグを落とす
		PANEL_USER_DLL udData;// = {0};/* MMM *//* delete *//* XXX */
		udData.setprgGlobal(pprgGlobal);
		pprgGlobal->alarmclear(&udData, 4);
	}
}


/**
 ユーザ定義エリアタイマ処理
 生存信号とイベント無し通知もここで行う

 @param hWnd\n
				I : ウインドウハンドルメッセージ情報
 @param pprwGlobal \n
				I : PANEL_RUN_WINDOW Globa構造体のポインタ

 @return	NONE

 @see		MessageSignalProc(),PNLChildWndProc(),
 @author	98-09-17    普家浩文

 @todo 1. 2004.02.02 NSV6:ﾗﾝでのﾃﾞｰﾀﾛｷﾞﾝｸﾞは、表示中のみ行うように変更
 @todo 2. 2004.08.02 NSV6.1(YKK対応):ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛの監視処理追加
 *	todo 3. 2008.11.03 [NSV820]日圧向け個別対応
 @todo 3. 2008.12.22 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応
 @todo 4. 2010.10.11 [NSV850]NEXトラブルシュータ対応

 @note
*/
DllExport void WINAPI PNLUserTimerProc(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	__TIMESTMP__ tsNow;
#ifndef	_LINUX
	SYSTEMTIME stNow;
#endif//_LINUX
	int nPC = 0;
	WORD wInterval;
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	long lAdrCB,lAdrCW;
	static int nEnter = 0;					//[NSV3 Porting]
	/* XXX */
#ifdef	_LINUX
	unsigned long ulCalc;
	int  i;
#else //_LINUX
	unsigned __int64 ulCalc;
#endif//_LINUX
	time_t tm;
	/* タイマー中にディスパッチするのでstaticで定義する */
	static short nWaitPage;
	static void  *pGlobal;						/* 00.11.6 add by Nakata 		*/
	
	//	プロジェクトがロードされていれば実施
	if ( pprgGlobal->getprojectload() == 0 )
		return;
	
	/*KIMURA 2001/12/18 通信１サイクル待つ start */
	//画面切り換え後一回目の描画が完了していないならタイマ処理しない
	if( !pprgGlobal->getcompletefirstdraw() ){
		return;
	}
	/// todo 2. [NSV603C]１サイクルフラグが立たない間処理しない
	if( !Chk1CycleFlags()){
		return;
	}
	/*KIMURA 2001/12/18 通信１サイクル待つ end */
	//	通信エラー中は処理しない
	if ( pprgGlobal->getonerror() == 1 )
		return;
	//	通信実行OK中以外は処理しない
	if(pprgGlobal->getchildrunwindow(0) == NULL) return;
	if ( pprgGlobal->getchildrunwindow(0)->getoncommok() == 0 )
		return;
	
	//	通信実行OK中以外は処理しない
	if ( pprgGlobal->getrunwindow() == NULL )
		return;
	
#ifdef _INACTIVE_
	if ( pprgGlobal->getrunwindow()->getinactive() )
		return;
#endif
#ifdef _LINUX
	// オフライン表示の場合は通信を行わない 2000.09.20
	if ( pprgGlobal->gettestmode() == 1 )
		return;
#endif
	/// 2004.09.09(DB6360不具合対応):転送画面中は、監視しない
	if( pprgGlobal->getpanelstatus() == TEN_RUN_FLAG ) {
		/* 各種フラグを初期化する */
		return;
	}

	if ( nEnter == 1 )						//	進入フラグ
		return;								//	再入禁止
	nEnter = 1;								//	進入フラグ

	pprjfileData = pprgGlobal->getprojectdata() ;
	lAdrCB = pprjfileData->pnlSystem.lCB;
	lAdrCW = pprjfileData->pnlSystem.lCW;
	
#ifndef	_LINUX
	pprgGlobal->ftLastEvent;					//	最後のイベント発生時間
#endif//_LINUX
	
	//	今の時間
#ifdef	_LINUX
	(void)_os_getime( &tsNow.time, &tsNow.tick );
#else //_LINUX
	GetSystemTime(&stNow);
	SystemTimeToFileTime(&stNow, &tsNow);
#endif//_LINUX
	time(&tm);
	

	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	if ( pprwGlobal == NULL )
	{
		nEnter = 0;								//	進入フラグ
		return;
	}

	if ( pprwGlobal->getpageload() == 0)			//	読みだし未完了
	{
		nEnter = 0;								//	進入フラグ
		return;
	}

#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	nFlickerCount++;
	if(nFlickerCount >= 4040)
		nFlickerCount = 0;
#endif

	short nWcnt;
	short bAlarmCheck=FALSE;
	PANEL_USER_DLL pudData; // = {0};/* MMM *//* delete */
	pudData.setprgGlobal(pprgGlobal);
	pudData.setprwGlobal(pprwGlobal);
#ifdef	_LINUX
	// 00.9.21 K.Konomi システムメニューを表示中はアラーム、ログ処理は止めておく
	if(pprgGlobal->getchildrunwindow(0)->getcrntpage() >= IDOL_PANEL_NO){
		bAlarmCheck = TRUE;
	}
#endif
	// todo 2. NSV6.1 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ監視処理追加(システムメニュー表示中監視しない)
	if(!bAlarmCheck){
		PNLCheckProjectMacro( pprgGlobal );
		// todo 3. [NSV820]日圧向け個別対応
		PNLCheckDataLoggerFileCtrlBit(&pudData);
	}

	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(pprgGlobal->getchildrunwindow(nWcnt)){
			pprgGlobal->setrunwindow(pprgGlobal->getchildrunwindow(nWcnt));
			pprwGlobal = pprgGlobal->getrunwindow();

			//	フリッカ
			if( pprgGlobal->getCompleteNormalDraw() ){
				//枠優先描画では、先描き部品と2回目に描く部品がわけられているため、
				//フリッカは描画の2回目以降で動作するように条件を追加する。
				PNLBlinkDeviceCheck(hWnd, pprwGlobal, &tsNow);
			}

			//	ユーザDLL
			PNLUserDllPartsQuitTimer(pprwGlobal, &tsNow);

			//  Alarm & trend check
			if(!bAlarmCheck){
				if(pprgGlobal->isalarmcheck()){
					// 2003.05.21 for SetFocus
					pudData.setpppdPage(pprgGlobal->getrunwindow()->getpdpage());
#ifdef FILETIME_VERSION
					pprgGlobal->alarmcheck(&pudData,&tsNow,pprwGlobal->getcrntpage(), 1);
#else
					pprgGlobal->alarmcheck(&pudData,&tm,pprwGlobal->getcrntpage(), 1);
#endif
				}
				/// todo 1. NSV6:表示中のみ監視
				if(pprgGlobal->istrendcheck()){
#ifdef FILETIME_VERSION
					pprgGlobal->trendcheck(&pudData, &tsNow);
#else
					pprgGlobal->trendcheck(&pudData, &tsNow, 1);
#endif
				}
				if(pprgGlobal->isdblockcheck()){
					pprgGlobal->dblockcheck(&pudData);
				}
				// todo 4. NEXの異常をチェックし、異常がある場合はトラブルシュータを起動する
				if( pprgGlobal->isnextscheck() ){
					pprgGlobal->nextscheck( &pudData );
				}
				/*todo 3. [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応*/
				{
					/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送監視・実行*/
					DevDataTranceCheck(&pudData);
				}
				bAlarmCheck = TRUE;
			}
			//	フレームページ切り替え待ち
			PNLChangeWaitFramePageAll(pprwGlobal);
			//	画面ページ切替待ち
			/* システムメニュー内でnWaitPageが設定されている場合はクリアする 2001.11.08 T.Shimizu↓ */
#ifdef _LINUX
			if ( wincmn->getnSysMenuFlag() ){
				if ( pprgGlobal->getrunwindow()->getwaitpage() ){
					pprgGlobal->getrunwindow()->setwaitpage(0);
					for(i = 0; i < pprgGlobal->getmaxopen(); i++){
						if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getwaitpage() != 0){
							pprgGlobal->getchildrunwindow(i)->setwaitpage(0);
							break;
						}
					}
				}
				/* 2001.12.28 add by S.Nakata : システム初期画面上にポップアップ画面が出てはいけない */
				/* NSV6243A:2点押し時の切り換え先を特殊画面に変更 */
				if( (wincmn->getnSysMenuFlag() == SYS_MENU_PAGE) || (wincmn->getnSysMenuFlag() == SYS_MENU_SPECIAL) ) {
					if( CheckSystemDialog( CHK_POPUP_DISP ) > 0 ) {
						pGlobal = pprgGlobal;					/* 00.11.06 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
						SystemDialogClose( 0 );					/* 00.12.07 mod by Nakata 2->0 全て閉じるように変更 */
						pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
					}
				}
			} else
#endif
				/* システムメニュー内でnWaitPageが設定されている場合はクリアする 2001.11.08 T.Shimizu↑ */
				if ( pprwGlobal->getwaitpage() != 0 && pprwGlobal->getonevent() == 0 && pprgGlobal->getlockpagechange()==0)
				{
					nWaitPage=pprgGlobal->getrunwindow()->getwaitpage();

					// EIP画面切替要求でかつメッセージダイアログが表示されていたら、ダイアログが消えるまで待つ。
					if( ((int)(SYS_MENU_EIP_TAG_CHECK+1) != nWaitPage)
						||  (0 == wincmn->getnNowMsgBox()) )
					{
#ifdef _LINUX
					/*
					/// ｼｽﾃﾑﾒﾆｭｰへ移行時のみ、全てのﾎﾟｯﾌﾟｱｯﾌﾟ画面を閉じる
						*/
						if ( nWaitPage >= IDOL_PANEL_NO ) {		/* 00.12.05 add by Nakata */
							/* 00/11/05 ﾎﾟｯﾌﾟｱｯﾌﾟを開いていたら閉じる */
							pGlobal = pprgGlobal;					/* 00.11.06 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
							SystemDialogClose( 0 );					/* 00.12.07 mod by Nakata 2->0 全て閉じるように変更 */
							pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
						}

						/* MAINのページ切り替えで行っているシステムメニュー用チェックを実施 2000.10.28 */
						SystemMenuPageCheck( pprgGlobal, (nWaitPage-1) );
#endif /* _LINUX */
						/* 2001.09.30 move by S.Nakata :システムダイアログ入力待ち後、ポップアップ画面表示させるとロック
						/// ポップアップ画面表示時は、PNLSelectPage関数でpprgGlobal->pprwGlobal=NULLとしているため
						/// nWaitPageをリセットする箇所をPNLSelectPage関数の前で実施する必要がある。この場合、ウィンドウ
						/// 検索し、以前設定しておいたnWaitPageをリセットする必要がある。
						*/
						pprgGlobal->getrunwindow()->setwaitpage(0);
						for(i = 0; i < pprgGlobal->getmaxopen(); i++){
							if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getwaitpage() != 0){
								pprgGlobal->getchildrunwindow(i)->setwaitpage(0);
								break;
							}
						}
						//	イベント中に待たされていたページ切り替えを実行
						PNLSelectPage(hWnd, 0, 0, 0, pprgGlobal, (nWaitPage - 1));
						break;
					}
				}
		}
	}
	nEnter = 0;								//	進入フラグ
}


/**
* 通信タイマおよびイベント処理 \n
* メッセージ通信間隔毎にモニタ要求処理する。但し、書込みイベントがあれば書込み処理も行う。
* @param HWND hWnd\n
*				I : ウインドウハンドルメッセージ情報
* @param PPANEL_RUN_WINDOW pprwGlobal \n
*				I : PANEL_RUN_WINDOW Globa構造体のポインタ
* @param short nType\n
*				I : 処理タイプ(0:タイマ要求/1:書込みイベント要求)
* @return			NONE
* @see				MessageSignalProc(),PNLChildWndProc(),
* @todo 1. 2004.12.13 [NSV620]通信性能改善Ⅱ(ｲﾝﾁﾝｸﾞ性能改善対応)
* @note
*/
DllExport void WINAPI PNLMessTimerProc(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,short nType)
{
	int nPC = 0;
	int iRet;
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	PPANEL_RUN_GLOBAL pprgGlobal;
	static int nEnter = 0;					//[NSV3 Porting]
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用

	if ( pprwGlobal == NULL ){				//	画面が作成されていない
		return;
	}
	
	if ( pprwGlobal->getpageload() == 0 ){		//	画面がロードされていない
		return;
	}
	
	TRACE0(("PNLMessTimerProc pprgGlobal=%p ntype=%d\n",
		pprwGlobal->getrunglobal(), nType));

	pprgGlobal = pprwGlobal->getrunglobal();
	pprjfileData = pprgGlobal->getprojectdata() ;

#ifdef _LINUX
	// テストモードの場合は通信を行わない 2000.09.06
	if ( pprgGlobal->gettestmode() == 1 ){
		return;
	}
#endif

	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	//	プロジェクトがロードされていない
	if ( pprgGlobal->getprojectload() == 0 ){
		return;
	}
	//	通信エラー中は処理しない
	if ( pprgGlobal->getonerror() == 1 ){
		return;
	}
	//	通信エラー中は処理しない
	if ( pprwGlobal->getonerrormes() == 1 ){
		return;
	}
	//	通信実行OK中以外は処理しない
	if ( pprwGlobal->getoncommok() == 0 ){
		return;
	}
#ifdef _INACTIVE_
	if ( pprwGlobal->getinactive() ){
		return;
	}
#endif

#ifndef _LINUX	/* 00/11/03 OMRON版では、異常復帰はすべて通信で処理しているので最進入OK */
	if ( nEnter == 1 ){						//	進入フラグ
		return;
	}								//	再入禁止
	nEnter = 1;								//	進入フラグ
#endif
	/// [性能改善NSV6]一斉描画の時は、1ｻｲｸﾙﾌﾗｸﾞが立つまでタイマ処理しない
	/// ※Chk1CycleFlagsは、CPROCで立てるようになったため
	/// todo 2. 2009.04.24 枠優先描画以外は、１サイクルフラグチェックしてはいけない！！！
	if( !pprgGlobal->getcompletefirstdraw() &&
		!pprwGlobal->getpfgpage()->nDrawPreference && !Chk1CycleFlags()){
		return;
	}
	pprwGlobal->setontimer(1);				//	タイマ処理中
	
	//	読み出し送信 or 受信
	// base windowのポインタをセット(本関数はnWindowID=0の時しか呼ばれない)
	ppvmMsg = pprwGlobal->getpvmmsg();

	/* getnewmsgcommの返り値が常に1になっているので、暫定対処 */
	pprwGlobal->setnewmsgcomm(0);
	
	/// todo 1. [NSV620]通信性能改善Ⅱ(ｲﾝﾁﾝｸﾞ性能改善)
	/// ※ 2005.01.19 ｲﾝﾁﾝｸﾞ性能劣化対応：書込み応答待ち時に書込み要求があれば書込み実施する
	if ( nType && (pprwGlobal->getcommmode()==0||pprwGlobal->getcommmode()==3)) {
		pprwGlobal->setcommmode(2);				// 書込み優先にさせるため
	}
	/* リトライ要求チェック削除 */
#ifdef NB_V1 //デバック用	
	TRACE0(("<----------------PNLMessTimerProc Start "
		"ntype=%d,nCommMode=%d,Comm=%d-------------------->\n",
		nType, pprwGlobal->getcommmode(), pprwGlobal->getnewmsgcomm()));
#else
	TRACE0(("<----------------PNLMessTimerProc Start "
		"ntype=%d,nCommMode=%d,Comm=%d-------------------->\n",
		nType, nCommMode, pprwGlobal->getnewmsgcomm()));
#endif


	switch(pprwGlobal->getcommmode())
	{
	case 0:				//	読み出し送信
		if ( PNLReadSend(pprwGlobal, pprgGlobal, nPC, ppvmMsg) == -1 ){
			pprwGlobal->setontimer(0);	//	タイマ処理中
			return;						//	終了するので進入フラグはそのまま
		}
	case 1:				//	読み出し受信
		iRet = PNLReadReceive(hWnd, pprwGlobal, pprgGlobal, nPC, ppvmMsg);
		if ( iRet == -1 ){
			pprwGlobal->setontimer(0);		//	タイマ処理中
			return;							//	終了するので進入フラグはそのまま
		}
		if ( iRet == 0 ){
			break;							//	未受信
		}
		//	受信完了したので、書込みがあれば書き込み送信する
		//	そのため break しない
	case 2:
		iRet = PNLWriteSend(pprwGlobal, pprgGlobal, nPC, ppvmMsg);
		TRACE0(("PNLWriteSend iRet=%d,nCommMode=%d\n",
			iRet, pprwGlobal->getcommmode()));
		if ( iRet == -1 ){
			pprwGlobal->setontimer(0);	//	タイマ処理中
			return;						//	終了するので進入フラグはそのまま
		}
		if ( iRet == 2 ){				// 書き込みなし
			pprwGlobal->setcommmode(0);	//	次回は受信サイクル
			break;
		}
		// Local device write時はそのまま書き込み受信へ
	case 3:				//	書き込み受信
		iRet = PNLWriteReceive(hWnd, pprwGlobal, pprgGlobal, nPC, ppvmMsg);
		TRACE0(("PNLWriteReceive iRet=%dnCommMode=%d\n",
			iRet, pprwGlobal->getcommmode()));
		if ( iRet == -1 ){
			pprwGlobal->setontimer(0);	//	タイマ処理中
			return;						//	終了するので進入フラグはそのまま
		}
		else if ( iRet == 1 ){
			pprwGlobal->setcommmode(0);	//	次回は受信サイクル
			break;
		}
		else if ( iRet == 0 ){
				pprwGlobal->setcommmode(0);	//	[NSV3 Porting]: Fix to keep the monitor running
			break;					//	未受信
		}
	}
	
	TRACE0(("<----------------PNLMessTimerProc END-------------------->\n"));
	pprwGlobal->setontimer(0);				//	タイマ処理中
	nEnter = 0;								//	進入フラグ
	return;
}

#endif /* ALARM_ON */

// MODULE   : PNLReadSend()
// ABSTRACT : 読み出しの送信
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-10-11    普家浩文
// UPDATE   : none
int WINAPI PNLReadSend(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, 
					   int nPC, PPANEL_VLK_MSG ppvmMsg)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(ppvmMsg != NULL);
#ifndef	 _LINUX
#endif//!_LINUX
	SYSTEMTIME stNow;
	
#ifdef CALC
	{
		time_t			tTime;
		u_int32			tTick;
		_os_getime( &tTime, &tTick );
		tTick &= 0x0000FFFF;
		printf( "[6] PNLRequestMon  (%ld.%03ld)\n", tTime%100000, tTick );
	}
#endif
	//	読み出しの送信
	if ( PNLRequestMon(pprwGlobal, nPC) != 1 )
	{
		return(-1);						//	終了するので進入フラグはそのまま
	}
	pprwGlobal->setcommmode(1);			//	次回は受信
#ifdef	_LINUX
	(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
#else //_LINUX
	GetSystemTime(&stNow);				//	メッセージ送信時間
	SystemTimeToFileTime(&stNow, &ppvmMsg->ftLastSend);
#endif//_LINUX
	return(1);
}



// MODULE   : PNLReadReceive()
// ABSTRACT : 読み出しの受信
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功
//			  0:未受信
//			 -1:失敗したので終了
// CREATE   : 98-10-11    普家浩文
// UPDATE   : none
/**
* PNLReadReceiveの説明\n
* [通信]読み出しの受信\n
* 読み出し結果を各部品にセットしてから、各部品に描画指示（変更の描画）をする\n
* 性能改善対応により画面切替後は通信１サイクル完了までは描画処理を行わない\n
* (ベース画面のみ)\n
*
* @param	HWND				hWnd		I:ウィンドウハンドル
* @param	PPANEL_RUN_WINDOW	pprwGlobal	I:ウィンドウ別構造体
* @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通構造体
* @param	int					nPC			I:PC番号（常に0）
* @param	PPANEL_VLK_MSG		ppvmMsg		I:通信用構造体
*
* @return	int		-1 : 失敗（通信エラーあり）\n
*					 0 : 未受信\n
*					 1 : 受信成功, 画面初期化中なので処理なし\n
* @todo 1. 2004.04.23[NSV6]定期マクロ発行実行処理を組み込む
* @todo 2. 2004.11.16[NSV603C]通信性能改善(SB/SWとスケジューラ開始)
* @todo 3. 2005.10.25[APT05-048]フォーカスセットは通信1サイクル待った後に行う
* @todo 4. 2008.08.01[NSV810]NS15 性能改善 先描き描画対応
* @todo 5. 2008.08.25[NSV810]NS15 性能改善 ｵﾌｽｸﾘｰﾝ描画しない
* @todo 6. 2008.10.03[NSV810]NS15 性能改善 ﾓﾆﾀ完了していないとき、ﾓﾆﾀ値ｾｯﾄ処理を呼ばない
* @todo 7. 2009.01.09[NSV820]画面切換高速化
*/
int WINAPI PNLReadReceive(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
						  PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(pprgGlobal != NULL);

	//	読み出しの受信
	int iRet = PNLReceiveMon(pprwGlobal, nPC);
	TRACE0(("PNLReceiveMon iRet=%d\n", iRet));
	if ( iRet == 0 ){
		return(0);						//	未受信
	}else if ( iRet == -1 ){
		//	通信エラーにより終了
		return(-1);
	}else if ( iRet == 2 ){
		pprwGlobal->setcommmode(0);		//	次回は読みだし送信
		return(1);
	}
	
	pprwGlobal->setcommmode(2);			//	次回は書込み送信

	//Page初期化処理実行中は処理しない
	if(pprwGlobal->getduringpageinit()){
		return(1);
	}
 	/// todo . 2009.05.28 POPUP強制CLOSE後の再描画フラグここで落としておく。
	if(wincmn->getnLockMsgExpose()){
		wincmn->setnLockMsgExpose(FALSE);
	}

	int nNormalDrawFlag = TRUE;
	for( short nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(!pprgGlobal->getchildrunwindow(nWcnt)){
			continue;
		}

		pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
		pprgGlobal->setrunwindow(pprwGlobal);

		//	データをセット
		PNLSetDataAllPage(hWnd, pprwGlobal);

		switch( pprwGlobal->getDrawStatus() ){
		case DRAWSTATUS_PREFERENCEDRAW_2ND://枠優先描画_2回目
			if( nWcnt == 0 ){
				//ベース画面でのみ判定
				//時間を測定する。（先描き部品を自動復帰ありのとき非表示にするか判定する。)
				u_int32 gen_tick = getGlobalTicks();
				u_int32 rel_tick = diffGlobalTicks( pprgGlobal->getFistDrawTicks(), gen_tick );
				if( rel_tick > pC200Hg->lTimeOut ){
					//タイムアウトの最小時間(1000)
					pprgGlobal->setSignalError(true);
				}
			}

			pprwGlobal->getgsGlobal()->do_offscreen = 0;
			PNLDispAllPage(hWnd, pprwGlobal, DRAW_CHANGED, NULL);
			nNormalDrawFlag = FALSE;
			break;
		case DRAWSTATUS_DRAW_1ST://一斉描画_1回目(背景のみ描画)
			pprwGlobal->getgsGlobal()->do_offscreen = 0;
			PNLDispAllPage(hWnd, pprwGlobal, DRAW_PARTS_ONLY, NULL);
			nNormalDrawFlag = FALSE;
			break;
		case DRAWSTATUS_POPUP_1ST:
			pprwGlobal->getgsGlobal()->do_offscreen = 1;
			PNLDispAllPage(hWnd, pprwGlobal, DRAW_PARTS_ONLY, NULL);
			nNormalDrawFlag = FALSE;
			break;
		case DRAWSTATUS_SYSTEMPOPUP_1ST:
			pprwGlobal->getgsGlobal()->do_offscreen = 1;
			PNLDispAllPage(hWnd, pprwGlobal, DRAW_PARTS_ONLY, NULL);
			nNormalDrawFlag = FALSE;
			break;
		case DRAWSTATUS_NORMAL:	//定常運転
			pprwGlobal->getgsGlobal()->do_offscreen = 1;
			PNLDispAllPage(hWnd, pprwGlobal, DRAW_CHANGED, NULL);
			break;
		default:
//			case DRAWSTATUS_PREFERENCEDRAW_1ST:	//枠優先描画_1回目 Timer.cppでは処理が存在しない。
//			case DRAWSTATUS_PREFERENCEDRAW_FORCEUPDATE:	//枠優先描画_強制描画 Timer.cppでは処理が存在しない。
//			printf("PNLReadReceive notEvent\n");
			nNormalDrawFlag = FALSE;
			break;
		}
		pprwGlobal->getgsGlobal()->do_offscreen = 1;

		if( !pprgGlobal->getcompletefirstdraw() ){
			pprgGlobal->setcompletefirstdraw( TRUE );
		}

		// [Ver5.0ﾌｫｰｶｽ改善]フォーカス移動オプション対応(Popup側)
		if( pprwGlobal->getpfgpage()->nInputFocus &&
			(pprwGlobal->getwindowid() == pprgGlobal->GetFirstFocus()) ) {
			WORD wID=0;
			// 画面先頭フォーカス位置の部品ＩＤ取得
			wID = PNLGetInputID(pprwGlobal,0) ;
			if( wID >= 0 && wID <= 32768 ){
				if( PNLSetFirstFocus( pprgGlobal, pprwGlobal, wID ) ){
					pprgGlobal->SetFirstFocus(FOCUS_CTRL_END);	// フォーカスセット済み
				}
			}else{
				pprgGlobal->SetFirstFocus(FOCUS_CTRL_END);	// フォーカスセット済み
			}
		}
	}

	if( !pprgGlobal->getCompleteNormalDraw() && nNormalDrawFlag ){
		pprgGlobal->setCompleteNormalDraw( TRUE );
	}

	// 全モニタ完了(異常が発生した場合も完了とする)
	if(Chk1CycleFlags()){
		/// todo 1. [NSV6]定期ﾏｸﾛ発行終了処理(APT04-057'不具合修正により場所移動)
		/// ※[NSV6.02]全モニタ完了してから１ショットマクロ実行させる必要あり
		PANEL_USER_DLL pudData;
		memset(&pudData,0,sizeof(pudData));
		pudData.setprgGlobal(pprgGlobal);
		IPSSDoCyclicMacroExec( &pudData );

		// todo 1. [NSV6.01] 2004.07.20 :内部ﾒﾓﾘ割付での$SB2が検知できないため、
		// ﾗﾝで画面ｽﾄﾛｰﾌﾞを落とすように対応。
		long lAdrsCB = PANEL_SYSMEM_OM_OFFSET;
		if( PNLGetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_PAGECHANGE, nPC) ) {
			if( !VLA_GetSBUpdateFlag( PANEL_SYSCB_PAGECHANGE ) ) {
				PNLSetCB(pprgGlobal, lAdrsCB + PANEL_SYSCB_PAGECHANGE, 0, nPC);
			}
		}

		/// todo 3. [NSV603C] 通信性能改善(SB/SWとスケジューラ開始)
		if( !pprgGlobal->getdisplaystatus() ) {		// 描画未の場合
			PANEL_USER_DLL pudData;
			int nMonFlag=(SBSW_MASK|SCHEDULER_MASK);
			pprgGlobal->setdisplaystatus(1);		// 表示ﾌﾗｸﾞｾｯﾄ
			pudData.setprgGlobal(pprgGlobal);
			pudData.setprwGlobal(pprwGlobal);
			if( 0 != wincmn->getnSysMenuFlag() ){
				nMonFlag=SCHEDULER_MASK;			// ｽｹｼﾞｭｰﾗ開始のみ
			}
			PNLStartMonitorControl(&pudData, nMonFlag );
		}
	}

	if(pprgGlobal->isalarmclear()){		// 00.12.19 K.Konomi アラーム変化フラグを落とす
		PANEL_USER_DLL udData;
		udData.setprgGlobal(pprgGlobal);
		pprgGlobal->alarmclear(&udData,4);
	}

	return(1);
}


/**
* 受信処理のみ行う関数です \n
* FINSレスポンスの空どり処理を実行する
* @param HWND hWnd \n
*         I: ウィンドウハンドル
* @param PPANEL_RUN_WINDOW pprwGlobal \n
*         I: RUN用Window毎Global構造体ポインタ
* @param PPANEL_RUN_GLOBAL pprgGlobal \n
*         I: RUN用Global構造体ポインタ
* @param int nPC \n
*         I: PC番号（０=自PC 現状０のみサポート）
* @param PPANEL_VLK_MSG ppvmMsg \n
*         I: メッセージ通信用データ構造体ポインタ
*
* @return short 1:成功／0:未受信／-1:失敗したので終了
*
* @see PNLWriteLocalDev(),PNLReadLocalDev(),PNLPageEnd(),PNLFrameEnd(),PNLCommEnd(),IPSSSendFinsCmd()
*
*/
int WINAPI PNLReadReceiveOnly(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
							  PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(pprgGlobal != NULL);

	int iRet;

	if(pprwGlobal->getnewmsgcomm()){
		pprwGlobal->setcommmode(0);			//	次回は読み出し送信
		return (1);
	}
	
	//	読み出しの受信
#ifdef _LINUX /* 00/09/08 ポート送信確認フラグON */
	pprwGlobal->setcommwaitflag(1);
#endif /* _LINUX */
	iRet = PNLReceiveMon(pprwGlobal, nPC);
#ifdef _LINUX /* 00/09/08 ポート送信確認フラグOFF */
	pprwGlobal->setcommwaitflag(0);
#endif /* _LINUX */
	if ( iRet == 0 )
	{
		return(0);						//	未受信
	}
	else if ( iRet == -1 )
	{
		//	通信エラーにより終了
		return(-1);
	}
	else if ( iRet == 2 )
	{
		pprwGlobal->setcommmode(0);		//	次回は読みだし送信
		return(1);
	}
	
	pprwGlobal->setcommmode(0);			//	次回は読み出し送信

	return(1);
}



// MODULE   : PNLWriteSend()
// ABSTRACT : 書込みの送信
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-10-11    普家浩文
// UPDATE   : none
int WINAPI PNLWriteSend(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, 
						int nPC, PPANEL_VLK_MSG ppvmMsg)
{
	ASSERT(pprwGlobal != NULL);

#ifndef	 _LINUX
	SYSTEMTIME stNow;
#endif//!_LINUX
	int iRet;
	
	//	書込みの送信
	iRet = PNLWriteSendMsg(pprwGlobal, nPC, ppvmMsg);
	if ( iRet == -1 )
	{
		return(-1);						//	終了するので進入フラグはそのまま
	}
	else if ( iRet != 1 )
	{
		return(iRet);					//	0:次回持ち越し 2;書込みなし
	}
	
	pprwGlobal->setcommmode(3);			//	次回は受信
	/* XXX */
#ifdef	_LINUX
	(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
#else //_LINUX
	GetSystemTime(&stNow);				//	メッセージ送信時間
	SystemTimeToFileTime(&stNow, &ppvmMsg->ftLastSend);
#endif//_LINUX
	return(1);
}



// MODULE   : PNLWriteReceive()
// ABSTRACT : 書込みの受信
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功
//			  0:未受信
//			 -1:失敗したので終了
// CREATE   : 98-10-11    普家浩文
// UPDATE   : none
/**
* 書込み要求の受信処理を行う関数です \n
* @param HWND hWnd \n
*		I: ウインドウハンドル
* @param PPANEL_RUN_WINDOW pprwGlobal \n
*		I: RUN WINDOW用グローバル構造体のポインタ
* @param PPANEL_RUN_GLOBAL pprgGlobal \n
*		I: RUNグローバル構造体のポインタ
* @param int nPC \n
*		I: PC番号(=0固定)
* @param PPANEL_VLK_MSG ppvmMsg\n
*		I: VLINKSメッセージ通信バッファのポインタ
* @return short 0:未受信/1:書込み応答/-1:通信ｴﾗｰ(現在未使用)
*
* @see PNLMessTimerProc()
*
*/
int WINAPI PNLWriteReceive(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
						   PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg)
{
	ASSERT(pprwGlobal != NULL);
	int iRet;
	
	//	書込みの受信
	iRet = PNLWriteReceiveMsg(pprwGlobal, nPC, ppvmMsg);
	if ( iRet == 0 )
	{
		return(0);						//	未受信
	}
	else if ( iRet == -1 )
	{
		//	通信エラーにより終了
		return(-1);						//	終了するので進入フラグはそのまま
	}
	else if ( iRet == 2 )
	{
		//	エラー発生により再送
		pprwGlobal->setcommmode(2);		//	次回は書込み送信
		return(0);						//	終了するので進入フラグはそのまま
	}
	pprwGlobal->setcommmode(0);			//	次回は読み出し送信
	return(1);
}

#ifndef _LINUX
LRESULT CALLBACK PNLErrorDlgProc(HWND hwnd, UINT msg, WPARAM mp1, LPARAM mp2)
{
	switch (msg)
	{
	case WM_INITDIALOG:
		break;
	case WM_DESTROY:
		break;
	default:
		return(FALSE);
	}
	return(TRUE);
}

void PNLCheckCmStatus( PPANEL_RUN_WINDOW pprwGlobal )
{
	ASSERT(pprwGlobal != NULL);

	short nStatus;
	PPANEL_RUN_GLOBAL pprgGlobal;

	pprgGlobal = pprwGlobal->getrunglobal();
	if( pprgGlobal->getdisplaystatus() == 0) return;

	// CMステータスチェック

	nStatus = (short)PNLGetSB(pprgGlobal,64L,0);
	if( nStatus == 0 ){
		if( pprwGlobal->getcmstatus() ){
			//	エラーダイアログ終了
			DestroyWindow( pprwGlobal->geterrorwnd() );
			pprwGlobal->setcmstatus(0);
		}
	}else if( nStatus == 1 ){
		if( pprwGlobal->getcmstatus() == 0 ){
			//	エラーダイアログ表示
			pprwGlobal->seterrorwnd(CreateDialog(
				pprgGlobal->getresourceinstance(),
				MAKEINTRESOURCE(IDD_ERROR),
				pprgGlobal->getmessagewindow(),
				(DLGPROC)PNLErrorDlgProc ));
			pprwGlobal->setcmstatus(1);
		}
	}
}
#endif /* _LINUX */
