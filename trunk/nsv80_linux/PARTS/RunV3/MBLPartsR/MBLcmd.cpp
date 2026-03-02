// @(h) MBLcmd.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		ランからの要求(モニタ登録、モニタ要求)に対応する関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


extern PANEL_MULTI_FUNC_PROC mblproc[PANEL_FUNCTION_NUM];

int GetCheckDataTypeForDisplay( int nDispType, int nDataType );
int GetCheckDataTypeForCaption( int nCaptionType );
int GetCheckDataTypeForValueChange( int nType );
BOOL MBL_CanCommOK( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData );

/**
 * MBLDeviceInitの説明 \n
 * 部品内で使用する全ての通信アドレスの初期化を行う \n
 * 通信アドレス構造体(ADDRESS_NUMM)からモニタ値格納構造体(NUM_NUM_RUN)へ変換する \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 *
 * @return	BOOL \n
 *				TRUE : 正常終了 \n
 *				FALSE: 以上終了 \n
 *
 * @see	MBL_IPPIOnCommand \n
 * @todo 1. 2007.05.25 [仕様追加] タッチON/OFF/アドレスに連動機能追加
 */
BOOL MBLDeviceInit( void* pHandle )
{
	PPANEL_MULTIFUNC_PARTS_RUN			pData			= NULL;
	PPANEL_MULTIFUNC_VALUECHANGE_RUN	ppnlValueChange = NULL;
	PPANEL_MULTIFUNC_TOUCH_RUN			ppnlTouch		= NULL;
	int									i				= 0;
	
	/* 引数チェック */
	if( pHandle == NULL ){
		return FALSE;
	}

	/* 部品情報取得 */
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	if( pData == NULL ){
		return FALSE;
	}
	/* 表示アドレス1,2 */
	if( MBL_USE_ADDRESS1( pData->wDispType ) ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrDisp1, &pData->addrDisp1 );
	}
	if( MBL_USE_ADDRESS2( pData->wDispType ) ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrDisp2, &pData->addrDisp2 );
	}
	
	/* ワードアドレスの設定値 */
	if( pData->wDispType == DISP_TYPE_WORDADDRESS_SAME ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrCompare, &pData->addrCompare );
	}
	
	/* 色情報 */
	for( i = 0; i < pData->wColorNum; i++ ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->ppnlColor[i].numrColor, &pData->ppnlColor[i].addrColor );
	}
	
	/* 周辺枠ON/OFF連動アドレス */
	if( pData->nFrameOnOff == 1 ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrFrame, &pData->addrFrame );
	}

	/* 銘板切換アドレスの確認 */
	/* todo 1. 2007.05.25 仕様追加 : タッチ/ビットアドレスのON/OFFに連動 */
	if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_BIT			||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_WORD			||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_CAPTIONFILE	||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_TOUCH_AND_BIT){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrChangeCaption, &pData->addrChangeCaption );
	}

	/* 文字色間接指定アドレス */
	if( pData->nIndirectCaptionColor == 1 ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrCaptionColor, &pData->addrCaptionColor );
	}

	/* 入力許可間接指定アドレス */
	if( pData->ppnlTouch ){
		ppnlTouch = pData->ppnlTouch;
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrInput, &pData->addrInput );
	}

	/* 表示／非表示間接指定アドレス */
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrDisp, &pData->addrDisp );

	/* フリッカ開始タイミング */ 
	if( pData->wFlickerIndex > 0 ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pData->numrFlicker, &pData->addrFlicker );
	}
	
	/* 値変化時 */
	if( pData->ppnlValueChange ){
		ppnlValueChange = pData->ppnlValueChange;
		/* トリガアドレス */
		IPSSDeviceAdrCopy2NumDefault( pHandle, &ppnlValueChange->numrTrigger, &ppnlValueChange->addrTrigger );		
	}

	/* タッチON時のマルチファンクション */
	if( pData->ppnlTouchOn ){
		for( i = 0; i < pData->ppnlTouchOn->wNum; i++ ){
			mblproc[pData->ppnlTouchOn->pwFuncID[i]].procSetAddress( pHandle, pData->ppnlTouchOn->pppnlFunc[i], pData->nSynchronized, 0 );
		}
	}
	/* タッチOFF時のマルチファンクション */
	if( pData->ppnlTouchOff ){
		for( i = 0; i < pData->ppnlTouchOff->wNum; i++ ){
			mblproc[pData->ppnlTouchOff->pwFuncID[i]].procSetAddress( pHandle, pData->ppnlTouchOff->pppnlFunc[i], pData->nSynchronized, 0 );
		}
	}
	/* 値変化時のマルチファンクション */
	if( pData->ppnlValueChange ){
		for( i = 0; i < pData->ppnlValueChange->wNum; i++ ){
			mblproc[pData->ppnlValueChange->pwFuncID[i]].procSetAddress( pHandle, pData->ppnlValueChange->pppnlFunc[i], pData->nSynchronized, 0 );
		}
	}
	
	return TRUE;
}

/**
 * MBLLocalInitの説明 \n
 * 部品内で使用する全ての通信アドレスの初期化を行う \n
 * 通信アドレス構造体(ADDRESS_NUMM)からモニタ値格納構造体(NUM_NUM_RUN)へ変換する \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 *
 * @return	BOOL \n
 *			TRUE : 正常終了 \n
 *			FALSE: 異常終了 \n
 *
 * @see	MBL_IPPIOnCommand \n
 */
BOOL MBLLocalInit( void* pHandle )
{
	PPANEL_MULTIFUNC_PARTS_RUN			pData			= NULL;
	PPANEL_MULTIFUNC_VALUECHANGE_RUN	ppnlValueChange = NULL;
	PPANEL_MULTIFUNC_TOUCH_RUN			ppnlTouch		= NULL;
	int									i				= 0;
	
	/* 引数チェック */
	if( pHandle == NULL ){
		return FALSE;
	}

	/* 部品情報取得 */
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	if( pData == NULL ){
		return FALSE;
	}

	/* 表示アドレス1,2 */
	if( MBL_USE_ADDRESS1( pData->wDispType ) ){
		IPSSDeviceAdr2Local( pHandle, &pData->numrDisp1, &pData->addrDisp1, GetCheckDataTypeForDisplay( pData->wDispType, pData->wType ) );
	}
	if( MBL_USE_ADDRESS2( pData->wDispType ) ){
		IPSSDeviceAdr2Local( pHandle, &pData->numrDisp2, &pData->addrDisp2, GetCheckDataTypeForDisplay( pData->wDispType, pData->wType ) );
	}

	/* ワードアドレスの設定値 */
	if( pData->wDispType == DISP_TYPE_WORDADDRESS_SAME ){
		/* 2010.07.28 NSV840 CB#30対応 : 表示切換方式を設定値指定で2ワードタグを設定値に設定すると本体でエラーとなる */
		IPSSDeviceAdr2Local( pHandle, &pData->numrCompare, &pData->addrCompare, CHECK_CHANNEL );
	}

	/* 色情報 */
	for( i = 0; i < pData->wColorNum; i++ ){
		IPSSDeviceAdr2Local( pHandle, &pData->ppnlColor[i].numrColor, &pData->ppnlColor[i].addrColor, CHECK_CHANNEL );
	}

	/* 周辺枠ON/OFF連動アドレス */
	if( pData->nFrameOnOff == 1 ){
		IPSSDeviceAdr2Local( pHandle, &pData->numrFrame, &pData->addrFrame, CHECK_BOOL );
	}

	/* 銘板切換アドレスの確認 */
	/* todo 1. 2007.05.25 仕様追加 : タッチ/ビットアドレスのON/OFFに連動 */
	if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_BIT			||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_WORD			||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_CAPTIONFILE	||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_TOUCH_AND_BIT){
		IPSSDeviceAdr2Local( pHandle, &pData->numrChangeCaption, &pData->addrChangeCaption, GetCheckDataTypeForCaption(pData->nChangeCaptionWay) );
	}

	/* 文字色間接指定アドレス */
	if( pData->nIndirectCaptionColor == 1 ){
		IPSSDeviceAdr2Local( pHandle, &pData->numrCaptionColor, &pData->addrCaptionColor, CHECK_CHANNEL );
	}

	/* 入力許可間接指定アドレス */
	if( pData->ppnlTouch ){
		ppnlTouch = pData->ppnlTouch;
		IPSSDeviceAdr2Local( pHandle, &pData->numrInput, &pData->addrInput, CHECK_BOOL );
	}
	
	/* 表示／非表示間接指定アドレス */
	IPSSDeviceAdr2Local( pHandle, &pData->numrDisp, &pData->addrDisp, CHECK_BOOL );

	/* フリッカ開始タイミング */ 
	if( pData->wFlickerIndex > 0 ){
		IPSSDeviceAdr2Local( pHandle, &pData->numrFlicker, &pData->addrFlicker, CHECK_BOOL );
	}	

	/* 値変化時 */
	if( pData->ppnlValueChange ){
		ppnlValueChange = pData->ppnlValueChange;
		/* トリガアドレス */
		IPSSDeviceAdr2Local( pHandle, &ppnlValueChange->numrTrigger, &ppnlValueChange->addrTrigger, GetCheckDataTypeForValueChange(ppnlValueChange->wType) );
	}

	/* タッチON時のマルチファンクション */
	if( pData->ppnlTouchOn ){
		for( i = 0; i < pData->ppnlTouchOn->wNum; i++ ){
			mblproc[pData->ppnlTouchOn->pwFuncID[i]].procSetAddress( pHandle, pData->ppnlTouchOn->pppnlFunc[i], pData->nSynchronized, 1 );
		}
	}
	/* タッチOFF時のマルチファンクション */
	if( pData->ppnlTouchOff ){
		for( i = 0; i < pData->ppnlTouchOff->wNum; i++ ){
			mblproc[pData->ppnlTouchOff->pwFuncID[i]].procSetAddress( pHandle, pData->ppnlTouchOff->pppnlFunc[i], pData->nSynchronized, 1 );
		}
	}
	/* 値変化時のマルチファンクション */
	if( pData->ppnlValueChange ){
		for( i = 0; i < pData->ppnlValueChange->wNum; i++ ){
			mblproc[pData->ppnlValueChange->pwFuncID[i]].procSetAddress( pHandle, pData->ppnlValueChange->pppnlFunc[i], pData->nSynchronized, 1 );
		}
	}
	
	return TRUE;
}


/**
 * MBLDataGetの説明 \n
 * モニタ値を取得し、前回値と比較して変化の有無を確認する \n
 * マルチ実行機能を実施するタイミングを満たせば、マルチ実行機能を実施する \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 *
 * @return BOOL \n
 *			TRUE : 変化有り\n
 *			FALSE: 変化無し\n
 * @todo 1. 2006.10.16 [NSV670]ONディレイ追加 \n
 *
 * @see	MBL_IPPIOnCommand \n
 * @todo 1. 2008/09/12 [APT08-035] MFの実行中フラグを部品毎に持たせるように修正
 * @todo 2. 2009/01/22 [NSV820]画面切換高速化
 * @todo 3. 2010/10/05 [APT10-018]ONディレイ直前でタッチOFFするとONのままになる件対応
 */
BOOL MBLDataGet( void* pHandle )
{
	PPANEL_MULTIFUNC_PARTS_RUN			pData			= NULL;		/* 部品情報 */
	PPANEL_MULTIFUNC_VALUECHANGE_RUN	ppnlValueChange = NULL;		/* 値変化時情報  */
	WORD								wData			= 0;		/* 値 */
	short								nChanged		= 0;		/* 更新フラグ */
	short								nDisp			= 0;		/* 表示／非表示フラグ */
	BOOL								bSpend			= FALSE;	/* 経過時間フラグ */
	RECT								rBounds			= { 0 };	/* 部品矩形領域 */
	RECT								rFrame			= { 0 };	/* 親フレーム矩形領域 */
	short								x				= 0;		/* 仮想タッチON/OFFを通知するX座標 */
	short								y				= 0;		/* 仮想タッチON/OFFを通知するY座標 */
	BOOL								bRet			= FALSE;	/* 戻り値*/
	int									i				= 0;		/* カウンタ */

	/* 引数チェック */
	if( pHandle == NULL ){
		return FALSE;
	}

	/* 部品情報取得 */
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	if( pData == NULL ){
		return FALSE;
	}

	/// todo 1. 部品毎に処理中フラグを確認する
	if ( pData->g_bMsgDisp ) {
		return FALSE;
	}

	/* todo 1 */
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rFrame );
	//========================================================================================
	//  [NSV3 Porting] :Bound Adjustment
	//========================================================================================
	x = (short)(rFrame.left + rBounds.left	+ ( rBounds.right - rBounds.left ) / 2);		//[NSV3 Porting]
	y = (short)(rFrame.top	+ rBounds.top	+ ( rBounds.bottom - rBounds.top ) / 2);		//[NSV3 Porting]

	if( pData->ppnlTouch ){
		/* 二度押し経過時間確認 */
		if( pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINSTART || pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINEND ){
			bSpend = MBLCheckSpendTime( pData->ppnlTouch->tmTouchAgain, pData->ppnlTouch->wTouchAgain, pData->ppnlTouch->ulTimeTouchAgainEnd );		
			/// 受付完了時間が経過した？
			if( bSpend ){
				pData->nChanged = 1;
				pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_NORMAL;
				pData->nDelayStatus = pData->nTouchOn ? MBL_SAFETY_TOUCHAGAINCANCEL : MBL_SAFETY_NONE;
			}

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

		}

		/* ONディレイ経過時間確認 */		
		if( pData->nDelayStatus == MBL_SAFETY_ONSTART ){
			bSpend = MBLCheckSpendTime( pData->ppnlTouchOn->tmOnDelay, pData->ppnlTouchOn->wTickOnDelay, pData->ppnlTouchOn->ulTimeOnDelay );
			if( bSpend ){
				pData->nDelayStatus = MBL_SAFETY_ONEND;
				IPSSPlusMinusTouchCount( pHandle, 0, TRUE );
				//todo 3. [APT10-018] PostMessageをSendMessageに変更
				IPSSPostMessage( pHandle, WM_USER_ONDELAY, 0, x + ( y << 16 ) );				//[NSV3 Porting]
			}

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */
		}

		/* OFFディレイ経過時間確認 */
		if( pData->nDelayStatus == MBL_SAFETY_OFFSTART ){
			bSpend = MBLCheckSpendTime( pData->ppnlTouchOff->tmOffDelay, pData->ppnlTouchOff->wTickOffDelay, pData->ppnlTouchOff->ulTimeOffDelay );
			if( bSpend ){
				pData->nDelayStatus = MBL_SAFETY_OFFEND;		
				IPSSPlusMinusTouchCount( pHandle, +1,TRUE  );
				//todo 3. [APT10-018] PostMessageをSendMessageに変更
				IPSSPostMessage( pHandle, WM_USER_OFFDELAY, 0, x + ( y << 16 ) );		//[NSV3 Porting]
			}

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */
		}

	}

	/* 表示アドレス1,2 */
	if( MBL_USE_ADDRESS1( pData->wDispType ) ){
		if( IPSSSetNumrData( pHandle, &pData->addrDisp1, &pData->numrDisp1, TYPE_NON ) ){
			nChanged = 1;
		}
	}
	if( MBL_USE_ADDRESS2( pData->wDispType ) ){
		if( IPSSSetNumrData( pHandle, &pData->addrDisp2, &pData->numrDisp2, TYPE_NON ) ){
			nChanged = 1;
		}
	}
	/* ワードアドレスの設定値 */
	if( pData->wDispType == DISP_TYPE_WORDADDRESS_SAME ){
		if( IPSSSetNumrData( pHandle, &pData->addrCompare, &pData->numrCompare, TYPE_NON ) ){
			nChanged = 1;
		}
	}
	/* 色情報 */
	for( i = 0; i < pData->wColorNum; i++ ){
		if( IPSSSetNumrData( pHandle, &pData->ppnlColor[i].addrColor, &pData->ppnlColor[i].numrColor, TYPE_NON ) ){ 
			nChanged = 1;
		}
	}
	/* 周辺枠ON/OFF連動アドレス */
	if( pData->nFrameOnOff == 1 ){
		if( IPSSSetNumrData( pHandle, &pData->addrFrame, &pData->numrFrame, TYPE_NON ) ){
			nChanged = 1;
		}
	}
	/* 銘板切換アドレスの確認 */
	/* todo 1. 2007.05.25 仕様追加 : タッチ/ビットアドレスのON/OFFに連動 */
	if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_BIT			||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_WORD			||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_CAPTIONFILE	||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_TOUCH_AND_BIT){
		if( IPSSSetNumrData( pHandle, &pData->addrChangeCaption, &pData->numrChangeCaption, TYPE_NON ) ){
			if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_CAPTIONFILE ){
				IPSSIsNumrData( &pData->numrChangeCaption, ( void* )&wData );
				MBLLoadIndirectString( pHandle, wData );
			}
			nChanged = 1;			
		}
	}
	/* 文字列間接指定アドレスの確認 */
	if( pData->nIndirectCaptionColor == 1 ){
		if( IPSSSetNumrData( pHandle, &pData->addrCaptionColor, &pData->numrCaptionColor, TYPE_NON ) ){
			nChanged = 1;
		}
	}
	/* 入力許間接指定アドレスの確認 */
	if( pData->nTouch ){
		if( IPSSSetNumrData( pHandle, &pData->addrInput, &pData->numrInput, TYPE_NON ) ){
			/// 入力禁止に場合、ﾃﾞｨﾚイｷｬﾝｾﾙ
			if( IPSSIsCtrlFlag( &pData->numrInput, pData->ppnlTouch->nIndirectAction ) == 0 ){
				/* 2007.07.27 OFFディレイ中は、制御フラグONでも処理を継続させる */
				if( pData->nDelayStatus != MBL_SAFETY_OFFSTART && pData->nDelayStatus != MBL_SAFETY_OFFEND ){
					pData->nDelayStatus = MBL_SAFETY_NONE;
					pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_NORMAL;
					// HORI/34､36 修正
					pData->nTouchOn = 0;
				}
			}
			nChanged = 1;
		}
	}

	/* 表示／非表示間接指定アドレスの確認 */
	nDisp = IPSSIsCtrlFlag( &pData->numrDisp, pData->nIndirectDisp );
	/* 表示制御用アドレス値取得 */
	if( IPSSSetNumrData( pHandle, &pData->addrDisp, &pData->numrDisp, TYPE_NON ) ){
		nChanged = 1;
	}
	nDisp |= IPSSIsCtrlFlag( &pData->numrDisp, pData->nIndirectDisp );

	/* フリッカ開始タイミングの確認 */
	if( pData->wFlickerIndex > 0 ){
		/* フリッカアドレス値取得 */
		if( IPSSSetNumrData( pHandle, &pData->addrFlicker, &pData->numrFlicker, TYPE_NON ) ){
			IPSSIsNumrData( &pData->numrFlicker, ( void* )&wData );
			wData = wData & 1;
			/* フリッカ登録・フリッカ解除 */
			if( wData == 1 ){
				IPSSPartsStartFlicker( pHandle, pData->wFlickerIndex );
			}else{
				IPSSPartsEndFlicker( pHandle );
				// CB/479 修正→
				pData->bFlickerIn = FLICKER_NORMAL;
				// CB/479 修正←
				pData->nBlink = 0;
				nChanged = 1;
			}
		}
	}

	/* タッチON時のマルチファンクション */
	if( pData->ppnlTouchOn ){
		for( i = 0; i < pData->ppnlTouchOn->wNum; i++ ){
			if( mblproc[pData->ppnlTouchOn->pwFuncID[i]].procCommand ){				
				mblproc[pData->ppnlTouchOn->pwFuncID[i]].procCommand( pHandle, pData->ppnlTouchOn->pppnlFunc[i], 
									MBL_COMMAND_GETACTION, NULL, NULL, pData->nSynchronized  );
			}
		}
	}
	/* タッチOFF時のマルチファンクション */
	if( pData->ppnlTouchOff ){
		for( i = 0; i < pData->ppnlTouchOff->wNum; i++ ){
			if( mblproc[pData->ppnlTouchOff->pwFuncID[i]].procCommand ){				
				mblproc[pData->ppnlTouchOff->pwFuncID[i]].procCommand( pHandle, pData->ppnlTouchOff->pppnlFunc[i], 
									MBL_COMMAND_GETACTION, NULL, NULL, pData->nSynchronized );
			}
		}
	}

	/* 値変化時マルチファンクション */
	if( pData->ppnlValueChange ){
		ppnlValueChange = pData->ppnlValueChange;
		/* 実行条件を満たしているか確認 */
		if( ppnlValueChange->wType == VALUECHANGE_TYPE_BIT_ADDRESS ){
			bRet = MBLCanMultiFunctionBitChange( pHandle, &ppnlValueChange->addrTrigger, &ppnlValueChange->numrTrigger, ppnlValueChange->nBitAction );
		}else{
			bRet = MBLCanMultiFunctionWordChange( pHandle, &ppnlValueChange->addrTrigger, &ppnlValueChange->numrTrigger, ppnlValueChange->nWordAction, &ppnlValueChange->addrValue );
		}
		/* マルチファンクション */
		if( bRet ){
			MBLDoMultiFunction( pHandle, pData->nKeepOn, pData->nSynchronized, MULTIFUNC_CATEGORY_VALUECHANGE, ppnlValueChange->wNum, ppnlValueChange->pwFuncID, ppnlValueChange->pppnlFunc );
		}
	}

	/* 更新フラグ設定 */
	if( nChanged && nDisp ){
		pData->nChanged = 1;
	}
	
	/* 初期化フラグを下ろす */
	pData->nInit = 0;

	if( MBL_CanCommOK( pHandle, pData ) ){
		pData->nCommOK = 1;			// 通信後にイベントを有効にする
	}
	
	return TRUE;
}

int GetCheckDataTypeForDisplay( int nDispType, int nDataType )
{	
	switch( nDispType ){
	case DISP_TYPE_BITADDRESS:
	case DISP_TYPE_BITADDRESS_TOUCHON:
	case DISP_TYPE_BITADDRESS_COMBAINE:
	case DISP_TYPE_BITADDRESS_DIVISION1:
	case DISP_TYPE_BITADDRESS_DIVISION2:
		return CHECK_BOOL;
	case DISP_TYPE_WORDADDRESS_SAME:
		switch( nDataType ){
			case MBL_FORMAT_INT:		//  0:INT
				return IPSS_NUM_SEL_INT;
			case MBL_FORMAT_UINT:		//  1:UINT
				return IPSS_NUM_SEL_UINT;
			case MBL_FORMAT_DINT:		//  2:DINT
				return IPSS_NUM_SEL_DINT;
			case MBL_FORMAT_UDINT:		//  3:UDINT
				return IPSS_NUM_SEL_UDINT;
			case MBL_FORMAT_REAL:		//  4:FLOAT
				return IPSS_NUM_SEL_REAL;
			case MBL_BCD_1WORD:			//  5:BCD符号無し1ワード
				return IPSS_NUM_SEL_BCD2;
			case MBL_BCD_2WORD:			//  6:BCD符号無し2ワード
				return IPSS_NUM_SEL_BCD2L;
			case MBL_BCD_F_1WORD:		//  7:BCD符号上位F付き1ワード
				return IPSS_NUM_SEL_BCD1S;
			case MBL_BCD_F_2WORD:		//  8:BCD符号上位F付き2ワード
				return IPSS_NUM_SEL_BCD1SL;
			case MBL_BCD_MSB_1WORD:		//  9:BCD符号上位1ビット付き1ワード
				return IPSS_NUM_SEL_BCD2S;
			case MBL_BCD_MSB_2WORD:		//  10:BCD符号上位1ビット付き2ワード
				return IPSS_NUM_SEL_BCD2SL;
			case MBL_FORMAT_SINT:		//  11:符号付き1バイトワード */
				return IPSS_NUM_SEL_SINT;
			case MBL_FORMAT_USINT:		//  12:符号なし1バイトワード */
				return IPSS_NUM_SEL_USINT;
			case MBL_FORMAT_LINT:		//  13:符号付き8バイトワード */
				return IPSS_NUM_SEL_LINT;
			case MBL_FORMAT_ULINT:		//  14:符号なし8バイトワード */
				return IPSS_NUM_SEL_ULINT;
			case MBL_FORMAT_LREAL:		//  15:符号付き8バイト実数 */
				return IPSS_NUM_SEL_LREAL;
		}
		break;
	case DISP_TYPE_WORDADDRESS_VALUE:
		return CHECK_BYTE_CHANNEL;
	}
	
	return ERROR_DATATYPE;
}

int GetCheckDataTypeForCaption( int nCaptionType )
{
	int nDataType = ERROR_DATATYPE;
	
	switch( nCaptionType ){
	case CHANGE_CAPTION_WAY_BIT:
	case CHANGE_CAPTION_WAY_TOUCH_AND_BIT:
		nDataType = CHECK_BOOL;
		break;
	case CHANGE_CAPTION_WAY_WORD:
	case CHANGE_CAPTION_WAY_CAPTIONFILE:
		nDataType = CHECK_BYTE_CHANNEL;
		break;
	default:
		nDataType = ERROR_DATATYPE;
	}
	
	return nDataType;
}

int GetCheckDataTypeForValueChange( int nType )
{
	int nDataType = ERROR_DATATYPE;
	
	switch( nType ){
	case VALUECHANGE_TYPE_BIT_ADDRESS://ビットアドレス
		nDataType = CHECK_BOOL;
		break;
	case VALUECHANGE_TYPE_WORD_ADDRESS://ワードアドレス
		nDataType = CHECK_BYTE_CHANNEL;
		break;
	default:
		nDataType = ERROR_DATATYPE;
	}
	
	return nDataType;
}

//////////////////////////////////////////////////////////////////////////////
/**
* MBL_CanCommOKの説明\n
*   マルチファンクション部品のEventを有効化/無効化の判定\n
*
* @param void							*pHandle	I:部品ハンドル
* @param PPANEL_MULTIFUNC_PARTS_RUN		partsData	部品ハンドル(OnOffボタン)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL MBL_CanCommOK( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData )
{
	if( pData->nCommOK ){
		return FALSE;
	}

	if( IPSSGetDrawStatus(pHandle) != DRAWSTATUS_NORMAL ){
		return FALSE;
	}

	return TRUE;	//CommOKにする。
}
