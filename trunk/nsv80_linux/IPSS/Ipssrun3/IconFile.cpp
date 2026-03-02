// ============================================================================
// @(h) ICONFILE.cpp		NS_Ver6.0	( 2004.05.11 Z.Jiang )

// ============================================================================
// @(s) NS-Dアイコンイメージファイルユーザ編集機能で、ユーザ指定イメージファイル情報を取得する
//  

// ============================================================================
/**
 * @file ICONFILD.cpp
 * NS-Dアイコンイメージファイルユーザ編集機能で、ユーザ指定イメージファイル情報を取得する\n
 *
*/

// ============================================================================
#include "IPSSCommonInclude.h"
#include <pnlalarm.h>
#define PANEL_RUN
#include <DBlock.h>
#include <DBlkRun.h>
#include <pnltrend.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
 * アラーム部品アイコンイメージファイル名を取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param unsigned short nID \n
 *		   O: アイコンID
 * @return _TCHAR* フィル名\n
 * （NULL:Ver6以前のプロジェクトもしくは、ユーザ編集なしの場合／NULL以外：イメージファイル名）
 * @see  
 * @note Ver6.0 アイコンユーザ編集対応時追加
 */
_TCHAR* WINAPI IPSSGetAlmIconFile( 
							void *pHandle,		// 部品ハンドル
							unsigned short nID)	// アイコンID 
{	
	WORD wCheck = 0x0001;
	PPANEL_USER_DLL pudData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_ALARM_RUN pAlarm;

	if( pHandle==NULL ){ return NULL; }

#ifdef _LINUX
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( pprgGlobal==NULL ){ return NULL; }
	pAlarm = (PPANEL_ALARM_RUN)pprgGlobal->getalarmdata();
	if( pAlarm==NULL ){ return NULL; }
#else
	pprgGlobal = pudData->pprgGlobal;
	if( pprgGlobal==NULL ){ return NULL; }
	pAlarm = (PPANEL_ALARM_RUN)pprgGlobal->pAlarm;
	if( pAlarm==NULL ){ return NULL; }
#endif
	if( pAlarm->pIconInfo == NULL ){ return NULL; }
	if( pAlarm->pIconInfo->wIconStatus > 0x7ff){ return NULL; }
	if((pAlarm->pIconInfo->wIconStatus & (wCheck << nID)) == 0){
		return NULL;
	}
	if((nID < 0) || (nID > 10)){
		return NULL;
	}

	return(pAlarm->pIconInfo->szIconFileName[nID]) ;
}

/**
 * データログ部品アイコンイメージファイル名を取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param unsigned short nID \n
 *		   O: アイコンID
 * @return _TCHAR* フィル名\n
 * （NULL:Ver6以前のプロジェクトもしくは、ユーザ編集なしの場合／NULL以外：イメージファイル名）
 * @see  
 * @note Ver6.0 アイコンユーザ編集対応時追加
 */
_TCHAR* WINAPI IPSSGetTrendIconFile( 
							void *pHandle,		// 部品ハンドル
							unsigned short nID)	// アイコンID 
{	
	WORD wCheck = 0x0001;
	PPANEL_USER_DLL pudData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DLOG_RUN pTrend;

	if( pHandle==NULL ){ return NULL; }

#ifdef _LINUX
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( pprgGlobal==NULL ){ return NULL; }
	pTrend = (PPANEL_DLOG_RUN)pprgGlobal->gettrenddata();
	if( pTrend==NULL ){ return NULL; }
	if( pTrend->IconInfo.wIconStatus == 0 ) { return NULL; }
	if( pTrend->IconInfo.wIconStatus > 0xff){ return NULL; }
	if((pTrend->IconInfo.wIconStatus & (wCheck << nID)) == 0){
		return NULL;
	}
	if((nID < 0) || (nID > 7)){
		return NULL;
	}
	return(pTrend->IconInfo.szIconFileName[nID]) ;
#else
	pprgGlobal = pudData->pprgGlobal;
	if( pprgGlobal==NULL ){ return NULL; }
	pTrend = (PPANEL_DLOG_RUN)pprgGlobal->pTrend;
	if( pTrend==NULL ){ return NULL; }
	if( pTrend->pIconInfo == NULL ) { return NULL; }
	if( pTrend->pIconInfo->wIconStatus > 0xff){ return NULL; }
	if((pTrend->pIconInfo->wIconStatus & (wCheck << nID)) == 0){
		return NULL;
	}
	if((nID < 0) || (nID > 7)){
		return NULL;
	}

	return(pTrend->pIconInfo->szIconFileName[nID]) ;
#endif
}

/**
 * データブロック部品アイコンイメージファイル名を取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param unsigned short nID \n
 *		   O: アイコンID
 * @return _TCHAR* フィル名\n
 * （NULL:Ver6以前のプロジェクトもしくは、ユーザ編集なしの場合／NULL以外：イメージファイル名）
 * @see  
 * @note Ver6.0 アイコンユーザ編集対応時追加
 */
_TCHAR* WINAPI IPSSGetDBlkIconFile( 
							void *pHandle,		// 部品ハンドル
							unsigned short nID)	// アイコンID 
{	
	BYTE bCheck = 0x01;
	PPANEL_USER_DLL pudData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DBLOCK_RUN pDblk;

	if( pHandle==NULL ){ return NULL; }

#ifdef _LINUX
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( pprgGlobal==NULL ){ return NULL; }
	pDblk = (PPANEL_DBLOCK_RUN)pprgGlobal->getdatablockdata();
	if( pDblk==NULL ){ return NULL; }
#else
	pprgGlobal = pudData->pprgGlobal;
	if( pprgGlobal==NULL ){ return NULL; }
	pDblk = (PPANEL_DBLOCK_RUN)pprgGlobal->pDBlock;
	if( pDblk==NULL ){ return NULL; }
#endif
	if( pDblk->pIconInfo == NULL ){ return NULL; }
	if( pDblk->head.bIconStatus > 0x3f ){ return NULL; }
	if((pDblk->head.bIconStatus & (bCheck << nID)) == 0){
		return NULL;
	}
	if((nID < 0) || (nID > 5)){
		return NULL;
	}

	return(pDblk->pIconInfo->szIconFileName[nID]) ;
}
