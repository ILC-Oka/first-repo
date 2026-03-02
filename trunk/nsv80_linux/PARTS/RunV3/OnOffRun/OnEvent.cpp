//	@(h) OnEvent.cpp
/// ON/OFFボタンのイベント処理
/**
* ・マウス（タッチ）のON/OFFに関するプリチェックイベントと実際のイベントを処理する \n
* ・ON/OFFボタンによるラジオボタン処理のイベントを処理する \n
* ・モーメンタリ指定時にON中で画面切り替えが発生した場合の強制OFFイベントを処理する \n
* ・モーメンタリ指定時にON中でポップアップクローズが発生した場合の強制OFFイベントを \n
*   処理する[2002.06.06]
*/

#include "partscommoninclude.h"
#include "StructOnOffBtn.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* ON/OFFボタンで必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  0:イベント処理しない\n
*								  1:イベント処理する\n
*								 11:イベント処理する・タッチ音off\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了\n
*								 10:正常終了・アドレス書き込み有り\n
*								 -1:パスワードNG\n
*								 -2:書き込み確認で「いいえ」選択\n
*								 -3:アドレス書き込み失敗\n
*
* @return	BOOL : 常にTRUE
*
* @see	PB_IPPIOnEvent
*/
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON1_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON1_RUN)pMem;
	short nPassword;
	RECT rBounds, rectFrame;
	int iRet;
#ifdef _LINUX
	WORD ulTemp = 0;
#else /*_LINUX*/
	ULONG ulTemp = 0;
#endif /*_LINUX*/
	WORD wOffNoWrite=0;
	long *lRet;
#ifdef _LINUX
	static void *pHandle1;		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
	static int wParam1;			// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
	RECT rDraw;					// 押下時描画範囲
	rect rClip;					// 押下時クリップ範囲
	static int nMacro=0;		// todo 4.ﾏｸﾛ処理中ﾌﾗｸﾞ追加(0=ﾏｸﾛ未実施/1:ﾏｸﾛ処理中/2:ﾏｸﾛ処理中に強制OFFあり)
#endif
	AGSWINDOW_SYS *agsGS = NULL;

	ASSERT(pResult != NULL);
	lRet = (long *)pResult;
	*lRet = 0;
	if(!partsData->nCommOK)			// 00.8.10 通信後にイベントを有効にするため
		return TRUE;

	///	入力許可を確認
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 0)
		return TRUE;									//	無効時

/// APT01-232 入力禁止中の場合でもモーメンタリでOFFイベントの場合は処理を実行する
/// APT02-093(SONY不具合指摘) 2002.10.28 add by S.Nakata : 画面切替途中で入力禁止中となった場合もＯＦＦ通知は実施する
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
		if( (partsData->nAction == BUTTON_ACTION_MOMENTARY) &&
			((wParam == IPPI_EVENT_MOUSE_OFF) ||	/// OFFイベント
			 (wParam == IPPI_EVENT_FRAMECHANGE) ||	/// フレーム切り替えイベント
			 (wParam == IPPI_EVENT_PAGECHANGE) ||	/// ページ切り替えイベント
			 (wParam == IPPI_EVENT_COMPULSIVEOFF)) ) {	/// 強制OFFイベントイベント
													/// (Popup画面表示時には、他のウィンドウのON/OFFﾎﾞﾀﾝ強制OFF)
			;
		} else {
			return TRUE;									//	入力禁止中
		}
	}

	switch(wParam) {
	case IPPI_EVENT_FRAMECHANGE:			// フレーム切り替え発生
	case IPPI_EVENT_PAGECHANGE:				// ページ切り替え発生
	case IPPI_EVENT_COMPULSIVEOFF:			// 強制OFFイベント発生
		// todo 1.ﾏｸﾛ処理中に強制OFF要求があった場合、ﾏｸﾛ処理後中断する
		if( nMacro == 1 ) {
			nMacro = 2;
		}
		break;
	}

	///	入力イベント受付確認
	if(wParam == IPPI_EVENT_PRECHECK){

		/// 2003.04.09 書き込みﾘﾄﾗｲﾊﾞｯﾌｧあふれ対策をPRECHECKで行う
		/// ON/OFFは、5個分のみ溜めることが可能とし、溜めれない場合は、ON/OFF通知せずに抜ける
		int max,now;
		IPSSGetDeviceWriteWaiting(pHandle, &max, &now );
		if( now >= max) {
			return TRUE;
		}
		
		/* タッチ音を鳴らさない指定のチェック 2003.02.25 */
		if( partsData->bTouchBeepOff ){
			*lRet = PRECHECK_BEEPOFF;
		} else {
		*lRet = 1;
		}
		return TRUE;		// 入力は受け付ける時
	}

	///	パスワード確認
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY )
	{
		nPassword = partsData->nPassword;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
			pHandle1 = pHandle;
			wParam1 = wParam;
#endif
			if ( IPSSInputPassword(pHandle,	nPassword,
									&rBounds, &rectFrame) != 1 )
			{
				lRet = (long *)pResult;
				*lRet = -1;
				return TRUE;						//	パスワード間違え
			}
#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるのでset
			pHandle = pHandle1;
			wParam = wParam1;
#endif
		}
	}

	/// ユーザ関数処理 
	if(partsData->szLibName[0]){
		iRet = 1;
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		switch(wParam){
		case IPPI_EVENT_MOUSE_ON:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,partsData->szLibName,0);
			break;
		case IPPI_EVENT_MOUSE_OFF:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_OFF_EVENT,partsData->szLibName,0);
			break;
		case IPPI_EVENT_HOT_KEY:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_KEY_EVENT,partsData->szLibName,0);
			break;
		}
		/* 戻り値が[1]以外の場合は通常の部品処理は行なわない */
		if(iRet != 1){
			return TRUE;
		}
	}

	/// マクロ実行処理
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
	} else if (wParam == IPPI_EVENT_MOUSE_OFF){
		if(partsData->nMacroOff && partsData->dMacro[1][1].ulByteSize > 0){		// 2000.2.15
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_CLICK_OFF,NULL);
		}
	}

	///	イベントによる再描画
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_MOUSE_OFF || 
													wParam == IPPI_EVENT_HOT_KEY )
	{
/*2004/04/26 Simple(Type2-2)の押下色設定↓　*/
		if(wParam == IPPI_EVENT_MOUSE_ON){
			partsData->nTouchOn = 1;
		}
		if(wParam == IPPI_EVENT_MOUSE_OFF){
			partsData->nTouchOn = 0;
		}
/*2004/04/26 Simple(Type2-2)の押下色設定↑　*/

		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		if ( partsData->nAction == BUTTON_ACTION_ALTERNATE )
		{
			//	オルタネートボタンのときは、ON時はへこんだまま
			if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY )
			{
				if ( partsData->nState == 1 )
					partsData->nState = 0;	    //  0:ボタンOFF状態(ラン)
				else
					partsData->nState = 1;	    //  1:ボタンON状態(ラン)
			}
/* 通常のオルタネートボタンの枠は書き込みアドレスに連動して凸凹するのでここでの描画は不要 */
/* DB6076:Type2-2のみアドレスでは無くタッチに連動して凸凹するので描画が必要 */
			if(partsData->nTouchColorSel == 1 ){ 	// Simple(Type2-2)
				if(partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し
					//  NSV5:制御フラグＢ接対応
					if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
						 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
						/* NSV6:タッチした時に押下状態を示すために再描画を行う     */
						IPSSGenifaGetAgs( pHandle, &agsGS );
						IPSSGetMyRect( pHandle, &rBounds );
						IPSSGetMyFrame( pHandle, &rectFrame );
						IPSSOffsetRect( &rBounds, &rDraw, &rectFrame );
						set_rect( &rClip, rDraw.left, rDraw.top, rDraw.right, rDraw.bottom );
						clip_rect( agsGS, &rClip );
						GsLockDctx( agsGS, 1, rDraw.left, rDraw.top, (rDraw.right-rDraw.left), (short)(rDraw.bottom-rDraw.top) );
						if( (partsData->nType==BUTTON_TYPE_SIMPLEO1) ||
							(partsData->nType==BUTTON_TYPE_SIMPLEO2) ||
							(partsData->nType==BUTTON_TYPE_SIMPLEO3) ){
							IPSSDispBack( pHandle, &rBounds, &rectFrame );
						}
						IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
						GsUnlockDctx( agsGS );
					}
				}
			}
		}
		else if ( wParam != IPPI_EVENT_HOT_KEY )
		{
			//	オルタネートボタン以外ならキーイベントは表示上無視
			if( wParam == IPPI_EVENT_MOUSE_ON )
				partsData->nState = 1;		        //  1:ボタンON状態(ラン)
			else if( wParam == IPPI_EVENT_MOUSE_OFF )
				partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
			if(partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し
				//  NSV5:制御フラグＢ接対応
				if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
					 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
					/* NSV6:タッチした時に押下状態を示すために再描画を行う     */
					/*      周辺枠有り又はON/OFF時銘板が別の場合のみ意味がある */
					/*      転送時間がかかるため若干性能が落ちる               */
					if( (partsData->nOutlineSize>0) || (partsData->nTouchColorSel == 1) ||
						(partsData->bCapChange && (partsData->addressWrite.nType==TYPE_NON)) ){
						IPSSGenifaGetAgs( pHandle, &agsGS );
						IPSSGetMyRect( pHandle, &rBounds );
						IPSSGetMyFrame( pHandle, &rectFrame );
						IPSSOffsetRect( &rBounds, &rDraw, &rectFrame );
						set_rect( &rClip, (short)rDraw.left, (short)rDraw.top, (short)rDraw.right, (short)rDraw.bottom );
						clip_rect( agsGS, &rClip );
						GsLockDctx( agsGS, 1, (short)rDraw.left, (short)rDraw.top, (short)(rDraw.right-rDraw.left), (short)(rDraw.bottom-rDraw.top) );
						/* DB6077:丸型の場合は周辺を埋めるために背景も描画する */
						if( (partsData->nType==BUTTON_TYPE_SIMPLEO1) ||
							(partsData->nType==BUTTON_TYPE_SIMPLEO2) ||
							(partsData->nType==BUTTON_TYPE_SIMPLEO3) ){
							IPSSDispBack( pHandle, &rBounds, &rectFrame );
						}
						IPSSDispAllPageRect( pHandle, &rBounds, &rectFrame, 0 );
						GsUnlockDctx( agsGS );
					}
				}
			}
		}
	}

	///	確認ダイアログ表示
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY )
	{
		if ( partsData->nConf == 1 )                 //  1:書込確認DIALOG表示 
		{
			iRet = 1; 
			//	ユーザ確認をコール
			if(partsData->szLibName[0]){
				IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
				iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_CONFIRM,partsData->szLibName,0);
			}
			//	処理実施確認(iRetが1なら処理を実施する)
			if ( iRet < 0 || iRet >= 2 )
			{
stop_write:;
				if ( partsData->nAction == BUTTON_ACTION_ALTERNATE )
				{
					//	オルタネートボタンのときは、もとに戻す
					if ( partsData->nState == 0 )
						partsData->nState = 1;		//  1:ボタンON状態(ラン)
					else
						partsData->nState = 0;		//  0:ボタンOFF状態(ラン)
					if(partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し
						//  NSV5:制御フラグＢ接対応
						if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
							 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
							IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
						}
					}
				}
				else
				{
					// モーメンタリボタンではOFF時書き込みしないように
					// ここでフラグを立てておく
					/* APT04-015:セット、リセットの場合も同様の処理を行う */
					/* 処理しない場合も表示ON状態をOFF状態に書き直す必要がある T.Shimizu 2000.12.08 */
					partsData->nTouchOn = 0;			// NSV6:Type2-2 OFF状態
					partsData->nState   = 0;			// 0:ボタンOFF状態(ラン)
					partsData->nChanged = 1;			//	変化フラグON
				}
				return TRUE;								//	処理終了
			}
			if ( iRet == 1 ){
				if(partsData->wConfID > 0){
					if ( IPSSMsbConfirmID(pHandle, partsData->wConfID) != 1 ){
						*lRet = -2;
						goto stop_write;
					}
				} else {
					//	デフォルトの確認
					if ( IPSSMsbYesNoID(pHandle, IDS_DO_WRITE) != 1 ){
						*lRet = -2;
						goto stop_write;
					}
				}
			}
		}
		// 2000.2.8 ON時マクロ処理を確認ﾀﾞｲｱﾛｸﾞの後に実行
		if(partsData->nMacroOn && partsData->dMacro[0][1].ulByteSize > 0){		// 2000.2.15
			nMacro = 1;
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_CLICK_ON,NULL);
#if 0
			if( nMacro == 2 ) {
				partsData->nState = 0;	    //  0:ボタンOFF状態(ラン)
				nMacro = 0;
				return TRUE;
			}
#endif
			nMacro = 0;
			if(iRet != 0){
				if ( partsData->nAction == BUTTON_ACTION_MOMENTARY ){
					partsData->nTouchOn = 0;		// NSV6:Type2-2 OFF状態
					partsData->nState   = 0;	    // 0:ボタンOFF状態(ラン)
					partsData->nChanged = 1;		// DB6265:ON表示が残らないように変更ﾌﾗｸﾞON
				}
				return TRUE;
			}
		}
	}

	///	書き込み有無を設定する
#ifdef _LINUX
	ulTemp = 0xffff;
#else /*_LINUX*/
	ulTemp = 0xffffffff;
#endif /*_LINUX*/
	switch(wParam)
	{
		case IPPI_EVENT_MOUSE_OFF:				//	マウスOFF
			if ( partsData->nAction != BUTTON_ACTION_MOMENTARY )
				return TRUE;					//	モーメンタリ以外処理なし
			if ( wOffNoWrite == 1 )	
				return TRUE;					//	書き込みがキャンセル
			ulTemp = 0;							//	0書き込み
			partsData->nOnEvent = 0;	
			break;
		
		case IPPI_EVENT_MOUSE_ON:				// マウスON
			switch(partsData->nAction)
			{
				case BUTTON_ACTION_MOMENTARY:   //  モーメンタリ 
					ulTemp = 1;					//	1書き込み
					partsData->nOnEvent = 1;	
					break;
				case BUTTON_ACTION_ALTERNATE:   //  オルタネート 
					ulTemp = 0;
					IPSSIsNumrData(&partsData->numrWrite, &ulTemp);
					ulTemp  = ( ( ulTemp & 1 ) == 0 ) ? 1 : 0;
					break;
				case BUTTON_ACTION_SET:         //  セット 
					ulTemp = 1;							//	1書き込み
					break;
				case BUTTON_ACTION_RESET:       //  リセット 
					ulTemp = 0;							//	0書き込み
					break;
			}
			break;
		
		case IPPI_EVENT_HOT_KEY:				// ホットキー指定
			switch(partsData->nAction)
			{
				case BUTTON_ACTION_MOMENTARY:   //  モーメンタリ 
					//	キーイベントのときはモーメンタリはオルタネートと同じ
				case BUTTON_ACTION_ALTERNATE:   //  オルタネート 
					ulTemp = 0;
					IPSSIsNumrData(&partsData->numrWrite, &ulTemp);
					ulTemp  = ( ( ulTemp & 1 ) == 0 ) ? 1 : 0;
					break;
				case BUTTON_ACTION_SET:         //  セット 
					ulTemp = 1;							//	1書き込み
					break;
				case BUTTON_ACTION_RESET:       //  リセット 
					ulTemp = 0;							//	0書き込み
					break;
			}
			break;
		case IPPI_EVENT_RADIO_OFF:				//	ラジオグループOFF
			ulTemp = 0;
			IPSSIsNumrData(&partsData->numrWrite, &ulTemp);
			if(partsData->nState==0 && (ulTemp & 1)==0){	// 2000.2.11 Local devは全部OFFする
				if( !IPSSIsWordAddressNum( &partsData->addressWrite ) )
					return TRUE;
			}
			ulTemp = 0;							// 	0書き込み
			partsData->nState = 0;	    		//  0:ボタンOFF状態(ラン)
			break;

		case IPPI_EVENT_FRAMECHANGE:			// フレーム切り替え発生
		case IPPI_EVENT_PAGECHANGE:				// ページ切り替え発生
		case IPPI_EVENT_COMPULSIVEOFF:			// 強制OFFイベント発生
			// DB6094:Type2-2だったら強制OFF再描画する
			if(partsData->nTouchColorSel == 1 ){ 	// Simple(Type2-2)
				partsData->nState   = 0;
				partsData->nTouchOn = 0;
				partsData->nChanged = 1;
			}
			// モーメンタリ以外処理しない
			if ( partsData->nAction != BUTTON_ACTION_MOMENTARY ){
				partsData->nState = 0;
				return TRUE;
			}
			// 書き込みがキャンセルの場合は処理しない
			if ( wOffNoWrite == 1 ){	
				return TRUE;
			}
			partsData->numrWrite.nValid = 0;	// 00.12.15 K.Konomi フレーム切り替え時にはValidを０にする
			partsData->numrDisp.nValid = 0;		// 00.12.15 K.Konomi フレーム切り替え時にはValidを０にする
			// 現在ON中か確認し、ON中ならば状態をOFFにしてOFFの書込みを行なう
			if( partsData->nOnEvent == 1){
				ulTemp = 0;						// 強制OFF時はﾓｰﾒﾝﾀﾘなら0書き込みする
				partsData->nState = 0;
				partsData->nOnEvent = 0;
			}else{
				return TRUE;
			}
			break;
	}
	
	/// 書込み有りの場合に書込み処理実施
#ifdef _LINUX
	if ( ulTemp != 0xffff )
#else /*_LINUX*/
	if ( ulTemp != 0xffffffff )
#endif
	{
		if ( ulTemp == 1 )
		{
			//	ONするときはラジオボタンチェック
			if ( partsData->wGroupIndex != 0 )
				*lRet = RADIO_MODE_START;
		}
		//	書き込み実施
		TRACE19(("OnOffRun:EventParts(IPSSDeviceWriteAddress) nType:%d OnOff:%d\n",partsData->addressWrite.nType,ulTemp));
		if ( IPSSDeviceWriteAddress( pHandle, &partsData->addressWrite, ulTemp, 
			partsData->numrWrite.wLocalNum ) == -1 ){
			*lRet = -3;
			return TRUE;							//	エラー
		}
		// ローカルデバイスの場合の処理
		// NSではかならずローカルデバイスが指定される($B,$Wも含む)
		TRACE19(("OnOffRun:EventParts(IPSSIsLocalDevice) :%d\n",IPSSIsLocalDevice( pHandle, &partsData->addressWrite )));
		if( IPSSIsLocalDevice( pHandle, &partsData->addressWrite ) ){
			if(*lRet != RADIO_MODE_START)
				*lRet = LOCAL_WRITE_GO;
			return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
		}
		// ローカルデバイス以外の場合は書き込んだ結果を読み出してすぐに表示に反映する
		IPSSReadAndDraw(pHandle);
	}
	return TRUE;
}

/**
* ON/OFFボタンのイベント処理
* @param	void	*pHandle \n
*			I : 部品ハンドル
* @param	int		wParam \n
*			I : IPPIイベント種別
* @param	void	*lParam \n
*			I : IPPIイベントパラメータ
* @param	void	*pResult \n
*			O : 結果格納エリア
* @return	BOOL \n
*			TRUE  : イベント処理実施、イベント処理不要 \n
*			FALSE : イベント処理異常
*/
#ifdef _LINUX
BOOL PB_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	/// 必要なイベントのみ処理関数呼び出し
	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_RADIO_OFF:
		case IPPI_EVENT_PRECHECK:
		case IPPI_EVENT_FRAMECHANGE:
		case IPPI_EVENT_PAGECHANGE:
		case IPPI_EVENT_COMPULSIVEOFF:			// 強制OFFイベント発生
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
