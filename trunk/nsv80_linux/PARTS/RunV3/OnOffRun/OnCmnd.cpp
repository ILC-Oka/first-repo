//	@(h) OnComnd.cpp

// @(s) 
//		ON/OFFﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ON/OFFﾎﾞﾀﾝ部品に関するOnCommand関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "StructOnOffBtn.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


BOOL InitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	int nLang,i;
	PPANEL_BUTTON1_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON1_RUN)pMem;

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang * 2; i++ ){		// 2000.2.26 On/Off銘板用
		partsData->nFontNum[i] = 0;
	}

	// Flicker 登録
	if( partsData->wFlickerIndex > 0 ){		// 2000.2.11
		if(partsData->addressFlicker.nType==TYPE_WORD)
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
	}
	// ラジオグループ番号登録(PBのみ)
	IPSSPartsSetRadio(pHandle,partsData->wGroupIndex);
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,partsData->szLibName,0);

	partsData->nState = 0;
    partsData->nChanged = 0;
    partsData->nOverlap = 0;
    partsData->nDisp = 0;	
    partsData->nBlink = 0;	
	partsData->nCommOK = 0;			// 00.8.10 通信後にイベントを有効にするため
	partsData->nAutoDispClear = 0;	// 自動復帰ありモード消去フラグ 1:消去中, 0:通常
/*2004/04/26 Simple(Type2-2)の押下色設定↓　*/
	partsData->nTouchOn = 0;
/*2004/04/26 Simple(Type2-2)の押下色設定↑　*/

	return TRUE;
}

BOOL QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON1_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON1_RUN)pMem;
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,partsData->szLibName,0);
	return TRUE;
}

BOOL SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON1_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);

	partsData = (PPANEL_BUTTON1_RUN)pMem;

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。
	// 書込みアドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrWrite,
									&partsData->addressWrite );

	// 表示アドレス1
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrDisp,
									&partsData->addressDisp );

	// 表示アドレス2
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrDisp2,
									&partsData->addressDisp2 );

	// 色1
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol1,
									&partsData->addressCol1 );

	// 色2
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol2,
									&partsData->addressCol2 );
	
	// 色3
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol3,
									&partsData->addressCol3 );
	
	// 色4
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol4,
									&partsData->addressCol4 );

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

	// 銘板切換えタイミング
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCapSel,
									&partsData->addressCapSel );
	// 周辺枠切換えタイミング
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFrame,
									&partsData->addressFrame );
	// 文字色
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol,
									&partsData->addressCol );
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		IPSSCallUserDllFunc(pHandle,IPPI_DLL_DEFAULT,partsData->szLibName,wParam);
	}
	return TRUE;
}

BOOL SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON1_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON1_RUN)pMem;

	// 書込みアドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrWrite, &partsData->addressWrite, CHECK_BOOL );
	// 表示アドレス1
	IPSSDeviceAdr2Local(pHandle, &partsData->numrDisp, &partsData->addressDisp, CHECK_BOOL );
	// 表示アドレス2
	IPSSDeviceAdr2Local(pHandle, &partsData->numrDisp2, &partsData->addressDisp2, CHECK_BOOL );
	// 色1
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol1, &partsData->addressCol1, CHECK_CHANNEL );
	// 色2
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol2, &partsData->addressCol2, CHECK_CHANNEL );
	// 色3
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol3, &partsData->addressCol3, CHECK_CHANNEL );
	// 色4
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol4, &partsData->addressCol4, CHECK_CHANNEL );
	// 表示制御
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp, CHECK_BOOL );
	// 入力制御
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput, CHECK_BOOL );
	// 部品制御
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlParts, &partsData->addressCtrlParts, CHECK_BOOL );
	// 銘板切換えタイミング
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCapSel, &partsData->addressCapSel, CHECK_BOOL );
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
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		IPSSCallUserDllFunc(pHandle,IPPI_DLL_ENTRY,partsData->szLibName,wParam);
	}

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( partsData->addressCtrlInput.nType < TYPE_LOCAL ){
		partsData->nIndirectInput = 0;
	}
	if( partsData->addressCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	return TRUE;
}

BOOL SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON1_RUN partsData;
	void* pMem;
	WORD wData, wData1;
	short nTemp,nRet,nTemp1=0,nTemp2=0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON1_RUN)pMem;

	// 部品側書込みアドレスの値の有効性確認
	nTemp = IPSSIsNumrSet( &partsData->numrWrite );

	// 書込みアドレス値取り込み
	nRet = IPSSSetNumrData( pHandle, &partsData->addressWrite, 
								&partsData->numrWrite,	TYPE_NON );		// 前回から変化したときにリターン値が１
	// オルタネートボタンの処理
	if( partsData->nAction == BUTTON_ACTION_ALTERNATE ){
		if(nRet){
			IPSSIsNumrData( &partsData->numrCtrlDisp, (void*)&wData );		// 表示フラグ
			IPSSIsNumrData( &partsData->numrCtrlParts, (void*)&wData1 );	// 有効・無効フラグ
			partsData->nState = wData & wData1 & partsData->numrWrite.data.wData;
		}
	}

	// 表示アドレス1値取得
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressDisp,
								&partsData->numrDisp, TYPE_NON );

	// 表示アドレス2値取得
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressDisp2,
								&partsData->numrDisp2, TYPE_NON );

	// 色指定アドレス1
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCol1,
								&partsData->numrCol1, TYPE_NON );
	
	// 色指定アドレス2
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCol2,
								&partsData->numrCol2, TYPE_NON );

	// 色指定アドレス3
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCol3,
								&partsData->numrCol3, TYPE_NON );

	// 色指定アドレス4
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCol4,
								&partsData->numrCol4, TYPE_NON );

	// 銘板切換えタイミング
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCapSel,
								&partsData->numrCapSel, TYPE_NON );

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

	nTemp1 = 0;

	nTemp1 = (partsData->numrCtrlParts.data.wData & 1);
	// 部品制御(有効・無効)アドレス値取得
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCtrlParts,
								&partsData->numrCtrlParts, TYPE_NON );
	nTemp1 |= (partsData->numrCtrlParts.data.wData & 1);

	// 入力制御の値取得
	IPSSSetNumrData( pHandle, &partsData->addressCtrlInput,
						&partsData->numrCtrlInput, TYPE_NON );

	// NSV5:制御フラグＢ接対応
	nTemp2 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	// 表示制御用アドレス値取得
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCtrlDisp, 
								&partsData->numrCtrlDisp, TYPE_NON );
	nTemp2 |= IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,partsData->szLibName,wParam);
	}

	if( nRet != 0 && nTemp1 == 1 && nTemp2 == 1)
		partsData->nChanged = 1;

	return TRUE;
}



