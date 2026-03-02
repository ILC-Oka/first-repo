// @(h) AlarmClear.cpp 2007.04.21 S.Nakata AlarmRun.cppから分離

//
//	アラームクリア処理
//
//
#if 0
#include "nsbs.h"
#ifdef	_OS9000
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#else //_OS9000
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#endif //_OS9000

#include <run.h>
#include <ipssrun.h>
#include <PnlAlarm.h>
#include <PnlTrend.h>
#include <PnlShare.h>
#include "pnlld.h"

#ifndef _WIN32_WCE
#include <io.h>
#endif
#endif//0
#include "TrendCommonInclude.h"

#define DEL_OFF_FLAG	0x1
#define DEL_CONF_FLAG	0x2

// ==========================================================================
//	関数宣言
// ==========================================================================
int AlmMemorySave(void *pHandle,int nIndex,int nOffset,int bHeaderSave);


/**
* 削除可能なデータかどうかを確認する
*
* @param	PPANEL_ALARM_DATA	ppadAlarm \n
*			I : ｱﾗｰﾑ履歴ﾃﾞｰﾀ
* @param	WORD				wType \n
*			I : BIT_0=ON:ON中削除しない BIT_1=ON:未確認時は削除しない
*
* @return	BOOL \n
*			 TRUE  : 削除可能 \n
*			 FALSE : 削除禁止 \n
*
* @note		NSV700:新規作成
*/
static BOOL ChkAlmDelete( 
	PPANEL_ALARM_DATA	ppadAlarm,
	WORD				wType ){

	/* ﾊﾟﾗﾒｰﾀﾁｪｯｸ */
	if( (ppadAlarm==NULL) ){
		return FALSE;
	}

	/* ON中は削除しない */
	if( (ppadAlarm->fTimeOff==0)  && (wType&DEL_OFF_FLAG) ){
		return FALSE;
	}
	/* 未確認時は削除しない */
	if( (ppadAlarm->nConfirmed==0) && (wType&DEL_CONF_FLAG) ){
		return FALSE;
	}

	return TRUE;
}


/**
* アラーム履歴データの指定レコードを削除する\n
* 機種を取得して必要に応じて文字列を改行する
*
* @param	void	*pHandle \n
*			I : 部品ハンドル
* @param	short	nDataIndex \n
*			I : 履歴データのインデックス番号 \n
*				（MAX_ALARMSIZE以上の場合はｱﾗｰﾑ種別, -1=ｱﾗｰﾑ全選択、-2=ｲﾍﾞﾝﾄ全選択）
*
* @return	short \n
*			 -1 : (パラメータ異常 or メモリ不足) \n
*			  0 : 履歴データ無し \n
*			  1 : 正常終了 \n
*
* @todo 1.	2008.08.05 [NSV8002]$SW40でのｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ対応(nCntFlag追加)
* @todo 2.	2014.04.15 [APT14-001]アラーム履歴が消せなくなる不具合修正
*
* @note		NSV700:新規作成
*/
short AlmLogDataClear( 
		void		*pHandle,
		int			wCheckType,				// 削除ﾀｲﾌﾟ
		int			nDataIndex,				// 0:ｱﾗｰﾑ/1:ｲﾍﾞﾝﾄ
		int			nCntFlag				// todo 1. [NSV8002]履歴に残ったカントを0:無処理/1:ｶｳﾝﾀを１にﾘｾｯﾄ
){
	int i,j;
	PPANEL_ALARM_RUN pparData = NULL;		/* ｱﾗｰﾑ設定情報管理領域 */
	PPANEL_ALARM_DATA ppadAlarm = NULL;		/* ｱﾗｰﾑ履歴ﾃﾞｰﾀ         */
	PPANEL_ALARM_DATA pTempAlarm = NULL;	/* ｱﾗｰﾑ履歴ﾃﾞｰﾀ一時領域 */
	short nMax=0,nHead=0,nOld=0,nRinged=0;
	short nChange = 1;

	/* パラメータチェック */
	if( pHandle==NULL ){ return -1; }

	/* 履歴データ情報を取得 */
	pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
	if( pparData==NULL ){ return -1; }
	ppadAlarm = (PPANEL_ALARM_DATA)pparData->pData[nDataIndex];
	if( ppadAlarm==NULL ){ return -1; }

	nMax      = pparData->nMaxAlarm[nDataIndex];
	nHead     = pparData->nHeadAlarm[nDataIndex];
	nOld      = pparData->nHeadAlarm[nDataIndex] + 1;
	// todo 2. [APT14-001]イベント側がリングしているにも関わらず、アラーム側のリングフラグを参照していたためリングしている分
	// クリアできない件修正
	if(nDataIndex == 0){	/* アラーム履歴 */
		nRinged   = pparData->wFlag & ALARM_DATA_RINGED;
	} else {				/* イベント履歴 */
		nRinged   = pparData->wFlag & EVENT_DATA_RINGED;
	}

	/* 履歴データが無ければ削除処理不要 */
	if( nHead < 0 ){ return 0; }

	/////////////////////////////////////////////////////////////////////////
	/* 履歴データ削除処理 */
	pTempAlarm = (PPANEL_ALARM_DATA)malloc( nMax * sizeof(PANEL_ALARM_DATA) );
	if( pTempAlarm == NULL ){ return -1; }
	j=0;
	/* リングしている場合のみ最新の位置から最後までのデータがある */
	if( nRinged ){
		/* 最古のﾃﾞｰﾀからﾃｰﾌﾞﾙの最後までをコピー */
		for( i=nOld ; i<nMax ; i++ ){
			if( ChkAlmDelete(&ppadAlarm[i],wCheckType) == TRUE ){
				continue;
			}
			///todo 1. [NSV8002]
			if( nCntFlag ) {
				ppadAlarm[i].ulOnCnt = 1;
			}
			memcpy( &pTempAlarm[j], &ppadAlarm[i], sizeof(PANEL_ALARM_DATA) );
			j++;
		}
	}
	/* ﾃｰﾌﾞﾙの先頭から最新までをｺﾋﾟｰ */
	for( i=0 ; i<=nHead ; i++ ){
		if( ChkAlmDelete(&ppadAlarm[i],wCheckType) == TRUE ){
			continue;
		}
		///todo 1. [NSV8002]
		if( nCntFlag ) {
			ppadAlarm[i].ulOnCnt = 1;
		}
		memcpy( &pTempAlarm[j], &ppadAlarm[i], sizeof(PANEL_ALARM_DATA) );
		j++;
	}
	/* 削除済みのﾃﾝﾎﾟﾗﾘﾃﾞｰﾀを履歴ﾃﾞｰﾀの領域に戻す */
	for( i=0 ; i<j ; i++ ){
		memcpy( &ppadAlarm[i], &pTempAlarm[i], sizeof(PANEL_ALARM_DATA) );
	}
	free( pTempAlarm );

	/////////////////////////////////////////////////////////////////////////
	/* 履歴設定情報の管理領域を更新する */
	if(nDataIndex == 0){	/* アラーム履歴 */
		pparData->nHeadAlarm[0] = j-1;
		if( nRinged ){
			pparData->wFlag &= ~ALARM_DATA_RINGED;
		}
		pparData->wFlag |= ALARMH_CHANGED;	/* ｱﾗｰﾑ履歴変化ﾌﾗｸﾞON */
#ifdef _LINUX
		/* ＄Lに履歴データを反映する */
		IPSSSaveDataLog( pHandle, SAVE_ALL_ALARM_INFO );
#endif
	}else{	/* イベント履歴 */
		pparData->nHeadAlarm[1] = j-1;
		if( nRinged ){
			pparData->wFlag &= ~EVENT_DATA_RINGED;
		}
		pparData->wFlag |= EVENTH_CHANGED;	/* ｲﾍﾞﾝﾄ履歴変化ﾌﾗｸﾞON */
#ifdef _LINUX
		/* ＄Lに履歴データを反映する */
		IPSSSaveDataLog( pHandle, SAVE_ALL_EVENT_INFO );
#endif
	}

	return 1;
}


/////////////////////////////////////////////////////////////////////////////
/**
 * AlmClearの説明
 * アラーム／イベントデータをクリアします。 \n
 * @param void *pHandle \n
 *      	I:ハンドル
 * @param short nType \n
 * 			I:クリアタイプ [0:Alarm log,1:Alarm on count 2:event log 3:event on count\n
*							  4:alarm change flag clear]
 *
 * @return int 0：正常完了 -1：異常完了 \n
 *              
 * @see AlmCheck() \n
 *		IPSSClearLog() \n
 *
 * @note		2007.04.21 [NSV700] ｱﾗｰﾑﾗﾝから関数切り出してメンテナンス性あげる
 *
 * @todo 1.	2007.04.21 [NSV700]$SW40でのｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ対応(6,7,8追加)
 * @todo 2.	2008.07.30 [NSV8002]$SW40でのｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ対応(9追加)
 * @todo 3.	2017.02.13 [APT16-017]アラーム発生中にアラーム履歴を初期化すると、$SW18の値が初期化されず、0に戻らなくなる
 * @todo 4.	2017.03.13 [APT16-018]MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正
 */
DllExport void AlmClear(void *pHandle,short nType)
{
	int i=0,j=0;
	int	nIndex=0;
	PPANEL_ALARM_RUN 		pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);

	if(pAlarm==NULL) return;	// no alarm
	if(!pAlarm->pItem) return;

	/// クリアオプションに合わせて履歴クリアする
	switch ( nType ) {
	case 0:		// alarm log clear
		pAlarm->nHeadAlarm[0] = -1;
		pAlarm->wFlag &= (~ALARM_DATA_RINGED);
		pAlarm->wFlag |= ALARMH_CHANGED;
		/* todo 4.	MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		pAlarm->wFlag |= ALARMH_CHANGED_DELAY;
#ifdef _LINUX
		AlmMemorySave(pHandle,0,-1,TRUE);		// SRAM($L)へsave
#endif
		/// [NSV700M] 松下PDP対応
		IPSSResetAlarmMentenanceInfo( pHandle );
		break;
	case 1:			// alarm on count clear
		for(i=0;i<pAlarm->lItemNum;i++){
			if(pAlarm->pItem[i].nClass != EVENT_CLASS_NO){
				pAlarm->pItem[i].ulOnCnt = 0;
/* NS_V11-026,031 アラーム履歴の頻度順が0回で残る件対応 2001.06.12 T.Shimizu↓ */
				pAlarm->pItem[i].nConfirmed = 0;
				pAlarm->pItem[i].nDeleted = 0;
				pAlarm->pItem[i].nFirst = 1;
				// 2003.06.02 NSV5 検知ﾊﾟﾀｰﾝで確認するため、最後のﾌﾗｸﾞをそれぞれ逆にｾｯﾄしておく
				/* todo 3.アラーム発生中にアラーム履歴を初期化すると、$SW18の値が初期化されず、0に戻らなくなるため、処理を削除。*/
#ifdef FILETIME_VERSTION
				memset(&pAlarm->pItem[i].fTimeOn,0,sizeof(FILETIME));
				memset(&pAlarm->pItem[i].fTimeOff,0,sizeof(FILETIME));
#else
				memset(&pAlarm->pItem[i].fTimeOn,0,sizeof(time_t));
				memset(&pAlarm->pItem[i].fTimeOff,0,sizeof(time_t));
#endif
/* NS_V11-026,031 アラーム履歴の頻度順が0回で残る件対応 2001.06.12 T.Shimizu↑ */
			}
		}
		pAlarm->wFlag |= ALARMS_CHANGED;
		/* todo 4.	MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		pAlarm->wFlag |= ALARMS_CHANGED_DELAY;
		break;
	case 2:		// event log clear
		pAlarm->nHeadAlarm[1] = -1;
		pAlarm->wFlag &= (~EVENT_DATA_RINGED);
		pAlarm->wFlag |= EVENTH_CHANGED;
		/* todo 4.	MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		pAlarm->wFlag |= EVENTH_CHANGED_DELAY;
#ifdef _LINUX
		AlmMemorySave(pHandle,1,-1,TRUE);		// SRAM($L)へsave
#endif
		break;
	case 3:		// event on count clear
		for(i=0;i<pAlarm->lItemNum;i++){
			if(pAlarm->pItem[i].nClass == EVENT_CLASS_NO){
				pAlarm->pItem[i].ulOnCnt = 0;
/* NS_V11-026,031 アラーム履歴の頻度順が0回で残る件対応 2001.06.12 T.Shimizu↓ */
				pAlarm->pItem[i].nConfirmed = 0;
				pAlarm->pItem[i].nDeleted = 0;
				pAlarm->pItem[i].nFirst = 1;
				// 2003.06.02 NSV5 検知ﾊﾟﾀｰﾝで確認するため、最後のﾌﾗｸﾞをそれぞれ逆にｾｯﾄしておく
				/* todo 3.アラーム発生中にアラーム履歴を初期化すると、$SW18の値が初期化されず、0に戻らなくなる件対応のため、処理削除。*/
#ifdef FILETIME_VERSTION
				memset(&pAlarm->pItem[i].fTimeOn,0,sizeof(FILETIME));
				memset(&pAlarm->pItem[i].fTimeOff,0,sizeof(FILETIME));
#else
				memset(&pAlarm->pItem[i].fTimeOn,0,sizeof(time_t));
				memset(&pAlarm->pItem[i].fTimeOff,0,sizeof(time_t));
#endif
/* NS_V11-026,031 アラーム履歴の頻度順が0回で残る件対応 2001.06.12 T.Shimizu↑ */
			}
		}
		pAlarm->wFlag |= ALARMS_CHANGED;
		/* todo 4.	MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		pAlarm->wFlag |= ALARMS_CHANGED_DELAY;
		break;
	case 4:		// alarm change flag clear  00.12.13 K.Konomi 
		/* todo 4.	[APT16-018]MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		if((pAlarm->wFlag & (ALARMS_CHANGED+ALARMS_PARTS_GET)) == (ALARMS_CHANGED+ALARMS_PARTS_GET) ){
			pAlarm->wFlag &= ~(ALARMS_CHANGED+ALARMS_PARTS_GET);
		}
		/* todo 4.	[APT16-018]MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		if((pAlarm->wFlag & (ALARMH_CHANGED+ALARMH_PARTS_GET)) == (ALARMH_CHANGED+ALARMH_PARTS_GET) ){
			pAlarm->wFlag &= ~(ALARMH_CHANGED+ALARMH_PARTS_GET);
		}
		/* todo 4.	[APT16-018]MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		if((pAlarm->wFlag & (EVENTH_CHANGED+EVENTH_PARTS_GET)) == (EVENTH_CHANGED+EVENTH_PARTS_GET) ){
			pAlarm->wFlag &= ~(EVENTH_CHANGED+EVENTH_PARTS_GET);
		}
		/* todo 4.	[APT16-018]MFディレイ対策。アラーム状態変化フラグ、取得済みフラグの設定確認方法を修正 */
		/* XXXXXX_CHANGED_DELAYフラグが設定されている場合、取りこぼし防止のため、再度アラーム状態変化フラグを有効にする */
		if(pAlarm->wFlag & ALARMS_CHANGED_DELAY){
			pAlarm->wFlag &= ~(ALARMS_CHANGED_DELAY);
			pAlarm->wFlag |= ALARMS_CHANGED;
		}
		if(pAlarm->wFlag & ALARMH_CHANGED_DELAY){
			pAlarm->wFlag &= ~(ALARMH_CHANGED_DELAY);
			pAlarm->wFlag |= ALARMH_CHANGED;
		}
		if(pAlarm->wFlag & EVENTH_CHANGED_DELAY){
			pAlarm->wFlag &= ~(EVENTH_CHANGED_DELAY);
			pAlarm->wFlag |= EVENTH_CHANGED;
		}
		break;
	case 6:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ確認済みﾃﾞｰﾀｸﾘｱ
		///todo 2. [NSV8002] ｱﾗｰﾑ履歴削除
		AlmLogDataClear(pHandle, (DEL_CONF_FLAG), 0, 0);
		///todo 2. [NSV8002] ｲﾍﾞﾝﾄ履歴削除
		AlmLogDataClear(pHandle, (DEL_CONF_FLAG), 1, 0);
		break;
	case 7:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀをｸﾘｱ
		///todo 2. [NSV8002] ｱﾗｰﾑ履歴削除
		AlmLogDataClear(pHandle, (DEL_OFF_FLAG), 0, 0);
		///todo 2. [NSV8002] ｲﾍﾞﾝﾄ履歴削除
		AlmLogDataClear(pHandle, (DEL_OFF_FLAG), 1, 0);

		break;
	case 8:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀで確認済みﾃﾞｰﾀｸﾘｱ
		///todo 2. [NSV8002] ｱﾗｰﾑ履歴削除
		AlmLogDataClear(pHandle, (DEL_OFF_FLAG|DEL_CONF_FLAG), 0, 0);
		///todo 2. [NSV8002] ｲﾍﾞﾝﾄ履歴削除
		AlmLogDataClear(pHandle, (DEL_OFF_FLAG|DEL_CONF_FLAG), 1, 0);
		break;

	///todo 2. [NSV8002] ｸﾘｱｵﾌﾟｼｮﾝ追加
	case 9:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除済みﾃﾞｰﾀｸﾘｱ+発生中は発生回数を1初期化
		/// ｱﾗｰﾑ履歴削除
		AlmLogDataClear(pHandle, (DEL_OFF_FLAG), 0, 1);
		/// ｲﾍﾞﾝﾄ履歴削除
		AlmLogDataClear(pHandle, (DEL_OFF_FLAG), 1, 1);
		
		for (i = 0; i < pAlarm->lItemNum; i++) {
			if (pAlarm->pItem[i].fTimeOn && !pAlarm->pItem[i].fTimeOff) {
				pAlarm->pItem[i].ulOnCnt = 1;
			}
			else {
				pAlarm->pItem[i].ulOnCnt = 0;
				pAlarm->pItem[i].nClear=1;
			}
		}
		pAlarm->wFlag |= ALARMS_CHANGED;
		break;
	default:
		break;
	}
}

