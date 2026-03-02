// ============================================================================
// @(h) VSMEMMSG.cpp

//	
//	共有メモリアクセス関数(メッセージ通信)
//	

// 修正履歴	2000/11/10 メモリアロケートエラー時の戻り値を変更(-12へ)

#ifndef TRACE
#if 1
#define TRACE printf
#else
inline void TRACE(...){}
#endif
#endif

#include "IPSSCommonInclude.h"
#include "AptComDef.h"
#include "nsconst.h"
#include "TagUtl.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;

#ifndef FINS_COMM
static unsigned long lKeep;
#endif




#ifdef CHK_TIM
short nScanCnt = 0;
#endif

/**
 * PNLStartMonitor()\n
 * 通信I/F対してにデバイスの登録し、モニタを開始する関数です
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ
 * @param int nPC \n
 * 			I: PC番号（現状０固定）
 * @param int nMode \n
 * 			I: 画面切替フラグ（0：Page切り換え後／1:Frame切り換え後)
 *
 * @return long 1:正常終了 / 0:異常終了  \n
 *
 * @see PNLPageStart()
 * @note
* @todo 1. 2004.02.02 NSV6:常時ﾛｸﾞ分は、別ﾀｽｸで登録されているのでその分考慮してﾛｰｶﾙﾃﾞﾊﾞｲｽ数をﾁｪｯｸする。
* @todo 2. 2004.11.16 NSV603C:通信性能改善(ﾓﾆﾀ０件なので全処理開始)
*/
int WINAPI PNLStartMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nPC,int nMode)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);

	int nCM;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	size_t sz;
	
#ifdef _LINUX
	void *pGlobal;							// SendMesage対策
#endif

	TRACE0(("--- PNLStartMonitor Start nMode=%d\n", nMode));
	
	pprgGlobal = pprwGlobal->getrunglobal();
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();
	if(ppvmMsg == NULL) return(0);
	
	//	CMは0番のみ
	nCM = 0;
#ifdef _LINUX
	if(pprgGlobal->gettestmode()) return 1;
#endif /*  _LINUX */

#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(1);							//	接続していない
#ifdef OLD_TEST
	}
#endif

	short nWcnt,nTotal;
	nTotal = 0;
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			nTotal += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}
	
	TRACE0(("PNLStartMonitor(nMode=%d) "
			"nTotal=%d,DevNum=%d(0:%d),TrendFlag=%X\n",
			nMode, nTotal,
			pprwGlobal->getlocaldevnum(nCM),
			pprgGlobal->getchildrunwindow(0)->getlocaldevnum(0),
			wincmn->getnLoadDefaultTrend()));

#ifdef _LINUX
	/* 2001.12.26 add by S.Nakata :性能改善モニタ登録なしならすぐ描画 */
	/* 画面切替時のみ初期描画フラグを操作する 2002.01.06 T.Shimizu */
	if( nMode == 0 ){
		if( nTotal==0 )	pprgGlobal->setcompletefirstdraw(TRUE);
		else 			pprgGlobal->setcompletefirstdraw(FALSE);
		pprgGlobal->setCompleteNormalDraw(FALSE);
/*PNLSelectPageで描画１回目フラグをONする 2002.01.06 T.Shimizu*/
	}


#endif /* _LINUX */
	// [APT05-048]画面切換時にフォーカスをセットする場合,テンポラリ入力部品に不定な値が表示される件対応
	// モニタ開始時にモニタ完了フラグを下ろす
	pprgGlobal->setMonitorDone( FALSE );

	///	todo . 2005.06.24 Connectingから転送準備中表示しようとしてﾛｯｸする不具合修正
	/// ※Childで初期化するようにしたが念のためここでも初期化
	ppvmMsg->ulRcvSize[nPC][nCM] = 0;
	
	/// todo 1. NSV6:常時ﾛｸﾞﾓﾆﾀ別ﾀｽｸ化対応
	if ( nTotal == 0 ) {
		ppvmMsg->wLocal[nPC][nCM] = 0;		// NSV6:初期化しておく
		ppvmMsg->prmVal[nPC][nCM] = NULL;
		/// todo 1. NSV6: ﾓﾆﾀ制御処理追加
		/// todo 2. [NSV603C] 通信性能改善(ﾓﾆﾀ０件なので全処理開始)
		int nMonFlag=(MONITOR_MASK|USUAL_MONITOR_MASK|SBSW_MASK|SCHEDULER_MASK);
///		int nMonFlag=(MONITOR_MASK|USUAL_MONITOR_MASK|SBSW_MASK);
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		pudData.setprwGlobal(pprwGlobal);
		if( 0 != wincmn->getnSysMenuFlag() ){
			nMonFlag=(MONITOR_MASK|SCHEDULER_MASK);	// ｼｽﾃﾑﾒﾆｭｰ画面切換時は、画面ﾓﾆﾀのみ
		}
//printf("PNLStartMonitor(%d) PNLStartMonitorControl[nMonFlag=0x%X]\n",nTotal,nMonFlag);
		if( PNLStartMonitorControl(&pudData, nMonFlag ) < 1 ) {
				return(-1);
		}
		return(1);							//	通信デバイスが無い
	} else {
		PANEL_USER_DLL pudData;
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprwGlobal->getrunglobal());
		nTotal+=PNLCountDlogLocalDev(&pudData,0);
	}
	if ( nTotal > MAX_COMM_LOCAL ){		// 00.11.1 K.Konomi 点数チェック
		if(pprgGlobal->getrunwindow())	// 00.12.6 K.Konomi 画面をデフォルト色で描きなおす
			InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
		pprgGlobal->getchildrunwindow(0)->setoncommok(0);
#ifdef _LINUX
		wincmn->setnNoMoveMsgBox(TRUE);			// 00.12.6 K.Konomi MsgBox移動禁止フラグON
#endif
		PNLFrameContinIDUlong(pprgGlobal, IDS_LOCAL_OVER, MAX_COMM_LOCAL);
#ifdef _LINUX	// 00.10.11 K.Konomi エラー後はシステムメニューへ
		wincmn->setnNoMoveMsgBox(FALSE);			// 00.12.6 K.Konomi MsgBox移動禁止フラグOFF
		/* 入力中の場合を考慮し入力中フラグクリア 2000.11.09 T.Shimizu */
		pprgGlobal->getchildrunwindow(0)->setoninput(0);
		if ( pprgGlobal->getchildrunwindow(0)->getcursor() != NULL ){
			pprgGlobal->getchildrunwindow(0)->getcursor()->nInput = 0;
		}
		wincmn->setPageChangePostedFlag(FALSE);	// 強制的にページ切換
		pGlobal = pprgGlobal;					/* 00.11.6 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
		SystemDialogClose(0);					// 00/11/04 ﾎﾟｯﾌﾟｱｯﾌﾟ画面をｸﾛｰｽﾞする
		pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
		/* 00/10/21
		/// 異常ﾀﾞｲｱﾛｸﾞ表示中に転送画面が起動される場合があるので、その場合は、
		/// システムメニューへいってはいけない。
		*/
		if( wincmn->getnSysMenuFlag() != SYS_TENSO_IDOL_PAGE ) {
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
		}
#endif
		pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
		return(0);
	}

	//	セマフォ取得
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	
	//	ここで、ローカルデバイス個数をセット
	ppvmMsg->wLocal[nPC][nCM] = pprwGlobal->getlocaldevnum(nCM);	//	個数
	for(nWcnt = 1; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			ppvmMsg->wLocal[nPC][nCM] += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			ppvmMsg->wLocal[nPC][nCM] += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}
	//	通信データ値保管メモリ取得
	sz = sizeof(RECV_MON) * ppvmMsg->wLocal[nPC][nCM];
	ppvmMsg->prmVal[nPC][nCM] = (PRECV_MON)malloc(sz);
	if ( ppvmMsg->prmVal[nPC][nCM] == NULL )
	{
		//	メモリ確保に失敗
		InvalidateRect( pprwGlobal->getwnd(), NULL, TRUE );
		pprwGlobal->setonerrormes(1);		//	通信エラーダイアログ表示中
		PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY, PLACE_COMV);
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
 		pprwGlobal->setonerrormes(0);
 		return(-12);
	}
	memset(ppvmMsg->prmVal[nPC][nCM], 0, sz);
	
	//	デバイスの登録
	ppvmMsg->ulRcvSize[nPC][nCM] = 0;
	// 2003.10.18 表示中ﾃﾞｰﾀﾛｸﾞ対応
	WORD wLocalDev=pprgGlobal->getchildrunwindow(0)->getlocaldevnum(nCM);
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			;
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
		} else {
			continue;
		}
		PNLSetLocalDeviceAll(pprwGlobal, nPC, nCM, ppvmMsg->prmVal[nPC][nCM],
				&ppvmMsg->ulRcvSize[nPC][nCM], 
				(PENT_MON_HOST)((char *)ppvmMsg->acRxTxCM + sizeof(WORD)),nMode);
	}
	// 2003.10.18 表示中ﾃﾞｰﾀﾛｸﾞ対応
	// PopUpを閉じた場合、点数が減った場合減算する
	if( wLocalDev>pprgGlobal->getchildrunwindow(0)->getlocaldevnum(nCM) ) {
		ppvmMsg->wLocal[nPC][nCM] -= (wLocalDev-pprgGlobal->getchildrunwindow(0)->getlocaldevnum(nCM));
	}
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	memmove((char *)ppvmMsg->acRxTxCM,  &ppvmMsg->wLocal[nPC][nCM], 
															sizeof(WORD));
	//	通信サイズは、各デバイスのフラグ分増える
	ppvmMsg->ulRcvSize[nPC][nCM] = ppvmMsg->ulRcvSize[nPC][nCM] + 
												ppvmMsg->wLocal[nPC][nCM];
	
	ReleaseMutex(ppvmMsg->hVal);

	//	モニタ登録
	if ( PNLEntmon(pprwGlobal, nCM, nPC) != 1 )
	{
		//	モニタ登録に失敗
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(0);
	}
	
	ReleaseMutex(ppvmMsg->hRxTxCM);

	pprwGlobal->setcommmode(0);			//	初回は送信
	return(1);
}


/**
 * PNLStopMonitor()\n
 * 通信I/F対してにデバイスの登録を解除する関数です
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ
 * @param int nPC \n
 * 			I: PC番号（現状０固定）
 *
 * @return long 1:正常終了 / 0:異常終了  \n
 *
 * @see PNLPageEnd()
 * @note
 * @todo 1. 2005.02.16 [WinRun] テストラン クラス化
 * @note	2005-03-14	[WinRun]テストモード処理移植 \n
*/
int WINAPI PNLStopMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);

	int nCM;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	
	pprgGlobal = pprwGlobal->getrunglobal();
	TRACE0(("--- PNLStopMonitor DevNum=%d,TrendFlag=%X\n",
			pprgGlobal->getchildrunwindow(0)->getlocaldevnum(0),
			wincmn->getnLoadDefaultTrend()));

	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();
	nCM = 0;

#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(1);							//	接続していない
#ifdef OLD_TEST
	}
#endif

	pprgGlobal = pprwGlobal->getrunglobal();
	
	//	通信データ値保管メモリ開放
	if ( ppvmMsg->prmVal[nPC][nCM] != NULL )
		free(ppvmMsg->prmVal[nPC][nCM]);
	ppvmMsg->prmVal[nPC][nCM] = NULL;
	
	//	モニタ登録解除
	if ( PNLDisentmon(pprwGlobal, nCM, nPC) != 1 )
		return(0);

	return(1);
}


/**
 * PNLConnectCm()\n
 * 通信I/F（CM）と接続を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param int nCM \n
 *         I: CM番号（現在0固定)
 * @param int nPC \n
 *         I: nPC番号（現在0固定)
 *
 * @return int	処理結果\n
 *				   1:成功 \n
 *				   0:失敗\n
 *				   -1:失敗したので終了
 * @see PNLChildWndProc()
 * @todo 1. 2004.02.11 NSV6:異常処理削除
 * @todo 2. 2004.11.30 [NSv620]通信性能改善対応
*/
int WINAPI PNLConnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nCM >= 0);
	ASSERT(nPC >= 0);

	int iRet;
	ULONG ulRet;
	ULONG ulNum;
	ULONG ulMesIdRec;
	char acRet[10];
	PPANEL_VLK_MSG ppvmMsg;			//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

#ifdef OLD_TEST
	if(pprgGlobal->gettestmode())
		ppvmMsg->bConnectCM[nPC][nCM] = 2;	// テストモードの時は接続しない
#endif

	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 1 )
		return(1);							//	接続済み
	
	if ( pprgGlobal->getprojectdata()->localDevice[nCM].szCMDLL[0] == '\0' )
		return(1);							//	CM指定なし
	
	//	接続要求送信
	ppvmMsg->ulSequence[nPC][nCM] = (nPC + 1) * ( nCM + 1);
	
	/// todo 2. [NSV620]ﾃﾞｰﾀﾛｸﾞｻﾝﾌﾟﾘﾝｸﾞ周期を渡す
	/// todo 2. [NSV620]�ް�۸޻����ݸގ�����n��
	long lInterval=PNLGetDatalogInterval(pprgGlobal);
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_CONNECT, FUNC_CONNECT, 
							ppvmMsg->ulSequence[nPC][nCM], 
							sizeof(lInterval), (char *)&lInterval,
							0, pprgGlobal->getvlinks(nPC), 
							PLACE_CNCT_SEND, nPC, 1);

	if ( iRet != 1 )
		return(iRet);
	
	//	接続要求受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							   &ulNum, acRet, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_CNCT_RECV1, nPC);
		if ( iRet != 1 && iRet != 2)
			return(iRet);
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_CNCT_RECV1);
			return(0);
#endif
		}
		if ( ulRet != 0x0L )
		{
			// todo 1.
			return(-1);
		}
		ppvmMsg->bConnectCM[nPC][nCM] = 1;
		break;
	}
	//  メッセージ通信高速化対応 >>
	//	接続要求送信
	ppvmMsg->ulSequence[nPC][nCM] = (nPC + 1) * ( nCM + 1);
	
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_CONNECT, FUNC_VTMEXTEND, 
							ppvmMsg->ulSequence[nPC][nCM],
						   0L, NULL, 0L, pprgGlobal->getvlinks(nPC),
							PLACE_CNCT_SEND, nPC, 0);
	if ( iRet != 1 )
		return(iRet);
	
	//	接続要求受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							   &ulNum, acRet, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_CNCT_RECV1, nPC);
		if ( iRet != 1 && iRet != 2)
			return(iRet);
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
//			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_CNCT_RECV1);
			return(0);
#endif
		}
		if ( ulRet == 0x0L )
		{
			pprwGlobal->setnewmsgcomm(1);	// SMEM経由のメッセージ通信サポート有り
		} else {
			pprwGlobal->setnewmsgcomm(0);
		}
		break;
	}
	//  メッセージ通信高速化対応 <<
	return(1);
}


/**
 * PNLDisconnectCm()\n
 * 通信I/F（CM）と接続解除を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param int nCM \n
 *         I: CM番号（現在0固定)
 * @param int nPC \n
 *         I: nPC番号（現在0固定)
 *
 * @return int	vlinks リターンコード (0:成功)
 * @see PNLChildWndProc()
 * todo 1. 2004.02.11 NSV6:異常処理削除
*/
int WINAPI PNLDisconnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nCM >= 0);
	ASSERT(nPC >= 0);

	int iRet;
	ULONG ulRet;
	ULONG ulNum;
	ULONG ulMesIdRec;
	char acRet[10];
	PPANEL_VLK_MSG ppvmMsg;			//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	//	モニタ登録解除
	if ( PNLDisentmon(pprwGlobal, nCM, nPC) != 1 ){
		return(0);
	}

	//	接続解除要求送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_CONNECT, FUNC_DISCONNECT, 
							ppvmMsg->ulSequence[nPC][nCM],
						   0L, NULL, 0L, pprgGlobal->getvlinks(nPC),
							PLACE_DCNCT_SEND, nPC, 0);
	if ( iRet != 1 )
		return(iRet);
	
	//	接続解除要求受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_DCNCT_RECV1, nPC);
		if ( iRet != 1 && iRet != 2)
			return(iRet);
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
//			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_DCNCT_RECV1);
			return(0);
#endif
		}
		if ( ulRet != 0x0L )
		{
			return(-1);
		}
		ppvmMsg->bConnectCM[nPC][nCM] = 0;
		break;
	}
	return(1);
}


/**
 * PNLEntmon()\n
 * モニタ登録を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param int nCM \n
 *         I: CM番号（現在0固定)
 * @param int nPC \n
 *         I: nPC番号（現在0固定)
 *
 * @return int	1:成功 / 0:失敗 /-1:失敗したので終了
 * @see PNLStartMonitor()
 * @note TestRunは、共有ﾒﾓﾘｻｰﾊﾞと接続／RunTimeは接続ﾌﾗｸﾞONするのみ
 * @todo 1. 2004.02.11 NSV6:異常処理削除\n
 * @todo 2. 2004.04.02 NSV6:ﾓﾆﾀ制御処理追加\n
 * @todo 3. 2004.11.16 NSV603C:通信性能改善(ﾓﾆﾀ０件なので全処理開始)\n
 * @todo 4. 2006.09.15 [NSV670]NT互換標準化\n
*/
int WINAPI PNLEntmon(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nCM >= 0);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	WORD wLocal;							//	登録ローカルデバイス個数
	CHAR *pcRxTxCM;
	int iRet;
	ULONG ulSize;
	char acRet[10];
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	if( pprgGlobal == NULL ){ return 1; }
	
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0) pprwGlobal = pprgGlobal->getchildrunwindow(0);

	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	short nWcnt,nTotal;
	nTotal = 0;
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			nTotal += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}
//printf("PNLEntmon nTotal=%d,SysFlag=%d,crntPage=%d,getcrntpage=%d\n",nTotal,wincmn->getnSysMenuFlag(),pprwGlobal->getcrntpage());
	if ( nTotal == 0 ) {
		/// todo 2. NSV6: ﾓﾆﾀ制御処理追加(通常全てのﾓﾆﾀ開始)
		/// todo 3. [NSV603C] 通信性能改善(ﾓﾆﾀ０件なので全処理開始)
		int nMonFlag=(MONITOR_MASK|USUAL_MONITOR_MASK|SBSW_MASK|SCHEDULER_MASK);
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		pudData.setprwGlobal(pprwGlobal);
		if( 0 != wincmn->getnSysMenuFlag() ){
			nMonFlag=(MONITOR_MASK|SCHEDULER_MASK);		// ｼｽﾃﾑﾒﾆｭｰ画面切換時は、画面ﾓﾆﾀのみ
		}
//printf("PNLEntmon(%d) PNLStartMonitorControl[nMonFlag=0x%X]\n",nTotal,nMonFlag);
		if( PNLStartMonitorControl(&pudData, nMonFlag ) < 1 ) {
				return(-1);
		}
		return(1);							//	通信デバイスが無い
	}
	wLocal = ppvmMsg->wLocal[nPC][nCM];		//	登録ローカルデバイス個数
	pcRxTxCM = ppvmMsg->acRxTxCM;			//	通信バッファ

											//	登録個数
	memmove(pcRxTxCM, &wLocal, sizeof(WORD));
	
	ulSize = sizeof(WORD) + sizeof(ENT_MON_HOST) * wLocal;
	
	//	登録メッセージの送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
//#ifndef _LINUX
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONADD1,
			ppvmMsg->ulSequence[nPC][nCM], ulSize, pcRxTxCM,
						   0, pprgGlobal->getvlinks(nPC), 
			PLACE_MON_SEND, nPC, wLocal);
	if ( iRet != 1 )
		return(iRet);
	
	//	登録メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_MON_RECV1, nPC);
		if ( iRet != 1 && iRet != 2)
			return(iRet);
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
			return(0);
#endif
		}
		if ( ulRet != 0x0L )
		{
			return(-1);
		}
		break;
	}
	
	//	モニタの開始メッセージの送信
	/// todo 2. NSV6: ﾓﾆﾀ制御処理追加(通常全てのﾓﾆﾀ開始)
	/// todo 3. [NSV603C] 通信性能改善(SB/SWとスケジューラは、ﾓﾆﾀ完了後開始)
	int nMonFlag=(MONITOR_MASK|USUAL_MONITOR_MASK);
	PANEL_USER_DLL pudData;
	pudData.setprgGlobal(pprgGlobal);
	pudData.setprwGlobal(pprwGlobal);
	if( pprgGlobal->getNexTSPLCCheck() ){
			nMonFlag |= SBSW_INIT_MASK;
		}
	if( 0 != wincmn->getnSysMenuFlag() ){
		nMonFlag=MONITOR_MASK;				// ｼｽﾃﾑﾒﾆｭｰ画面切換時は、画面ﾓﾆﾀのみ

		///todo4. 2006.09.15 [NSV670]NT互換標準化 NT互換であることをcprocへ通知
		if(pprgGlobal->getntcompatible() > 0){
			nMonFlag |= NT_COMPATIBLE_MASK;
		}
		if( pprgGlobal->getNexTSPLCCheck() ){
					nMonFlag |= SBSW_INIT_MASK;
				}

	}
	if( PNLStartMonitorControl(&pudData, nMonFlag ) < 1 ) {
			return(-1);
	}
	// メッセージ通信高速化対応
	if(pprwGlobal->getnewmsgcomm()){
		ulRet = 0;		// モニタ点数を０にしておく
		iRet = VLA_WriteN(SMEM_VTM, 2*1024, sizeof(long)/sizeof(short),
						  (short*)&ulRet,0L, pprgGlobal->getvlinks(nPC));
	}
	// メッセージ通信高速化対応

//#endif //_LINUX
	return(1);
}

/**
 * PNLDisentmon()\n
 * モニタ登録解除を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ 
 * @param int nCM \n
 *         I: CM番号（現在0固定)
 * @param int nPC \n
 *         I: nPC番号（現在0固定)
 *
 * @return int	1:成功 / 0:失敗 /-1:失敗したので終了
 * @see PNLStopMonitor()
 * todo 1. 2004.02.11 NSV6:異常処理削除
 * todo 2. 2004.04.02 NSV6:ﾓﾆﾀ制御処理追加
 * todo 3. 2004.11.16 NSV603C:通信性能改善(SB/SWとスケジューラは、ﾓﾆﾀ完了後開始)
**/
int WINAPI PNLDisentmon(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nCM >= 0);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	char acRet[10];
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	short nWcnt,nTotal;
	nTotal = 0;
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			nTotal += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}

//printf("PNLDisentmon nTotal=%d,SysFlag=%d,crntPage=%d,getcrntpage=%d\n",nTotal,wincmn->getnSysMenuFlag(),pprwGlobal->getcrntpage());
	///	モニタ停止メッセージの送信
	/// todo 2. NSV6: ﾓﾆﾀ制御処理追加(ｼｽﾃﾑﾒﾆｭ-画面は、全て停止)
	/// todo 3. [NSV603C] 通信性能改善(SB/SWとスケジューラは、ﾓﾆﾀ完了後開始)
	int nMonFlag=(MONITOR_MASK|SBSW_MASK|SCHEDULER_MASK);	// 通常ﾓﾆﾀとSB/SWのみ停止
//	int nMonFlag=(MONITOR_MASK);	// 通常ﾓﾆﾀのみ停止
	PANEL_USER_DLL pudData;
	pudData.setprgGlobal(pprgGlobal);
	pudData.setprwGlobal(pprwGlobal);
	if( 0 != wincmn->getnSysMenuFlag() ){
	      nMonFlag=(MONITOR_MASK|SCHEDULER_MASK|USUAL_MONITOR_MASK|SBSW_MASK);

// 2006.03.08	[NSV623A]NT互換開発
		if(pprgGlobal->getntcompatible() > 0){
			nMonFlag |= NT_COMPATIBLE_MASK;
		}

	}
	pprgGlobal->setdisplaystatus(0);		// 表示ﾌﾗｸﾞﾘｾｯﾄ
	if( PNLStopMonitorControl(&pudData, nMonFlag ) < 1 ) {
		return(-1);
	}
	
	if ( nTotal == 0 ) {
		return(1);							//	通信デバイスが無い
	}
	//	登録解除メッセージの送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONCLEAR,
			ppvmMsg->ulSequence[nPC][nCM], 0, NULL,
						   0, pprgGlobal->getvlinks(nPC), 
			PLACE_DMON_SEND, nPC, 0);
	if ( iRet != 1 )
		return(iRet);
	
	//	登録解除メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_DMON_RECV1, nPC);
		if ( iRet != 1 && iRet != 2)
			return(iRet);
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
//			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_DMON_RECV1);
			return(0);
#endif
		}
		if ( ulRet != 0x0L )
		{
			return(-1);
		}
		break;
	}
#if 0
	//	登録解除メッセージの送信(SB/SW)
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_SBSWCLEAR,
			ppvmMsg->ulSequence[nPC][nCM], 0, NULL,
						   0, pprgGlobal->getvlinks(nPC), 
			PLACE_DMON_SEND, nPC, 0);
	if ( iRet != 1 )
		return(iRet);
	
	//	登録解除メッセージの受信(SB/SW)
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_DMON_RECV1, nPC);
		if ( iRet != 1 && iRet != 2)
			return(iRet);
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
//			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_DMON_RECV1);
			return(0);
#endif
		}
		if ( ulRet != 0x0L )
		{
			return(-1);
		}
		break;
	}
#endif
	//  メッセージ通信高速化対応
	if(pprwGlobal->getnewmsgcomm()){
		iRet = VLA_ReadN(SMEM_VTM, 2*1024, sizeof(long)/sizeof(short),
						 (short*)&ulRet,0L, pprgGlobal->getvlinks(nPC));
		memset( ppvmMsg->acRxTxCM,0,sizeof(ppvmMsg->acRxTxCM));
		iRet = VLA_WriteN(SMEM_VTM, 2*1024+sizeof(long)/sizeof(short), ulRet,
						  (short*)ppvmMsg->acRxTxCM,0L, pprgGlobal->getvlinks(nPC));
		ulRet = 0;		// モニタ点数を０にしておく
		iRet = VLA_WriteN(SMEM_VTM, 2*1024, sizeof(long)/sizeof(short),
						  (short*)&ulRet,0L, pprgGlobal->getvlinks(nPC));
	}
	//  メッセージ通信高速化対応
	return(1);
}



/**
 * PNLRequestMon()\n
 * モニタ値の取得要求を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ 
 * @param int nPC \n
 *         I: nPC番号（現在0固定)
 *
 * @return int	1:成功 / 0:失敗 /-1:失敗したので終了
 * @see PNLReadSend()
 * @note 
 * @todo 1. 2005.02.14:APT04-165不具合修正(ﾓﾆﾀ0件、常時ﾛｸﾞが0件以上のときは、ﾓﾆﾀしておく)
*/
int WINAPI PNLRequestMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	int nCM;
	PPANEL_RUN_GLOBAL pprgGlobal;
	WORD wSend[2];
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

	if ( pprwGlobal->getonerrormes() == 1 )		//	メッセージエラー中はだめ
		return(1);
	
	if ( pprgGlobal->getonerror() == 1 )		//	共有メモリエラー中はだめ
		return(1);
	
	nCM = 0;
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	short nWcnt,nTotal;
	nTotal = 0;
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			nTotal += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}
	/// todo 1. APT04-165 常時ﾛｸﾞの点数もｶｳﾝﾄし0件以上であればﾓﾆﾀしておく
	PANEL_USER_DLL pudData;
	pudData.setprgGlobal(pprgGlobal);
	pudData.setprwGlobal(pprwGlobal);
	nTotal+=PNLCountDlogLocalDev(&pudData,0);
	if ( nTotal == 0 )
		return(1);							//	通信デバイスが無い

	//	セマフォの取得
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他

	//	モニタ値の要求を送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	wSend[0] = 0;							//	要求先頭
	wSend[1] = ppvmMsg->wLocal[nPC][nCM];	//	要求個数
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONREQ,
			ppvmMsg->ulSequence[nPC][nCM], sizeof(wSend), (char *)wSend,
						   0, pprgGlobal->getvlinks(nPC), 
			PLACE_READ_SEND, nPC, wSend[1]);

	ReleaseMutex(ppvmMsg->hRxTxCM);

	if ( iRet != 1 )
		return(iRet);
	
	return(1);
}



/**
 * PNLReceiveMon()\n
 * モニタ値の取得結果を受信処理を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ 
 * @param int nPC \n
 *         I: nPC番号（現在0固定)
 *
 * @return int	1:成功 / 0:失敗 /-1:失敗したので終了 / 2:通信データなし
 * @see PNLReadReceive()
 * @todo 1. 2004.02.11 NSV6:異常処理削除
 * @todo 2. 2005.02.14 APT04-165不具合修正(ﾓﾆﾀ0件、常時ﾛｸﾞが0件以上のときは、ﾓﾆﾀしておく)
 * @todo 3. 2007.11.20 [NSV700E] 2ワードアドレス対応 データの参照位置を変える
**/
int WINAPI PNLReceiveMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	int nCM;
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;
	int i;
	char *p;
	WORD wSize;
	__TIMESTMP__ tsNow;
#ifdef	_LINUX
	unsigned long ulCalc;
#else //_LINUX
	SYSTEMTIME stNow;
	unsigned __int64 ulCalc;
#endif//_LINUX
	
	pprgGlobal = pprwGlobal->getrunglobal();
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( pprwGlobal->getonerrormes() == 1 )		//	メッセージエラー中はだめ
		return(1);
	
	if ( pprgGlobal->getonerror() == 1 )		//	共有メモリエラー中はだめ
		return(1);
	
/* テストモードの場合は戻る 2000.09.09 */
	if ( pprgGlobal->gettestmode() == 1 )		//	テストモード中は戻る
		return(1);

	nCM = 0;
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	short nWcnt,nTotal;
	nTotal = 0;
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			nTotal += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}
	/// todo 1. APT04-165 常時ﾛｸﾞの点数もｶｳﾝﾄし0件以上であればﾓﾆﾀしておく
	PANEL_USER_DLL pudData;
	pudData.setprgGlobal(pprgGlobal);
	pudData.setprwGlobal(pprwGlobal);
	nTotal+=PNLCountDlogLocalDev(&pudData,0);
	if ( nTotal == 0 )
		return(1);							//	通信デバイスが無い

	//	セマフォの取得
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);	//	データバッファ使用排他
	
	//	モニタ要求の結果を受信
	ulNum = ppvmMsg->ulRcvSize[nPC][nCM];	//	受信データは送信時計算した値
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, ppvmMsg->acRxTxCM,100,
							   pprgGlobal->getvlinks(nPC),
							PLACE_READ_RECV1, nPC);
		if ( iRet == -1 || iRet == 2)
		{
			//	エラー終了
			//	セマフォの開放
			ReleaseMutex(ppvmMsg->hVal);
			ReleaseMutex(ppvmMsg->hRxTxCM);
			return(iRet);
		}
		else if ( iRet == 0 )
		{
			//	受信データが来ていない
			//	受信タイムアウトをチェック
			ReleaseMutex(ppvmMsg->hVal);
			ReleaseMutex(ppvmMsg->hRxTxCM);
			
			//	今の時間
/* XXX */
#ifdef	_LINUX
			(void)_os_getime( &tsNow.time, &tsNow.tick );
#else //_LINUX
			GetSystemTime(&stNow);
			SystemTimeToFileTime(&stNow, &tsNow);
#endif//_LINUX
			
			//	差分
			ulCalc = PNLTimeMinus(&tsNow ,&ppvmMsg->tsLastSend);
			if ( ulCalc > pprgGlobal->getmessagecommtime() )
			{
				//	終了確認
				if ( PNLRetryConfirmMes(pprwGlobal, nPC, nCM, 
							SMEM_ERR_REC_NODATA,
							PLACE_READ_RECV1) == -1 )
					return(-1);
				//	もう少し待つ
/* XXX */
	#ifdef	_LINUX
				(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
#else //_LINUX
				GetSystemTime(&stNow);			//	メッセージ送信時間
				SystemTimeToFileTime(&stNow, &ppvmMsg->ftLastSend);
#endif//_LINUX
				return(2);
			}
			
			return(0);
		}
		
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
//			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_READ_RECV1);
			return(0);
#endif
		}
		if ( ulRet != 0x0L )
		{
			//	セマフォの開放
			ReleaseMutex(ppvmMsg->hVal);
			ReleaseMutex(ppvmMsg->hRxTxCM);
			return(-1);
		}
		break;
	}
	
	//	受信データの解析
	//	セマフォの取得
#ifdef _LINUX	/* 00/09/22 マクロでゴミが出る件修正 */
	if(!pprwGlobal->getcommwaitflag()) {
#endif /* _LINUX */
		prmVal = ppvmMsg->prmVal[nPC][nCM];
		p = (char *)ppvmMsg->acRxTxCM;
		if(prmVal != NULL){		// 00.9.12 K.Konomi Null checkを追加 popup close処理でNULLになっている事がある

			// [APT05-048]画面切換時にフォーカスをセットする場合,テンポラリ入力部品に不定な値が表示される件対応
			// 全データが受信済みかを確認し、済んでいればモニタ完了フラグをONする
			BOOL bMonitorDone = TRUE;

			for ( i = 0 ; i < (int)ppvmMsg->wLocal[nPC][nCM] ; i++, prmVal++ )
			{
				//	dataRx‚Íunion‚È‚Ì‚ÅŒ^‚ÉŠÖŒW‚È‚­wData‚É“]‘—‚·‚é
							char*	buf = (char*)&prmVal->dataRx.wData;

							switch( prmVal->nType ){
							case TYPE_LINT:
							case TYPE_ULINT:
							case TYPE_DOUBLE:
								wSize = sizeof(double);
								prmVal->nValid = (WORD)(p[2] & p[5] & p[8] & p[11]);
								if ( prmVal->nValid ){
									buf[0] = p[0];
									buf[1] = p[1];
									buf[2] = p[3];
									buf[3] = p[4];
									buf[4] = p[6];
									buf[5] = p[7];
									buf[6] = p[9];
									buf[7] = p[10];
								}
								p += 12;
								break;
							case TYPE_ULONG:
							case TYPE_LONG:
							case TYPE_FLOAT:
								wSize = sizeof(LONG);
								prmVal->nValid = (WORD)(p[2] & p[5]);
								if ( prmVal->nValid ){
									buf[0] = p[0];
									buf[1] = p[1];
									buf[2] = p[3];
									buf[3] = p[4];
								}
								p += 6;
								break;
							default:
								wSize = sizeof(WORD);
								prmVal->nValid = (WORD)p[2];
								if (prmVal->nValid){
									// todo 3.
									if( prmVal->nLow ){
										// validƒ`ƒFƒbƒN
										if( ( WORD )p[5] ){
											buf[0] = p[3];
											buf[1] = p[4];
										}
									}else{
										buf[0] = p[0];
										buf[1] = p[1];
									}
								}
								p += 3;
							}

				TRACE9(("prmVal nType=%d,valid=%d,size=%d,wData=%d,lData=%d\n", prmVal->nType,prmVal->nValid, wSize, prmVal->dataRx.wData,prmVal->dataRx.lData));

				if(prmVal->nSend==1){
					prmVal->nSend = 0;			// 送信したデータがちゃんと読めた
				}
				// 2004.06.01 [NSV6] 送受信ﾃﾞｰﾀ同期する仕組み実装
				if(prmVal->nSetReady){
					if( memcmp(&prmVal->dataRx.wData, &prmVal->dataTx.wData, wSize) ) {
							prmVal->nValid=0;			// まだ読めていないので未受信にしておく
					} else {
							prmVal->nSetReady = 0;		// 送信したデータがちゃんと読めた
					}
				}

				if( !prmVal->nValid ){
					bMonitorDone = FALSE;
				}	
			}

			pprgGlobal->setMonitorDone( bMonitorDone );	
		}
#ifdef _LINUX	/* 00/09/22 マクロでゴミが出る件修正 */
	}
#endif /* _LINUX */
	ReleaseMutex(ppvmMsg->hVal);
	ReleaseMutex(ppvmMsg->hRxTxCM);
	
	return(1);
}

#ifndef _LINUX
// MODULE   : PNLReceiveMonSmem()
// ABSTRACT : モニタ値の取得結果を受信(Smem経由)
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
//			  2:通信データなし
// CREATE   : 99-06-21    K.Konomi
// UPDATE   : none
int WINAPI PNLReceiveMonSmem(PPANEL_RUN_WINDOW pprwGlobal, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	int nCM;
	ULONG ulNum;
	ULONG ulRet;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;
	int i;
	char *p;
	WORD wSize;
	
	pprgGlobal = pprwGlobal->getrunglobal();

	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0)
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( pprwGlobal->getonerrormes() == 1 )		//	メッセージエラー中はだめ
		return(1);
	
	if ( pprgGlobal->getonerror() == 1 )		//	共有メモリエラー中はだめ
		return(1);
	
	nCM = 0;
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	short nWcnt,nTotal;
	nTotal = 0;
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			nTotal += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}
	if ( nTotal == 0 )
		return(1);							//	通信デバイスが無い

	//	セマフォの取得
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);	//	データバッファ使用排他
	
	//	モニタ要求の結果を受信
	ulNum = ppvmMsg->ulRcvSize[nPC][nCM];	//	受信データは送信時計算した値
	ulRet = 0;
	iRet = VLA_ReadN(SMEM_VTM, 2*1024, sizeof(long)/sizeof(short),
					 (short*)&ulRet,0L, pprgGlobal->getvlinks(nPC));
	if ( iRet == -1  || ulRet==0){
		//	エラー終了
/* XXX */
		//	セマフォの開放
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(iRet);
	}
	iRet = VLA_ReadN(SMEM_VTM, 2*1024+sizeof(long)/sizeof(short),ulRet,
					 (short *)ppvmMsg->acRxTxCM,0L, pprgGlobal->getvlinks(nPC));
	if ( iRet == -1 ){
		//	エラー終了
		//	セマフォの開放
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(iRet);
	}
	//	受信データの解析
	prmVal = ppvmMsg->prmVal[nPC][nCM];
	p = (char *)ppvmMsg->acRxTxCM;
	if(prmVal != NULL){		// 00.9.12 K.Konomi Null checkを追加 popup close処理でNULLになっている事がある
		for ( i = 0 ; i < (int)ppvmMsg->wLocal[nPC][nCM] ; i++, prmVal++ )
		{
			//	data��union�Ȃ̂Ō^�Ɋ֌W�Ȃ�wData�ɓ]������
			char buf[8] = {0, 0, 0, 0, 0, 0, 0, 0};
						switch( prmVal->nType ){
						case TYPE_ULONG:
						case TYPE_LONG:
						case TYPE_FLOAT:
							wSize = sizeof(LONG);
							prmVal->nValid = (WORD)(p[2] & p[5]);
							if (prmVal->nValid){
								buf[0] = p[0];
								buf[1] = p[1];
								buf[2] = p[3];
								buf[3] = p[4];
							}
							p += 6;
							break;
						case TYPE_LINT:
						case TYPE_ULINT:
						case TYPE_DOUBLE:
							wSize = sizeof(double);
							prmVal->nValid = (WORD)(p[2] & p[5] & p[8] & p[11]);
							if ( prmVal->nValid ){
								buf[0] = p[0];
								buf[1] = p[1];
								buf[2] = p[3];
								buf[3] = p[4];
								buf[4] = p[6];
								buf[5] = p[7];
								buf[6] = p[9];
								buf[7] = p[10];
							}
							p += 12;
							break;
						default:
				wSize = sizeof(WORD);
				prmVal->nValid = (WORD)p[2];
				if (prmVal->nValid){
					buf[0] = p[0];
					buf[1] = p[1];
				}
				p += 3;
			}
			//	dataはunionなので型に関係なくwDataに転送する
			memcpy(&prmVal->dataRx.wData, buf, wSize);
			if(prmVal->nSend==1){
				prmVal->nSend = 0;			// 送信したデータがちゃんと読めた
			}
		}
	}
	//	セマフォの開放
	ReleaseMutex(ppvmMsg->hVal);
	ReleaseMutex(ppvmMsg->hRxTxCM);
	
	return(1);
}
#endif /* _LINUX */


/**
 * PNLWriteSendMsg()\n
 * 書込みの送信要求処理を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ 
 * @param int nPC \n
 *         I: nPC番号（現在0固定)
 * @param PPANEL_VLK_MSG ppvmMsg\n
 *         I: VLINKS用メッセージ情報
 *
 * @return int	1:成功 / 0:次回持ち越し /-1:失敗したので終了 / 2:通信データなし
* @todo 1. 2005.03.07[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応(procStruct2String,procStruct2StringIndexﾊﾟﾗﾒｰﾀ追加:ﾓﾆﾀ登録用)
*/
int WINAPI PNLWriteSendMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC, 
											PPANEL_VLK_MSG ppvmMsg)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);
	ASSERT(ppvmMsg != NULL);

	int iRet;
	int nCM;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;
	int i;
	WORD nXmitCount;
	int nPoint;
	WORD wLen;
	long nIndex;	// todo 2.
	_TCHAR szBuf[STRING_MAX];
	PNLLDSTRUCT2STRING procStruct2String;
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex;
	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(pprwGlobal->getrunglobal()->getrunwindow());
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	if ( pprwGlobal->getonerrormes() == 1 )		//	メッセージエラー中はだめ
		return(0);
	
	if ( pprgGlobal->getonerror() == 1 )		//	共有メモリエラー中はだめ
		return(0);
	
	nCM = 0;
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	/// APT02-093(多分) 2002.11.01 mod by S.Nakata
	/// ポップアップ画面２画面以上でON残りが発生する不具合対策
	/// ※prmValの配列個数は、以下の変数に入っているため画面から検索しなくてもよい
	short nTotal;
	nTotal = ppvmMsg->wLocal[nPC][nCM];
	if ( nTotal == 0 )			// 2000.2.15
		return(2);							//	通信デバイスが無い

	//	セマフォの取得
	prmVal = ppvmMsg->prmVal[nPC][nCM];
	if(prmVal == NULL)
		return(-1);			// 不正なﾍﾟｰｼﾞへ切換時 2000.2.22
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);	//	データバッファ使用排他
	
	//	書込み要求をセット 
	nXmitCount = 0;
	nPoint = 2;
	procStruct2String = pprgGlobal->getstruct2string(nCM);
	procStruct2StringIndex = pprgGlobal->getstruct2stringindex(nCM);
	for ( i = 0 ; i < nTotal ; i++ )
	{
		if ( prmVal[i].nXmit == 1 )
		{
			//	書込み要求フラグ有り
// 2006.01.30	[NSV660]nCmNoはマルチベンダ以外で使用不可
//			if ( prmVal[i].paddressV->data.localdevDev.nCmNo != nCM )
//				continue;
			/// todo 1. NSV6:ﾒﾓﾘﾘﾝｸ対応(PTﾒﾓﾘへの書き込みは、すべてIPSSSetMemDataを使用する
			POMRON_DEVICE localDev = (POMRON_DEVICE)&prmVal[i].paddressV->data.localdevDev;
			extern short WINAPI IPSSSetMemData(	void *pHandle,	PADDRESS_NUM paddressV, 
												void *pVal,long lPoints,long lOffset,int nDataType, bool noRetry);
			if (0 == localDev->wHostID){
				if( IPSSSetMemData( &pudData,prmVal[i].paddressV, 
									(void *)&prmVal[i].dataTx.wData, 1, 0, INVALID_CHECK_PTMEM, false ) != 0 ) {
					ReleaseMutex(ppvmMsg->hVal);
					ReleaseMutex(ppvmMsg->hRxTxCM);
					return(-1);					// 書き込み異常
				}
				prmVal[i].nXmit = 0;			// 書き込みﾌﾗｸﾞを落とす
			} else {
				wLen = GetRecvMonDataSize( prmVal[i].nType );

				if(prmVal[i].paddressV->data.localdevDev.bIndex && procStruct2StringIndex){
					// index 付き local device名変換( todo 1. [NSV7])
					nIndex = PNLGetIndex(pprgGlobal,prmVal[i].paddressV->data.localdevDev.nIndexNo, nPC);
					procStruct2StringIndex(&pudData,&prmVal[i].paddressV->data.localdevDev, szBuf,nIndex,0);
				} else {
					procStruct2String(&pudData, &prmVal[i].paddressV->data.localdevDev, szBuf,0);
				}
				//	デバイス名はMBCS
/* XXX */
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, &ppvmMsg->acRxTxCM[nPoint], HOST_ID_LEN, NULL, NULL);
				nPoint += HOST_ID_LEN;
				
				memmove(&ppvmMsg->acRxTxCM[nPoint], &wLen, 2);		//	データ長
				nPoint += 2;
				memmove(&ppvmMsg->acRxTxCM[nPoint], 		 		//	データ
						&prmVal[i].dataTx.wData, wLen);
				nPoint += wLen;
				nXmitCount++;
				prmVal[i].nSend = 1;
				prmVal[i].nXmit = 0;
			}
		}
	}
#if 0
	}
#endif
	ReleaseMutex(ppvmMsg->hVal);
	
	if ( nXmitCount == 0 )
	{
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(2);								//	書き込み要求無し
	}
	
	//	書き込み送信
	memmove(ppvmMsg->acRxTxCM, &nXmitCount, 2);	//	データ数
	
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_WRITE, FUNC_MULTIWRITE,
			ppvmMsg->ulSequence[nPC][nCM], nPoint, ppvmMsg->acRxTxCM,
						   0, pprgGlobal->getvlinks(nPC), 
			PLACE_WRITE_SEND, nPC, nTotal);
	if ( iRet != 1 )
	{
		//	エラー
		for ( i = 0 ; i < nTotal ; i++ )
		{
			//	送信中のものは未送信とする
			if ( prmVal[i].nSend == 1 )
				prmVal[i].nXmit = 1;
			prmVal[i].nSend = 0;
		}
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(iRet);
	}
	
	//	セマフォの開放
	ReleaseMutex(ppvmMsg->hRxTxCM);
	return(1);
}

/**
 * 書込み要求の受信処理を行う関数です \n
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *		I: RUN WINDOW用グローバル構造体のポインタ
 * @param int nPC \n
 *		I: PC番号(=0固定)
 * @param PPANEL_VLK_MSG ppvmMsg\n
 *		I: VLINKSメッセージ通信バッファのポインタ
 * @return short 0:未受信/1:書込み応答/-1:通信ｴﾗｰ(現在未使用)
 *
 * @see PNLWriteReceive()
 *
 */
int WINAPI PNLWriteReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,
											PPANEL_VLK_MSG ppvmMsg)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);
	ASSERT(ppvmMsg != NULL);

	int iRet;
	int nCM;
	char acRet[10];
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_GLOBAL pprgGlobal;
	__TIMESTMP__ tsNow;
#ifdef	_LINUX
	unsigned long ulCalc;
#else //_LINUX
	SYSTEMTIME stNow;
	unsigned __int64 ulCalc;
#endif//_LINUX
	PRECV_MON prmVal;
	int i;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	nCM = 0;
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	/// todo 1. [NSV620]通信性能改善Ⅱ(通信ﾓｰﾄﾞが3の場合、書込み応答なしのため未受信として抜ける)
	if(	pprwGlobal->getcommmode() == 3 ) {
		return(0);							//	未受信
	}
	
	short nWcnt,nTotal;
	nTotal = 0;
	for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
		if(nWcnt==pprwGlobal->getwindowid()){
			nTotal += pprwGlobal->getlocaldevnum(nCM);
		} else if(pprgGlobal->getchildrunwindow(nWcnt)){
			nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(nCM);
		}
	}
	// 登録が無くても一括書込みするときが有るので先に進む

	//	書込み送信メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	for ( ; ; )
	{
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_WRITE_RECV1, nPC);
		TRACE0(("PNLVLA_RecvmesN Write ret=%d, ulRet=%ld, ulNum=%d\n",
				iRet, ulRet, ulNum));
		if ( iRet == -1 )
		{
			return(iRet);
		}
		else if ( iRet == 0 )
		{
			//	今の時間
#ifdef	_LINUX
			(void)_os_getime( &tsNow.time, &tsNow.tick );
#else //_LINUX
			GetSystemTime(&stNow);
			SystemTimeToFileTime(&stNow, &tsNow);
#endif//_LINUX
			
			//	差分
			ulCalc = PNLTimeMinus(&tsNow ,&ppvmMsg->tsLastSend);
			if ( ulCalc > pprgGlobal->getmessagecommtime() )
			{
				//	終了確認
				if ( PNLRetryConfirmMes(pprwGlobal, nPC, nCM, 
							SMEM_ERR_REC_NODATA,
							PLACE_READ_RECV1) == -1 )
					return(-1);
				//	もう少し待つ
#ifdef	_LINUX
				(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
#else //_LINUX
				GetSystemTime(&stNow);			//	メッセージ送信時間
				SystemTimeToFileTime(&stNow, &ppvmMsg->ftLastSend);
#endif//_LINUX
			}
			
			return(0);
		}
		
#ifndef NO_RCVWAIT
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
//			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_WRITE_RECV1);
			return(0);
#endif
		}
#endif//! NO_RCVWAIT
		if ( ulRet != 0x0L )
		{
			int iRet2 = 1;
			if( iRet2 == 1 ){
				//	受信はできたが、エラーが発生
				if ( PNLRetryConfirmMes(pprwGlobal, nPC, nCM, ulRet, 
													PLACE_WRITE_RECV2) == -1 )
					return(-1);
			}
			for ( i = 0 ; i < nTotal ; i++ )
			{
				//	送信中のものは未送信とする
				prmVal = ppvmMsg->prmVal[nPC][nCM];
				WaitForSingleObject(ppvmMsg->hVal, INFINITE);	//	データバッファ使用排他
				if(prmVal != NULL){		// 00.9.12 K.Konomi Null checkを追加
					if ( prmVal[i].nSend == 1 )
						prmVal[i].nXmit = 1;
					prmVal[i].nSend = 0;
				}
				ReleaseMutex(ppvmMsg->hVal);
				//	再度送信する
			}
		}
		break;
	}
	
	return(1);
}

/**
 * ローカルデバイスへの書き込み要求の受信処理関数です。\n
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param PPANEL_VLK_MSG ppvmMsg \n
 * 			I: VLINKSメッセージ通信構造体のポインタ \n
 *
 * @return long 1:正常終了 / 0:異常終了  \n
 *
 * @see IPSSSetMemData()
 *
 */
int WINAPI PNLMemWriteReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,
											PPANEL_VLK_MSG ppvmMsg)
{
	int iRet = 0;
	int nCM = 0;
	char acRet[10];
	ULONG ulNum = 0; 
	ULONG ulRet = 0;
	ULONG ulMesIdRec = 0;
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	
	if ( !ppvmMsg || !pprwGlobal ) {
		return(0);				///	ﾊﾟﾗﾒｰﾀ不正
	}
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ) {
		return(1);							//	接続しない
	}
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ) {
		return(1);							//	接続していない
	}
	//	書込み送信メッセージの受信
	ulNum = 0;
	ulRet = 0;
	pprgGlobal = pprwGlobal->getrunglobal();

	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						&ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_WRITE_RECV2, nPC);
	return(iRet);
}

/**
 * PNLReadReceiveMsg()\n
 * 読み出し要求の受信する関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param PPANEL_VLK_MSG ppvmMsg \n
 *         I: VLINKSメッセージ情報
 * @param void *pVal\n
 *         I: 受信データ
 * @param int nRecvLen\n
 *         I: 受信データ長
 *
 * @return int	1:成功 / 0:失敗 / -1:失敗したので終了
 * @see PNLReadLocalDev()
 * todo 1. 2004.02.11 NSV6:異常処理削除
*/
int WINAPI PNLReadReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,
											PPANEL_VLK_MSG ppvmMsg,void *pVal,int nRecvLen)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);
	ASSERT(ppvmMsg != NULL);

	int iRet;
	int nCM;
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_GLOBAL pprgGlobal;
	__TIMESTMP__ tsNow;
#ifdef	_LINUX
	unsigned long ulCalc;
#else //_LINUX
	SYSTEMTIME stNow;
	unsigned __int64 ulCalc;
#endif //_LINUX
	
	pprgGlobal = pprwGlobal->getrunglobal();
	nCM = 0;
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	//	読み出し送信メッセージの受信
	ulNum = nRecvLen;
	ulRet = 0;
	for ( ; ; )
	{
		/// F032_5072 2002.11.29 mod by S.nakata : 呼び出し場所をREADCMEMからの呼び出しに変更
		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, (char *)pVal, pprgGlobal->getmessagetranstime(),
							   pprgGlobal->getvlinks(nPC),
							PLACE_MEM_RECV, nPC);
		TRACE0(("PNLVLA_RecvmesN Read ret=%d, ulRet=%ld Num=%d\n",
				iRet, ulRet, ulNum));
		if ( iRet == -1 ){
			return(iRet);
		} else if ( iRet == 0 ) {
			//	今の時間
#ifdef	_LINUX
			(void)_os_getime( &tsNow.time, &tsNow.tick );
#else //_LINUX
			GetSystemTime(&stNow);
			SystemTimeToFileTime(&stNow, &tsNow);
#endif//_LINUX
			
			ulCalc = PNLTimeMinus(&tsNow ,&ppvmMsg->tsLastSend);
			if ( ulCalc > pprgGlobal->getmessagecommtime() ){
				//	終了確認
				if ( PNLRetryConfirmMes(pprwGlobal, nPC, nCM, 
							SMEM_ERR_REC_NODATA,
							PLACE_READ_RECV1) == -1 )
					return(-1);
				//	もう少し待つ
#ifdef	_LINUX
				(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
#else //_LINUX
				GetSystemTime(&stNow);			//	メッセージ送信時間
				SystemTimeToFileTime(&stNow, &ppvmMsg->ftLastSend);
#endif//_LINUX
			}
			return(0);
		}
		
		if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
			continue;						//	自分が送ったものでない
#else
//			PNLFrameContinIDUlong(pprgGlobal, IDS_VLINKS_ERR, PLACE_MEM_RECV);
			return(0);
#endif
		}
		if ( ulRet != 0x0L )
		{
			int iRet2 = 1;
			if( iRet2 == 1 ){
				//	受信はできたが、エラーが発生
				if ( PNLRetryConfirmMes(pprwGlobal, nPC, nCM, ulRet, 
													PLACE_READ_RECV2) == -1 )
					return(-1);
			}
		}
		break;
	}
	
	return(1);
}

/**
 * 通信処理へメッセージの送信を行う関数です \n
 * 通信処理へ処理CMND、FUNCおよびデータを送信し、各要求処理を実行させる。
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I: RUN用Window毎Global構造体ポインタ
 * @param ULONG ulCM \n
 *         I: CM番号（NS０固定）
 * @param ULONG ulCg \n
 *         I: 要求CMND
 * @param ULONG ulFunc \n
 *         I: 要求FUNC
 * @param ULONG ulSeq \n
 *         I: シーケンス番号（送受信で一意に管理するための番号として使用する）
 * @param ULONG ulSize \n
 *         I: メッセージ送信サイズ
 * @param PCHAR pcData \n
 *         I: メッセージ送信データのポインタ
 * @param ULONG ulTime \n
 *         I: 送信フラグ（NS未使用）
 * @param HANDLE hVlk \n
 *         I: Vlinkオープンハンドル
 * @param int nPlace \n
 *         I: 呼び出し場所（NS未使用）
 * @param int nPC \n
 *         I: PC番号（０=自PC 現状０のみサポート）
 *
 * @return short 1:成功／0:未受信／-1:失敗したので終了
 *
 * @see PNLConnectCM(),PNLDisconnectCM(),PNLEntmon(),PNLDisentmon(),PNLRequestMon(),PNLReceiveMon()
 * @see PNLReceiveMonSmem(),PNLWriteSendMsg(),IPSSSendFinsCmd()
 * todo 1. 2004.02.11 NSV6:異常処理削除
 *
**/
int WINAPI PNLVLA_SendMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG ulCg, 
		ULONG ulFunc, ULONG ulSeq, ULONG ulSize, PCHAR pcData,
		ULONG ulTime, HANDLE hVlk, int nPlace, int nPC, ULONG ulCmdNum)
{
	ASSERT(pprwGlobal != NULL);

	ULONG rc;
	int i;
	PPANEL_RUN_GLOBAL pprgGlobal;
	ULONG ulCMID;
	PNLLDSENDMSG procSendMsg;
	PANEL_USER_DLL pudData;		/* 関数の途中で変数を取らないようにする 2000.12.07 */
	
	pprgGlobal = pprwGlobal->getrunglobal();
	ulCMID = pprgGlobal->getprojectdata()->localDevice[ulCM].sCmID;
	
	if( pprgGlobal->getsendmessage(ulCM) == NULL ){
#ifdef _LINUX
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
#ifdef CHK_TIM
		if ( ulCg == 0x0100 && ulFunc == 0x0011 ) nScanCnt = 0;
		{
			time_t			tTime;
			u_int32			tTick;
			if ( nScanCnt == 0 ) nScanCnt = 1;
			_os_getime( &tTime, &tTick );
			tTick &= 0x0000FFFF;
			printf( "VLA_ExSendMsg(%d)      (%ld.%03ld)\n", nScanCnt, tTime%100000, tTick );
		}
#endif /* CHK_TIM */
		rc = VLA_ExSendMsg(&pudData, ulCMID, ulCg, ulFunc, ulSeq, ulSize, pcData, ulTime, ulCmdNum);
#else /* !_LINUX */
		rc = VLA_SendMsgN(ulCMID, ulCg, ulFunc, ulSeq, ulSize, pcData, ulTime, hVlk);
#endif /* _LINUX */
	}else{
		TRACE0(("PNLVLA_SendMsgN "
				"Not pprgGlobal->procSendMsg[ulCM]\n"));
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		procSendMsg = pprgGlobal->getsendmessage(ulCM);
		rc = procSendMsg(&pudData, ulCMID, ulCg, ulFunc, ulSeq, ulSize, 
										pcData, ulTime,ulCmdNum);
	}
	switch(rc){
	case 0:
		return(1);
	case 1:
		return(0);
	default:
		return(-1);
	}
}


/**
 * PNLVLA_RecvMsgN()\n
 * メッセージの受信処理を行う関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param PPANEL_VLK_MSG ppvmMsg \n
 *         I: VLINKSメッセージ情報
 * @param void *pVal\n
 *         I: 受信データ
 * @param int nRecvLen\n
 *         I: 受信データ長
 *
 * @return int	1:成功 / 0:失敗 / -1:失敗したので終了 / 2:SMEM_ERR_REC_NODATA,SMEM_ERR_BUSY以外ﾉｴﾗｰ
 * @see PNLConnectCM(),PNLDisconnectCM(),PNLEntmon(),PNLDisentmon(),PNLRequestMon(),PNLReceiveMon() \n
 *      PNLReceiveMonSmem(),PNLWriteSendMsg(),IPSSSendFinsCmd()
 * todo 1. 2004.02.11 NSV6:異常処理削除
**/
int WINAPI PNLVLA_RecvMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG *pulRet, 
		ULONG *pulSeq, ULONG *pulSize, PCHAR pcData, ULONG ulTime, 
		HANDLE hVlk, int nPlace, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(pulSeq != NULL);
	
	ULONG rc;
	int i;
	PPANEL_RUN_GLOBAL pprgGlobal;
	ULONG ulCMID;
	PNLLDRECVMSG procRecvMsg;
	PANEL_USER_DLL pudData;		/* 関数の途中で変数を取らないようにする 2000.12.07 */
	
	pprgGlobal = pprwGlobal->getrunglobal();
	ulCMID = pprgGlobal->getprojectdata()->localDevice[ulCM].sCmID;
	
	if( pprgGlobal->getsendmessage(ulCM) == NULL ){
#ifdef _LINUX
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		procRecvMsg = pprgGlobal->getreceivemessage(ulCM);
		/// 2002.12.04 mod by S.Nakata
		/// 【仕様変更対応】マクロのリトライ仕様に変更したため以下のケースでそれぞれ受信処理対応する
		/// F032_5072 2002.11.29 mod by S.nakata : 呼び出し元により要求CMD変更
	
		switch ( nPlace ) {
		case PLACE_FINS_RECV:		/// FINSマクロの受信時
			rc = VLA_ExRecvMsg(&pudData, CMD_SENDRECV, pulRet, pulSeq, pulSize, pcData, 0);
			break;
		case PLACE_MEM_RECV:		/// ReadCmemマクロの受信時
			rc = VLA_ExRecvMsg(&pudData, CMD_READ, pulRet, pulSeq, pulSize, pcData, 0);
			break;
		case PLACE_WRITE_RECV1:		/// 書込みの応答時
//					rc = VLA_ExWriteRecvMsg(&pudData);
			rc = 0;
			break;
		case PLACE_WRITE_RECV2:		/// WriteCmemマクロの受信時
			rc = VLA_ExRecvMsg(&pudData, CMD_WRITE, pulRet, pulSeq, pulSize, pcData, 0);
			break;
		default:				/// その他受信時
			rc = VLA_ExRecvMsg(&pudData, ulCMID, pulRet, pulSeq, pulSize, pcData, 0);
			break;
		}
#else /* !_LINUX */
		rc = VLA_RecvMsgN(ulCMID, pulRet, pulSeq, pulSize, pcData,
								ulTime, hVlk);
#endif /* _LINUX */

	} else {
		TRACE0(("PNLVLA_RecvMsgN "
				"Not pprgGlobal->procRecvMsg[ulCM]\n"));
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		procRecvMsg = pprgGlobal->getreceivemessage(ulCM);
		rc = procRecvMsg(&pudData, ulCMID, pulRet, pulSeq, pulSize, pcData, ulTime);
	}
			
	switch(rc){
	case 0:
		return(1);
	case 1:
		return(0);
	case SMEM_ERR_EMPTY_DATA:	/* 00/09/12 Jiang 画面切換後不正な値を受信する対応 */
		return(2);
	default:
		return(-1);
	}
}



// MODULE   : PNLRetryConfirmMes()
// ABSTRACT : VLINKSエラーのための終了確認
// FUNCTION : 
// NOTE     : パイプの不具合により再オープンしたが失敗している場合の処理
// NOTE     : 
// RETURN   : 0:続行
// RETURN   : 1:中断(このPCとの通信は行わない－将来対応)
//			 -1:終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLRetryConfirmMes(PPANEL_RUN_WINDOW pprwGlobal, 
								int nPC, int nCM, ULONG rc, int nPlace)
{
// 00/08/13 Mod by Jiang(S)
	return 0;
// 00/08/13 Mod by Jiang(E)
}


/* 00/09/23 add by nakata (S)
//
//  機能     : デバイス登録数を返す
//  
//  機能説明 : 表示中画面のデバイス登録数を返す
//  
//  返り値   : デバイス登録数
//
*/  
int WINAPI PNLTotalDevice(void *pHandle)		// (i)部品ハンドル
{
	ASSERT(pHandle != NULL);
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int nPC, nCM;

	nPC = 0;
	nCM = 0;
	if(pprwGlobal && pprwGlobal->getpvmmsg()) {
		ppvmMsg = pprwGlobal->getpvmmsg();
		return( ppvmMsg->wLocal[nPC][nCM] );
	} else {
		return( 0 );
	}
}
/* 00/09/23 add by nakata (E) */


/* 03/011/19 add by m.abe
//
//  �@�\     : �������ݏ���o�^����
//  
//  �@�\���� : ���M�o�b�t�@�ɏ������ݗpURL��o�^����B
//  
//  �Ԃ�l   : �o�^��
//
*/  

/**
 * ﾓﾆﾀ開始時にﾓﾆﾀ制御する関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param int nMonFlag \n
 *         I: ﾓﾆﾀﾌﾗｸﾞ（0x01=画面ﾓﾆﾀ開始,0x02=ﾗﾝ以外のﾓﾆﾀ開始,0x03=SB/SW開始）
 *
 * @return int	処理結果\n
 *				   1 : 正常終了\n
 *				  -1 : 不明なメッセージ\n
 * @see 
 * @note 2004.04.02 NSV6:ﾓﾆﾀ制御する関数新規作成 
 * @todo 1. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 *
 */
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag )
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	char acRet[10];
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	int nCM=0;
	int	nPC=0;
	
	pprwGlobal = pprgGlobal->getrunwindow();
	if(!pprwGlobal) {
		return (-1);
	}
	pprgGlobal = pprwGlobal->getrunglobal();
	
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
	ppvmMsg = pprwGlobal->getpvmmsg();
	if(!ppvmMsg) {
		return (-1);
	}
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
		return(1);							//	接続しない
	}
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
		return(1);							//	接続していない
	}
	
	/// todo 2004.12.21 [NSV620]ｼｽﾃﾑﾒﾆｭｰでSB/SW処理が開始されてしまう件修正
	if( IPSSIsSystemMenu( pHandle,-1 ) ) {
		/// todo 1.[NSV7]NSJ対応：ｼｽﾃﾑﾒﾆｭｰ拡張に伴いﾏｽｸの再確認を行う
		if( (nMonFlag&SBSW_MASK) ) {
			nMonFlag &= ~SBSW_MASK;
		} else if( (nMonFlag&USUAL_MONITOR_MASK) ) {
			nMonFlag &= ~USUAL_MONITOR_MASK;
		}
	}
	//	モニタの開始メッセージの送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] + CM_MAX * MAX_NETPC;
//[NSV3 Porting] System Memory to PLC memory mapping issue : Fix for Planios #117, #118, #145, #156
#ifdef _LINUX
	int nMonFlag_temp = ((nMonFlag >> 24) & 0x000000FF) | ((nMonFlag >> 8) & 0x0000FF00) | ((nMonFlag << 8) & 0x00FF0000) | ((nMonFlag << 24) & 0xFF000000);
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONSTART,ppvmMsg->ulSequence[nPC][nCM],
							 sizeof(int), (char *)&nMonFlag_temp, 0, pprgGlobal->getvlinks(nPC), PLACE_START_SEND, nPC, 1);
#else
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONSTART,ppvmMsg->ulSequence[nPC][nCM],
							 sizeof(int), (char *)&nMonFlag, 0, pprgGlobal->getvlinks(nPC), PLACE_START_SEND, nPC, 1);
#endif
	if ( iRet != 1 ){
		return(iRet);
	}
	
	//	モニタ開始メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, &ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),PLACE_START_RECV1, nPC);
	if ( iRet != 1 && iRet != 2)
		return(iRet);
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ){
		return(-1);
	}
	if ( ulRet != 0x0L ){
		return(-1);
	}
	return(1);
}

/**
 * ﾓﾆﾀ停止時にﾓﾆﾀ制御する関数
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param int nMonFlag \n
 *         I: ﾓﾆﾀﾌﾗｸﾞ（0x01=画面ﾓﾆﾀ停止,0x02=ﾗﾝ以外のﾓﾆﾀ停止,0x03=SB/SW停止）
 *
 * @return int	処理結果\n
 *				   1 : 正常終了\n
 *				  -1 : 不明なメッセージ\n
 * @see 
 * @note 2004.04.02 NSV6:ﾓﾆﾀ制御する関数新規作成 
 *
 */
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag )
{
	
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	char acRet[10];
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_WINDOW pprwGlobal;
	int nCM=0;
	int	nPC=0;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	pprwGlobal = pprgGlobal->getrunwindow();
	
	if(!pprwGlobal) {
		return (-1);
	}
	pprgGlobal = pprwGlobal->getrunglobal();
	
	// base windowのポインタをセット
	if(pprwGlobal->getwindowid() != 0){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
	ppvmMsg = pprwGlobal->getpvmmsg();
	if(!ppvmMsg) {
		return (-1);
	}
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
		return(1);							//	接続しない
	}
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
		return(1);							//	接続していない
	}

	//	モニタ停止メッセージの送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
//[NSV3 Porting] System Memory to PLC memory mapping issue : Fix for Planios #117, #118, #145, #156
#ifdef _LINUX
		int nMonFlag_temp = ((nMonFlag >> 24) & 0x000000FF) | ((nMonFlag >> 8) & 0x0000FF00) | ((nMonFlag << 8) & 0x00FF0000) | ((nMonFlag << 24) & 0xFF000000);
		iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONSTOP,ppvmMsg->ulSequence[nPC][nCM],
								 sizeof(int), (char *)&nMonFlag_temp, 0, pprgGlobal->getvlinks(nPC), PLACE_STOP_SEND, nPC, 1);
#else
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONSTOP,ppvmMsg->ulSequence[nPC][nCM],
							 sizeof(int), (char *)&nMonFlag, 0, pprgGlobal->getvlinks(nPC), PLACE_STOP_SEND, nPC, 1);
#endif
	if ( iRet != 1 )
		return(iRet);
	
	//	モニタ停止メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						&ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_STOP_RECV1, nPC);
	if ( iRet != 1 && iRet != 2)
		return(iRet);
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ){
		return(-1);
	}
	if ( ulRet != 0x0L ){
		return(-1);
	}

	return(1);
}
