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

inline void noFunc_DrawTrendCursor4StopLogOpt(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_DrawTrendCursor4StopLogOpt
#endif

#define MAKE_ICON_PATH        TEXT("/fr0/run")	/* 2001.06.22 ???? */
/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
//#ifdef STOP_MONITOR
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
//#endif

BOOL GetCursorPoint(void *pHandle,	PARTS_STRUCT_RUN *pMem,	RECT *prBox,
					PPANEL_DLOG_ITEM pItem,	PPANEL_DLOG_ITEM_RUN pItemR,
					long lDispTime,	time_t	tmCursor, WORD	wtkCursor,long lDispHead, point	*pt);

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
* @param	long				lDispHead	I表示データ先頭
* @param	long				lDispTime	I:時間軸スケール
*
* @return	なし
*
* @see	TrendDraw
* @todo 1 2004.04.02 NSV6:時間軸ｽｹｰﾙを通知する場合、一旦ﾓﾆﾀ停止する
*                    また、値は一括で書き込むように改造する。
* @todo 2 2004.05.26 [NSV6]時間軸ｶｰｿﾙを操作した場合、ﾛｷﾞﾝｸﾞ上の位置に補正する
* @todo 3.2004.06.25 [NSV6]時間軸ｶｰｿﾙ表示中もﾛｷﾞﾝｸﾞ上の位置に補正する
* @todo 4.2004.09.02 [NSV6.02]時間軸ｶｰｿﾙ値通知をｸﾞﾗﾌ点数分検査して通知する
*/
void DrawTrendCursor4StopLogOpt(
	void					*pHandle,
	void					*lParam,
	AGSWINDOW_SYS			*agsGS,
	PARTS_STRUCT_RUN		*pMem,
	RECT					*prBox,
	PPANEL_DLOG_ITEM		pItem,
	PPANEL_DLOG_ITEM_RUN	pItemR,
	long					lDispHead,
	long					lDispTime,
	BOOL					bMustCheckRing
)
{
	time_t		tmRange[2];		/* 表示最古[0]と表示最新[1] */
	int			lCursorPos;
	long		tmWk;			/* カーソル位置の時間 */
	long		lLen;			/* 描画範囲の幅 */
	long		nIndex;
	RECT		rBox;			/* グラフ描画範囲 */
	RECT		rCursor;
	time_t		tmNew;
	BOOL		bValid;
	int			m;

	long		tmPast		= -1;			/* NSV6 経過時間 */
											/* 24時間以上の場合｢-1｣ */
	BOOL		bOffset		= FALSE;		/* オフセット表示有無 */
	PDLOG_OPTION	pOption;				/* オプション情報 */
	short		sData;						/* 数値データ転送用(符号付き1word) */
	WORD		wData;						/* 数値データ転送用(符号なし1word) */
	DWORD		dwData;						/* 数値データ転送用(符号付き/符号なし2word) */
	long		lPoints;					/* 転送するデータのCH数 */
	void*		pVal;						/* 転送するデータのポインタ */
	time_t		tmCursor;					/* ｶｰｿﾙ位置の時間保持 */
	WORD		wtkCursor;					/* ｶｰｿﾙ位置のﾃｨｯｸ保持 */
	unsigned short	nCurLang;
	time_t			tmOffset = 0;
	WORD			wDivision = 0;			/*表示点数*/

	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) || (pMem==NULL) ||
		(prBox==NULL) || (pItem==NULL) || (pItemR==NULL) ){
		return;
	}
	/*ﾃﾞｰﾀﾁｪｯｸ*/
	if (0 > lDispHead) {
		/*CSVのみ、またはﾃﾞｰﾀなしの場合は終了*/
		return;
	}
	/*時間軸ｽｹｰﾙから点数を取得する*/
	wDivision = GetTimeAxisScaleDivision(pItem, pItemR, lDispTime);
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
		point	ptNow;
		/*ｶｰｿﾙ位置の表示最古位置からのｵﾌｾｯﾄ時間取得*/
		GetOffsetDateTime(
							bMustCheckRing,
							pItem,
							pItemR,
							lDispHead,
							pMem->lCursorHead,
							lDispTime,
							(long)wDivision,
							&tmOffset
							);
		/*ｵﾌｾｯﾄ日時で座標取得*/
		if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
							lDispTime, (pMem->tmDispOld + tmOffset),	wtkCursor,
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

	/*表示最新ﾛｸﾞ位置取得*/
	long	lDispNow = 0;
	/*今の表示最新ﾛｸﾞ位置取得*/
	if (!GetLogDataPosByDateTime(pItemR->lHead, tmRange[1], pItem, pItemR, &lDispNow)) {
		if (pMem->nPaused) {				/* ポーズ中は表示最新位置、ポーズ以外は最新ログ位置 */
			lDispNow = pMem->lPausePos;		/*ポーズ中はポーズ時点のﾛｸﾞ位置*/
		}
		else {
			lDispNow = pItemR->lHead;
		}
	}
	/*ｶｰｿﾙ位置の表示最古位置からのｵﾌｾｯﾄ時間取得*/
	GetOffsetDateTime(
						bMustCheckRing,
						pItem,
						pItemR,
						lDispHead,
						lDispNow,
						lDispTime,
						(long)wDivision,
						&tmOffset
						);
	/*表示最新日時を、表示最古日時からのｵﾌｾｯﾄ日時に変換*/
	tmNew = pMem->tmDispOld + tmOffset;

	/* 左から右(2) or 右から左(3) */
	if(pMem->nDirection ==2 || pMem->nDirection ==3){
		lLen = rBox.right-rBox.left;
		if(pMem->nPaused){			// 一時停止中	
			// todo 2. 時間軸ｶｰｿﾙ移動改善
			tmWk = pMem->tmCursor;
			//=================================================================
			//  [NSV3 Porting] : offset calculation for datalog shared memory
			//================================================================
			if(tmWk >= pMem->tmNew){
				if(pMem->nDirection == 2){
					if( tmNew - tmRange[0] <= 24*60*60 && (pItemR->offsetwTick) ){	//[NSV3 Porting] porting related to DataLog
						if( bOffset ){
							lCursorPos=(int)(rBox.left+((tmNew-tmRange[0])*1000+pMem->wtkNew-pMem->wtkOld)*lLen/(lDispTime*1000));
						}else{
							lCursorPos=(int)(rBox.left+((tmNew-tmRange[0])*1000+pMem->wtkNew)*lLen/(lDispTime*1000));							
						}
					}else{
						lCursorPos = (int)(rBox.left+(tmNew-tmRange[0])*lLen/lDispTime);
					}
				}else{
					if( tmNew - tmRange[0] <= 24*60*60 && ((pItemR->offsetwTick)) ){	//[NSV3 Porting] porting related to DataLog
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
				if (pMem->nDirection == 2) {
					lCursorPos = rBox.left;
				}
				else {
					lCursorPos = rBox.right;
				}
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
			tmWk = pMem->tmCursor;
			if(tmWk >= pMem->tmNew){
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

	/*ｶｰｿﾙ位置日時、値通知*/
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
