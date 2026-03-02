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
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

/**
 * MBLAllocPopupの説明 \n
 * ポップアップ画面制御機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocPopup( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_POPUPCTRL_RUN ) );
}

/**
 * MBLLoadPopupの説明 \n
 * ポップアップ画面制御機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : ポップアップ画面制御機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadPopup( void* pHandle, void* pPopupCtrl, FILE* fp )			
{
	ASSERT(pPopupCtrl != NULL);

	// ファイルからポップアップ画面制御機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_POPUPCTRL(pPopupCtrl, fp) != 1 ) {
#else /* SH_4 */
	if( MBLLoadStruct( pPopupCtrl, sizeof( PANEL_MULTIFUNC_POPUPCTRL_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// ポップアップ画面制御機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_POPUPCTRL(pPopupCtrl);
#endif /* CPU_BIGEND */

	return 0;
}

/**
 * MBLSetAddressPopupの説明 \n
 * ポップアップ画面制御機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : ポップアップ画面制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressPopup( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncPopupの説明 \n
 * ポップアップ画面制御を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : コンテンツ制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncPopup( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	ASSERT(pData != NULL);
	PPANEL_MULTIFUNC_POPUPCTRL_RUN pMem = (PPANEL_MULTIFUNC_POPUPCTRL_RUN)pData;

	if( pMem->nCntrl == 0 )	{			// 自ポップアップ画面を閉じる
		if( IPSSPnlCommandButton( pHandle, 6, -1 ) < 0 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_POPUPCTRL, pMem->nCntrl, PANEL_ERROR_SCREENCHANGE );
		}
	}else if( pMem->nCntrl == 1 ){		// 指定ポップアップ画面を閉じる 
		if( IPSSPnlCommandButton( pHandle, 6, pMem->wNo ) < 0 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_POPUPCTRL, pMem->nCntrl, PANEL_ERROR_SCREENCHANGE );
		}
	} else if( pMem->nCntrl == 2 )	{   // 自ポップアップ画面を移動
		IPSSPnlCommandButton(pHandle, 7, -1);	
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_POPUPCTRL, pMem->nCntrl, 0 );
}

/**
 * MBLFreePopupの説明 \n
 * ポップアップ画面制御機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ポップアップ画面制御機能情報 \n
 * @return	NONE \n
 */
void MBLFreePopup( void* pHandle, void* pData )
{
	;
}
