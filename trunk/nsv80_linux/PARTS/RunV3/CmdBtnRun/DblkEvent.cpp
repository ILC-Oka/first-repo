//	@(h) DblkEvent.cpp

// @(s) 
//		Command ボタン部品のデータブロック操作用処理
//

// 修正履歴
// 2004.06.29 新規作成

#include "partscommoninclude.h"
#include "StructCmdBtn.h"
#include "CmdBtnRun.h"
#define PANEL_RUN
#include "DBlock.h"
#include "DBlkRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
* コマンドボタンで必要なイベント処理実施\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	PPANEL_BUTTON3_RUN	pDat		I:部品設定
*
* @return	0     = 正常終了\n
* @return	0以外 = データログの指定処理で異常番号
*
* @see	EventParts
*
*/
short DblkEvent( 
	void* pHandle,				//(i)部品ハンドル
	PPANEL_BUTTON3_RUN pDat )	// (i):部品設定
{
	short							nRet;
	DBLK_CMDCTRL					DblkCtrl;
	PPANEL_DBLK_DIRECT				pDirect;
	PPANEL_DBLK_INDIRECT			pInDirect;
	PPANEL_DBLK_RECORDCOMMENT		pRecComment;

	BOOL	bGroup  = FALSE;	/* ｸﾞﾙｰﾌﾟ番号間接指定有無   */
	BOOL	bRecord = FALSE;	/* ﾚｺｰﾄﾞ番号間接指定有無    */
	BOOL	bDrive  = FALSE;	/* ﾌｧｲﾙ保存場所間接指定有無 */
	BOOL	bSave   = FALSE;	/* ﾌｧｲﾙ保存方法間接指定有無 */

	/* パラメータチェック */
	if( (pHandle==NULL) || (pDat==NULL) ){ return -1; }
	if( pDat->nAction2 == 0 ){ return -1; }

	memset( &DblkCtrl, 0x00, sizeof(DblkCtrl) );
	DblkCtrl.nCallFunc = DBLK_FUNC_CMDBTN;	/* ｺﾏﾝﾄﾞﾎﾞﾀﾝから呼び出し */

	/* CSV-PLC間設定 */
	if( pDat->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT ){
		pDirect = &pDat->func.DblkDirect;
		DblkCtrl.nType = pDirect->nFunc + DBLK_ACCESS_CSV_PLC;	/* 機能番号 */

		/* 間接指定不要な場合は必ず未設定とする */
		if( pDirect->nFunc!=DBLKCMD_DIRECT_PLC_CSV ){
			pDirect->nFileSaveIndirect = 0;	/* ﾌｧｲﾙ保存方法 */
		}

		if( pDirect->nGroupNoIndirect ){	/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			bGroup = TRUE;
		}else{
			DblkCtrl.nGroupNo = pDirect->nGroupNo;
		}
		if( pDirect->nRecordNoIndirect ){	/* ﾚｺｰﾄﾞ番号間接指定時処理 */
			bRecord = TRUE;
		}else{
			DblkCtrl.nRecNo = pDirect->nRecordNo;
		}
		if( pDirect->nFilePlaceIndirect ){	/* ﾌｧｲﾙ保管場所間接指定時処理 */
			bDrive = TRUE;
		}else{
			DblkCtrl.nDrvType = pDirect->nFilePlace;
		}
		if( pDirect->nFileSaveIndirect ){	/* ﾌｧｲﾙ保存方法間接指定時処理 */
			bSave = TRUE;
		}else{
			DblkCtrl.nSaveType = pDirect->nFileSave;
		}
	}
	/* CSV-PT-PLC間設定 */
	else if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ){
		pInDirect = &pDat->func.DblkInDirect;
		DblkCtrl.nType       = pInDirect->nFunc + DBLK_ACCESS_CSV_PT;	/* 機能番号 */
		DblkCtrl.nRecComment = pInDirect->nRecordComment;				/* ｺﾒﾝﾄ有無 */
		memcpy( &DblkCtrl.addrPtMem, &pInDirect->pAddress->PtMemoryAddress, sizeof(ADDRESS_NUM) );

		/* 間接指定不要な場合は必ず未設定とする */
		if( pInDirect->nFunc!=DBLKCMD_DIRECT_PT_CSV ){
			pInDirect->nFileSaveIndirect = 0;	/* ﾌｧｲﾙ保存方法 */
		}
		if( (pInDirect->nFunc!=DBLKCMD_DIRECT_CSV_PT) &&
			(pInDirect->nFunc!=DBLKCMD_DIRECT_PT_CSV) ){
			pInDirect->nRecordNoIndirect = 0;	/* ﾚｺｰﾄﾞ番号    */
			pInDirect->nFilePlaceIndirect = 0;	/* ﾌｧｲﾙ格納場所 */
		}

		if( pInDirect->nGroupNoIndirect ){	/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			bGroup = TRUE;
		}else{
			DblkCtrl.nGroupNo = pInDirect->nGroupNo;
		}
		if( pInDirect->nRecordNoIndirect ){	/* ﾚｺｰﾄﾞ番号間接指定時処理 */
			bRecord = TRUE;
		}else{
			DblkCtrl.nRecNo = pInDirect->nRecordNo;
		}
		if( pInDirect->nFilePlaceIndirect ){	/* ﾌｧｲﾙ保管場所間接指定時処理 */
			bDrive = TRUE;
		}else{
			DblkCtrl.nDrvType = pInDirect->nFilePlace;
		}
		if( pInDirect->nFileSaveIndirect ){	/* ﾌｧｲﾙ保存方法間接指定時処理 */
			bSave = TRUE;
		}else{
			DblkCtrl.nSaveType = pInDirect->nFileSave;
		}
	}
	/* レコードコメント呼び出し設定 */
	else if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT ){
		pRecComment = &pDat->func.RecComment;
		DblkCtrl.nType   = DBLK_ACCESS_RECCOMMENT;			/* 機能番号 */
		DblkCtrl.nRecCnt = pRecComment->nReadRecordNum;		/* 読出しﾚｺｰﾄﾞ数 */
		memcpy( &DblkCtrl.addrPtMem,   &pRecComment->pAddress->PtMemoryAddress,   sizeof(ADDRESS_NUM) );
		memcpy( &DblkCtrl.addrLastRec, &pRecComment->pAddress->LastRecordAddress, sizeof(ADDRESS_NUM) );
		if( pRecComment->nLastRecordWrite == 0 ){
			DblkCtrl.addrLastRec.nType = TYPE_NON;
		}
		if( pRecComment->nGroupNoIndirect ){	/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
			bGroup = TRUE;
		}else{
			DblkCtrl.nGroupNo = pRecComment->nGroupNo;
		}
		if( pRecComment->nTopRecordNoIndirect ){/* 先頭ﾚｺｰﾄﾞ番号間接指定時処理 */
			bRecord = TRUE;
		}else{
			DblkCtrl.nRecNo = pRecComment->nTopRecordNo;
		}
		if( pRecComment->nFilePlaceIndirect ){	/* ﾌｧｲﾙ保管場所間接指定時処理 */
			bDrive = TRUE;
		}else{
			DblkCtrl.nDrvType = pRecComment->nFilePlace;
		}
	}
	else{
		return -1;		/* nAction2はNSV62では[3]までしか無い */
	}

	/* 間接指定の設定を取得する */
	if( bGroup ){	/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
		if( IPSSIsNumrSet(&pDat->numrGroupIndirect) ){
			IPSSIsNumrData( &pDat->numrGroupIndirect, &DblkCtrl.nGroupNo );
		}else{
			return -1;
		}
	}
	if( bRecord ){	/* ﾚｺｰﾄﾞ番号間接指定時処理 */
		if( IPSSIsNumrSet(&pDat->numrRecNoIndirect) ){
			IPSSIsNumrData( &pDat->numrRecNoIndirect, &DblkCtrl.nRecNo );
		}else{
			return -1;
		}
	}
	if( bDrive ){	/* ﾌｧｲﾙ保管場所間接指定時処理 */
		if( IPSSIsNumrSet(&pDat->numrFilePlaceIndirect) ){
			IPSSIsNumrData( &pDat->numrFilePlaceIndirect, &DblkCtrl.nDrvType );
		}else{
			return -1;
		}
	}
	if( bSave ){	/* ﾌｧｲﾙ保存方法間接指定時処理 */
		if( IPSSIsNumrSet(&pDat->numrSaveTypeIndirect) ){
			IPSSIsNumrData( &pDat->numrSaveTypeIndirect, &DblkCtrl.nSaveType );
		}else{
			return -1;
		}
	}

	nRet = IPSSDblkCmd( pHandle, &DblkCtrl );
	return nRet;
}
