// @(h) MBLconfirm.cpp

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
 * MBLAllocConfirmの説明 \n
 * 確認ダイアログ機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocConfirm( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_CONFIRM_RUN ) );
}

/**
 * MBLLoadConfirmの説明 \n
 * 確認ダイアログ機能情報の読出しを行う \n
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
long MBLLoadConfirm( void* pHandle, void* pData, FILE* fp )			
{
	/* 確認ダイアログ機能情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_CONFIRM( pData, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( pData, sizeof( PANEL_MULTIFUNC_CONFIRM_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_CONFIRM( pData );
#endif /* CPU_BIGEND*/

	return 0;
}

/**
 * MBLSetAddressConfirmの説明 \n
 * 確認ダイアログ機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : 確認ダイアログ機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressConfirm( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncConfirmの説明 \n
 * 確認ダイアログを表示する \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : 確認ダイアログ機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 * @todo 2. 2008.09.19 [NSV810] NS15対応ｼｽﾃﾑﾒﾆｭｰ SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応
 */
MBLRESULT MBLFuncConfirm( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_CONFIRM_RUN	pConfirm	= NULL;
	PPANEL_MULTIFUNC_PARTS_RUN		partsData	= NULL;
		
	partsData = (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData(pHandle);
	pConfirm	= ( PPANEL_MULTIFUNC_CONFIRM_RUN )pData;
	
	/*todo 2. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
	/*Video制御はON時操作なので、ONを検索*/
	if (
		(TRUE == IPSSIsAnalogTouchPanel()) &&	/*ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ（XGA）*/
		(NULL != partsData->ppnlTouchOn) &&
		(TRUE == MBLIsVideoShiftFunction(pHandle, partsData->ppnlTouchOn->wNum, partsData->ppnlTouchOn->pwFuncID, partsData->ppnlTouchOn->pppnlFunc))	/*Video制御*/
		) {
		;	/*nop*/
	}
	else {
		partsData->nTouchOn = 0;	//CB/57 修正 [MF]確認ダイアログの後にキーボタンを設定すると、マルチファンクション部品がタッチ状態のままになる
	}

	if( pConfirm->wConfID > 0){
		if( IPSSMsbConfirmID( pHandle, pConfirm->wConfID ) != 1 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_CONFIRM, pConfirm->wConfID, PANEL_ERROR_CANCEL );
		}
	}else{			
		if ( IPSSMsbYesNoID(pHandle, IDS_DO_EXEC ) != 1 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_CONFIRM, pConfirm->wConfID, PANEL_ERROR_CANCEL );
		}
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_CONFIRM, pConfirm->wConfID, 0 );

}

/**
 * MBLFreeConfirmの説明 \n
 * 確認ダイアログ機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : 確認ダイアログ機能情報 \n
 * @return	NONE \n
 */
void MBLFreeConfirm( void* pHandle, void* pData )
{
	;
}
