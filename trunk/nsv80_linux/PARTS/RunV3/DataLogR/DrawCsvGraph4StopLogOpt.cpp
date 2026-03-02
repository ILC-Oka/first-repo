// @(h) DrawCsvGraph4StopLogOpt.cpp
//		CSVファイルから読み出したデータロググラフ描画処理

/*
	CSVファイルから読み出したデータロググラフ描画関数群
*/
#include "partscommoninclude.h"
#include "StructDataLog.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif
#include <math.h>

#include "TagUtl.h"

///#define	TRENDDRAW_DEBUG_PRINT			1		///< デバッグ用出力用

inline void noFunc_DrawCsvGraph4StopLogOpt(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_DrawCsvGraph4StopLogOpt
#endif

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
void DrawCsvGraph4StopLogOpt(
								void					*pHandle,
								AGSWINDOW_SYS			*agsGS,
								PARTS_STRUCT_RUN		*pMem,
								RECT					*prBox,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long					lDispTime
								)
{
	int			i;				/* カウンタ（ログデータ数） */
	int			intProt = 0;	/* ﾌﾟﾛｯﾄｶｳﾝﾀ（ｸﾞﾗﾌ描画点数） */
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
	WORD		wDivision = 0;	/*表示点数*/
#ifdef TRENDDRAW_DEBUG_PRINT
SYSTEMTIME	stTM0 = {0},
			stTM1 = {0};
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/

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
	/*時間軸ｽｹｰﾙから点数を取得する*/
	wDivision = GetTimeAxisScaleDivision(pItem, pItemR, lDispTime);

	/* 初期設定 */
	rBox     = *prBox;
	bClipped = IPSSStartClip(pHandle,agsGS,&rBox,&rClip);		// 00.11.15 K.Konomi グラフエリアでクリップ

	/* データログのライン数（最大16本）分描画する */
	for (m = 0; m < pItem->nNum; m++) {
		if (pMem->LineProp[m].nDraw == 0)	{ continue; }
		if (pMem->DlogCsv.pData[m] == NULL)	{ continue; }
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
		if (pMem->DlogCsv.nDataRead == CSV_MODE_SYNC) {		/*重ね合わせ表示*/
			long	lDispHead = -1, lDispNow = -1;

			tmLast = pMem->tmDispOld + lDispTime;
			/*表示最古位置取得*/
			if (!GetLogDataPosByDateTimeFromCsv(pMem->DlogCsv.lLogCnt - 1, pMem->tmDispOld, &pMem->DlogCsv, &lDispHead)) {
				/*見つからなければ表示最終日時は表示最新位置*/
				tmLast = pMem->tmDispNew;
			}
			else {
				/*表示最古位置から有効点数分の位置取得*/
		 		GetEffectiveLogDataPosUpperFromCsv((lDispHead + 1), (long)wDivision, (pMem->DlogCsv.lLogCnt - 1), &pMem->DlogCsv, &lDispNow);
				if (0 > lDispNow) {
					/*見つからなければ表示最終日時は表示最新位置*/
					tmLast = pMem->tmDispNew;
		 		}
				else {
					/*見つかった位置が表示最終日時になる*/
					tmLast = pMem->DlogCsv.pSaveTime[lDispNow];
				}
			}
		}
		else {												/*CSVのみ表示*/
			tmLast = pMem->tmDispNew;
		}
		/*1分割当たりの単位時間取得*/
		long	lTimeOffset = (long)(lDispTime / wDivision);
		/* ＣＳＶデータ線描画（表示最古～表示最新） */
		for (i = 0, intProt = 0; i < lMax; i++) {
			tmw = pMem->DlogCsv.pSaveTime[i];
			if(tmw > tmLast) break;
			if(tmw < pMem->tmDispOld) continue;	// 2004-04-21	変な位置にマーカが表示されるのを修正
			/*分割数以上ﾌﾟﾛｯﾄなら終了*/
			if (wDivision < intProt) {
				break;
			}
			/* データか開始／終了記号かを判断する */
			/* 開始／終了対応はINC2以降 */
			if (CSV_LOGDATA_TYPE == pMem->DlogCsv.pcType[i]) {				/*数値ﾃﾞｰﾀ*/
				numCsvData.nValid = 1;
				if( numCsvData.nType == DLOG_TYPE_DOUBLE ){
					memcpy( &numCsvData.data.dData, &pdData[i], sizeof(double) );
				}else{
					memcpy( &numCsvData.data.lData, &plData[i], sizeof(long) );
				}
			}
			else {
				if (CSV_MARKDATA_TYPE == pMem->DlogCsv.pcType[i]) {			/*開始・停止ﾏｰｸﾃﾞｰﾀ*/
					/*開始・停止ﾏｰｸﾃﾞｰﾀは無視*/
					continue;
				}
				else {
					numCsvData.nValid = 0;
				}
			}
			/*ﾌﾟﾛｯﾄｶｳﾝﾀからｵﾌｾｯﾄ日時取得*/
			tmw = pMem->tmDispOld + (lTimeOffset * intProt);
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
			if (nRet < 0) {
				bInit = TRUE;
				/*ﾌﾟﾛｯﾄｶｳﾝﾄｲﾝｸﾘﾒﾝﾄ*/
				intProt++;
				continue;
			}
			/**/
			if (bInit) {
				bInit = FALSE;
			}
			else {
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

			/*ﾌﾟﾛｯﾄｶｳﾝﾄｲﾝｸﾘﾒﾝﾄ*/
			intProt++;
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
