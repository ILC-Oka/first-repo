// @(h) MBLevent.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		ランからの要求(イベント要求)に対応する関数群を集めたものである。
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
 * MBLEventOnの説明 \n
 * タッチONイベントに対応する処理 \n
 * マルチ実行機能を実施する \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 * @todo 1. 2006.10.16 [NSV670]ONディレイ追加 \n
 * @todo 2. 2008.09.09 [NSV810] NS15対応ｼｽﾃﾑﾒﾆｭｰ SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応
 * @todo 3. 2009.01.29 [NSV820] APT08-070:ON中に入力制御OFFする操作でON残りする不具合対策
 *
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventOn( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN		pData		= NULL;	
	WORD							wAction		= 0;
	long*							lRet		= NULL;
	AGSWINDOW_SYS*					agsGS		= NULL;
	RECT							rBounds		= { 0 };
	RECT							rectFrame	= { 0 };
	PPANEL_MULTIFUNC_TOUCH_RUN		ppnlTouch	= NULL;
	PPANEL_MULTIFUNC_TOUCHON_RUN	ppnlTouchOn	= NULL;
	BOOL							bRet		= FALSE;	

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	lRet = ( long* )pResult;

	/* 部品領域と親フレームの領域を取得 */
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );

	/* ランプの場合無処理 */
	if( pData->ppnlTouch == NULL ){	
		return TRUE;
	}

	if(	pData->nCommOK == 0 ) {			// 通信が無効の場合、処理しない。
		return TRUE;
	}

	ppnlTouch	= pData->ppnlTouch;
	ppnlTouchOn = pData->ppnlTouchOn;
	
	/* 入力許可を確認 */
	if( IPSSIsCtrlFlag( &pData->numrInput, ppnlTouch->nIndirectAction ) == 0 ){
		return TRUE;
    }

	if( pData->ppnlTouch ){

		/* ONディレイ */
		if( pData->ppnlTouchOn && pData->ppnlTouchOn->nOnDelay ){
			if( pData->nDelayStatus == MBL_SAFETY_NONE ){
				MBLGetTime( &pData->ppnlTouchOn->tmOnDelay, &pData->ppnlTouchOn->wTickOnDelay );
				pData->nDelayStatus = MBL_SAFETY_ONSTART;
#ifdef _SAFETY_DEBUG_
				_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
				pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

				return TRUE;
			
			}else if( pData->nDelayStatus == MBL_SAFETY_ONEND ){
				pData->nDelayStatus = MBL_SAFETY_NONE;
				IPSSPlusMinusTouchCount( pHandle, -1, FALSE );
			}else{
				;
			}

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */
		}
		
		/* 二度押し */
		if( pData->ppnlTouch->nTouchAgain ){
			if( pData->nDelayStatus == MBL_SAFETY_NONE ){
				/// ２度押し開始
				MBLGetTime( &pData->ppnlTouch->tmTouchAgain, &pData->ppnlTouch->wTouchAgain );
				pData->nDelayStatus = MBL_SAFETY_TOUCHAGAINSTART;
				//  2007.06.19 2度押し中ﾌﾘｯｶ対応
#ifdef _LINUX
				MBLGetTime( &pData->tsBlink.time, (WORD*)&pData->tsBlink.tick );
#else
				MBLGetTime( (long*)&pData->ftBlink.dwHighDateTime, (unsigned short*)&pData->ftBlink.dwLowDateTime );
#endif
				pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_XOR;

				/* 初回受付時もタッチON状態にする */
				pData->nTouchOn = 1;
				pData->nChanged = 1;
				pData->nOnEvent = 1;			// todo 3. APT08-070:タッチON状態を保持

#ifdef _SAFETY_DEBUG_
				_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
				pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

				return TRUE;

			}else if( pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINEND ){
				/// 受付開始時間が過ぎた状態で２回目タッチ
				pData->nDelayStatus = MBL_SAFETY_NONE;
				pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_NORMAL;

			}else{
				/// 2007.07.28 受付開始前にタッチしたものは、無視しなければならない(このケースこないが念のため)
				pData->nChanged = 1;
				return TRUE;
			}

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */
		}

#if 0		
		/// NSV700の場合は、OFFﾃﾞｨﾚｲ中は、ONｲﾍﾞﾝﾄをｷｬﾝｾﾙする仕様にしておく
		/// ※有効にする場合は、MBLEventPrecheck関数も合わせて修正
		/* 2007.07.26 OFFディレイ中にONイベントが入ったら、OFFディレイ経過待ちをキャンセル  */
		if( pData->ppnlTouchOff && pData->ppnlTouchOff->nOffDelay ){
			if( pData->nDelayStatus == MBL_SAFETY_OFFSTART || pData->nDelayStatus == MBL_SAFETY_OFFEND ){
				pData->nDelayStatus = MBL_SAFETY_NONE;
				pData->nTouchOn = 0;
				pData->nChanged = 1;
				return TRUE;
			}
		}
#endif
	}

#ifdef _SAFETY_DEBUG_
	_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
	pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

	/* タッチON状態更新 */
	pData->nTouchOn = 1;
	pData->nOnEvent = 1;			// todo 3. APT08-070:タッチON状態を保持
	
	/*todo 2. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
	if (
		(TRUE == IPSSIsAnalogTouchPanel()) &&	/*ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ（XGA）*/
		(NULL != ppnlTouchOn) &&
		(TRUE == MBLIsVideoShiftFunction(pHandle, ppnlTouchOn->wNum, ppnlTouchOn->pwFuncID, ppnlTouchOn->pppnlFunc))	/*Video制御*/
		) {
		if (0 == pData->nState) {
			pData->nState = 1;
		}
		else {
			pData->nState = 0;
		}
	}

	/* マルチファンクション */
	bRet = MBLDoMultiFunction( pHandle, pData->nKeepOn, pData->nSynchronized, MULTIFUNC_CATEGORY_TOUCHON, ppnlTouchOn->wNum, ppnlTouchOn->pwFuncID, ppnlTouchOn->pppnlFunc );
	if( !bRet ){
		pData->nTouchOn = 0;
		pData->nOnEvent = 0;			// todo 3. APT08-070:タッチON状態を解除
		return TRUE;
	}
	*lRet = LOCAL_WRITE_GO;	
	
	/* グループ有無確認 */
	if( pData->wGroupIndex > 0 ){
		*lRet = RADIO_MODE_START;
	}

	/* 更新フラグセット*/
	pData->nChanged = 1;

	return TRUE;
}

/**
 * MBLEventOffの説明 \n
 * タッチOFFイベントに対応する処理 \n
 * マルチ実行機能を実施する \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 * @todo 1. 2006.10.16 [NSV670]ONディレイ追加 \n
 * @todo 2. 2008.09.09 [NSV810] NS15対応ｼｽﾃﾑﾒﾆｭｰ SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応
 * @todo 3. 2009.01.29 [NSV820] APT08-070:ON中に入力制御OFFする操作でON残りする不具合対策
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventOff( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN		pData			= NULL;
	AGSWINDOW_SYS*					agsGS			= NULL;
	WORD							wAction			= 0;
	RECT							rBounds			= { 0 };
	RECT							rectFrame		= { 0 };
	BOOL							bInput			= FALSE;
	
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	
	/* 部品領域と親フレームの領域を取得 */
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );

	/* ランプの場合無処理 */
	if( pData->ppnlTouch == NULL ){	
		return TRUE;
	}

	/* 二度押し */
	if( pData->ppnlTouch->nTouchAgain ){
		if( pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINSTART ){
			pData->nTouchOn = 0;
			pData->nOnEvent = 0;			// todo 3. APT08-070:タッチON状態を解除
			pData->nChanged = 1;

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

			return TRUE;
		}else if( pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINCANCEL ){
			pData->nDelayStatus = MBL_SAFETY_NONE;
			pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_NORMAL;
			pData->nTouchOn = 0;
			pData->nOnEvent = 0;			// todo 3. APT08-070:タッチON状態を解除
			pData->nChanged = 1;

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

			return TRUE;
		}else if( pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINEND ){
			pData->nTouchOn = 0;
			pData->nOnEvent = 0;			// todo 3. APT08-070:タッチON状態を解除
			pData->nChanged = 1;
			return TRUE;
		}
	}

	/* ONディレイ中止 todo 1 */
	if( pData->ppnlTouchOn && pData->ppnlTouchOn->nOnDelay ){
		if( pData->nDelayStatus == MBL_SAFETY_ONSTART || pData->nDelayStatus == MBL_SAFETY_ONEND ){
//printf("MBLEventOff ONディレイ中止 nDelayStatus=%d\n",pData->nDelayStatus);
			pData->nDelayStatus = MBL_SAFETY_NONE;
			IPSSPlusMinusTouchCount( pHandle, 0, FALSE );
#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

			return TRUE;
		}
	}

	/* OFFディレイ todo 1 */
	if( pData->ppnlTouchOff && pData->ppnlTouchOff->nOffDelay ){
		// HORI/34､36 修正
		// 入力禁止中のOFFディレイを処理しない。
		if( IPSSIsCtrlFlag( &pData->numrInput, pData->ppnlTouch->nIndirectAction ) != 0 ){
			if( pData->nDelayStatus == MBL_SAFETY_NONE ){
				MBLGetTime( &pData->ppnlTouchOff->tmOffDelay, &pData->ppnlTouchOff->wTickOffDelay );
				pData->nDelayStatus = MBL_SAFETY_OFFSTART;

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */
	
				return TRUE;
	
			}else if( pData->nDelayStatus == MBL_SAFETY_OFFEND ){
				pData->nDelayStatus = MBL_SAFETY_NONE;
	
			}else{
				pData->nTouchOn = 0;
				pData->nOnEvent = 0;			// todo 3. APT08-070:タッチON状態を解除
				pData->nChanged = 1;

#ifdef _SAFETY_DEBUG_
			_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
			pData->nChanged = 1;
#endif /* _SAFETY_DEBUG */
	
				return TRUE;
			}
		} else {
			/* 2007.07.27 OFFディレイ中は、制御フラグONでも処理を継続させる */
			pData->nDelayStatus = MBL_SAFETY_NONE;
		}
	}

#ifdef _SAFETY_DEBUG_
	_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
	pData->nChanged = 1;
#endif /* _SAFETY_DEBUG */

	/* 入力禁止中での場合モーメンタリのみ実施する */
	if( IPSSIsCtrlFlag( &pData->numrInput, pData->ppnlTouch->nIndirectAction ) == 0 ){
		bInput = FALSE;
	}else{
		bInput = TRUE;
	}

	/* マルチ実行機能実施 */
	if( bInput ){
		if( pData->ppnlTouchOff ){
			MBLDoMultiFunction( pHandle, pData->nKeepOn, pData->nSynchronized, MULTIFUNC_CATEGORY_TOUCHOFF, pData->ppnlTouchOff->wNum, pData->ppnlTouchOff->pwFuncID, pData->ppnlTouchOff->pppnlFunc );
		}
	}

	/* モーメンタリOFF実施 */
	BOOL bRet;
	bRet = MBLDoMultiFunctionMomentaryOff( pHandle, pData, pData->nSynchronized );
	if( bRet ){
		*( ( long* )pResult) = LOCAL_WRITE_GO;
	}


	/*todo 2. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
	/*Video制御はON時操作なので、ONを検索*/
	if (
		(TRUE == IPSSIsAnalogTouchPanel()) &&	/*ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ（XGA）*/
		(NULL != pData->ppnlTouchOn) &&
		(TRUE == MBLIsVideoShiftFunction(pHandle, pData->ppnlTouchOn->wNum, pData->ppnlTouchOn->pwFuncID, pData->ppnlTouchOn->pppnlFunc))	/*Video制御*/
		) {
		if (0 == pData->nState) {
			pData->nTouchOn = 0;
			pData->nOnEvent = 0;			// todo 3. APT08-070:タッチON状態を解除
		}
	}
	else {
		/* タッチON状態更新 */
		pData->nTouchOn = 0;
		pData->nOnEvent = 0;			// todo 3. APT08-070:タッチON状態を解除
	}

	/* 更新フラグセット*/
	pData->nChanged = 1;

	return TRUE;
}

/**
 * MBLEventKeyの説明 \n
 * 割付キーイベントに対応する処理 \n
 * ※NS未サポート
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventKey( void* pHandle, int wParam, void* lParam, void* pResult )
{
	return TRUE;
}

/**
 * MBLEventRadioOffの説明 \n
 * ラジオボタン排他制御イベントに対応する処理 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventRadioOff( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN pData = NULL;			

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	
	MBLDoMultiFunctionGroupOff( pHandle, pData, pData->nSynchronized );

	return TRUE;
}

/**
 * MBLEventPrecheckの説明 \n
 * 入力イベント受付確認イベントに対応する処理 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 * @see	MBL_IPPIOnEvent \n
 *
 * @todo 1. 2007/12/06 [NSV701]制御ﾌﾗｸﾞで入力不可でもﾀｯﾁ音が鳴ってしまう \n
 * @todo 2. 2008/05/16 [APT07-025]制御ﾌﾗｸﾞが入力不可の場合、下の部品にﾀｯﾁがいかない
 */
BOOL MBLEventPrecheck( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;	
	PPANEL_MULTIFUNC_TOUCH_RUN	ppnlTouch	= NULL;
	int							max			= 0;
	int							now			= 0;
	long*						lRet		= NULL;
	BOOL						bStart		= FALSE;
	BOOL						bEnd		= FALSE;
	
	lRet	= ( long* )pResult;
	*lRet	= 0;
	pData	= ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* ランプの場合無処理 */
	if( pData->ppnlTouch == NULL ){	
		return TRUE;
	}
	
	// 書き込みキュー
	IPSSGetDeviceWriteWaiting( pHandle, &max, &now );
	if( now >= max ){
		return TRUE;
	}

	/* 同時押し禁止チェック */
	if( pData->ppnlTouch && pData->ppnlTouch->nNoWithTouch ){
		/// 他の部品ON中か確認（自分自身対象としない）
		if( IPSSChkTouchOnParts( pHandle, 0 ) ) {
			/// 他の部品タッチ中は、入力禁止にする
//printf("MBLEventPrecheck 同時押し禁止チェック nDelayStatus=%d\n",pData->nDelayStatus);
			if( pData->nDelayStatus == MBL_SAFETY_ONSTART ||
				pData->nDelayStatus == MBL_SAFETY_ONEND ){
				/// ONディレイ中の場合、キャンセルする
				pData->nDelayStatus = MBL_SAFETY_NONE;
				IPSSPlusMinusTouchCount( pHandle, 0, FALSE );
			}
			return TRUE;
		}
	}

	/* 二度押し */
	if( pData->ppnlTouch->nTouchAgain ){
		if( pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINSTART ){
			bStart	= MBLCheckSpendTime( pData->ppnlTouch->tmTouchAgain, pData->ppnlTouch->wTouchAgain, pData->ppnlTouch->ulTimeTouchAgainStart );
			bEnd	= MBLCheckSpendTime( pData->ppnlTouch->tmTouchAgain, pData->ppnlTouch->wTouchAgain, pData->ppnlTouch->ulTimeTouchAgainEnd );
			/// 開始時間が過ぎたか？、受付終了時間が過ぎたか？
			if( bStart && !bEnd ){
				pData->nDelayStatus = MBL_SAFETY_TOUCHAGAINEND;				// 二度押し完了状態にしておく
				pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_XOR;				
			}else{

#ifdef _SAFETY_DEBUG_
				_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
				pData->nChanged = 1;
#endif /* _SAFETY_DEBUG */
				/// 2007.07.26 タッチカウントさせないと駄目！！！
				ppnlTouch = pData->ppnlTouch;	
				if( ppnlTouch->nTouchBeepOff ){
					*lRet = PRECHECK_BEEPOFF;
				} else {
					*lRet = 1;
				}
				return TRUE;
			}
		}
	}

	/* ONディレイ */
	if( pData->nDelayStatus == MBL_SAFETY_ONSTART ){
#ifdef _SAFETY_DEBUG_
		_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
		pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */
		/// 2007.07.26 タッチカウントさせないと駄目！！！
		ppnlTouch = pData->ppnlTouch;	
		if( ppnlTouch->nTouchBeepOff ){
			*lRet = PRECHECK_BEEPOFF;
		} else {
			*lRet = 1;
		}
		return TRUE;
	}

	/* OFFディレイ */
	if( pData->nDelayStatus == MBL_SAFETY_OFFSTART || pData->nDelayStatus == MBL_SAFETY_OFFEND ){
#ifdef _SAFETY_DEBUG_
		_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
		pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */
#if 0
		/// NSV700の場合は、OFFﾃﾞｨﾚｲ中は、ONｲﾍﾞﾝﾄをｷｬﾝｾﾙする仕様（入力不可で返す）にしておく
		/// 2007.07.26 OFFディレイ中、ONイベントを受け付けてリセットする場合は、入力可で返す
		ppnlTouch = pData->ppnlTouch;	
		if( ppnlTouch->nTouchBeepOff ){
			*lRet = PRECHECK_BEEPOFF;
		} else {
			*lRet = 1;
		}
#endif

		return TRUE;
	}

#ifdef _SAFETY_DEBUG_
	_stprintf( pData->szDebug, "status = %d", pData->nDelayStatus );
	pData->nChanged = 1;
#endif /* _SAFETY_DEBUG_ */

	/*todo 1. 2007.12.06 [NSV701] 制御ﾌﾗｸﾞﾁｪｯｸ追加*/
	if (IPSSIsCtrlFlag(&pData->numrInput, pData->ppnlTouch->nIndirectAction) == 0) {
		/// todo 2. [APT07-025]リターンコードには何もセットせずに返す。
		return TRUE;									//	入力禁止中
	}

	// タッチ音を鳴らさない指定のチェック
	ppnlTouch = pData->ppnlTouch;	
	if( ppnlTouch->nTouchBeepOff ){
		*lRet = PRECHECK_BEEPOFF;
	} else {
		*lRet = 1;
	}

	return TRUE;
}

/**
 * MBLEventPrecheckOnDelayの説明 \n
 * ONディレイ入力イベント受付確認イベントに対応する処理 \n
 * ONディレイ受付対象であるかを確認する
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventPrecheckOnDelay( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData	= NULL;
	long*						lRet	= 0;	

	lRet = ( long* )pResult;
	*lRet = 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* ランプの場合無処理 */
	if( pData->ppnlTouch == NULL ){	
		return TRUE;
	}

	/* ONディレイ完了状態か確認 */
	if( pData->nDelayStatus == MBL_SAFETY_ONEND ){
		if( pData->ppnlTouch->nTouchBeepOff ){
			*lRet = PRECHECK_BEEPOFF;
		} else {
			*lRet = 1;
		}
	}

	return TRUE;
}

/**
 * MBLEventPrecheckOffDelayの説明 \n
 * OFFディレイ入力イベント受付確認イベントに対応する処理 \n
 * OFFディレイ受付対象であるかを確認する
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventPrecheckOffDelay( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData	= NULL;
	long*						lRet	= 0;	

	lRet = ( long* )pResult;
	*lRet = 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* ランプの場合無処理 */
	if( pData->ppnlTouch == NULL ){	
		return TRUE;
	}

	/* OFFディレイ完了状態か確認 */
	if( pData->nDelayStatus == MBL_SAFETY_OFFEND ){
		if( pData->ppnlTouch->nTouchBeepOff ){
			*lRet = PRECHECK_BEEPOFF;
		} else {
			*lRet = 1;
		}
	}

	return TRUE;
}

/**
 * MBLEventChkWithTouchOutの説明 \n
 * 入力イベント受付確認イベントに対応する処理 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventChkWithTouchOut( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData	= NULL;
	long*						lRet	= 0;	

	lRet = ( long* )pResult;
	*lRet = 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* 同時押し禁止チェック */
	if( pData->nTouchOn && pData->ppnlTouch && pData->ppnlTouch->nNoWithTouch  ){
		*lRet = 1;		
	}

	return TRUE;
}

/**
 * MBLEventForceOffの説明 \n
 * 強制OFFイベントに対応する処理 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 * @todo 1. 2006.10.16 [NSV670]ONディレイ追加 \n
 * @todo 2.	2008.09.05 [APT08-035] OFFディレイ中に確認ﾀﾞｲｱﾛｸﾞを表示したり画面切換すると、モーメンタリがON残りする。
 * @todo 3. 2008.09.09 [NSV810] NS15対応ｼｽﾃﾑﾒﾆｭｰ SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応
 * @todo 4. 2009.01.28 [NSV820] APT08-070:押下中、制御ﾌﾗｸﾞをOFFにし画面切替した場合ON残りする対策
 *
 * @see	MBL_IPPIOnEvent \n
 */
BOOL MBLEventForceOff( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData	= NULL;
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	// todo 2. イベントによる強制OFF処理の分岐
	switch( wParam ){
	case IPPI_EVENT_FRAMECHANGE:			//フレーム切換要求
	case IPPI_EVENT_PAGECHANGE:				//画面切換要求
	case IPPI_EVENT_COMPULSION_RELEASE:		// MF専用強制OFFイベント
	default:
		// 画面、フレーム切り替え時、MF専用強制OFF時には強制OFF
		break;
		
	case IPPI_EVENT_COMPULSIVEOFF:			// 強制OFFイベント発生
		// 通常の強制OFFイベント時にOFFディレイの場合はすぐにリターン
		if( pData->nDelayStatus == MBL_SAFETY_OFFSTART || pData->nDelayStatus == MBL_SAFETY_OFFEND ){
			return TRUE;
		}
		/*todo 2. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
		/*Video制御はON時操作なので、ONを検索して、あれば強制OFFは無視*/
		if (
			(TRUE == IPSSIsAnalogTouchPanel()) &&	/*ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ（XGA）*/
			(NULL != pData->ppnlTouchOn) &&
			(TRUE == MBLIsVideoShiftFunction(pHandle, pData->ppnlTouchOn->wNum, pData->ppnlTouchOn->pwFuncID, pData->ppnlTouchOn->pppnlFunc))	/*Video制御*/
			) {
			return TRUE;
		}
		break;
	}
	
	/// タッチON時でディレイ中でない場合のみ、強制OFFを実施する。
	/// todo 4. APT08-070 強制OFF実行条件見直し
	if( !pData->nTouchOn && !pData->nOnEvent) {
		pData->nDelayStatus = MBL_SAFETY_NONE;
		pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_NORMAL;
		pData->nChanged = 1; 
		return TRUE;
	}
	
	pData->nDelayStatus = MBL_SAFETY_NONE;
	pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_NORMAL;
	pData->nTouchOn = 0;
	pData->nOnEvent = 0;			// todo 4. APT08-070:タッチON状態を解除
	pData->nChanged = 1; 	
	
	// 書き込みアドレスリセット
	MBLDoMultiFunctionMomentaryOff( pHandle, pData, pData->nSynchronized );	

	return TRUE;
}

