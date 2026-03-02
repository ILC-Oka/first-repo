// @(h) TrendDraw.cpp
//		データログ部品の描画処理

/*
	データログ（トレンドグラフ）部品表示関数群
*/

#include "partscommoninclude.h"
#include "nsconst.h"
#undef	STOP
#include "pnltrend.h"
#include "StructDataLog.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

///#define	TRENDDRAW_DEBUG_PRINT			1		///< デバッグ用出力用
///#define	TRENDDRAW_DEBUG_PRINT_1			1		///< デバッグ用出力用

inline void noFunc_TrendDraw(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_TrendDraw
#endif
#if TRENDDRAW_DEBUG_PRINT_1
#define	TRENDDRAW_DEBUG_TRACE_1	printf
#else
#define	TRENDDRAW_DEBUG_TRACE_1	noFunc_TrendDraw
#endif
/*
static void DBGLocalTime(__TIMESTMP__ * ts)
{
	return ;
	struct tm *	gmt;
	SYSTEMTIME SystemTime;
	// ﾛｰｶﾙﾀｲﾑに変換
	gmt = localtime( &ts->time );
	SystemTime.wYear         = gmt->tm_year+1900;
	SystemTime.wMonth        = gmt->tm_mon+1;
	SystemTime.wDayOfWeek    = gmt->tm_wday;
	SystemTime.wDay          = gmt->tm_mday;
	SystemTime.wHour         = gmt->tm_hour;
	SystemTime.wMinute       = gmt->tm_min;
	SystemTime.wSecond       = gmt->tm_sec;
	SystemTime.wMilliseconds = ts->tick;
	printf("localtime %02d:%02d:%02d.%02d \n",
		SystemTime.wHour,SystemTime.wMinute,SystemTime.wSecond,SystemTime.wMilliseconds);
}
*/
#define MAKE_ICON_PATH        "/fr0/run"	/* 2001.06.22 正式 */

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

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
* @param	void				*pHandle	I:部品ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	long				*plDispTime	O:時間軸スケール
* @param	long				*plLogTime	O:ログ時間
* @param	BOOL			*bMustCheckRing	O:ﾘﾝｸﾞ有無
* @param	PPANEL_DLOG_ITEM	pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	BOOL			bSPU	I:SPUﾌﾗｸﾞ
*
* @return	long :	表示先頭データ位置\n
*
* @see	TrendDraw
* @note		2004-04-07	Ver6 最新中央表示対応
*			2004-04-06	Ver6 読み出したCSVのみ表示対応
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
* @todo 1	2004-07-01	Ver6 表示更新制御時時間軸ｶｰｿﾙ表示情報更新
*/
long GetTrendDrawTime(
					  void				*pHandle,
					  PARTS_STRUCT_RUN	*pMem,
					  long				*plDispTime,
					  long				*plLogTime,
					  BOOL				*bMustCheckRing,
					  PPANEL_DLOG_ITEM	pItem,
					  PPANEL_DLOG_ITEM_RUN	pItemR, BOOL bSPU )
{
	long		lDispTime;		/* 表示時間長 */
	long		lLogTime;		/* 表示可能時間長 */
	long		lDispHead;		/* 表示先頭データのテーブルインデックス位置 */
	time_t		tmOld;			/* 最古データ日時         */
	time_t		tmNew;			/* 表示最新日時           */
	time_t		tmNew0;			/* 表示可能最新データ日時 */
	time_t		tmRange[2];		/* 表示最古[0]と表示最新[1] */
	int			i;				/* カウンタ */
	PDLOG_OPTION	pOption;		/* オプション情報 */
	WORD			wtkOld;			/* 最古データのティック値 */
	WORD			wtkNew;			/* 表示最新のティック値 */
#ifdef _LINUX
	short nDispTime;
	SYSTEMTIME	stNow;
#endif
//====================================================================================
//NSV3: porting for tmOld time error in when line with ring buffer is paused
//=====================================================================================
#ifdef _LINUX
		static bool flag = true;
		static time_t tmOld_prev;  
#endif
	short nDispPos = 0;
	BOOL	bDispFlag=FALSE;

//========================================================================================
//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
//========================================================================================
	
	/* パラメータチェック */
	if( (pHandle==NULL) || (pMem==NULL) || (plDispTime==NULL) || (plLogTime==NULL) ||
		(bMustCheckRing==NULL) || (pItem==NULL) || (pItemR==NULL) ){
		return( 0 );
	}
	
	/* NSV6 オプション情報のポインタをセット */
	pOption = ( pMem->nOption && pMem->pOption ) ? pMem->pOption : NULL;
	
	/* グラフの時間軸スケールを描画単位で求める */
	if(pMem->addressDispTime.nType < TYPE_LOCAL){		/* 定数 */
#ifdef _LINUX /* 以前のデータ互換用 (nType=TYPE_SHORTの場合あり) */
		if ( pMem->addressDispTime.nType == TYPE_SHORT ){
			WORD wwk;
			wwk = pMem->addressDispTime.data.wData;
			pMem->addressDispTime.data.ulData = (ULONG)wwk;
		}
#endif /*_LINUX*/
		switch(pMem->nTimeUnit){
		case 0:
			lDispTime=pMem->addressDispTime.data.ulData;
			break;
		case 1:
			lDispTime=pMem->addressDispTime.data.ulData*60;
			break;
		case 2:
			lDispTime=pMem->addressDispTime.data.ulData*3600;
			break;
		}
	}else{											/* 間接指定 */
		lDispTime=0;
		if (IPSSIsNumrSet(&pMem->numrDispTime)){
#ifdef _LINUX		// 00.10.14 K.Konomi L/H逆なのでshort変数を渡す必要がある
			IPSSIsNumrData( &pMem->numrDispTime, (void*)&nDispTime );
			lDispTime = (long)nDispTime;
#else
			IPSSIsNumrData( &pMem->numrDispTime, (void*)&lDispTime );
#endif
			switch(pMem->nTimeUnit){
			case 0:				// sec
				break;
			case 1:				// min
				lDispTime *= 60;
				break;
			case 2:				// hour
				lDispTime *= 3600;
				break;
			}	
		}
	}
	
	/* 表示更新ﾋﾞｯﾄがONの場合は表示最新時刻を更新する */
	if (pMem->nRefresh && IPSSIsNumrDisp(&pMem->numrRefresh) == 1 ){
		/* 表示更新ﾋﾞｯﾄ == ON */
		if (IPSSIsNumrSet(&pMem->numrDispPos)){
			IPSSIsNumrData( &pMem->numrDispPos, (void*)&nDispPos );
			// todo 1. 時間軸ｶｰｿﾙ情報ｾｯﾄ
			if( pMem->nCursorSearch==0 ) {		// 表示中更新で移動
				/* 表示更新ﾋﾞｯﾄ -> OFF */
				IPSSDeviceWriteAddress( pHandle, &pMem->addressRefresh, 0,pMem->numrRefresh.wLocalNum );
				// 2000.2.10 Pause 開始時間はON時に更新される
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
				time_t tmTemp;
				time(&tmTemp);
				memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
				/* NSV6 ﾎﾟｰｽﾞ時刻設定 */
				set_pause_time( pHandle, pMem );
#endif
				if(!pMem->nPaused){		// 00.10.6 K.Konomi Pauseボタンの表示が切り替わらない
					pMem->nDrawAll = 1;
					pMem->nChanged = 1;
				}
				pMem->nPaused = 1;
				/* NSV6 ｽｸﾛｰﾙ移動の秒・分・時対応 */
				if( pOption && pOption->nTimeUnit == 1 ){		// min
					nDispPos *= 60;
				}else if( pOption && pOption->nTimeUnit == 2 ){	// hour
					nDispPos *= 3600;
				}else{											// sec
					nDispPos *= 1;
				}
				if(pMem->tmDispNew + nDispPos > pMem->tmDataNew){
					pMem->tmDispNew = pMem->tmDataNew;
				}else if(pMem->tmDispNew + nDispPos < pMem->tmDataOld+pMem->lDispTime){
					pMem->tmDispNew = pMem->tmDataOld+pMem->lDispTime;
				}else{
					pMem->tmDispNew += nDispPos;
				}
				bDispFlag=TRUE;
			}
		}
	}
	
	/* 表示時間長設定 */
	pMem->lDispTime = lDispTime;
	if(lDispTime <= 0){
		lDispTime = 0;			// 00.10.23 K.Konomi 0以下でも強制表示
	}
	
	/* ログデータがある場合は表示する範囲を求める */
	// 2004-04-06	Ver6　読み出したCSVのみ表示対応
	// ログデータがあってもpMem->DlogCsv.nDataReadがCSV_MODE_TIMEの場合はログデータを表示しないので、計算処理に入らない
	//=================================================================================
	//  [NSV3 Porting] : address fetching from datalog shared memory
	//=================================================================================
	if(pItemR->lHead >= 0 && pMem->DlogCsv.nDataRead != CSV_MODE_TIME){		/* Log data 有り */
		
		/* NSV6:ログデータ有り、CSVデータ有りで時間表示が無ければCSV時間を補正する */
		// 2004-04-19	条件変更
		if(((pMem->DlogCsv.nDataRead == CSV_MODE_SYNC) &&
			(pMem->DlogCsv.pSaveTime[0] != ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0] ))){ //[NSV3 Porting]
			time_t tmOrg = pMem->DlogCsv.pSaveTime[0];
			for( i=0 ; i<pMem->DlogCsv.lLogCnt ; i++ ){
				pMem->DlogCsv.pSaveTime[i] = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0] + (pMem->DlogCsv.pSaveTime[i] - tmOrg);		//[NSV3 Porting]
			}
			pMem->DlogCsv.nDataRead = CSV_MODE_SYNC;
		}
		
		if(pMem->nPaused){		/* ポーズ中は表示最新位置、ポーズ以外は最新ログ位置 */
			tmNew = pMem->tmDispNew;
			if( bSPU ) {
				wtkNew=0;
			} else {
				wtkNew = pMem->wtkNew;		/* NSV6 表示最新のﾃｨｯｸ値 */
			}
		}else{
			tmNew =	((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead]; //[NSV3 Porting]
			if( bSPU ) {
				wtkNew=0;
			} else {
				wtkNew = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[pItemR->lHead] : 0;	/* NSV6 最新のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
			}
		}
		
		tmNew0 = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead]; //[NSV3 Porting]
		/* 最古データ位置と日時を取得する */
		lDispHead = 0;
		if(pItemR->nRinged){
			if(pItemR->lHead+1 < pItem->lDispCnt){
				tmOld =	((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead+1];//[NSV3 Porting]
				if( bSPU ) {
					wtkOld=0;
				} else {
					wtkOld = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[pItemR->lHead+1] : 0;	/* NSV6 最古のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
				}
				lDispHead = pItemR->lHead+1;
				*bMustCheckRing = TRUE;
			} else {
				//tmOld = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];
				tmOld = (time_t *)GETPTR_ADDR(pItemR,offsetfTime)[0]; //[NSV3 Porting]
				if( bSPU ) {
					wtkOld=0;
				} else {
					wtkOld = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0] : 0;	/* NSV6 最古のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
				}
			}
			/* V40DB_5304 Pause中にﾛｸﾞﾃﾞｰﾀがﾘﾝｸﾞして無くなった場合の対策 2003.03.13 */
			if((pMem->nPaused) && (tmOld>pMem->tmPaused)){
				tmOld = pMem->tmPaused;
				if( bSPU ) {
					wtkOld=0;
				} else {
					wtkOld = pMem->wtkPaused ;	/* NSV6 ﾎﾟｰｽﾞ時のﾃｨｯｸ値  */
				}
			}
		} else {
			//tmOld = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];
			tmOld =	((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0]; //[NSV3 Porting]
			if( bSPU ) {
				wtkOld=0;
			} else {
				wtkOld = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0] : 0;	/* 最古のﾛｸﾞﾃﾞｰﾀのﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
			}
		}
//====================================================================================
//NSV3: porting for tmOld time error in when line with ring buffer is paused
//=====================================================================================
#ifdef _LINUX
					if(tmNew0-tmOld>10000 &&tmOld_prev != 0){  
											tmOld=tmOld_prev;
						if(flag){
							tmOld++;
							flag = false;
						}
					}
					else{
						flag = true;
					}
					tmOld_prev=tmOld;
#endif		
		
		
		
		/* 表示可能なデータの時間長を算出する */
		if(pMem->nPaused){	// 2000.2.10 Pause時刻まで
			lLogTime = pMem->tmPaused-tmOld;
			tmNew0 = pMem->tmPaused;
			
			// 2004-04-07	Ver6 最新中央表示対応
			if(pMem->pOption){	// 2004-05-13
				if(pMem->pOption->nEndScroll == 1){
					tmNew0 += ((lDispTime + 1) / 2);		// データ最新時刻を進ませる
				}
			}
			
		}else{
			/// SPU対応時（OFFSET表示）は、リングしたら時刻を1秒ずらさない
			if( bSPU && pItemR->nRinged ) {
				/* NSV6 表示最新ﾃﾞｰﾀのﾃｨｯｸ値が｢0｣でない場合,表示範囲を1秒ずらす */
				if( wtkNew - wtkOld > 0 ){
					tmNew++;
					tmNew0++;
					
					// 2004-04-20	この場合も範囲を広げる
				}else if(wtkOld > 0 && wtkNew > 0){
					tmNew++;
					tmNew0++;
					
				}
			} else {
				/* NSV6 表示最新ﾃﾞｰﾀのﾃｨｯｸ値が｢0｣でない場合,表示範囲を1秒ずらす */
				if( wtkNew - wtkOld > 0 ){
					tmNew++;
					tmNew0++;
					
					// 2004-04-20	この場合も範囲を広げる
				}else if(wtkOld > 0 && wtkNew > 0){
					tmNew++;
					tmNew0++;
					
				}
			}
			lLogTime = tmNew0-tmOld;
		}
		
		// 2004-04-07	Ver6 最新中央表示対応
		if(pMem->pOption){	// 2004-05-13
			if(pMem->pOption->nEndScroll == 1){
				lLogTime += ((lDispTime + 1) / 2);		// ロギング時間を増やす
			}
		}
		
		/* 表示最古と表示最新の位置を求める */
		if(tmNew-lDispTime > tmOld){
			tmRange[0]=tmNew-lDispTime;
			lDispHead = -1;
			
			if(pMem->pOption){	// 2004-05-13
				// 2004-04-07	Ver6 最新中央表示対応
				if(pMem->pOption->nEndScroll == 1){
					if(!pMem->nPaused){
						tmRange[0] += ((lDispTime + 1) / 2);		// 表示最古時刻を進ませる
					}
				}
			}
			
			if(pItemR->nRinged){
				for(i=pItemR->lHead+1;i<pItem->lDispCnt;i++){
					if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] >= tmRange[0]){ //[NSV3 Porting]
						lDispHead = i;
						break;
					}
				}
			}
			if(lDispHead == -1){
				for(i=0;i<=pItemR->lHead;i++){
					if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] >= tmRange[0]){//[NSV3 Porting]
						lDispHead = i;
						*bMustCheckRing = FALSE;
						break;
					}
				}
			}
		} else {
			tmRange[0]=tmOld;
			if(pMem->nPaused){
				if(tmOld+lDispTime < tmNew0){
					tmNew = tmOld+lDispTime;
				}else{
					tmNew = tmNew0;
				}
			}
			if(pMem->pOption){	// 2004-05-13
				if(pMem->pOption->nEndScroll == 1){
					if(!pMem->nPaused){
						if(tmNew - (lDispTime / 2) > tmOld){	// 半分は越えてる？
							tmRange[0] += (tmNew - tmOld - (lDispTime / 2));	// 表示最古時刻を補正
							// 2004-05-18	5979対応
							// 先頭位置補正処理変更
							lDispHead = -1;
							if(pItemR->nRinged){
								for(i=pItemR->lHead+1;i<pItem->lDispCnt;i++){
									if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] >= tmRange[0]){//[NSV3 Porting]
										lDispHead = i;
										break;
									}
								}
							}
							if(lDispHead == -1){
								for(i=0;i<=pItemR->lHead;i++){
									if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] >= tmRange[0]){//[NSV3 Porting]
										lDispHead = i;
										*bMustCheckRing = FALSE;
										break;
									}
								}
							}
						}
					}
				}
			}
			
		}
		tmRange[1]=tmNew;
		
		// 2004-04-07	Ver6 最新中央表示対応
		if(pMem->pOption){	// 2004-05-13
			if(pMem->pOption->nEndScroll == 1){
				if(!pMem->nPaused){
					tmRange[1] += ((lDispTime + 1) / 2);	// 表示最新時刻を増やす
				}
			}
		}
		
	} else {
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
				tmNew = tmNew0;		// 2004-04-20	こっちが正解
			}
			if(tmNew-lDispTime > tmOld){
				tmRange[0]=tmNew-lDispTime;
				lLogTime = lDispTime;
			}else{
				tmRange[0]=tmOld;
				if(tmOld+lDispTime < tmNew0){
					tmNew = tmOld+lDispTime;
				}else{
					tmNew = tmNew0;
				}
			}
			tmRange[1]=tmNew;
			lLogTime = tmNew0-tmOld;
			lDispHead = -1;
		}else{
			lLogTime = lDispTime;
			time(&tmNew);
			tmOld = tmNew;
			tmNew0 = tmNew;
			tmRange[0]=tmRange[1]=tmNew;
			lDispHead = -1;
			if( bSPU ) {
				wtkNew=wtkOld=0;
			} else {
				/* NSV6 msec対応 ﾃｨｯｸ値を設定 */
				GetSystemTime( &stNow );
				if( stNow.wMilliseconds < 500 || /*((WORD *)GETPTR_ADDR(pItemR,offsetwTick))*/((pItemR->offsetwTick)) == NULL ){ //[NSV3 Porting] porting related to DataLog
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
	pMem->tmHeadTime = ( lDispHead == -1 ) ? tmOld : ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead];//[NSV3 Porting]
	
	/// todo 1. NSV6:表示中更新ﾋﾞｯﾄがONのとき時間軸ｶｰｿﾙ用情報更新
	if( bDispFlag ){
		SetTrendCursorDispPos( pHandle, pMem, nDispPos );
	}
	
	return lDispHead;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログのアイコンでVECファイルを使用する場合のパス作成
*  (NSV6で新規作成)\n
*
* @param	void*		pHandle			I:Handle
* @param	TCHAR		*pszIconFile	I/O:VECファイル名
* @param	BOOL		bCurProject		I:プロジェクトパスフラグ
* @return	なし\n
*
* @see	DrawTrendIcon
*/
void MakeIconPath( void* pHandle, TCHAR *pszIconFile, BOOL bCurProject )
{
	char cFileName[MAX_PATH] = {0};
	
	if( bCurProject ){	/* bCurProjectがONの時はユーザ指定のアイコンを表示する */
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszIconFile, -1,
			cFileName, sizeof(cFileName), NULL, NULL);
		_stprintf(pszIconFile,"%s", FromPathCheck( cFileName, -1 ) );
		
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログのアイコン描画処理  (NSV6でDrawTrendから分割)\n
* アイコンの設定に従いアイコンを描画する\n
* NSV6以降はアイコンファイル指定可能となる\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	void				*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param	AGSWINDOW_SYS		agsGS		I:IPPIメッセージ番号
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	RECT				*prInside	I/O:グラフ描画領域
* @param	PPANEL_DLOG_ITEM_RUN pItemR		I:データログ設定情報(RUN専用設定) \n
*
* @return	long :	アイコン数\n
*
* @see	TrendDraw
* @note		2004-04-07	Ver6 ステータスアイコン対応
*/
long DrawTrendIcon(
				   void				*pHandle,
				   void				*lParam,
				   AGSWINDOW_SYS		*agsGS,
				   PARTS_STRUCT_RUN	*pMem,
				   RECT				*prInside,
				   PPANEL_DLOG_ITEM_RUN	pItemR,
				   short				nIconCleared )
{
	RECT	rInside;			/* 部品の立体枠の内側 */
	int		IconWidth;			/* アイコンの幅 */
	int		IconHeight;			/* アイコンの高さ */
	int		IconNum;			/* アイコン数 */
	RECT	rDraw;				/* アイコン描画領域 */
	RECT	rDummy;				/* アイコン枠の内側 */
	short	nEdgeCol;			/* アイコン枠の縁色 */
	TCHAR	szIconFile[MAX_PATH];	/* アイコンファイル名 */
	/* 2004/5/7アイコンのユーザ編集*/
	BOOL bCurProject = FALSE;
	/* 2004/5/7アイコンのユーザ編集*/
	
	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) || (pMem==NULL) ||
		(prInside==NULL) || (pItemR==NULL) ){
		return( 0 );
	}
	
	/* 初期設定 */
	rInside   = *prInside;
	IconNum   = 0;
	nEdgeCol  = BackCol2;
	IconWidth = pMem->nIconSizeW;
	
	//	2004-04-16	タイミング入力の時は、違うフラグを見るようにする
	PPANEL_DLOG_RUN			pDlog;		/* データログ情報 */
	PPANEL_DLOG_ITEM pItem;
	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	//pItem = &pDlog->pItem[pMem->bGroupNo];
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
	
	/* 部品内側の矩形とアイコンサイズからアイコン描画位置を算出 */
	if( (rInside.bottom-rInside.top)<pMem->nIconSizeH+2 ){
		IconHeight=rInside.bottom-rInside.top-2;
	}else{
		IconHeight=pMem->nIconSizeH;
	}
	rDraw.top    = rInside.bottom - IconHeight;
	rDraw.bottom = rInside.bottom;
	
	if( nIconCleared == 0 ){	/* アイコン描画不要の場合は描画範囲の算出のみ */
		IconNum= pMem->nRestartIcon + pMem->nStopIcon + pMem->nPauseIcon + pMem->nClearIcon + pMem->nLogClearIcon + pMem->nFileIcon ;
		if(IconNum>0){ rInside.bottom -= (IconHeight+2); }
		if(rInside.bottom<rInside.top){ rInside.bottom=rInside.top; }
		*prInside = rInside;
		return IconNum;
	}
	
	// 2004-04-07	Ver6 ステータスアイコン対応
	/* ステータスアイコン */
	if(pMem->pOption){	// 2004-05-13
		if(pMem->pOption->nStatusIcon){
			rDraw.left=rInside.left+IconNum*IconWidth+2;
			rDraw.right=rInside.left+(IconNum+1)*IconWidth+2;
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rDraw,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  nEdgeCol);
			short nTiming = 0;
			if (IPSSIsNumrSet(&pItemR->numrTiming)){
				IPSSIsNumrData( &pItemR->numrTiming, (void*)&nTiming );
			}
			/* NSV6:ユーザ指定アイコン対応 */
#ifdef _LINUX
			if(nTiming == 1){
				if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_STON) == NULL){
					_stprintf( szIconFile, ("%s/TimingOn.VEC"), MAKE_ICON_PATH );
					bCurProject = FALSE;
				}else{
					_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_STON));
					bCurProject = TRUE;
				}
			}else{
				if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_STOFF) == NULL){
					_stprintf( szIconFile, ("%s/TimingOff.VEC"), MAKE_ICON_PATH );
					bCurProject = FALSE;
				}else{
					_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_STOFF));
					bCurProject = TRUE;
				}
			}
#else
			if(nTiming == 1){
				if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_STON) == NULL){
					_stprintf( szIconFile, _T("TimingOn.VEC") );
					bCurProject = FALSE;
				}else{
					_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_STON));
					bCurProject = TRUE;
				}
			}else{
				if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_STOFF) == NULL){
					_stprintf( szIconFile, _T("TimingOff.VEC") );
					bCurProject = FALSE;
				}else{
					_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_STOFF));
					bCurProject = TRUE;
				}
			}
#endif
			MakeIconPath( pHandle,szIconFile,bCurProject );
			IPSSDispImageFile( pHandle, agsGS, szIconFile, &rDummy, 0, 0, 0 );
			IconNum++;
		}
	}
	
	/* 再開アイコン */
	if( pMem->nRestartIcon){
		rDraw.left=rInside.left+IconNum*IconWidth+2;
		rDraw.right=rInside.left+(IconNum+1)*IconWidth+2;
		
		//	2004-04-16	タイミング入力の時は、違うフラグを見るようにする
		if(pItem->nTimingInput == 1){
			if(!pItemR->nLastTiming){
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol,DownRightCol,  nEdgeCol);
			} else {
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, DownRightCol, UpLeftCol, nEdgeCol);
			}
		}else{
			if(pItemR->nStop){
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol,DownRightCol,  nEdgeCol);
			} else {
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, DownRightCol, UpLeftCol, nEdgeCol);
			}
		}
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_START) == NULL){
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, START ,ARROW_COLOR); 
		}else{
			_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_START));
			MakeIconPath( pHandle,szIconFile,TRUE );
			IPSSDispImageFile( pHandle, agsGS, szIconFile, &rDummy, 0, 0, 0 );
		}
		IconNum++;
	}
	
	/* 停止アイコン */
	if( pMem->nStopIcon){
		rDraw.left=rInside.left+IconNum*IconWidth+2;
		rDraw.right=rInside.left+(IconNum+1)*IconWidth+2;
		
		//	2004-04-16	タイミング入力の時は、違うフラグを見るようにする
		if(pItem->nTimingInput == 1){
			if(pItemR->nLastTiming){
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol,DownRightCol,  nEdgeCol);
			} else {
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, DownRightCol, UpLeftCol ,nEdgeCol);
			}
		}else{
			if(!pItemR->nStop){
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol,DownRightCol,  nEdgeCol);
			} else {
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rDraw,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, DownRightCol, UpLeftCol ,nEdgeCol);
			}
		}
		
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_STOP) == NULL){
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, STOP ,ARROW_COLOR); 
		}else{
			_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_STOP));
			MakeIconPath( pHandle,szIconFile,TRUE );
			IPSSDispImageFile( pHandle, agsGS, szIconFile, &rDummy, 0, 0, 0 );
		}
		IconNum++;
	}
	
	/* クリアアイコン */
	if( pMem->nLogClearIcon){
		rDraw.left=rInside.left+IconNum*IconWidth+2;
		rDraw.right=rInside.left+(IconNum+1)*IconWidth+2;
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
			agsGS, &rDraw,
			&rDummy, IPSS_RECT1, BackCol2,	-1,
			1, UpLeftCol,DownRightCol,  nEdgeCol);
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_DEL) == NULL){
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, LOGCLEAR ,ARROW_COLOR); 
		}else{
			_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_DEL));
			MakeIconPath( pHandle,szIconFile,TRUE );
			IPSSDispImageFile( pHandle, agsGS, szIconFile, &rDummy, 0, 0, 0 );
		}
		IconNum++;
	}
	
	/* ポーズアイコン */
	if( pMem->nPauseIcon){
		rDraw.left=rInside.left+IconNum*IconWidth+2;
		rDraw.right=rInside.left+(IconNum+1)*IconWidth+2;
		
		if(!pMem->nPaused){
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rDraw,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  nEdgeCol);
		} else {
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rDraw,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, DownRightCol, UpLeftCol, nEdgeCol);
		}
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_PAUSE) == NULL){
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, PAUSE ,ARROW_COLOR); 
		}else{
			_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_PAUSE));
			MakeIconPath( pHandle,szIconFile,TRUE );
			IPSSDispImageFile( pHandle, agsGS, szIconFile, &rDummy, 0, 0, 0 );
		}
		IconNum++;
	}
	
	/* ログ保存アイコン */
	if( pMem->nFileIcon){
		rDraw.left=rInside.left+IconNum*IconWidth+2;
		rDraw.right=rInside.left+(IconNum+1)*IconWidth+2;
		
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
			agsGS, &rDraw,
			&rDummy, IPSS_RECT1, BackCol2,	-1,
			1, UpLeftCol,DownRightCol,  nEdgeCol);
		/* NSV6:Ver6から書き込みアイコンを変更する */
		if( pMem->pOption ){
			/* NSV6:ユーザ指定アイコン対応 */
#ifdef _LINUX
			if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_SAVE) == NULL){
				_stprintf( szIconFile, ("%s/dblk02.vec"), MAKE_ICON_PATH );
				bCurProject = FALSE;
			}else{
				_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_SAVE));
				bCurProject = TRUE;
			}
#else
			if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_SAVE) == NULL){
				_stprintf( szIconFile, _T("dblk02.vec") );
				bCurProject = FALSE;
			}else{
				_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_SAVE));
				bCurProject = TRUE;
			}
#endif
			MakeIconPath( pHandle,szIconFile,bCurProject );
			IPSSDispImageFile( pHandle, agsGS, szIconFile, &rDummy, 0, 0, 0 );
		}else{
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, SAVE ,FILEICONCOL); 
		}
		IconNum++;
	}
	
	/* NSV6:ログ読出しアイコン */
	if( pMem->nFileLoadIcon){
		rDraw.left=rInside.left+IconNum*IconWidth+2;
		rDraw.right=rInside.left+(IconNum+1)*IconWidth+2;
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
			agsGS, &rDraw,
			&rDummy, IPSS_RECT1, BackCol2,	-1,
			1, UpLeftCol,DownRightCol,  nEdgeCol);
		/* NSV6:ユーザ指定アイコン対応 */
#ifdef _LINUX
		if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_LOAD) == NULL){
			_stprintf( szIconFile, ("%s/dblk01.vec"), MAKE_ICON_PATH );
			bCurProject = FALSE;
		}else{
			_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_LOAD));
			bCurProject = TRUE;
		}
#else
		if(IPSSGetTrendIconFile(pHandle,ICON_DLOG_LOAD) == NULL){
			_stprintf( szIconFile, _T("dblk01.vec") );
			bCurProject = FALSE;
		}else{
			_tcscpy(szIconFile,IPSSGetTrendIconFile(pHandle,ICON_DLOG_LOAD));
			bCurProject = TRUE;
		}
#endif
		MakeIconPath( pHandle,szIconFile,bCurProject );
		IPSSDispImageFile( pHandle, agsGS, szIconFile, &rDummy, 0, 0, 0 );
		IconNum++;
	}
	
	if(IconNum>0){ rInside.bottom -= (IconHeight+2); }
	if(rInside.bottom<rInside.top){ rInside.bottom=rInside.top; }
	
	*prInside = rInside;
	
	return IconNum;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログのスクロールバー描画処理  (NSV6でDrawTrendから分割)\n
* スクロールボタン、スクロールバー、時間軸カーソル移動ボタンを描画する\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	void				*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param	AGSWINDOW_SYS		*agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	RECT				*prInside	I/O:グラフ描画領域
* @param	RECT				*prBox		I/O:グラフ描画領域(スクロールバー描画後)
* @param	long				plDispTime	I:時間軸スケール
* @param	long				plLogTime	I:ログ時間
*
* @return	BOOL :	TURE  : データロググラフ表示必要
*					FALSE : データロググラフ表示不要
*
* @see	TrendDraw
*/
BOOL DrawTrendScroll(
					 void				*pHandle,
					 void				*lParam,
					 AGSWINDOW_SYS		*agsGS,
					 PARTS_STRUCT_RUN	*pMem,
					 RECT				*prInside,
					 RECT				*prBox,
					 long				lDispTime,
					 long				lLogTime )
{
	RECT		rInside;		/* 部品の立体枠の内側   */
	RECT		rBox;			/* 各領域描画範囲       */
	RECT		rCursor;		/* 各領域描画範囲計算用 */
	RECT		rDummy;			/* ダミー矩形           */
	RECT		rDraw;			/* ボタン描画範囲       */
	double		nWidth;
	double		nHeight;
	int			Width;
	int			Height;
	short		nEdgeCol;		/* 矩形枠の縁色 */
	time_t		tmNew;			/* 表示最新日時           */
	time_t		tmNew0;			/* 表示可能最新データ日時 */
	double		fScale;			/* 表示データ長／ログデータ長・・・ｽﾗｰﾀﾞｰﾊﾞｰの割合 */
	long		lTimeLen;
	
	//==============================================================
	// NSV3 Porting : variable added for timing and scroll glitch
	//==============================================================
#ifdef _LINUX
	static double prev_nHeight;
	static double prev_nHeight_up ;
#endif
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) || (pMem==NULL) ||
		(prInside==NULL) || (prBox==NULL) ){
		return( FALSE );
	}
	
	/* 初期設定 */
	rInside   = *prInside;
	nEdgeCol  = BackCol2;
	tmNew     = pMem->tmNew;
	tmNew0    = pMem->tmDataNew;
	fScale    = pMem->fScale;
	Width=Height=0;
	
	/* スクロールバーのボタン描画 ====================== */
	if( pMem->nUseScroll ){
		/* 下から上(0) or 上から下(1) */
		if( pMem->nDirection == 0 ||  pMem->nDirection == 1 ){
			/* 縦長なので幅を算出する */
			if(pMem->nWidthSize>(rInside.right-rInside.left)){
				Width=rInside.right-rInside.left-1;
			}else{
				Width=pMem->nWidthSize;
			}
			/* ボタン１つ分の高さを算出 */
			if((pMem->nOneLine && !pMem->nMultiLine) || (pMem->nMultiLine && !pMem->nOneLine)){
				if(pMem->nHeightSize*2>(rInside.bottom-rInside.top))
					Height=(rInside.bottom-rInside.top)/2-1;
				else
					Height=pMem->nHeightSize;
			}else if(pMem->nOneLine && pMem->nMultiLine){
				if(pMem->nHeightSize*4>(rInside.bottom-rInside.top))
					Height=(rInside.bottom-rInside.top)/4-1;
				else
					Height=pMem->nHeightSize;
			}
			/* １目盛りスクロールボタン描画 */
			if( pMem->nOneLine ){
				rBox.left = rInside.right - Width;
				rBox.right = rInside.right;
				rBox.top = rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol,DownRightCol,  nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rBox, UPARROW ,ARROW_COLOR); 
				rBox.left = rInside.right -Width;
				rBox.right = rInside.right;
				rBox.top = rInside.bottom - Height;
				rBox.bottom = rInside.bottom ;
				IPSSDrawBox( pHandle,((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol,DownRightCol,  nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rBox, DOWNARROW ,ARROW_COLOR); 
			}
			/* 指定目盛りスクロールボタン描画 */
			if( pMem->nMultiLine ){
				rBox.left = rInside.right - Width;
				rBox.right = rInside.right;
				rBox.top = rInside.top + Height*pMem->nOneLine;
				rBox.bottom = rInside.top + Height*(1+pMem->nOneLine);
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol, DownRightCol, nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rBox, DOUBLEUPARROW ,ARROW_COLOR); 
				rBox.left = rInside.right - Width;
				rBox.right = rInside.right;
				rBox.top = rInside.bottom - Height*(1+pMem->nOneLine);
				rBox.bottom = rInside.bottom - Height*pMem->nOneLine;
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,
					1, UpLeftCol, DownRightCol, nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rBox, DOUBLEDOWNARROW ,ARROW_COLOR); 
			}
		}
		/* 左から右(2) or 右から左(3) */
		else{
			/* 横長なので高さを算出する */
			if(pMem->nHeightSize>(rInside.bottom-rInside.top))
				Height=rInside.bottom-rInside.top-1;
			else
				Height=pMem->nHeightSize;
			/* ボタン１つ分の幅を算出 */
			if((pMem->nOneLine && !pMem->nMultiLine) || (pMem->nMultiLine && !pMem->nOneLine)){
				if(pMem->nWidthSize*2>(rInside.right-rInside.left))
					Width=(rInside.right-rInside.left)/2-1;
				else
					Width=pMem->nWidthSize;
			}else if(pMem->nOneLine && pMem->nMultiLine){
				if(pMem->nWidthSize*4>(rInside.right-rInside.left))
					Width=(rInside.right-rInside.left)/4-1;
				else
					Width=pMem->nWidthSize;
			}
			/* １目盛りスクロールボタン描画 */
			if( pMem->nOneLine ){
				rBox.left = rInside.left;
				rBox.right = rInside.left+Width;
				rBox.top = rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,			// 00.11.13 K.Konomi 背景色をBldと合わせる
					1, UpLeftCol, DownRightCol, nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rBox, LEFTARROW ,ARROW_COLOR); 
				rBox.left = rInside.right - Width;
				rBox.right = rInside.right;
				rBox.top = rInside.top;
				rBox.bottom = rInside.top + Height ;
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,		// 00.11.13 K.Konomi 背景色をBldと合わせる
					1, UpLeftCol, DownRightCol, nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rBox, RIGHTARROW ,ARROW_COLOR); 
			}
			/* 指定目盛りスクロールボタン描画 */
			if( pMem->nMultiLine ){
				rBox.left = rInside.left + Width*pMem->nOneLine;
				rBox.right = rInside.left + Width*(1+pMem->nOneLine);
				rBox.top = rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,		// 00.11.13 K.Konomi 背景色をBldと合わせる
					1, UpLeftCol, DownRightCol, nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rBox, DOUBLELEFTARROW ,ARROW_COLOR); 
				rBox.left = rInside.right - Width*(1+pMem->nOneLine);
				rBox.right = rInside.right - Width*pMem->nOneLine;
				rBox.top = rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &rBox,
					&rDummy, IPSS_RECT1, BackCol2,	-1,		// 00.11.13 K.Konomi 背景色をBldと合わせる
					1, UpLeftCol, DownRightCol, nEdgeCol);
				TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rBox, DOUBLERIGHTARROW ,ARROW_COLOR); 
			}
		}
	}
	
	/* 描画データの有無を確認 ========================== */
	if(lDispTime <= 0){		// 00.10.23 K.Konomi 時間軸が０の時はこれでおしまい
		return FALSE;		/* no data */
	}
	
	/* スライダーバーの描画 ============================ */
	lTimeLen = tmNew0 - tmNew;	///表示最新時間と表示データ最新時間の差
	/* 下から上(0) or 上から下(1) */
	if( pMem->nDirection == 0 ||  pMem->nDirection == 1 ){
		/* 縦長なので幅を算出する */
		if(pMem->nWidthSize>(rInside.right-rInside.left))
			Width=rInside.right-rInside.left-1;
		else
			Width=pMem->nWidthSize;
		
		/* スライダーバー描画 */
		nWidth = (double)Width;
		nHeight = (double)(rInside.bottom-rInside.top-Height*pMem->nOneLine*2-Height*pMem->nMultiLine*2)*fScale;
		rBox.left = rInside.right - (long)nWidth;
		rBox.right = rInside.right;
		rBox.top = rInside.top + Height*pMem->nOneLine+Height*pMem->nMultiLine;
		rBox.bottom = rInside.bottom - Height*pMem->nOneLine-Height*pMem->nMultiLine;

//==============================================================
// NSV3 Porting : changes for timing and scroll glitch
//==============================================================
#ifdef _LINUX
		if(prev_nHeight_up-nHeight > 5 && nHeight < 1.0){ 
					nHeight=prev_nHeight;
					}
				else
	prev_nHeight_up=nHeight;
#endif
		if( pMem->nUseScroll ){		// 2000.2.16
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rBox,
				&rDummy, IPSS_RECT1, BackCol1,	-1,
				1, DownRightCol,UpLeftCol,  -1);
		}
		
		/* スライダーボタン描画 */
		rBox.left = rInside.right - (long)nWidth + 1;
		rBox.right = rInside.right - 1;
		int ylen = rBox.bottom - rBox.top;
		int yw;
		if(fScale < 1.0){
			if( pMem->nDirection == 1 ){		/* 上から下 */
				rBox.bottom = rBox.bottom - lTimeLen*ylen/lLogTime;
				if(rBox.bottom < rBox.top) rBox.bottom = rBox.top;		// 2000.2.10 Bugfix
				yw = rBox.top;
				rBox.top = rBox.bottom -(long)nHeight-1;
				if(rBox.top < yw) rBox.top = yw;
			} else {		/* 下から上 */
				rBox.top = rBox.top + lTimeLen*ylen/lLogTime;
				if(rBox.top > rBox.bottom) rBox.top = rBox.bottom;		// 2000.2.10 Bugfix
				yw = rBox.bottom;
				rBox.bottom = rBox.top +(long)nHeight-1;
				if(rBox.bottom > yw) rBox.bottom = yw;
			}
		}
		if( pMem->nUseScroll ){		// 2000.2.16
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rBox,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  -1);
		} else {
			nWidth = 0;
		}
		rBox.left = rInside.left;
		rBox.right = rInside.right - (long)nWidth;
		rBox.top = rInside.top;
		rBox.bottom = rInside.bottom;
		
	}
	/* 左から右(2) or 右から左(3) */
	else if(  pMem->nDirection == 2 ||  pMem->nDirection == 3 ){
		/* 横長なので高さを算出する */
		if(pMem->nWidthSize>(rInside.bottom-rInside.top))
			Height=rInside.bottom-rInside.top-1;
		else
			Height=pMem->nHeightSize;
		
		/* スライダーバー描画 */
		nWidth = (double)Height-1;
		nHeight = (double)(rInside.right-rInside.left-Width*pMem->nOneLine*2-Width*pMem->nMultiLine*2)*fScale;
		rBox.left = rInside.left + Width*pMem->nOneLine+Width*pMem->nMultiLine;
		rBox.right = rInside.right - Width*pMem->nOneLine-Width*pMem->nMultiLine;
		rBox.top = rInside.top;
		rBox.bottom = rInside.top + (long)nWidth;

//==============================================================
// NSV3 Porting : changes for timing and scroll glitch
//==============================================================
		#ifdef _LINUX
				if(prev_nHeight-nHeight > 5 && nHeight < 1.0){
							nHeight=prev_nHeight;
							}
						else
			prev_nHeight=nHeight;
		#endif
		if( pMem->nUseScroll ){		// 2000.2.16
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rBox,
				&rDummy, IPSS_RECT1, BackCol1,	-1,
				1, DownRightCol,UpLeftCol,  -1);
		}
		
		/* スライダーボタン描画 */
		int xlen = rBox.right - rBox.left;
		int xw;
		if(fScale < 1.0){
			if( pMem->nDirection == 2 ){		/* 左から右 */
				rBox.right = rBox.right - lTimeLen*xlen/lLogTime;
				if(rBox.right < rBox.left) rBox.right = rBox.left;	// 2000.2.10 Bugfix
				xw = rBox.left;
				rBox.left = rBox.right -(long)nHeight-1;
				if(rBox.left < xw) rBox.left = xw;
			}else if( pMem->nDirection == 3 ){	/* 右から左 */
				rBox.left = rBox.left + lTimeLen*xlen/lLogTime;
				if(rBox.left > rBox.right) rBox.left = rBox.right;	// 2000.2.10 Bugfix
				xw = rBox.right;
				rBox.right = rBox.left +(long)nHeight-1;
				if(rBox.right > xw) rBox.right = xw;
			}
		}
		rBox.top = rInside.top+1;
		rBox.bottom = rInside.top + (long)nWidth-1;
		
		if( pMem->nUseScroll ){		// 2000.2.16
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rBox,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  -1);
		} else {
			nWidth = 0;
		}
		rBox.left = rInside.left;
		rBox.right = rInside.right;
		rBox.top = rInside.top + (long)nWidth;
		rBox.bottom = rInside.bottom;
		
	}
	
	/* 時間軸カーソル移動ボタンの描画 ================== */
	/* ボタンサイズ算出 */
	int CurWidth,CurHeight;
	if(pMem->nWidthSize>(rBox.right-rBox.left)/3)
		CurWidth = (rBox.right-rBox.left)/3 -2;
	else
		CurWidth = pMem->nWidthSize;
	if(pMem->nHeightSize>(rBox.bottom-rBox.top)/3)
		CurHeight=(rBox.bottom-rBox.top)/3 -2;
	else
		CurHeight = pMem->nHeightSize;
	
	/* 時間軸カーソル有無チェック */
	if(pMem->nCursor){
		/* 左から右(2) or 右から左(3) */
		if(pMem->nDirection ==2 || pMem->nDirection ==3){
			/* 左側のボタンを描画 */
			rDraw.left=rBox.left;
			rDraw.right=rBox.left+CurWidth;
			if(rDraw.right>rBox.right) rDraw.right =rBox.right;
			rDraw.top =rBox.top;
			rDraw.bottom = rBox.top+pMem->nHeightSize;
			if(rDraw.bottom>rBox.bottom) rDraw.bottom = rBox.bottom;
			IPSSDrawBox( pHandle,((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rDraw,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  nEdgeCol);
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, CURSORLEFT ,ARROW_COLOR); 
			
			/* 右側のボタンを描画 */
			rDraw.right=rBox.right;
			rDraw.left =rDraw.right-CurWidth;
			if(rDraw.left<rBox.left) rDraw.left = rBox.left;
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rDraw,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  nEdgeCol);
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, CURSORRIGHT ,ARROW_COLOR); 
			
			/* グラフ描画範囲を更新 */
			rCursor = rDraw;
			rCursor.bottom += 8;
			rBox.top=rCursor.bottom;
		}
		/* 下から上(0) or 上から下(1) */
		else if(pMem->nDirection ==0 || pMem->nDirection ==1){
			/* 上側のボタンを描画 */
			rDraw.left=rBox.right-pMem->nWidthSize;
			if(rDraw.left<rBox.left) rDraw.left = rBox.left;
			rDraw.right=rBox.right;
			rDraw.top =rBox.top;
			rDraw.bottom = rBox.top+CurHeight;
			if(rDraw.bottom>rBox.bottom) rDraw.bottom = rBox.bottom;
			IPSSDrawBox( pHandle,((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rDraw,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  nEdgeCol);
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, CURSORUP ,ARROW_COLOR); 
			
			/* 下側のボタンを描画 */
			rDraw.bottom=rBox.bottom;
			rDraw.top =rDraw.bottom-CurHeight;
			if(rDraw.top<rBox.top) rDraw.top = rBox.top;
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rDraw,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  nEdgeCol);
			TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rDraw, CURSORDOWN ,ARROW_COLOR); 
			
			/* グラフ描画範囲を更新 */
			rCursor = rDraw;
			rCursor.left -= 8;
			rBox.right=rCursor.left;
		}
	}
	
	pMem->nWidth  = nWidth;
	pMem->nHeight = nHeight;
	pMem->rCursor = rCursor;
	*prInside     = rInside;
	*prBox        = rBox;
	
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログの目盛り線描画処理  (NSV6でDrawTrendから分割)\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	AGSWINDOW_SYS		agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	RECT				*prBox		I/O:グラフ表示領域
*
* @return	なし
*
* @see	TrendDraw
*/
void DrawTrendLine(
				   void				*pHandle,
				   AGSWINDOW_SYS		*agsGS,
				   PARTS_STRUCT_RUN	*pMem,
				   RECT				*prBox )
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	RECT			rBox;			/* 描画範囲 */
	double			nWidth;			/* 線の幅 */
	double			nHeight;		/* 線の高さ */
	double			nAuxWidth;		/* 補助線の幅 */
	double			nAuxHeight;		/* 補助線の高さ */
	int				DivLineSize0;	/* 時間軸目盛り線の長さ */
	int				DivLineSize1;	/* 数値軸目盛り線の長さ */
	short			x;				/* 線描画時のＸ座標 */
	short			y;				/* 線描画時のＹ座標 */
	int				i;				/* カウンタ */
	int				j;				/* カウンタ */
	
	/* パラメータチェック */
	if( (pHandle==NULL) || (agsGS==NULL) || (pMem==NULL) || (prBox==NULL) ){
		return;
	}
	
	/* 初期設定 */
	rBox         = *prBox;
	nWidth       = pMem->nWidth;
	nHeight      = pMem->nHeight;
	nAuxWidth    = pMem->nAuxWidth;
	nAuxHeight   = pMem->nAuxHeight;
	DivLineSize0 = pMem->DivLineSize0;
	DivLineSize1 = pMem->DivLineSize1;
	
	/* グラフエリア補正 */
	if(pMem->nDirection < 2)
		rBox.right = rBox.left +(long)(nWidth*pMem->lggrad[1].wDivision); 
	else
		rBox.top = rBox.bottom-(long)(nHeight*pMem->lggrad[1].wDivision);
	
	/* 時間軸の目盛線描画 */
	if( pMem->lggrad[0].nValid ){		// 時間軸
		for( i = 0; i <= pMem->lggrad[0].wDivision ; i++ ){
			switch( pMem->nDirection ){
			case 0:			// 下から上
				pen_color( agsGS, pMem->lggrad[0].nCol );
				pen_dash( agsGS, 0 );
				y = (short)(rBox.bottom- (short)(nHeight*i));
				move_to( agsGS, (short)(rBox.left- DivLineSize0 + 1),(short)y );
				line_to( agsGS, (short)rBox.left,y);
				if(pMem->lggrad[0].nDrawLine){
					move_to( agsGS,(short)(rBox.right-1), y);
					line_to( agsGS,(short)rBox.left , y);
				}
				if(pMem->lggrad[0].nAuxValid && i > 0){
					for(j=1;j<pMem->lggrad[0].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						y = (short)(rBox.bottom - (short)(nHeight*i-nAuxHeight*j));
						move_to(agsGS,(short)(rBox.left -DivLineSize0/2) ,y );
						line_to(agsGS,(short)(rBox.left +1),y);
						if(pMem->lggrad[0].nDrawAuxLine){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to( agsGS,rBox.right-1,y);
							line_to(agsGS,(short)rBox.left,y);
						}
					}
				}
				break;
			case 1:			// 上から下
				pen_color( agsGS, pMem->lggrad[0].nCol );
				pen_dash( agsGS, 0 );
				y = (short)(rBox.top+ (short)(nHeight* i ));
				move_to( agsGS, (short)rBox.left,y );
				line_to( agsGS, (short)(rBox.left- DivLineSize0 + 1),y);
				if(pMem->lggrad[0].nDrawLine){
					move_to( agsGS,(short)rBox.left , y);
					line_to( agsGS,(short)(rBox.right- 1), y);
				}
				if(pMem->lggrad[0].nAuxValid && i>0){
					for(j=1;j<pMem->lggrad[0].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						y = (short)(rBox.top + (short)(nHeight*i-nAuxHeight*j));
						move_to(agsGS,(short)(rBox.left -DivLineSize0/2) ,y );
						line_to(agsGS,(short)(rBox.left +1),y);
						if(pMem->lggrad[0].nDrawAuxLine && i > 0){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to( agsGS,rBox.right-1,y);
							line_to(agsGS,(short)rBox.left,y);
						}
					}
				}
				break;
			case 2:			// 左から右
				pen_color( agsGS, pMem->lggrad[0].nCol );
				pen_dash( agsGS, 0 );
				x = (short)(rBox.left+nWidth*i);
				move_to( agsGS, x,(short)(rBox.bottom + DivLineSize0 - 1));
				line_to( agsGS, x,(short)rBox.bottom);
				if(pMem->lggrad[0].nDrawLine){
					move_to( agsGS, x,(short)(rBox.top + 1));
					line_to( agsGS, x,(short)rBox.bottom);
				}
				if(pMem->lggrad[0].nAuxValid && i>0){
					for(j=1;j<pMem->lggrad[0].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						x = (short)rBox.left+(short)(nWidth*i-nAuxWidth*j);
						move_to(agsGS,x,(short)rBox.bottom );
						line_to(agsGS,x,(short)(rBox.bottom +DivLineSize0/2));
						if(pMem->lggrad[0].nDrawAuxLine){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to(agsGS,x,(short)rBox.bottom);
							line_to(agsGS, x,(short)(rBox.top+1));
						}
					}
				}
				break;
			case 3:			// 右から左
				pen_color( agsGS, pMem->lggrad[0].nCol );
				pen_dash( agsGS, 0 );
				x = (short)(rBox.right- (short)nWidth*i);
				move_to( agsGS, x,(short)rBox.bottom );
				line_to( agsGS, x,(short)(rBox.bottom+ DivLineSize0  - 1));
				if(pMem->lggrad[0].nDrawLine){
					move_to( agsGS, x,(short)(rBox.top + 1));
					line_to( agsGS, x,(short)rBox.bottom);
				}
				if(pMem->lggrad[0].nAuxValid && i > 0){
					for(j=1;j<pMem->lggrad[0].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						x = (short)rBox.right-(short)(nWidth*i-nAuxWidth*j);
						move_to(agsGS,x,(short)rBox.bottom );
						line_to(agsGS,x,(short)(rBox.bottom +DivLineSize0/2));
						if(pMem->lggrad[0].nDrawAuxLine){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to(agsGS, x ,(short)rBox.bottom);
							line_to(agsGS, x ,(short)(rBox.top+1));
						}
					}
				}
				break;
			}
		}
	}

	/* 数値軸の目盛り線描画 */
	if( pMem->lggrad[1].nValid ){		// 数値軸
		for( i = 0; i <= pMem->lggrad[1].wDivision ; i++ ){
			switch( pMem->nDirection ){
			case 0:			// 下から上
				pen_color( agsGS, pMem->lggrad[1].nCol );
				pen_dash( agsGS, 0 );
				x = (short)(rBox.left + nWidth*i);
				move_to( agsGS, x,(short)(rBox.bottom + DivLineSize1-1) );
				line_to( agsGS, x,(short)rBox.bottom );
				if(pMem->lggrad[1].nDrawLine){
					move_to( agsGS,x, (short)rBox.bottom);
					line_to( agsGS,x, (short)(rBox.top+1));
				}
				if(pMem->lggrad[1].nAuxValid && i > 0){
					for(j=1;j<pMem->lggrad[1].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						x = (short)(rBox.left+(short)(nWidth*i-nAuxWidth*j));
						move_to(agsGS,x,(short)rBox.bottom );
						line_to(agsGS,x,(short)(rBox.bottom +DivLineSize1/2+1));
						if(pMem->lggrad[1].nDrawAuxLine){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to( agsGS,x,(short)rBox.bottom);
							line_to(agsGS, x,(short)(rBox.top+1));
						}
					}
				}
				break;
			case 1:			// 上から下
				pen_color( agsGS, pMem->lggrad[1].nCol );
				pen_dash( agsGS, 0 );
				x = (short)(rBox.left + nWidth*i);
				move_to( agsGS, x,(short)rBox.top);
				line_to( agsGS, x,(short)(rBox.top - DivLineSize1 +1 ));
				if(pMem->lggrad[1].nDrawLine){
					move_to( agsGS,x,(short)(rBox.top+1));
					line_to( agsGS,x,(short)rBox.bottom);
				}
				if(pMem->lggrad[1].nAuxValid && i > 0){
					for(j=1;j<pMem->lggrad[1].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						x = (short)(rBox.left+(short)(nWidth*i-nAuxWidth*j));
						move_to(agsGS,x,(short)rBox.top );
						line_to(agsGS,x,(short)(rBox.top - DivLineSize1/2+1));
						if(pMem->lggrad[1].nDrawAuxLine && i>0){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to( agsGS,x,(short)rBox.bottom);
							line_to(agsGS, x,(short)(rBox.top+1));
						}
					}
				}
				break;
			case 2:			// 左から右
				pen_color( agsGS, pMem->lggrad[1].nCol );
				pen_dash( agsGS, 0 );
				y = (short)(rBox.bottom-nHeight*i);
				move_to( agsGS, (short)rBox.left,y );
				line_to( agsGS, (short)(rBox.left - DivLineSize1 + 1) ,y );
				if(pMem->lggrad[1].nDrawLine){
					move_to( agsGS, (short)rBox.right-1,y);
					line_to( agsGS, (short)rBox.left,y);
				}
				if(pMem->lggrad[1].nAuxValid && i < pMem->lggrad[1].wDivision){
					for(j=1;j<pMem->lggrad[1].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						y = (short)(rBox.bottom-nHeight*i-(short)(nAuxHeight*j));
						move_to(agsGS,(short)(rBox.left - DivLineSize1/2+1) ,y );
						line_to(agsGS,(short)rBox.left ,y);
						if(pMem->lggrad[1].nDrawAuxLine){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to( agsGS,rBox.right-1,y);
							line_to(agsGS,(short)rBox.left,y);
						}
					}
				}
				break;
			case 3:			// 右から左
				pen_color( agsGS, pMem->lggrad[1].nCol );
				pen_dash( agsGS, 0 );
				y = (short)(rBox.bottom-nHeight*i);
				move_to( agsGS, (short)(rBox.right + DivLineSize1 -1) ,y);
				line_to( agsGS, (short)rBox.right,y );
				if(pMem->lggrad[1].nDrawLine){
					move_to( agsGS, (short)(rBox.right-1),y);
					line_to( agsGS, (short)rBox.left, y);
				}
				if(pMem->lggrad[1].nAuxValid && i < pMem->lggrad[1].wDivision){
					for(j=1;j<pMem->lggrad[1].wAuxDivision;j++){
						pen_dash( agsGS, 0 );
						y = (short)(rBox.bottom-nHeight*i-(short)(nAuxHeight*j));
						move_to(agsGS,(short)(rBox.right+DivLineSize1/2-1) ,y);
						line_to(agsGS,(short)rBox.right,y);
						if(pMem->lggrad[1].nDrawAuxLine){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
							pen_dash( agsGS, 1 );
#else
							pen_dash( agsGS, 2 );
#endif
							move_to( agsGS,rBox.right-1,y);
							line_to(agsGS,(short)rBox.left,y);
						}
					}
				}
				break;
			}
		}
	}
	*prBox = rBox;
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログで読み込んだＣＳＶデータのグラフ描画処理  (NSV6で追加した処理)\n
* 描画座標取得時に数値軸スケール指定時は数値スケール上下限を指定する(NSV6_INC2)\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	AGSWINDOW_SYS		*agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	PPANEL_DLOG_ITEM	pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	RECT				*prBox		I/O:グラフ表示領域
* @param	long				plDispTime	I:時間軸スケール
*
* @return	なし
*
* @see	TrendDraw
*/
void DrawCsvGraph(
				  void				*pHandle,
				  AGSWINDOW_SYS		*agsGS,
				  PARTS_STRUCT_RUN	*pMem,
				  RECT				*prBox,
				  PPANEL_DLOG_ITEM	pItem,
				  PPANEL_DLOG_ITEM_RUN	pItemR,
				  long				lDispTime )
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	/*	Draw graph lines */
	int			i;				/* カウンタ（ログデータ数） */
	int			m;				/* カウンタ（ライン数）*/
	int			lMax;			/* ログデータ数 */
	int			nRet;			/* 戻り値 */
	time_t		tmw;			/* 時間データのワーク領域 */
	time_t		tmLast;			/* 表示最終時間 */
	point		pt;				/* グラフ描画ポイント */
	point		ptOrg;			/* 前回のグラフ描画ポイント */
	BOOL		bInit;			/* グラフ描画先頭フラグ（先頭は線を描かない）*/
	short		nDash;			/* 線種 */
	long		lVal;			/* グラフポイントのモニタ値 */
	rect		rClip;			/* クリップサイズ */
	RECT		rBox;			/* グラフ描画範囲 */
	BOOL		bClipped;		/* クリップ有無 */
	NUM_NUM		numCsvData;		/* ポイント位置取得用 */
	long		*plData;
	double		*pdData;
#ifdef TRENDDRAW_DEBUG_PRINT_1
SYSTEMTIME	stTM0 = {0},
			stTM1 = {0};
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT_1*/

	/* パラメータチェック */
	if( (pHandle==NULL) || (agsGS==NULL) || (pMem==NULL)   ||
		(prBox==NULL)   || (pItem==NULL) || (pItemR==NULL) ){
		return;
	}
	
	/* 過去表示で無い場合はリングしていたら表示しない */
	if( (pMem->DlogCsv.nDataRead!=CSV_MODE_TIME) && pItemR->nRinged ){
		return;
	}
	if( pMem->DlogCsv.pSaveTime == NULL ){	/* 読出し時間無し */
		return;
	}
	
	/* 初期設定 */
	rBox     = *prBox;
	bClipped = IPSSStartClip(pHandle,agsGS,&rBox,&rClip);		// 00.11.15 K.Konomi グラフエリアでクリップ
	
	/* データログのライン数（最大16本）分描画する */
	for(m=0;m<pItem->nNum;m++){
		if(pMem->LineProp[m].nDraw==0){ continue; }
		if(pMem->DlogCsv.pData[m] == NULL ){ continue; }
		/* 線種を設定する */
		pen_color( agsGS, pMem->pOption->StandLineProp[m].nLineCol );
		/* ﾃﾞｰﾀﾛｸﾞは「点線」・「破線」の順番が逆なので戻す */
		if( pMem->pOption->StandLineProp[m].nLineType == 1 )
			nDash = 2;
		else if( pMem->pOption->StandLineProp[m].nLineType == 2 )
			nDash = 1;
		else
			nDash = pMem->pOption->StandLineProp[m].nLineType;
		
		/* 表示可能な最大点数分の線を描画する */
		lMax = pMem->DlogCsv.lLogCnt;
		bInit = TRUE;
		
		/* CSVから読み込んだ情報に合わせて座標を算出するためのNUM_NUMをセットする */
		if( pItem->data[m].nDataFormat == 4 ){			/* 実数データ */
			numCsvData.nType = DLOG_TYPE_DOUBLE;
			pdData = (double *)pMem->DlogCsv.pData[m];
		}else if( pItem->data[m].nDataFormat == 1 ||
			pItem->data[m].nDataFormat == 3 ){	/* 符号無し整数データ */
			numCsvData.nType = DLOG_TYPE_ULONG;
			plData = (long *)pMem->DlogCsv.pData[m];
		}else{											/* 符号付き整数データ */
			numCsvData.nType = DLOG_TYPE_LONG;
			plData = (long *)pMem->DlogCsv.pData[m];
		}
		
		/* 表示する最終時刻を取得する */
		if( pMem->DlogCsv.nDataRead == CSV_MODE_SYNC ){
			tmLast = pMem->tmDispOld + lDispTime;
		}else{
			tmLast = pMem->tmDispNew;
		}
#ifdef TRENDDRAW_DEBUG_PRINT_1
TRENDDRAW_DEBUG_TRACE_1("DrawCsvGraph: lDispTime[%d] ---> m[%d]\n", lDispTime, m);
IPSSTimeToSystemTime(&pMem->tmDispOld, &stTM0);
TRENDDRAW_DEBUG_TRACE_1("DrawCsvGraph: tmDispOld[%04d/%02d/%02d %02d:%02d:%02d] ---> m[%d]\n", stTM0.wYear, stTM0.wMonth, stTM0.wDay, stTM0.wHour, stTM0.wMinute, stTM0.wSecond, m);
IPSSTimeToSystemTime(&pMem->tmDispNew, &stTM0);
TRENDDRAW_DEBUG_TRACE_1("DrawCsvGraph: tmDispNew[%04d/%02d/%02d %02d:%02d:%02d] ---> m[%d]\n", stTM0.wYear, stTM0.wMonth, stTM0.wDay, stTM0.wHour, stTM0.wMinute, stTM0.wSecond, m);
IPSSTimeToSystemTime(&tmLast, &stTM0);
TRENDDRAW_DEBUG_TRACE_1("DrawCsvGraph: tmLast   [%04d/%02d/%02d %02d:%02d:%02d] ---> m[%d]\n", stTM0.wYear, stTM0.wMonth, stTM0.wDay, stTM0.wHour, stTM0.wMinute, stTM0.wSecond, m);
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT_1*/
		/* ＣＳＶデータ線描画（表示最古～表示最新） */
		for(i=0;i<lMax;i++){
			tmw = pMem->DlogCsv.pSaveTime[i];
#ifdef TRENDDRAW_DEBUG_PRINT_1
IPSSTimeToSystemTime(&tmw, &stTM0);
TRENDDRAW_DEBUG_TRACE_1("DrawCsvGraph: tmw      [%04d/%02d/%02d %02d:%02d:%02d] ---> m[%d] i[%d]\n", stTM0.wYear, stTM0.wMonth, stTM0.wDay, stTM0.wHour, stTM0.wMinute, stTM0.wSecond, m, i);
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT_1*/
			if(tmw > tmLast) break;
			if(tmw < pMem->tmDispOld) continue;	// 2004-04-21	変な位置にマーカが表示されるのを修正
			/* データか開始／終了記号かを判断する */
			/* 開始／終了対応はINC2以降 */
			if( pMem->DlogCsv.pcType[i] == CSV_LOGDATA_TYPE ){
				numCsvData.nValid = 1;
				if( numCsvData.nType == DLOG_TYPE_DOUBLE ){
					memcpy( &numCsvData.data.dData, &pdData[i], sizeof(double) );
				}else{
					memcpy( &numCsvData.data.lData, &plData[i], sizeof(long) );
				}
			}else{
				numCsvData.nValid = 0;
			}
			/* ログ座標取得 */
			/* NSV6 GetPastScaleGraph()でGetGraphPointに渡す表示時間,経過時間を取得する */
			long lDispTimeWK,lOff;
			GetGraphScale( pHandle,
				pMem,
				lDispTime,							/* 表示時間(i) */
				tmw,									/* 指定時間(i) */
				( pMem->DlogCsv.pSaveTick ) ? pMem->DlogCsv.pSaveTick[i] : 0,	/* 指定時間のﾃｨｯｸ値 */
				( pMem->DlogCsv.pSaveTick ) ? pMem->DlogCsv.pSaveTick[0] : 0,	/* 最古ﾃﾞｰﾀのﾃｨｯｸ値 */
				pMem->tmDispOld,						/* 表示最古時間 */
				&lOff,								/* 指定時間(o) */
				&lDispTimeWK );						/* 表示時間(o) */
			/* NSV6:数値軸の指定がある場合は最大値・最小値を数値軸の値とする */
			if( (pMem->pOption!=NULL) && pMem->pOption->nNumAxisUseScale ){
				nRet = GetGraphPoint( pMem->nDirection,&pt,
					lOff,
					lDispTimeWK,
					&rBox,
					&numCsvData,
					pMem->LineProp[m].nOffset,
					&pMem->numrAxisDispMin,		/* 数値軸の最小値 */
					&pMem->numrAxisDispMax,		/* 数値軸の最大値 */
					pMem->nDrawOver,&lVal);
			}else{
				nRet = GetGraphPoint( pMem->nDirection,&pt,
					lOff,
					lDispTimeWK,
					&rBox,
					&numCsvData,
					pMem->LineProp[m].nOffset,
					&pItemR->numrMin[m],
					&pItemR->numrMax[m],
					pMem->nDrawOver,&lVal);
			}
			if(nRet < 0){
				bInit = TRUE;
				continue;
			}
			// 2004-06-01	読み出したデータのマーカは表示しない
			//			/* マーカ描画 */
			//			TrendDrawMark(agsGS,pt.X,pt.Y,&rBox,&pMem->LineProp[m],pMem->pOption->StandLineProp[m].nLineCol);
			if(bInit){
				bInit = FALSE;
			} else {
				/* ログ座標を線で結ぶ */
				pen_dash( agsGS, nDash );
				move_to(agsGS,ptOrg.X,ptOrg.Y);
				if(pMem->LineProp[m].nStepDraw){
					if(pMem->nDirection < 2)
						line_to(agsGS,ptOrg.X,pt.Y);
					else
						line_to(agsGS,pt.X,ptOrg.Y);
				}
				line_to(agsGS,pt.X,pt.Y);
			}
			memcpy(&ptOrg,&pt,sizeof(point));
		}
	}
	// クリップを戻す
	pen_dash(agsGS,0);
	if(bClipped){
		clip_rect(agsGS,&rClip);
	}
	
	*prBox = rBox;
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログのグラフ描画処理  (NSV6でDrawTrendから分割)\n
* 目盛り線、グラフを表示する\n
* 描画座標取得時に数値軸スケール指定時は数値スケール上下限を指定する(NSV6_INC2)\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	AGSWINDOW_SYS		agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	PPANEL_DLOG_ITEM	pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	RECT				*prBox		I/O:グラフ表示領域
* @param	long				lDispHead	I:表示データ先頭
* @param	long				lDispTime	I:時間軸スケール
* @param	BOOL			bMustCheckRing	I:TRUE=表示データ範囲がリング状態
*
* @return	なし
*
* @see	TrendDraw
* @todo 1.	2004.05.26 [NSV6]時間軸ｶｰｿﾙを操作した場合、ﾛｷﾞﾝｸﾞ上の位置に補正する
* @todo 2.	2008.05.21 [NSV800] カーソルの値変化をstaticではなく部品側でチェックする(findTb,CheckTbをｐMemのメンバに変更)
* @note         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
void DrawTrendGraph(
					void				*pHandle,
					AGSWINDOW_SYS		*agsGS,
					PARTS_STRUCT_RUN	*pMem,
					RECT				*prBox,
					PPANEL_DLOG_ITEM	pItem,
					PPANEL_DLOG_ITEM_RUN	pItemR,
					long				lDispHead,
					long				lDispTime,
					BOOL				bMustCheckRing )
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	/*	Draw graph lines */
	int			i;				/* カウンタ（ログデータ数） */
	int			m;				/* カウンタ（ライン数）*/
	int			lMax;			/* ログデータ数 */
	int			lRingMax;		/* ログデータ数（リング時） */
	int			nRet;			/* 戻り値 */
	time_t		tmw;			/* 時間データのワーク領域 */
	point		pt;				/* グラフ描画ポイント */
	point		ptOrg;			/* 前回のグラフ描画ポイント */
	BOOL		bInit;			/* グラフ描画先頭フラグ（先頭は線を描かない）*/
	short		nDash;			/* 線種 */
	long		lVal;			/* グラフポイントのモニタ値 */
	rect		rClip;			/* クリップサイズ */
	RECT		rBox;			/* グラフ描画範囲 */
	BOOL		bClipped;		/* クリップ有無 */
	time_t		tmRange[2];		/* 表示最古[0]と表示最新[1] */
	BOOL		bFound;			/* [NSV6]カーソル検索用フラグ */
	long		lCursorPos;		/* [NSV6]カーソル検索用ワーク */
	long		lSetCursorPos;	/* [NSV6]カーソル検索用ワーク */
	
	//==============================================================
	// NSV3 Porting : flag variable added for timing glitch
	//==============================================================
#ifdef _LINUX
	static time_t tmdispold_prev = 0;
	bool t_flag=false;
#endif
	/* パラメータチェック */
	if( (pHandle==NULL) || (agsGS==NULL) || (pMem==NULL)   ||
		(prBox==NULL)   || (pItem==NULL) || (pItemR==NULL) ){
		return;
	}
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	PPANEL_DLOG_RUN			pDlog;		/* データログ情報 */
	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	
	/* 初期設定 */
	rBox     = *prBox;
	bClipped = IPSSStartClip(pHandle,agsGS,&rBox,&rClip);		// 00.11.15 K.Konomi グラフエリアでクリップ
	tmRange[0] = pMem->tmDispOld;
	tmRange[1] = pMem->tmDispNew;
	
	/* 最新のﾛｸﾞ位置を保持(ﾘﾝｸﾞ時はlRingMaxを使用する) */
	lMax = ( bMustCheckRing ) ? pItem->lDispCnt:pItemR->lHead+1;
	lRingMax = pItemR->lHead+1;
	
	/* データログのライン数（最大16本）分描画する */
	for(m=0;m<pItem->nNum;m++){
		if(pMem->LineProp[m].nDraw==0){ continue; }
		/* 線種を設定する */
		pen_color( agsGS, pMem->LineProp[m].nLineCol );
		if( pMem->LineProp[m].nLineType == 1 ){
			nDash = 2;
		}else if( pMem->LineProp[m].nLineType == 2 ){
			nDash = 1;
		}else{
			nDash = pMem->LineProp[m].nLineType;
		}
		
		bInit = TRUE;
		lVal = 0;		// 00.10.27 K.Konomi 初期値セット
		nRet = -1;		// 00.10.27 K.Konomi 初期値セット
		lCursorPos=pMem->lCursorPos;
		lSetCursorPos=pMem->lCursorPos;
		bFound=FALSE;
		// FFBS-9 最新データ位置が最後尾以外の場合再度先頭から更新されない 2000/12/8 k.onishi↓
		
//===========================================================================================================
// NSV3 Porting : changs for datalog tm range value change in ring buffer paused.
//=============================================================================================================
#ifndef _LINUX
		if(tmdispold_prev >tmRange[0] && pMem->nPaused==1 )//&& tmdispold_prev-tmRange[0]>=2  ){
		{
			tmRange[0]=	tmdispold_prev;
		}
#endif
		
		long lDispHeadTemp = lDispHead;	// リセットされてもいいようにダミーでうける
		int lMaxTemp = lMax;
		
		///APT04-068 2004.08.27 start
		///点数が多いと描画処理に時間がかかり,lDispHeadが指す位置が表示先頭位置ではなくなるため位置を求め直す
		long lNewDispHead;	/// 表示先頭位置
		if( ( bMustCheckRing ) && (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] > pMem->tmHeadTime ) ){	///ﾃﾞｰﾀが更新されている場合			//[NSV3 Porting]
			lNewDispHead = lDispHead;	
			for( i = 0; i < pItem->lDispCnt; i++ ){	///点数分ﾙｰﾌﾟ
				//if( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] && ((WORD *)GETPTR_ADDR(pItemR,offsetwTick)) ){		///tick単位で違い有り					//[NSV3 Porting]
				if( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNewDispHead] == ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead]  && (pItemR->offsetwTick) ){  //[NSV3 Porting] changes related to DataLog
					if( ( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNewDispHead] % 1000 * 1000 + ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lNewDispHead] ) <
						( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] % 1000 * 1000 + ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lDispHead] ) ){ //[NSV3 Porting]

						lDispHeadTemp = lNewDispHead;				
						break;
					}
				}else if( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNewDispHead] < ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] ){///sec単位で違い有り				//[NSV3 Porting]
					lDispHeadTemp = lNewDispHead;			
					break;
				}
				if( lNewDispHead == pItem->lDispCnt - 1 ){
					lNewDispHead = -1;				
				}
				lNewDispHead++;
			}	
		}
		///APT04-068 2004.08.27 end
		
		/// todo 2006.05.10 SPU１秒単位表示対応
		if( pDlog->bSpuFlag ) {
			long lwk;
			for(i=(lMaxTemp-1);i>=lDispHeadTemp;i--){
				lwk = (long)(( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] - tmRange[0] ) * 1000 + ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] - pMem->wtkOld); //[NSV3 Porting]
				if( !(lwk%1000) ) { break; }
				lMaxTemp--;
			}
		}
		for(i=lDispHeadTemp;i<lMaxTemp;i++){
			// FFBS-9 最新データ位置が最後尾以外の場合再度先頭から更新されない 2000/12/8 k.onishi↑

			tmw=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i]; //[NSV3 Porting]
//==============================================================
// NSV3 Porting : flag variable added for timing glitch
//==============================================================
#ifdef _LINUX
			if( ( tmw - tmRange[0] == 1 && i == 0 && lDispHeadTemp == 0 && lMaxTemp ==10 && lMaxTemp - lDispHeadTemp == 10)&& !t_flag) //&& tmdispold_prev == tmRange[0])
			{
				tmRange[0]++;
			}
			else
			t_flag=true;
			tmdispold_prev=tmRange[0];
#endif

			if(pMem->nPaused && tmw > pMem->tmDispNew) break;
			if(pMem->nPaused && tmw > pMem->tmPaused)  break;	// 2004-04-22	条件追加
			///printf( "GetGraphPoint Start (Pos=%d)\n", (i*pItem->nNum+m) );
			/* NSV6 GetPastScaleGraph()でGetGraphPointに渡す表示時間,経過時間を取得する */
			long lDispTimeWK,lOff;
			GetGraphScale( pHandle,
				pMem,
				lDispTime,							/* 表示時間(i) */
				tmw,									/* 指定時間(i) */
				(((pItemR->offsetwTick))) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] : 0,	/* 指定時間のﾃｨｯｸ値 */	//[NSV3 Porting] changes related to DataLog
				pMem->wtkOld,						/* 最古ﾃﾞｰﾀのﾃｨｯｸ値 */
				tmRange[0],							/* 表示最古時間 */
				&lOff,								/* 指定時間(o) */
				&lDispTimeWK );						/* 表示時間(o) */
			if( lOff < 0 ){ continue; }	/* 表示先頭より前の時刻は描画不要 */
			/* NSV6:数値軸の指定がある場合は最大値・最小値を数値軸の値とする */
			if( (pMem->pOption!=NULL) && pMem->pOption->nNumAxisUseScale ){
				nRet = GetGraphPoint(pMem->nDirection,&pt,lOff,lDispTimeWK,&rBox,
						(NUM_NUM*)GETPTR_ADDR(pItemR,offsetNumrLogData)+(i*pItem->nNum+m)//&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[i*pItem->nNum+m] [NSV3 Porting]
										 ,pMem->LineProp[m].nOffset,
					&pMem->numrAxisDispMin,		/* 数値軸の最小値 */
					&pMem->numrAxisDispMax,		/* 数値軸の最大値 */
					pMem->nDrawOver,&lVal);
			}else{
				nRet = GetGraphPoint(pMem->nDirection,&pt,lOff,lDispTimeWK,&rBox,
						(NUM_NUM*)GETPTR_ADDR(pItemR,offsetNumrLogData)+(i*pItem->nNum+m)//&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[i*pItem->nNum+m] [NSV3 Porting]
										 ,pMem->LineProp[m].nOffset,
					&pItemR->numrMin[m],&pItemR->numrMax[m],pMem->nDrawOver,&lVal);
			}
			if(pMem->nPaused){		// 時間軸カーソル操作中
				if(pMem->nDirection < 2){
					// todo 1. [NSV6]ｶｰｿﾙ操作時補正する
					if(pMem->lCursorPos == pt.Y){
						pMem->findTb[m][2].lVal = lVal;
						pMem->findTb[m][2].nValid = ( nRet < 0 ) ? 0 : 1;
					}
				} else {
					// todo 1. [NSV6]ｶｰｿﾙ操作時補正する
					if(pMem->lCursorPos == pt.X){
						pMem->findTb[m][2].lVal = lVal;
						pMem->findTb[m][2].nValid = ( nRet < 0 ) ? 0 : 1;
					}
				}
			}
			if(nRet < 0){				
				bInit = TRUE;				
				/* 表示範囲外の時にﾃｰﾌﾞﾙの終端にくるとﾘﾝｸﾞしていても途中までしか描画しない件修正 */
				if(bMustCheckRing){
					if(i == lMax-1){
						i=-1;
						// 2004.09.15 ﾒﾓﾘｱｸｾｽﾂｰﾙでｱｸｾｽ中で無限ﾙｰﾌﾟに陥る不具合修正
						if( lMaxTemp <= lRingMax ){ break; }
						lDispHeadTemp=0;	// 先頭から // FFBS-9 i=-1だけでは先頭から更新されない 2000/12/8 k.onishi
						lMaxTemp = lRingMax;
					}
				}
				continue;
			}
			if(i==lDispHead){		/* 最古データ */
				pMem->findTb[m][0].lVal = lVal;
				pMem->findTb[m][0].nValid = 1;
			}
			if(!pMem->nPaused){
				if( pMem->tmCursor <= tmw ){	// ｶｰｿﾙ位置 = 最新ﾛｸﾞ
					pMem->tmCursor = tmw;
					//pMem->wtkCursor = ( pItemR->wTick ) ? pItemR->wTick[i] : 0;
					pMem->wtkCursor = ((pItemR->offsetwTick)) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] : 0; 	//[NSV3 Porting] changes related to DataLog
					pMem->lCursorHead = i;		// [NSV6]ｶｰｿﾙ用ﾛｷﾞﾝｸﾞ位置覚える
				}
			}
			TrendDrawMark(agsGS,pt.X,pt.Y,&rBox,&pMem->LineProp[m],pMem->LineProp[m].nLineCol);
			if(bInit){
				bInit = FALSE;
			} else {
				pen_dash( agsGS, nDash );
				move_to(agsGS,ptOrg.X,ptOrg.Y);
				if(pMem->LineProp[m].nStepDraw){
					if(pMem->nDirection < 2)
						line_to(agsGS,ptOrg.X,pt.Y);
					else
						line_to(agsGS,pt.X,ptOrg.Y);
				}
				line_to(agsGS,pt.X,pt.Y);
				TRACE1(("DLOG : Line (%d,%d) - (%d,%d)\n",
					ptOrg.X, pt.Y, pt.X, pt.Y));				
			}			
			if(bMustCheckRing){
				if(i == lMax-1){
					i=-1;
					// todo . 2004.09.15 ﾒﾓﾘｱｸｾｽﾂｰﾙでｱｸｾｽ中で無限ﾙｰﾌﾟに陥る不具合修正
					if( lMaxTemp <= lRingMax ){ break; }
					lDispHeadTemp=0;	// 先頭から // FFBS-9 i=-1だけでは先頭から更新されない 2000/12/8 k.onishi
					lMaxTemp = lRingMax;
				}
			}
			memcpy(&ptOrg,&pt,sizeof(point));
		}
		/* 最新データ */
		pMem->findTb[m][1].lVal = lVal;
		pMem->findTb[m][1].nValid = (nRet < 0)? 0:1;
		pen_dash(agsGS,0);
	}
	
	// ここで時間軸カーソル移動フラグを0クリアしないと、
	// 2回目以降の更新通知アドレスON時に描画更新されない
	pMem->nCursorSearch=0;
	// 最後にクリップを戻す
	if(bClipped){
		clip_rect(agsGS,&rClip);
	}
	
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログの時間軸カーソル描画処理  (NSV6でDrawTrendから分割)\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	void				*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param	AGSWINDOW_SYS		*agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	PPANEL_DLOG_ITEM	pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	long				lDispTime	I:時間軸スケール
*
* @return	なし
*
* @see	TrendDraw
* @todo 1 2004.04.02 NSV6:時間軸ｽｹｰﾙを通知する場合、一旦ﾓﾆﾀ停止する
*                    また、値は一括で書き込むように改造する。
* @todo 2 2004.05.26 [NSV6]時間軸ｶｰｿﾙを操作した場合、ﾛｷﾞﾝｸﾞ上の位置に補正する
* @todo 3 2004.06.25 [NSV6]時間軸ｶｰｿﾙ表示中もﾛｷﾞﾝｸﾞ上の位置に補正する
* @todo 4 2004.09.02 [NSV6.02]時間軸ｶｰｿﾙ値通知をｸﾞﾗﾌ点数分検査して通知する
* @todo 5 2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善　ｶｰｿﾙ位置日時・値通知共通関数化
*/
BOOL GetCursorPoint(void *pHandle,	PARTS_STRUCT_RUN *pMem,	RECT *prBox,
					PPANEL_DLOG_ITEM pItem,	PPANEL_DLOG_ITEM_RUN pItemR,
					long lDispTime,	time_t	tmCursor, WORD	wtkCursor,long lDispHead, point	*pt);
void DrawTrendCursor(
					 void				*pHandle,
					 void				*lParam,
					 AGSWINDOW_SYS		*agsGS,
					 PARTS_STRUCT_RUN	*pMem,
					 RECT				*prBox,
					 PPANEL_DLOG_ITEM	pItem,
					 PPANEL_DLOG_ITEM_RUN	pItemR,
					 long				lDispTime )
{
	time_t		tmRange[2] = {0};	/* 表示最古[0]と表示最新[1] */
	int			lCursorPos = 0;
	long		tmWk = 0;			/* カーソル位置の時間 */
	long		lLen = 0;			/* 描画範囲の幅 */
	long		nIndex = 0;
	RECT		rBox = {0};			/* グラフ描画範囲 */
	RECT		rCursor = {0};
	time_t		tmNew = 0;
	int			m = 0;
	
	long		tmPast		= -1;			/* NSV6 経過時間 */
	/* 24時間以上の場合｢-1｣ */
	BOOL		bOffset		= FALSE;		/* オフセット表示有無 */
	PDLOG_OPTION	pOption;				/* オプション情報 */
	time_t		tmCursor = 0;				/* ｶｰｿﾙ位置の時間保持 */
	WORD		wtkCursor = 0;				/* ｶｰｿﾙ位置のﾃｨｯｸ保持 */
	unsigned short nCurLang = 0;

#ifdef ORG_CURSOR_VAL_NOTIFICATION
	BOOL		bValid = 0;
	short		sData = 0;					/* 数値データ転送用(符号付き1word) */
	WORD		wData = 0;					/* 数値データ転送用(符号なし1word) */
	DWORD		dwData = 0;					/* 数値データ転送用(符号付き/符号なし2word) */
	long		lPoints = 0;				/* 転送するデータのCH数 */
	void*		pVal = NULL;				/* 転送するデータのポインタ */
#endif	/*#ifdef ORG_CURSOR_VAL_NOTIFICATION*/

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) || (pMem==NULL) ||
		(prBox==NULL) || (pItem==NULL) || (pItemR==NULL) ){
		return;
	}
	
	/* オプション情報設定 */
	pOption = ( pMem->nOption && pMem->pOption ) ? pMem->pOption : NULL; 
	
	/* 初期設定 */
	rBox       = *prBox;
	tmNew      = pMem->tmNew;
	tmRange[0] = pMem->tmDispOld;
	tmRange[1] = pMem->tmDispNew;
	rCursor    = pMem->rCursor;
	tmCursor   = pMem->tmCursor;
	wtkCursor  = pMem->wtkCursor;
	
	/* オフセット表示チェック */
	if( pMem->lggrad[0].nValid && pMem->nShowTime ){
		nCurLang = IPSSGetCurrentLanguage( pHandle );
		if( pMem->pTimeFormat[nCurLang] == 10 || pMem->pTimeFormat[nCurLang] == 11 ){
			bOffset = TRUE;
		}
	}
	/// todo 2. 表示中時間軸ｶｰｿﾙは、時刻から位置を求めるように改造
	if( !pMem->nPaused ){
		point ptNow;
		if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
			lDispTime, tmCursor,	wtkCursor,
			pMem->lCursorHead,&ptNow) ) {
			if(pMem->nDirection < 2){		// D to U or U to D
				pMem->lCursorPos = ptNow.Y;
			} else {						// L to R or R to L
				pMem->lCursorPos = ptNow.X;
			}
			lCursorPos = pMem->lCursorPos;
			nIndex = 1;
			///ｶｰｿﾙ位置が取得できなかった場合,ｶｰｿﾙは描画しない
		}else{
			return;
		}
	}
	
	/* 左から右(2) or 右から左(3) */
	if(pMem->nDirection ==2 || pMem->nDirection ==3){
		lLen = rBox.right-rBox.left;
		if(pMem->nPaused){			// 一時停止中	
			// todo 2. 時間軸ｶｰｿﾙ移動改善
			tmWk = (long)(pMem->tmCursor);
			if(tmWk >= tmNew){
				if(pMem->nDirection == 2){
					if( tmNew - tmRange[0] <= 24*60*60 && /*((WORD *)GETPTR_ADDR(pItemR,offsetwTick))*/((pItemR->offsetwTick)) ){ 	//[NSV3 Porting] changes related to DataLog
						if( bOffset ){
							lCursorPos=(int)(rBox.left+((tmNew-tmRange[0])*1000+pMem->wtkNew-pMem->wtkOld)*lLen/(lDispTime*1000));
						}else{
							lCursorPos=(int)(rBox.left+((tmNew-tmRange[0])*1000+pMem->wtkNew)*lLen/(lDispTime*1000));							
						}
					}else{
						lCursorPos = (int)(rBox.left+(tmNew-tmRange[0])*lLen/lDispTime);
					}
				}else{
					if( tmNew - tmRange[0] <= 24*60*60 && /*((WORD *)GETPTR_ADDR(pItemR,offsetwTick))*/((pItemR->offsetwTick)) ){	//[NSV3 Porting] changes related to DataLog
						if( bOffset ){
							lCursorPos=(int)(rBox.right-((tmNew-tmRange[0])*1000+pMem->wtkNew-pMem->wtkOld)*lLen/(lDispTime*1000));							
						}else{
							lCursorPos=(int)(rBox.right-((tmNew-tmRange[0])*1000+pMem->wtkNew)*lLen/(lDispTime*1000));							
						}
					}else{
						lCursorPos = (int)(rBox.right-(tmNew-tmRange[0])*lLen/lDispTime);
					}
				}
				nIndex = 1;
			} else if(tmWk <= tmRange[0] && wtkCursor==0){
				if(pMem->nDirection == 2)
					lCursorPos = rBox.left;
				else
					lCursorPos = rBox.right;
				nIndex = 0;
			} else {
				lCursorPos = pMem->lCursorPos;
				nIndex = 2;
			}
		}
		pMem->lCursorPos = lCursorPos;
		rCursor.left=lCursorPos-5;
		rCursor.right=lCursorPos+5;
		TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rCursor, CURSOR1 ,pMem->bCursorCol); 
		pen_color(agsGS,pMem->bCursorCol);
		move_to(agsGS,lCursorPos,(short)rCursor.bottom);
		line_to(agsGS,lCursorPos,(short)rBox.bottom);
		
	}
	/* 上から下(0) or 下から上(1) */
	else {
		lLen = rBox.bottom-rBox.top;
		if(pMem->nPaused){				// 一時停止中
			// todo 2. 時間軸ｶｰｿﾙ移動改善
			tmWk = (long)(pMem->tmCursor);
			if(tmWk >= tmNew){
				if(pMem->nDirection == 1){
					if( tmNew - tmRange[0] <= 24*60*60 ){
						if( bOffset ){
							lCursorPos=(int)(rBox.top+((tmNew-tmRange[0])*1000+pMem->wtkNew-pMem->wtkOld)*lLen/(lDispTime*1000));
						}else{
							lCursorPos=(int)(rBox.top+((tmNew-tmRange[0])*1000+pMem->wtkNew)*lLen/(lDispTime*1000));
						}
					}else{
						lCursorPos = (int)(rBox.top+(tmNew-tmRange[0])*lLen/lDispTime);
					}
				}else{
					if( tmNew -tmRange[0] <= 24*60*60 ){
						if( bOffset ){
							lCursorPos = (int)(rBox.bottom-((tmNew-tmRange[0])*1000+pMem->wtkNew-pMem->wtkOld)*lLen/(lDispTime*1000));
						}else{
							lCursorPos = (int)(rBox.bottom-((tmNew-tmRange[0])*1000+pMem->wtkNew)*lLen/(lDispTime*1000));							
						}
					}else{
						lCursorPos = (int)(rBox.bottom-(tmNew-tmRange[0])*lLen/lDispTime);
					}
				}
				nIndex = 1;
			} else if(tmWk <= tmRange[0] && wtkCursor==0){
				if(pMem->nDirection == 1){
					lCursorPos = rBox.top;
				}else{
					lCursorPos = rBox.bottom;
				}
				nIndex = 0;
			} else {
				lCursorPos = pMem->lCursorPos;
				nIndex = 2;
			}
		}
		
		pMem->lCursorPos = lCursorPos;
		rCursor.bottom=lCursorPos+5;
		rCursor.top=lCursorPos-5;
		TrendDrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,agsGS, &rCursor, CURSOR2 ,pMem->bCursorCol); 
		pen_color(agsGS,pMem->bCursorCol);
		move_to(agsGS,(short)rCursor.left, lCursorPos);
		line_to(agsGS,(short)rBox.left,lCursorPos);
	}
	/*todo 5. 2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善*/
	NotificationCursorValue(
							pHandle,
							pMem,
							pItem,
							pItemR,
							tmCursor,
							wtkCursor,
							nIndex
							);
	return;
}

/* NSV6 CSV再読み込み対策 2004.06.17 start */
//////////////////////////////////////////////////////////////////////////////
/**
* データログのCSVファイル読み込み中描画処理 \n
*
* @param	void*				pHandle		I : 部品ハンドル
* @param	AGSWINDOW_SYS*		agsGS		I : 描画ハンドル
* @param	PARTS_STRUCT_RUN*	pMem		I : データログ部品情報のポインタ
* @param	RECT*				r			I : 描画矩形
*
* @return	なし
*
* @see	TrendDraw
* @todo 1.	2007.05.09 [NSV700] きれいなフォント対応 \n
*/
void DrawLoadingCSV(
					void*				pHandle,
					AGSWINDOW_SYS*		agsGS,
					PARTS_STRUCT_RUN*	pMem,
					RECT*				r )
{
	RECT rDraw;						/* 描画領域					*/
	RECT rDummy;					/* ﾀﾞﾐｰ						*/
	BYTE temp[2];					/* ﾜｰｸ						*/
	short nHeight;					/* ｢ﾌｧｲﾙ読み込み中｣の高さ	*/
	short nWidth;					/* ｢ﾌｧｲﾙ読み込み中｣の幅　	*/
	long lCenterV;					/* 部品領域の中央(縦)		*/
	long lCenterH;					/* 部品領域の中央(横)		*/
	IPSS_CAPTION	Caption = { 0 };/* ﾌｫﾝﾄ情報					*/
	TCHAR szLoad[STRING_MAX_CHAR];	/* ｢ﾌｧｲﾙ読み込み中｣			*/
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================


	if( !pHandle || !agsGS || !pMem || !r ){ return; }
	
	/* ﾌｫﾝﾄ情報設定 */
	Caption.nCaptionAttrH = CAPTION_ATTR_CENTER;
	Caption.nCaptionOfstH = 0;
	Caption.nCaptionAttrV = CAPTION_ATTR_CENTER;
	Caption.nCaptionOfstV = 0;
	Caption.font.nFontPoint = (short)0x8101;
	Caption.font.wFontStyle = FONT_STYLE_NORMAL;
#ifdef _LINUX
	_stprintf( Caption.font.szFontName, ("Standard") );
#else
	_stprintf( Caption.font.szFontName, _T("Standard") );
#endif	
	
	/* ｢ﾌｧｲﾙ読み込み中｣文字列取得 */
#ifdef _LINUX
	LoadString( 0, IDS_LOADING_CSV, szLoad, sizeof( szLoad ) );
#else
	IPSSLoadString( pHandle, IDS_LOADING_CSV, szLoad );
#endif
	
	/* 1文字の高さを求める */
	// todo 1. 
	nHeight = IPSSGetFontHeight( pHandle, &Caption, szLoad );
	nHeight *= 3;
	
	/* 1文字の幅を求め,文字列幅を計算する */
	memcpy( temp, &Caption.font.nFontPoint, 2 );
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&temp );
#endif /* CPU_BIGEND */
	temp[1] = temp[1] & 0x3f;
	nWidth = nHeight * temp[1] / ( temp[0] * 2 );
	nWidth *= _tcslen( szLoad );
	
	/* 描画範囲を計算する */
	lCenterV = r->top + ( r->bottom - r->top ) / 2;
	lCenterH = r->left + ( r->right - r->left ) / 2;
	SetRect( &rDraw, lCenterH - nWidth / 2, lCenterV - nHeight / 2, lCenterH + nWidth / 2, lCenterV + nHeight / 2 );
	if( ( rDraw.top < r->top ) || ( rDraw.bottom > r->bottom ) ){
		rDraw.top = r->top; rDraw.bottom = r->bottom;
	}
	if( ( rDraw.left < r->left ) || ( rDraw.right > r->right ) ){
		rDraw.left = r->left; rDraw.right = r->right;
	}
	
	/* 背景白で描画 */
	IPSSDrawBox( pHandle, NULL,	agsGS, &rDraw, &rDummy, IPSS_RECT1, 15,	-1, 0, -1, -1, -1 );
	/* ｢ﾌｧｲﾙ読み込み中｣描画 */
	IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rDraw, &Caption, szLoad, &pMem->nLoadFont, -1 );
	
}
/* NSV6 CSV再読み込み対策 2004.06.17 end */

//////////////////////////////////////////////////////////////////////////////
/**
* データログのメイン描画処理\n
*   NSV6:コードが長すぎるので分割\n
*        →アイコン描画、スクロールバー描画、日時描画、\n
*          グラフ描画、時間軸カーソル描画\n
*   NSV6:[追加機能]数値軸スケール指定時の数値描画(NSV6_INC2)\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:IPPIメッセージ番号
* @param	void	*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param	void	*pResult	O:処理結果･･･未使用
*
* @return	BOOL :	TRUE  = 描画処理実行\n
*					FALSE = 描画処理未実行
*
* @see	DrawParts
* @note		2004-04-06	Ver6　読み出したCSVのみ表示対応
* @todo 1. 2004.06.21 [NSv6]時間軸ｶｰｿﾙ移動改善
* @todo 2. 2008.04.18 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善 ｵﾌﾟｼｮﾝによりｺｰﾙする関数を変える
*/
BOOL DrawTrend( 
			   void*	pHandle,	//(i)部品ハンドル
			   int		wParam,		//(i)メッセージ番号
			   void*	lParam,		//(i)メッセージのパラメータ格納エリア
			   void*	pResult)	//(未使用)
{
	PARTS_STRUCT_RUN		*pMem;		/* 部品構造体 */
	PPANEL_DLOG_RUN			pDlog;		/* データログ情報 */
	PPANEL_DLOG_ITEM		pItem;		/* グループ別のファイル設定 */
	PPANEL_DLOG_ITEM_RUN	pItemR;		/* グループ別の実行時設定   */

	rect		rClip;			/* クリップサイズ */
	short		nMainColor;
	short		nULColor, nLRColor;
	short		nEdgeCol;
	RECT		rInside;
	RECT		rInside0;
	RECT		rBox;			/* グラフ表示領域 */
	RECT		rNumDisp;		/* 数値軸の数値表示領域 */
	int			IconNum;
	short		nIconCleared;	/* アイコン領域クリア有無 */

	long		lDispTime;		/* 表示時間長 */
	long		lLogTime;		/* 表示可能時間長 */
	long		lDispHead;		/* 表示先頭データのテーブルインデックス位置 */
	double		fScale;			/* 表示データ長／ログデータ長・・・ｽﾗｰﾀﾞｰﾊﾞｰの割合 */
	BOOL		bClipped;		/* 描画時のクリップ有無 */
	BOOL		bRet;
	int			m;

	BOOL			bMustCheckRing = FALSE;
	AGSWINDOW_SYS	*agsGS = NULL;		/* 描画ハンドル */


	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

TRENDDRAW_DEBUG_TRACE("\nDrawTrend: *** START *** \n");

	/* パラメータチェック ================================================= */
	if( (pHandle==NULL) || (lParam==NULL) ){
		return TRUE;
	}
	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	pMem  = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	if( (pDlog==NULL) || (pMem==NULL) ){
		return TRUE;
	}
	if( pMem->bGroupNo >= pDlog->head.lItemNum ){	/* ｸﾞﾙｰﾌﾟNoﾁｪｯｸ */
		return TRUE;	// 2000.2.17
	}

	//pItem = &pDlog->pItem[pMem->bGroupNo];
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
	if( pMem->bDispData ){
		pItemR = &pMem->pSaveData;
	}else{
		//pItemR = &pDlog->pItemR[pMem->bGroupNo];
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
	}
	if(pItem==NULL || pItemR==NULL){				/* ｸﾞﾙｰﾌﾟNo別情報のﾁｪｯｸ */
		return TRUE;
	}
	if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime)) == NULL){		// 00.7.28 bugfix  no data				//[NSV3 Porting]
		return TRUE;
	}

	/* 各間接指定アドレスのモニタ結果が無効の場合は描画を行わない ========= */
	if(pMem->nRefresh && IPSSIsNumrValid(&pMem->numrRefresh) == 0 ){
		pMem->nDrawAll = 1;		// 00.10.6 K.Konomi 強制再表示
		pMem->nChanged = 1;
		return TRUE;	//  データが無効のとき
	}
	if( IPSSIsNumrValid(&pMem->numrDispPos) == 0 ){
		pMem->nDrawAll = 1;		// 00.10.6 K.Konomi 強制再表示
		pMem->nChanged = 1;
		return TRUE;	//  データが無効のとき
	}
	if( IPSSIsNumrValid(&pMem->numrDispTime) == 0 ){
		pMem->nDrawAll = 1;		// 00.10.6 K.Konomi 強制再表示
		pMem->nChanged = 1;
		return TRUE;	//  データが無効のとき
	}
	if( IPSSIsNumrValid(&pMem->numrBackCol) == 0 ){
		pMem->nDrawAll = 1;		// 00.10.6 K.Konomi 強制再表示
		pMem->nChanged = 1;
		return TRUE;	//  データが無効のとき
	}

	// 2004-04-08	ステータスアイコン対応
	if(pMem->pOption){
#ifdef _LINUX
		//		if(pItem->nTimingInput == 1 && (pMem->pOption->nStatusIcon || pMem->nRestartIcon || pMem->nStopIcon)){
		if(pItem->nTimingInput == 1){
#else
		if(pMem->pOption->nStatusIcon){
#endif
			if (IPSSIsNumrSet(&pItemR->numrTiming)){
				short nTiming = -2;
				IPSSIsNumrData( &pItemR->numrTiming, (void*)&nTiming );
				if(nTiming != pMem->nTimingAddressData){
					
					// 2004-06-16	6195修正
					if(nTiming){	// Stop->Run
						if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME){
							pMem->DlogCsv.nDataRead = CSV_MODE_SYNC;
						}
					}else{			// Run->Stop
						
					}
					
					pMem->nTimingAddressData = nTiming;
					pMem->nDrawAll = 1;		// 00.10.6 K.Konomi 強制再表示
					pMem->nChanged = 1;
					return TRUE;
				}
			}
		}
	}

	/* 表示用の各時間情報を設定する ======================================= */
	/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
	if (IsGraph4StopLogOpt(pHandle)) {
		lDispHead = GetTrendDrawTime4StopLogOpt(pHandle, pMem, &lDispTime, &lLogTime,
										&bMustCheckRing, pItem, pItemR, pDlog->bSpuFlag);
	}
	else {
		lDispHead = GetTrendDrawTime( pHandle, pMem, &lDispTime, &lLogTime,
										&bMustCheckRing, pItem, pItemR, pDlog->bSpuFlag  );
	}
	if(lLogTime<= 0){
		fScale = 1.0;
	}else{
		fScale=(double)lDispTime/(double)lLogTime;
		if(fScale>1){ fScale=1; }
	}
	pMem->fScale = fScale;	/* 1の時はスクロールはしない */

	/* 部品の立体枠描画 =================================================== */
	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	if( agsGS == NULL ){ return TRUE; }
	pen_size(agsGS,1,1);
	SetPenDashMode(agsGS,1);
	
	if( pMem->bBackCol == 0 ){
		nMainColor = -1;		// 背景無し
	} else {
		nMainColor = pMem->nBackCol;
		if(pMem->addressBackCol.nType >= TYPE_LOCAL){
			if (IPSSIsNumrSet(&pMem->numrBackCol)){
				IPSSIsNumrData( &pMem->numrBackCol, (void*)&nMainColor );
			}
		}
	}
	if( pMem->nOutline == 0 ){ nEdgeCol = -1; }
	else					 { nEdgeCol = pMem->bOutlineCol[2]; }
	nULColor = pMem->bOutlineCol[0];
	nLRColor = pMem->bOutlineCol[1];

	IconNum= pMem->nRestartIcon + pMem->nStopIcon + pMem->nPauseIcon + pMem->nClearIcon + pMem->nLogClearIcon + pMem->nFileIcon ;
	nIconCleared = TRUE;
	/* モニタ値変更のみの場合は必要分のみ再描画 2000.07.07 */
	/* V200: ポップアップ上に置くと立体枠が表示されない  2002.01.22 木村 */
	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->bBackCol && pMem->nDrawInside && pMem->nDrawAll==0 && pMem->nDispAll == 0){
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
			NULL, &((IPPI_DRAW_PARTS*)lParam)->r,
			&rInside, IPSS_RECT1, nMainColor,	-1,
			pMem->nOutlineSize, nULColor, nLRColor, nEdgeCol);
		rect r0;
		set_rect(&r0,(short)(rInside.left),(short)(rInside.top),(short)(rInside.right+1),(short)(rInside.bottom+1));	// 00.12.13 K.Konomi 左上が1ドットよりすぎ
		if(IconNum){
			if(r0.Ymin < r0.Ymax-pMem->nIconSizeH){		// ICON areaは消さない
				r0.Ymax -= pMem->nIconSizeH;
				nIconCleared = FALSE;
			}
		}
#ifdef _LINUX
		// OFFスクリーン設定 2000.07.07
		GsLockDctx( agsGS, 1, r0.Xmin, r0.Ymin, r0.Xmax-r0.Xmin, r0.Ymax-r0.Ymin );
#endif
		draw_rect( agsGS, &r0,nMainColor , nMainColor, nMainColor, 1, agsREP );
	} else {
#ifdef _LINUX
		// OFFスクリーン設定 2000.07.07
		if(pMem->bBackCol || (pMem->bBackCol==0 && wParam ==IPPI_REFRESH_OVERLAP)){	// 00.10.30 K.Konomi条件追加
			GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
				((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
				((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
		}
#endif
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
			agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,
			&rInside, IPSS_RECT1, nMainColor,	-1,
			pMem->nOutlineSize, nULColor, nLRColor, nEdgeCol);
	}

	rInside0 = rInside;	// 2000.2.16

	/* NSV6 CSV再読み込み対策 2004.06.17 */
	/* CSVﾌｧｲﾙ読み込み中表示 */
	if( pMem->nCSVstate == CSV_LOAD_UNCOMPLETE ){
		DrawLoadingCSV( pHandle, agsGS, pMem, &rInside );
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		GsUnlockDctx( agsGS );
#endif
		return FALSE;
	}

	/* アイコン表示 ======================================================= */
	DrawTrendIcon( pHandle, lParam, agsGS, pMem, &rInside, pItemR, nIconCleared );
	
	/* スクロールバー、スライダー、カーソル移動ボタン表示 ================= */
	if (IsGraph4StopLogOpt(pHandle)) {
		bRet = DrawTrendScroll4StopLogOpt(pHandle, lParam, agsGS, pMem, &rInside, &rBox, lDispTime, lLogTime,
																		pItem, pItemR, lDispHead, bMustCheckRing);
	}
	else {
		bRet = DrawTrendScroll(pHandle, lParam, agsGS, pMem, &rInside, &rBox, lDispTime, lLogTime);
	}
	if( bRet == FALSE ){
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		GsUnlockDctx( agsGS );
#endif
		return( FALSE );	/* 表示時間長が無いので描画不要 */
	}

	/* 数値軸の値表示領域算出 ============================================= */
	CalcTrendNum( pHandle, pMem, &rNumDisp, &rBox );

	/* 日時表示 =========================================================== */
	/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
	if (IsGraph4StopLogOpt(pHandle)) {
		bRet = DrawTrendTime4StopLogOpt( pHandle, lParam, agsGS, pMem, &rBox, lDispHead, lDispTime, bMustCheckRing);
TRENDDRAW_DEBUG_TRACE("DrawTrend: call DrawTrendTime4StopLogOpt()\n");
	}
	else {
		bRet = DrawTrendTime( pHandle, lParam, agsGS, pMem, &rBox, lDispTime );
	}
	/* 数値軸の数値を表示 ================================================= */
	DrawTrendNum( pHandle, agsGS, pMem, rNumDisp, rBox );

	/* 目盛り線表示 ======================================================= */
	DrawTrendLine( pHandle, agsGS, pMem, &rBox );

	/* しきい値表示 ======================================================= */
	DrawTrendLevel( pHandle, agsGS, pMem, rBox );

	/* ＣＳＶからの読出しデータ表示 ======================================= */
	/* CSVからの読出しがある場合のみ描画を行う */
	if( pMem->DlogCsv.nDataRead ){
		/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
		if (IsGraph4StopLogOpt(pHandle)) {
			DrawCsvGraph4StopLogOpt( pHandle, agsGS, pMem, &rBox, pItem, pItemR, lDispTime );
TRENDDRAW_DEBUG_TRACE("DrawTrend: call DrawCsvGraph4StopLogOpt()\n");
		}
		else {
			DrawCsvGraph( pHandle, agsGS, pMem, &rBox, pItem, pItemR, lDispTime );
		}
	}

	/* モニタデータ有無チェック =========================================== */
	if(lDispHead == -1){
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		GsUnlockDctx( agsGS );
#endif
		return FALSE;		/* データが無いので描画不要 */
	}

	/* グラフ線表示 ======================================================= */
	/* todo 1. [NSV6]時間軸ｶｰｿﾙ移動 ======================================= */
	if(pMem->nCursor){
		int nType=0;
		/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
		long	lCurPos = 0;
		if( pMem->nCursorSearch==1 ) {		// 左移動
			/* 下から上(0) or 右から左(3) */
			if(pMem->nDirection == 0 || pMem->nDirection == 3){
				nType=1;		// 現在位置より未来に
			} else {
				nType=0;		// 現在位置より過去に
			}
			/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
			lCurPos = 0;
		} else if( pMem->nCursorSearch==2 ) {	// 右移動
			/* 下から上(0) or 右から左(3) */
			if(pMem->nDirection == 0 || pMem->nDirection == 3){
				nType=0;		// 現在位置より過去に
			} else {
				nType=1;		// 現在位置より未来に
			}
			/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
			lCurPos = 0;
		} else if( pMem->nCursorSearch==3 ){	// 指定位置移動
			/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
			nType = 2;
			lCurPos = pMem->lCursorPos;
		} else if( pMem->nCursorSearch==4 ){	// 表示更新で移動
			/* 下から上(0) or 右から左(3) */
			if(pMem->nDirection == 0 || pMem->nDirection == 3){
				nType=4;		// 現在位置より未来に
			} else {
				nType=3;		// 現在位置より過去に
			}
			/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
			lCurPos = 0;
			///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
		}else if( pMem->nCursorSearch == 5 ){
			nType=5;
			/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
			lCurPos = pMem->lScrollValue;
		}else if( pMem->nCursorSearch == 6 ){
			nType=6;
			/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
			lCurPos = pMem->lScrollValue;
		}
		/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
		if (0 < pMem->nCursorSearch) {
			if (IsGraph4StopLogOpt(pHandle)) {
				GetTrendCursorScroll4StopLogOpt(pHandle, pMem, &rBox, nType, lCurPos);
TRENDDRAW_DEBUG_TRACE("DrawTrend: call GetTrendCursorScroll4StopLogOpt()\n");
			}
			else {
				TrendCursorScroll(pHandle, pMem, &rBox, nType, lCurPos);
			}
		}
		pMem->nCursorSearch=0;
	}

	// 2004-04-06	Ver6　読み出したCSVのみ表示対応
	if( pMem->DlogCsv.nDataRead != CSV_MODE_TIME){
		/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
		if (IsGraph4StopLogOpt(pHandle)) {
			DrawTrendGraph4StopLogOpt( pHandle, agsGS, pMem, &rBox, 
						pItem, pItemR, lDispHead, lDispTime, bMustCheckRing );
TRENDDRAW_DEBUG_TRACE("DrawTrend: call DrawTrendGraph4StopLogOpt()\n");
		}
		else {
			DrawTrendGraph( pHandle, agsGS, pMem, &rBox, 
						pItem, pItemR, lDispHead, lDispTime, bMustCheckRing );
		}
	}

	/* 内側の周辺枠を再描画する(ボタン等を描いているうちに消すことがあるから) */
	if(nEdgeCol != -1){		// 00.12.13 K.Konomi 周辺の枠線を描きなおす
		rect r1;
		r1.Xmin = (short)rInside0.left;
		r1.Xmax = (short)rInside0.right;
		r1.Ymin = (short)rInside0.top;
		r1.Ymax = (short)rInside0.bottom;
		draw_rect(agsGS,&r1,nEdgeCol,0,0,-1,agsREP);
	}

	/* 時間軸カーソルの線表示 ============================================= */
	if(pMem->nCursor){
		bClipped = IPSSStartClip(pHandle,agsGS,&rInside0,&rClip);	// 00.11.15 時間軸用にクリップ
		/*todo 2. [NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善*/
		if (IsGraph4StopLogOpt(pHandle)) {
			DrawTrendCursor4StopLogOpt(	pHandle, lParam, agsGS, pMem, &rBox,
										pItem, pItemR, lDispHead, lDispTime, bMustCheckRing);
TRENDDRAW_DEBUG_TRACE("DrawTrend: call DrawTrendCursor4StopLogOpt()\n");
		}
		else {
			DrawTrendCursor( pHandle, lParam, agsGS, pMem, &rBox,
							 pItem, pItemR, lDispTime);
		}
		if(bClipped){		// 2000.7.6
			clip_rect(agsGS,&rClip);
		}
	}

#ifdef _LINUX	// 00.10.30 K.Konomi Clipを戻してVRAMへ転送する
	// lock-unlockは部品単位で行う 2000.07.05
	GsUnlockDctx( agsGS );
#endif
	return FALSE;
}
