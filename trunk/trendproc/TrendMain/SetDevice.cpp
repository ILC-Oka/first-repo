// ============================================================================
// @(h) SetDevice.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク・モニタ登録処理
//	

// 修正履歴: 2004/01/26 新規
#include "TrendCommonInclude.h"
#include "TagCheck.h"
#include "AptComDef.h"
#include "StructOpeLog.h"
/*
#include "nsbs.h"

#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>

#include "dlogrun.h"
#include <PnlTrend.h>
#include <PnlOpelog.h>[NSV720]2008.3.18

#include "NSConst.h"
#include <host.h>

#include "PNLLD.H"
#include "AptComDef.h"

#include "StructOpelog.h"[NSV720] 2008.3.7

#include "ipssrun.h"
#include "TagUtl.h"
*/

extern void* WINAPI IPSSGetTrendData(void* pHandle);
extern short WINAPI PNLReadLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							 PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry);

#define SCREEN_CHANGE_NONE 		0
#define SCREEN_CHANGE_NORMAL 	1
#define SCREEN_CHANGE_HIGH 		2


static void TraceLog(PPANEL_RUN_GLOBAL pp, char *st)
{
	if( pp->getdebugmode() ){
		printf("%s\n",st);
	}
}

/**
 * 通信タスクに対してモニタ登録要求を行う関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nCM \n
 *         I:CM番号（0固定）
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @return int  1:正常に登録した/0:登録に失敗した/-1:失敗したので終了
 * @see 
 * @note 
*/
int EntryMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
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
	pprwGlobal = pprgGlobal->getrunwindow();
	ppvmMsg = pprwGlobal->getpvmmsg();

	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ) {
		return(-1);							//	接続しない
	}
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ) {
		return(-1);							//	接続していない
	}
	wLocal = ppvmMsg->wLocal[nPC][nCM];		//	登録ローカルデバイス個数
	if ( wLocal == 0 ) {
		return(-1);							//	通信デバイスが無い
	}
	pcRxTxCM = ppvmMsg->acRxTxCM;			//	通信バッファ
											//	登録個数

	memmove(pcRxTxCM, &wLocal, sizeof(WORD));
	ulSize = sizeof(WORD) + sizeof(ENT_MON_HOST) * wLocal;
	
TraceLog(pprgGlobal, "PNLVLA_SendMsgN(登録メッセージの送信)");
	///	登録メッセージの送信(常時データログは、追加登録０で登録する)
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, 
							CMD_MONITOR, FUNC_MONADD0,		// 追加登録０
							ppvmMsg->ulSequence[nPC][nCM], ulSize, pcRxTxCM,
							DLOG_MON_ADD_NO, 	// 送信ﾌﾗｸﾞ=100で登録
							pprgGlobal->getvlinks(nPC), 
							PLACE_MON_SEND, nPC, wLocal);
	if ( iRet != 1 ){
		return(-1);
	}
	///	登録メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
TraceLog(pprgGlobal, "PNLVLA_RecvMsgN(登録メッセージの受信)");
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
							pprgGlobal->getvlinks(nPC),
							PLACE_MON_RECV1, nPC);
	if ( iRet != 1 && iRet != 0) {
		return(-1);
	}
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
		return(-1);
	}
	
	///	モニタの開始メッセージの送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
TraceLog(pprgGlobal, "PNLVLA_SendMsgN(モニタの開始メッセージの送信)");
	int nMonFlag=(USUAL_MONITOR_MASK);
	iRet = PNLVLA_SendMsgN(	pprwGlobal, nCM, CMD_MONITOR, FUNC_MONSTART,
							ppvmMsg->ulSequence[nPC][nCM], sizeof(int), (char *)&nMonFlag,
							0, pprgGlobal->getvlinks(nPC), PLACE_START_SEND, nPC, wLocal);
	if ( iRet != 1 ) {
		return(-1);
	}
	///	モニタ開始メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
TraceLog(pprgGlobal, "PNLVLA_RecvMsgN(モニタの開始メッセージの受信)");
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
							&ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   	pprgGlobal->getvlinks(nPC),
							PLACE_START_RECV1, nPC);
	if ( iRet != 1 && iRet != 0) {
		return(-1);
	}
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
		return(-1);
	}
	/// 正常にモニタ登録できた
	return(1);
}


/**
 * データログタスク・モニタ登録処理関数です。\n
 * 常時ログ設定のみモニタ登録を行う。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @return int  1:正常終了/0:モニタ登録するものなし/-1:登録失敗
 * @see main()
 * @note 2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 * @todo 1. 2005.02.14:APT04-165不具合修正(常時ﾛｸﾞが0件のときは、接続要求を出さない)
 * @todo 2. 2006.09.11[NSV670]画面切換高速化対応 アラームのモニタ登録をタスク側で行う \n
 * @todo 3. 2006.12.05[CB/8]モニタ点数0の場合、タスクを正常終了させる \n
 * @todo 4. 2010.10.14[NSV850]NEXトラブルシュータ対応
*/
int SetDevice(void *pHandle)
{
	PPANEL_RUN_WINDOW	pprwGlobal=NULL;
	PPANEL_VLK_MSG 		ppvmMsg=NULL;
	int					nPC,nCM ;
	ULONG 				ulCount,ulSize;
	size_t sz;
	
	if(!pHandle) {
		return (-1);
	}

	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)ppudData->getprgGlobal();
	if(!pprgGlobal) {
		return(-1);
	}
	pprwGlobal = pprgGlobal->getrunwindow();
	if(!pprwGlobal) {
		return(-1);
	}
	ppvmMsg = pprwGlobal->getpvmmsg();
	if(!ppvmMsg) {
		return(0);
	}
	nPC = nCM = 0;

	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);

	PANEL_OPELOG_HEAD * pOpelogHead = (PANEL_OPELOG_HEAD *)pprgGlobal->getOpeLogMemory();

	if(pprgGlobal->istrendset()
		&& pprgGlobal->isalarmset()
		&& pprgGlobal->isopelogset()
		&& pprgGlobal->isnextsset()){
		/// データログモニタ初期化
TraceLog(pprgGlobal, "trendset(データログモニタ初期化)");
		pprgGlobal->trendset(ppudData, 1);			// デフォルト値設定要求(常時のみ)

		/// アラーム初期化 todo 2.
		pprgGlobal->alarmset(ppudData, 1, 0);		// デフォルト値設定要求(アラーム)		
		
		/// [NSV720]操作ログモニタ初期化　2008.2.18
		pprgGlobal->opelogset(ppudData, 1);			// デフォルト値設定要求(操作ログ)

		// todo 4.
		pprgGlobal->nextsset( ppudData, 1 );		// デフォルト値設定要求(NEXトラブルシュータ)

		// todo 3
		if( ( !pData ) || ( pData && !pData->bSpuFlag ) ) {
			if( pprwGlobal->getlocaldevnum(nCM) <= 0 ) {// ﾓﾆﾀ登録件数0以上？
				/// todo 1. APT04-165不具合対応（PNLLoadProjectから場所移動）
				//	プロジェクトデータ開放
				PNLReleaseProject(NULL, pprgGlobal);
				return (0);								// ﾓﾆﾀ登録なし todo.3
			}
		}
		/// todo 1. APT04-165不具合対応（PNLLoadProjectから場所移動）
		/// 通信接続を行う
		if( pprgGlobal->getstartcommand(nCM) != NULL ) {
			(pprgGlobal->getstartcommand(nCM))( ppudData, nCM, 1 );
		}
		//	プロジェクトデータ開放
		PNLReleaseProject(NULL, pprgGlobal);

TraceLog(pprgGlobal, "PNLConnectCM");
		///	todo 1. CMとの接続を開始：APT04-165（Init関数から場所移動）
		if ( PNLConnectCM(pprwGlobal, nCM, nPC) != 1 ) {
			return (-1);							// ﾓﾆﾀ受信用ﾊﾞｯﾌｧ確保失敗
		}
		if( pprwGlobal->getlocaldevnum(nCM) > 0 ) {// ﾓﾆﾀ登録件数0以上？
			ppvmMsg->wLocal[nPC][nCM] = pprwGlobal->getlocaldevnum(nCM);
			sz = sizeof(RECV_MON) * ppvmMsg->wLocal[nPC][nCM];
			ppvmMsg->prmVal[nPC][nCM] = (PRECV_MON)calloc(1,sz);
			if(!(ppvmMsg->prmVal[nPC][nCM])) {			// ﾓﾆﾀ受信用ﾊﾞｯﾌｧ確保
				return (-1);							// ﾓﾆﾀ受信用ﾊﾞｯﾌｧ確保失敗
			}
			ulCount = 0 ;
			ppvmMsg->ulRcvSize[nPC][nCM] = 0;			// ﾓﾆﾀ受信ｻｲｽﾞ初期化
			ppudData->setcliInfo( nPC, nCM, ppvmMsg->prmVal[nPC][nCM], &ulCount, &ppvmMsg->ulRcvSize[nPC][nCM], 
									(PENT_MON_HOST)((char *)ppvmMsg->acRxTxCM + sizeof(WORD)));
TraceLog(pprgGlobal, "trendset(ﾃﾞｰﾀﾛｸﾞﾛｰｶﾙﾃﾞﾊﾞｲｽの登録要求)");
			/// データログモニタ登録
			pprgGlobal->trendset(ppudData, 0);			// ﾃﾞｰﾀﾛｸﾞﾛｰｶﾙﾃﾞﾊﾞｲｽの登録要求(常時のみ)

			// アラームモニタ登録 todo 2.
			pprgGlobal->alarmset(ppudData, 0, 0);			// デバイス登録要求(アラーム)

			/// [NSV720]操作ログモニタ登録　2008.2.18
			pprgGlobal->opelogset(ppudData, 0);			// 操作ログの登録要求

			// todo 4.
			pprgGlobal->nextsset( ppudData, 0 );			// NEXトラブルシュータ異常タグモニタ登録要求

			memmove((char *)ppvmMsg->acRxTxCM,  &ppvmMsg->wLocal[nPC][nCM], sizeof(WORD));
			///	通信サイズは、各デバイスのフラグ分増える
			ppvmMsg->ulRcvSize[nPC][nCM] = ppvmMsg->ulRcvSize[nPC][nCM] + 
													ppvmMsg->wLocal[nPC][nCM];

			///	モニタ登録
			if ( EntryMonitor(pprwGlobal, nCM, nPC) != 1 ){
				return(-1);
			}
		}
		/// [NSV626B] SPU対応：SPU収集情報を取得する。
		if( pData ){
			PPANEL_DLOG_SPU_DATA	pSpuData;
			int nPC=0;
			int nCM=0;
			long	lGetSize,lOffset;
			PPANEL_DLOG_ITEM pItem;			/// ﾃﾞｰﾀﾛｸﾞ設定情報（ﾌｧｲﾙ設定情報）
			ADDRESS_NUM addressLog;			///< SPUログアドレス
			POMRON_DEVICE pOmDev;
			//pItem = &pData->pItem[0];
			//========================================================================================
			//  [NSV3 Porting] : get address from shared memory pointer
			//========================================================================================
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+0 ;//[NSV3 Porting]
			if( pData->bSpuFlag ) {
				pSpuData = (PPANEL_DLOG_SPU_DATA)&pData->stSpuData;
				memset(pSpuData,0,sizeof(PANEL_DLOG_SPU_DATA));
				pData->lSpuHead = 0;
				/// SPUからデータ収集するアドレスは、LM0から固定とする。
				memcpy(&addressLog,&pItem->data[0].addressLog,sizeof(ADDRESS_NUM));
				pOmDev = (POMRON_DEVICE)&addressLog.data.localdevDev;
				pOmDev->nDev = DEV_LM;
				pOmDev->bBit = 0;	pOmDev->nBitPos = 0;
				pOmDev->bIndex = 0;	pOmDev->nIndexNo = 0;
				pOmDev->lAddress = 0;
				lGetSize=6;lOffset=0;		/// ﾛｸﾞ先頭ｱﾄﾞﾚｽから6CH分に情報
				PNLReadLocalDev(((PANEL_USER_DLL*)pHandle)->getprgGlobal(),nPC,nCM,
											&addressLog,pSpuData,lGetSize,lOffset,false);
	//printf("[%d]SPU_DATA nRecordSize[%d],nRecordCount[%d],nFinalRecordOffset[%d],nOverWrite[%d]...\n",__LINE__,
	//	pSpuData->nRecordSize,pSpuData->nRecordCount,pSpuData->nFinalRecordOffset,pSpuData->nOverWrite);
				/// ﾚｺｰﾄﾞｻｲｽﾞをﾓﾆﾀ点数にしてｾｯﾄしておく
				pItem[0].lMonCnt=(pSpuData->nRecordSize/2);
				if((pSpuData->nRecordSize*pSpuData->nRecordCount)>0) {
					pSpuData->pData=(WORD *)calloc(1,(pSpuData->nRecordSize*pSpuData->nRecordCount));
					if( !pSpuData->pData ) {
						return(-1);
					}
				}
			}
		}
	}

	return (1);
}


/**
 * データログタスク・モニタ再登録処理関数です。\n
 * 常時ログ設定のみモニタ登録を登録します。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @return int  1:正常終了/-1:登録失敗
 * @see main()
 * @note
*/
int ReentryDevice(void *pHandle)
{
	int nPC=0;
	int nCM=0;

	/// PPANEL_RUN_GLOBALハンドルからPPANEL_RUN_WINDOWハンドルを取り出します。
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
	PPANEL_VLK_MSG 		ppvmMsg=NULL;
	ppvmMsg = pprwGlobal->getpvmmsg();
	if(!ppvmMsg) {
		return(0);
	}

	if( pprwGlobal->getlocaldevnum(nCM) > 0 )
	{// モニタ登録件数0以上？
		ULONG ulCount = 0 ;
		ppvmMsg->ulRcvSize[nPC][nCM] = 0;			// ﾓﾆﾀ受信ｻｲｽﾞ初期化
		ppudData->setcliInfo( nPC, nCM, ppvmMsg->prmVal[nPC][nCM], &ulCount, &ppvmMsg->ulRcvSize[nPC][nCM], 
								(PENT_MON_HOST)((char *)ppvmMsg->acRxTxCM + sizeof(WORD)));
		/// データログモニタ登録
		pprgGlobal->trendset(ppudData, 0);			// ﾃﾞｰﾀﾛｸﾞﾛｰｶﾙﾃﾞﾊﾞｲｽの登録要求(常時のみ)

		// アラームモニタ登録 todo 2.
		pprgGlobal->alarmset(ppudData, 0, 0);			// デバイス登録要求(アラーム)

		/// [NSV720]操作ログモニタ登録　2008.2.20
		pprgGlobal->opelogset(ppudData, 0);			// 操作ログの登録要求

		// todo 1.
		pprgGlobal->nextsset( ppudData, 0 );			// NEXトラブルシュータ異常タグモニタ登録要求

		memmove((char *)ppvmMsg->acRxTxCM,  &ppvmMsg->wLocal[nPC][nCM], sizeof(WORD));
		///	通信サイズは、各デバイスのフラグ分増える
		ppvmMsg->ulRcvSize[nPC][nCM] = ppvmMsg->ulRcvSize[nPC][nCM] + 
												ppvmMsg->wLocal[nPC][nCM];
		/// モニタ登録とモニタ再開を送信します。
		if ( EntryMonitor(pprwGlobal, nCM, nPC) != 1 ){
			return(-1);
		}
	}

	return (1);
}


int PNLReentryDevice(void *pHandle)
{
	return ReentryDevice(pHandle);
}
