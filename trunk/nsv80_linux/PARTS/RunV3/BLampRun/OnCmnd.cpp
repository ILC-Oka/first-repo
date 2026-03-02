//	@(h) OnComnd.cpp
//	@(s) 
//		ビットランプ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ビットランプ部品に関するOnCommand関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "_BitLamp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
extern COMMON_DATA *wincmn;
/**
* ビットランプ部品の初期化処理 \n
* NSV6:日産北米仕様標準化対応  \n
*      ﾌﾟﾛｼﾞｪｸﾄがVer1.10以前でｼｽﾃﾑ言語が英語の場合はnOnOffFlickerをONする\n
*
* @param void	*pHandle		I:部品ハンドル
* @param int	wParam			I:メッセージ番号
* @param void	*lParam			I:メッセージのパラメータ格納エリア
* @param void	*pResult		O:結果格納エリア
* @return	TRUEのみ
* @see PL_IPPIOnCommand()
* @todo 1. 2009/01/22 [NSV820]画面切換高速化
*/
BOOL PL_InitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PPANEL_LAMP_BIT_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_BIT_RUN)pMem;

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		partsData->nFontNum[i] = 0;
	}

	// Flicker 登録
	if( partsData->wFlickerIndex > 0 ){
		if(partsData->addressFlicker.nType==TYPE_WORD){
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
		}
	}
	
	
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,(LPTSTR)partsData->szLibName,0);// Y.Tsuji 95対応

	partsData->nChanged	= 0;				//  1:モニタ値が変更された
	partsData->nOverlap	= 0;				//  1:自分が消えたので再描画しない
	partsData->nDisp = 0;					//  1:表示中
    partsData->nBlink = 0;					//  1:Flicker ON 0:Flicker OFF
	/* MN2-004 初期化時には表示されていない状態とする 2002.07.05 T.Shimizu */
	partsData->nNotDisped = 1;				//  1:表示されなかった 0:表示された
	partsData->nChangeFactor = 0;			//  1:モニタ値が変更された
	partsData->nChanged = 0;				//  1:モニタ値が変更された
	partsData->nAutoDispClear = 0;			// 自動復帰ありモード消去フラグ 1:消去中, 0:通常
	
	/* NSV6:日産北米標準化対応 */
	if( IPSSGetVersionInfo(pHandle) <= 0x0110 ){
		if( wincmn->getnSysLangType() == LANG_ENG ){	/* 英語=日産北米 */
			partsData->nOnOffFlicker = 1;				/* ﾌﾘｯｶをON/OFF反転にする */
		}
	}

	return TRUE;
}

BOOL PL_QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_LAMP_BIT_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_BIT_RUN)pMem;
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,(LPTSTR)partsData->szLibName,0);// Y.Tsuji 95対応

	return TRUE;
}

BOOL PL_SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_LAMP_BIT_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);

	partsData = (PPANEL_LAMP_BIT_RUN)pMem;

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。
	//  表示用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrDisp,&partsData->addressDisp );
	//  制御：表示用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDisp,&partsData->addressCtrlDisp );
	//  色ＯＮ間接指定
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrColorOn,&partsData->addressColorOn );
	//  色ＯＦＦ間接指定
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrColorOff,&partsData->addressColorOff );
	//  フリッカ開始ﾀｲﾐﾝｸﾞ 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFlicker,&partsData->addressFlicker );
	//  文字色間接指定
	if(partsData->nLabelCol)	// 2000.2.19
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrLabelCol,&partsData->addressLabelCol );

	return TRUE;
}

BOOL PL_SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_LAMP_BIT_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_BIT_RUN)pMem;

	//  表示用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrDisp,&partsData->addressDisp, CHECK_BOOL );
	//  色ＯＮ間接指定
	IPSSDeviceAdr2Local(pHandle, &partsData->numrColorOn,&partsData->addressColorOn, CHECK_CHANNEL );
	//  色ＯＦＦ間接指定
	IPSSDeviceAdr2Local(pHandle, &partsData->numrColorOff,&partsData->addressColorOff, CHECK_CHANNEL );
	// 表示制御用アドレス値取得 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp,&partsData->addressCtrlDisp, CHECK_BOOL );
	//  フリッカ開始ﾀｲﾐﾝｸﾞ 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFlicker,&partsData->addressFlicker, CHECK_BOOL );
	//  文字色間接指定
	if(partsData->nLabelCol)	// 2000.2.19
		IPSSDeviceAdr2Local(pHandle, &partsData->numrLabelCol,&partsData->addressLabelCol, CHECK_CHANNEL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( partsData->addressCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	return TRUE;
}

/**
 * モニタ結果を取得し各モニタ結果により処理を行う関数です。\n
 * @param void  *pHandle	I: 部品ハンドルのポインタ
 * @param int wParam		I: メッセージ番号
 * @param void* lParam		I: メッセージのパラメータ格納エリア
 * @param void* pResult		O:結果格納エリア
 * @return bool TRUE:正常終了(TRUEのみ)
 * @see \n
 * @note 
 * @todo 1. [NSV6.1]値変化時ﾏｸﾛ改善(実行ﾀｲﾐﾝﾝｸﾞをON/OFF時の設定で動作させる)
 */
BOOL PL_SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	int iRet;
	PPANEL_LAMP_BIT_RUN partsData;
	void* pMem;
	WORD wData;
	short nRet=0,nRet2=0,nTemp1=0,nValid=0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_BIT_RUN)pMem;
	partsData->nChangeFactor = 0;

	//  表示用 
	// todo 1. NSV6.1:前回のモニタ値を取得する
	if( partsData->pOption ) {
		if( (!partsData->pOption->nTriggerOn && !partsData->pOption->nTriggerOff) ||
			 (partsData->pOption->nTriggerOn && partsData->pOption->nTriggerOff) ) {
	nValid = partsData->numrDisp.nValid;	// 画面切換後最初はnValid=0であるがその時は変化時のマクロは走らせない
		} else {
			nValid = partsData->numrDisp.nValid;
			IPSSIsNumrData( &partsData->numrDisp, (void*)&wData );
			wData = wData & 1;
		}
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressDisp,&partsData->numrDisp, TYPE_NON );
		// todo 1. NSV6.1:モニタ値を取得し値が条件に満たすか確認する
		if( (!partsData->pOption->nTriggerOn && !partsData->pOption->nTriggerOff) || 
			(partsData->pOption->nTriggerOn && partsData->pOption->nTriggerOff) ) {
			;
		} else {
			nTemp1=0;
			if( nRet && partsData->pOption->nTriggerOn ) {	// Onで実行？(0->1)
				if( IPSSIsCtrlFlag(&partsData->numrDisp,0) ) {
					if( nValid && wData==0 ) { 
						nTemp1=1;				// 0->1に変化あり
					}
				}
			} else if( nRet && partsData->pOption->nTriggerOff ) {	 // Offで実行？(1->0)
				if( IPSSIsCtrlFlag(&partsData->numrDisp,1) ) {
					if( nValid && wData==1 ) { 
						nTemp1=1;				// 1->0に変化あり
					}
				}
			}
			nValid=nTemp1;						// １のとき変化ありとしてﾏｸﾛ実行
		}
	}else{
		nValid = partsData->numrDisp.nValid;	// 画面切換後最初はnValid=0であるがその時は変化時のマクロは走らせない
		nRet |= IPSSSetNumrData(pHandle, &partsData->addressDisp,&partsData->numrDisp, TYPE_NON );
	}

	if( nRet == 1 && nValid){
		if(partsData->nMacroChange && partsData->dMacro[0][1].ulByteSize > 0){
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
		}
	}

	//  制御：表示用 
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlDisp,&partsData->numrCtrlDisp, TYPE_NON );
	nRet |= nRet2;
	nTemp1 += IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	//  色ＯＮ間接指定
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressColorOn,&partsData->numrColorOn, TYPE_NON );
	//  色ＯＦＦ間接指定
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressColorOff,&partsData->numrColorOff, TYPE_NON );
	//  文字色間接指定
	if(partsData->nLabelCol)	// 2000.2.19
		nRet |= IPSSSetNumrData(pHandle, &partsData->addressLabelCol,&partsData->numrLabelCol, TYPE_NON );

	//  フリッカ間接指定
	if(partsData->wFlickerIndex > 0){		// 2000.2.11 Bugfix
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

	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)partsData->szLibName,wParam);// Y.Tsuji 95対応
	}

	if( nRet != 0 && nTemp1 != 0 )
		partsData->nChanged = 1;
	if( nTemp1 == 2 && partsData->wFlickerIndex == 0)
		partsData->nChangeFactor = 1;

	return TRUE;
}