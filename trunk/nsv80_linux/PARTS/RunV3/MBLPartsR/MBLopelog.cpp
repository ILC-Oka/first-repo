// @(h) MBLOpelog.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数（SYSMEM)群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"
#include "apt2api.h"
#include "run.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#ifndef MAX_COMMENT 
#define MAX_COMMENT 32
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

/**
 * MBLAllocOpelogの説明 \n
 * メモリ操作機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocOpelog( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_SYSMEM ) );
}

/**
 * MBLLoadOpelogの説明 \n
 * メモリ操作機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : 確認ダイアログ機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadOpelog( void* pHandle, void* pData, FILE* fp )			
{
	ASSERT(pData != NULL);

	PPANEL_MULTIFUNC_SYSMEM			 	pSysmem	= NULL;
	PPANEL_MULTIFUNC_PARTS_RUN 			pMem 	= (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData(pHandle);

	pSysmem = ( PPANEL_MULTIFUNC_SYSMEM )pData;

	// ファイルから
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_SYSMEM(pSysmem, fp) != 1 ) {
#else /* SH_4 */
	if( MBLLoadStruct( pSysmem, sizeof( PANEL_MULTIFUNC_SYSMEM ), fp ) ){
#endif /* SH_4 */
		return 1;
	}
#ifdef CPU_BIGEND
	// メモリ操作機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_SYSMEM(pSysmem);
#endif /* CPU_BIGEND */
	return 0;
}

/**
 * MBLSetAddressOpelogの説明 \n
 * メモリ操作機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : メモリ操作機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressOpelog( void* pHandle, void* pData, short nSynchronized, short nType )
{
	return;
}

/**
 * MBLFuncOpelogclearの説明 \n
 * 操作ログクリアを行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : メモリ操作機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncOpelog( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	ASSERT( pData != NULL );

	PPANEL_USER_DLL 	pudData;
	PPANEL_MULTIFUNC_SYSMEM			 	pSysmem	= NULL;

	long 			lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	int 			nPC = 0;
	pudData = (PPANEL_USER_DLL)pHandle;	/* 部品情報ポインタ		*/
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/

	pSysmem = ( PPANEL_MULTIFUNC_SYSMEM )pData;

//printf("pSysmem->wAction=%ld\n", pSysmem->wAction );
	
	switch(pSysmem->wAction){
		case SB_OPELOG_CLEAR:
			/* ------------------------------------------------------ */
			/* 操作ログ初期化 */
			/* ------------------------------------------------------ */
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INIT_OPELOG, 1, nPC);

			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_OPELOGCLEAR, 0, 0 );

		case SB_OPELOG_SAVE:
			// ------------------------------------------------------
			// 操作ログ保存
			// ------------------------------------------------------
#ifdef _LINUX
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_SAVE_OPELOG_OM, 1, nPC);
#else
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_SAVE_OPELOG, 1, nPC);
#endif
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_OPELOGSAVE, 0, 0 );
			
		default:
			return 0;
	}
}

/**
 * MBLFreeOpelogの説明 \n
 * メモリ操作機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : メモリ操作機能情報 \n
 * @return	NONE \n
 */
void MBLFreeOpelog( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_SYSMEM	pFunc = NULL;
	
	pFunc = ( PPANEL_MULTIFUNC_SYSMEM )pData;
	
	/*FREE?*/
	
	return;
}

