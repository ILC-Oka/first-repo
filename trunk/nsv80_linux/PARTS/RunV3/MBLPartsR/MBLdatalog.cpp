// @(h) MBLfunc.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

MBLRESULT MBLDatalogStart( void* pHandle, PPANEL_MULTIFUNC_DATALOGCTRL_RUN pFunc )
{
	PPANEL_DLOG_RUN			pDlog		= NULL;
	PPANEL_DLOG_ITEM		pItem		= NULL;
	PPANEL_DLOG_ITEM_RUN	pItemR		= NULL;
	WORD					wGroupID	= 0;

	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_START, PANEL_ERROR_BUG );
	}

	/* データログ情報取得 */
	pDlog = ( PPANEL_DLOG_RUN )IPSSGetTrendData( pHandle );
	if( pDlog == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_START, PANEL_ERROR_DATALOG );
	}
	
	/* wGroupID = pFunc->wGroupID - 1; */
	wGroupID = pFunc->wGroupID;
	if( wGroupID >= pDlog->head.lItemNum ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_START, PANEL_ERROR_DATALOG );
	}

	/* グループ情報取得 */
	//========================================================================================
	//  [NSV3 Porting] :Address fetching from datalog shared memory
	//========================================================================================
#ifndef _LINUX
	pItem	= &pDlog->pItem[wGroupID];
	pItemR	= &pDlog->pItemR[wGroupID];
#else
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(wGroupID);//NSV3 porting
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(wGroupID);//NSV3 porting
#endif
	if( pItem == NULL || pItemR == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_START, PANEL_ERROR_DATALOG );
	}

	/* 再開する必要がなければ正常終了 */
	if( pItem->nTimingInput == 1 ){
		if( pItemR->nLastTiming ){
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_START, 0 );
		}
	}else{
		if( !pItemR->nStop ){
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_START, 0 );
		}
	}

	/* 再開 */
	if( pItem->nTimingInput ){
		IPSSAccessTrendData( pHandle, 7, wGroupID );
	}else{
		IPSSAccessTrendData( pHandle, 3, wGroupID );
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_START, 0 );
}

MBLRESULT MBLDatalogStop( void* pHandle, PPANEL_MULTIFUNC_DATALOGCTRL_RUN pFunc )
{
	PPANEL_DLOG_RUN			pDlog		= NULL;
	PPANEL_DLOG_ITEM		pItem		= NULL;
	PPANEL_DLOG_ITEM_RUN	pItemR		= NULL;
	WORD					wGroupID	= 0;

	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_STOP, PANEL_ERROR_BUG );
	}

	/* データログ情報取得 */
	pDlog = ( PPANEL_DLOG_RUN )IPSSGetTrendData( pHandle );
	if( pDlog == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_STOP, PANEL_ERROR_DATALOG );
	}
	
	/* wGroupID = pFunc->wGroupID - 1; */
	wGroupID = pFunc->wGroupID;
	if( wGroupID >= pDlog->head.lItemNum ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_STOP, PANEL_ERROR_DATALOG );
	}

	/* グループ情報取得 */
	//========================================================================================
	//  [NSV3 Porting] :Addres fetching for datalog shared memory
	//========================================================================================
#ifndef _LINUX
	pItem	= &pDlog->pItem[wGroupID];
	pItemR	= &pDlog->pItemR[wGroupID];
#else
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(wGroupID);//NSV3 porting
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(wGroupID);//NSV3 porting
#endif
	if( pItem == NULL || pItemR == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_STOP, PANEL_ERROR_DATALOG );
	}

	/* 停止する必要がなけれが正常終了 */
	if( pItem->nTimingInput == 1 ){
		if( !pItemR->nLastTiming ){
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_STOP, 0 );
		}
	}else{
		if( pItemR->nStop ){
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_STOP, 0 );
		}
	}

	if( pItem->nTimingInput ){
		IPSSAccessTrendData( pHandle, 8, wGroupID );
	}else{
		IPSSAccessTrendData( pHandle, 2, wGroupID );
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_STOP, 0 );
}

MBLRESULT MBLDatalogDelete( void* pHandle, PPANEL_MULTIFUNC_DATALOGCTRL_RUN pFunc )
{
	PPANEL_DLOG_RUN			pDlog		= NULL;
	PPANEL_DLOG_ITEM		pItem		= NULL;
	PPANEL_DLOG_ITEM_RUN	pItemR		= NULL;
	WORD					wGroupID	= 0;

	//========================================================================================
	//  [NSV3 Porting] :All GTPTR_ADDR for fetching address from datalog shared memory pointer
	//========================================================================================
	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_DELETE, PANEL_ERROR_BUG );
	}

	/* データログ情報取得 */
	pDlog = ( PPANEL_DLOG_RUN )IPSSGetTrendData( pHandle );
	if( pDlog == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_DELETE, PANEL_ERROR_DATALOG );
	}
	
	/* wGroupID = pFunc->wGroupID - 1; */
	wGroupID = pFunc->wGroupID;
	if( wGroupID >= pDlog->head.lItemNum ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_DELETE, PANEL_ERROR_DATALOG );
	}

	/* グループ情報取得 */
#ifndef _LINUX
	pItem	= &pDlog->pItem[wGroupID];
	pItemR	= &pDlog->pItemR[wGroupID];
#else
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(wGroupID);//NSV3 porting
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(wGroupID);//NSV3 porting
#endif
	if( pItem == NULL || pItemR == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_DELETE, PANEL_ERROR_DATALOG );
	}

	IPSSAccessTrendData( pHandle, 1, wGroupID );
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_DELETE, 0 );
}

MBLRESULT MBLDatalogSave( void* pHandle, PPANEL_MULTIFUNC_DATALOGCTRL_RUN pFunc )
{
	PPANEL_DLOG_RUN			pDlog		= NULL;
	PPANEL_DLOG_ITEM		pItem		= NULL;
	PPANEL_DLOG_ITEM_RUN	pItemR		= NULL;
	WORD					wGroupID	= 0;
	int						nRet		= 0;

	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_SAVE, PANEL_ERROR_BUG );
	}

	/* データログ情報取得 */
	pDlog = ( PPANEL_DLOG_RUN )IPSSGetTrendData( pHandle );
	if( pDlog == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_SAVE, PANEL_ERROR_DATALOG );
	}
	
	/* wGroupID = pFunc->wGroupID - 1; */
	wGroupID = pFunc->wGroupID;
	if( wGroupID >= pDlog->head.lItemNum ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_SAVE, PANEL_ERROR_DATALOG );
	}

	/* グループ情報取得 */
#ifndef _LINUX
	pItem	= &pDlog->pItem[wGroupID];
	pItemR	= &pDlog->pItemR[wGroupID];
#else
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(wGroupID);//NSV3 porting
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(wGroupID);//NSV3 porting
#endif
	if( pItem == NULL || pItemR == NULL ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_SAVE, PANEL_ERROR_DATALOG );
	}


	nRet = IPSSAccessTrendData( pHandle, 4, wGroupID );

	if( nRet == 0 ){
		IPSSMsbContinueID( pHandle, IDS_MSG_COMPLETE );
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, MBL_DATALOG_SAVE, 0 );
	}else{
		IPSSMsbContinueID( pHandle, IDS_MSG_SAVEERROR );
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, MBL_DATALOG_SAVE, PANEL_ERROR_DATALOG );
	}
}

MBLRESULT MBLDatalogCtrl( void* pHandle, PPANEL_MULTIFUNC_DATALOGCTRL_RUN pFunc )
{
	BYTE bCtrlData[sizeof( short ) * 2 + sizeof( IPPI_DATALOGCTRL_INFO )] = { 0 };
	short*					pnTbl		= NULL;
	PIPPI_DATALOGCTRL_INFO	pInfo		= NULL;	
	RECT					rBounds		= { 0 };
	RECT					rectFrame	= { 0 };
	long					lRet		= { 0 };

	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, 0, PANEL_ERROR_BUG );
	}

	/* 制御情報構築 */
	pnTbl			= ( short* )bCtrlData;
	pInfo			= ( PIPPI_DATALOGCTRL_INFO )&bCtrlData[sizeof( short ) * 2];

	pnTbl[0]		= 100;				/* アラーム制御コード設定 */	
	pnTbl[1]		= pFunc->wPartsID;	/* 操作対象部品ID設定 */

	/* データログ制御情報設定 */
	switch( pFunc->wAction ){
	case MBL_DATALOG_PAUSE:
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_DATALOG_PAUSE;
		break;
	case MBL_DATALOG_LOAD:
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_DATALOG_LOAD;
		break;
	case MBL_DATALOG_CURSORUP:
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_DATALOG_CURSORUP;
		break;
	case MBL_DATALOG_CURSORDOWN:
		pInfo->nCtrl	= IPPI_EVENT_SENDCMD_DATALOG_CURSORDOWN;
		break;
	default:
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, 0, PANEL_ERROR_BUG );
	}

	pInfo->nInputDataOnGraph= pFunc->nInputDataOnGraph;
	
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
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DATALOG, pFunc->wAction, 0 );		
	/* 異常発生  */
	}else{
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, pFunc->wAction, PANEL_ERROR_DATALOG );
	}

}

/**
 * MBLAllocDatalogの説明 \n
 * データログ制御機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocDatalog( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_DATALOGCTRL_RUN ) );
}

/**
 * MBLLoadDatalogの説明 \n
 * データログ制御機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : パスワード機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadDatalog( void* pHandle, void* pDlogCtrl, FILE* fp )			
{
	// ファイルからデータログ制御機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_DATALOGCTRL(pDlogCtrl, fp) != 1) {
#else /* SH_4 */
	if( MBLLoadStruct( pDlogCtrl, sizeof( PANEL_MULTIFUNC_DATALOGCTRL_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// データログ制御機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_DATALOGCTRL(pDlogCtrl);
#endif /* CPU_BIGEND */

	return 0;
}

/**
 * MBLSetAddressDatalogの説明 \n
 * データログ制御機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : データログ制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressDatalog( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncDatalogの説明 \n
 * データログを制御する \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : データログ制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncDatalog( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_DATALOGCTRL_RUN pFunc = NULL;

	/* 引数チェック */
	if( !pHandle || !pData ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, pFunc->wAction, PANEL_ERROR_BUG );
	}

	pFunc = ( PPANEL_MULTIFUNC_DATALOGCTRL_RUN )pData;

	switch( pFunc->wAction ){
	case MBL_DATALOG_START:
		return MBLDatalogStart( pHandle, pFunc );

	case MBL_DATALOG_STOP:
		return MBLDatalogStop( pHandle, pFunc );

	case MBL_DATALOG_DELETE:
		return MBLDatalogDelete( pHandle, pFunc );

	case MBL_DATALOG_SAVE:
		return MBLDatalogSave( pHandle, pFunc );

	case MBL_DATALOG_PAUSE:
	case MBL_DATALOG_LOAD:
	case MBL_DATALOG_CURSORUP:
	case MBL_DATALOG_CURSORDOWN:
		return MBLDatalogCtrl( pHandle, pFunc );

	default:
		printf("MBLFuncDatalog 未サポート(wAction=%d)\n",pFunc->wAction);
		break;
	}
	
	return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DATALOG, pFunc->wAction, PANEL_ERROR_BUG );
}

/**
 * MBLFreeDatalogの説明 \n
 * データログ制御機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : データログ制御機能情報 \n
 * @return	NONE \n
 */
void MBLFreeDatalog( void* pHandle, void* pData )
{
	;
}
