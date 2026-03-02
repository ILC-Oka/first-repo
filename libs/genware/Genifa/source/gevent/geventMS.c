/*
 * $(s)
 * ファイル名
 *			geventMS.c
 *
 * 機能
 *			GEVENT関数郡(マルチ画面版)
 *
 * 主関数
 *			GEMTInitEvent()				- イベントシステム初期処理
 *			GEMTQuitEvent()				- イベントシステム終了処理
 *			GEMTCreateEventMessage()	- イベント構造体定義
 *			GEMTSetEvent()				- イベント登録
 *			GEMTGetEvent()				- イベント取得
 *			GEMTClearTimerEvent()		- タイマイベントの登録を解除
 *			GEMTClearTargetEvent()		- 指定の配送先イベントの登録を解除
 *			GEMTCheckEventEntry()		- イベントキュー内に指定イベントが存在
 *										  するか否かを確認する
 *			GEMTCheckTargetEvent()		- イベントキュー内に指定イベントが存在
 *										  する場合その情報を取得する
 *			GEMTGetTargetEvent()		- イベントキュー内に指定イベントが存在
 *										  する場合その情報を取得する
 *			GEMTDeleteTargetEvent()		- 指定イベントのイベントキューからの削除
 *
 * 著作権
 *			Copyright(c) 2004-2006 International Laboratory Corp. 
 *
 * 履歴
 *			version   ( 作成/修正日 作成/修正者 )
 *			---------------------------------------
 * @(h) 	ver 1.00  ( '07.05.12	曽田			)
 *				- 関数名変更
 * @(h) 	ver 1.70  ( '06.09.14	原			)
 *				- 複数画面出力対応のために新規作成
 *
 */
#ifdef WIN32
#include <windows.h>
#endif

#include "gevent.h"
#include "gprivate.h"

#ifdef GMULTITASK

GEventMessage GECreateEventMessage( unsigned long ulMessage, void *pvTarget, long lLParam, long lUParam )
{
	return GEMTCreateEventMessage( ulMessage, GE_TASK_THIS, pvTarget, lLParam, lUParam);
}

short GESetEvent( GEventMessage gemMsg, short fMarge )
{
	return GEMTSetEvent(gemMsg, fMarge);
}

short GEGetEvent( GEventMessage *gemMsg, long lTimeOut )
{
	return GEMTGetEvent(GE_TASK_THIS, gemMsg, lTimeOut);
}

void GEClearTimerEvent( void *pvTarget, unsigned short usTimerID )
{
	GEMTClearTimerEvent(GE_TASK_THIS, pvTarget, usTimerID);
}

void GEClearTargetEvent( void *pvTarget )
{
	GEMTClearTargetEvent(GE_TASK_THIS, pvTarget);
}

short GECheckEventEntry( unsigned long ulMessage )
{
	return GEMTCheckEventEntry(GE_TASK_THIS, ulMessage);
}

GEventMessage *GECheckTargetEvent( unsigned long ulMessage )
{
	return GEMTCheckTargetEvent(GE_TASK_THIS, ulMessage);
}

GEventMessage *GEGetTargetEvent( unsigned long ulMessage )
{
	return GEMTGetTargetEvent(GE_TASK_THIS, ulMessage);
}

short GEDeleteTargetEvent( unsigned long ulMessage )
{
	return GEMTDeleteTargetEvent(GE_TASK_THIS, ulMessage);
}

/*---------------------------------------------------------------------------
	GEInitEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベントシステム初期化
 *
 *	<parameter> :	(i)short nLogicalTaskID;	:タスク識別子(0～)
 *
 *	<return>	:	TRUE		:初期化成功
 *					FALSE		:初期化失敗
 *
 *	<description>
 *				:	GEInitEventは、nLogicalTaskIDで指定されたタスク用の
 *					イベントキューを用意する。
 *					実際にはGPIInitEvent関数をコールすることで、イベントキューは
 *					GPI内で作成・管理される。
 *
 *	<in>		:	GPIInitEvent()の戻り値
 *						TRUEの場合	:処理を続ける
 *						FALSEの場合 :処理を中断して初期化失敗で返る
 *
 *					GPIInitTimer()の戻り値
 *						TRUEの場合	:処理を続ける
 *						FALSEの場合 :処理を中断して初期化失敗で返る
 *
 *	<out>		:	なし
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’06.08.30	原		マルチ画面同時出力対応のために引数
 *										nLogicalTaskIDを追加
 */
short GEMTInitEvent( short nLogicalTaskID )
{
#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIMTInitEvent == NULL) {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return FALSE;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	if(!gftFunctionTable.fpGPIMTInitEvent(nLogicalTaskID)) {
		return FALSE;
	}

	/* タイマ初期化 */
	if(nLogicalTaskID == 0/*制御タスク*/) {
		if(!GPIInitTimer()) {
			return FALSE;
		}
	}

	return TRUE;
}

/*---------------------------------------------------------------------------
	GEQuitEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベントシステム終了処理
 *
 *	<parameter> :	(i)short nLogicalTaskID;	:タスク識別子(0～)
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	GEQuitEventは、nLogicalTaskIDで指定されたタスク用の
 *					イベントキューに対して終了処理を実行する。
 *
 *					実際にはGPIQuitEvent関数をコールすることで、イベントキューは
 *					GPI内で管理される。
 *
 *	<in>		:	GPIQuitEvent()の戻り値
 *						TRUEの場合	:処理を続ける
 *						FALSEの場合 :処理を中断する
 *
 *	<out>		:	なし
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.08.30	原		マルチ画面同時出力対応のために引数
 *										nLogicalTaskIDを追加
 */
void GEMTQuitEvent( short nLogicalTaskID )
{
#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIMTQuitEvent == NULL) {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	gftFunctionTable.fpGPIMTQuitEvent( nLogicalTaskID );
}

/*---------------------------------------------------------------------------
	GECreateEventMessage_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベント構造体（GEventMessage）に値を定義する
 *
 *	<parameter> :	(i)unsigned short usMessage;	: イベントメッセージ
 *					(i)short nLogicalTaskID;		: イベント配信先(タスク)
 *					(i)void *pvTarget;				: イベント配送先(オブジェクト)
 *					(i)long lLParam;				: 付加情報下位
 *					(i)long lUParam;				: 付加情報上位
 *
 *	<return>	:	イベント構造体
 *
 *	<description>
 *				:	GESetEventMessage2は、従来のGESetEventMessageに引数
 *					nLogicalTaskIDを追加してイベント配信先タスクを指定できるよう
 *					にしたもの。
 *
 *					nLogicalTaskIDには0からのタスク識別子を指定する以外に以下の
 *					特殊値を指定できる。
 *
 *						GE_TASK_MULTICAST	・・全てのGUIタスクに対してマルチ
 *												にイベントを発信する
 *						GE_TASK_THIS		・・自タスクに対してイベントを発信
 *												する
 *						GE_TASK_CONTROL 	・・制御タスクに対してイベントを発信
 *												する
 *
 *					従来のGESetEventMessageは自タスクにのみイベント配信できる。
 *
 *	<in>		:	引数nLogicalTaskID
 *						GE_TASK_THISの場合	:GPIGetCurrentTaskID()の戻り値を
 *											 元値と置き換える
 *
 *	<out>		:	戻り値(イベント構造体)
 *						usMessage		:引数usMessageを格納
 *						nLogicalTaskID	:LogicalTaskIDを格納
 *						pvTarget		:引数pvTargetを格納
 *						lLParam 		:引数lLParamを格納
 *						lUParam 		:引数lUParamを格納
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.08.30	原		新規
 */
GEventMessage GEMTCreateEventMessage(unsigned long ulMessage, short nLogicalTaskID, void *pvTarget, long lLParam, long lUParam)
{
	GEventMessage	gemMsg;

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID == NULL) {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		memset( &gemMsg, 0x00, sizeof(GEventMessage) );	/*  '07/01/18 */
		return gemMsg;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	gemMsg.ulMessage	  = ulMessage;			/*  メッセージ識別子 */
	gemMsg.nLogicalTaskID = nLogicalTaskID; 	/*  送信先(タスク) */
	gemMsg.pvTarget 	  = pvTarget;			/*  送信先(オブジェクト) */
	gemMsg.lLParam		  = lLParam;			/*  パラメータ① */
	gemMsg.lUParam		  = lUParam;			/*  パラメータ② */

	return gemMsg;
}

/*---------------------------------------------------------------------------
	GESetEvent
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベント登録
 *
 *	<parameter>	:	(i)GEventMessage gemMsg;	: イベント情報
 *					(i)short fMarge;			: マージフラグ
 *
 *	<return>	:	FALSE	:登録失敗
 *					TRUE	:登録成功
 *
 *	<description>
 *				:	イベントを登録する。
 *					マージフラグは同じイベントがあった場合に、
 *					マージするかしないかを設定する。
 *					fMarge
 *						FALSE	･･･マージしない
 *						TRUE	･･･マージする
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’06.08.30	原		新規
 */
short GEMTSetEvent(GEventMessage gemMsg, short fMarge)
{
	int 		i, n;			/*  ループカウンタ */
	int 		nNumTask;		/*  起動しているGUIタスク数 */
	short * 	pTaskIdTbl; 	/*   */
	short		nTaskID;		/*   */
	GEventQueue *	pQueue; 	/*  */
	short		nRetValue = TRUE;	/*  */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetAllTaskID			  == NULL ||
	   gftFunctionTable.fpGPIGetCurrentTaskID	      == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTOnSetEvent			  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return FALSE;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	switch(gemMsg.nLogicalTaskID) {
		case GE_TASK_MULTICAST:
			nNumTask = gftFunctionTable.fpGPIGetAllTaskID(&pTaskIdTbl);
			break;
		case GE_TASK_THIS:
			nNumTask = 1;
			nTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
			pTaskIdTbl = &nTaskID;
			break;
		case GE_TASK_OTHERS:
			nNumTask = gftFunctionTable.fpGPIGetAllTaskID(&pTaskIdTbl);
			nTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
			for(i = 0; i < nNumTask; i++) {
				if(pTaskIdTbl[i] == nTaskID) {
					nNumTask -= 1;
					break;
				}
			}
			for(; i < nNumTask; i++) {
				pTaskIdTbl[i] = pTaskIdTbl[i + 1];
			}
			break;
		case GE_TASK_CONTROL:
			nNumTask = 1;
			nTaskID = 0;	/* = 制御タスク*/
			pTaskIdTbl = &nTaskID;
			break;
		default:
			nNumTask = 1;
			nTaskID = gemMsg.nLogicalTaskID;
			pTaskIdTbl = &nTaskID;
			break;
	}

	/*  GUIタスク数分ループする */
	for(i = 0; i < nNumTask; i++) {
		/*  キューバッファを取得 */
		pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(pTaskIdTbl[i]);
		if(pQueue == NULL) {
			nRetValue = FALSE;
			continue;
		}

		/*  排他フラグを取得 */
		if(!gftFunctionTable.fpGPIMTGetEventSemaphore(pTaskIdTbl[i], -1)) {
			nRetValue = FALSE;
			continue;
		}

		/*  書き込みポインタ上のキューが空いているか否か */
		if(!pQueue->gemSystem[pQueue->nWrite].cEvent) {
			/*  */
			if(fMarge == TRUE) {
				/*  同一メッセージがキュー内に存在するか否か確認する */
				for(n = 0; n < MAX_EVENT_MESSAGE; n++) {
					if(pQueue->gemSystem[n].cEvent && 
					   pQueue->gemSystem[n].gemEvent.ulMessage == gemMsg.ulMessage) {
						break;
					}
				}
				/*  同一メッセージがあれば重複登録しない */
				if(n < MAX_EVENT_MESSAGE) {
					(void)gftFunctionTable.fpGPIMTReleaseEventSemaphore(pTaskIdTbl[i]);	/*  排他フラグ解放 */
					continue;
				}
			}

			/*  キューにメッセージを登録 */
			pQueue->gemSystem[pQueue->nWrite].gemEvent = gemMsg;
			pQueue->gemSystem[pQueue->nWrite].cEvent   = TRUE;

			/*  書き込みポインタを移動 */
			++(pQueue->nWrite);
			if(pQueue->nWrite >= MAX_EVENT_MESSAGE) {
				pQueue->nWrite = 0;
			}

			/*  イベントフラグをシグナル状態へ */
			if(!gftFunctionTable.fpGPIMTOnSetEvent(pTaskIdTbl[i])) {
				nRetValue = FALSE;
			}
		}

		/*  排他フラグを解放 */
		(void)gftFunctionTable.fpGPIMTReleaseEventSemaphore(pTaskIdTbl[i]);
	}

	return nRetValue;
}

/*---------------------------------------------------------------------------
	GEGetEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベント取得
 *
 *	<parameter>	:	(i)short nLogicalTaskID;	:タスク識別子
 *					(i)GEventMessage *gemMsg;	:イベント情報へのポインタ
 *					(i)long lTimeOut;			:タイムアウト
 *
 *	<return>	:	FALSE	:イベントなし
 *					TRUE	:イベントあり
 *
 *	<description>
 *				:	イベントを取得する。
 *					タイムアウト時間経過するまでイベントが発生しない
 *					場合は、待ち状態になる。
 *
 *	<in>		:	gemMsg:イベント情報構造体へのポインタ
 *						lTimeOut:タイムアウト
 *					
 *	<out>		:	戻り値:
 *						FALSE:
 *							1)イベント処理タイムアウト時
 *						TRUE:
 *							
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.09.14	原		新規
 */
short GEMTGetEvent(short nLogicalTaskID, GEventMessage *gemMsg, long lTimeOut)
{
	GEventQueue *	pQueue; 	/*  キュー */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID      == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTWaitEvent			  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTOnGetEvent			  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return FALSE;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	/**/
	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	/*  キューバッファを取得 */
	pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(nLogicalTaskID);
	if(pQueue == NULL) {
		return FALSE;
	}

	/*  イベント待ち */
	if(!gftFunctionTable.fpGPIMTWaitEvent(nLogicalTaskID, lTimeOut)) {
		return FALSE;
	}

	/*  排他フラグを取得 */
	if(!gftFunctionTable.fpGPIMTGetEventSemaphore(nLogicalTaskID, -1)) {
		return FALSE;
	}

	/*  キュー内のメッセージ検索 */
	while( pQueue->nRead != pQueue->nWrite ){
		if( pQueue->gemSystem[pQueue->nRead].cEvent ){
			break;
		}
		/*  読み出しポインタを移動 */
		++(pQueue->nRead);
		if(pQueue->nRead >=  MAX_EVENT_MESSAGE) {
			pQueue->nRead = 0;
		}
	}
	/*  メッセージが無ければ戻る */
	if( pQueue->nRead == pQueue->nWrite && !pQueue->gemSystem[pQueue->nRead].cEvent ){ 
		(void)gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID); 
		return FALSE;
	}
	
	/*  キューからメッセージを取得 */
	*gemMsg = pQueue->gemSystem[pQueue->nRead].gemEvent;
	pQueue->gemSystem[pQueue->nRead].cEvent = FALSE;
	/*  読み出しポインタを移動 */
	++(pQueue->nRead);
	if(pQueue->nRead >=  MAX_EVENT_MESSAGE) {
		pQueue->nRead = 0;
	}

	/*  イベントフラグのシグナル解除 */
	(void)gftFunctionTable.fpGPIMTOnGetEvent(nLogicalTaskID);

	/*  排他フラグを解放 */
	(void)gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);

	return TRUE;
}

/*---------------------------------------------------------------------------
	GEClearTimerEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	タイマイベントの登録を解除
 *
 *	<parameter> :	(i)short nLogicalTaskID;		:タスク識別子
 *					(i)void * pvTarget; 			:配送先オブジェクト
 *					(i) unsigned short usTimerID	：タイマID
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	指定したIDのタイマイベントの登録を解除する。
 *					pvTargetにはタイマイベントをセットした
 *					オブジェクトを指定する。
 *
 *	<note>: 		イベントリスト内からタイマイベント(GM_TIMER)を探し出し
 *					　GEventMessage::pvTarget == 引数pvTarget
 *					　GEventMessage::lLParam == 引数usTimerID
 *					となるものを検索し、イベントリストをクリアする。
 *					イベントが見つかった場合は、GPIOnGetEvent()を呼び出す。
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.09.14	原		新規
 */
void	GEMTClearTimerEvent(short nLogicalTaskID, void *pvTarget, unsigned short usTimerID)
{
	GEventQueue *	pQueue; 	/*  キュー */
	int 		i;				/*  ループカウンタ */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID      == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL ||
	   gftFunctionTable.fpGPIMTOnGetEvent			  == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	/**/
	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	/*  キューバッファを取得 */
	pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(nLogicalTaskID);
	if(pQueue == NULL) {
		return;
	}

	/*  排他フラグを取得 */
	if(!gftFunctionTable.fpGPIMTGetEventSemaphore(nLogicalTaskID, -1)) {
		return;
	}

	/*  タイマイベントを検索し削除する */
	for(i = 0; i < MAX_EVENT_MESSAGE; i++) {
		if(pQueue->gemSystem[i].cEvent && pQueue->gemSystem[i].gemEvent.ulMessage == GM_TIMER) {
			if(pQueue->gemSystem[i].gemEvent.pvTarget == pvTarget && (unsigned short)(pQueue->gemSystem[i].gemEvent.lLParam) == usTimerID) {
				/*  キューから削除 */
				pQueue->gemSystem[i].cEvent = FALSE;
				/*  イベントフラグのシグナル解除 */
				gftFunctionTable.fpGPIMTOnGetEvent(nLogicalTaskID);
			}
		}
	}

	/*  排他フラグを解放 */
	gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);
}


/*---------------------------------------------------------------------------
	GEClearTargetEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	指定の配送先イベントの登録を解除
 *
 *	<parameter> :	(i)short nLogicalTaskID;	:タスク識別子
 *					(i)void * pvTarget; 		:配送先オブジェクト
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	pvTargetで指定した配送先のイベントの登録を解除する。
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.09.14	原		新規
 */
void	GEMTClearTargetEvent(short nLogicalTaskID, void *pvTarget)
{
	short		nPos, nCPos;	/*  */
	GEventQueue *	pQueue; 	/*  キュー */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID	      == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL ||
	   gftFunctionTable.fpGPIMTOnGetEvent			  == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	/**/
	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	/*  キューバッファを取得 */
	pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(nLogicalTaskID);
	if(pQueue == NULL) {
		return;
	}

	/*  排他フラグを取得 */
	if(!gftFunctionTable.fpGPIMTGetEventSemaphore(nLogicalTaskID, -1 )) {
		return;
	}

	/*  読出し位置を初期位置として設定 */
	nCPos = pQueue->nRead;
	nPos = pQueue->nRead;

	while( nCPos != pQueue->nWrite ){
		if( pQueue->gemSystem[nCPos].cEvent ){
			if( pvTarget == pQueue->gemSystem[nCPos].gemEvent.pvTarget ){
				pQueue->gemSystem[nCPos].cEvent = FALSE;
				gftFunctionTable.fpGPIMTOnGetEvent(nLogicalTaskID);	
			}else{
				if( nCPos != nPos ){
					if( pQueue->gemSystem[nPos].cEvent ){
						/* コピー先に既にイベントがあればクリアする */
						gftFunctionTable.fpGPIMTOnGetEvent(nLogicalTaskID);
					}
					memcpy( &pQueue->gemSystem[nPos], &pQueue->gemSystem[nCPos], sizeof(GSystemEvent) );
					pQueue->gemSystem[nCPos].cEvent = FALSE;
					nPos++;
					if( nPos >= MAX_EVENT_MESSAGE ){
						nPos = 0;
					}
				}else{
					nPos++;
					if( nPos >= MAX_EVENT_MESSAGE ){
						nPos = 0;
					}
				}
			}
		}
		nCPos++;
		if( nCPos >= MAX_EVENT_MESSAGE ){
			nCPos = 0;
		}
	}

	pQueue->nWrite = nPos;

	/*  排他フラグを解放 */
	gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);

	return;
}

/*---------------------------------------------------------------------------
	GECheckEventEntry_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベントキュー内に指定イベントが存在するか否かを確認する。
 *
 *	<parameter> :	(i)short nLogicalTaskID;		:タスク識別子
 *					(i)unsigned short usMessage;	:メッセージ種別
 *
 *	<return>	:	FALSE	:イベントキューに該当するイベントメッセージが存在しなかった
 *					TRUE	:イベントキューに該当するイベントメッセージが存在した
 *
 *	<description>
 *				:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在するか否かを確認する。
 *
 *	<in>		:	usMessage:イベントメッセージ
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.09.14	原		新規
 */
short	GEMTCheckEventEntry(short nLogicalTaskID, unsigned long ulMessage)
{
	int 	iLoop;				/*  ループカウンタ */
	GEventQueue *	pQueue; 	/*  キュー */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID	      == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return FALSE;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	/**/
	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	/*  キューバッファを取得 */
	pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(nLogicalTaskID);
	if(pQueue == NULL) {
		return FALSE;
	}

	/*  排他フラグを取得 */
	if(!gftFunctionTable.fpGPIMTGetEventSemaphore(nLogicalTaskID, -1)) {
		return FALSE;
	}

	/* イベントのチェック */
	iLoop = pQueue->nRead;
	while( iLoop != pQueue->nWrite ){
		if( pQueue->gemSystem[iLoop].cEvent 
		 && pQueue->gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){
			gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);		/*  排他フラグ解放 */
			return TRUE;
		}
		if( ++iLoop >=	MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/*  排他フラグを解放 */
	(void)gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);

	return FALSE;
}

/*---------------------------------------------------------------------------
	GECheckTargetEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベントキュー内に指定イベントが存在する場合その情報を取得する。
 *
 *	<parameter>	:	(i)short nLogicalTaskID;		:タスク識別子
 *					(i)unsigned short usMessage;	:メッセージ種別
 *
 *	<return>	:	NULL以外	:イベントキューに該当するイベントメッセージが
 *								 存在した。該当イベント情報へのポインタが返る。
 *					NULL		:イベントキューに該当するイベントメッセージが
 *								 存在しなかった。
 *
 *	<description>
 *				:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在した場合、そのイベントへのポインタを返す。
 *					取得したイベント情報はイベントキューより削除されない。
 *
 *	<in>		:	usMessage:イベントメッセージ
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.09.14	原		新規
 */
GEventMessage * GEMTCheckTargetEvent(short nLogicalTaskID, unsigned long ulMessage)
{
	int 		iLoop;			/*  ループカウンタ */
	GEventQueue *	pQueue; 	/*  キュー */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return NULL;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	/**/
	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	/*  キューバッファを取得 */
	pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(nLogicalTaskID);
	if(pQueue == NULL) {
		return NULL;
	}

	/*  排他フラグを取得 */
	if(!gftFunctionTable.fpGPIMTGetEventSemaphore(nLogicalTaskID, -1)) {
		return NULL;
	}

	/* イベントのチェック */
	iLoop = pQueue->nRead;
	while( iLoop != pQueue->nWrite ){
		if( pQueue->gemSystem[iLoop].cEvent 
		 && pQueue->gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){
			/*  メッセージを返す */
			gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);	/*  排他フラグ返却 */
			return &pQueue->gemSystem[iLoop].gemEvent;
		}
		if( ++iLoop >=	MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/*  排他フラグを返却 */
	gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);

	return NULL;
}

/*---------------------------------------------------------------------------
	GEGetTargetEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	イベントキュー内に指定イベントが存在する場合その情報を取得する。
 *
 *	<parameter>	:	(i)short nLogicalTaskID;		:タスク識別子
 *					(i)unsigned short usMessage;	:メッセージ種別
 *
 *	<return>	:	NULL以外	:イベントキューに該当するイベントメッセージが
 *								 存在した。該当イベント情報へのポインタが返る。
 *					NULL		:イベントキューに該当するイベントメッセージが
 *								 存在しなかった。
 *
 *	<description>
 *				:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在した場合、そのイベントへのポインタを返す。
 *					取得したイベント情報はイベントキューより削除される。
 *
 *	<in>		:	usMessage:イベントメッセージ
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.09.14	原		新規
 */
GEventMessage * GEMTGetTargetEvent(short nLogicalTaskID, unsigned long ulMessage)
{
	int 		iLoop;			/*  ループカウンタ */
	GEventQueue *	pQueue; 	/*  キュー */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL ||
	   gftFunctionTable.fpGPIMTOnGetEvent			  == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return NULL;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	/**/
	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	/*  キューバッファを取得 */
	pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(nLogicalTaskID);
	if(pQueue == NULL) {
		return NULL;
	}

	/* セマフォ取得 */
	if( !gftFunctionTable.fpGPIMTGetEventSemaphore(nLogicalTaskID, -1 ) ){
		return NULL;
	}

	/* イベントのチェック */
	iLoop = pQueue->nRead;
	while( iLoop != pQueue->nWrite ){
		if( pQueue->gemSystem[iLoop].cEvent 
		 && pQueue->gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){

			/* 該当イベントをキューから削除する */
			pQueue->gemSystem[iLoop].cEvent = FALSE;

			/* GPI側イベント処理 */
			gftFunctionTable.fpGPIMTOnGetEvent(nLogicalTaskID);

			/* セマフォ解放 */
			gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);

			return &pQueue->gemSystem[iLoop].gemEvent;
		}
		if( ++iLoop >=	MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/* セマフォ解放 */
	gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);	

	return NULL;
}


/*---------------------------------------------------------------------------
	GEDeleteTargetEvent_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	指定イベントのイベントキューからの削除
 *
 *	<parameter>	:	(i)short nLogicalTaskID;		:タスク識別子
 *					(i)unsigned short usMessage;	: メッセージ種別
 *
 *	<return>	:	0		:イベントキューに該当するイベントメッセージが存在
 *							 しなかった。
 *					1以上	:イベントキューより削除したイベント情報数が返る。
 *
 *	<description>
 *				:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在した場合、そのイベント情報をイベントキューから削除し、
 *					削除したイベント情報の数を戻り値として返す。
 *
 *	<in>		:	usMessage:イベントメッセージ
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.12	曽田	関数名変更
 *					’06.09.14	原		新規
 */
short GEMTDeleteTargetEvent( short nLogicalTaskID, unsigned long ulMessage )
{
	int 		iLoop;			/*  ループカウンタ */
	short		nCount = 0; 	/*  */
	GEventQueue *	pQueue; 	/*  キュー */

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetCurrentTaskID		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventQueue		  == NULL ||
	   gftFunctionTable.fpGPIMTGetEventSemaphore	  == NULL ||
	   gftFunctionTable.fpGPIMTReleaseEventSemaphore == NULL ||
	   gftFunctionTable.fpGPIMTOnGetEvent			  == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return 0;	/*  '07/01/18 */
	}
#endif/*CHECK_GPI_FUNCTION*/

	/**/
	if(nLogicalTaskID == GE_TASK_THIS) {
		nLogicalTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}

	/*  キューバッファを取得 */
	pQueue = (GEventQueue *)gftFunctionTable.fpGPIMTGetEventQueue(nLogicalTaskID);
	if(pQueue == NULL) {
		return 0;
	}

	/* セマフォ取得 */
	if( !gftFunctionTable.fpGPIMTGetEventSemaphore(nLogicalTaskID, -1 ) ){
		return 0;
	}

	/* イベントのチェック */
	iLoop = pQueue->nRead;
	while( iLoop != pQueue->nWrite ){
		if( pQueue->gemSystem[iLoop].cEvent 
		 && pQueue->gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){

			/* 該当イベントをキューから削除する */
			pQueue->gemSystem[iLoop].cEvent = FALSE;

			/* 削除したイベント数をカウント */
			nCount++;

			/* GPI側イベント処理 */
			gftFunctionTable.fpGPIMTOnGetEvent(nLogicalTaskID);
		}
		if( ++iLoop >=	MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/* セマフォ解放 */
	gftFunctionTable.fpGPIMTReleaseEventSemaphore(nLogicalTaskID);	

	return nCount;
}

#endif /* GMULTITASK */
