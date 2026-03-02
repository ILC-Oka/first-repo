// ============================================================================
// @(h) TrendBatchRead.CPP 	2005.12.27 S.Nakata

// @(s)
//    	SPU対応データログ専用一括読出し用モジュール作成関数

// 修正履歴: 2005/12/27 新規

#include "TrendCommonInclude.h"
/*
#include "nsbs.h"
#define	_OPT_PROTOS
//#include <modes.h>
//#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#include <memory.h>
#include <sys/types.h>

#include <run.h>
#include <ipssrun.h>
#include "pnltrend.h"
#include <host.h>
*/

#define MAX_SPU_READ_SIZE		1000		// SPU取得最大サイズ（Byte）
#define SPU_HEAD_SIZE			(6*2)		// SPUヘッダ部のサイズ（Byte）

#ifdef _LINUX
#else
typedef unsigned long long u_int64;
//typedef u_int64 ULONGLONG ; //TBD
#endif

extern void TrendDataConversion(short nType,NUM_NUM *num);
extern BOOL ExtGetHostName( WORD wHostID, HOST *hData );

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
printf("localtime %02d/%02d/%02d %02d:%02d:%02d.%02d\n",
		SystemTime.wYear,SystemTime.wMonth,SystemTime.wDay,
				SystemTime.wHour,SystemTime.wMinute,SystemTime.wSecond,SystemTime.wMilliseconds);
}

/**
 * 読み出したSPU収集データをデータロギングする関数です。
 * 
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定構造体のポインタ
 * @param PPANEL_DLOG_ITEM_RUN pItemR \n
 *         1: データログ設定ＲＵＮ用構造体のポインタ
 * @param int nFirstRecordOffset\n
 *         1: 先頭レコードオフセット
 * @param int nFinalRecordOffset\n
 *         1: 最終レコードオフセット
 * @param int nFirstRecordOffset\n
 *         1: 先頭レコードオフセット
 * @param int nOverWrite\n
 *         1: オーバライトフラグ
 * @param int nInterval\n
 *         1: SPU周期
 * @return NONE
 * @see 
 * @note 2005.12.27 [NSV626B] SPU対応
*/
//typedef struct _FILETIME {
//    DWORD dwLowDateTime;
//    DWORD dwHighDateTime;
//} FILETIME, *PFILETIME, *LPFILETIME;

static __TIMESTMP__ sub_msec (const __TIMESTMP__ * ts, int msec)
{
#if 0
    ULONGLONG ull = *(const ULONGLONG *)ts;
    ull -= (ULONGLONG)(msec) ;
    return *(__TIMESTMP__ *)&ull;
#else
	__TIMESTMP__ tsRet;
	tsRet.time = ts->time - (msec/1000);
	int32	tick = (int32)ts->tick;
	if( (tick-(msec%1000)) < 0 ) 	{
		tsRet.time--;
		tsRet.tick = (u_int32)(1000+tick-(msec%1000));
	} else {
		tsRet.tick = (u_int32)tick - (msec%1000);
	}
	return tsRet;
#endif
}
static __TIMESTMP__ add_msec (const __TIMESTMP__ * ts, int msec)
{
#if 0
    ULONGLONG ull = *(const ULONGLONG *)ts;
    ull += (ULONGLONG)(msec) ;
//    ull += (ULONGLONG)hour * 60 * 60 * 1000 * 1000 * 10;
    return *(__TIMESTMP__ *)&ull;
#else
	__TIMESTMP__ tsRet;
	tsRet.time = ts->time + (msec/1000);
	tsRet.tick = ts->tick;
	if( (tsRet.tick+(msec%1000)) >= 1000 ) 	{
		tsRet.time++;
		tsRet.tick = (u_int32)((tsRet.tick+(msec%1000))-1000);
	} else {
		tsRet.tick += (u_int32)(msec%1000);
	}
	return tsRet;
#endif
}
void SetSPULogData(	 void *pHandle,
					PPANEL_DLOG_RUN 		pDLog, 
					PPANEL_DLOG_ITEM 		pItem, 
					PPANEL_DLOG_ITEM_RUN 	pItemR)
{
	long 	lHead,lMaxData;
	long 	lHeadRec		= pDLog->lSpuHead;		// SPUﾛｸﾞ格納位置
	int 	nInterval		= pDLog->nSpuInterval;	// SPU周期
	static __TIMESTMP__ 	tsLast;
	int		nRinged			= 0;
	
	WORD nRecordSize		= pDLog->stSpuData.nRecordSize;
	WORD nFirstRecordOffset = pDLog->stSpuData.nFirstRecordOffset;
	WORD nFinalRecordOffset = pDLog->stSpuData.nFinalRecordOffset;
	WORD nOverWrite 		= pDLog->stSpuData.nOverWrite;
	WORD *pData				= pDLog->stSpuData.pData;
	int	j;
	
	lHead = pItemR->lHead;						// ﾛｸﾞ格納先頭位置
	lHead++;									// ﾛｸﾞ格納位置に
	nRinged=pItemR->nRinged;					// ﾘﾝｸﾞﾌﾗｸﾞをｾｯﾄ
	if(lHead >= pItem->lDispCnt){				// ﾛｷﾞﾝｸﾞﾊﾞｯﾌｧがﾘﾝｸﾞしたら先頭ﾛｷﾞﾝｸﾞ位置へ
		lHead = 0;
		nRinged = 1;
	}
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	if( (!lHead && !nRinged) && (!lHeadRec && !nOverWrite)) {	// ﾛｷﾞﾝｸﾞされていない場合、初回の時刻を求める
		_os_getime( &tsLast.time, &tsLast.tick );	// 現在時刻取得
		tsLast.tick = (((DWORD)tsLast.tick&0xFFFF)*CLOCKS_PER_SEC)/1000;
												// msecに変換しておく
DBGLocalTime(&tsLast);
		tsLast = sub_msec(&tsLast,(nInterval*(nFinalRecordOffset-lHeadRec)));
		tsLast.tick = 0;						// 0にしておかないと部品側の表示開始位置がずれる
												// ﾛｷﾞﾝｸﾞ開始時刻をｾｯﾄしておく。
	}
DBGLocalTime(&tsLast);

	/// SPUデータをロギングする
	if( !nOverWrite ) {		/// SPUﾃﾞｰﾀﾘﾝｸﾞしていない
//printf("[%d]Loging lHead[%d],lHeadRec[%d],nFinalRecordOffset[%d]\n",__LINE__,lHead,lHeadRec,nFinalRecordOffset);
		for ( ;lHeadRec<=nFinalRecordOffset;lHead++,lHeadRec++ ) {
			/// SPUﾃﾞｰﾀﾛｷﾞﾝｸﾞ
			for(j=0;j<pItem->nNum;j++){
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMax,&pItemR->numrMax[j], 0);
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMin,&pItemR->numrMin[j], 0);
				(((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData)))[pItem->nNum*lHead+j].data.wData = pData[pItem->nNum*lHeadRec+j];		//[NSV3 Porting]
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nValid = 1;		//[NSV3 Porting]
				TrendDataConversion(pItem->data[j].nDataFormat,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j]);		//[NSV3 Porting]
//printf("[%d]sData=%d\n",pItem->nNum*lHead+j,pItemR->numrLogData[pItem->nNum*lHead+j].data.sData);
				//実数の場合でもlong型と認識してしまうため､型を一致させる ariyoshi
				if(pItem->data[j].nIndirectMax == 1) {
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMax[j]);
				}
				if(pItem->data[j].nIndirectMin == 1) {
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMin[j]);
				}
			}
			/// 時刻をミリ秒単位でセットする
			((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead]=tsLast.time;		//[NSV3 Porting]
			((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead]=(WORD)(tsLast.tick);		//[NSV3 Porting]
			/// ﾛｷﾞﾝｸﾞ側がﾘﾝｸﾞしたかどうか確認
			if (lHead + 1 >= pItem->lDispCnt) {
				pItemR->nRinged = nRinged = 1;
				lHead = 0;
			}
			pItemR->lHead = lHead;
DBGLocalTime(&tsLast);
			/// $Lにロギングデータを格納する
			TrendMemorySave(pHandle,0,lHead,1,pDLog);
			tsLast = add_msec(&tsLast,nInterval);
		}
	} else {				/// SPUﾃﾞｰﾀﾘﾝｸﾞしている
		if( lHeadRec > nFinalRecordOffset ) {	// 最大ﾚｺｰﾄﾞ分までﾃﾞｰﾀ格納
//printf("[%d]Loging lHead[%d],lHeadRec[%d],nRecordCount[%d]\n",__LINE__,lHead,lHeadRec,pDLog->stSpuData.nRecordCount);
			for ( ;lHeadRec<pDLog->stSpuData.nRecordCount;lHead++,lHeadRec++ ) {
				/// SPUﾃﾞｰﾀﾛｷﾞﾝｸﾞ
				for(j=0;j<pItem->nNum;j++){
					IPSSSetNumrData(pHandle,&pItem->data[j].addressLog,&pItemR->numrLog[j], 0);
					IPSSSetNumrData(pHandle,&pItem->data[j].addressMax,&pItemR->numrMax[j], 0);
					IPSSSetNumrData(pHandle,&pItem->data[j].addressMin,&pItemR->numrMin[j], 0);
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].data.wData = pData[pItem->nNum*lHeadRec+j];		//[NSV3 Porting]
					((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nValid = 1;		//[NSV3 Porting]
					TrendDataConversion(pItem->data[j].nDataFormat,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j]);		//[NSV3 Porting]
//printf("[%d]sData=%d\n",pItem->nNum*lHead+j,pItemR->numrLogData[pItem->nNum*lHead+j].data.sData);
					//実数の場合でもlong型と認識してしまうため､型を一致させる ariyoshi
					if(pItem->data[j].nIndirectMax == 1) {
						TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMax[j]);
					}
					if(pItem->data[j].nIndirectMin == 1) {
						TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMin[j]);
					}
				}
				/// 時刻をミリ秒単位でセットする
				((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead]=tsLast.time;		//[NSV3 Porting]
				((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead]=(WORD)(tsLast.tick);		//[NSV3 Porting]
				/// ﾛｷﾞﾝｸﾞ側がﾘﾝｸﾞしたかどうか確認
				if (lHead + 1 >= pItem->lDispCnt) {
					pItemR->nRinged = nRinged = 1;
					lHead = 0;
				}
				pItemR->lHead = lHead;
DBGLocalTime(&tsLast);
				/// $Lにロギングデータを格納する
				TrendMemorySave(pHandle,0,lHead,1,pDLog);
				tsLast = add_msec(&tsLast,nInterval);
			}
//printf("[%d]lHeadRec=%d,nRecordCount=%d\n",__LINE__,lHeadRec,pDLog->stSpuData.nRecordCount);
			if( lHeadRec == pDLog->stSpuData.nRecordCount ) {	// 最終ﾚｺｰﾄﾞなら後なし
				pDLog->lSpuHead	= 0;				// 次回SPUﾛｸﾞ格納位置は、先頭から
				return ;
			}
			lHeadRec = 0;
		}
//printf("[%d]Loging lHead[%d],lHeadRec[%d],nFinalRecordOffset[%d]\n",__LINE__,lHead,lHeadRec,nFinalRecordOffset);
		for ( ;lHeadRec<=nFinalRecordOffset;lHead++,lHeadRec++ ) {
			/// SPUﾃﾞｰﾀﾛｷﾞﾝｸﾞ
			for(j=0;j<pItem->nNum;j++){
				IPSSSetNumrData(pHandle,&pItem->data[j].addressLog,&pItemR->numrLog[j], 0);
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMax,&pItemR->numrMax[j], 0);
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMin,&pItemR->numrMin[j], 0);
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].data.wData = pData[pItem->nNum*lHeadRec+j];	//[NSV3 Porting]
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nValid = 1;	//[NSV3 Porting]
				TrendDataConversion(pItem->data[j].nDataFormat,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j]);	//[NSV3 Porting]
//printf("[%d]sData=%d\n",pItem->nNum*lHead+j,pItemR->numrLogData[pItem->nNum*lHead+j].data.sData);
				//実数の場合でもlong型と認識してしまうため､型を一致させる ariyoshi
				if(pItem->data[j].nIndirectMax == 1) {
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMax[j]);
				}
				if(pItem->data[j].nIndirectMin == 1) {
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMin[j]);
				}
			}
			/// 時刻をミリ秒単位でセットする
			((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead]=tsLast.time;	//[NSV3 Porting]
			((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead]=(WORD)(tsLast.tick);	//[NSV3 Porting]
			/// ﾛｷﾞﾝｸﾞ側がﾘﾝｸﾞしたかどうか確認
			if (lHead + 1 >= pItem->lDispCnt) {
				pItemR->nRinged = nRinged = 1;
				lHead = 0;
			}
			pItemR->lHead = lHead;
DBGLocalTime(&tsLast);
			/// $Lにロギングデータを格納する
			TrendMemorySave(pHandle,0,lHead,1,pDLog);
			tsLast = add_msec(&tsLast,nInterval);
		}
	}
//printf("[%d]Loging End lHead[%d],",__LINE__,lHead);
	if( lHeadRec == pDLog->stSpuData.nRecordCount ) {	// 最終ﾚｺｰﾄﾞなら後なし
		lHeadRec	= 0;				// 次回SPUﾛｸﾞ格納位置は、先頭から
//printf("Reset lHeadRec[%d]\n",lHeadRec);
	} else {
//printf("Set   lHeadRec[%d]\n",lHeadRec);
	}
	/// 次回に備える
	pDLog->lSpuHead	= lHeadRec;			// 次回SPUﾛｸﾞ格納位置セット
}

/**
 * SPU収集データを一括読出したデータロギングする関数です。
 * 
 * @param void *pHandle\n
 *         I: 部品ハンドルのポインタ
 * @param PPANEL_DLOG_RUN pData \n
 *         I: データログＲＵＮ構造体のポインタ
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定構造体のポインタ
 * @param PPANEL_DLOG_ITEM_RUN pItemR \n
 *         1: データログ設定ＲＵＮ用構造体のポインタ
 * @return int 結果(0:読出しなし／0>:読み出し個数)
 * @see 
 * @note 2005.12.27 [NSV626B] SPU対応
*/
int TrendSPUBatchReading( void *pHandle,
						PPANEL_DLOG_RUN pDlog, 
						PPANEL_DLOG_ITEM pItem, 
						PPANEL_DLOG_ITEM_RUN pItemR )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	PPANEL_DLOG_SPU_DATA	pSpuData;
	int nPC=0;
	int nCM=0;
	int		nByteSize;
	long	lOffset,lPointSize;
	int 	i,nMax;
	ADDRESS_NUM addressLog;		///< SPUログアドレス
	POMRON_DEVICE pOmDev;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================
	if( !pDlog->bSpuFlag || !pItem->lMonCnt || pItemR->nStop==1 ) {
		return 0;
	}
	/// ﾛｸﾞｸﾘｱｰ状態のときﾘｾｯﾄ
	if( pItemR->lHead < 0 ) {
		pDlog->lSpuHead = 0;			// SPUﾛｸﾞ格納位置初期化
	}
	/// SPUからデータ収集するアドレスは、LM0から固定とする。
	memcpy(&addressLog,&pItem->data[0].addressLog,sizeof(ADDRESS_NUM));
	pOmDev = (POMRON_DEVICE)&addressLog.data.localdevDev;
	pOmDev->nDev = DEV_LM;
	pOmDev->bBit = 0;
	pOmDev->nBitPos = 0;
	pOmDev->bIndex = 0;
	pOmDev->nIndexNo = 0;
	pOmDev->lAddress = 0;
	/// 一括読出しを行う
	/// 一括読出しの最大は、イーサネット接続の場合1024ﾊﾞｲﾄのため考慮する
	/// SPU HEAD部
	/// int		nRecordSize;				///< ﾚｺｰﾄﾞｻｲｽﾞ(Byte)
	/// int		nRecordCount;				///< ﾚｺｰﾄﾞ数
	/// int		nFirstRecordMemory;			///< 先頭ﾚｺｰﾄﾞのﾒﾓﾘｵﾌｾｯﾄ(CH)
	/// int		nFirstRecordOffset;			///< 先頭ﾚｺｰﾄﾞｵﾌｾｯﾄ
	/// int		nFinalRecordOffset;			///< 最終ﾚｺｰﾄﾞｵﾌｾｯﾄ
	/// int		nOverWrite;					///< ｵｰﾊﾞﾗｲﾄｶｳﾝﾀ(0-0xFFFF)
	/// SPU DATA部
	/// int		*pData;						///< 収集ﾃﾞｰﾀのﾎﾟｲﾝﾀ(nRecordSize*nRecordCount分)
	pSpuData = (PPANEL_DLOG_SPU_DATA)&pDlog->stSpuData;
	long 	lHeadRec		= pDlog->lSpuHead;		// SPUﾛｸﾞ格納位置
	WORD nRecordSize		= pSpuData->nRecordSize;
	WORD nFirstRecordOffset = pSpuData->nFirstRecordOffset;
	WORD nFinalRecordOffset = pSpuData->nFinalRecordOffset;
	WORD nOverWrite 		= pSpuData->nOverWrite;

	/// SPUデータのHEAD部をまず取得した後データ部を取り出しロギングする。
	PNLReadLocalDev(pprgGlobal,nPC,nCM,
					&addressLog, pSpuData, (SPU_HEAD_SIZE/2),0,false);
//	PNLReadLocalDev(pprgGlobal,nPC,nCM,
//						&addressLog, pSpuData, (SPU_HEAD_SIZE/2),0);

//printf("[%d]SPU_DATA nRecordCount[%d],nFirstRecordOffset[%d],nFinalRecordOffset[%d:%d],nOverWrite[%d],lHeadRec[%d]...",__LINE__,
//	pDlog->stSpuData.nRecordCount,nFirstRecordOffset,nFinalRecordOffset,pSpuData->nFinalRecordOffset,nOverWrite,lHeadRec);

	/// 前回と位置が変わっていなければパス
	if( nFinalRecordOffset == pSpuData->nFinalRecordOffset ) {
//printf("前回位置と同じ!!!\n");
		return 0;
	}

	/// SPUクリア時の対策
	if( !nOverWrite && (nFinalRecordOffset<(lHeadRec-1)) ) {
		lHeadRec = pDlog->lSpuHead = 0;
//printf("SPUクリア時の対策!!!\n");
	}

	nRecordSize		= pSpuData->nRecordSize;
	nFirstRecordOffset = pSpuData->nFirstRecordOffset;
	nFinalRecordOffset = pSpuData->nFinalRecordOffset;
	nOverWrite 		= pSpuData->nOverWrite;

	if( nFinalRecordOffset >= pDlog->stSpuData.nRecordCount ) {
//printf("\nSPU 異常!!!(nFirstRecordOffset=%d,nFinalRecordOffset=%d,nRecordCount=%d,nOverWrite=%d)\n",
//nFirstRecordOffset,nFinalRecordOffset,pDlog->stSpuData.nRecordCount,nOverWrite);
		return 0;
	}

//printf("\nOK!!!nFirstRecordOffset[%d],nFinalRecordOffset[%d],nOverWrite[%d],lHeadRec[%d],nRecordSize[%d]\n",
//	nFirstRecordOffset,nFinalRecordOffset,nOverWrite,lHeadRec,nRecordSize);

	if( !nOverWrite ) {				// SPU収集データがリングしていない場合
		nByteSize = ((nFinalRecordOffset-lHeadRec)+1)*nRecordSize;	// SPUﾃﾞｰﾀ取得個数(Byte)
		/// 1回で読み出せるサイズが1000なので越えいている場合は、1000BYTE毎にデータ取得
		if( !(nByteSize%MAX_SPU_READ_SIZE) ) {
			nMax = (nByteSize/MAX_SPU_READ_SIZE);
		} else {
			nMax = (nByteSize/MAX_SPU_READ_SIZE)+1;
		}
		lOffset	 = (SPU_HEAD_SIZE/2)+(lHeadRec*(nRecordSize/2));	// OFFSETはCHで計算
//printf("[%d]PNLReadLocalDev lOffset(%d)=3+(lHeadRec[%d]*nRecordSize[%d]/2),",__LINE__,lOffset,lHeadRec,nRecordSize);
		for(i=0;i<nMax;i++) {
			if( nByteSize>MAX_SPU_READ_SIZE ) {
				lPointSize = (MAX_SPU_READ_SIZE/2);
				nByteSize-=MAX_SPU_READ_SIZE;
			} else {
				lPointSize = (nByteSize/2);
			}
//printf("lPointSize[%d]\n",lPointSize);
			PNLReadLocalDev(pprgGlobal,nPC,nCM,&addressLog, 
							&pSpuData->pData[(lOffset-(SPU_HEAD_SIZE/2))],lPointSize,lOffset,false);
			lOffset+=lPointSize;
		}
	} else {					// SPU収集データがリングしている
		if( lHeadRec > nFinalRecordOffset ) {	// 最大ﾚｺｰﾄﾞ分までﾃﾞｰﾀ格納
			nByteSize = nRecordSize*(pDlog->stSpuData.nRecordCount-lHeadRec);	// SPUﾃﾞｰﾀ最大数
			/// 1回で読み出せるサイズが1000なので越えいている場合は、1000BYTE毎にデータ取得
			if( !(nByteSize%MAX_SPU_READ_SIZE) ) {
				nMax = (nByteSize/MAX_SPU_READ_SIZE);
			} else {
				nMax = (nByteSize/MAX_SPU_READ_SIZE)+1;
			}
			lOffset	 = (SPU_HEAD_SIZE/2)+(lHeadRec*(nRecordSize/2));
//printf("[%d]PNLReadLocalDev lOffset(%d)=3+(lHeadRec[%d]*nRecordSize[%d]/2),",__LINE__,lOffset,lHeadRec,nRecordSize);
			for(i=0;i<nMax;i++) {
				if( nByteSize>MAX_SPU_READ_SIZE ) {
					lPointSize = (MAX_SPU_READ_SIZE/2);
					nByteSize -= MAX_SPU_READ_SIZE;
				} else {
					lPointSize = (nByteSize/2);
				}
//printf("lPointSize[%d]\n",lPointSize);
				PNLReadLocalDev(pprgGlobal,nPC,nCM,&addressLog, 
								&pSpuData->pData[(lOffset-(SPU_HEAD_SIZE/2))],lPointSize,lOffset,false);
				lOffset+=lPointSize;
			}
			nByteSize = (nFinalRecordOffset+1)*nRecordSize;// 先頭から最新SPUﾃﾞｰﾀ取得個数(Byte)
			lOffset	 = (SPU_HEAD_SIZE/2);
//printf("[%d]PNLReadLocalDev lOffset(%d)=3,nByteSize(%d)=nFinalRecordOffset(%d)+1*nRecordSize(%d)",__LINE__,lOffset,nByteSize,nFinalRecordOffset,nRecordSize);
		} else {
			nByteSize = ((nFinalRecordOffset-lHeadRec)+1)*nRecordSize;	// SPUﾃﾞｰﾀ取得個数(Byte)
			lOffset	 = (SPU_HEAD_SIZE/2)+(lHeadRec*(nRecordSize/2));	// OFFSETはCHで計算
//printf("[%d]PNLReadLocalDev lOffset(%d)=3+(lHeadRec[%d]*nRecordSize[%d]/2),",__LINE__,lOffset,lHeadRec,nRecordSize);
		}
		/// 1回で読み出せるサイズが1000なので越えいている場合は、1000BYTE毎にデータ取得
		if( !(nByteSize%MAX_SPU_READ_SIZE) ) {
			nMax = (nByteSize/MAX_SPU_READ_SIZE);
		} else {
			nMax = (nByteSize/MAX_SPU_READ_SIZE)+1;
		}
		for(i=0;i<nMax;i++) {
			if( nByteSize>MAX_SPU_READ_SIZE ) {
				lPointSize = (MAX_SPU_READ_SIZE/2);
				nByteSize-=MAX_SPU_READ_SIZE;
			} else {
				lPointSize = (nByteSize/2);
			}
//printf("lPointSize[%d]\n",lPointSize);
			PNLReadLocalDev(pprgGlobal,nPC,nCM,&addressLog, 
							&pSpuData->pData[(lOffset-(SPU_HEAD_SIZE/2))],lPointSize,lOffset,false);
			lOffset+=lPointSize;
		}
	}
	/// SPUデータをロギングする。
	/// lHeadからnFinalRecordOffsetの位置までロギングする。
	SetSPULogData(pHandle,pDlog,pItem,pItemR);
	
	return(1) ;
}

/**
 * SPUのサンプリングを開始／停止する関数です。
 * 
 * @param void *pHandle\n
 *         I: 部品ハンドルのポインタ
 * @param PPANEL_DLOG_ITEM pItem \n
 *         I: データログ設定構造体のポインタ
 * @param WORD wData \n
 *         I: 1=SPU収集開始/2=SPU収集停止/4=収集データクリア
 * @return int 結果(0:エラー発生／1:成功)
 * @see 
 * @note 2006.03.15 [NSV626B] SPU対応
*/
int TrendSpuControl(  void *pHandle,
					  PPANEL_DLOG_ITEM pItem, 
					  WORD wData )
{
	return 1;
#if 0
	/// 以下処理しなくてもよいようにSPUユニット修正した！！！(2006/03/16)
	ADDRESS_NUM addressLog;		///< SPUログアドレス
	POMRON_DEVICE pOmDev;
	char 	cmd[128];
	HOST	hostData;					// ホスト情報
	BOOL	bRet;

	if( !pHandle || !pItem ) {
		return 0;
	}
	/// SPUからデータ収集するアドレスは、LM0から固定とする。
	memcpy(&addressLog,&pItem->data[0].addressLog,sizeof(ADDRESS_NUM));
	pOmDev = (POMRON_DEVICE)&addressLog.data.localdevDev;
	// ホスト情報取得
	if( !ExtGetHostName(pOmDev->wHostID, &hostData) ) {
		return 0;
	}
	if( wData ) {		/// SPU開始
		sprintf(cmd,"%d,%d,0,010284000B000001%04d,0,0,0,0,$TR30,0",
			hostData.wNetwork,hostData.wNode,wData);
	} else {			/// SPU停止
		return 0;
	}
//printf("TrendSpuControl cmd[%s]\n",cmd);
	if( IPSSSendReciveCommand(pHandle, cmd) < 0 ) {
		return 0 ;
	}
	return 1;
#endif
}
