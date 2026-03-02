// ============================================================================
// @(h) Term.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク・終了処理
//	

// 修正履歴: 2004/01/26 新規
#include "TrendCommonInclude.h"
#include "TagCheck.h"
#include "AptComDef.h"
void				DMTermDatMod( void* pHandle );
/*
#include "nsbs.h"

#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>

#include <events.h>
#include <alarm.h>
#include <winemu.h>

#include "dlogrun.h"
#include <PnlTrend.h>
#include <PnlAlarm.h>
#include <PnlShare.h>
#include <PnlOpelog.h>[NSV720]2008.3.18
#include <DatMod.h>

#include "NSConst.h"

#include "PNLLD.H"
#include "AptComDef.h"

#include "ProtUserFuncRun.h"
#include "TagCheck.h"
*/


/**
 * データログタスク・モニタ登録削除処理関数です。\n
 * 常時ログ設定のみモニタ登録を削除します。
 * この関数はReleaseMonitorとほぼ同じですが、ReleaeMonitorは終了する時に呼ばれる関数で、
 * メモリの開放を行っています。
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nCM \n
 *         I:CM番号（0固定）
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @return int  1:正常終了/-1:登録失敗
 * @see main()
 * @note
*/
int DeleteMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();

	PPANEL_VLK_MSG 		ppvmMsg=NULL;
	ppvmMsg = pprwGlobal->getpvmmsg();
	if(!ppvmMsg)
	{
		return(-1);
	}
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	if ( pprwGlobal->getlocaldevnum(nCM) == 0 ) {
		return(1);							//	通信デバイスが無い
	}
	///	モニタ停止メッセージの送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	/// 常時モニタとSBSWモニタを停止します。
	int nMonFlag=(USUAL_MONITOR_MASK);
	int iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, 
							CMD_MONITOR, FUNC_MONSTOP,ppvmMsg->ulSequence[nPC][nCM], sizeof(int), (char*)&nMonFlag,
						   	0, pprgGlobal->getvlinks(nPC), 
							PLACE_STOP_SEND, nPC, 0);
	if ( iRet != 1 ) {
		return(iRet);
	}
	//	モニタ停止メッセージの受信
	ULONG	ulNum = 0;								//	受信データはない
	ULONG	ulRet = 0;
	ULONG	ulMesIdRec=0;
	char acRet[10];
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						&ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_STOP_RECV1, nPC);
	if ( iRet != 1 && iRet != 0) {
		return(-1);
	}
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
		return(-1);
	}
	
	///	登録解除メッセージの送信(ﾃﾞｰﾀﾛｸﾞﾀｽｸ専用に登録したものだけ解除)
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, 
							CMD_MONITOR, FUNC_TRENDMONCLEAR,		// 登録内容の指定ｸﾘｱ
							ppvmMsg->ulSequence[nPC][nCM], 0, NULL,
							DLOG_MON_ADD_NO, 	// 送信ﾌﾗｸﾞ=100で登録したのもを解除
						   	pprgGlobal->getvlinks(nPC), 
							PLACE_DMON_SEND, nPC, 0);
	if ( iRet != 1 )
		return(-1);
	
	//	登録解除メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
						  	pprgGlobal->getvlinks(nPC),
							PLACE_DMON_RECV1, nPC);
	if ( iRet != 1 && iRet != 0) {
		return(-1);
	}
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
		return(-1);
	}

	/// 正常にモニタ登録削除できた
	return(1);
}


/**
 * 通信タスクに対してモニタ登録解除要求を行う関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @param int nCM \n
 *         I:CM番号(0固定)
 * @return int  1:正常に登録解除した/0:登録解除に失敗した/-1:失敗したので終了
 * @see 
 * @note 
*/
int ReleaseMonitor(PPANEL_RUN_WINDOW pprwGlobal,int nPC, int nCM)
{
	ASSERT(pprwGlobal != NULL);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用

	ppvmMsg = pprwGlobal->getpvmmsg();

	///	通信データ値保管メモリ開放
	if ( ppvmMsg->prmVal[nPC][nCM] != NULL ) {
		free(ppvmMsg->prmVal[nPC][nCM]);
	}
	ppvmMsg->prmVal[nPC][nCM] = NULL;

	/// モニタ削除とモニタ停止を送信します。
	if ( DeleteMonitor(pprwGlobal, nCM, nPC) != 1 )
	{
		return(-1);
	}

	return(1);
}


/**
 * データログタスク・終了処理関数です。\n
 * モニタ解除、通信接続解除処理を行う。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @return void
 * @see main()
 * @todo 1. 2006.09.11[NSV670]画面切換高速化対応 アラームの破棄を行う \n
 * @todo 2. 2006.09.19[NSV670]画面切換高速化対応 データモジュールをアンリンクする \n
 * @todo 3. 2010.10.15[NSV850]NEXトラブルシュータ対応
 * @note 
*/
void Term(void *pHandle)
{
	PPANEL_RUN_WINDOW	pprwGlobal=NULL;
	PPANEL_VLK_MSG 		ppvmMsg=NULL;
	int					nPC,nCM ;
	nPC = nCM = 0;
	error_code ec;

	if(!pHandle) {
		return ;
	}

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	pprwGlobal = pprgGlobal->getrunwindow();

	// RUNにTrendが死んだことを知らせるため、フラグを設定します。Exception等で強制終了した場合は、この処理では対応できません。
	SetTrendSyncStatus((int)TGCHK_STATE_TREND_IS_DEAD);

	// ホスト情報開放
	ReleaseHostAllData( );
	
	if(pprgGlobal){
		if(pprwGlobal){
			//	モニタ登録解除
			ReleaseMonitor(pprwGlobal, nCM, nPC);	// ﾓﾆﾀ停止＆削除
			if(pprgGlobal->istrendquit()){
				PANEL_USER_DLL pudData;
				memset(&pudData,0,sizeof(PANEL_USER_DLL));
				pudData.setprgGlobal(pprgGlobal);
				pprgGlobal->trendquit(&pudData);	// ﾃﾞｰﾀﾛｸﾞ領域開放
				pprgGlobal->settrenddata(NULL);
			}
			if(pprgGlobal->isalarmquit()){
				PANEL_USER_DLL pudData;
				memset(&pudData,0,sizeof(PANEL_USER_DLL));
				pudData.setprgGlobal(pprgGlobal);
				pprgGlobal->alarmquit(&pudData);		// ｱﾗｰﾑ領域開放	todo1.
				pprgGlobal->setalarmdata(NULL);
			}
			/*[NSV720]2008.3.11*/
			if(pprgGlobal->isopelogquit()){
				PANEL_USER_DLL pudData;
				memset(&pudData,0,sizeof(PANEL_USER_DLL));
				pudData.setprgGlobal(pprgGlobal);
				pprgGlobal->opelogquit(&pudData);		// 操作ログ領域開放
			}
			// todo 3. NEXトラブルシュータ
			if( pprgGlobal->isnextsquit() ){
				PANEL_USER_DLL pudData;
				memset(&pudData,0,sizeof(PANEL_USER_DLL));
				pudData.setprgGlobal(pprgGlobal);
				pprgGlobal->nextsquit(&pudData);		// 操作ログ領域開放
			}
			PNLDisconnectCM(pprwGlobal, nCM, nPC);	// 通信接続解除
		}
		PNLCloseVlinks(pprgGlobal, 0);				// PTﾒﾓﾘCLOSE
		PNLReleaseVlinksBuf(pprgGlobal, 0);			// 通信用ﾜｰｸ領域開放

		ec=_os_alarm_delete(getAlarmID());			// ｱﾗｰﾑｼｸﾞﾅﾙ削除
		do {										// ｲﾍﾞﾝﾄ削除
			_os_ev_unlink(pprgGlobal->getevent_id());
		} while (_os_ev_delete(DATALOGTASK_NAME) != SUCCESS);
		if(pprwGlobal){
			if(pprwGlobal->getpvmmsg()){
				free(pprwGlobal->getpvmmsg());
			}
			free(pprwGlobal);
		}
		free(pprgGlobal);
	}
	UnLinkData2Common();

	/* todo2. データモジュールをアンリンク */
	DMTermDatMod( pHandle );

	free(pHandle);
}


/**
 * データログタスク・モニタ登録削除処理関数です。\n
 * 常時ログ設定のみモニタ登録を削除します。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @return int  1:正常終了/-1:登録失敗
 * @see main()
 * @note
*/
int DeleteDevice(void *pHandle)
{
	/// PPANEL_RUN_GLOBALハンドルからPPANEL_RUN_WINDOWハンドルと
	if(!pHandle)
	{
		return (-1);
	}

	PPANEL_USER_DLL		ppudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL	pprgGlobal = (PPANEL_RUN_GLOBAL)ppudData->getprgGlobal();
	if(!pprgGlobal)
	{
		return(-1);
	}

	PPANEL_RUN_WINDOW	pprwGlobal=NULL;
	pprwGlobal = pprgGlobal->getrunwindow();
	if(!pprwGlobal)
	{
		return(-1);
	}

	/// モニタ削除とモニタ停止を送信します。
	if ( DeleteMonitor(pprwGlobal, 0, 0) != 1 )
	{
		return(-1);
	}

	return (1);
}
