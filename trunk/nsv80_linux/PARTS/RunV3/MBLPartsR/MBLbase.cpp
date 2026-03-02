// @(h) MBLbase.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		ランからの要求(初期化要求、終了要求)に対応する関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

BOOL g_bMsgDisp;			// マルチファンクション機能実行中フラグ（TRUE:処理中/FALSE:未処理)

/**
 * MBLPartsInitの説明 \n
 * 部品情報の初期化を行う \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	0 \n
 *
 * @see	MBL_IPPIOnCommand \n
 * @todo 1. 2008/09/12 [APT08-035] MFの実行中フラグを部品毎に持たせるように修正
 * @todo 2. 2009.01.22 [NSV820]画面切換高速化
 */
long MBLPartsInit( void* pHandle )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	PPANEL_MULTIFUNC_TOUCH_RUN	ppnlTouch	= NULL;
	int							i			= 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	/* 入力許可間接指定時の動作 */
	if( pData->addrInput.nType < TYPE_LOCAL ){
		ppnlTouch = pData->ppnlTouch;
		if( ppnlTouch ){
			ppnlTouch->nIndirectAction = 0;
		}		
	}

	/* 表示／非表示間接指定時の動作 */
	if( pData->addrDisp.nType < TYPE_LOCAL ){
		pData->nIndirectDisp = 0;
	}

	/* フリッカ登録 */
	if( pData->wFlickerIndex > 0 ){
		if( pData->addrFlicker.nType == TYPE_WORD ){
			IPSSPartsStartFlicker( pHandle, pData->wFlickerIndex );
		}
	}

	/* グループ指定登録 */
	IPSSPartsSetRadio( pHandle, pData->wGroupIndex );
		
	/* フォントインデックス確保 */
	pData->pnFontNum = ( short* )calloc( pData->wStateNum * IPSSGetLanguageNum( pHandle ), sizeof( short ) );
	if( pData->pnFontNum == NULL ){
		return 0;
	}
	
	IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize , pData->pvUserData );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_INIT, pData->szLibName, 0 );

	pData->nInit	= 1;
	pData->g_bMsgDisp		= FALSE;	// todo 1. MF実行フラグを部品毎にOFFにしておく

	pData->nCommOK = 0;					// 通信後にイベントを有効にするためのフラグ初期化
	pData->nAutoDispClear = 0;			// 自動復帰ありモード消去フラグ 1:消去中, 0:通常

	return 0;
}

/**
 * MBLPartsQuitの説明 \n
 * 部品情報の終了処理を行う \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	0 \n
 *
 * @see	MBL_IPPIOnCommand \n
 */
long MBLPartsQuit( void* pHandle )
{
	return 0;
}


