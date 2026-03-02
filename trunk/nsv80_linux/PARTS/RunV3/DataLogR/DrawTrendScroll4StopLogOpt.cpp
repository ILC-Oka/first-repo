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

inline void noFunc_DrawTrendScroll4StopLogOpt(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_DrawTrendScroll4StopLogOpt
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* ﾛｸﾞ先頭判断処理 \n
*
* @param	PPANEL_DLOG_ITEM		pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	long					lLog		I:ﾛｸﾞ位置
*
* @return	BOOL	TRUE:先頭ﾃﾞｰﾀ / FALSE:先頭ﾃﾞｰﾀではない
*
* @see	DrawTrendScroll4StopLogOpt
* @note 2008.05.26 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
static	BOOL	IsStartLogData(
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long					lLog
								)
{
	long		lSearch = 0;
	long		lStart = 0;
	/*指定位置ﾁｪｯｸ*/
	if (lLog >= pItem->lDispCnt) {
		if (pItemR->nRinged) {
			lSearch = 0;
		}
		else {
			return(FALSE);
		}
	}
	else if (lLog < 0) {
		if (pItemR->nRinged) {
			lSearch = pItem->lDispCnt - 1;
		}
		else {
			return(FALSE);
		}
	}
	else {
		lSearch = lLog;
	}
	/*ﾛｸﾞ開始位置ﾁｪｯｸ*/
	if (pItemR->nRinged) {
		lStart = pItemR->lHead + 1;
		if (lStart >= pItem->lDispCnt) {
			lStart = 0;
		}
	}
	else {
		lStart = 0;
	}
TRENDDRAW_DEBUG_TRACE("IsStartLogData: lSearch[%d] lStart[%d] ---> lLog[%d] pItem->lDispCnt[%d]\n", lSearch, lStart, lLog, pItem->lDispCnt);
	/*ﾛｸﾞ位置ﾁｪｯｸ*/
	if (lSearch == lStart) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログのスクロールバー描画処理  (NSV6でDrawTrendから分割)\n
* スクロールボタン、スクロールバー、時間軸カーソル移動ボタンを描画する\n
*
* @param	void				*pHandle		I:部品ハンドル
* @param	void				*lParam			I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param	AGSWINDOW_SYS		*agsGS			I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem			I:データログ部品情報のポインタ
* @param	RECT				*prInside		I/O:グラフ描画領域
* @param	RECT				*prBox			I/O:グラフ描画領域(スクロールバー描画後)
* @param	long				plDispTime		I:時間軸スケール
* @param	long				plLogTime		I:ログ時間
* @param	PPANEL_DLOG_ITEM	pItem			I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	long				lDispHead		I表示データ先頭
* @param	BOOL				bMustCheckRing	I:TRUE=表示データ範囲がリング状態
*
* @return	BOOL :	TURE  : データロググラフ表示必要
*					FALSE : データロググラフ表示不要
*
* @see	TrendDraw
*/
BOOL DrawTrendScroll4StopLogOpt(
								void					*pHandle,
								void					*lParam,
								AGSWINDOW_SYS			*agsGS,
								PARTS_STRUCT_RUN		*pMem,
								RECT					*prInside,
								RECT					*prBox,
								long					lDispTime,
								long					lLogTime,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long					lDispHead,
								BOOL					bMustCheckRing
								)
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
	time_t		tmOld;			/* 表示最古日時           */
	time_t		tmOld0;			/* 表示可能最古データ日時 */
	double		fScale;			/* 表示データ長／ログデータ長・・・ｽﾗｰﾀﾞｰﾊﾞｰの割合 */
	long		lTimeLen;

	WORD		wDivision = 0, wDrwDiv = 0;	/*表示点数*/
	long		lCount = 0,		/*有効点数*/
				lSamp = 0,		/*ｻﾝﾌﾟﾘﾝｸﾞ周期*/
				lHeadTemp = 0,
				lDispNow = 0;	/*表示最新ﾛｸﾞ位置*/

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
	tmOld     = pMem->tmDispOld;
	tmOld0    = pMem->tmDataOld;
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
#ifdef BASE_DATA_COUNT
	/*時間軸ｽｹｰﾙから点数を取得する*/
	wDivision = GetTimeAxisScaleDivision(pItem, pItemR, lDispTime);
	/***************************************/
	/*表示最新位置からﾛｸﾞ最新位置の距離取得*/
	/***************************************/
	if (pMem->DlogCsv.nDataRead == CSV_MODE_TIME || pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME) {
		/*今の表示最新ﾛｸﾞ位置取得*/
		if (!GetLogDataPosByDateTimeFromCsv((pMem->DlogCsv.lLogCnt - 1), pMem->tmDispNew, &pMem->DlogCsv, &lDispNow)) {
			/*見つからなければ最新表示中として扱う*/
			lTimeLen = 0;
		}
		else {
			/*表示最新ﾛｸﾞから最新ﾛｸﾞ位置までの有効点数取得*/
			if (lDispNow == (pMem->DlogCsv.lLogCnt - 1)) {
				/*最新表示*/
				lCount = 0;
			}
			else {
				lCount = GetEffectiveLogDataCountFromCsv(&pMem->DlogCsv, (lDispNow + 1), (pMem->DlogCsv.lLogCnt - 1));
			}
			/*ｻﾝﾌﾟﾘﾝｸﾞ周期取得*/
			lSamp = GetLogSamplingTime(pItem, pItemR);
			/*最新ﾛｸﾞ位置から表示最新ﾛｸﾞ位置までの時間取得*/
			lTimeLen = lCount * lSamp;
		}
	}
	else {
		if (pMem->nPaused) {	// 2000.2.10 Pause時刻まで
			/*表示最新ﾛｸﾞ位置取得*/
			if (0 >= wDivision) {
				lDispNow = lDispHead;
			}
			else {
				/*表示最新ﾛｸﾞ位置取得(表示最古ﾛｸﾞ位置から有効点数分)*/
				lDispNow = pMem->lDispNow;
			}
			/*表示最新ﾛｸﾞから最新ﾛｸﾞ位置までの有効点数取得*/
			if (lDispNow == pMem->lPausePos) {
				/*最新表示*/
				lCount = 0;
			}
			else {
				if (IsStartLogData(pItem, pItemR, lDispHead)) {
					lCount = pMem->lDataCnt - GetEffectiveLogDataCount(bMustCheckRing, pItem, pItemR, (lDispHead + 1), lDispNow);
				}
				else {
					lCount = GetEffectiveLogDataCount(bMustCheckRing, pItem, pItemR, (lDispNow + 1), pMem->lPausePos);
				}
			}
			/*ｻﾝﾌﾟﾘﾝｸﾞ周期取得*/
			lSamp = GetLogSamplingTime(pItem, pItemR);
			/*最新ﾛｸﾞ位置から表示最新ﾛｸﾞ位置までの時間取得*/
			lTimeLen = lCount * lSamp;
TRENDDRAW_DEBUG_TRACE("DrawTrendScroll4StopLogOpt: PAUSED lDispNow[%d] lSamp[%d]\n", lDispNow, pMem->lPausePos);
TRENDDRAW_DEBUG_TRACE("DrawTrendScroll4StopLogOpt: PAUSED lTimeLen[%d] ---> lCount[%d] lSamp[%d]\n", lTimeLen, lCount, lSamp);
		}
		else {
			/*表示最新ﾛｸﾞ位置取得*/
			if (0 >= wDivision) {
				lDispNow = lDispHead;
			}
			else {
				/*表示最新ﾛｸﾞ位置取得(表示最古ﾛｸﾞ位置から有効点数分)*/
				lDispNow = pMem->lDispNow;
			}
			/*表示最新ﾛｸﾞから最新ﾛｸﾞ位置までの有効点数取得*/
			if (lDispNow == pItemR->lHead) {
				/*最新表示*/
				lCount = 0;
			}
			else {
				if (IsStartLogData(pItem, pItemR, lDispHead)) {
					lCount = pMem->lDataCnt - GetEffectiveLogDataCount(bMustCheckRing, pItem, pItemR, (lDispHead + 1), lDispNow);
				}
				else {
					lCount = GetEffectiveLogDataCount(bMustCheckRing, pItem, pItemR, (lDispNow + 1), pItemR->lHead);
				}
			}
			/*ｻﾝﾌﾟﾘﾝｸﾞ周期取得*/
			lSamp = GetLogSamplingTime(pItem, pItemR);
			/*最新ﾛｸﾞ位置から表示最新ﾛｸﾞ位置までの時間取得*/
			lTimeLen = lCount * lSamp;
		}
	}
#else	/*#ifdef BASE_DATA_COUNT*/
	lTimeLen = tmNew0 - tmNew;	///表示最新時間と表示データ最新時間の差
#endif	/*#ifdef BASE_DATA_COUNT*/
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
		int ibtmp = rBox.bottom, ittmp = rBox.top;
		if(fScale < 1.0){
			if( pMem->nDirection == 1 ){		/* 上から下 */
				rBox.bottom = rBox.bottom - lTimeLen*ylen/lLogTime;
				if(rBox.bottom < rBox.top) rBox.bottom = rBox.top;		// 2000.2.10 Bugfix
				rBox.top = rBox.bottom -(long)nHeight-1;
				if(rBox.top < ittmp) rBox.top = ittmp;
				if (rBox.bottom > ibtmp) {
					rBox.bottom = ibtmp;
				}
				if (tmNew0 <= tmNew) {		/*最新ﾃﾞｰﾀ表示なら最新位置補正*/
					rBox.bottom = ibtmp;
				}
				if (tmOld0 >= tmOld) {		/*最終ﾃﾞｰﾀ表示なら最終位置補正*/
					rBox.top = ittmp;
				}
			} else {		/* 下から上 */
				rBox.top = rBox.top + lTimeLen*ylen/lLogTime;
				if(rBox.top > rBox.bottom) rBox.top = rBox.bottom;		// 2000.2.10 Bugfix
				rBox.bottom = rBox.top +(long)nHeight-1;
				if(rBox.bottom > ibtmp) rBox.bottom = ibtmp;
				if (rBox.top < ittmp) {
					rBox.top = ittmp;
				}
				if (tmNew0 <= tmNew) {		/*最新ﾃﾞｰﾀ表示なら最新位置補正*/
					rBox.top = ittmp;
				}
				if (tmOld0 >= tmOld) {		/*最終ﾃﾞｰﾀ表示なら最終位置補正*/
					rBox.bottom = ibtmp;
				}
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
		if( pMem->nUseScroll ){		// 2000.2.16
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rBox,
				&rDummy, IPSS_RECT1, BackCol1,	-1,
				1, DownRightCol,UpLeftCol,  -1);
TRENDDRAW_DEBUG_TRACE("DrawTrendScroll4StopLogOpt: Slider bar left[%d] right[%d] top[%d] bottom[%d]\n", rBox.left, rBox.right, rBox.top, rBox.bottom);
		}

		/* スライダーボタン描画 */
		int xlen = rBox.right - rBox.left;
		int irtmp = rBox.right, iltmp = rBox.left;
TRENDDRAW_DEBUG_TRACE("DrawTrendScroll4StopLogOpt: Scale[%f]\n", fScale);
		if(fScale < 1.0){
			if( pMem->nDirection == 2 ){		/* 左から右 */
				rBox.right = rBox.right - lTimeLen*xlen/lLogTime;
				if(rBox.right < rBox.left) rBox.right = rBox.left;	// 2000.2.10 Bugfix
				rBox.left = rBox.right -(long)nHeight-1;
				if(rBox.left < iltmp) rBox.left = iltmp;
				if (rBox.right > irtmp) {
					rBox.right = irtmp;
				}
				if (tmNew0 <= tmNew) {		/*最新ﾃﾞｰﾀ表示なら最新位置補正*/
					rBox.right = irtmp;
				}
				if (tmOld0 >= tmOld) {		/*最終ﾃﾞｰﾀ表示なら最終位置補正*/
					rBox.left = iltmp;
				}
			}else if( pMem->nDirection == 3 ){	/* 右から左 */
				rBox.left = rBox.left + lTimeLen*xlen/lLogTime;
				if(rBox.left > rBox.right) rBox.left = rBox.right;	// 2000.2.10 Bugfix
				rBox.right = rBox.left +(long)nHeight-1;
				if(rBox.right > irtmp) rBox.right = irtmp;
				if (rBox.left < iltmp) {
					rBox.left = iltmp;
				}
				if (tmNew0 <= tmNew) {		/*最新ﾃﾞｰﾀ表示なら最新位置補正*/
					rBox.left = iltmp;
				}
				if (tmOld0 >= tmOld) {		/*最終ﾃﾞｰﾀ表示なら最終位置補正*/
					rBox.right = irtmp;
				}
			}
		}
		rBox.top = rInside.top+1;
		rBox.bottom = rInside.top + (long)nWidth-1;

		if( pMem->nUseScroll ){		// 2000.2.16
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rBox,
				&rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  -1);
TRENDDRAW_DEBUG_TRACE("DrawTrendScroll4StopLogOpt: Slider button left[%d] right[%d] top[%d] bottom[%d]\n", rBox.left, rBox.right, rBox.top, rBox.bottom);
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
