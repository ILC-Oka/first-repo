// ============================================================================
// @(h) AlmDelete.cpp

//	
//	アラーム履歴削除関数
//	
#include "partscommoninclude.h"
#include "StructAlmHist.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
BOOL CheckAlarmType(PPANEL_ALMHIST_RUN pMem,PPANEL_ALARM_ITEM_RUN pItem,WORD wCheckType);

/**
* 削除可能なデータかどうかを確認する
*
* @param	PPANEL_ALARM_RUN	pparData \n
*			I : ｱﾗｰﾑ設定情報管理領域
* @param	PPANEL_ALARM_DATA	ppadAlarm \n
*			I : ｱﾗｰﾑ履歴ﾃﾞｰﾀ
* @param	PPANEL_ALMHIST_RUN	pMem \n
*			I : ｱﾗｰﾑ履歴部品ﾃﾞｰﾀ \n
* @param	WORD				wType \n
*			I : アラーム履歴種別(ｱﾗｰﾑ=ALARM_TYPE, ｲﾍﾞﾝﾄ=EVENT_TYPE) \n
* @param	short				nDataIndex \n
*			I : 削除対象のインデックス番号(負の値の場合は全て対象) \n
* @param	short				i \n
*			I : 確認する履歴データのインデックス番号 \n
*
* @return	BOOL \n
*			 TRUE  : 削除可能 \n
*			 FALSE : 削除禁止 \n
*
* @note		NSV62:新規作成
* todo 1.  2016.12.08 APT16-007:履歴データの発生頻度順に表示する場合、アラーム履歴レコード数上限まで記録できない件の対応。(高速化)
*/
static BOOL ChkAlmDelete( 
	PPANEL_ALARM_RUN	pparData,
	PPANEL_ALARM_DATA	ppadAlarm,
	PPANEL_ALMHIST_RUN	pMem,
	WORD				wType,
	short				nDataIndex,
	short				i
){

	/* ﾊﾟﾗﾒｰﾀﾁｪｯｸ */
	if( (pparData==NULL) || (ppadAlarm==NULL) || (pMem==NULL) ){
		return FALSE;
	}

	/* 全て選択の場合は対象外の表示種別をチェックする */
	/* todo 1.  2016.12.08 APT16-007:履歴データの発生頻度順に表示する場合、アラーム履歴レコード数上限まで記録できない件の対応。(高速化) */
	if( nDataIndex == -1 || nDataIndex == -2 ){
		if( CheckAlarmType( pMem, &pparData->pItem[ppadAlarm[i].wID], wType ) == FALSE ){
			return FALSE;
		}
	}
	/* ON中は削除しない */
	if( (ppadAlarm[i].fTimeOff==0)   && (pMem->nDelOption3==0) ){
		return FALSE;
	}
	/* 未確認時は削除しない */
	if( (ppadAlarm[i].nConfirmed==0) && (pMem->nDelOption2==0) ){
		return FALSE;
	}
	/* 選択中データを削除する場合は一致していなければ削除しない */
	if( (nDataIndex>=0) && (nDataIndex!=i) ){
		return FALSE;
	}
	/* todo 1.  APT16-007:履歴データの発生頻度順に表示する場合、アラーム履歴レコード数上限まで記録できない件の対応。(高速化) */
	if( nDataIndex == DELETE_SELECT_ALARM || nDataIndex == DELETE_SELECT_EVENT )
	{
		if( ppadAlarm[i].nDelSelect == 0 )
		{
			return FALSE;
		}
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
* @note		NSV62:新規作成
*/
short DelAlarmData( 
		void		*pHandle,
		short		nDataIndex
){
	int i,j;
	PPANEL_ALARM_RUN pparData;			/* ｱﾗｰﾑ設定情報管理領域 */
	PPANEL_ALARM_DATA ppadAlarm;		/* ｱﾗｰﾑ履歴ﾃﾞｰﾀ         */
	PPANEL_ALARM_DATA pTempAlarm;		/* ｱﾗｰﾑ履歴ﾃﾞｰﾀ一時領域 */
	PPANEL_ALMHIST_RUN pMem;			/* ｱﾗｰﾑ履歴部品ﾃﾞｰﾀ     */
	short nMax,nHead,nOld,nRinged;
	WORD wCheckType;
	short nChange = 1;

	/* パラメータチェック */
	if( pHandle==NULL ){ return -1; }

	/* 選択された履歴データ種別の確認(ｱﾗｰﾑ or ｲﾍﾞﾝﾄ) */
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	if( nDataIndex >= 0 ){
		if(pMem->nDispEvent){
			if(pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL){
				wCheckType = BOTH_TYPE;	/* ｲﾍﾞﾝﾄ有りでｱﾗｰﾑも有りなら両方表示 */
			}else{
				wCheckType = EVENT_TYPE;
			}
		}else{
			wCheckType = ALARM_TYPE;
		}

		if(wCheckType==BOTH_TYPE){		// 両方表示の時
			if(nDataIndex >= MAX_ALARMSIZE){		// アラーム
				nDataIndex -= MAX_ALARMSIZE;
				wCheckType = ALARM_TYPE;
			} else {								// イベント
				wCheckType = EVENT_TYPE;
			}
		}
	}else{
		/* todo 1.  2016.12.08 APT16-007:履歴データの発生頻度順に表示する場合、アラーム履歴レコード数上限まで記録できない件の対応。(高速化) */
		if( nDataIndex == -1 || nDataIndex == DELETE_SELECT_ALARM  ){		// アラーム
			wCheckType = ALARM_TYPE;
		}else if( nDataIndex == -2 || nDataIndex == DELETE_SELECT_EVENT ){	// イベント
			wCheckType = EVENT_TYPE;
		}
	}

	/* 履歴データ情報を取得 */
	pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
	if(wCheckType == ALARM_TYPE){		// アラーム
		ppadAlarm = pparData->pData[0];
		nMax      = pparData->nMaxAlarm[0];
		nHead     = pparData->nHeadAlarm[0];
		nOld      = pparData->nHeadAlarm[0] + 1;
		nRinged   = pparData->wFlag & ALARM_DATA_RINGED;
	} else {							// イベント
		ppadAlarm = pparData->pData[1];
		nMax      = pparData->nMaxAlarm[1];
		nHead     = pparData->nHeadAlarm[1];
		nOld      = pparData->nHeadAlarm[1] + 1;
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
			if( ChkAlmDelete(pparData,ppadAlarm,pMem,wCheckType,nDataIndex,i) == TRUE ){
				continue;
			}
			if( (nDataIndex>=0) && (nDataIndex==i) ){	/* 選択中ﾚｺｰﾄﾞが削除禁止ﾃﾞｰﾀ */
				free( pTempAlarm );
				return 0;
			}
			memcpy( &pTempAlarm[j], &ppadAlarm[i], sizeof(PANEL_ALARM_DATA) );
			j++;
		}
	}
	/* ﾃｰﾌﾞﾙの先頭から最新までをｺﾋﾟｰ */
	for( i=0 ; i<=nHead ; i++ ){
		if( ChkAlmDelete(pparData,ppadAlarm,pMem,wCheckType,nDataIndex,i) == TRUE ){
			continue;
		}
		if( (nDataIndex>=0) && (nDataIndex==i) ){	/* 選択中ﾚｺｰﾄﾞが削除禁止ﾃﾞｰﾀ */
			free( pTempAlarm );
			return 0;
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
	if(wCheckType == ALARM_TYPE){	/* アラーム履歴 */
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
