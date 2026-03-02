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
///#define	TRENDDRAW_CURSOR_DEBUG_PRINT			1		///< デバッグ用出力用

inline void noFunc_DrawTrendGraph4StopLogOpt(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_DrawTrendGraph4StopLogOpt
#endif
#if TRENDDRAW_CURSOR_DEBUG_PRINT
#define	TRENDDRAW_CURSOR_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_CURSOR_DEBUG_TRACE	noFunc_DrawTrendGraph4StopLogOpt
#endif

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
* @todo 2.	2008.06.25 [NSV802]範囲外の値のﾃﾞｰﾀが電断した場合と同じように詰めて表示されてしまう件対応
* @note         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
void DrawTrendGraph4StopLogOpt(
								void					*pHandle,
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
	WORD		wDivision = 0;	/*表示点数*/

	/* パラメータチェック */
	if( (pHandle==NULL) || (agsGS==NULL) || (pMem==NULL)   ||
		(prBox==NULL)   || (pItem==NULL) || (pItemR==NULL) ){
		return;
	}

	PPANEL_DLOG_RUN			pDlog;		/* データログ情報 */
	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);

	/* 初期設定 */
	rBox     = *prBox;
	bClipped = IPSSStartClip(pHandle,agsGS,&rBox,&rClip);		// 00.11.15 K.Konomi グラフエリアでクリップ
	tmRange[0] = pMem->tmDispOld;
	tmRange[1] = pMem->tmDispNew;

	/*時間軸ｽｹｰﾙから点数を取得する*/
	wDivision = GetTimeAxisScaleDivision(pItem, pItemR, lDispTime);

	/* 最新のﾛｸﾞ位置を保持(ﾘﾝｸﾞ時はlRingMaxを使用する) */
	lMax = ( bMustCheckRing ) ? pItem->lDispCnt:pItemR->lHead+1;
	lRingMax = pItemR->lHead+1;

	/* データログのライン数（最大16本）分描画する */
	for (m = 0; m < pItem->nNum; m++) {
		if (pMem->LineProp[m].nDraw == 0) {continue;}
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

		long lDispHeadTemp = lDispHead;	// リセットされてもいいようにダミーでうける
		int lMaxTemp = lMax;

		///APT04-068 2004.08.27 start
		///点数が多いと描画処理に時間がかかり,lDispHeadが指す位置が表示先頭位置ではなくなるため位置を求め直す
		long lNewDispHead;	/// 表示先頭位置
		//=================================================================================
		//  [NSV3 Porting] : address fetching for datalog shared memory
		//=================================================================================
		if( ( bMustCheckRing ) && ( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] > pMem->tmHeadTime ) ){	///ﾃﾞｰﾀが更新されている場合
			lNewDispHead = lDispHead;	
			for( i = 0; i < pItem->lDispCnt; i++ ){	///点数分ﾙｰﾌﾟ
				if( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNewDispHead] == ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] && ((pItemR->offsetwTick)) ){		///tick単位で違い有り
					if( ( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNewDispHead] % 1000 * 1000 + ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lNewDispHead] ) <
						( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] % 1000 * 1000 + ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lDispHead] ) ){
						lDispHeadTemp = lNewDispHead;				
						break;
					}
				}else if( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNewDispHead] < ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead] ){					///sec単位で違い有り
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
		//=================================================================================
		//  [NSV3 Porting] : address fetching for datalog shared memory
		//=================================================================================
		if( pDlog->bSpuFlag ) {
			long lwk;
			for(i=(lMaxTemp-1);i>=lDispHeadTemp;i--){
				lwk = ( ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] - tmRange[0] ) * 1000 + ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] - pMem->wtkOld;		//[NSV3 Porting]
				if( !(lwk%1000) ) { break; }
				lMaxTemp--;
			}
		}
		//////////////////////////////////////////////////////////////////////////////
		/* 1本分のデータロググラフを描画する */
		/// キョリ版は、停止時間を詰めて表示させないといけないため、ログ時刻を無視し
		/// 時間を一定時間毎で計算しグラフ表示させる。
		WORD	wTick = 0;
		int		intProt = 0;			/*ｸﾞﾗﾌﾌﾟﾛｯﾄｶｳﾝﾄ*/
		long	lTimeOffset = (long)(lDispTime / wDivision);
		for (i = lDispHeadTemp, intProt = 0; i < lMaxTemp; i++) {
			/*表示最古時間からのｵﾌｾｯﾄ日時取得*/
			tmw = pMem->tmDispOld + (lTimeOffset * intProt);
			/*表示範囲時間外は描画しない*/
			if ((tmw - pMem->tmDispOld) > lDispTime) {
				break;
			}
			if (wDivision < intProt) {
				break;
			}
			/// 一時停止中は、描画しない
			//=================================================================================
			//  [NSV3 Porting] : address fetching for datalog shared memory
			//=================================================================================
			if(pMem->nPaused && ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] > pMem->tmDispNew) break;	//[NSV3 Porting]
			if(pMem->nPaused && ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] > pMem->tmPaused)  break;	// 2004-04-22	条件追加
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (IsMarkLogData(pItemR, (long)(i * pItem->nNum))) {
				/*停止中ﾃﾞｰﾀなのでｸﾞﾗﾌ描画しないように無視する*/
				/* 表示範囲外の時にﾃｰﾌﾞﾙの終端にくるとﾘﾝｸﾞしていても途中までしか描画しない件修正 */
				if (bMustCheckRing) {
					if (i == lMax-1) {
						i = -1;
						// 2004.09.15 ﾒﾓﾘｱｸｾｽﾂｰﾙでｱｸｾｽ中で無限ﾙｰﾌﾟに陥る不具合修正
						if (lMaxTemp <= lRingMax) {
							break;
						}
						lDispHeadTemp = 0;	// 先頭から // FFBS-9 i=-1だけでは先頭から更新されない 2000/12/8 k.onishi
						lMaxTemp = lRingMax;
					}
				}
				continue;
			}
			/* NSV6 GetPastScaleGraph()でGetGraphPointに渡す表示時間,経過時間を取得する */
			long lDispTimeWK,lOff;
			//=================================================================================
			//  [NSV3 Porting] : address fetching offset calculation for datalog shared memory
			//=================================================================================
			GetGraphScale( pHandle,
						   pMem,
						   lDispTime,							/* 表示時間(i) */
						   tmw,									/* 指定時間(i) */
						   ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] : 0,	/* 指定時間のﾃｨｯｸ値 */	//[NSV3 Porting] porting related to DataLog
						   pMem->wtkOld,						/* 最古ﾃﾞｰﾀのﾃｨｯｸ値 */
						   tmRange[0],							/* 表示最古時間 */
						   &lOff,								/* 指定時間(o) */
						   &lDispTimeWK );						/* 表示時間(o) */
			if (lOff < 0) {continue; }	/* 表示先頭より前の時刻は描画不要 */
			/*稼働中ﾃﾞｰﾀのため、ｸﾞﾗﾌﾌﾟﾛｯﾄ座標取得*/
			//////////////////////////////////////////////////////////////////////////////
			/* NSV6:数値軸の指定がある場合は最大値・最小値を数値軸の値とする */
//=================================================================================
//  [NSV3 Porting] : address fetching for datalog shared memory
//=================================================================================
			if ((pMem->pOption!=NULL) && pMem->pOption->nNumAxisUseScale) {
				nRet = GetGraphPoint(pMem->nDirection,&pt,lOff,lDispTimeWK,&rBox,
					&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[i*pItem->nNum+m],	//[NSV3 Porting]
					pMem->LineProp[m].nOffset,
					&pMem->numrAxisDispMin,		/* 数値軸の最小値 */
					&pMem->numrAxisDispMax,		/* 数値軸の最大値 */
					pMem->nDrawOver,&lVal);
			}
			else {
				nRet = GetGraphPoint(pMem->nDirection,&pt,lOff,lDispTimeWK,&rBox,
					&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[i*pItem->nNum+m],pMem->LineProp[m].nOffset,	//[NSV3 Porting]
					&pItemR->numrMin[m],&pItemR->numrMax[m],pMem->nDrawOver,&lVal);
			}
			//////////////////////////////////////////////////////////////////////////////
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
			//////////////////////////////////////////////////////////////////////////////
			if (nRet < 0) {
				bInit = TRUE;
				/* 表示範囲外の時にﾃｰﾌﾞﾙの終端にくるとﾘﾝｸﾞしていても途中までしか描画しない件修正 */
				if (bMustCheckRing) {
					if (i == lMax - 1) {
						i = -1;
						// 2004.09.15 ﾒﾓﾘｱｸｾｽﾂｰﾙでｱｸｾｽ中で無限ﾙｰﾌﾟに陥る不具合修正
						if (lMaxTemp <= lRingMax) {break; }
						lDispHeadTemp = 0;	// 先頭から // FFBS-9 i=-1だけでは先頭から更新されない 2000/12/8 k.onishi
						lMaxTemp = lRingMax;
					}
				}
				/*todo 2. [NSV802]ﾃﾞｰﾀﾛｸﾞ改善*/
				/*GetGraphPoint関数を呼ぶ前にﾏｰｸﾃﾞｰﾀのﾁｪｯｸはしているので、GetGraphPoint関数でｴﾗｰが返ってくるのは、*/
				/*範囲外か無効ﾃﾞｰﾀと判断する。このため、次のﾌﾟﾛｯﾄがつまらないようにするため、ﾌﾟﾛｯﾄｶｳﾝﾄは増やす*/
				/*ｸﾞﾗﾌﾌﾟﾛｯﾄｶｳﾝﾄｲﾝｸﾘﾒﾝﾄ*/
				intProt += 1;
				continue;
			}
			//////////////////////////////////////////////////////////////////////////////
			if (i == lDispHead) {		/* 最古データ */
				pMem->findTb[m][0].lVal = lVal;
				pMem->findTb[m][0].nValid = 1;
			}
			//=================================================================================
			//  [NSV3 Porting] : address fetching for datalog shared memory
			//=================================================================================
			if (!pMem->nPaused) {
				if( pMem->tmCursor <= ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i]){	// ?????u = ??V??	//[NSV3 Porting] porting related to DataLog
					pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];
					pMem->wtkCursor = ( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] : 0;		//[NSV3 Porting] porting related to DataLog
					pMem->lCursorHead = i;		// [NSV6]ｶｰｿﾙ用ﾛｷﾞﾝｸﾞ位置覚える
				}
			}
			//////////////////////////////////////////////////////////////////////////////
			/*ﾏｰｶ表示*/
			TrendDrawMark(agsGS,pt.X,pt.Y,&rBox,&pMem->LineProp[m],pMem->LineProp[m].nLineCol);
			//////////////////////////////////////////////////////////////////////////////
			/*ｸﾞﾗﾌ表示*/
			if (bInit) {
				// 初回描画時、何もしない
				bInit = FALSE;
			}
			else {
				/*ｸﾞﾗﾌ描画*/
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
			//////////////////////////////////////////////////////////////////////////////
			/*ﾘﾝｸﾞﾊﾞｯﾌｧ対応*/
			if(bMustCheckRing){
				if (i == lMax - 1) {
					i = -1;
					// todo . 2004.09.15 ﾒﾓﾘｱｸｾｽﾂｰﾙでｱｸｾｽ中で無限ﾙｰﾌﾟに陥る不具合修正
					if (lMaxTemp <= lRingMax) {
						break;
					}
					lDispHeadTemp = 0;	// 先頭から // FFBS-9 i=-1だけでは先頭から更新されない 2000/12/8 k.onishi
					lMaxTemp = lRingMax;
				}
			}
			//////////////////////////////////////////////////////////////////////////////
			/*次回に備えて、今回の最終座標をptOrgに保持する*/
			memcpy(&ptOrg,&pt,sizeof(point));
			//////////////////////////////////////////////////////////////////////////////
			/*ｸﾞﾗﾌﾌﾟﾛｯﾄｶｳﾝﾄｲﾝｸﾘﾒﾝﾄ*/
			intProt += 1;
		}
		/* 最新データ */
		pMem->findTb[m][1].lVal = lVal;
		pMem->findTb[m][1].nValid = (nRet < 0)? 0:1;
		pen_dash(agsGS,0);
	}
	pMem->nCursorSearch=0;
	// 最後にクリップを戻す
	if(bClipped){
		clip_rect(agsGS,&rClip);
	}

	return;
}
