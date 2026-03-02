// ============================================================================
// @(h) IPSSDblkCmd.cpp		NS_Ver7.0	( 2004.06.29 T.Shimizu )

// ============================================================================
// @(s) データブロック操作共通処理
//  

#include "IPSSCommonInclude.h"
#define PANEL_RUN
#include <DBlock.h>
#include <DBlkRun.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
 * データブロックの操作要求 (NSV7.0で新規作成)\n
 * CSV-PTﾒﾓﾘ-PLC間でレコードのR/Wや削除を行うための要求を処理する
 * （処理の実態はDblockRun.l内に実装する）
 *
 * @param void				*pHandle \n
 *			I: 部品ハンドル
 * @param PDBLK_CMDCTRL		pDblkCtrl \n
 *		   I: データブロック操作設定情報
 *
 * @return	0     = 正常終了\n
 * @return	0以外 = データログの指定処理で異常番号
 *
 */
short IPSSDblkCmd( 
		void			*pHandle,
		void			*pDblkData)
{	
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	PPANEL_DBLOCK_RUN	pData;
	PDBLK_CMDCTRL		pDblkCtrl;

	pudData   = (PPANEL_USER_DLL)pHandle;
	pDblkCtrl = (PDBLK_CMDCTRL)pDblkData;
	if( (pDblkCtrl==NULL) || (pudData==NULL) ){ return -1; }
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();		/* pprgGlobalのﾎﾟｲﾝﾀを取得 */
	if( pprgGlobal == NULL ){ return -1; }
	pData = (PPANEL_DBLOCK_RUN)pprgGlobal->getdatablockdata();		/* ﾃﾞｰﾀﾌﾞﾛｯｸ設定情報のﾎﾟｲﾝﾀを取得 */
	if( pData == NULL ){ return -1; }
	memcpy( &pData->CmdCtrl, pDblkCtrl, sizeof(DBLK_CMDCTRL) );
	if(pprgGlobal->isdblockaccess()){
		return pprgGlobal->dblockaccess(pHandle, pDblkCtrl->nType, 0);
	}else{
		return -1;
	}
#else
	pprgGlobal = pudData->pprgGlobal;
	if( pprgGlobal == NULL ){ return -1; }
	pData = (PPANEL_DBLOCK_RUN)pprgGlobal->pDBlock;
	if( pData == NULL ){ return -1; }
	memcpy( &pData->CmdCtrl, pDblkCtrl, sizeof(DBLK_CMDCTRL) );
	if(pprgGlobal->procDBlockAccess){
		return pprgGlobal->procDBlockAccess(pHandle, pDblkCtrl->nType, 0);
	}else{
		return -1;
	}
#endif
}
