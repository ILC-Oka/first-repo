// @(h) TrendDraw.cpp
//		データログ部品の描画共通処理

/*
	データログ（トレンドグラフ）部品表示関数群
*/
#include "partscommoninclude.h"
#include "StructDataLog.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif


///#define	TRENDDRAW_DEBUG_PRINT			1		///< デバッグ用出力用

inline void noFunc_GetTrendCursorScroll4StopLogOpt(...){}

#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_GetTrendCursorScroll4StopLogOpt
#endif

BOOL GetCursorPoint(
	void				*pHandle,
	PARTS_STRUCT_RUN	*pMem,
	RECT				*prBox,
	PPANEL_DLOG_ITEM		pItem,
	PPANEL_DLOG_ITEM_RUN	pItemR,
	long				lDispTime,
	time_t				tmCursor,
	WORD				wtkCursor,
	long				lDispHead,
	point				*pt);

//////////////////////////////////////////////////////////////////////////////
/**
* データログの時間軸カーソル操作処理 \n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	int					nType		I:スクロール操作（０：現在より過去に移動／１：現在より未来に移動／２：指定位置）
* @param	long				lPos		I:タッチ位置
* @param	bool				bSPU		I:SPUフラグ
*
* @return	BOOL TRUE:移動可能 / FALSE:移動なし
*
* @see	TrendDraw
* @note 2004.06.21 [NSV6]時間軸ｶｰｿﾙ操作時、ﾛｷﾞﾝｸﾞ値がある場所に移動するように改善するため新規作\n
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
BOOL GetTrendCursorScroll4StopLogOpt(
	void				*pHandle,
	PARTS_STRUCT_RUN	*pMem,
	RECT				*prBox,
	int					nType,
	long				lPos)
{
	/* パラメータチェック */
	if( (pHandle==NULL) || (pMem==NULL) ){
		return (FALSE);
	}

	int			i,j,k;			/* カウンタ（ログデータ数） */
	int			lMax;			/* ログデータ数 */

	PPANEL_DLOG_RUN			pDlog;		/* データログ情報 */
	PPANEL_DLOG_ITEM		pItem;		/* グループ別のファイル設定 */
	PPANEL_DLOG_ITEM_RUN	pItemR;		/* グループ別の実行時設定   */

	BOOL		bMustCheckRing = FALSE;
	long		lDispTime;		/* 表示時間長 */
	long		lLogTime;		/* 表示可能時間長 */
	long		lDispHead;		/* 表示先頭データのテーブルインデックス位置 */
	long		lCursor=-1;		/* カーソル位置のテーブルインデックス位置 */
	long		lCursorPos;		/* ワーク用カーソル位置 */
	long		lCursorHead;	/* ワーク用カーソル位置のテーブルインデックス位置　*/
	time_t		tmCursor;			/* ｶｰｿﾙ位置の時間保持 */
	WORD		wtkCursor;			/* ｶｰｿﾙ位置のﾃｨｯｸ保持 */
	BOOL		bRing=FALSE;	// 表示ﾘﾝｸﾞﾌﾗｸﾞ

	time_t		tmOffset = 0;		/*ｶｰｿﾙ位置のｵﾌｾｯﾄ時間*/
	time_t		tmOffDateTime = 0;	/*ｶｰｿﾙ位置のｵﾌｾｯﾄ日時*/

	point		ptMin,ptMax;		/* グラフ描画ポイント */

	WORD		wDivision = 0;		/*表示点数*/

#ifdef TRENDDRAW_DEBUG_PRINT
SYSTEMTIME	stTM = {0};
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/

	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	if( (pDlog==NULL) ){
		return (FALSE);
	}
	if( pMem->bGroupNo >= pDlog->head.lItemNum ){	/* ｸﾞﾙｰﾌﾟNoﾁｪｯｸ */
		return (FALSE);
	}

	//pItem = &pDlog->pItem[pMem->bGroupNo];
//=================================================================================
//  [NSV3 Porting] : address fetching from datalog shared memory
//=================================================================================
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
	if( pMem->bDispData ){
		pItemR = &pMem->pSaveData;
	}else{
		//pItemR = &pDlog->pItemR[pMem->bGroupNo];
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
	}
	if(pItem==NULL || pItemR==NULL){				/* ｸﾞﾙｰﾌﾟNo別情報のﾁｪｯｸ */
		return (FALSE);
	}
	if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime)) == NULL){	//[NSV3 Porting]
		return (FALSE);
	}

	/* 表示用の各時間情報を設定する ======================================= */
	lDispHead = GetTrendDrawTime4StopLogOpt( pHandle, pMem, &lDispTime, &lLogTime,
									&bMustCheckRing, pItem, pItemR, pDlog->bSpuFlag  );
	if (0 > lDispHead) {
		/*CSVのみ、またはﾃﾞｰﾀなしの場合は終了*/
		return(FALSE);
	}
	/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合表示点数分から探す)
	if(pItemR->nRinged) bMustCheckRing=TRUE;
	lMax = (bMustCheckRing)? lDispTime:pItemR->lHead+1;
	/*時間軸ｽｹｰﾙから点数を取得する*/
	wDivision = GetTimeAxisScaleDivision(pItem, pItemR, lDispTime);
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: *** START *** ---> nType[%d] lPos[%d] wDivision[%d]\n", nType, lPos, wDivision);
	/*移動処理実行*/
	if ( nType == 0 || nType == 3 ) {
		// 現在より前に移動
		lCursor=-1;
		lCursorHead = pMem->lCursorHead;
		if( nType == 0 ) { lCursorHead--; }
		/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合最初から探す)
		/// 表示時間軸スケール分ループし、ﾘﾝｸﾞしている場合はいろいろ考慮する
		if( lDispHead==pMem->lCursorHead ) {
			return (FALSE);	// 表示最古で止める
		}
		/*現在ｶｰｿﾙ位置ﾁｪｯｸ*/
		if (pMem->tmCursor < pMem->tmDataOld) {
			pMem->lCursorHead = lDispHead;
		    pMem->tmCursor = pMem->tmDispOld;
		}
		/*移動先ﾁｪｯｸ*/
		for (i = lCursorHead, j = 0; j < lMax; i--, j++) {
			if (!bMustCheckRing && i < lDispHead) {
				return (FALSE);			// 表示最古で止める
			}
			else {
				if (lDispHead <= i && i < pItem->lDispCnt) {
					if (lDispHead > i) {// 表示最古からﾛｸﾞ点数までの間中
						return (FALSE);	// 表示最古で止める
					}
				}
				else {				// 0～最新HEAD間
					if (i < 0) {	// 表示最古からﾛｸﾞ点数までの間中
						i = (pItem->lDispCnt - 1);	// 最終ﾛｸﾞから検索開始
					}
				}
			}
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (IsMarkLogData(pItemR, (long)(i * pItem->nNum))) {
				/*停止中ﾃﾞｰﾀなので無視する*/
				continue;
			}
			//=================================================================================
			//  [NSV3 Porting] : address fetching from datalog shared memory
			//=================================================================================
			tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];		//[NSV3 Porting] porting related to DataLog
	        if( (pItemR->offsetwTick) ) {									//[NSV3 Porting] porting related to DataLog
				wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];
	        } else  {
				wtkCursor = 0;
	        }
			/*表示最古位置からのｵﾌｾｯﾄ時間取得*/
			GetOffsetDateTime(
								bMustCheckRing,
								pItem,
								pItemR,
								lDispHead,
								(long)i,
								lDispTime,
								(long)wDivision,
								&tmOffset
								);
			/*表示最古位置からのｵﾌｾｯﾄ日時取得*/
			tmOffDateTime =  pMem->tmDispOld + tmOffset;
			/*ｵﾌｾｯﾄ日時で座標取得*/
			if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
							lDispTime, tmOffDateTime,	wtkCursor,
								i,&ptMin) ) {
				pMem->lCursorHead=lCursor=i;
		        if( ((pItemR->offsetwTick)) ) {				//[NSV3 Porting] porting related to DataLog
			        pMem->tmCursor = tmCursor;
			        pMem->wtkCursor = wtkCursor;
		        } else  {
					pMem->tmCursor = tmCursor;
		        }
				pMem->tmOffset = tmOffset;
		        break;
			}
		}
	} else if( nType == 1 || nType == 4 ) {
		// 現在より後に移動
		lCursor=-1;
		lCursorHead = pMem->lCursorHead;
		if( nType == 1 ) { lCursorHead++; }
		/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合最初から探す)
		/// 表示時間軸スケール分ループし、ﾘﾝｸﾞしている場合はいろいろ考慮する
		if( pMem->lCursorHead<=pItemR->lHead ) {
			bRing=TRUE;
		}
		/*現在ｶｰｿﾙ位置ﾁｪｯｸ*/
		if (pMem->tmCursor < pMem->tmDataOld) {
			pMem->lCursorHead = lDispHead;
		    pMem->tmCursor = pMem->tmDispOld;
		}
		for (i = lCursorHead, j = 0; j < lMax; i++, j++) {
			if( !bMustCheckRing && i>=lMax ) {
				return (FALSE);			// 表示最新で止める
			} else {
				if( i==pItem->lDispCnt ) {
					i=0;				// 最終ﾛｸﾞを越えたら０から
					bRing=TRUE;
				} else {				// 0～最新HEAD間
					if( bRing && i>pItemR->lHead ) {			// 表示最古からﾛｸﾞ点数までの間中
						return (FALSE);	// 表示最新で止める
					}
				}
			}
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (IsMarkLogData(pItemR, (long)(i * pItem->nNum))) {
				/*停止中ﾃﾞｰﾀなので無視する*/
				continue;
			}
			//=================================================================================
			//  [NSV3 Porting] : address fetching from datalog shared memory
			//=================================================================================
			tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];		//[NSV3 Porting] porting related to DataLog
			if( ((pItemR->offsetwTick)) ) {									//[NSV3 Porting] porting related to DataLog
				wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];
			} else  {
				wtkCursor=0;
			}
			/*表示最古位置からのｵﾌｾｯﾄ時間取得*/
			GetOffsetDateTime(
								bMustCheckRing,
								pItem,
								pItemR,
								lDispHead,
								(long)i,
								lDispTime,
								(long)wDivision,
								&tmOffset
								);
			/*表示最古位置からのｵﾌｾｯﾄ日時取得*/
			tmOffDateTime =  pMem->tmDispOld + tmOffset;
			/*ｵﾌｾｯﾄ日時で座標取得*/
			if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
								lDispTime, tmOffDateTime,	wtkCursor,
								i,&ptMin) ) {
				pMem->lCursorHead = lCursor= i;
				if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] porting related to DataLog
					pMem->tmCursor = tmCursor;
					pMem->wtkCursor = wtkCursor;
				} else  {
					pMem->tmCursor = tmCursor;
				}
				pMem->tmOffset = tmOffset;
				break;
			}
		}
	} else if( nType == 2 ) {
		// 指定位置に移動
		lCursor=-1;
		lCursorPos = pMem->lwkCursorPos;
		lCursorHead = pMem->lCursorHead;
		tmCursor = pMem->tmCursor;
		if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] porting related to DataLog
			wtkCursor = pMem->wtkCursor;
		}
		/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合最初から探す)
		/// 表示時間軸スケール分ループし、ﾘﾝｸﾞしている場合はいろいろ考慮する
		lMax = (bMustCheckRing)? pItem->lDispCnt:pItemR->lHead+1;
		/*現在ｶｰｿﾙ位置ﾁｪｯｸ*/
		if (pMem->tmCursor < pMem->tmDataOld) {
			pMem->lCursorHead = lDispHead;
		    pMem->tmCursor = pMem->tmDispOld;
		}
		for (i = lDispHead, j = 0; j < lMax; i++, j++) {
			if( !bMustCheckRing ) {
				if(i>=lMax ) {
					break;			// 表示最新で止める
				}
			} else {
				if( i==pItem->lDispCnt ) {
					i=0;				// 最終ﾛｸﾞを越えたら０から
					bRing=TRUE;
				} else {				// 0～最新HEAD間
					if( bRing && i>pItemR->lHead ) {			// 表示最古からﾛｸﾞ点数までの間中
						break;			// 表示最新で止める
					}
				}
			}
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (IsMarkLogData(pItemR, (long)(i * pItem->nNum))) {
				/*停止中ﾃﾞｰﾀなので無視する*/
				continue;
			}
			/*表示最古位置からのｵﾌｾｯﾄ時間取得*/
			GetOffsetDateTime(
								bMustCheckRing,
								pItem,
								pItemR,
								lDispHead,
								(long)i,
								lDispTime,
								(long)wDivision,
								&tmOffset
								);
			/*表示最古位置からのｵﾌｾｯﾄ日時取得*/
			tmOffDateTime =  pMem->tmDispOld + tmOffset;
			/*ｵﾌｾｯﾄ日時で座標取得*/
			//=================================================================================
			//  [NSV3 Porting] : address fetching from datalog shared memory
			//=================================================================================
			if( !GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
								lDispTime, 
								tmOffDateTime,	( (pItemR->offsetwTick) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] : 0,	//[NSV3 Porting] porting related to DataLog
								i,&ptMin) ) {
				continue;
			} 
			// 最終ﾃﾞｰﾀの情報保持
			if(pMem->nDirection < 2){		// D to U or U to D
				lCursorPos = ptMin.Y;
			} else {						// L to R or R to L
				lCursorPos = ptMin.X;
			}
			lCursorHead=i;
			tmCursor = pMem->tmCursor;
			if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] porting related to DataLog
				wtkCursor = pMem->wtkCursor;
			}
			if( pMem->nDirection == 0 || pMem->nDirection == 3 ) {	// D to U or R to L
				if( pMem->lCursorPos > lCursorPos ) {	// 先頭より大きい位置なら先頭に移動
					break;
				}
			} else {									// U to D or L to R
				if( pMem->lCursorPos < lCursorPos ) {	// 先頭より小さい位置なら先頭に移動
					break;
				}
			}
			if( bMustCheckRing && (i+1)>=lMax ) {
				k=0;				// 最終ﾛｸﾞを越えたら０から
			} else {
				k=i+1;
			}
			if( k < lMax ) {
				/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
				if (IsMarkLogData(pItemR, (long)(k * pItem->nNum))) {
					/*停止中ﾃﾞｰﾀなので無視する*/
					continue;
				}
				/*表示最古位置からのｵﾌｾｯﾄ時間取得*/
				GetOffsetDateTime(
									bMustCheckRing,
									pItem,
									pItemR,
									lDispHead,
									(long)k,
									lDispTime,
									(long)wDivision,
									&tmOffset
									);
				/*表示最古位置からのｵﾌｾｯﾄ日時取得*/
				tmOffDateTime =  pMem->tmDispOld + tmOffset;
				/*ｵﾌｾｯﾄ日時で座標取得*/
				//=================================================================================
				//  [NSV3 Porting] : address fetching from datalog shared memory
				//=================================================================================
				if( !GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
									lDispTime, 
									tmOffDateTime,	( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[k] : 0,			//[NSV3 Porting] porting related to DataLog
									k,&ptMax) ) {
					continue;
				}
				if(pMem->nDirection < 2){
					if(pMem->nDirection == 1){		// U to D
						if( (ptMax.Y >= lPos) && (lPos >= ptMin.Y) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];				//[NSV3 Porting]
							pMem->tmOffset = tmOffset;
							if( ((pItemR->offsetwTick)) ) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] porting related to DataLog
							break;
						}
					} else {						// D to U
						if( (ptMin.Y >= lPos) && (lPos >= ptMax.Y) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];				//[NSV3 Porting]
							pMem->tmOffset = tmOffset;
							if( ((pItemR->offsetwTick)) ) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] porting related to DataLog
							break;
						}
					}
				} else {
					if(pMem->nDirection == 2){		// L to R
						if( (ptMax.X >= lPos) && (lPos >= ptMin.X) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];			//[NSV3 Porting]
							pMem->tmOffset = tmOffset;
							if( ((pItemR->offsetwTick)) ) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] porting related to DataLog
							break;
						}
					} else {						// R to L
						if( (ptMin.X >= lPos) && (lPos >= ptMax.X) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];			//[NSV3 Porting]
							pMem->tmOffset = tmOffset;
							if( (pItemR->offsetwTick)) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] porting related to DataLog
							break;
						}
					}
				}
			}
		}
		if( lCursor < 0 ) {
			pMem->lCursorPos=lCursorPos;
			pMem->lCursorHead=lCursorHead;
			pMem->tmCursor=tmCursor;
			if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] porting related to DataLog
				pMem->wtkCursor=wtkCursor;
			}
		}
	///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24	
	}else if ( nType == 5 ){		///前ｽｸﾛｰﾙ
		///ｽｸﾛｰﾙ前のｶｰｿﾙ位置保持用
		long	lCursorHeadOrg;
		time_t	tmCursorOrg;
		WORD	wtkCursorOrg;
		///ｽｸﾛｰﾙ後のｶｰｿﾙ位置検索用
		long	lCursorHead;
		time_t	tmCursorScroll;		

		lCursorHeadOrg	= pMem->lCursorHead;
		tmCursorOrg		= pMem->tmCursor;
		wtkCursorOrg	= pMem->wtkCursor;

		lCursorHead		= pMem->lCursorHead;
		tmCursorScroll	= pMem->tmCursor - lPos;		///ｽｸﾛｰﾙ時間分ずらす
#ifdef TRENDDRAW_DEBUG_PRINT
IPSSTimeToSystemTime(&tmCursorOrg, &stTM);
TRENDDRAW_DEBUG_TRACE(
					  "GetTrendCursorScroll4StopLogOpt: Before lCursorHead[%d] tmCursor[%04d/%02d/%02d %02d:%02d:%02d]\n",
					lCursorHead, stTM.wYear, stTM.wMonth, stTM.wDay, stTM.wHour, stTM.wMinute, stTM.wSecond
					);
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/

		/*現在ｶｰｿﾙ位置ﾁｪｯｸ*/
		if (pMem->tmCursor < pMem->tmDataOld) {
			pMem->lCursorHead = lDispHead;
		    pMem->tmCursor = pMem->tmDispOld;
			/*各変数取り直し*/
			lCursorHeadOrg	= pMem->lCursorHead;
			tmCursorOrg		= pMem->tmCursor;
			wtkCursorOrg	= pMem->wtkCursor;
			lCursorHead		= pMem->lCursorHead;
			tmCursorScroll	= pMem->tmCursor - lPos;		///ｽｸﾛｰﾙ時間分ずらす
		}
		else {
			/*ｽｸﾛｰﾙ前のｶｰｿﾙ位置から順に指定有効点数分のｽｸﾛｰﾙ後の位置を取得する*/
			if (0 == lPos) {
				/*移動量なしの場合、前のｵﾌｾｯﾄから表示最古位置からのｶｰｿﾙ位置取得*/
				long	lOffset = (long)(pMem->tmOffset / (lDispTime / (long)wDivision));
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: lOffset[%d] pMem->tmOffset[%d] lDispTime[%d] wDivision[%d]\n", lOffset, pMem->tmOffset, lDispTime, wDivision);
				if (!GetEffectiveLogDataPosUpper((lDispHead + 1), lOffset, pMem->lPausePos, pItem, pItemR, &lCursorHead)) {
					if (0 > lCursorHead) {
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: *** END-1   *** ---> GetEffectiveLogDataPos() error!!\n");
						/*見つからなければｴﾗｰとして処理しない*/
						return FALSE;	// 表示最新で止める
					}
				}
			}
			else {
				if (!GetEffectiveLogDataPos((pMem->lCursorHead - 1), (WORD)lPos, pItem, pItemR, &lCursorHead)) {
					if (0 > lCursorHead) {
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: *** END-2   *** ---> GetEffectiveLogDataPos() error!!\n");
						/*見つからなければｴﾗｰとして処理しない*/
						return FALSE;	// 表示最新で止める
					}
				}
			}
		}
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: lPos[%d] lCursorHead[%d] lDispHead[%d]\n", lPos, lCursorHead, lDispHead);
		/*ｶｰｿﾙ位置が確定したので有効かどうかﾁｪｯｸ*/
//=================================================================================
//  [NSV3 Porting] : address fetching from datalog shared memory
//=================================================================================
		pMem->lCursorHead = lCursor = lCursorHead;
		if (((pItemR->offsetwTick))) {				//[NSV3 Porting] porting related to DataLog
			pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];		//[NSV3 Porting]
			pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lCursorHead];		//[NSV3 Porting]
		}
		else {
			pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];			//[NSV3 Porting]
			pMem->wtkCursor = 0;
		}
		/*表示最古位置からのｵﾌｾｯﾄ時間取得*/
		GetOffsetDateTime(
							bMustCheckRing,
							pItem,
							pItemR,
							lDispHead,
							(long)lCursorHead,
							lDispTime,
							(long)wDivision,
							&tmOffset
							);
		/*表示最古位置からのｵﾌｾｯﾄ日時取得*/
		tmOffDateTime =  pMem->tmDispOld + tmOffset;
		///有効ﾃﾞｰﾀの場合ｶｰｿﾙを移動する
		if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
							lDispTime, tmOffDateTime, pMem->wtkCursor,
							pMem->lCursorHead,&ptMin ) ) {
			pMem->tmOffset = tmOffset;
		///無効ﾃﾞｰﾀの場合,次のﾃﾞｰﾀ位置にｶｰｿﾙを移動する
		}
		else {
			if (GetTrendCursorScroll4StopLogOpt(pHandle, pMem, prBox, 1, 0)) {
				return TRUE;
			}
			else {
				///ｶｰｿﾙを移動できるところがないため,ｶｰｿﾙ位置情報を元に戻す
				pMem->lCursorHead	= lCursorHeadOrg;
				pMem->tmCursor		= tmCursorOrg;
				pMem->wtkCursor		= wtkCursorOrg;
				return FALSE;
			}
		}
#ifdef TRENDDRAW_DEBUG_PRINT
IPSSTimeToSystemTime(&pMem->tmCursor, &stTM);
TRENDDRAW_DEBUG_TRACE(
					  "GetTrendCursorScroll4StopLogOpt: After  lCursorHead[%d] tmCursor[%04d/%02d/%02d %02d:%02d:%02d]\n",
					lCursorHead, stTM.wYear, stTM.wMonth, stTM.wDay, stTM.wHour, stTM.wMinute, stTM.wSecond
					);
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
	///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24	
	}else if ( nType == 6 ){		///後ｽｸﾛｰﾙ
		///ｽｸﾛｰﾙ前のｶｰｿﾙ位置保持用
		long	lCursorHeadOrg;
		time_t	tmCursorOrg;
		WORD	wtkCursorOrg;
		///ｽｸﾛｰﾙ後のｶｰｿﾙ位置検索用
		long	lCursorHead;
		long	lSearchEnd = 0;
		time_t	tmCursorScroll;

		/*現在ｶｰｿﾙ位置ﾁｪｯｸ*/
		if (pMem->tmCursor < pMem->tmDataOld) {
			pMem->lCursorHead = lDispHead;
		    pMem->tmCursor = pMem->tmDispOld;
		}

		lCursorHeadOrg	= pMem->lCursorHead;
		tmCursorOrg		= pMem->tmCursor;
		wtkCursorOrg	= pMem->wtkCursor;

		lCursorHead		= pMem->lCursorHead;
		tmCursorScroll	= pMem->tmCursor + lPos;		///ｽｸﾛｰﾙ時間分ずらす

		/*検索終了位置を取得*/
		if (pMem->nPaused) {
			/*ﾎﾟｰｽﾞ中はﾎﾟｰｽﾞ位置*/
			lSearchEnd = pMem->lPausePos;
		}
		else {
			/*更新中なら最新ﾛｸﾞ位置*/
			lSearchEnd = pItemR->lHead;
		}
		/*現在ｶｰｿﾙ位置ﾁｪｯｸ*/
		if (pMem->tmCursor < pMem->tmDataOld) {
			pMem->lCursorHead = lDispHead;
		    pMem->tmCursor = pMem->tmDispOld;
			/*各変数取り直し*/
			lCursorHeadOrg	= pMem->lCursorHead;
			tmCursorOrg		= pMem->tmCursor;
			wtkCursorOrg	= pMem->wtkCursor;
			lCursorHead		= pMem->lCursorHead;
			tmCursorScroll	= pMem->tmCursor - lPos;		///ｽｸﾛｰﾙ時間分ずらす
		}
		else {
			/*ｽｸﾛｰﾙ前のｶｰｿﾙ位置から順に指定有効点数分のｽｸﾛｰﾙ後の位置を取得する*/
			if (0 == lPos) {
				/*移動量なしの場合、前のｵﾌｾｯﾄから表示最古位置からのｶｰｿﾙ位置取得*/
				long	lOffset = (long)(pMem->tmOffset / (lDispTime / (long)wDivision));
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: lOffset[%d] pMem->tmOffset[%d] lDispTime[%d] wDivision[%d]\n", lOffset, pMem->tmOffset, lDispTime, wDivision);
				if (!GetEffectiveLogDataPosUpper((lDispHead + 1), lOffset, pMem->lPausePos, pItem, pItemR, &lCursorHead)) {
					if (0 > lCursorHead) {
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: *** END-1   *** ---> GetEffectiveLogDataPos() error!!\n");
						/*見つからなければｴﾗｰとして処理しない*/
						return FALSE;	// 表示最新で止める
					}
				}
			}
			else {
				/*ｽｸﾛｰﾙ前のｶｰｿﾙ位置から順に指定有効点数分のｽｸﾛｰﾙ後の位置を取得する*/
				if (!GetEffectiveLogDataPosUpper((pMem->lCursorHead + 1), (WORD)lPos, lSearchEnd, pItem, pItemR, &lCursorHead)) {
					if (0 > lCursorHead) {
						/*見つからなければｴﾗｰとして処理しない*/
						return FALSE;	// 表示最新で止める
					}
				}
			}
		}
		/*ｶｰｿﾙ位置が確定したので有効かどうかﾁｪｯｸ*/
		pMem->lCursorHead = lCursor = lCursorHead;
		//=================================================================================
		//  [NSV3 Porting] : address fetching from datalog shared memory
		//=================================================================================
		if( ((pItemR->offsetwTick)) ){			//[NSV3 Porting] porting related to DataLog
			pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];			//[NSV3 Porting]
			pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lCursorHead];			//[NSV3 Porting]
		}else{
			pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];			//[NSV3 Porting]
			pMem->wtkCursor = 0;
		}
		/*表示最古位置からのｵﾌｾｯﾄ時間取得*/
		GetOffsetDateTime(
							bMustCheckRing,
							pItem,
							pItemR,
							lDispHead,
							(long)lCursorHead,
							lDispTime,
							(long)wDivision,
							&tmOffset
							);
		/*表示最古位置からのｵﾌｾｯﾄ日時取得*/
		tmOffDateTime =  pMem->tmDispOld + tmOffset;
		///有効ﾃﾞｰﾀの場合,このﾃﾞｰﾀ位置にｶｰｿﾙを移動する
		if (GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
							lDispTime, tmOffDateTime, pMem->wtkCursor,
							pMem->lCursorHead,&ptMin ) ) {
			pMem->tmOffset = tmOffset;
		///無効ﾃﾞｰﾀの場合,前のﾃﾞｰﾀ位置にｶｰｿﾙを移動する
		}
		else {					
			if (GetTrendCursorScroll4StopLogOpt(pHandle, pMem, prBox, 0, 0)) {
				return TRUE;
			}
			else {
				///ｶｰｿﾙを移動できるところがないため,ｶｰｿﾙ位置情報を元に戻す
				pMem->lCursorHead	= lCursorHeadOrg;
				pMem->tmCursor		= tmCursorOrg;
				pMem->wtkCursor		= wtkCursorOrg;
				return FALSE;
			}
		}
	}
	if( lCursor < 0 ) {
		return (FALSE);
	}
	if(pMem->nDirection < 2){		// D to U or U to D
		pMem->lCursorPos = ptMin.Y;
	} else {						// L to R or R to L
		pMem->lCursorPos = ptMin.X;
	}
TRENDDRAW_DEBUG_TRACE("GetTrendCursorScroll4StopLogOpt: *** END   *** ---> pMem->lCursorPos[%d]\n", pMem->lCursorPos);
	return (TRUE);
}
