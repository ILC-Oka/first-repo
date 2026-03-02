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

#ifdef DMALLOC
#include "dmalloc.h"
#endif /* LINUX */

/**
 * MBLAllocDatablockの説明 \n
 * データブロック制御機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocDatablock( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_DBLKCTRL_RUN ) );
}

/**
 * MBLLoadDatablockの説明 \n
 * データブロック制御機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : データブロック制御機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadDatablock( void* pHandle, void* pData, FILE* fp )			
{
	PPANEL_MULTIFUNC_DBLKCTRL_RUN pDblkCtrl;

	pDblkCtrl = ( PPANEL_MULTIFUNC_DBLKCTRL_RUN )pData;
	
	// ファイルからデータブロック制御機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_DBLKCTRL(pDblkCtrl, fp) != 1) {
#else /* SH_4 */
	if( MBLLoadStruct( pDblkCtrl, sizeof( PANEL_MULTIFUNC_DBLKCTRL_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// データブロック制御機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_DBLKCTRL(pDblkCtrl);
#endif /* CPU_BIGEND */

	pDblkCtrl->pDirect		= NULL;
	pDblkCtrl->pIndirect	= NULL;
	pDblkCtrl->pRecord		= NULL;

	switch(pDblkCtrl->wAction) {
	case 0:			// 0: CSV-PLC間
		{
			PPANEL_DBLK_DIRECT ppnlDblkDirect = (PPANEL_DBLK_DIRECT)calloc(1, sizeof(PANEL_DBLK_DIRECT));
			if (ppnlDblkDirect == NULL) {
				return 1;
			}

			// ファイルからCSV-PLC間設定情報取得
#ifdef SH_4
			if (get_PANEL_MULTIFUNC_DBLK_DIRECT(ppnlDblkDirect, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( ppnlDblkDirect, sizeof( PANEL_DBLK_DIRECT ), 1, fp ) != 1 ){
#endif /* SH_4 */
				free(ppnlDblkDirect);
				ppnlDblkDirect = NULL;
				return 1;
			}

#ifdef CPU_BIGEND
			// CSV-PLC間設定情報エンディアン変換
			chg_PANEL_MULTIFUNC_DBLK_DIRECT(ppnlDblkDirect);
#endif /* CPU_BIGEND */
			pDblkCtrl->pDirect = ppnlDblkDirect;

			// CSV-PLC間設定情報格納領域確保
			PPANEL_DBLK_DIRECT_ADDRESS_RUN ppAddress = (PPANEL_DBLK_DIRECT_ADDRESS_RUN)calloc(1, sizeof(PANEL_DBLK_DIRECT_ADDRESS_RUN));
			if (ppAddress == NULL) {
				return 1;
			}

			// CSV-PLC間設定情報取得
#ifdef SH_4
			if (get_ADDRESS_INFO(ppAddress, 5, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( ppAddress, 5 * sizeof( ADDRESS_NUM ), 1, fp ) != 1 ){
#endif /* SH_4 */
				free(ppAddress);
				ppAddress = NULL;
				return 1;
			}

			pDblkCtrl->pDirect->pDirectAddress = ppAddress;
			break;
		}
	case 1:			// 1: CSV-PT-PLC間
		{
			PPANEL_DBLK_INDIRECT ppnlDblkIndirect = (PPANEL_DBLK_INDIRECT)calloc(1, sizeof(PANEL_DBLK_INDIRECT));
			if (ppnlDblkIndirect == NULL) {
				return 1;
			}
			// ファイルからCSV-PT-PLC間設定情報取得
#ifdef SH_4
			if (get_PANEL_MULTIFUNC_DBLK_INDIRECT(ppnlDblkIndirect, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( ppnlDblkIndirect, sizeof( PANEL_DBLK_INDIRECT ), 1, fp ) != 1 ){
#endif /* SH_4 */
				free(ppnlDblkIndirect);
				ppnlDblkIndirect = NULL;
				return 1;
			}
#ifdef CPU_BIGEND
			// CSV-PT-PLC間設定情報エンディアン変換
			chg_PANEL_MULTIFUNC_DBLK_INDIRECT(ppnlDblkIndirect);
#endif /* CPU_BIGEND */
			pDblkCtrl->pIndirect = ppnlDblkIndirect;

			// CSV-PT-PLC間設定情報格納領域確保
			PPANEL_DBLK_INDIRECT_ADDRESS_RUN ppAddress = (PPANEL_DBLK_INDIRECT_ADDRESS_RUN)calloc(1, sizeof(PANEL_DBLK_INDIRECT_ADDRESS_RUN));
			if (ppAddress == NULL) {
				return 1;
			}
			
			// CSV-PT-PLC間設定情報取得
#ifdef SH_4
			if (get_ADDRESS_INFO(ppAddress, 6, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( ppAddress, 6 * sizeof( ADDRESS_NUM ), 1, fp ) != 1 ){
#endif /* SH_4 */
				free(ppAddress);
				ppAddress = NULL;
				return 1;
			}
			pDblkCtrl->pIndirect->pIndirectAddress = ppAddress;
			break;
		}
	case 2:			// 2: レコードコメント
		{
			PPANEL_DBLK_RECORDCOMMENT ppnlDblkRecCmt = (PPANEL_DBLK_RECORDCOMMENT)calloc(1, sizeof(PANEL_DBLK_RECORDCOMMENT));
			if (ppnlDblkRecCmt == NULL) {
				return 1;
			}

			// ファイルからレコードコメント設定情報取得
#ifdef SH_4 
			if (get_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT(ppnlDblkRecCmt, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( ppnlDblkRecCmt, sizeof( PANEL_DBLK_RECORDCOMMENT ), 1, fp ) != 1 ){
#endif /* SH_$ */
				free(ppnlDblkRecCmt);
				ppnlDblkRecCmt = NULL;
				return 1;
			}

#ifdef CPU_BIGEND
			// レコードコメント設定情報エンディアン変換
			chg_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT(ppnlDblkRecCmt);
#endif /* CPU_BIGEND */
			pDblkCtrl->pRecord = ppnlDblkRecCmt;

			// レコードコメント設定情報格納領域確保
			PPANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN ppAddress = (PPANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN)calloc(1, sizeof(PANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN));
			if (ppAddress == NULL) {
				return 1;
			}
			
			// レコードコメント設定情報取得
#ifdef SH_4
			if (get_ADDRESS_INFO(ppAddress, 6, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( ppAddress, 6 * sizeof( ADDRESS_NUM ), 1, fp ) != 1 ){
#endif /* SH_4 */
				free(ppAddress);
				ppAddress = NULL;
				return 1;
			}
			pDblkCtrl->pRecord->pRecordCommentAddress = ppAddress;
			break;
		}
	default:
		break;
	}

	return 0;
}

/**
 * MBLSetAddressDatablockの説明 \n
 * データブロック制御情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : データブロック制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressDatablock( void* pHandle, void* pData, short nSynchronized, short nType )
{
	DBLK_CMDCTRL					DblkCtrl = {0};
	PPANEL_DBLK_DIRECT				pDirect = NULL;
	PPANEL_DBLK_INDIRECT			pInDirect = NULL;
	PPANEL_DBLK_RECORDCOMMENT		pRecComment = NULL;
	PPANEL_MULTIFUNC_DBLKCTRL_RUN   pDat = NULL;

	pDat = (PPANEL_MULTIFUNC_DBLKCTRL_RUN)pData;

	/* モニタ情報作成 */
	if( nType == 0 ){
		/* CSV-PLC間設定 */
		if( pDat->wAction == MBL_ACTION_DBLK_DIRECT ){
			pDirect = pDat->pDirect;
			/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			if( pDirect->nGroupNoIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pDirect->pDirectAddress->numrGroupIndirectAddress,
											  &pDirect->pDirectAddress->GroupIndirectAddress );
			}
			/* ﾚｺｰﾄﾞ番号間接指定時処理 */
			if( pDirect->nRecordNoIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pDirect->pDirectAddress->numrRecordIndirectAddress,
											  &pDirect->pDirectAddress->RecordIndirectAddress );
			}
			/* ﾌｧｲﾙ保管場所間接指定時処理 */
			if( pDirect->nFilePlaceIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pDirect->pDirectAddress->numrFilePlaceIndirectAddress,
											  &pDirect->pDirectAddress->FilePlaceIndirectAddress );
			}
			/* ﾌｧｲﾙ保存方法間接指定時処理 */
			if( pDirect->nFileSaveIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pDirect->pDirectAddress->numrFileSaveIndirectAddress,
											  &pDirect->pDirectAddress->FileSaveIndirectAddress );				
			}			
		/* CSV-PT-PLC間設定 */
		}else if ( pDat->wAction == MBL_ACTION_DBLK_INDIRECT ){
			pInDirect = pDat->pIndirect;
			/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			if( pInDirect->nGroupNoIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle, 
											  &pInDirect->pIndirectAddress->numrGroupIndirectAddress,
											  &pInDirect->pIndirectAddress->GroupIndirectAddress );
			}
			/* ﾚｺｰﾄﾞ番号間接指定時処理 */
			if( pInDirect->nRecordNoIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pInDirect->pIndirectAddress->numrRecordIndirectAddress,
											  &pInDirect->pIndirectAddress->RecordIndirectAddress );			
			}
			/* ﾌｧｲﾙ保管場所間接指定時処理 */
			if( pInDirect->nFilePlaceIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pInDirect->pIndirectAddress->numrFilePlaceIndirectAddress,
											  &pInDirect->pIndirectAddress->FilePlaceIndirectAddress );
			}				
			/* ﾌｧｲﾙ保存方法間接指定時処理 */
			if( pInDirect->nFileSaveIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pInDirect->pIndirectAddress->numrFileSaveIndirectAddress,
											  &pInDirect->pIndirectAddress->FileSaveIndirectAddress );
			}
		/* レコードコメント呼び出し設定 */
		}else if ( pDat->wAction == MBL_ACTION_DBLK_COMMENT ){
			pRecComment = pDat->pRecord;
			/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			if( pRecComment->nGroupNoIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pRecComment->pRecordCommentAddress->numrGroupIndirectAddress,
											  &pRecComment->pRecordCommentAddress->GroupIndirectAddress );
			}
			/* 先頭ﾚｺｰﾄﾞ番号間接指定時処理 */
			if( pRecComment->nTopRecordNoIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pRecComment->pRecordCommentAddress->numrTopRecordIndirectAddress,
											  &pRecComment->pRecordCommentAddress->TopRecordIndirectAddress );				
			}
			/* ﾌｧｲﾙ保管場所間接指定時処理 */
			if( pRecComment->nFilePlaceIndirect ){
				IPSSDeviceAdrCopy2NumDefault( pHandle,
											  &pRecComment->pRecordCommentAddress->numrFilePlaceIndirectAddress,
											  &pRecComment->pRecordCommentAddress->FilePlaceIndirectAddress );
			}
		}
		
	/* モニタ登録 */
	}else{
		/* CSV-PLC間設定 */
		if( pDat->wAction == MBL_ACTION_DBLK_DIRECT ){
			pDirect = pDat->pDirect;
			/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			if( pDirect->nGroupNoIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pDirect->pDirectAddress->numrGroupIndirectAddress,
											  &pDirect->pDirectAddress->GroupIndirectAddress, CHECK_CHANNEL );
			}
			/* ﾚｺｰﾄﾞ番号間接指定時処理 */
			if( pDirect->nRecordNoIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pDirect->pDirectAddress->numrRecordIndirectAddress,
											  &pDirect->pDirectAddress->RecordIndirectAddress, CHECK_CHANNEL );
			}
			/* ﾌｧｲﾙ保管場所間接指定時処理 */
			if( pDirect->nFilePlaceIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pDirect->pDirectAddress->numrFilePlaceIndirectAddress,
											  &pDirect->pDirectAddress->FilePlaceIndirectAddress, CHECK_BOOL );
			}
			/* ﾌｧｲﾙ保存方法間接指定時処理 */
			if( pDirect->nFileSaveIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pDirect->pDirectAddress->numrFileSaveIndirectAddress,
											  &pDirect->pDirectAddress->FileSaveIndirectAddress, CHECK_BOOL );				
			}			
		/* CSV-PT-PLC間設定 */
		}else if ( pDat->wAction == MBL_ACTION_DBLK_INDIRECT ){
			pInDirect = pDat->pIndirect;
			/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			if( pInDirect->nGroupNoIndirect ){
				IPSSDeviceAdr2Local( pHandle, 
											  &pInDirect->pIndirectAddress->numrGroupIndirectAddress,
											  &pInDirect->pIndirectAddress->GroupIndirectAddress, CHECK_CHANNEL );
			}
			/* ﾚｺｰﾄﾞ番号間接指定時処理 */
			if( pInDirect->nRecordNoIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pInDirect->pIndirectAddress->numrRecordIndirectAddress,
											  &pInDirect->pIndirectAddress->RecordIndirectAddress, CHECK_CHANNEL );			
			}
			/* ﾌｧｲﾙ保管場所間接指定時処理 */
			if( pInDirect->nFilePlaceIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pInDirect->pIndirectAddress->numrFilePlaceIndirectAddress,
											  &pInDirect->pIndirectAddress->FilePlaceIndirectAddress, CHECK_BOOL );
			}				
			/* ﾌｧｲﾙ保存方法間接指定時処理 */
			if( pInDirect->nFileSaveIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pInDirect->pIndirectAddress->numrFileSaveIndirectAddress,
											  &pInDirect->pIndirectAddress->FileSaveIndirectAddress, CHECK_BOOL );
			}
		/* レコードコメント呼び出し設定 */
		}else if ( pDat->wAction == MBL_ACTION_DBLK_COMMENT ){
			pRecComment = pDat->pRecord;
			/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			if( pRecComment->nGroupNoIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pRecComment->pRecordCommentAddress->numrGroupIndirectAddress,
											  &pRecComment->pRecordCommentAddress->GroupIndirectAddress, CHECK_CHANNEL );
			}
			/* 先頭ﾚｺｰﾄﾞ番号間接指定時処理 */
			if( pRecComment->nTopRecordNoIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pRecComment->pRecordCommentAddress->numrTopRecordIndirectAddress,
											  &pRecComment->pRecordCommentAddress->TopRecordIndirectAddress, CHECK_CHANNEL );				
			}
			/* ﾌｧｲﾙ保管場所間接指定時処理 */
			if( pRecComment->nFilePlaceIndirect ){
				IPSSDeviceAdr2Local( pHandle,
											  &pRecComment->pRecordCommentAddress->numrFilePlaceIndirectAddress,
											  &pRecComment->pRecordCommentAddress->FilePlaceIndirectAddress, CHECK_BOOL );
			}
		}
	}
}

/**
 * MBLFuncDatablockの説明 \n
 * データブロック制御を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : データブロック制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncDatablock( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	short							nRet = 0;
	DBLK_CMDCTRL					DblkCtrl = {0};
	PPANEL_DBLK_DIRECT				pDirect = NULL;
	PPANEL_DBLK_INDIRECT			pInDirect = NULL;
	PPANEL_DBLK_RECORDCOMMENT		pRecComment = NULL;
	PPANEL_MULTIFUNC_DBLKCTRL_RUN   pDat = NULL;

	/* パラメータチェック */
	if((pHandle == NULL) || (pData == NULL)){ 		
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_DATABLOCK );
	}
	
	pDat = (PPANEL_MULTIFUNC_DBLKCTRL_RUN)pData;
	DblkCtrl.nCallFunc = DBLK_FUNC_CMDBTN;	/* ｺﾏﾝﾄﾞﾎﾞﾀﾝから呼び出し */

	/* CSV-PLC間設定 */
	if( pDat->wAction == MBL_ACTION_DBLK_DIRECT ){
		pDirect = pDat->pDirect;
		DblkCtrl.nType = pDirect->nFunc + DBLK_ACCESS_CSV_PLC;	/* 機能番号 */

		/* 間接指定不要な場合は必ず未設定とする */
		if( pDirect->nFunc != DBLKCMD_DIRECT_PLC_CSV ){
			pDirect->nFileSaveIndirect = 0;	/* ﾌｧｲﾙ保存方法 */
		}

		/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
		if( pDirect->nGroupNoIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pDirect->pDirectAddress->GroupIndirectAddress,
								  &pDirect->pDirectAddress->numrGroupIndirectAddress,
								  nSynchronized, CHECK_CHANNEL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nGroupNo = pDirect->pDirectAddress->numrGroupIndirectAddress.data.wData;
		}else{
			DblkCtrl.nGroupNo = pDirect->nGroupNo;
		}

		/* ﾚｺｰﾄﾞ番号間接指定時処理 */
		if( pDirect->nRecordNoIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pDirect->pDirectAddress->RecordIndirectAddress,
								  &pDirect->pDirectAddress->numrRecordIndirectAddress,
								  nSynchronized, CHECK_CHANNEL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nRecNo = pDirect->pDirectAddress->numrRecordIndirectAddress.data.wData;
		}else{
			DblkCtrl.nRecNo = pDirect->nRecordNo;
		}
		/* ﾌｧｲﾙ保管場所間接指定時処理 */
		if( pDirect->nFilePlaceIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pDirect->pDirectAddress->FilePlaceIndirectAddress,
								  &pDirect->pDirectAddress->numrFilePlaceIndirectAddress,
								  nSynchronized, CHECK_BOOL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nDrvType = pDirect->pDirectAddress->numrFilePlaceIndirectAddress.data.wData;
		}else{
			DblkCtrl.nDrvType = pDirect->nFilePlace;
		}
		/* ﾌｧｲﾙ保存方法間接指定時処理 */
		if( pDirect->nFileSaveIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pDirect->pDirectAddress->FileSaveIndirectAddress,
								  &pDirect->pDirectAddress->numrFileSaveIndirectAddress,
								  nSynchronized, CHECK_BOOL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nSaveType = pDirect->pDirectAddress->numrFileSaveIndirectAddress.data.wData;
		}else{
			DblkCtrl.nSaveType = pDirect->nFileSave;
		}
	/* CSV-PT-PLC間設定 */
	}else if ( pDat->wAction == MBL_ACTION_DBLK_INDIRECT ){
		pInDirect = pDat->pIndirect;
		DblkCtrl.nType       = pInDirect->nFunc + DBLK_ACCESS_CSV_PT;	/* 機能番号 */
		DblkCtrl.nRecComment = pInDirect->nRecordComment;				/* ｺﾒﾝﾄ有無 */
		memcpy( &DblkCtrl.addrPtMem, &pInDirect->pIndirectAddress->PtMemoryAddress, sizeof(ADDRESS_NUM) );

		/* 間接指定不要な場合は必ず未設定とする */
		if( pInDirect->nFunc != DBLKCMD_DIRECT_PT_CSV ){
			pInDirect->nFileSaveIndirect = 0;	/* ﾌｧｲﾙ保存方法 */
		}
		if( (pInDirect->nFunc != DBLKCMD_DIRECT_CSV_PT) &&
			(pInDirect->nFunc != DBLKCMD_DIRECT_PT_CSV) ){
			pInDirect->nRecordNoIndirect = 0;	/* ﾚｺｰﾄﾞ番号    */
			pInDirect->nFilePlaceIndirect = 0;	/* ﾌｧｲﾙ格納場所 */
		}

		/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
		if( pInDirect->nGroupNoIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pInDirect->pIndirectAddress->GroupIndirectAddress,
								  &pInDirect->pIndirectAddress->numrGroupIndirectAddress,
								  nSynchronized,
								  CHECK_CHANNEL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nGroupNo = pInDirect->pIndirectAddress->numrGroupIndirectAddress.data.wData;
		}else{
			DblkCtrl.nGroupNo = pInDirect->nGroupNo;
		}
		/* ﾚｺｰﾄﾞ番号間接指定時処理 */
		if( pInDirect->nRecordNoIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pInDirect->pIndirectAddress->RecordIndirectAddress,
								  &pInDirect->pIndirectAddress->numrRecordIndirectAddress,
								  nSynchronized,
								  CHECK_CHANNEL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nRecNo = pInDirect->pIndirectAddress->numrRecordIndirectAddress.data.wData;
		}else{
			DblkCtrl.nRecNo = pInDirect->nRecordNo;
		}
		/* ﾌｧｲﾙ保管場所間接指定時処理 */
		if( pInDirect->nFilePlaceIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pInDirect->pIndirectAddress->FilePlaceIndirectAddress,
								  &pInDirect->pIndirectAddress->numrFilePlaceIndirectAddress,
								  nSynchronized,
								  CHECK_BOOL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nDrvType = pInDirect->pIndirectAddress->numrFilePlaceIndirectAddress.data.wData;
		}else{
			DblkCtrl.nDrvType = pInDirect->nFilePlace;
		}
		/* ﾌｧｲﾙ保存方法間接指定時処理 */
		if( pInDirect->nFileSaveIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pInDirect->pIndirectAddress->FileSaveIndirectAddress,
								  &pInDirect->pIndirectAddress->numrFileSaveIndirectAddress,
								  nSynchronized,
								  CHECK_BOOL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nSaveType = pInDirect->pIndirectAddress->numrFileSaveIndirectAddress.data.wData;
		}else{
			DblkCtrl.nSaveType = pInDirect->nFileSave;
		}

	/* レコードコメント呼び出し設定 */
	}else if ( pDat->wAction == MBL_ACTION_DBLK_COMMENT ){
		pRecComment = pDat->pRecord;
		DblkCtrl.nType   = DBLK_ACCESS_RECCOMMENT;			/* 機能番号 */
		DblkCtrl.nRecCnt = pRecComment->nReadRecordNum;		/* 読出しﾚｺｰﾄﾞ数 */
		memcpy( &DblkCtrl.addrPtMem,   &pRecComment->pRecordCommentAddress->PtMemoryAddress,   sizeof(ADDRESS_NUM) );
		memcpy( &DblkCtrl.addrLastRec, &pRecComment->pRecordCommentAddress->LastRecordAddress, sizeof(ADDRESS_NUM) );
		if( pRecComment->nLastRecordWrite == 0 ){
			DblkCtrl.addrLastRec.nType = TYPE_NON;
		}
		/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
		if( pRecComment->nGroupNoIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pRecComment->pRecordCommentAddress->GroupIndirectAddress,
								  &pRecComment->pRecordCommentAddress->numrGroupIndirectAddress,
								  nSynchronized,
								  CHECK_CHANNEL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nGroupNo = pRecComment->pRecordCommentAddress->numrGroupIndirectAddress.data.wData;
		}else{
			DblkCtrl.nGroupNo = pRecComment->nGroupNo;
		}
		
		/* 先頭ﾚｺｰﾄﾞ番号間接指定時処理 */
		if( pRecComment->nTopRecordNoIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pRecComment->pRecordCommentAddress->TopRecordIndirectAddress,
								  &pRecComment->pRecordCommentAddress->numrTopRecordIndirectAddress,
								  nSynchronized,
								  INVALID_CHECK_PTMEM );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nRecNo = pRecComment->pRecordCommentAddress->numrTopRecordIndirectAddress.data.wData;
		}else{
			DblkCtrl.nRecNo = pRecComment->nTopRecordNo;
		}
		/* ﾌｧｲﾙ保管場所間接指定時処理 */
		if( pRecComment->nFilePlaceIndirect ){
			nRet = MBLGetMemData( pHandle,
								  &pRecComment->pRecordCommentAddress->FilePlaceIndirectAddress,
								  &pRecComment->pRecordCommentAddress->numrFilePlaceIndirectAddress,
								  nSynchronized,
								  CHECK_BOOL );
			if( nRet < 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_READ );
			}
			DblkCtrl.nDrvType = pRecComment->pRecordCommentAddress->numrFilePlaceIndirectAddress.data.wData;
		}else{
			DblkCtrl.nDrvType = pRecComment->nFilePlace;
		}
	}else{
		printf("MBLFuncDatablock 未サポート(wAction=%d)\n",pDat->wAction);
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_DATABLOCK );
	}

	nRet = IPSSDblkCmd( pHandle, &DblkCtrl );

	if( nRet == 0 ){
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DBLKCTRL, 0, 0 );
	}else{
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_DATABLOCK );
	}	
}

/**
 * MBLFreeDatablockの説明 \n
 * データブロック制御機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : データブロック制御機能情報 \n
 * @return	NONE \n
 */
void MBLFreeDatablock( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_DBLKCTRL_RUN pDblkCtrl;

	pDblkCtrl = ( PPANEL_MULTIFUNC_DBLKCTRL_RUN )pData;

	if( pDblkCtrl->pDirect ){
		MBL_MEM_FREE( pDblkCtrl->pDirect->pDirectAddress );
		MBL_MEM_FREE( pDblkCtrl->pDirect );
	}
	if( pDblkCtrl->pIndirect ){
		MBL_MEM_FREE( pDblkCtrl->pIndirect->pIndirectAddress );
		MBL_MEM_FREE( pDblkCtrl->pIndirect );
	}
	if( pDblkCtrl->pRecord ){
		MBL_MEM_FREE( pDblkCtrl->pRecord->pRecordCommentAddress );
		MBL_MEM_FREE( pDblkCtrl->pRecord );
	}
}


/**
 * MBLCommandDatablockの説明 \n
 * データブロック制御機能に対する要求処理 \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビットセット機能情報 \n
 * @param	WORD	wCommand \n
 *				I : 要求種別 \n
 * @param	void*	pParam \n
 *				I : 付加情報 \n
 * @param	void*	pResult \n
 *				O : 結果 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果
 */
MBLRESULT MBLCommandDatablock( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized)
{
	short							nRet 		= 0;
	PPANEL_MULTIFUNC_DBLKCTRL_RUN 	pDblkCtrl 	= NULL;
	PPANEL_DBLK_DIRECT				pDirect 	= NULL;
	PPANEL_DBLK_INDIRECT			pInDirect 	= NULL;
	PPANEL_DBLK_RECORDCOMMENT		pRecComment = NULL;

	pDblkCtrl = ( PPANEL_MULTIFUNC_DBLKCTRL_RUN )pData;

	/* 引数チェック */
	if( !pHandle || !pDblkCtrl ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_DBLKCTRL, 0, PANEL_ERROR_BUG );
	}

	switch( wCommand ){
	case MBL_COMMAND_GETACTION:
		/// 非同期の場合のみモニタ値を取得しておく
		if ( nSynchronized==0 ) {
			/* CSV-PLC間設定 */
			if( pDblkCtrl->wAction == MBL_ACTION_DBLK_DIRECT ){
				pDirect = pDblkCtrl->pDirect;
				/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
				if( pDirect->nGroupNoIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pDirect->pDirectAddress->GroupIndirectAddress,
										  &pDirect->pDirectAddress->numrGroupIndirectAddress,
										  nSynchronized,
										  CHECK_CHANNEL );
				}
				/* ﾚｺｰﾄﾞ番号間接指定時処理 */
				if( pDirect->nRecordNoIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pDirect->pDirectAddress->RecordIndirectAddress,
										  &pDirect->pDirectAddress->numrRecordIndirectAddress,
										  nSynchronized,
										  CHECK_CHANNEL );
				}
				/* ﾌｧｲﾙ保管場所間接指定時処理 */
				if( pDirect->nFilePlaceIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pDirect->pDirectAddress->FilePlaceIndirectAddress,
										  &pDirect->pDirectAddress->numrFilePlaceIndirectAddress,
										  nSynchronized,
										  CHECK_BOOL );
				}
				/* ﾌｧｲﾙ保存方法間接指定時処理 */
				if( pDirect->nFileSaveIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pDirect->pDirectAddress->FileSaveIndirectAddress,
										  &pDirect->pDirectAddress->numrFileSaveIndirectAddress,
										  nSynchronized,
										  CHECK_BOOL );
				}			
			/* CSV-PT-PLC間設定 */
			}else if ( pDblkCtrl->wAction == MBL_ACTION_DBLK_INDIRECT ){
				pInDirect = pDblkCtrl->pIndirect;
				/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
				if( pInDirect->nGroupNoIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pInDirect->pIndirectAddress->GroupIndirectAddress,
										  &pInDirect->pIndirectAddress->numrGroupIndirectAddress,
										  nSynchronized,
										  CHECK_CHANNEL );
				}
				/* ﾚｺｰﾄﾞ番号間接指定時処理 */
				if( pInDirect->nRecordNoIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pInDirect->pIndirectAddress->RecordIndirectAddress,
										  &pInDirect->pIndirectAddress->numrRecordIndirectAddress,
										  nSynchronized,
										  CHECK_CHANNEL );
				}
				/* ﾌｧｲﾙ保管場所間接指定時処理 */
				if( pInDirect->nFilePlaceIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pInDirect->pIndirectAddress->FilePlaceIndirectAddress,
										  &pInDirect->pIndirectAddress->numrFilePlaceIndirectAddress,
										  nSynchronized,
										  CHECK_BOOL );
				}				
				/* ﾌｧｲﾙ保存方法間接指定時処理 */
				if( pInDirect->nFileSaveIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pInDirect->pIndirectAddress->FileSaveIndirectAddress,
										  &pInDirect->pIndirectAddress->numrFileSaveIndirectAddress,
										  nSynchronized,
										  CHECK_BOOL );
				}
			/* レコードコメント呼び出し設定 */
			}else if ( pDblkCtrl->wAction == MBL_ACTION_DBLK_COMMENT ){
				pRecComment = pDblkCtrl->pRecord;
				/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
				if( pRecComment->nGroupNoIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pRecComment->pRecordCommentAddress->GroupIndirectAddress,
										  &pRecComment->pRecordCommentAddress->numrGroupIndirectAddress,
										  nSynchronized,
										  CHECK_CHANNEL );
				}
				/* 先頭ﾚｺｰﾄﾞ番号間接指定時処理 */
				if( pRecComment->nTopRecordNoIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pRecComment->pRecordCommentAddress->TopRecordIndirectAddress,
										  &pRecComment->pRecordCommentAddress->numrTopRecordIndirectAddress,
										  nSynchronized,
										  INVALID_CHECK_PTMEM );
				}
				/* ﾌｧｲﾙ保管場所間接指定時処理 */
				if( pRecComment->nFilePlaceIndirect ){
					nRet = MBLGetMemData( pHandle,
										  &pRecComment->pRecordCommentAddress->FilePlaceIndirectAddress,
										  &pRecComment->pRecordCommentAddress->numrFilePlaceIndirectAddress,
										  nSynchronized,
										  CHECK_BOOL );
				}
			}
		}
		break;
	case MBL_COMMAND_SETACTION:
		break;
	default:
		break;
	}
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_DBLKCTRL, pDblkCtrl->wAction, 0 );
}
