// ============================================================================
// @(h) Monitor.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク・モニタ監視処理
//	

// 修正履歴: 2004/01/26 新規
#include "TrendCommonInclude.h"
#include "TagCheck.h"

/*
#include "nsbs.h"

#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>

#include "dlogrun.h"
#include "PnlTrend.h"
#include "PnlAlarm.h"
#include "PnlShare.h"
#include "PnlOpelog.h"[NSV720]2008.3.18

#include "ProtUserFuncRun.h"
#include "TagCheck.h"

#include "StructOpelog.h"[NSV720]2008.3.7
#include "ipssrun.h"
#include "TagUtl.h"
*/

#define SCREEN_CHANGE_NONE 		0
#define SCREEN_CHANGE_NORMAL 	1
#define SCREEN_CHANGE_HIGH 		2

static void TraceLog(PPANEL_RUN_GLOBAL pp, char *st, int n)
{
	if( pp->getdebugmode() ){
		printf("%s(%d)\n",st,n);
	}
}

/**
 * タグ照合の状態をチェックします。 \n
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: ハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @param PPANEL_SHARE_DATA pShareData \n
 *         I: 共有メモリハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @return int  1:タグ照合中/0:タグ照合無し
 * @see main()
*/
static	int	tgChkCheckTRFlag(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_SHARE_DATA pShareData)
{
	static	int	initializedFlag=0;
	int 	retValue=0;
	short	tagCheckState = 0;	// RUNとの同期フラグ

	/// 照合中かどうか確認します。
	tagCheckState = (short)GetTrendSyncStatus();	// タグ照合状態フラグを取得します。

	/// RUN側のタグ解決が終了しているかどうかを確認します。
	switch(initializedFlag)
	{
	case 0:
		/// タグ解決の必要があるかを確認します。
		if(TGCHK_NECESSARY == PNLCheckTagList())
		{
			if( ((short)TGCHK_STATE_WAITING_TREND != tagCheckState)
			&&  ((short)TGCHK_STATE_TREND_IS_DEAD != tagCheckState))
			{
				// タグ解決が終了していないため、次の処理に進まないようタグ照合中を返します。
				return	1;	//Skip Monitor
			}
			// タグ照合済みフラグを立てて、次の処理に進みます。
			initializedFlag=1;
		}
		else
		{	/// タグ解決の必要が無ければ、フラグを立てて、すぐに戻ります。
			initializedFlag=-1;
			return 0;	//Exec Monitor
		}
		break;
	default:
		break;
	case -1:
		return 0;	//Exec Monitor
	}

	// タグ解決が必要な場合は、タグ解決実行状況もチェックします。
	switch(tagCheckState)
	{
		/// 照合中で無い場合
		case TGCHK_STATE_NOCHECK:
		case TGCHK_STATE_WAITING_TREND:
		default:
			retValue=0;	//Exec Monitor
			break;

		/// 照合中の場合
		case TGCHK_STATE_CHECKING:
			// 起動時以外の場合
			// 通常運転に戻った時に常時モニタ情報の削除と再登録を行うようフラグを立てます。
			pShareData->nInActive=DLOG_ACTIVE_DELETE_MON;
			// retValueに1（照合中）を入れるため、ここにbreakは必要ありません。
		case TGCHK_STATE_STARTUP:
			retValue=1;	//Skip monitor
			break;
	}
	return retValue;
}


/**
* PNLCommTimerProc（ロギング監視処理）の説明\n
* 500ms周期でデータロギングを監視し、必要に応じて処理を実行する\n
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I/O:ラン共通構造体
* @param BOOL bSPUFlag					I:SPU処理フラグ(0:なし/1:あり)
*
* @return	int		-1 : 失敗（通信エラーあり）\n
*					 0 : 未受信\n
*					 1 : 受信成功\n
* @todo 2006.03.16 [NSV626B] SPU対応によりフラグ追加
* @see 
*　@note  2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
int WINAPI PNLCommTimerProc(PPANEL_RUN_GLOBAL pprgGlobal, BOOL bSPUFlag)
{
	PPANEL_RUN_WINDOW	pprwGlobal=NULL;
	PPANEL_VLK_MSG 		ppvmMsg=NULL;
	int 				iRet;
	int 				nPC=0;
	int					nCM=0;

	if(!pprgGlobal) {
		return(-1) ;
	}
	pprwGlobal = pprgGlobal->getrunwindow();
	ppvmMsg = pprwGlobal->getpvmmsg();
	if(!ppvmMsg) {
		return(-1);
	}
TraceLog(pprgGlobal, "ppvmMsg->wLocal=",pprwGlobal->getlocaldevnum(nCM));
	if ( !pprwGlobal->getlocaldevnum(nCM) ){
		if( bSPUFlag ) {
			return(1);									// ﾓﾆﾀするものがなくてもSPUデータ読出しあり
		} else  {
			return (-1);
		}
	}
#if 0
{
time_t			tTime;
u_int32			tTick;
_os_getime( &tTime, &tTick );
tTick &= 0x0000FFFF;
printf( "Monitor    (%ld.%03ld)\n", tTime%100000, tTick );
}
#endif

	//	読み出しの送信要求
TraceLog(pprgGlobal, "PNLRequestMon",0);
	if ( PNLRequestMon(pprwGlobal, nPC) != 1 )
	{
		return(-1);	
	}
	(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );

	///	読み出しの受信要求
TraceLog(pprgGlobal, "PNLReceiveMon",0);
	iRet = PNLReceiveMon(pprwGlobal, nPC);
	if ( iRet == 0 )
	{
		return(0);							//	未受信
	}
	else if ( iRet == -1 )
	{
		//	通信エラーにより終了
		return(-1);
	}
	return (1);
}
#if 0
short WINAPI IPSSSetNumrData( void *pHandle, PADDRESS_NUM paddressV,PNUM_NUM_RUN pnumrV,  WORD wType);
static long CheckMonitor(TIMESTAMP *nowt,TIMESTAMP *lastt,long lInterval,long lVersion)
{
	long	lOne1;
	long	lOne2;

	/// Ver6以下か、周期が500msec単位の場合のみTickまで確認
	if( lVersion >= PANEL_DLOG_RUN_VERSION_6 && (lInterval%10) ) {
		lOne1 = nowt->time*1000+ ((nowt->tick&0x0000ffff)*CLOCKS_PER_SEC/1000);
		lOne2 = lastt->time*1000+((lastt->tick&0x0000ffff)*CLOCKS_PER_SEC/1000);
		lOne2 += lInterval*100;		// 周期は、10倍した値で格納されている
	} else {
		lOne1 = nowt->time;
		lOne2 = lastt->time;
		if( lVersion >= PANEL_DLOG_RUN_VERSION_6 ) {
			lOne2 += lInterval/10;		// 周期は、10倍した値で格納されている
		} else {
			lOne2 += lInterval;
		}
	}
	if ( lOne1 >= lOne2 ) {
		return (1);
	} else {
		return (-1);
	}
}
static int TrendMonitor(void *pHandle, PPANEL_DLOG_RUN pData,TIMESTAMP *fTime)
{
	int		i;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR;
	TIMESTAMP ftLast;

	if(!pData->pItem) return(0);
	if(!pData->pItemR) return(0);
	for(i=0;i<pData->head.lItemNum;i++){
		pItem = &pData->pItem[i];
		pItemR = &pData->pItemR[i];
		if(pItem->nNum == 0) {continue;}
		if(pItem->nSave > 0) {continue;}			// 常時のみなので画面表示は、飛ばす

		if(pItem->nType == 0){		/* 定周期 */
			if(pItemR->lHead < 0){
				if ( PNLCommTimerProc(pprgGlobal,pData->bSpuFlag) != 1 ) {
					return (-1);					// 通信エラー発生中(解除されるまで待つ)
				}
				return(1);							// ﾓﾆﾀしたのでﾃﾞｰﾀﾛｷﾞﾝｸﾞ処理を実行する
			} else {
				ftLast.time=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];							//[NSV3 Porting]
				if((pItem->lInterval%10) && ((WORD *)GETPTR_ADDR(pItemR,offsetwTick)) ) {// 0.5秒周期時Tick保存
					ftLast.tick=((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[pItemR->lHead];	//[NSV3 Porting]
				}
				if(CheckMonitor(fTime,&ftLast,pItem->lInterval,pData->head.wVersion ) > 0) {
					if ( PNLCommTimerProc(pprgGlobal,pData->bSpuFlag) != 1 ) {
						return (-1);				// 通信エラー発生中(解除されるまで待つ)
					}
					return(1);						// ﾓﾆﾀしたのでﾃﾞｰﾀﾛｷﾞﾝｸﾞ処理を実行する
				}
			}
		} else {					/* ｲﾍﾞﾝﾄ毎 */
			if ( IPSSSetNumrData(pHandle,&pItem->addressTrigger,&pItemR->numrTrigger, 0) == 1 ){
				if ( PNLCommTimerProc(pprgGlobal,pData->bSpuFlag) != 1 ) {
					return (-1);					// 通信エラー発生中(解除されるまで待つ)
				}
				return(1);							// ﾓﾆﾀしたのでﾃﾞｰﾀﾛｷﾞﾝｸﾞ処理を実行する
			}
		}
	}
	return(0);
}
#endif
/**
 * データログタスク・モニタ監視処理関数です。\n
 * 
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_RUN_GLOBAL構造体のポインタを指す）
 * @return int  1:正常終了（ループから抜けない）/0:終了要求あり/-1:異常終了
 * @see main()
 * @todo 1. 2006.09.11[NSV670]画面切換高速化対応 アラームのモニタ登録を行う \n
 * @todo 2. 2006.12.05[CB/8]モニタ点数0の場合、タスクを正常終了させる \n
 * @todo 3. 2008.08.06[NSV802]システムメニュー画面表示中ログ停止(プロトタイプ版)
 * @todo 4. 2010.10.09[NSV850]NEXトラブルシュータ 異常監視タグの監視処理
*/
int Monitor(void *pHandle)
{
	PPANEL_RUN_WINDOW	pprwGlobal=NULL;
	PPANEL_SHARE_DATA 	pShareData=NULL;
	PPANEL_DLOG_RUN 	pDlogData=NULL;
	__TIMESTMP__ 		tsNow;

	
	if(!pHandle) {
		return (-1);
	}
	
	if( getTimerFlag() != 0 ) {						// 違うシグナルが上がっている
		return(1);									// 次を待つ
	}
	if( getExtFlag() == 1 ) {						// 終了要求あり
		return(0);
	}
	setTimerFlag(0);								// シグナルフラグをリセットしておく

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	pprwGlobal = pprgGlobal->getrunwindow();

	// データモジュールアクセス todo 1.
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	pDlogData=(PPANEL_DLOG_RUN)pprgGlobal->gettrenddata();
	BOOL bSpuFlag = FALSE;
	if( pDlogData && pDlogData->bSpuFlag ){
		bSpuFlag = TRUE;
	}

	if(!pShareData) {
		return(0);									// 情報なしなので終了
	}

	/// $TR0の値を取得し転送中か確認する
	if( PNLGetTR(pprgGlobal, 0) != 0 ) {

TraceLog(pprgGlobal, "Monitor 転送中",pShareData->nInActive);
			return (1);								// 通信エラー発生中(解除されるまで待つ)
	}
	// 動作中フラグ毎の処理を行う
TraceLog(pprgGlobal, "Monitor",pShareData->nInActive);

	if( 0 != tgChkCheckTRFlag(pprgGlobal,pShareData))
	{
		return(1) ;								// 本体でタグ照合中なので次回処理する
	}

	int		retValue=0;
	switch(pShareData->nInActive){
	case DLOG_ACTIVE_END:							// 終了処理要求あり
		return(0);
	case DLOG_ACTIVE_WAIT_RUN:
		// RUNの処理待ちで何もしない。
		break;
	case DLOG_ACTIVE_INIT:							// 初期化処理中（ホスト接続ができていない)
		/// $TR0の値を取得しFGWとの接続がOKか確認する
		if( PNLGetTR(pprgGlobal, AREACHECK_ADDR) == 0 ) {
			// todo 2.
			int nRet = 0;
			nRet = SetDevice(pHandle);
			if ( nRet == -1 ) {
				pShareData->nInActive = DLOG_ACTIVE_END;	
				return (-1);						// ﾓﾆﾀ登録できなかったので異常終了
			}
			pShareData->nInActive = DLOG_ACTIVE_MONITOR;	// 接続OKなのでﾓﾆﾀ登録し監視処理に入る
			// モニタ点数0の場合、正常終了
			if( nRet == 0 ){
				return 0;
			}
		}
		break;
	case DLOG_ACTIVE_MONITOR:						// モニタ監視 2:ﾓﾆﾀ中(無処理)
	case DLOG_ACTIVE_PROC:							// モニタ監視 3:ﾃﾞｰﾀ更新中
	case DLOG_ACTIVE_ACCESS:						// モニタ監視 4:ﾃﾞｰﾀ参照中(本体ﾗﾝ操作中)
	case DLOG_ACTIVE_STOP_MON:						// モニタ監視 8:システムメニュー表示中 todo 3. [NSV802]ﾌﾟﾛﾄ版
		/// Trend再登録処理終了待ちの場合
		if((int)TGCHK_STATE_WAITING_TREND == GetTrendSyncStatus())
		{
			/// モニタ再登録フラグを落とし、RUNを通常運転に戻します。
			SetTrendSyncStatus((int)TGCHK_STATE_NOCHECK);
		}
		/// todo 3. [NSV802] モニタ監視も不要のため、処理しない
		if( pShareData->nInActive == DLOG_ACTIVE_STOP_MON ) {
			return(1) ;								// ｼｽﾃﾑﾒﾆｭｰ表示中なので次回処理する
		}

		/// モニタ監視
		if ( PNLCommTimerProc(pprgGlobal,bSpuFlag) != 1 ) {
			return (1);								// 通信エラー発生中(解除されるまで待つ)
		}

		if( pShareData->nInActive != DLOG_ACTIVE_MONITOR ) {
			return(1) ;								// 本体でｱｸｾｽ中なので次回処理する
		}
		pShareData->nInActive = DLOG_ACTIVE_PROC;	// 全体をアクセス中状態にする

		if(pprgGlobal->istrendcheck()
			&& pprgGlobal->isalarmcheck()
			&& pprgGlobal->isopelogcheck()
			&& pprgGlobal->isnextscheck() ){

			/// データロギング検査
			_os_getime( &tsNow.time, &tsNow.tick );	// 現在時刻取得
			PANEL_USER_DLL pudData;
			memset(&pudData,0,sizeof(PANEL_USER_DLL));
			pudData.setprgGlobal(pprgGlobal);
			pudData.setprwGlobal(pprwGlobal);

TraceLog(pprgGlobal, "trendcheck",0);
			pprgGlobal->trendcheck(&pudData, &tsNow,0);// ﾃﾞｰﾀﾛｷﾞﾝｸﾞﾁｪｯｸ
			// アラームのモニタ todo 1.
			pprgGlobal->alarmcheck(&pudData, &tsNow.time, 0, 0);
			// [NSV720]操作ログのモニタ 2008.2.18
			pprgGlobal->opelogcheck(&pudData);

			// todo 4. 異常監視
			pprgGlobal->nextscheck( &pudData );
		} else {
			pShareData->nInActive = DLOG_ACTIVE_END;	// ﾀｽｸ終了
			return(0);								// ｼｽﾃﾑ異常が起きているので終了
		}
		/// ｱｸｾｽ可能にする(本体で操作中の場合は、変更しない)
		if( pShareData->nInActive == DLOG_ACTIVE_PROC ) {
			pShareData->nInActive = DLOG_ACTIVE_MONITOR;	// 全体排他制御解除(ﾓﾆﾀ中にする)
		}
		break;
	case DLOG_ACTIVE_DELETE_MON:							// モニタ一時停止中（モニタ登録削除）
		/// モニタ削除前に最新の状態に画面更新するよう、SLEEPを入れます。本来はRUNと同期を取るべきです。
		_SLEEP(1000);	// 画面Refreshの間隔が1秒なので、1秒SLEEPします。
		/// モニタ登録内容削除を行います。
		if ( -1 == DeleteDevice(pHandle) ) {
			pShareData->nInActive = DLOG_ACTIVE_END;
			return (-1);						// ﾓﾆﾀ登録削除できなかったので異常終了
		}
		pShareData->nInActive=DLOG_ACTIVE_REENT_MON;		// モニタ再登録フラグセット
		break;
	case DLOG_ACTIVE_REENT_MON:								// モニタ一時停止解除（モニタ再登録）
		/// モニタ再登録を行います。この関数内で登録が終了したかどうかまで確認します。
		retValue = ReentryDevice(pHandle);
		if ( -1 ==  retValue) {
			pShareData->nInActive = DLOG_ACTIVE_END;
			return (-1);
		}
		pShareData->nInActive=DLOG_ACTIVE_MONITOR;		// モニタ再開フラグセット
		break;
	default:										// 未知状態
		return(0);									// ｼｽﾃﾑ異常が起きているので終了
	}

	return (1);
}
