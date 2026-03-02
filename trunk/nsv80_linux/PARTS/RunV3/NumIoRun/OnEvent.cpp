//	@(h) OnEvent.cpp  		   ver 1.01 ( '01.02.06 S.Nakata )
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_14 最上位ビットに１を立てるとinputDatawの場合マイナスとなる]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_13 RangeCheckDoubleでの処理をPNLIsNumDouble()に移動]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_10 マイナス値の場合の範囲チェックを追加する]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_06 10000以上はBCD,100000000以上はDBCDとは認められないのでエラー終了する]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_06 符号あり／なしのチェックを追加する]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_05 10_02修正部分をPNLIsNumDouble()に移動]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_02 実数データとして認められない場合は0となり処理を続行する]
//	@(h) OnEvent.cpp  [SAKAUE_2000_09_29 BCD2で80000000以上の数字が入力できなかった件を修正]
//	@(h) OnEvent.cpp  [SAKAUE_2000_09_29 16進数,8進数でのエラー表示処理修正]
//	@(h) OnEvent.cpp
//	@(s)
//		ビットランプ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ビットランプ部品に関するOnEvent関数群を集めたものである。
//
/* 修正履歴: NAKATA 2001/02/06 V1.01BCD小数点対応	*/


#include "partscommoninclude.h"
#include "_NumIo.h"
#include "NumIoRun.h"
#include "RCDLLH.h"
#include"brighter.h"
#include "ProtUserFuncRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

int WINAPI IPSSGetInputMode(void *);

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
#include "nsconst.h"
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

/**
	データ型に対応したバイトデータサイズを返す。

	@param nType <BR>
		I: NUM_NUM_RUNのnType,Type2	<BR>

	@return 対象のデータ型のバイトサイズ
*/
static int NUM_GetInputLen( int nType )
{
	switch( nType ){
	case NUM_SIZE_OB_BYTE:
	case NUM_SIZE_BCD_BYTE:
		return 8;
	case NUM_SIZE_OB_SHORT:
	case NUM_SIZE_BCD_SHORT:
		return 16;
	case NUM_SIZE_OB_LONG:
	case NUM_SIZE_BCD_LONG:
		return 32;
	default:
		return 16;
	}
}


//////////////////////////////////////////////////////////////////////////////
/**
* 数値表示＆入力部品で必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*   NSV6:テンポラリ入力設定時はテンポラリ入力開始処理を実行する\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  0:イベント処理しない\n
*								  1:イベント処理する\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了\n
*								 -1:パスワードNG\n
*								 -2:書き込み確認で「いいえ」選択\n
*
* @return	BOOL : 常にTRUE
*
* @see	NUM_IPPIOnEvent
*
* @todo 1. 2014.04.01 [NSV870] GETNUMVALマクロ実行タイミング変更対応
*
*/
BOOL EventParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_NUM_RUN	partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
	RECT	rBounds;
	RECT	rectFrame;
	short nPassword;
	unsigned short	nType;
	WORD wCursorPos;
	int iRet;
	long *lRet;
	int nInputType;
	int	nPadType;
	int nInputLen;
	TCHAR	szNum[STRING_MAX_CHAR*2];
	TCHAR	szUpper[STRING_MAX_CHAR+1];
	TCHAR	szLower[STRING_MAX_CHAR+1];

	ASSERT(pResult != NULL);

	lRet = (long *)pResult;
	*lRet = 0;

	if ( wParam == IPPI_EVENT_MOUSE_OFF){
		return TRUE;									//	OFFイベントはなし
	}

	if(wParam == IPPI_EVENT_INPUT_CANCEL || wParam == IPPI_EVENT_INPUT_END){	// 00.11.25 K.Konomi 途中で入力禁止になったとき
		;
	}else{
		//	入力許可を確認
		if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0){	// 2000.2.3
			return TRUE;									//	無効時
		}
		//  入力禁止中・非表示中は入力禁止
		//  NSV5:制御フラグＢ接対応
		if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
			return TRUE;									//	入力禁止中
		}
		if ( IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDispAll) == 0 ){
			return TRUE;									//	非表示中
		}
	}
	//[NSV820] パスワードキーボード改善
	if ( IPSSPnlisUsingPWD_POP(pHandle) ){
		return TRUE;
	}

	if(wParam == IPPI_EVENT_PRECHECK){
		if(partsData->numrData.nType == TYPE_NON)
			*lRet = 0;			// 何も設定されていないのでイベントは受け付けない
		else
			*lRet = 3;			// キー入力する
		return TRUE;
	}

	if(wParam == IPPI_EVENT_INPUT_CANCEL){
		partsData->nChangeFactor = 2;
		if( ! partsData->nFocusType){		//  1:フォーカス移動時に入力確定する
			return TRUE;
		}
		wParam = IPPI_EVENT_INPUT_END;		// キャンセル時に確定させる
	}

	if(IPSSIsInputMode(pHandle) && wParam != IPPI_EVENT_INPUT_END){
		return TRUE;		// キー入力中
	}

	nType = NUM_nType( pHandle, partsData );
	//	入力開始判定
	if ( wParam == IPPI_EVENT_MOUSE_ON
	||	 wParam == IPPI_EVENT_HOT_KEY
	||	 wParam == IPPI_EVENT_NEXTCELL
	||	 wParam == IPPI_EVENT_CURSOR
	){
		if( IPSSisInputingOtherWin(pHandle) ){
			return TRUE;	// 他ウィンドウで入力中は入力禁止
		}

		//	パスワード確認
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );

		nPassword = partsData->bPasswordNo;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワード設定あり
			iRet = IPSSInputPassword(pHandle, nPassword, &rBounds, &rectFrame);
			IPSSDrawNotInputArea(pHandle);
			if ( iRet != 1 ){
				*lRet = -1;
				return TRUE;						//	パスワード間違え
			}
		}
		//	ユーザONイベント
		if ( wParam == IPPI_EVENT_MOUSE_ON  && partsData->szLibName[0]){
			IPSSSetMyExUsrData( pHandle, partsData->dwUserDataSize, partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(LPTSTR)partsData->szLibName,0);
			if ( iRet != 1 ){
				//	部品のカーソル描画
				*lRet = -1;
				return TRUE;								//	処理終了
			}
		}

		/* 入力開始前マクロの実行 */
		/* DB6329:実行成功時の再描画処理（Max/Minの反映用）は入力開始行うため下に移動 */
		if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
			if(partsData->nMacroClick && partsData->dMacro[0][1].ulByteSize > 0){
				// todo 1. [NSV870] GETNUMVALマクロ実行タイミング変更対応
				// ※現在の値（モニタ値）を入力パラメータに渡すようにする
				iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_BEFORE_INPUT,&partsData->numrData);
				if(iRet != 0){
					return TRUE;
				}
			}
		}

		// [NSV830] 入力方法制限(BCR/機能部品)
		// pMem->nLimitOtherInput の値
		// 0:	システム標準の入力パッド		⇒あとで「2:バーコードからの入力を禁止」に振替
		// 		ポップアップ画面を開いて入力	⇒あとで「2:バーコードからの入力を禁止」に振替
		// 		他の入力方法(V8.3未満)
		// 		他の入力方法(V8.3以降)：制限なし
		// 1:	他の入力方法(V8.3以降)：機能部品からの入力を禁止
		// 2:	他の入力方法(V8.3以降)：バーコードからの入力を禁止
		// 入力パッド使用時は、ここで一旦0をセットするが、入力パッド使用条件確定後に「2:バーコードからの入力を禁止」に振替
		IPSSSetLimitOtherInput( pHandle, partsData->nLimitOtherInput );

		// 入力モード開始
		nInputType = 0;
		nPadType = 0;

		// todo 1. 
		if( NUM_IS_BIN( nType ) ){
			if(partsData->nCardinal){
				nInputType = 1;	// hex
			}else if(partsData->nDec > 0){
				nInputType = 4;			// 小数点を可能とする
			}
		}
		if( NUM_IS_OB( nType ) ){
			if(partsData->nCardinal){
				nInputType = 16;	// BIN
			}else{
				nInputType = 8;		// OCT
			}
		} else if( NUM_IS_BCD( nType ) ){
			if(partsData->nSign && partsData->nCardinal < 2){
				nInputType |= 2;		// sign
			}
			if(partsData->nCardinal & 2){
				nInputType = 1;	/* HEX */
				nPadType = 1;
			}
			if(partsData->nCardinal & 4) nInputType = 8;	/* OCT */
			if(partsData->nCardinal & 8) nInputType = 16;	/* BIN */
#ifndef NO_DEC
			if((partsData->nCardinal & 0xe)==0) nInputType |= 4;	// 小数点を可能に
#endif
		} else {
			if(partsData->nSign){
				nInputType |= 2;		// sign
			}

			// todo 1.
			if( NUM_IS_FLOAT( nType ) ){
				nInputType |= 2;
				nInputType |= 4;	// float
			}
			nPadType = (nInputType & 1);
		}

		if(partsData->nLargePad){
			nPadType += 100;	// big tenkey
		}

		// 入力文字数の計算
		nInputLen = partsData->nInt;
		if(partsData->nDec && (nInputType & 4) != 0){
			nInputLen += (partsData->nDec+1);
			nInputLen |= (partsData->nDec << 16);	// 小数点以下桁数をセット
		}
		// todo 1.
		if( NUM_IS_FLOAT( nType ) || partsData->nSign && partsData->nCardinal < 2){
			nInputLen++;	// +,-符号分
		}

		if(nInputType & 16){		// BIN
			// todo 1. 処理の関数化とデータ型の取得
			nInputLen = NUM_GetInputLen( nType );
		}

		/* IPSSStartInputModeの戻り値をチェックするように修正 2002.10.14 T.Shimizu */
		iRet = IPSSStartInputMode(pHandle,0,nInputType,nInputLen);
		if( iRet==-1 ){
			return(TRUE);
		}

		/* DB6329:入力開始前マクロの実行成功時の描画処理はここで行う */
		/* IPSSStartInputModeより前で行うと他の部品が入力中だった場合にﾌｫｰｶｽ表示が残るため */
		if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
			if(partsData->nMacroClick && partsData->dMacro[0][1].ulByteSize > 0){
				//	書き込んだ結果を読みだす
				IPSSReadAndDraw(pHandle);			// 00.8.8 マクロで書き込んだMin/Max値をリフレッシュするため
			}
		}

		// テンポラリ入力有りまたはシステムテンキー使用時は、入力前値、最大値、最小値の数値文字列を生成
		if( (iRet==0) || partsData->nTempInput ){
			double dRawVal,dResultVal;
			GetRangeString(pHandle, 1, szUpper, partsData);
			GetRangeString(pHandle, 2, szLower, partsData);
			if(!NUM_NumStringFromNumber(pHandle, 8, szNum, NULL,&dRawVal,&dResultVal)){
				szNum[0]=0;
			}
		}

		/* NSV6:テンポラリ入力有りの場合は初期処理を行う */
		if( partsData->nTempInput ){
			IPSSSetTempInput( pHandle, TMPTYPE_INPUT, TMPIN_SET );
			IPSSSetTempInput( pHandle, TMPTYPE_MAX,   TMPIN_SET );
			IPSSSetTempInput( pHandle, TMPTYPE_MIN,   TMPIN_SET );
			IPSSSerchTempInput( pHandle );		/* 表示中のテンポラリ入力部品を検索する */
			// $TR920あたりに反映
			IPSSSetTempStr( pHandle, szNum, szUpper, szLower, partsData->nEchoBack );
			IPSSSetTempChange( pHandle, TMPCHG_INIT );
		}

		if( iRet==0 ){
			partsData->nChanged = 1;
			/* APT20-078 入力開始フラグON 2002.02.01 T.Shimizu */
			partsData->nStartInput = 1;
			IPSSDrawInputArea(pHandle, 1);		// input area 表示

			/// モニタの場合　2003.02.26 mod by V4.0追加機能改善
			if ( partsData->nEchoBack ) {
				/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ値分'*'でｴｺｰﾊﾞｯｸする
				IPSSStrToEchoAsta(pHandle,szNum,szNum,0);
			}

			// 仮想テンキーパッド表示モード
			IPSSTenKeyboard(((PIPPI_DRAW_PARTS)lParam)->hWnd,
					pHandle,
					nPadType,					// キーボードタイプ
					partsData->nKeyPos,			// キーボード表示位置
					partsData->wXpos,			// X座標
					partsData->wYpos,			// Y座標
					&rBounds,					// 表示／非表示領域
					&rectFrame,					// フレーム/表領域
					szUpper,					// 上限値文字列
					szLower,					// 下限値文字列
					szNum);						// 現在の数値

			// [NSV830] システムキーボード使用時は「バーコードからの入力を禁止」に振替

			if (PARTSCMN_isEnableBCRInput(pHandle) == false)
			{
				IPSSSetLimitOtherInput( pHandle, LMT_OTHER_INP_ONLY_TSW );
			}

		} else if(partsData->nOpenPopup){	// Open Popup window
			// Popup windowを開く位置を登録しておく
			IPSSSetInputPopwPosition(pHandle,
									partsData->nKeyPos,			// キーボード表示位置
									partsData->wXpos,			// X座標
									partsData->wYpos);			// Y座標
			IPSSPnlCommandButton(pHandle, 0, partsData->nPopupPage);
//==============================================================================================================
// [NSV3 Porting] do not prohibit input in case of popup window(as per comment of toyota masaaki on planio 339)
//==============================================================================================================
#ifndef _LINUX
			// [NSV830] ユーザキーパッド使用時は「バーコードからの入力を禁止」に振替
			IPSSSetLimitOtherInput( pHandle, LMT_OTHER_INP_ONLY_TSW );
#endif
		}

		partsData->nChanged = 1;				//	変化フラグOFF
		IPSSDispAllPage( pHandle, IPPI_REFRESH_CHANGED, NULL);	//	再描画
		return TRUE;
	}

	if(wParam != IPPI_EVENT_INPUT_END){
		return TRUE;
	}

	// データ書き込み
	NUM_NUM numInp;

	// 入力された数値文字列を取り込む
	IPSSGetInputData(pHandle,szNum,&wCursorPos);
	if(szNum[0]==0 || (_tcslen(szNum)==1 && szNum[0] < '0')){
		partsData->nChanged = 1;
		IPSSEndInputMode(pHandle);		// 入力モード終わり		2000.2.9 先にコール
		IPSSDrawInputArea(pHandle, 0);	// input area 非表示
		return TRUE;		// nothing
	}

	// 入力された文字列を数値化（フォーマットチェック、上下限チェックも行う）
	iRet = NUM_NumNumberFromString(pHandle,partsData,szNum,&numInp);
	if(iRet < 0){
		GetRangeString(pHandle,1,szUpper,partsData);
		GetRangeString(pHandle,2,szLower,partsData);
		//	入力範囲の確認
		switch(iRet){
		case  -1:		//	上限値オーバー
		case  -3:		//	データ型範囲上限オーバー
			/* V200CB-009 InputModeを終了する 2002.02.19 T.Shimizu */
			if (
				/* APT20-473 システムキー以外はInputModeを終了しない 2002.03.20 T.Shimizu */
				//その他入力か
				!( (IPSSGetInputMode(pHandle) == 1) &&
				   (partsData->nLargePad == 0) &&
				   (partsData->nOpenPopup == 0) ) &&
				//ポップアップか
				!(partsData->nOpenPopup == 1)
			){
				IPSSEndInputMode(pHandle);			// 入力モード終わり		2000.2.9 先にコール
			}
			IPSSMsbContinueID2String(pHandle, IDS_UPPER_LIMIT,szNum, szUpper);
			*lRet = -1;
#ifdef _LINUX
			IPSSDrawInputArea(pHandle, 0);		// input area 非表示
#endif /*OS9000*/
			return TRUE;

		case  -2:		//	下限値オーバー
		case  -4:		//	データ型範囲下限オーバー
			/* V200CB-009 InpuModeを終了する 2002.02.19 T.Shimizu */
			if (
				/* APT20-473 システムキー以外はInputModeを終了しない 2002.03.20 T.Shimizu */
				//その他入力か
				!( (IPSSGetInputMode(pHandle) == 1) &&
				   (partsData->nLargePad == 0) &&
				   (partsData->nOpenPopup == 0) ) &&
				//ポップアップか
				!(partsData->nOpenPopup == 1)
			){
				IPSSEndInputMode(pHandle);			// 入力モード終わり		2000.2.9 先にコール
			}
			IPSSMsbContinueID2String(pHandle, IDS_LOWER_LIMIT,szNum, szLower);
			*lRet = -1;
#ifdef _LINUX
			IPSSDrawInputArea(pHandle, 0);		// input area 非表示
#endif /*OS9000*/
			return TRUE;

		case  -5:		//	入力エラー
			/* V200CB-009 InpuModeを終了する 2002.02.19 T.Shimizu */
			if (
				/* APT20-473 システムキー以外はInputModeを終了しない 2002.03.20 T.Shimizu */
				//その他入力か
				!( (IPSSGetInputMode(pHandle) == 1) &&
				   (partsData->nLargePad == 0) &&
				   (partsData->nOpenPopup == 0) ) &&
				//ポップアップか
				!(partsData->nOpenPopup == 1)
			){
				IPSSEndInputMode(pHandle);			// 入力モード終わり		2000.2.9 先にコール
			}
			IPSSMsbContinueID2String(pHandle, IDS_INVALID_INPUT,szNum, szLower);
			*lRet = -1;
#ifdef _LINUX
			IPSSDrawInputArea(pHandle, 0);		// input area 非表示
#endif /*OS9000*/
			return TRUE;
		}
	}
	IPSSEndInputMode(pHandle);		// 入力モード終わり
	if(partsData->nMacroBeforeWrite && partsData->dMacro[1][1].ulByteSize > 0){
		iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_BEFORE_WRITE,&numInp);
		if(iRet != 0){
			return TRUE;
		}
	}

// 2006.02.23	APT04-115対応
	partsData->nChanged = 0;				//	変化フラグOFF
	partsData->nChangeFactor &= 2;			//	変化フラグOFF

	//	確認ダイアログ
	if ( partsData->nConf )                 //  1:書込確認DIALOG表示
	{
		iRet = 1;
		//	ユーザ確認をコール
		if(partsData->szLibName[0]){
			IPSSSetMyExUsrData( pHandle, partsData->dwUserDataSize, partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_CONFIRM,(LPTSTR)partsData->szLibName,0);
		}
		if ( iRet < 0 || iRet >= 2 ){
			return TRUE;								//	処理終了
		}
		IPSSDrawInputArea(pHandle, 0);		// input area 非表示
		if ( iRet == 1 ){
			if(partsData->nConfType){
				if ( IPSSMsbConfirmID(pHandle, partsData->wMessageNo) != 1 ){
					*lRet = -2;
					return TRUE;
				}
			} else {
				//	デフォルトの確認
				if ( IPSSMsbYesNoID(pHandle, IDS_DO_WRITE) != 1 ){
					*lRet = -2;
					return TRUE;
				}
			}
		}
	}
	//	書き込み実施
	numInp.nValid = 1;

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

#ifdef _WRITE_REQ_
	/* 書込み要求を行う(Ver6.01まで) */
	if ( IPSSDeviceWriteAddressNum( pHandle, &partsData->addressData, &numInp,
		partsData->numrData.wLocalNum ) == -1 ){
		*lRet = -3;

		/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
		PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

		return TRUE;							//	エラー
	}
#else /*_WRITE_REQ_*/
	/* ここで書込みを行う(Ver6.02以降 = こっちの方が速い) */
	if( IPSSIsByteAddressNum( &partsData->addressData ) ) {
		iRet = IPSSSetMemData(pHandle,&partsData->addressData, (void*)&numInp.data.wData, 1, 0, CHECK_BYTE, false );
	}else if( IPSSIsWordAddressNum( &partsData->addressData ) ) {
		iRet = IPSSSetMemData(pHandle,&partsData->addressData, (void*)&numInp.data.wData, 1, 0, CHECK_CHANNEL, false );
	}else if ( IPSSIsLongAddressNum( &partsData->addressData ) ) {
		long lTemp;
		memcpy( &lTemp, (void*)&numInp.data.lData, sizeof(long) );
#ifndef _LINUX					//[NSV3 Porting]
		/* LOW-HIGH逆にする */
		lTemp = ( (lTemp & 0x0000FFFF) << 16 ) | ( (lTemp & 0xFFFF0000) >> 16 );
#endif
		iRet = IPSSSetMemData(pHandle,&partsData->addressData, (void*)&lTemp, 1, 0, CHECK_DCHANNEL, false );
	}else{
#ifdef _LINUX
		/* LOW-HIGH逆にする */
		WORD	dTemp[4];
		WORD	swapTemp;
		memcpy( dTemp, (void*)&numInp.data.dData, sizeof(double) );
		swapTemp = dTemp[0];
		dTemp[0] = dTemp[3];
		dTemp[3] = swapTemp;

		swapTemp = dTemp[1];
		dTemp[1] = dTemp[2];
		dTemp[2] = swapTemp;

		iRet = IPSSSetMemData(pHandle,&partsData->addressData, (void*)dTemp, 1, 0, CHECK_LCHANNEL, false);
#else
		iRet = IPSSSetMemData(pHandle,&partsData->addressData, (void*)&numInp.data.dData, 1, 0, CHECK_LCHANNEL, false );
#endif
	}

	if( iRet < 0 ){
		*lRet = -3;

		/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
		PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

		return TRUE;							//	エラー
	}
#endif /*_WRITE_REQ_*/

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

	if(partsData->nNotice){		// 書き込みを知らせる
		if ( IPSSDeviceWriteAddress( pHandle, &partsData->addressNotice, 1, partsData->numrNotice.wLocalNum ) == -1 ){
			*lRet = -3;
			return TRUE;							//	エラー
		}
		if( IPSSIsLocalDevice( pHandle, &partsData->addressNotice ) ){
			if(partsData->nMacroAfterWrite && partsData->dMacro[2][1].ulByteSize > 0){
				iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[2][1],0,0,IPSS_MACRO_AFTER_WRITE,&numInp);
			}
			*lRet = LOCAL_WRITE_GO;
			return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
		}
	}
	if(partsData->nMacroAfterWrite && partsData->dMacro[2][1].ulByteSize > 0){
		iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[2][1],0,0,IPSS_MACRO_AFTER_WRITE,&numInp);
	}
	if( IPSSIsLocalDevice( pHandle, &partsData->addressData ) ){
////////////////////////////////////////////////////////////////////////////////////////
#ifndef _LINUX		//NS本体は使用しない。Win版の使用有無は不明
#ifdef _CLEAR_DISP_ /* Ver6.0変更を戻す(空白表示を行わない場合は以下の処理を通さない) */
		// 2004.06.01 [NSv6]送受信同期用ﾌﾗｸﾞをｾｯﾄする
		NUM_NUM_RUN numr;
		memcpy(&numr,&partsData->numrData,sizeof(numr));
		if( IsDevice_WORD( partsData->addressData.nType ) ) {
			memcpy( &numr.data.wData, &numInp.data.wData, sizeof(WORD));
		} else {
			memcpy( &numr.data.lData, &numInp.data.lData, sizeof(LONG));
		}
		IPSSSetReadyWriteAddress(pHandle, &numr);
		partsData->nValidInput=0;				// [NSV6]値表示無効にしておく
#endif /* _CLEAR_DISP_ */
#endif
////////////////////////////////////////////////////////////////////////////////////////
		*lRet = LOCAL_WRITE_GO;
		return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
	}

	*lRet = 1;
	//	書き込んだ結果を読みだす
	IPSSReadAndDraw(pHandle);

	return TRUE;
}

#ifdef _LINUX
BOOL NUM_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
		case IPPI_EVENT_INPUT_CANCEL:
		case IPPI_EVENT_INPUT_END:
		case IPPI_EVENT_NEXTCELL:				// 表の次セル選択
		case IPPI_EVENT_CURSOR:					// 表の次セル選択
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
