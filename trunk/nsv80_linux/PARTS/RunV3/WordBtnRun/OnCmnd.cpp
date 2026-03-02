//	@(h) OnCmnd.cpp

// @(s) 
//		Wordﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Wordﾎﾞﾀﾝ部品に関するOnCommand関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "StructWordBtn.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

BOOL PBW_InitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PPANEL_BUTTON2_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON2_RUN)pMem;
	TRACE1(("PBW : InpChk00 Type=%d, Val=%d, wData=%d\n",
			partsData->addressCtrlInput.nType,
			partsData->addressCtrlInput.nValid,
			partsData->addressCtrlInput.data.wData));

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		partsData->nFontNum[i] = 0;
	}

	// Flicker 登録
	if(partsData->wFlickerIndex > 0){		// 2000.2.11
		if(partsData->addressFlicker.nType==TYPE_WORD)
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
	}
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,(TCHAR *)partsData->szLibName,0);

	partsData->nState = 0;
	partsData->nChanged = 0;
	partsData->nOverlap = 0;
	partsData->nDisp = 0;
	partsData->nBlink = 0;
	partsData->nCommOK = 0;			// 00.8.10 通信後にイベントを有効にするため
	partsData->nAutoDispClear = 0;	// 自動復帰ありモード消去フラグ 1:消去中, 0:通常

	return TRUE;
}

BOOL PBW_QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON2_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON2_RUN)pMem;
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,(TCHAR *)partsData->szLibName,0);

	return TRUE;
}

BOOL PBW_SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON2_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);

	partsData = (PPANEL_BUTTON2_RUN)pMem;

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。
	// 書込みアドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrWrite,
									&partsData->addressWrite );
	// 書き込み値・増減値
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrVal,
									&partsData->addressVal );
	// 上限値
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrUVal,
									&partsData->addressUVal );
	// 下限値
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrLVal,
									&partsData->addressLVal );
	// 色1
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol1,
									&partsData->addressCol1 );
	// 色2
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol2,
									&partsData->addressCol2 );
	// 入力制御
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlInput,
									&partsData->addressCtrlInput );
	// 表示制御
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDisp,
									&partsData->addressCtrlDisp );

	// 部品制御
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlParts,
									&partsData->addressCtrlParts );

	// フリッカ開始タイミング
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFlicker,
									&partsData->addressFlicker );
	// 文字色
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol,
									&partsData->addressCol );

	// 周辺枠切換えタイミング
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFrame,
									&partsData->addressFrame );

	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrNotice,
									&partsData->addressNotice );

	return TRUE;
}

BOOL PBW_SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON2_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON2_RUN)pMem;

	// 書込みアドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrWrite, &partsData->addressWrite, partsData->nDataType );
	// 書き込み値・増減値
	IPSSDeviceAdr2Local(pHandle, &partsData->numrVal, &partsData->addressVal, partsData->nDataType );
	// 上限値
	IPSSDeviceAdr2Local(pHandle, &partsData->numrUVal, &partsData->addressUVal, partsData->nDataType );
	// 下限値
	IPSSDeviceAdr2Local(pHandle, &partsData->numrLVal, &partsData->addressLVal, partsData->nDataType );
	// 色1
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol1, &partsData->addressCol1, CHECK_CHANNEL );
	// 色2
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol2, &partsData->addressCol2, CHECK_CHANNEL );
	// 表示制御
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp, CHECK_BOOL );
	// 入力制御
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput, CHECK_BOOL );
	// 部品制御
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlParts, &partsData->addressCtrlParts, CHECK_BOOL );
	// フリッカ開始タイミング
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFlicker, &partsData->addressFlicker, CHECK_BOOL );

	// 文字色
	if(partsData->bIndirectFCol){
		IPSSDeviceAdr2Local(pHandle, &partsData->numrCol,&partsData->addressCol, CHECK_CHANNEL );
	}
	// 周辺枠切換えタイミング
	if(partsData->nFrameOnOff){
		IPSSDeviceAdr2Local(pHandle, &partsData->numrFrame,&partsData->addressFrame, CHECK_BOOL );
	}
	
	if(partsData->nNotice ){
		IPSSDeviceAdr2Local(pHandle, &partsData->numrNotice,&partsData->addressNotice, CHECK_BOOL ); 
	}
#ifndef _LINUX		// 00.11.27 K.Konomi 勝手にオフにはしない
	partsData->nState=0;		// OFF状態にする
#endif

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( partsData->addressCtrlInput.nType < TYPE_LOCAL ){
		partsData->nIndirectInput = 0;
	}
	if( partsData->addressCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	return TRUE;
}

BOOL PBW_SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON2_RUN partsData;
	void* pMem;
	WORD wData;
	short nTemp,nTemp1,nTemp2,nTemp3,nTemp4;
	short nRet=0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON2_RUN)pMem;

	// 部品側書込みアドレスの値の有効性確認
	nTemp = IPSSIsNumrSet( &partsData->numrWrite );

	// 書込みアドレス値取り込み
	nTemp1 = IPSSSetNumrData( pHandle, &partsData->addressWrite, 
								&partsData->numrWrite,	TYPE_NON );		// 前回から変化したときにリターン値が１

	// 書き込み値 値取得
	nTemp2 = IPSSSetNumrData( pHandle, &partsData->addressVal,
								&partsData->numrVal, TYPE_NON );

	if(partsData->nType==0 && (nTemp1 || nTemp2)) nRet = 1;	// 値書き込み時は書き込み値が変化したときは表示する

	// 上限値取得
	IPSSSetNumrData( pHandle, &partsData->addressUVal,
								&partsData->numrUVal, TYPE_NON );
	// 下限値取得
	IPSSSetNumrData( pHandle, &partsData->addressLVal,
								&partsData->numrLVal, TYPE_NON );


	// 色指定アドレス1
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCol1,
								&partsData->numrCol1, TYPE_NON );
	// 色指定アドレス1
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCol2,
								&partsData->numrCol2, TYPE_NON );
	
	if(partsData->wFlickerIndex > 0){
		// フリッカアドレス値取得
		if(IPSSSetNumrData( pHandle, &partsData->addressFlicker,
			&partsData->numrFlicker, TYPE_NON )){
			IPSSIsNumrData( &partsData->numrFlicker, (void*)&wData );
			wData = wData & 1;
			// フリッカ登録・フリッカ解除
			if( wData == 1 ){
				IPSSPartsStartFlicker( pHandle,  partsData->wFlickerIndex );
			} else {
				IPSSPartsEndFlicker( pHandle );
				partsData->nBlink = 0;
				nRet |= 1;
			}
		}
	}
	if(partsData->bIndirectFCol){	// 銘板文字色間接指定
		nRet |= IPSSSetNumrData(pHandle, &partsData->addressCol,&partsData->numrCol,TYPE_NON);
	}
	if(partsData->nFrameOnOff){		// 周辺枠凹凸指定
		nRet |= IPSSSetNumrData(pHandle, &partsData->addressFrame,&partsData->numrFrame,TYPE_NON);
	}
	// 部品制御(有効・無効)アドレス値取得
	nTemp3 = (partsData->numrCtrlParts.data.wData & 0x1);
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCtrlParts,
								&partsData->numrCtrlParts, TYPE_NON );
	nTemp3 |= (partsData->numrCtrlParts.data.wData & 0x1);

	// 入力制御の値取得
	IPSSSetNumrData( pHandle, &partsData->addressCtrlInput,
						&partsData->numrCtrlInput, TYPE_NON );

	// 表示制御用アドレス値取得
	// NSV5:制御フラグＢ接対応
	nTemp4 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCtrlDisp, 
								&partsData->numrCtrlDisp, TYPE_NON );
	nTemp4 |= IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);

	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(TCHAR *)partsData->szLibName,wParam);
	}

	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if( nRet != 0 && nTemp3 == 1 && nTemp4 == 1)
		partsData->nChanged = 1;

	return TRUE;
}

