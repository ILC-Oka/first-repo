/*
 *@file TrendMemClear.cpp
 *常時ログ用の＄Lの初期化を行う関数群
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
/**
 * 新格納形式で保存されている＄L情報を初期化する関数です。\n
 * 
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param int nGroup \n
 *         I: グループ番号(-1:全ログヘッダクリア, >0:指定グループヘッダのみクリア)
 * @return int 0:OK / -1:NG
 * @see 
 * @note 2004.02.27 NSV6:新規作成
*/
int TrendMemoryClear(void *pHandle,int nGroup,PPANEL_DLOG_RUN pData)
{
	int i,j;
	long lPos;
	ULONG  ulTopAddr, ulAddr, ulMax;
	PANEL_DLOG_SUB_HEAD4L 	 sHead;
	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR;	

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	if( !pData ) {
		return (-1);
	}
	if( (pData->head.wVersion < PANEL_DLOG_RUN_VERSION_6) ) {
		if( nGroup < 0 ){							// 全ログクリア
			return(	TrendMemorySave(pHandle,-1,-1,3,pData) ) ;
		} else {									// 指定グループのみクリア
			return( TrendMemorySave(pHandle,nGroup,-1,1,pData) );
		}
	}
	/// ﾃﾞｰﾀﾛｸﾞ先頭ｱﾄﾞﾚｽ取得
	PNLInfoSRAM_L(pHandle,LDATA_LOG_NO, &ulTopAddr, &ulMax, 0);

	/// 全ｸﾘｱｰの場合ﾍｯﾀﾞ部保存し、属性情報も初期化
	if( nGroup<0 ) {
		pData->head.nAllCsvNo=0;				// [NSV6.1]CSV保存番号ｸﾘｱ追加
		memset(&pData->head.nGroupCsvNo[0],0,(sizeof(short)*DLOG_GROUP_MAX));
		memset(pData->head.lLogAttr,0,(DLOG_ALLWAYS_POINTS_MAX/32));
		if( !PNLSetSRAM_L(pHandle,ulTopAddr, sizeof(PANEL_DLOG)/sizeof(short),(PSHORT)&pData->head) ) {
			return -1;
		}
	}else{
		// ｸﾞﾗﾌなし/部品表示中は、対象外
		//pItem = &pData->pItem[nGroup];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nGroup ;//[NSV3 Porting]
		if( (pItem->nNum == 0) || (pItem->nSave != 0) ) { return 0; }	// No6238不具合修正

		/// データ種別がマークの場合、属性ビットに１を立てておく
		/// 全体のﾛｷﾞﾝｸﾞ位置を計算する

		lPos=0;
		for( i=0;i<nGroup;i++ ) {
			lPos+=TrendMemoryLogCount(pHandle,i, pData);
		}
	
		/// 属性を初期化する
//printf("$L-attr(S) Group=%d [%d.%d],lDispCnt=%d\n",nGroup,lPos/32,lPos%32,pItem->lDispCnt);
		for(j=0;j<pItem->lDispCnt;j++){
			for(i=0;i<pItem->nNum;i++,lPos++){
				if( (pData->head.lLogAttr[lPos/32]&(1<<(lPos%32))) ) {
					pData->head.lLogAttr[lPos/32] &= ~(1<<(lPos%32));		// ﾋﾞｯﾄが立っているので落とす
//printf("$L-attr Group=%d off [%d.%d]\n",nGroup,lPos/32,lPos%32);
				}
			}
		}
		if( !PNLSetSRAM_L(pHandle, ulTopAddr, (sizeof(PANEL_DLOG)/sizeof(short)),(PSHORT)&pData->head) ) {
			return (-1);
		}
	}

	ulTopAddr += (sizeof(PANEL_DLOG)/sizeof(short));// ﾍｯﾀﾞｻｲｽﾞ分先頭ﾎﾟｲﾝﾀ移動
	
	/// グループ数分ループし指定グループのサブヘッダを初期化する
	for(i=0;i<pData->head.lItemNum;i++){
		//pItem = &pData->pItem[i];
		//pItemR = &pData->pItemR[i];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+i ;//[NSV3 Porting]
		if(pItem->nNum == 0 || pItem->nSave != 0) continue;

		/// 全ｸﾘｱの場合、ﾍｯﾀﾞが構築されていないことがありｸﾞﾙｰﾌﾟのﾛｸﾞｻｲｽﾞを求める
		sHead.lSize=TrendMemoryCapacity(pHandle,i, pData);
		if(nGroup>=0 && nGroup != i || pItemR->nCsvOut ){
													// 指定ｸﾞﾙｰﾌﾟまでｱﾄﾞﾚｽ位置変更のみ
			/// 次のｸﾞﾙｰﾌﾟ位置にする
			ulTopAddr += sizeof(sHead)/sizeof(short)+(sHead.lSize/sizeof(short));
			continue;
		}
		/// サブヘッダ初期化し保存する
		sHead.lHead = -1;
		sHead.lDispCnt = pItem->lDispCnt;
		sHead.lLogCnt = 0;
		sHead.nGroup = i;
		sHead.nAddressCnt = pItem->nNum;
		sHead.nCsvNo = -1;
		sHead.lCsvHead = 0;
		if( !PNLSetSRAM_L(pHandle, ulTopAddr, sizeof(sHead)/sizeof(short),(PSHORT)&sHead) ) {
			return (-1);
		}
		
		/// 次のｸﾞﾙｰﾌﾟ位置にする
		ulTopAddr += sizeof(sHead)/sizeof(short)+(sHead.lSize/sizeof(short));
	}
	
	return (0);
}

