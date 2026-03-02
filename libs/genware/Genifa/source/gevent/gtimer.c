#ifdef WIN32
#include <windows.h>
#endif

#include "genifa.h"
#include "gprivate.h"
#include "gevent.h"

#define FOR_NS_SYSTEMTIME


typedef struct GTimerEvent{
	char			cTimer;			/*  使用/未使用フラグ */
	GSystemTime		gstLastTime;	/*  タイマ起動時間 */
	short			nLogicalTaskID;	/*  タイマ起動タスク識別子 */
	void *			pvTarget;		/*  配信先オブジェクト */
	unsigned short	usTimerID;		/*  タイマ識別子 */
	unsigned long	ulTimeOut;		/*  タイマ周期 */
}GTimerEvent;

static GTimerEvent gteTimer[MAX_EVENT_TIMER] = {{0, {0, 0}, -1, NULL, 0, 0}, /*以降の配列も同様に初期化される*/};

/*
 *	<summary>	:	タイマイベント登録
 *
 *	<parameter>	:	(i)void *pvTarget;			: 配送先
 *					(i)unsigned short usTimerID;: タイマID
 *					(i)unsigned long ulTimeOut;	: タイマ間隔
 *
 *	<return>	:	FALSE	:タイマイベント登録失敗
 *					TRUE	:タイマイベント登録成功
 *
 *	<description>
 *				:	タイマイベントを登録する。
 *
 *	<note>		:	登録に成功した場合、タイマイベントが指定したタイマ間隔
 *					毎に発行される。
 * 					タイマイベントの登録に成功した場合は、該当個所の
 *					GTimerEvent構造体に以下の情報が格納される。
 *						GTimerEvent::cTimer			:TRUE
 *						GTimerEvent::gstLastTime	:登録時のシステム時間
 *						GTimerEvent::pvTarget		:引数pvTarget
 * 						GTimerEvent::usTimerID		:引数usTimerID
 * 						GTimerEvent::ulTimeOut		:引数ulTimeOut
 *					タイマイベントの登録が失敗してFALSEが返る条件は以下の
 *					とおりである。
 *						○タイマイベントリストに空きがない場合。
 *						　タイマイベントリストにへ標準でMAX_EVENT_TIMER
 *						　個までタイマイベント登録可能。
 * 						○既に同じusTimerID値でタイマイベントが登録されている場合
 *						　一旦GEKillTimerをする必要がある。
 *
 *	<exception>	:	pvTargetがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'06.09.14	原		マルチ画面同時出力対応
 */
short GESetTimer( void *pvTarget, unsigned short usTimerID, unsigned long ulTimeOut )
{
	short	n;						/*  ループカウンタ */
	short	fReturn = FALSE;		/*  戻り値 */
	short	nCurrentTaskID = -1;	/*  カレントタスクのタスク識別子 */
									/* 	(-1 = 未使用) */

	/*  タイマ用セマフォを取得 */
	(void)GPIGetTimerSemaphore(-1L);

	/*  */
	if(gftFunctionTable.fpGPIGetCurrentTaskID != NULL) {
		nCurrentTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/

	for( n = 0; n < MAX_EVENT_TIMER; n++ ){
		if( gteTimer[n].pvTarget == pvTarget && gteTimer[n].usTimerID == usTimerID ){
			/*対象および、IDが一致するときには登録しない */
			break;
		}

		if( gteTimer[n].cTimer == FALSE ){
			/*  パラメータ設定 */
			gteTimer[n].nLogicalTaskID = nCurrentTaskID;		/*  カレントタスク識別子 */
			gteTimer[n].pvTarget       = pvTarget;				/*  配信先オブジェクト */
			gteTimer[n].usTimerID      = usTimerID;				/*  タイマ識別子 */
			gteTimer[n].ulTimeOut      = ulTimeOut;				/*  タイマ周期 */
			GPIGetSystemTime(&gteTimer[n].gstLastTime);			/*  タイマ起動時間 */
			/*  ステータスを'使用中'へ */
			gteTimer[n].cTimer = TRUE;
			fReturn = TRUE;
			break;
		}
	}

	/*  タイマ用セマフォを解放 */
	(void)GPIReleaseTimerSemaphore();

	return fReturn;
}

/*
 *	<summary>	:	タイマイベント登録解除
 *
 *	<parameter>	:	(i)void *pvTarget;			: 配送先
 *					(i)unsigned short usTimerID;: 解除するタイマID
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	タイマイベントの登録を解除する。
 *
 *	<note>		:	GTimerEvent::cTimerがTRUEとなっているタイマイベントの中から
 *					　GTimerEvent::pvTargetが引数のpvTarget
 *					　GTimerEvent::usTimerIDがusTimerID
 *					となっているものを見つけ出し、該当個所の
 *					GTimerEvent構造体に以下の情報が格納される。
 *						GTimerEvent::cTimer			:FALSE
 *						GTimerEvent::gstLastTime	:0
 *						GTimerEvent::pvTarget		:NULL
 * 						GTimerEvent::usTimerID		:0
 * 						GTimerEvent::ulTimeOut		:0
 *					次にGEClearTimerEventを呼び出し、イベントリストから、
 *					タイマイベントを削除する。
 *
 *	<exception>	:	pvTargetがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'06.09.14	原		マルチ画面同時出力対応
 */
void GEKillTimer( void *pvTarget, unsigned short usTimerID )
{
	short	n;					/*  ループカウンタ */
	short	nLastTaskID;		/*  タスク識別子 */
	short	nCurrTaskID = -1;	/*  〃          (-1=タスク未使用) */

	/*  タイマ用セマフォを取得 */
	(void)GPIGetTimerSemaphore(-1L);

#ifdef GMULTITASK
	/*  マルチ画面対応ならば、カレントタスクのタスク識別子を取得 */
	if(gftFunctionTable.fpGPIGetCurrentTaskID != NULL) {
		nCurrTaskID = gftFunctionTable.fpGPIGetCurrentTaskID();
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/
#endif

	for( n = 0; n < MAX_EVENT_TIMER; n++ ){
		if(	gteTimer[n].cTimer         == TRUE        &&
			gteTimer[n].nLogicalTaskID == nCurrTaskID &&
			gteTimer[n].pvTarget       == pvTarget    &&
			gteTimer[n].usTimerID      == usTimerID) {

			/*  タスク識別子を保持 */
			nLastTaskID = gteTimer[n].nLogicalTaskID;
			/*  パラメータクリア */
			gteTimer[n].nLogicalTaskID = -1;		/*  タイマ起動タスク識別子 */
			gteTimer[n].pvTarget       = NULL;		/*  配信先オブジェクト */
			gteTimer[n].usTimerID      = 0;			/*  タイマ識別子 */
			gteTimer[n].ulTimeOut      = 0;			/*  タイマ周期 */
			GDMZeroClear(&gteTimer[n].gstLastTime, sizeof(GSystemTime));
													/*  タイマ起動時間 */
			/*  ステータスを'未使用'へ */
			gteTimer[n].cTimer = FALSE;
			/*  イベントキューから該当イベントを破棄 */
#ifdef GMULTITASK
			GEMTClearTimerEvent(nLastTaskID, pvTarget, usTimerID);
#else
			GEClearTimerEvent(pvTarget, usTimerID);
#endif
			break;
		}
	}

	/*  タイマ用セマフォを解放 */
	(void)GPIReleaseTimerSemaphore();
}

/*
 *	<summary>	:
 *
 *	<parameter>	:
 *
 *	<return>	:
 *
 *	<description>
 *				:
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 */
void GEKillTargetTimer(void *pvTarget)
{
	short n;

	/*  タイマ用セマフォを取得 */
	(void)GPIGetTimerSemaphore(-1L);

	/*  該当するタイマを停止 */
	for( n = 0; n < MAX_EVENT_TIMER; n++ ){
		if( gteTimer[n].cTimer == TRUE && gteTimer[n].pvTarget == pvTarget ){
			/*  タイマテーブルより削除する */
			gteTimer[n].cTimer         = FALSE;	/*  */
			gteTimer[n].nLogicalTaskID = -1;	/*  */
			gteTimer[n].pvTarget       = NULL;	/*  */
			gteTimer[n].usTimerID      = 0;		/*  */
			gteTimer[n].ulTimeOut      = 0;		/*  */
			GDMZeroClear(&gteTimer[n].gstLastTime, sizeof(GSystemTime));
												/*  */
		}
	}

	/*  タイマ用セマフォを解放 */
	(void)GPIReleaseTimerSemaphore();
}

/*
 *	<summary>	:	タイマイベント発行確認
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	タイマイベントの発行を確認する。
 *					発行するタイマイベントがあればイベント登録する。
 *
 *	<note>		:	現在のシステム時刻を取得後、
 *					GTimerEvent::cTimerがTRUEとなっているタイマイベントの中から
 *					前回発行システム時刻と現在発行システム時刻の差が
 *					GTimerEvent::ulTimeOutで指定された間隔以上経過していたら
 *					GESetEventでタイマイベントを発行する。
 *					イベントのパラメータは以下のとおりである。
 *						usMessage	:GM_TIMER
 *						pvTarget	:GTimerEvent::pvTarget
 *						lLParam		:GTimerEvent::usTimerID
 *						lUParam		:0
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'06.09.14	原		マルチ画面同時出力対応
 */
void GECheckTimer( void )	/*  ILC 引数がない場合の宣言修正 */
{
	short			n;
	short			sResult;
	unsigned long	ulDiffTime;
	GSystemTime		gstNowTime;
	GSystemTime		gstDiffTime;

	/*  タイマ用セマフォを取得 */
	if(!GPIGetTimerSemaphore(10L/*[ms]*/)) {
		/*  10ms待ってもセマフォが取得できなければ終了 */
		return;
	}

	GPIGetSystemTime( &gstNowTime );

	for( n = 0; n < MAX_EVENT_TIMER; n++ ){
		if( gteTimer[n].cTimer == TRUE ){
			gstDiffTime = GEDiffTime( &gteTimer[n].gstLastTime, &gstNowTime );
#ifdef FOR_NS_SYSTEMTIME
			ulDiffTime = (gstDiffTime.ulUTime * 1000) + gstDiffTime.ulLTime;
#else	/*#ifdef FOR_NS_SYSTEMTIME*/
			ulDiffTime = *(unsigned long*)&gstDiffTime;
#endif	/*#ifdef FOR_NS_SYSTEMTIME*/

			if( ulDiffTime < gteTimer[n].ulTimeOut ) continue;

#ifdef GMULTITASK
			sResult = GEMTSetEvent(GEMTCreateEventMessage(GM_TIMER, gteTimer[n].nLogicalTaskID, gteTimer[n].pvTarget, gteTimer[n].usTimerID, 0), FALSE);
#else
			sResult = GESetEvent(GECreateEventMessage(GM_TIMER, gteTimer[n].pvTarget, gteTimer[n].usTimerID, 0), FALSE);
#endif
			if(sResult == TRUE ){
				gteTimer[n].gstLastTime = gstNowTime;
			}
		}
	}

	/*  タイマ用セマフォを解放 */
	(void)GPIReleaseTimerSemaphore();
}


/*
*
*   <histroy>:  1.00         関数作成	
*
*	<summary>:	システム時刻設定
*
*	<parameter>:	GSystemTime *pSystemTime;	:システム時刻
*
*	<return>:	FALSE:	設定失敗
*				TRUE:	設定成功
*
*	<description>:	現在のシステム時刻を設定する。
*	<note>:			GPISetSystemTimeのラップ関数
*
*	<exception>:	pSystemTimeがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short GESetSystemTime( GSystemTime *pSystemTime )
{
#ifdef CHECK_PARAMETER
	if (pSystemTime == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE; */
	}
#endif

	return GPISetSystemTime( pSystemTime );
}

/*
*
*   <histroy>:  1.00    T.Sota      関数作成	（2002/07/03)
*
*	<summary>:	システム時刻取得
*
*	<parameter>:	GSystemTime *pSystemTime;	:システム時刻格納用
*
*	<return>:	FALSE:	取得失敗
*				TRUE:	取得成功
*
*	<description>:	現在のシステム時刻を取得する。
*	<note>:			GPIGetSystemTimeのラップ関数
*
*	<exception>:	pSystemTimeがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short GEGetSystemTime( GSystemTime *pSystemTime )
{
#ifdef CHECK_PARAMETER
	if (pSystemTime == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE; */
	}
#endif

	return GPIGetSystemTime( pSystemTime );
}

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	システム時刻比較
*
*	<parameter>:	GSystemTime *pSystemTime1;	:システム時刻
*					GSystemTime *pSystemTime2;	:システム時刻
*
*	<return>:	時刻の差
*
*	<description>:	2つの時刻を比較する
*	<note>:			pSystemTime1 == pSystemTime2の場合 0
*					pSystemTime1 > pSystemTime2の場合 <0(負)
*					pSystemTime1 < pSystemTime2の場合 >0(正)
*
*	<exception>:	pSystemTime1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					pSystemTime2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
long GECompareSystemTime( GSystemTime *pSystemTime1,GSystemTime *pSystemTime2 )
{
#ifdef CHECK_PARAMETER
	if (pSystemTime1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0; */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pSystemTime2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0; */
	}
#endif

	return pSystemTime2->ulLTime - pSystemTime1->ulLTime;
}

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	システム時刻比較
*
*	<parameter>:	GSystemTime *pstBefore;	:システム時刻(過去)
*					GSystemTime *pstNow;	:システム時刻(現在)
*
*	<return>:	時刻の差
*
*	<description>:	2つの時刻を比較する。
*
*	<exception>:	pstBeforeがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*					pstNowがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
GSystemTime GEDiffTime( GSystemTime *pstBefore, GSystemTime *pstNow )
{
	GSystemTime st={0, 0};

#ifdef CHECK_PARAMETER
	if (pstBefore == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return st; */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pstNow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return st; */
	}
#endif

	if(pstBefore->ulLTime < pstNow->ulLTime){
		st.ulLTime = pstNow->ulLTime - pstBefore->ulLTime;
		st.ulUTime = pstNow->ulUTime - pstBefore->ulUTime;
	}else{
#ifdef FOR_NS_SYSTEMTIME
		st.ulLTime = (pstNow->ulLTime + 1000) - pstBefore->ulLTime;
#else	/*#ifdef FOR_NS_SYSTEMTIME*/
		st.ulLTime = (0xFFFFFFFF - pstBefore->ulLTime+1) +pstNow->ulLTime;
#endif	/*#ifdef FOR_NS_SYSTEMTIME*/
		st.ulUTime = pstNow->ulUTime - pstBefore->ulUTime - 1;
	}

	return st;
}

