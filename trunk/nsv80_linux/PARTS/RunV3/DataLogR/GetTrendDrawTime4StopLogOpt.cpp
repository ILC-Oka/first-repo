// @(h) TrendDraw.cpp
//		データログ部品の描画処理

/*
	データログ（トレンドグラフ）部品表示関数群
*/
#include "partscommoninclude.h"
#include "StructDataLog.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif


///#define	TRENDDRAW_DEBUG_PRINT			1		///< デバッグ用出力用

inline void noFunc_GetTrendDrawTime4StopLogOpt(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_GetTrendDrawTime4StopLogOpt
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* 表示更新ﾋﾞｯﾄがONの場合は表示最新時刻を更新する  (キョーリ専用)
* @return	BOOL :	表示更新フラグ
* @see	GetTrendDrawTime4StopLogOpt
*/
static BOOL OnDisplayUpdateTime( void *pHandle, PARTS_STRUCT_RUN *pMem,PDLOG_OPTION	pOption,short *pDispPos )
{
	BOOL				bDispFlag=FALSE;

	if (pMem->nRefresh && IPSSIsNumrDisp(&pMem->numrRefresh) == 1 ){
		/* 表示更新ﾋﾞｯﾄ == ON */
		if (IPSSIsNumrSet(&pMem->numrDispPos)){
			IPSSIsNumrData( &pMem->numrDispPos, (void*)pDispPos );
			// todo 2. 時間軸ｶｰｿﾙ情報ｾｯﾄ
			if( pMem->nCursorSearch==0 ) {		// 表示中更新で移動
				/* 表示更新ﾋﾞｯﾄ -> OFF */
				IPSSDeviceWriteAddress( pHandle, &pMem->addressRefresh, 0,pMem->numrRefresh.wLocalNum );
				// 2000.2.10 Pause 開始時間はON時に更新される
				/* NSV6 ﾎﾟｰｽﾞ時刻設定 */
				set_pause_time( pHandle, pMem );
				if(!pMem->nPaused){		// 00.10.6 K.Konomi Pauseボタンの表示が切り替わらない
					pMem->nDrawAll = 1;
				}
				pMem->nPaused = 1;
				/* NSV6 ｽｸﾛｰﾙ移動の秒・分・時対応 */
				if( pOption && pOption->nTimeUnit == 1 ){		// min
					*pDispPos *= 60;
				}else if( pOption && pOption->nTimeUnit == 2 ){	// hour
					*pDispPos *= 3600;
				}else{											// sec
					*pDispPos *= 1;
				}
				if(pMem->tmDispNew + *pDispPos > pMem->tmDataNew){
					pMem->tmDispNew = pMem->tmDataNew;
				}else if(pMem->tmDispNew + *pDispPos < pMem->tmDataOld+pMem->lDispTime){
					pMem->tmDispNew = pMem->tmDataOld+pMem->lDispTime;
				}else{
					pMem->tmDispNew += *pDispPos;
				}
				bDispFlag=TRUE;
			}
		}
	}
	return bDispFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログの時間情報取得処理 (NSV6でDrawTrendから分割)\n
* 1)時間軸スケールを秒単位で返す\n
* 2)ログ時間を秒単位で返す\n
* 3)表示範囲の先頭・最終の時刻をデータログ用構造体にセットする   \n
*                                                                \n
*                  |                        |                    \n
*                  |                 +-----+|-----+              \n
*            +-----+-----+           |      |     |              \n
*            |     |     |     +-----+      |     +-----+        \n
*       +-----     |     |     |            |                    \n
*                  |     +-----+            |                    \n
*                  +------------------------+                    \n
*       ↑         ↑                      ↑           ↑       \n
*       最古ﾃﾞｰﾀ   表示最古                表示最新     最新ﾃﾞｰﾀ \n
*
* @param	void					*pHandle		I:部品ハンドル
* @param	PARTS_STRUCT_RUN		*pMem			I:データログ部品情報のポインタ
* @param	long					*plDispTime		O:時間軸スケール
* @param	long					*plLogTime		O:ログ時間
* @param	BOOL					*bMustCheckRing	O:ﾘﾝｸﾞ有無
* @param	PPANEL_DLOG_ITEM		pItem			I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR			I:データログ設定情報(RUN専用設定) \n
* @param	BOOL					bSPU			I:SPUﾌﾗｸﾞ
*
* @return	long :	表示先頭データ位置\n
*
* @see	TrendDraw
* @note		2004-04-07	Ver6 最新中央表示対応
*			2004-04-06	Ver6 読み出したCSVのみ表示対応
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
* @todo 1	2004-07-01	Ver6 表示更新制御時時間軸ｶｰｿﾙ表示情報更新
*/
long GetTrendDrawTime4StopLogOpt(
								void					*pHandle,
								PARTS_STRUCT_RUN		*pMem,
								long					*plDispTime,
								long					*plLogTime,
								BOOL					*bMustCheckRing,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								BOOL					bSPU
								)
{
	long			lDispTime = 0;		/* 表示時間長 */
	long			lLogTime = 0;		/* 表示可能時間長 */
	long			lDispHead = -1;		/* 表示先頭データのテーブルインデックス位置 */
	long			lDispNow = -1;		/* 表示最新データのテーブルインデックス位置 */
	time_t			tmOld = 0;			/* 最古データ日時         */
	time_t			tmNew = 0;			/* 表示最新日時           */
	time_t			tmNew0 = 0;			/* 表示可能最新データ日時 */
	time_t			tmRange[2] = {0, 0};/* 表示最古[0]と表示最新[1] */
	int				i;					/* カウンタ */
	PDLOG_OPTION	pOption;		/* オプション情報 */
	WORD			wtkOld = 0;		/* 最古データのティック値 */
	WORD			wtkNew = 0;		/* 表示最新のティック値 */
#ifdef _LINUX
	short			nDispTime = 0;
	SYSTEMTIME		stNow = {0};
#endif
	short			nDispPos = 0;
	BOOL			bDispFlag = FALSE;

	long			lHead = 0, lDispOld = 0;
	long			lSampTime = 0;		/*ｻﾝﾌﾟﾘﾝｸﾞ周期(秒)*/
	WORD			wDivision = 0;		/*表示点数*/
#ifdef TRENDDRAW_DEBUG_PRINT
SYSTEMTIME	stTM0 = {0},
			stTM1 = {0};
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/

	/* パラメータチェック */
	if( (pHandle==NULL) || (pMem==NULL) || (plDispTime==NULL) || (plLogTime==NULL) ||
		(bMustCheckRing==NULL) || (pItem==NULL) || (pItemR==NULL) ){
		return( 0 );
	}

	/* NSV6 オプション情報のポインタをセット */
	pOption = ( pMem->nOption && pMem->pOption ) ? pMem->pOption : NULL;

	//////////////////////////////////////////////////////////////////////////////
	/* グラフの時間軸スケールを秒単位で求める 									*/
	//////////////////////////////////////////////////////////////////////////////
	lDispTime = TimeAxisGraphScaleSeekSeconds(pItem, pItemR, pMem);
	//////////////////////////////////////////////////////////////////////////////
	/*時間軸ｽｹｰﾙから点数を取得する*/
	//////////////////////////////////////////////////////////////////////////////
	wDivision = GetTimeAxisScaleDivision(pItem, pItemR, lDispTime);
	//////////////////////////////////////////////////////////////////////////////
	/*ｻﾝﾌﾟﾘﾝｸﾞ周期を取得する*/
	//////////////////////////////////////////////////////////////////////////////
	lSampTime = GetLogSamplingTime(pItem, pItemR);
	//////////////////////////////////////////////////////////////////////////////
	/* 表示更新ﾋﾞｯﾄがONの場合は表示最新時刻を更新する 							*/
	//////////////////////////////////////////////////////////////////////////////
	bDispFlag = OnDisplayUpdateTime(pHandle, pMem, pOption, &nDispPos);
TRENDDRAW_DEBUG_TRACE("\nGetTrendDrawTime4StopLogOpt: *** START *** ---> lDispTime[%d] wDivision[%d]\n", lDispTime, wDivision);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: lHead    [%5d] lDispCnt [%5d]\n", pItemR->lHead, pItem->lDispCnt);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: nDataRead[%5d] lLogCnt  [%5d]\n", pMem->DlogCsv.nDataRead, pMem->DlogCsv.lLogCnt);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: lDispTime[%5d] wDivision[%5d] lSampTime[%5d]\n", lDispTime, wDivision, lSampTime);

	/* 表示時間長設定 */
	pMem->lDispTime = lDispTime;
	if(lDispTime <= 0){
		lDispTime = 0;			// 00.10.23 K.Konomi 0以下でも強制表示
	}

	/* ログデータがある場合は表示する範囲を求める */
// 2004-04-06	Ver6　読み出したCSVのみ表示対応
	// ログデータがあってもpMem->DlogCsv.nDataReadがCSV_MODE_TIMEの場合はログデータを表示しないので、計算処理に入らない
	if (pItemR->lHead >= 0 && pMem->DlogCsv.nDataRead != CSV_MODE_TIME) {		/* Log data 有り */
		/* NSV6:ログデータ有り、CSVデータ有りで時間表示が無ければCSV時間を補正する */
// 2004-04-19	条件変更
		//=================================================================================
		//  [NSV3 Porting] : address fetching from datalog shared memory
		//=================================================================================
		if (
			(pMem->DlogCsv.nDataRead == CSV_MODE_SYNC) &&
			(pMem->DlogCsv.pSaveTime[0] != ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0])			//[NSV3 Porting]
		) {
			time_t tmOrg = pMem->DlogCsv.pSaveTime[0];
			for( i=0 ; i<pMem->DlogCsv.lLogCnt ; i++ ){
				pMem->DlogCsv.pSaveTime[i] = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0] + (pMem->DlogCsv.pSaveTime[i] - tmOrg);			//[NSV3 Porting]
			}
			pMem->DlogCsv.nDataRead = CSV_MODE_SYNC;
		}
		//////////////////////////////////////////////////////////////////////////////
		//表示最新位置と日時取得
		/*最新ﾛｸﾞ位置取得*/
		lHead = pItemR->lHead;
		/*最新表示位置取得*/
		lDispNow = 0;												// 表示最新データ位置初期化
		if (pMem->nPaused) {		/* ポーズ中は表示最新位置、ポーズ以外は最新ログ位置 */
			tmNew = pMem->tmDispNew;
			if (bSPU) {
				wtkNew=0;
			}
			else {
				wtkNew = pMem->wtkNew;		/* NSV6 表示最新のﾃｨｯｸ値 */
			}
			/*ポーズ中はポーズ時点のﾛｸﾞ位置*/
			if (!GetEffectiveLogDataPos(pMem->lPausePos, 1, pItem, pItemR, &lHead)) {	/*指定位置有効ﾃﾞｰﾀﾁｪｯｸ*/
				lHead = pMem->lPausePos;
			}
			/*指定日時ﾁｪｯｸ(ｽｸﾛｰﾙ指示用)*/
			if (tmNew < pMem->tmPaused) {
				/*指定日時のﾛｸﾞ位置取得*/
				lDispNow = pMem->lDispNow;
			}
			else {
				lDispNow = lHead;
			}
		}
		else {
			/*最新ﾛｸﾞ位置が有効ﾃﾞｰﾀかどうかﾁｪｯｸ*/
			if (!GetEffectiveLogDataPos(pItemR->lHead, 1, pItem, pItemR, &lHead)) {	/*指定位置有効ﾃﾞｰﾀﾁｪｯｸ*/
				lHead = pItemR->lHead;
			}
			/*取得した最新ﾛｸﾞ位置から最新ﾛｸﾞﾃﾞｰﾀ日時取得*/
			tmNew = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead];			//[NSV3 Porting]
			if ( bSPU ) {
				wtkNew=0;
			}
			else {
				wtkNew = ((pItemR->offsetwTick))  ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead] : 0;	/* NSV6 最新のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
 			}
			lDispNow = lHead;										/* 最新のﾛｸﾞﾃﾞｰﾀ位置保持 */
		}
		tmNew0 = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];		/* 本当の最新時刻 */			//[NSV3 Porting]
		//////////////////////////////////////////////////////////////////////////////
		/* 最古データ位置と日時を取得する */
		lDispHead = 0;
		//=================================================================================
		//  [NSV3 Porting] : address fetching from datalog shared memory
		//=================================================================================
		if (pItemR->nRinged) {
			if (pItemR->lHead + 1 < pItem->lDispCnt) {
				tmOld = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead+1];			//[NSV3 Porting]
				if ( bSPU ) {
					wtkOld=0;
				} else {
					wtkOld = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[pItemR->lHead+1] : 0;	/* NSV6 最古のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
				}
				lDispHead = pItemR->lHead + 1;
				*bMustCheckRing = TRUE;
			}
			else {
				tmOld = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];			//[NSV3 Porting]
				if( bSPU ) {
					wtkOld=0;
				} else {
					wtkOld = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0] : 0;	/* NSV6 最古のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */ 	//[NSV3 Porting] porting related to DataLog
				}
			}
			/* V40DB_5304 Pause中にﾛｸﾞﾃﾞｰﾀがﾘﾝｸﾞして無くなった場合の対策 2003.03.13 */
			if ((pMem->nPaused) && (tmOld > pMem->tmPaused)) {
				tmOld = pMem->tmPaused;
				if( bSPU ) {
					wtkOld=0;
				} else {
					wtkOld = pMem->wtkPaused ;	/* NSV6 ﾎﾟｰｽﾞ時のﾃｨｯｸ値  */
				}
			}
		}
		else {
			tmOld = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];				//[NSV3 Porting]
			if( bSPU ) {
				wtkOld=0;
			} else {
				wtkOld = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0] : 0;	/* 最古のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
			}
		}
		//////////////////////////////////////////////////////////////////////////////
		//表示可能なデータの時間長を算出する
		if (pMem->nPaused) {	// 2000.2.10 Pause時刻まで
			if ((0 >= wDivision) && (tmNew <= tmOld)) {
				tmNew = tmOld;
				lDispNow = lDispHead;
			}
			/*ﾛｸﾞ時間取得*/
			lLogTime = pMem->tmPaused - tmOld;
			tmNew0 = pMem->tmPaused;
		}
		else {
			/// SPU対応時（OFFSET表示）は、リングしたら時刻を1秒ずらさない
			if( bSPU && pItemR->nRinged ) {
				/* NSV6 表示最新ﾃﾞｰﾀのﾃｨｯｸ値が｢0｣でない場合,表示範囲を1秒ずらす */
				if( wtkNew - wtkOld > 0 ){
					tmNew++;
					tmNew0++;
// 2004-04-20	この場合も範囲を広げる
				}
				else if(wtkOld > 0 && wtkNew > 0) {
					tmNew++;
					tmNew0++;
				}
			}
			else {
			/* NSV6 表示最新ﾃﾞｰﾀのﾃｨｯｸ値が｢0｣でない場合,表示範囲を1秒ずらす */
				if( wtkNew - wtkOld > 0 ){
					tmNew++;
					tmNew0++;
// 2004-04-20	この場合も範囲を広げる
				}
				else if(wtkOld > 0 && wtkNew > 0) {
					tmNew++;
					tmNew0++;
				}
			}
			/*ﾛｸﾞ時間取得*/
			lLogTime =  tmNew0-tmOld;
		}
		//////////////////////////////////////////////////////////////////////////////
		// 表示最古と表示最新の位置を求める
		// 最古位置＋最新位置が分割数を超えた場合、最古位置をずらしてあげる
		if (
			(lDispNow > lDispHead) ||
			((lDispNow <= lDispHead) && (pItemR->nRinged))
		) {
			lDispOld = -1;
			if (0 < wDivision) {
				/*表示最新位置から逆算して取得する*/
				if (!GetEffectiveLogDataPos((lDispNow - 1), wDivision, pItem, pItemR, &lDispOld)) {	/*指定位置有効ﾃﾞｰﾀﾁｪｯｸ*/
					/*最古ﾛｸﾞ位置に設定*/
					lDispOld = lDispHead;
					/*有効点数分見つからなかった場合、最後の有効ﾃﾞｰﾀ位置を表示最古ﾃﾞｰﾀとし、*/
					/*そこから表示点数分求めて、表示最新とする								*/
					if (pMem->nPaused) {	/*一時停止中は、一時停止位置まで*/
						GetEffectiveLogDataPosUpper((lDispOld + 1), wDivision, pMem->lPausePos, pItem, pItemR, &lDispNow);
					}
					else {					/*ﾛｷﾞﾝｸﾞ中は、最終ﾛｸﾞ位置まで*/
						GetEffectiveLogDataPosUpper((lDispOld + 1), wDivision, pItemR->lHead, pItem, pItemR, &lDispNow);
					}
					if (0 > lDispNow) {
						/*さらに見つからなければ、最終ﾛｸﾞ位置を同じにする*/
						lDispNow = lDispOld;
					}
				}
			}
			else {
				/*時間ｽｹｰﾙよりｻﾝﾌﾟﾘﾝｸﾞ周期が長い場合*/
				lDispOld = lDispNow;
			}
			//=================================================================================
			//  [NSV3 Porting] : address fetching from datalog shared memory
			//=================================================================================
			tmRange[0]=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispOld];		/*最古時刻更新*/				//[NSV3 Porting]
			tmNew = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispNow];		/*表示最新*/					//[NSV3 Porting]
			lDispHead = lDispOld;
		}
		else {
			tmRange[0] = tmOld;
			if (pMem->nPaused) {
				if (tmOld + lDispTime < tmNew0) {
					tmNew = tmOld+lDispTime;
				}
				else {
					tmNew = tmNew0;
				}
			}
		}
		pMem->lDispNow	= lDispNow;
		pMem->lDispHead	= lDispHead;
		tmRange[1]=tmNew;
		//////////////////////////////////////////////////////////////////////////////
		if (0 < wDivision) {
			// ﾛｸﾞ点数でﾛｸﾞ範囲を再設定
			/*最新ﾛｸﾞから(分割数+1)の有効ﾃﾞｰﾀがあるかﾁｪｯｸ*/
			if (!GetEffectiveLogDataPos((pItemR->lHead - 1), (wDivision + 1), pItem, pItemR, NULL)) {
				/*1画面分のﾃﾞｰﾀがないので、表示可能時間長を時間軸ｽｹｰﾙにする*/
				lLogTime = lDispTime;
			}
		}
	}
	else {
		/* NSV6:重ね表示用CSVデータのみの場合は表示時刻をセットする */
// 2004-04-06	Ver6　読み出したCSVのみ表示対応
		if( (pMem->DlogCsv.nDataRead==CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead==CSV_MODE_TIME) &&
			 pMem->DlogCsv.pSaveTime && (pMem->DlogCsv.lLogCnt>0) ){
			tmOld      = pMem->DlogCsv.pSaveTime[0];
			tmNew      = pMem->tmDispNew;
			tmNew0     = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
			if( bSPU ) {
				wtkOld=wtkNew=0;
			} else {
				wtkOld     = ( pMem->DlogCsv.pSaveTick ) ? pMem->DlogCsv.pSaveTick[0] : 0;
				wtkNew     = ( pMem->DlogCsv.pSaveTick ) ? pMem->DlogCsv.pSaveTick[pMem->DlogCsv.lLogCnt-1] : 0;
			}
			/* NSV6 表示最新ﾃﾞｰﾀのﾃｨｯｸ値が｢0｣でない場合,表示範囲を1秒ずらす */
			if( !pMem->nPaused && wtkNew - wtkOld > 0 ){
				tmNew0++;
//				tmNew++;
				tmNew = tmNew0;		// 2004-04-20	こっちが正解
			}
			/*表示最新日時のﾛｸﾞ位置取得*/
			if (!GetLogDataPosByDateTimeFromCsv(pMem->DlogCsv.lLogCnt - 1, tmNew, &pMem->DlogCsv, &lDispNow)) {
				/*見つからなければﾛｸﾞ最新位置*/
				lDispNow = pMem->DlogCsv.lLogCnt - 1;
				tmNew = tmNew0;
			}
			/*表示最古日時のﾛｸﾞ位置取得*/
			if (!GetEffectiveLogDataPosFromCsv(lDispNow - 1, (long)wDivision, &pMem->DlogCsv, &lDispHead)) {
				if (lDispHead < 0) {
					/*見つからなければﾛｸﾞ最新位置*/
					lDispHead = 0;
				}
			}
			/*表示最古日時取得*/
			if (pMem->DlogCsv.pSaveTime[lDispHead] > tmOld) {
				tmRange[0] = pMem->DlogCsv.pSaveTime[lDispHead];
			}
		 	else {
				tmRange[0] = tmOld;
		 		/*最古ﾃﾞｰﾀ位置から点数分の表示最新位置取得*/
		 		if (!GetEffectiveLogDataPosUpperFromCsv(1, (long)wDivision, (pMem->DlogCsv.lLogCnt - 1), &pMem->DlogCsv, &lDispNow)) {
		 			/*見つからなければ最終ﾛｸﾞ位置*/
		 			if (0 > lDispNow) {
		 				lDispNow = (pMem->DlogCsv.lLogCnt - 1);
		 			}
		 		}
				if (pMem->DlogCsv.pSaveTime[lDispNow] < tmNew0) {
					tmNew = pMem->DlogCsv.pSaveTime[lDispNow];
				}
		 		else {
	 				lDispNow = (pMem->DlogCsv.lLogCnt - 1);
					tmNew = tmNew0;
				}
		 	}
			tmRange[1] = tmNew;
			/*ﾛｸﾞ時間取得*/
			lLogTime = tmNew0 - tmOld;

			pMem->lDispNow	= lDispNow;
			pMem->lDispHead	= lDispHead;

			lDispHead = -1;
		}
		else {
			lLogTime = lDispTime;
			time(&tmNew);
			tmOld = tmNew;
			tmNew0 = tmNew;
			tmRange[0]=tmRange[1]=tmNew;
			lDispHead = -1;
			pMem->lDispNow	= lDispHead;
			pMem->lDispHead	= lDispHead;
			if( bSPU ) {
				wtkNew=wtkOld=0;
			} else {
				/* NSV6 msec対応 ﾃｨｯｸ値を設定 */
				GetSystemTime( &stNow );
				if( stNow.wMilliseconds < 500 || ((pItemR->offsetwTick)) == NULL ){				//[NSV3 Porting] porting related to DataLog
					wtkOld = 0;
					wtkNew = 0;
				}else{
					wtkOld = 500;
					wtkNew = 500;
				}			
			}
		}
	}
	pMem->tmDispNew = tmRange[1];
	pMem->tmDispOld = tmRange[0];
	pMem->tmDataNew = tmNew0;
	pMem->tmDataOld = tmOld;
	pMem->tmNew     = tmNew;
	pMem->wtkOld	= wtkOld;	/* NSV6 最古ﾃﾞｰﾀのﾃｨｯｸ値 */
	pMem->wtkNew	= wtkNew;	/* NSV6 表示最新のﾃｨｯｸ値 */
	*plDispTime = lDispTime;
	*plLogTime  = lLogTime;

	///APT04-068 2004.08.27 start
	///現時点での表示先頭位置の時間を保持
	//=================================================================================
	//  [NSV3 Porting] : address fetching from datalog shared memory
	//=================================================================================
	pMem->tmHeadTime = ( lDispHead == -1 ) ? tmOld : ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead];				//[NSV3 Porting]

	/// todo 1. NSV6:表示中更新ﾋﾞｯﾄがONのとき時間軸ｶｰｿﾙ用情報更新
	if( bDispFlag ){
		SetTrendCursorDispPos( pHandle, pMem, nDispPos );
	}
#ifdef TRENDDRAW_DEBUG_PRINT
IPSSTimeToSystemTime(&tmRange[0], &stTM0);
IPSSTimeToSystemTime(&tmRange[1], &stTM1);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: lDispHead[%3d] tmRange[0][%04d/%02d/%02d %02d:%02d:%02d]\n", lDispHead, stTM0.wYear, stTM0.wMonth, stTM0.wDay, stTM0.wHour, stTM0.wMinute, stTM0.wSecond);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: lDispNow [%3d] tmRange[1][%04d/%02d/%02d %02d:%02d:%02d]\n", lDispNow, stTM1.wYear, stTM1.wMonth, stTM1.wDay, stTM1.wHour, stTM1.wMinute, stTM1.wSecond);
if (pMem->nPaused) {
	IPSSTimeToSystemTime(&pMem->tmPaused, &stTM0);
	TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: PausePos [%3d] tmPaused[%04d/%02d/%02d %02d:%02d:%02d]\n", pMem->lPausePos, stTM0.wYear, stTM0.wMonth, stTM0.wDay, stTM0.wHour, stTM0.wMinute, stTM0.wSecond);
}
IPSSTimeToSystemTime(&pMem->tmDataNew, &stTM0);
IPSSTimeToSystemTime(&pMem->tmDataOld, &stTM1);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt:           pMem->tmDataNew[%04d/%02d/%02d %02d:%02d:%02d]\n", stTM0.wYear, stTM0.wMonth, stTM0.wDay, stTM0.wHour, stTM0.wMinute, stTM0.wSecond);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt:           pMem->tmDataOld[%04d/%02d/%02d %02d:%02d:%02d]\n", stTM1.wYear, stTM1.wMonth, stTM1.wDay, stTM1.wHour, stTM1.wMinute, stTM1.wSecond);
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: lDispTime[%d] lLogTime[%d]\n", lDispTime, lLogTime);
TRENDDRAW_DEBUG_TRACE("GetTrendDrawTime4StopLogOpt: *** END ***\n");

	return lDispHead;
}
