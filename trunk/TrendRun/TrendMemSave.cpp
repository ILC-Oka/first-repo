/*
 *@file TrendMem.cpp
 *ﾃﾞｰﾀﾛｸﾞの＄Lアクセスに関する処理を行う関数群
*/
// @(h) TrendRun.cpp 2004.02.19 New
/*
//
//	Trend data Memory I/O
//
//
*/
/*
#include "nsbs.h"

#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#include <memory.h>
#include <types.h>

#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>
*/
#include "TrendCommonInclude.h"
static ULONG	ulHeadTop = 0;							// ﾃﾞｰﾀﾛｸﾞ用＄L先頭ｱﾄﾞﾚｽ

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * 時刻データ保存用サブ関数です。\n
 * 
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param ULONG *pulTop \n
 *         I/O: 時刻データ保存先＄Lアドレス（戻り時は、時刻データの次のデータ位置を指す）
 * @param long lRecord \n
 *         I: レコード番号( ≧0:保存するﾚｺｰﾄﾞ番号  )
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定情報
 * @param PPANEL_DLOG_ITEM_RUN pItemR \n
 *         I: ラン専用データログ情報
 * @param int nMode \n
 *         I: 処理オプション（0:指定ﾚｺｰﾄﾞ保存,1:0から指定ﾚｺｰﾄﾞまで保存）
 * @return int >0:書込みサイズ/≦０：＄Lへの書込み失敗した
 * @see TrendMemorySaveV6()
 * @note V6以降$L保存形式変更に伴い新規に作成する。
*/
static long TrendTimeSave(void *pHandle,ULONG *pulTop,long lRecord,
							PPANEL_DLOG_ITEM pItem, PPANEL_DLOG_ITEM_RUN pItemR,
							int nMode)				// 0:指定ﾚｺｰﾄﾞ保存,1:0から指定ﾚｺｰﾄﾞまで保存
{

	ULONG	ulAddr;
	long	l, lSize;
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	/// 初期処理
	ulAddr = *pulTop;									// $L時刻保存先頭ｱﾄﾞﾚｽ
	*pulTop += (sizeof(time_t)/sizeof(short))*pItem->lDispCnt;// 次のﾃﾞｰﾀ保存位置へ
	lSize = 0;

	/// $L保存処理
	if ( nMode == 0 ) {								// 指定ﾚｺｰﾄﾞのみ更新
		ulAddr += (sizeof(time_t)/sizeof(short))*lRecord;// 指定ﾚｺｰﾄﾞ書込み位置へ
//printf("$L-TimeSave addr[%d],rec[%d],time[%d]\n",ulAddr,lRecord,pItemR->fTime[lRecord]);
		if( !PNLSetSRAM_L(pHandle, ulAddr, (sizeof(time_t)/sizeof(short)),(PSHORT)&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lRecord]) ) {	//[NSV3 Porting]
			return -1;
		}
	} else if ( nMode == 1) {						// 指定ﾚｺｰﾄﾞまで更新
		lSize = (sizeof(time_t)/sizeof(short))*(lRecord+1);
		if( !PNLSetSRAM_L(pHandle, ulAddr, lSize,(PSHORT)&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0]) ) {	//[NSV3 Porting]
			return -1;
		}
	}
	return(lSize);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Tickデータ保存用サブ関数です。\n
 * 
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param ULONG *pulTop \n
 *         I/O: TICKデータ保存先＄Lアドレス（戻り時は、TICKデータの次のデータ位置を指す）
 * @param long lRecord \n
 *         I: レコード番号( ≧0:保存するﾚｺｰﾄﾞ番号  )
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定情報
 * @param PPANEL_DLOG_ITEM_RUN pItemR \n
 *         I: ラン専用データログ情報
 * @param int nMode \n
 *         I: 処理オプション（0:指定ﾚｺｰﾄﾞ保存,1:0から指定ﾚｺｰﾄﾞまで保存）
 * @return int >0:書込みサイズ/≦０：＄Lへの書込み失敗した
 * @see TrendMemorySaveV6()
 * @note V6以降$L保存形式変更に伴い新規に作成する。
*/
static long TrendTickSave(void *pHandle,ULONG *pulTop,long lRecord,
						  PPANEL_DLOG_ITEM pItem, PPANEL_DLOG_ITEM_RUN pItemR,
						  int nMode)				// 0:指定ﾚｺｰﾄﾞ保存,1:0から指定ﾚｺｰﾄﾞまで保存
{
	long	lSize;
	ULONG	ulAddr;
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
#ifndef _LINUX
	/// 初期処理
	if( !(pItemR->offsetwTick)) {							// Tickﾃﾞｰﾀなし→処理なし
		return(0);
	}
#else
	/// 初期処理
	if( !(pItemR->offsetwTick)) {							// Tickﾃﾞｰﾀなし→処理なし	//[NSV3 Porting]
		return(0);
	}	
#endif/*_LINUX*/	
	
	ulAddr = *pulTop;									// $L Tick保存先頭ｱﾄﾞﾚｽ
	*pulTop += (sizeof(WORD)/sizeof(short))*pItem->lDispCnt;// 次のﾃﾞｰﾀ保存位置へ
	lSize = 0;
	/// $L保存処理
	if ( nMode == 0 ) {								// 指定ﾚｺｰﾄﾞのみ更新
		ulAddr += (sizeof(WORD)/sizeof(short))*lRecord;// 指定ﾚｺｰﾄﾞ書込み位置へ
//printf("$L-TickSave addr[%d],rec[%d],wTick[%d]\n",ulAddr,lRecord,pItemR->wTick[lRecord]);
		if( !PNLSetSRAM_L(pHandle, ulAddr, (sizeof(WORD)/sizeof(short)),(PSHORT)&((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lRecord]) ) {	//[NSV3 Porting]
			return -1;
		}
	} else if ( nMode == 1) {						// 指定ﾚｺｰﾄﾞまで更新
		lSize = (sizeof(WORD)/sizeof(short))*(lRecord+1);
		if( !PNLSetSRAM_L(pHandle, ulAddr, lSize,(PSHORT)&((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0]) ) {	//[NSV3 Porting]
			return -1;
		}
	}
	return(lSize);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * ログデータ保存用サブ関数です。\n
 * 
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param ULONG *pulTop \n
 *         I/O: TICKデータ保存先＄Lアドレス（戻り時は、次のデータ位置を指す）
 * @param long lRecord \n
 *         I: レコード番号( ≧0:保存するﾚｺｰﾄﾞ番号  )
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定情報
 * @param PPANEL_DLOG_ITEM_RUN pItemR \n
 *         I: ラン専用データログ情報
 * @param int nMode \n
 *         I: 処理オプション（0:指定ﾚｺｰﾄﾞ保存,1:0から指定ﾚｺｰﾄﾞまで保存）
 * @return int >0:書込みサイズ/≦０：＄Lへの書込み失敗した
 * @see TrendMemorySaveV6()
 * @note V6以降$L保存形式変更に伴い新規に作成する。
*/
static long TrendValuSave(void *pHandle,ULONG *pulTop,int nGroup,long lRecord,
							PPANEL_DLOG_ITEM pItem, PPANEL_DLOG_ITEM_RUN pItemR)
{
	long	lSize;
	ULONG   ulAddr;
	short	sData;		// short型
	WORD	wData;		// WORD(unsigned short)型
	long	lData;		// long型
	ULONG	ulData;		// unsigned long型
	float	fData;		// float型
	int		i;
	BOOL	bMark=FALSE;
	long 	lPos;
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	BOOL	bUp=FALSE;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	if(!pData){ return (-1); }

	/// 初期処理
	/// ﾛｸﾞﾃﾞｰﾀを新格納形式に入れなおして保存する
	ulAddr = *pulTop;
	lSize = 0;
	/// アドレス個数分保存する
	for(i=0;i<pItem->nNum;i++){
		switch(((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType){	//[NSV3 Porting]
		case DLOG_TYPE_SHORT:
//printf("$L-valSave addr[%d],rec[%d,%d],short val[%d]\n",ulAddr,lRecord,i,pItemR->numrLogData[(lRecord*pItem->nNum+i)].data.sData);
			if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(short)/sizeof(short), 
					(PSHORT)&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.sData) ) {	//[NSV3 Porting]
				return (-1);
			}
			ulAddr += sizeof(short)/sizeof(short);
			lSize += sizeof(short);
			break;
		case DLOG_TYPE_WORD:
//printf("$L-valSave addr[%d],rec[%d,%d],word val[%d]\n",ulAddr,lRecord,i,pItemR->numrLogData[(lRecord*pItem->nNum+i)].data.wData);
			if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(WORD)/sizeof(short), 
					(PSHORT)&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.wData) ) {	//[NSV3 Porting]
				return (-1);
			}
			ulAddr += sizeof(WORD)/sizeof(short);
			lSize += sizeof(WORD);
			break;
		case DLOG_TYPE_LONG:
//printf("$L-valSave addr[%d],rec[%d,%d],long val[%d]\n",ulAddr,lRecord,i,pItemR->numrLogData[(lRecord*pItem->nNum+i)].data.lData);
			if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(long)/sizeof(short), 
					(PSHORT)&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.lData) ) {	//[NSV3 Porting]
				return (-1);
			}
			ulAddr += sizeof(long)/sizeof(short);
			lSize += sizeof(long);
			break;
		case DLOG_TYPE_ULONG:
//printf("$L-valSave addr[%d],rec[%d,%d],ulong val[%d]\n",ulAddr,lRecord,i,pItemR->numrLogData[(lRecord*pItem->nNum+i)].data.ulData);
			if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(ULONG)/sizeof(short), 
					(PSHORT)&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.ulData) ) {	//[NSV3 Porting]
				return (-1);
			}
			ulAddr += sizeof(ULONG)/sizeof(short);
			lSize += sizeof(ULONG);
			break;
		case DLOG_TYPE_FLOAT:
//printf("$L-valSave addr[%d],rec[%d,%d],float val[%f]\n",ulAddr,lRecord,i,pItemR->numrLogData[(lRecord*pItem->nNum+i)].data.fData);
			if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(float)/sizeof(short), 
					(PSHORT)&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.fData) ) {	//[NSV3 Porting]
				return (-1);
			}
			ulAddr += sizeof(float)/sizeof(short);
			lSize += sizeof(float);
			break;
			break;
		case DLOG_START_MARK:
		case DLOG_END_MARK:
		case DLOG_STOP_MARK:
			bMark = TRUE;
			switch(pItem->data[i].nDataFormat) {
			case 0:		/* INT(符号付き1word) */
			case 5:		/* BCD(符号無し1word) */
			case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
			case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
				sData = (short)((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType;	//[NSV3 Porting]
//printf("$L-valSave addr[%d],rec[%d,%d],mark(s) val[%d]\n",ulAddr,lRecord,i,sData);
				if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(short)/sizeof(short), (PSHORT)&sData) ) {
					return (-1);
				}
				ulAddr += sizeof(short)/sizeof(short);
				lSize += sizeof(short);
				break;
			case 1:		/* UINT(符号無し1word) */
				wData = (WORD)((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType;	//[NSV3 Porting]
//printf("$L-valSave addr[%d],rec[%d,%d],mark(w) val[%d]\n",ulAddr,lRecord,i,wData);
				if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(WORD)/sizeof(short), (PSHORT)&wData) ) {
					return (-1);
				}
				ulAddr += sizeof(WORD)/sizeof(short);
				lSize += sizeof(WORD);
				break;
			case 2:		/* DINT(符号付き2word) */
			case 6:		/* BCD(符号無し2word) */
			case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
			case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
				lData = (long)((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType;	//[NSV3 Porting]
//printf("$L-valSave addr[%d],rec[%d,%d],mark(l) val[%d]\n",ulAddr,lRecord,i,lData);
				if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(long)/sizeof(short), (PSHORT)&lData) ) {
					return (-1);
				}
				ulAddr += sizeof(long)/sizeof(short);
				lSize += sizeof(long);
				break;
			case 3:		/* UDINT(符号無し2word) */
				ulData = (ULONG)((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType;	//[NSV3 Porting]
//printf("$L-valSave addr[%d],rec[%d,%d],mark(ul) val[%d]\n",ulAddr,lRecord,i,ulData);
				if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(ULONG)/sizeof(short), (PSHORT)&ulData) ) {
					return (-1);
				}
				ulAddr += sizeof(ULONG)/sizeof(short);
				lSize += sizeof(ULONG);
				break;
			case 4:		/* real(float) */
				fData = (float)((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType;	//[NSV3 Porting]
//printf("$L-valSave addr[%d],rec[%d,%d],mark(f) val[%f]\n",ulAddr,lRecord,i,fData);
				if( !PNLSetSRAM_L(pHandle,ulAddr, sizeof(float)/sizeof(short), (PSHORT)&fData) ) {
					return (-1);
				}
				ulAddr += sizeof(float)/sizeof(short);
				lSize += sizeof(float);
				break;
			}
		}
	}
	/// データ種別がマークの場合、属性ビットに１を立てておく
	/// 全体のﾛｷﾞﾝｸﾞ位置を計算する
	lPos=0;
	if( nGroup > 0 ) {
		for( i=0;i<nGroup;i++ ) {
			lPos+=TrendMemoryLogCount(pHandle,i, pData);
		}
	}

	lPos += (lRecord*pItem->nNum);
	/// 属性を更新する
	bUp = FALSE;
	for(i=0;i<pItem->nNum;i++,lPos++){
		if(bMark) {									// ﾏｰｸ有り
			if( !(pData->head.lLogAttr[lPos/32]&(1<<(lPos%32))) ) {
				pData->head.lLogAttr[lPos/32] |= (1<<(lPos%32));			// ﾋﾞｯﾄが落ちているので立てる
//printf("$L-attr Group=%d on [%d.%d]\n",nGroup,lPos/32,lPos%32);
				bUp = TRUE;
			}
		}else {										// ﾛｸﾞﾃﾞｰﾀ
			if( (pData->head.lLogAttr[lPos/32]&(1<<(lPos%32))) ) {
				pData->head.lLogAttr[lPos/32] &= ~(1<<(lPos%32));		// ﾋﾞｯﾄが立っているので落とす
				bUp = TRUE;
//printf("$L-attr Group=%d off [%d.%d]\n",nGroup,lPos/32,lPos%32);
			}
		}
	}
 	if( bUp ) {
		if( !PNLSetSRAM_L(pHandle, ulHeadTop, (sizeof(PANEL_DLOG)/sizeof(short)),(PSHORT)&pData->head) ) {
			return (-1);
		}
	}

	*pulTop=ulAddr;
	return (lSize);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * $Lへ新格納形式で保存する関数です。\n
 * 
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param int nGroup \n
 *         I: グループ番号( ≧0:保存するｸﾞﾙｰﾌﾟ番号-1 )
 * @param long lRecord \n
 *         I: レコード番号( ≧0:保存するﾚｺｰﾄﾞ番号  )
 * @param int nSaveOption \n
 *		   I: 保存オプション( 0:header saveしない 1:sub header saveする 2:header saveする 4:指定ﾚｺｰﾄﾞまで保存)
 * @param long *plTop \n
 *         I/O: $L格納位置
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定情報
 * @param PPANEL_DLOG_ITEM_RUN pItemR \n
 *         I: ラン専用データログ情報
 * @return int >0:OK / -1:NG
 * @see TrendMemorySave()
 * @note V6以降$L保存形式変更に伴い新規に作成する。
*/
long TrendMemorySaveV6(void *pHandle,int nGroup,long lRecord,int nSaveOption,ULONG *pulTop,
						PPANEL_DLOG_ITEM pItem, PPANEL_DLOG_ITEM_RUN pItemR)	
{
	long	l,lSize;
	ULONG	ulAddr, ulWkAddr;
	int		i,nMode;
	PANEL_DLOG_SUB_HEAD4L sHead;
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	if(!pData){ return (-1); }
	
	/// $L格納形式
	/// PANEL_DLOG 
	/// PANEL_DLOG_SUB_HEAD4L
	/// time_t       pItemR->fTime
	/// WORD         pItemR->wTick
	/// 2/4Byte      pItemR->numrLogData*lCnt*pItem->nNum(STOP/START/ENDの時なし)

	ulAddr=*pulTop;								// ｻﾌﾞﾍｯﾀﾞ先頭ｱﾄﾞﾚｽ保持
	ulAddr += sizeof(sHead)/sizeof(short);		// ﾃﾞｰﾀ位置まで移動
	/// 指定されたﾚｺｰﾄﾞまで保存するかどうかﾊﾟﾗﾒｰﾀ調べる
	if(nSaveOption & 4){						// 指定ﾚｺｰﾄﾞまで保存する
		nMode=1;
	} else {									// 指定ﾚｺｰﾄﾞのみ保存する
		nMode=0;
	}
	/// 時刻ﾃﾞｰﾀ保存
	if( TrendTimeSave(pHandle,&ulAddr,lRecord,pItem,pItemR, nMode) < 0 ) {
		return(-1);
	}
	/// Tickﾃﾞｰﾀ保存
	if( TrendTickSave(pHandle,&ulAddr,lRecord,pItem,pItemR,nMode) < 0 ) {
		return(-1);
	}
	/// ﾛｸﾞﾃﾞｰﾀ保存
	if( (nMode==0) ) {								// 指定ﾚｺｰﾄﾞのみ保存
		if( lRecord > 0 ) {
			/// 次のﾃﾞｰﾀ格納ｱﾄﾞﾚｽを求める
			for(i=0,ulWkAddr=0;i<pItem->nNum;i++){
				switch(pItem->data[i].nDataFormat) {
				case 0:		/* INT(符号付き1word) */
				case 5:		/* BCD(符号無し1word) */
				case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
				case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
					ulWkAddr += sizeof(short)/sizeof(short);
					break;
				case 1:		/* UINT(符号無し1word) */
					ulWkAddr += sizeof(WORD)/sizeof(short);
					break;
				case 2:		/* DINT(符号付き2word) */
				case 6:		/* BCD(符号無し2word) */
				case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
				case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
					ulWkAddr += sizeof(long)/sizeof(short);
					break;
				case 3:		/* UDINT(符号無し2word) */
					ulWkAddr += sizeof(ULONG)/sizeof(short);
					break;
				case 4:		/* real(float) */
					ulWkAddr += sizeof(float)/sizeof(short);
					break;
				}
			}
			ulAddr += (ulWkAddr*lRecord);
		}
		if( TrendValuSave(pHandle,&ulAddr,nGroup,lRecord,pItem, pItemR) < 0 ) {
			return(-1);
		}
	} else if((nMode==1)  ) {						// 指定ﾚｺｰﾄﾞまで保存
		for(l=0;l<pItem->lDispCnt;l++){				// ﾛｷﾞﾝｸﾞ数分ﾙｰﾌﾟ
			if( (l<=lRecord) ) {		// 指定ﾚｺｰﾄﾞまで保存
				if( TrendValuSave(pHandle,&ulAddr,nGroup,l,pItem, pItemR) < 0 ) {
					return(-1);
				}
			}
		}
	}

	
	// 指定グループの＄L保存用ヘッダを保存
	lSize = TrendMemoryCapacity(pHandle,nGroup,pData);	// $L最大格納ｻｲｽﾞを求める
	ulAddr=*pulTop;										// ｻﾌﾞﾍｯﾀﾞ先頭ｱﾄﾞﾚｽ保持
	if(nSaveOption & 1){
		memset(&sHead,0,sizeof(sHead));
		sHead.lSize = lSize;							// $L格納ｻｲｽﾞ
		sHead.lDispCnt = pItem->lDispCnt;				// 最大点数
		if(pItemR->nRinged){							// ﾘﾝｸﾞしている
			sHead.lLogCnt = pItem->lDispCnt;			// ﾛｷﾞﾝｸﾞ点数
		} else {										// ﾘﾝｸﾞしていない
			sHead.lLogCnt = pItemR->lHead+1;			// ﾛｷﾞﾝｸﾞ点数
		}
		sHead.lHead = pItemR->lHead;					// 最新ﾛｸﾞ位置
		sHead.nGroup = (short)nGroup;					// ｸﾞﾙｰﾌﾟ番号
		sHead.nAddressCnt = pItem->nNum;				// ｱﾄﾞﾚｽ個数
		sHead.nCsvNo = pItemR->nCsvNo;					// CSV保存用連番
		sHead.lCsvHead = pItemR->lCsvHead;				// CSV保存用位置
		if( !PNLSetSRAM_L(pHandle, *pulTop, sizeof(sHead)/sizeof(short),(PSHORT)&sHead) ) {
			return (-1);
		}
	}
	/// 次のｸﾞﾙｰﾌﾟの先頭にｱﾄﾞﾚｽを移動する
	*pulTop+=(sizeof(sHead)/sizeof(short))+(lSize/sizeof(short));
	return (lSize);
}


//
/*
// MODULE   : TrendMemorySave
// ABSTRACT : SRAMへ保存する
// FUNCTION : 
// NOTE     : 
// RETURN   : 0:OK -1:NG
//	          
// CREATE   : 00-9-28    K.Konomi
// UPDATE   : none
*/
/**
 * @todo 1. 2004.02.18 NSV6: 常時ﾛｸﾞ点数拡張に伴い格納形式変更
*/
int TrendMemorySave(void *pHandle,		/* (i) handle */
						 int nGroup,			/* (i) group no. -1:all */
						 long lRecord,			/* (i) >=0 指定recordのみ -1:headerのみ */
						 int bHeaderSave,		/* (i) 0:header saveしない 1:sub header saveする 2:header saveする 4:指定ﾚｺｰﾄﾞまで保存*/
						 PPANEL_DLOG_RUN pData) /* (i) trend data head */
{
	int i,j,k;
	long lCnt, lSize;
	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR;	
	PANEL_DLOG_SUB_HEAD4L sHead;
	ULONG ulTop, ulMax,ulTop0,ulTopHead;

	ASSERT(pData != NULL);
	ASSERT(0);

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	if( !pData ) { return (-1); }

	/// Ver6以降、$L領域を初期化する場合、$Lｸﾘｱｰ関数を呼び出す
	if( (pData->head.wVersion >= PANEL_DLOG_RUN_VERSION_6) && (lRecord < 0)  ) {// ﾚｺｰﾄﾞが0以下の場合ｸﾘｱ指定
		return ( TrendMemoryClear(pHandle,nGroup,pData) );
	}

	/// ＄Lへのデータログ書込み位置の先頭アドレス取得
	PNLInfoSRAM_L(pHandle,LDATA_LOG_NO, &ulTop, &ulMax, 0);
	ulHeadTop = ulTop;

	if(bHeaderSave & 2){							// ﾍｯﾀﾞ部保存
		ASSERT(0);
		if( !PNLSetSRAM_L(pHandle,ulTop, sizeof(PANEL_DLOG)/sizeof(short),(PSHORT)&pData->head) ) {
			return -1;
		}
	}
	ulTop += (sizeof(PANEL_DLOG)/sizeof(short));	// ﾍｯﾀﾞｻｲｽﾞ分先頭ﾎﾟｲﾝﾀ移動
	// グループ数分ループする
	for(i=0;i<pData->head.lItemNum;i++){
		//pItem = &pData->pItem[i];
		//pItemR = &pData->pItemR[i];
		pItem = ((PPANEL_DLOG_ITEM)( (char *)pData + pData->offSetItem))+i ;// [NSV3 Porting]
		pItemR = ((PPANEL_DLOG_ITEM_RUN)( (char *)pData + pData->offSetItemR))+ i;//[NSV3 Porting]
		if(pItem->nNum == 0 || pItem->nSave != 0) continue;
		
		/// todo 1. NSV6:Ver6以降で周期の場合、新格納形式で保存する
		if( (pData->head.wVersion >= PANEL_DLOG_RUN_VERSION_6) ) {
			// グループ指定でグループが違う場合は次のグループへ
			if(nGroup>=0 && nGroup != i || pItemR->nCsvOut ){
				/// 次のｸﾞﾙｰﾌﾟの先頭にｱﾄﾞﾚｽを移動する
				lSize = TrendMemoryCapacity(pHandle,i,pData);	// $L最大格納ｻｲｽﾞを求める
				ulTop+=(sizeof(sHead)/sizeof(short))+(lSize/sizeof(short));
				continue;
			}
			/// $L新格納形式保存
			/// PANEL_DLOG 
			/// PANEL_DLOG_SUB_HEAD4L
			/// time_t  pItemR->fTime*lCnt
			/// WORD    pItemR->wTick*lCnt
			/// 2/4Byte [logdata*pItem->nNum]*lCnt
			// 指定グループの先頭位置を算出
			if( TrendMemorySaveV6(pHandle,	i, lRecord, bHeaderSave, &ulTop, pItem, pItemR) < 0 ) {
				return -1;
			}
		} else {
			/// $L格納形式
			/// PANEL_DLOG 
			/// PANEL_DLOG_SUB_HEAD4L
			/// time_t  pItemR->fTime*lCnt
			/// NUM_NUM pItemR->numrLogData*lCnt*pItem->nNum
			if(pItemR->nRinged){
				lCnt = pItem->lDispCnt;
			} else {
				lCnt = pItemR->lHead+1;
			}
			memset(&sHead,0,sizeof(sHead));
			sHead.lSize = pItem->lDispCnt*(sizeof(time_t)+sizeof(NUM_NUM)*pItem->nNum);
			sHead.lDispCnt = pItem->lDispCnt;
			sHead.lLogCnt = lCnt;
			sHead.lHead = pItemR->lHead;
			sHead.nGroup = (short)i;
			sHead.nAddressCnt = pItem->nNum;
			ulTop0 = ulTop + (sizeof(sHead)+sHead.lSize)/sizeof(short);
													// 次の$L格納位置
			ulTopHead = ulTop;						// ｻﾌﾞﾍｯﾀﾞ$L格納位置保存

			// グループ指定でグループが違う場合は次のグループへ
			if(nGroup>=0 && nGroup != i || pItemR->nCsvOut ){
				ulTop = ulTop0;							// 次の$L格納位置
				continue;
			}

			// 指定グループの先頭位置を算出
			ulTop += sizeof(sHead)/sizeof(short);
			
			// ログ時間を保存
			for(j=0;j<lCnt;j++){
				if(j == lRecord || lRecord== -2){
					ASSERT(0);
					if( !PNLSetSRAM_L(pHandle,ulTop, sizeof(time_t)/sizeof(short),(PSHORT)&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[j]) ) {	//[NSV3 Porting]
						return -1;
					}
					printf("TrendTMemorySave\toffsetfTime\t%ld\n", ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[j]);	//[NSV3 Porting]
				}
				ulTop += sizeof(time_t)/sizeof(short);
			}
			// ログデータの保存位置を算出する
			for(;j<pItem->lDispCnt;j++){
				ulTop += sizeof(time_t)/sizeof(short);
			}

			// ログデータを保存
			for(j=0;j<lCnt;j++){
				if(j == lRecord || lRecord== -2){
					ASSERT(0);
					if( !PNLSetSRAM_L(pHandle,ulTop, (sizeof(NUM_NUM)*pItem->nNum)/sizeof(short),
										(PSHORT)&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[j*pItem->nNum]) ) {	//[NSV3 Porting]
						return -1;
					}
					if(lRecord != -2) break;
				}
				ulTop += (sizeof(NUM_NUM)*pItem->nNum)/sizeof(short);
			}
			// 指定グループの＄L保存用ヘッダを保存
			if(bHeaderSave & 1){
				// headerはデータを書いた後に更新する
				ASSERT(0);
				if( !PNLSetSRAM_L(pHandle,ulTopHead, sizeof(sHead)/sizeof(short),(PSHORT)&sHead) ) {
					return -1;
				}
			}
			ulTop = ulTop0;
		}
	}
	return(0);
}

