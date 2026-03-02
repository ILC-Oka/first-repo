// @(h) MBLalarm.cpp

// @(s) 
//		アラーム／イベント制御機能の関数群
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

/**
 * MBLAlarmClearの説明 \n
 * アラーム／イベント履歴クリア \n
 * @param	void*		pHandle \n
 *						I : 部品ハンドル \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 * @see	MBLFuncAlarm \n
 */
MBLRESULT MBLAlarmClear( void* pHandle )
{
	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, MBL_ALARM_CLEAR, PANEL_ERROR_BUG );
	}

	/* クリア実施 */
	IPSSClearLog( pHandle, 0 );
	IPSSClearLog( pHandle, 1 );
	IPSSClearLog( pHandle, 2 );
	IPSSClearLog( pHandle, 3 );

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_ALARMCTRL, MBL_ALARM_CLEAR, 0 );
}

/**
 * MBLAlarmSaveの説明 \n
 * アラーム／イベント履歴保存 \n
 * @param	void*		pHandle \n
 *						I : 部品ハンドル \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 * @see	MBLFuncAlarm \n
 */
MBLRESULT MBLAlarmSave( void* pHandle )
{
	int nRet = 0;

	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, MBL_ALARM_SAVE, PANEL_ERROR_BUG );
	}

	/* 保存実施 */
	nRet = IPSSSaveDataLog( pHandle, -1 );

	/* 正常終了 */
	if( nRet == 0 ){
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_ALARMCTRL, MBL_ALARM_SAVE, 0 );		
	/* 異常発生  */
	}else{
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, MBL_ALARM_SAVE, PANEL_ERROR_ALARM );
	}
}

/**
 * MBLAlarmCtrlの説明 \n
 * アラーム／イベントサマリ・履歴部品制御 \n
 * @param	void*		pHandle \n
 *						I : 部品ハンドル \n
 * @param	PPANEL_MULTIFUNC_ALARMCTRL_RUN	pFunc \n
 *						I : アラーム／イベント制御情報 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 * @see	MBLFuncAlarm \n
 */
MBLRESULT MBLAlarmCtrl( void* pHandle, PPANEL_MULTIFUNC_ALARMCTRL_RUN pFunc )
{
	BYTE bCtrlData[sizeof( short ) * 2 + sizeof( IPPI_ALARMCTRL_INFO )] = { 0 };
	short*					pnTbl		= NULL;
	PIPPI_ALARMCTRL_INFO	pInfo		= NULL;	
	RECT					rBounds		= { 0 };
	RECT					rectFrame	= { 0 };
	long					lRet		= { 0 };

	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, 0, PANEL_ERROR_BUG );
	}

	/* 制御情報構築 */
	pnTbl			= ( short* )bCtrlData;
	pInfo			= ( PIPPI_ALARMCTRL_INFO )&bCtrlData[sizeof( short ) * 2];

	pnTbl[0]		= 100;				/* アラーム制御コード設定 */	
	pnTbl[1]		= pFunc->wPartsID;	/* 操作対象部品ID設定 */
	
	/* アラーム制御情報設定 */
	switch( pFunc->wAction ){
	case MBL_ALARM_HOME:			/* ホーム */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_HOME;
		break;
	case MBL_ALARM_END:				/* エンド */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_END;
		break;
	case MBL_ALARM_NEXT:			/* 次へ */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_NEXT;
		break;
	case MBL_ALARM_PREV:			/* 前へ */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_PREV;
		break;
	case MBL_ALARM_SORTTIMEUP:		/* 日付の新しい順 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_SORTTIMEUP;
		break;
	case MBL_ALARM_SORTTIMEDOWN:	/* 日付の古い順 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_SORTTIMEDOWN;
		break;
	case MBL_ALARM_SORTOCCURUP:		/* 発生頻度の高い順 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_SORTOCCURUP;
		break;
	case MBL_ALARM_SORTOCCURDOWN:	/* 発生頻度の低い順 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_SORTOCCURDOWN;
		break;
	case MBL_ALARM_SORTPRIOLITYUP:	/* 優先順位の高い順 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_SORTPRIOLITYUP;
		break;
	case MBL_ALARM_SORTPRIOLITYDOWN:/* 優先順位の低い順 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_SORTPRIOLITYDOWN;
		break;
	case MBL_ALARM_CONFIRM:			/* 選択中のアラームを確認 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_CONFIRM;
		break;
	case MBL_ALARM_DELETE:			/* 選択中のアラームを削除 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_DELETE;
		break;
	case MBL_ALARM_ALLCONFIRM:		/* 全てのアラームを確認 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_ALLCONFIRM;
		break;
	case MBL_ALARM_CANCEL:			/* 全てのアラームの確認を解除 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_CANCEL;
		break;
	case MBL_ALARM_DIPSCHANGE:		/* 表示種別切換 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_DISPCHANGE;
		break;
	case MBL_ALARM_PRINT:			/* 印刷 */
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_ALARM_PRINT;
		break;
	default:
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, 0, PANEL_ERROR_BUG );
	}

	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSOffsetRect( &rBounds, &pInfo->rPartsRect, &rectFrame );

	// CB/256:nPageパラメータは、アクティブなウィンドウを対象に変更
	lRet = IPSSSendData2Parts( pHandle,
							   -3,			/* アクティブなウィンドウ */
							   2,			/* 制御コード送信 */
							   bCtrlData );	/* 制御情報 */

	/* 正常終了 */
	if( lRet == 0 ){
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_ALARMCTRL, pFunc->wAction, 0 );		
	/* 異常発生  */
	}else{
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, pFunc->wAction, PANEL_ERROR_ALARM );
	}
}

/**
 * MBLAllocAlarmの説明 \n
 * アラーム／イベント制御機能情報の格納領域を確保する \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocAlarm( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_ALARMCTRL_RUN ) );
}

/**
 * MBLGetAlarmInfoの説明 \n
 * アラーム／イベント制御機能情報の読出しを行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pAlmCtrl \n
 *				O : アラーム／イベント制御機能情報 \n
 * @param	FILE*		fp \n
 *				I/O		I : ファイルポインタ \n
 * @return	long \n
 *				0 : ファイル読み出し成功 \n
 *				1 : ファイル読み出し失敗 \n
 */
long MBLLoadAlarm( void* pHandle, void* pAlmCtrl, FILE* fp )			
{
	/* ファイルからアラーム制御機能情報取得 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_ALARMCTRL( pAlmCtrl, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( pAlmCtrl, sizeof( PANEL_MULTIFUNC_ALARMCTRL_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_ALARMCTRL( pAlmCtrl );
#endif /* CPU_BIGEND */

	return 0;
}

/**
 * MBLSetAddressAlarmの説明 \n
 * アラーム／イベント制御機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : アラーム／イベント制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressAlarm( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncAlarmの説明 \n
 * アラーム／イベント制御を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : アラーム／イベント制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncAlarm( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_ALARMCTRL_RUN pFunc = NULL;

	/* 引数チェック */
	if( !pHandle || !pData ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, pFunc->wAction, PANEL_ERROR_BUG );
	}

	pFunc = ( PPANEL_MULTIFUNC_ALARMCTRL_RUN )pData;

	switch( pFunc->wAction ){
	case MBL_ALARM_CLEAR:
		return MBLAlarmClear( pHandle );

	case MBL_ALARM_SAVE:
		return MBLAlarmSave( pHandle );

	case MBL_ALARM_HOME:
	case MBL_ALARM_END:
	case MBL_ALARM_NEXT:
	case MBL_ALARM_PREV:
	case MBL_ALARM_SORTTIMEUP:
	case MBL_ALARM_SORTTIMEDOWN:
	case MBL_ALARM_SORTOCCURUP:
	case MBL_ALARM_SORTOCCURDOWN:
	case MBL_ALARM_SORTPRIOLITYUP:
	case MBL_ALARM_SORTPRIOLITYDOWN:
	case MBL_ALARM_CONFIRM:
	case MBL_ALARM_DELETE:
	case MBL_ALARM_ALLCONFIRM:
	case MBL_ALARM_CANCEL:
	case MBL_ALARM_DIPSCHANGE:
	case MBL_ALARM_PRINT:
		return MBLAlarmCtrl( pHandle, pFunc );
	default:
		printf("MBLFuncAlarm 未サポート(wAction=%d)\n",pFunc->wAction);
		break;
	}
	
	return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_ALARMCTRL, pFunc->wAction, PANEL_ERROR_BUG );
}

/**
 * MBLFreeAlarmの説明 \n
 * アラーム／イベント制御機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : アラーム／イベント制御機能情報 \n
 * @return	NONE \n
 */
void MBLFreeAlarm( void* pHandle, void* pData )
{
	;
}
