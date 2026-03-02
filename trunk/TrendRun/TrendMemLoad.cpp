/*
 *@file TrendMemLoad.cpp
 *データログ常時ログ用＄Lからロギングデータを読み出す処理を行う関数群
*/
// @(h) TrendMemLoad.cpp 2004.02.19 New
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
 * 新格納形式で保存されている情報を＄Lから読出す関数です。\n
 * 
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param int nGroup \n
 *         I: グループ番号
 * @param ULONG *pulTop \n
 *         I/O: $L格納位置
 * @param PANEL_DLOG DLogHead \n
 *         I: データログヘッダ情報
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定情報
 * @param PPANEL_DLOG_ITEM_RUN pItemR \n
 *         I: ラン専用データログ情報
 * @return int 0:OK / -1:NG
 * @see TrendMemoryLoad()
 * @note 
*/
/**
 * 時刻データ読出用サブ関数
 * @note 
*/
static long TrendTimeLoad(void *pHandle,ULONG *pulTop,
							PPANEL_DLOG_SUB_HEAD4L sHead,PPANEL_DLOG_ITEM_RUN pItemR)
{
	long	lSize;
	ULONG	ulAddr;
	long	l;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	/// 初期処理
	ulAddr = *pulTop;									// $L時刻保存先頭ｱﾄﾞﾚｽ
	*pulTop += (sizeof(time_t)/sizeof(short))*sHead->lDispCnt;// 次のﾃﾞｰﾀ保存位置へ

	/// $Lから時刻データ取り出す
	lSize = (sizeof(time_t)/sizeof(short))*sHead->lLogCnt;
	if( !PNLGetSRAM_L(pHandle, ulAddr, lSize,(PSHORT)&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0]) ) {		//[NSV3 Porting]
		return -1;
	}
	lSize = sizeof(time_t)*sHead->lDispCnt;			// 返すﾃﾞｰﾀｻｲｽﾞは、全点数分のｻｲｽﾞで返す
	return(lSize);
}

/**
 * Tickデータ読出用サブ関数
 * @note 
*/
static long TrendTickLoad(void *pHandle,ULONG *pulTop, 
							PPANEL_DLOG_SUB_HEAD4L sHead,PPANEL_DLOG_ITEM_RUN pItemR)
{
	long	lSize;
	ULONG	ulAddr;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	/// 初期処理
	if( !((pItemR->offsetwTick))  ) {							// Tickﾃﾞｰﾀなし→処理なし //[NSV3 Porting] changes related to DataLog
		return(0);
	}
	
	ulAddr = *pulTop;									// $L Tick保存先頭ｱﾄﾞﾚｽ
	*pulTop += (sizeof(WORD)/sizeof(short))*sHead->lDispCnt;// 次のﾃﾞｰﾀ保存位置へ

	/// $Lから時刻データ取り出す
	lSize = (sizeof(WORD)/sizeof(short))*sHead->lLogCnt;
	if( !PNLGetSRAM_L(pHandle, ulAddr, lSize,(PSHORT)&((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0]) ) {		//[NSV3 Porting]
		return -1;
	}
	lSize = sizeof(WORD)*sHead->lDispCnt;			// 返すﾃﾞｰﾀｻｲｽﾞは、全点数分のｻｲｽﾞで返す
	return(lSize);
}

/**
 * ログデータ読出用サブ関数
*/
static long TrendValuLoad(void *pHandle,ULONG *pulTop,long lRecord, long *plPos,
							PPANEL_DLOG pdHead, PPANEL_DLOG_SUB_HEAD4L psHead, PPANEL_DLOG_ITEM pItem, PPANEL_DLOG_ITEM_RUN pItemR)
{
	long	l, lSize, lCnt, lPos;
	ULONG	ulAddr;
	short	sData;		// short型
	WORD	wData;		// WORD(unsigned short)型
	long	lData;		// long型
	ULONG	ulData;		// unsigned long型
	float	fData;		// float型
	int		i;
	BOOL	bMark=FALSE;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	/// 初期処理
	/// 全体のﾛｷﾞﾝｸﾞ位置を計算する
	lCnt = psHead->lLogCnt;							// log data総数

	/// ロギングデータを＄Lから読出しメモリに展開する
	ulAddr = *pulTop;
	lSize = 0;
	lPos = *plPos;
	/// アドレス個数分保存する
	for(i=0;i<pItem->nNum;i++){
		/// ログデータの属性確認
		if( (pdHead->lLogAttr[(lPos/32)]&(1<<((lPos%32)))) ) {		// ﾋﾞｯﾄがONしているので種別ﾃﾞｰﾀ
			bMark=TRUE;
		} else {
			bMark=FALSE;
		}
		lPos ++;
		/// 格納形式ｻｲｽﾞ分$L保存処理
		switch(pItem->data[i].nDataFormat) {
		case 0:		/* INT(符号付き1word) */
		case 5:		/* BCD(符号無し1word) */
		case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
		case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
			if( lRecord < lCnt ) {
				if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(short)/sizeof(short), (PSHORT)&sData) ) {
					return (-1);
				}
				if(bMark) {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = sData;		//[NSV3 Porting]
				} else {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = DLOG_TYPE_SHORT;		//[NSV3 Porting]
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.sData=sData;		//[NSV3 Porting]
				}
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nValid = 1;		//[NSV3 Porting]
			}
			ulAddr += sizeof(short)/sizeof(short);
			lSize += sizeof(short);
			break;
		case 1:		/* UINT(符号無し1word) */
			if( lRecord < lCnt ) {
				if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(WORD)/sizeof(short), (PSHORT)&wData) ) {
					return (-1);
				}
				if(bMark) {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = wData;		//[NSV3 Porting]
				} else {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = DLOG_TYPE_WORD;		//[NSV3 Porting]
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.wData=wData;		//[NSV3 Porting]
				}
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nValid = 1;		//[NSV3 Porting]
			}
			ulAddr += sizeof(WORD)/sizeof(short);
			lSize += sizeof(WORD);
			break;
		case 2:		/* DINT(符号付き2word) */
		case 6:		/* BCD(符号無し2word) */
		case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
		case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
			if( lRecord < lCnt ) {
				if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(long)/sizeof(short), (PSHORT)&lData) ) {
					return (-1);
				}
				if(bMark) {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = lData;		//[NSV3 Porting]
				} else {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = DLOG_TYPE_LONG;		//[NSV3 Porting]
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.lData=lData;		//[NSV3 Porting]
				}
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nValid = 1;		//[NSV3 Porting]
			}
			ulAddr += sizeof(long)/sizeof(short);
			lSize += sizeof(long);
			break;
		case 3:		/* UDINT(符号無し2word) */
			if( lRecord < lCnt ) {
				if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(ULONG)/sizeof(short), (PSHORT)&ulData) ) {
					return (-1);
				}
				if(bMark) {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = ulData;		//[NSV3 Porting]
				} else {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = DLOG_TYPE_ULONG;		//[NSV3 Porting]
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.ulData=ulData;		//[NSV3 Porting]
				}
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nValid = 1;		//[NSV3 Porting]
			}
			ulAddr += sizeof(ULONG)/sizeof(short);
			lSize += sizeof(ULONG);
			break;
		case 4:		/* real(float) */
			if( lRecord < lCnt ) {
				if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(float)/sizeof(short), (PSHORT)&fData) ) {
					return (-1);
				}
				if(bMark) {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = fData;		//[NSV3 Porting]
				} else {
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nType  = DLOG_TYPE_FLOAT;		//[NSV3 Porting]
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].data.fData=fData;		//[NSV3 Porting]
				}
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lRecord*pItem->nNum+i)].nValid = 1;		//[NSV3 Porting]
			}
			ulAddr += sizeof(float)/sizeof(short);
			lSize += sizeof(float);
			break;
		}
	}
	*pulTop=ulAddr;
	*plPos=lPos;
	return (lSize);
}
///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @todo 1. 2006.03.16 [NSV626B] SPU対応
*  @note    2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 */
long TrendMemoryLoadV6(void *pHandle,int nGroup,ULONG *pulTop,
							PPANEL_DLOG pdHead, PPANEL_DLOG_ITEM pItem,PPANEL_DLOG_ITEM_RUN pItemR,PPANEL_DLOG_RUN pData)
{
	int i;
	long 	l,lSize,lPos;
	ULONG	ulAddr;
	PANEL_DLOG_SUB_HEAD4L sHead;
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	/// $L格納形式
	/// PANEL_DLOG 
	/// PANEL_DLOG_SUB_HEAD4L
	/// time_t       pItemR->fTime
	/// WORD         pItemR->wTick
	/// 2/4Byte      pItemR->numrLogData*lCnt*pItem->nNum(STOP/START/ENDの時なし)
	ulAddr=*pulTop;
	lSize=0;
	// 指定グループの先頭位置からサブヘッダ情報読出し
	if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(sHead)/sizeof(short),(PSHORT)&sHead) ) {
		return (-1);
	}
	if(sHead.nGroup != nGroup){
		return (-1);
	}
//printf("TrendMemoryLoadV6 ulTop=%d,nGroup=%d,lHead=%d,nCsvNo=%d,lScvHead=%d\n",ulAddr,sHead.nGroup,sHead.lHead,sHead.nCsvNo,sHead.lCsvHead);
	ulAddr += sizeof(sHead)/sizeof(short);

	if(pItem->nType == 0){					// 周期毎
		/// todo 1. SPU処理時はTICK付きで処理する
		if( pData->bSpuFlag ) {
			/// 時刻ﾃﾞｰﾀ取得
			lSize += TrendTimeLoad(pHandle,&ulAddr,&sHead,pItemR);
			/// Tickﾃﾞｰﾀ取得
			lSize += TrendTickLoad(pHandle,&ulAddr,&sHead,pItemR);
		} else {
			if((pItem->lInterval % 10) == 0){	// ログ周期の小数点以下が0.5でない
				/// 時刻ﾃﾞｰﾀ取得
				lSize += TrendTimeLoad(pHandle,&ulAddr,&sHead,pItemR);
			}else{								// ログ周期の小数点以下が0.5である
				/// 時刻ﾃﾞｰﾀ取得
				lSize += TrendTimeLoad(pHandle,&ulAddr,&sHead,pItemR);
				/// Tickﾃﾞｰﾀ取得
				lSize += TrendTickLoad(pHandle,&ulAddr,&sHead,pItemR);
			}
		}
	}else{									// ｲﾍﾞﾝﾄ
		/// 時刻ﾃﾞｰﾀ取得
		lSize += TrendTimeLoad(pHandle,&ulAddr,&sHead,pItemR);
	}
	/// ﾛｸﾞﾃﾞｰﾀ取得
	lPos = 0;
	if( sHead.nGroup > 0 ) {
		for(i=0;i<sHead.nGroup;i++) {
			lPos += TrendMemoryLogCount(pHandle,i,pData);
		}
	}
	for(l=0;l<pItem->lDispCnt;l++){
		lSize += TrendValuLoad(pHandle,&ulAddr,l,&lPos,pdHead,&sHead,pItem, pItemR);
	}
	*pulTop=ulAddr;

	pItemR->lHead = sHead.lHead;
	pItemR->nRinged = (sHead.lHead == sHead.lLogCnt-1)? 0:1;
	pItemR->nCsvNo = sHead.nCsvNo;					// CSV追加保存用連番取得
	pItemR->lCsvHead=sHead.lCsvHead;				// CSV追加保存用開始位置取得
	if(pItemR->nCsvNo>0) {
		pItemR->nCsvAdd=1;							// CSV追加書込み中
	}else{
		pItemR->nCsvAdd=0;							// CSV新規作成
	}
	// saveされているデータサイズと今のデータサイズがずれていたら読み込まない
	if( (sHead.lSize != lSize) ||
		(sHead.lDispCnt != pItem->lDispCnt) ||
		(sHead.nAddressCnt != pItem->nNum) ){
		return (-1);
	}
	return(0);
}

/*
// MODULE   : TrendMemoryLoad
// ABSTRACT : SRAMから前回終了時のデータを読み出す
// FUNCTION : 
// NOTE     : 
// RETURN   : 0:OK -1:NG
//	          
// CREATE   : 00-9-28    K.Konomi
// UPDATE   : none
*/
/**
 * @todo 1. 2004.02.18 NSV6: 常時ﾛｸﾞ点数拡張に伴い変更された格納形式から展開する
*/
int TrendMemoryLoad(void *pHandle,PPANEL_DLOG_RUN pData)		/* (i) handle */
{
	int i,j,k;
	long lCnt;
	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR;	
	PANEL_DLOG_SUB_HEAD4L sHead;
	PANEL_DLOG dHead;
	ULONG ulTop, ulMax,ulTop0;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	// データログ用の$L先頭位置取り出し
	ASSERT(0);
	PNLInfoSRAM_L(pHandle,LDATA_LOG_NO, &ulTop, &ulMax, 0);

	// データログヘッダ取り出し
	ASSERT(0);
	if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(PANEL_DLOG)/sizeof(short),(PSHORT)&dHead) ) {
		return -1;
	}

	ASSERT(pData != NULL);

	// saveされているデータと今のデータではグループ数が異なるため読み込まない
	if(dHead.lItemNum != pData->head.lItemNum){
		TRACE1(("Trend data mismatch Sram=%d Current=%d\n",
				dHead.lItemNum, pData->head.lItemNum));
		return -1;
	}
	// 2004.08.04 ﾃﾞｰﾀﾛｸﾞ定期保存時、再起動でCSV番号が初期化されてしまう不具合修正
	memcpy(&pData->head,&dHead,sizeof(PANEL_DLOG));
	
	// データログのグループ情報先頭位置算出
	ulTop += (sizeof(PANEL_DLOG)/sizeof(short));
	// グループ数分ループする
	for(i=0;i<pData->head.lItemNum;i++){
		//pItem = &pData->pItem[i];
		//pItemR = &pData->pItemR[i];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+ i;//[NSV3 Porting]
		if(pItem->nNum == 0 || pItem->nSave != 0){	// 読む必要なし
			continue;
		}
		// read SRAM sub head
		/// todo 1. NSV6:Ver6以降、新格納形式で保存する
		if( (pData->head.wVersion >= PANEL_DLOG_RUN_VERSION_6) ) {
			/// $L新格納形式保存
			if( TrendMemoryLoadV6(pHandle,	i, &ulTop, &dHead, pItem, pItemR, pData) < 0 ) {
				return (-1);
			}
		} else {
			ASSERT(0);
			if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(sHead)/sizeof(short),(PSHORT)&sHead) ) {
				return -1;
			}
			// saveされているデータと今のデータがずれていたら読み込まない
			if(sHead.nGroup != i){
				TRACE1(("Trend data mismatch Sram gr=%d Current gr=%d\n",
						sHead.nGroup, i));
				return (-1);
			}
			// saveされているデータサイズと今のデータサイズがずれていたら読み込まない
			if(sHead.lSize != pItem->lDispCnt*(sizeof(time_t)+sizeof(NUM_NUM)*pItem->nNum) ||
				sHead.lDispCnt != pItem->lDispCnt ||
				sHead.nAddressCnt != pItem->nNum){
				ulTop += (sizeof(sHead)+sHead.lSize)/sizeof(short);
				TRACE1(("Trend data size mismatch gr%d\n", i));
				continue;
			}
			
			// 現在のグループのデータログ点数を取得
			lCnt = sHead.lLogCnt;	// log data総数

			ulTop0 = ulTop+(sizeof(sHead)+sHead.lSize)/sizeof(short);	// next group
			ulTop += sizeof(sHead)/sizeof(short);
			// 現在のグループの時間情報取得
			ASSERT(0);
			if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(time_t)*lCnt/sizeof(short),(PSHORT)&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0]) ) {		//[NSV3 Porting]
				return -1;
			}
			printf("TrendMemoryLoad\toffsetfTime\t%ld\n", ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0]);		//[NSV3 Porting]
			ulTop += sizeof(time_t)*sHead.lDispCnt/sizeof(short);
			// 現在のグループのログデータ取得
			ASSERT(0);
			if( !PNLGetSRAM_L(pHandle,ulTop, (sizeof(NUM_NUM)*pItem->nNum*lCnt)/sizeof(short),
									(PSHORT)&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[0]) ) {		//[NSV3 Porting]
				return (-1);
			}
			pItemR->lHead = sHead.lHead;
			pItemR->nRinged = (sHead.lHead == sHead.lLogCnt-1)? 0:1;
			ulTop = ulTop0;
			TRACE1(("Trend data read OK gr%d head=%d ring=%d\n",
					i, pItemR->lHead, pItemR->nRinged));
		}
	}
	return(0);
}



/**
 * データログの値を生成・保存する関数です。\n
 * @param void *pHandle \n
 * 			I:ハンドル
 * @param PANEL_DLOG pHead \n
 * 			I:ヘッダ情報
 * @param int nGroup \n
 *         I: グループ番号
 * @param long lTop \n
 * 			I:取得する先頭データの＄Lアドレス(時刻データの先頭を指す)
 * @param long lHead \n
 * 			I:取得するデータ位置
 * @param int nType \n
 * 			I:取得するデータタイプ（1=時刻ﾃﾞｰﾀ,2=Tickﾃﾞｰﾀ,4=ﾛｷﾞﾝｸﾞﾃﾞｰﾀ）
 * @param time_t *pfTime \n
 * 			O:取得した時刻データ
 * @param time_t *pwTick \n
 * 			O:取得したTickデータ
 * @param NUM_NUM *numrLogData \n
 * 			O:取得したロギングデータ（最大16個）
 *
 * @return long ﾊﾞｲﾄ数 (0=:ﾃﾞｰﾀなし/ 0>：ﾃﾞｰﾀあり/ 0<：$Lからの取り出し失敗) \n
 *              
 * @see TrnedCSVOutInVAddressToHTime(), TrendCSVOutInVTimeToHAddress()
 * @todo 
 * @note 2003.03.03 [NSV6]ﾃﾞｰﾀﾛｸﾞCSV出力を$Lのﾃﾞｰﾀから出力するために追加
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 */
long TrendMemoryPosLoad(void *pHandle,PPANEL_DLOG pHead, int nGroup, 
						long lTop, long lHead,int nType,
						time_t *pfTime, WORD *pwTick, NUM_NUM *numrLogData )
{
	int i;
	long   l, lSize, lPos;
	ULONG  ulAddr, ulWk;
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;	
	BOOL	bMark=FALSE;
	short	sData;		// short型
	WORD	wData;		// WORD(unsigned short)型
	long	lData;		// long型
	ULONG	ulData;		// unsigned long型
	float	fData;		// float型

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	if( !pData ) { return (-1); }
	if( nGroup<0 || nGroup>=DLOG_GROUP_MAX) { return (-1); }
	//pItem = &pData->pItem[nGroup];
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nGroup ;//[NSV3 Porting]
	if( !pItem ) { return (-1); }

	*pfTime=0;
	*pwTick=0;
	memset(numrLogData,0,(sizeof(NUM_NUM)*DLOG_ADDRESS_MAX));
	lSize = 0;
	if( nType&1 ) {
		// ログ時間を取り出す
		ulAddr = lTop+((sizeof(time_t)/sizeof(short))*lHead);
//printf("TrendMemoryPosLoad time ulAddr=%d\n",ulAddr);
		if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(time_t)/sizeof(short),(PSHORT)pfTime) ) {
			return (-1);
		}
		lSize = sizeof(time_t);
	}
	if ( nType&2 ){
		// Tick時間を取り出す
		*pwTick=0;
		lSize = 0;
		if(pItem->nType==0) {
			if( (pHead->wVersion >= PANEL_DLOG_RUN_VERSION_6) && ((pItem->lInterval%10)||pData->bSpuFlag)  ) {		// 0.5秒周期時Tick保存
				ulAddr = lTop+((sizeof(time_t)/sizeof(short))*pItem->lDispCnt)+((sizeof(WORD)/sizeof(short))*lHead);
//printf("TrendMemoryPosLoad tick ulAddr=%d\n",ulAddr);
				if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(WORD)/sizeof(short),(PSHORT)pwTick) ) {
					return -1;
				}
				lSize = sizeof(WORD);
			}
		}
	}
	if ( nType & 4) {
		/// 指定ｱﾄﾞﾚｽ位置を探す Part1:時刻データ分移動
		ulAddr = lTop+((sizeof(time_t)/sizeof(short))*pItem->lDispCnt);
		/// ロギングデータを取り出し、格納形式毎にデータセットする
		if( (pHead->wVersion < PANEL_DLOG_RUN_VERSION_6) ) {
			/// Ver5までの格納形式対応
			/// 指定ｱﾄﾞﾚｽ位置を探す Part2:指定レコードまで移動
			ulAddr += (sizeof(NUM_NUM)*pItem->nNum*lHead)/sizeof(short);
			if( !PNLGetSRAM_L(pHandle,ulAddr, (sizeof(NUM_NUM)*pItem->nNum)/sizeof(short),
									(PSHORT)&numrLogData[0]) ) {
				return (-1);
			}
			lSize = (sizeof(NUM_NUM)*pItem->nNum);
		} else {
			/// Ver6以降の新格納形式対応
			/// 指定ｱﾄﾞﾚｽ位置を探す Part2:Tickデータがあればその分移動
			if( (pItem->nType==0) && ((pItem->lInterval%10)||pData->bSpuFlag)  ) {		// 0.5秒周期時Tick保存
				ulAddr += ((sizeof(WORD)/sizeof(short))*pItem->lDispCnt);
			}
			/// 指定ｱﾄﾞﾚｽ位置を探す Part3:指定レコードまで移動
			lPos = 0;
			if( nGroup > 0 ) {
				for(i=0;i<nGroup;i++) {
					lPos += TrendMemoryLogCount(pHandle,i,pData);
				}
			}
			if( lHead > 0 ) {
				for(i=0,ulWk=0;i<pItem->nNum;i++){
					switch(pItem->data[i].nDataFormat) {
					case 0:		/* INT(符号付き1word) */
					case 5:		/* BCD(符号無し1word) */
					case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
					case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
						ulWk += sizeof(short)/sizeof(short);
						break;
					case 1:		/* UINT(符号無し1word) */
						ulWk += sizeof(WORD)/sizeof(short);
						break;
					case 2:		/* DINT(符号付き2word) */
					case 6:		/* BCD(符号無し2word) */
					case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
					case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
						ulWk += sizeof(long)/sizeof(short);
						break;
					case 3:		/* UDINT(符号無し2word) */
						ulWk += sizeof(ULONG)/sizeof(short);
						break;
					case 4:		/* real(float) */
						ulWk += sizeof(float)/sizeof(short);
						break;
					}
				}
				ulAddr += ulWk*lHead;
				lPos += (pItem->nNum*lHead);
			}
//printf("TrendMemoryPosLoad Val ulAddr=%d,lPos=%d\n",ulAddr,lPos);
			for(i=0;i<pItem->nNum;i++,lPos++){
				if( (pHead->lLogAttr[lPos/32]&(1<<(lPos%32))) ) {		// ﾋﾞｯﾄがONしているので種別ﾃﾞｰﾀ
					bMark=TRUE;
				} else {
					bMark=FALSE;
				}
				
				/// 格納形式ｻｲｽﾞ分$L保存処理
				switch(pItem->data[i].nDataFormat) {
				case 0:		/* INT(符号付き1word) */
				case 5:		/* BCD(符号無し1word) */
				case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
				case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
					if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(short)/sizeof(short), (PSHORT)&sData) ) {
						return (-1);
					}
//printf("$L-valLoad addr[%d],rec[%d,%d],short val[%d]\n",ulAddr,lHead,i,sData);
					if(bMark) {
						numrLogData[i].nType  = sData;
					} else {
						numrLogData[i].nType  = DLOG_TYPE_SHORT;
						numrLogData[i].data.sData=sData;
					}
					numrLogData[i].nValid = 1;
					ulAddr += sizeof(short)/sizeof(short);
					lSize += sizeof(short);
					break;
				case 1:		/* UINT(符号無し1word) */
					if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(WORD)/sizeof(short), (PSHORT)&wData) ) {
						return (-1);
					}
//printf("$L-valLoad addr[%d],rec[%d,%d],word val[%d]\n",ulAddr,lHead,i,wData);
					if(bMark) {
						numrLogData[i].nType  = wData;
					} else {
						numrLogData[i].nType  = DLOG_TYPE_WORD;
						numrLogData[i].data.wData=wData;
					}
					numrLogData[i].nValid = 1;
					ulAddr += sizeof(WORD)/sizeof(short);
					lSize += sizeof(WORD);
					break;
				case 2:		/* DINT(符号付き2word) */
				case 6:		/* BCD(符号無し2word) */
				case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
				case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
					if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(long)/sizeof(short), (PSHORT)&lData) ) {
						return (-1);
					}
//printf("$L-valLoad addr[%d],rec[%d,%d],long val[%d]\n",ulAddr,lHead,i,lData);
					if(bMark) {
						numrLogData[i].nType  = lData;
					} else {
						numrLogData[i].nType  = DLOG_TYPE_LONG;
						numrLogData[i].data.lData=lData;
					}
					numrLogData[i].nValid = 1;
					ulAddr += sizeof(long)/sizeof(short);
					lSize += sizeof(long);
					break;
				case 3:		/* UDINT(符号無し2word) */
					if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(ULONG)/sizeof(short), (PSHORT)&ulData) ) {
						return (-1);
					}
//printf("$L-valLoad addr[%d],rec[%d,%d],ulong val[%d]\n",ulAddr,lHead,i,ulData);
					if(bMark) {
						numrLogData[i].nType  = ulData;
					} else {
						numrLogData[i].nType  = DLOG_TYPE_ULONG;
						numrLogData[i].data.ulData=ulData;
					}
					numrLogData[i].nValid = 1;
					ulAddr += sizeof(ULONG)/sizeof(short);
					lSize += sizeof(ULONG);
					break;
				case 4:		/* real(float) */
					if( !PNLGetSRAM_L(pHandle,ulAddr, sizeof(float)/sizeof(short), (PSHORT)&fData) ) {
						return (-1);
					}
//printf("$L-valLoad addr[%d],rec[%d,%d],float val[%d]\n",ulAddr,lHead,i,fData);
					if(bMark) {
						numrLogData[i].nType  = fData;
					} else {
						numrLogData[i].nType  = DLOG_TYPE_FLOAT;
						numrLogData[i].data.fData=fData;
					}
					numrLogData[i].nValid = 1;
					ulAddr += sizeof(float)/sizeof(short);
					lSize += sizeof(float);
					break;
				}
			}
		}
	}
	return (lSize);
}

/**
 * 本関数は指定したグループの常時ロギングサイズを計算する関数である
 * @param		void *pHandle \n
 *              I:ハンドル
 * @param		int nGroup \n
 *              I:調べるグループ番号(0 - 99)
 * @param		PPANEL_DLOG_RUN pData \n
 *              I:データログラン用情報
 * @return		long データ部$L格納サイズ
 * @see			
 * @note		2004.03.04[NSV6]
*/
long TrendMemoryCapacity(void *pHandle,int nGroup, PPANEL_DLOG_RUN pData)
{
	int i;
	long lSize = 0;
	PPANEL_DLOG_ITEM pItem;	
	
	if( !pData ) { return (0); }
	
	if( (nGroup<0) && (nGroup+1>=pData->head.lItemNum) ){
		return (0);
	}

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	//pItem = &pData->pItem[nGroup];
	pItem = ((PPANEL_DLOG_ITEM)( (char *)pData + pData->offSetItem))+nGroup ;// [NSV3 Porting]
	if(pItem->nNum == 0 || pItem->nSave != 0) {
		return (0);
	}
	
	if( (pData->head.wVersion < PANEL_DLOG_RUN_VERSION_6) ) {
		lSize += (sizeof(time_t) * pItem->lDispCnt);
		for(i=0;i<pItem->nNum;i++){
			lSize += (sizeof(NUM_NUM) * pItem->lDispCnt);	// (格納サイズ * ログ点数)
		}
	} else {
		if(pItem->nType == 0){					// 周期毎
			if((pItem->lInterval % 10) == 0){	// ログ周期の小数点以下が0.5でない
				lSize += (sizeof(time_t) * pItem->lDispCnt);
			}else{								// ログ周期の小数点以下が0.5である
				lSize += ((sizeof(time_t)+sizeof(WORD)) * pItem->lDispCnt);
			}
		}else{									// ｲﾍﾞﾝﾄ
			lSize += (sizeof(time_t) * pItem->lDispCnt);
		}
		for(i=0;i<pItem->nNum;i++){
			switch(pItem->data[i].nDataFormat) {
			case 0:		/* INT(符号付き1word) */
			case 5:		/* BCD(符号無し1word) */
			case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
			case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
				lSize += (sizeof(short) * pItem->lDispCnt);	// (格納サイズ * ログ点数)
				break;
			case 1:		/* UINT(符号無し1word) */
				lSize += (sizeof(WORD) * pItem->lDispCnt);	// (格納サイズ * ログ点数)
				break;
			case 2:		/* DINT(符号付き2word) */
			case 6:		/* BCD(符号無し2word) */
			case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
			case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
				lSize += (sizeof(long) * pItem->lDispCnt);	// (格納サイズ * ログ点数)
				break;
			case 3:		/* UDINT(符号無し2word) */
				lSize += (sizeof(ULONG) * pItem->lDispCnt);	// (格納サイズ * ログ点数)
				break;
			case 4:		/* real(float) */
				lSize += (sizeof(float) * pItem->lDispCnt);	// (格納サイズ * ログ点数)
				break;
			}
		}
	}

	return (lSize);
}

/**
 * 本関数は指定したグループの常時ロギング点数を計算する関数である
 * @param		void *pHandle \n
 *              I:ハンドル
 * @param		int nGroup \n
 *              I:調べるグループ番号(0 - 99/-1:全部 )
 * @param		PPANEL_DLOG_RUN pData \n
 *              I:データログラン用情報
 * @return		long 指定ロギング点数
 * @see			
 * @note		2004.03.04[NSV6]
*/
long TrendMemoryLogCount(void *pHandle,int nGroup, PPANEL_DLOG_RUN pData)
{
	int i;
	long lCnt = 0;
	PPANEL_DLOG_ITEM pItem;	
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	if( !pData ) { return (0); }

	if( nGroup >= 0 ) {
		//pItem = &pData->pItem[nGroup];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nGroup ;//[NSV3 Porting]
		if( (pItem->nNum == 0) || (pItem->nSave != 0) ) { return 0; }
		lCnt=(pItem->nNum*pItem->lDispCnt);
	} else {
		// グループ数分ループする
		for(i=0;i<pData->head.lItemNum;i++){
			//pItem = &pData->pItem[i];
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i ;//[NSV3 Porting]
			if( (pItem->nNum == 0) || (pItem->nSave != 0) ) { continue; }
			
			if( (nGroup>=0) && (nGroup != i) ){
				continue;
			}
			lCnt+=(pItem->nNum*pItem->lDispCnt);
		}
	}
	return lCnt;
}

