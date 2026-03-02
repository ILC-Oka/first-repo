//	@(h) OnComnd.cpp
//	@(s) 
//		数値表示＆入力部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		数値表示＆入力部品に関するOnCommand関数群を集めたものである。
//
/*KIMURA 2000/10/26 背景色が変更されない場合がある*/

#include "partscommoninclude.h"
#include "StructSumRot.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	SUM_ChgDataType
//
// 機能		:	サムロータリ部品のデータ型の値からデータ型比較用の値に変換する
//               定義IDが同じであるため変換処理をしない。
//
// 返り値	:	変換後のデータ型の値 -1:変換対象が存在しない
//
//
int SUM_ChgDataType( int nType )
{
	return nType;
}

BOOL SUM_InitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	int nLang,i;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		partsData->nFontNum[i] = 0;
	}
	// Flicker 登録
	if(partsData->wFlickerIndex > 0){	// 2000.2.15 Bugfix
		if(partsData->addressFlicker.nType==TYPE_WORD)
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
	}
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,(LPTSTR)partsData->szLibName,0);
	partsData->nChanged = 1;
    partsData->nOverlap = 0;					//  1:自分が消えたので再描画しない
    partsData->nDisp = 0;					//  1:表示中
    partsData->nBlink = 0;					//  1:
	partsData->nNotDisped = 0;				//  1:表示されなかった 0:表示された
	partsData->nChangeFactor = 0;				
	partsData->nDigit = 0;		// 2000.2.16
	partsData->nDispAll = 1;				// 最初は全体描画 2000.11.28

	return TRUE;
}

BOOL SUM_QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,(LPTSTR)partsData->szLibName,0);

	return TRUE;
}

BOOL SUM_SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);

	partsData = (PPARTS_STRUCT_RUN)pMem;

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。
	/* XXX */
	//  表示データ用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrData, &partsData->addressData );
	//  制御：入力用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput );
	//  制御：表示用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp );
	//  制御：有効無効用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlValid, &partsData->addressCtrlValid );
	//  単位データ用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrUnit, &partsData->addressUnit );
	//  表示上限値 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrUVal, &partsData->addressUVal );
	//  表示下限値 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrLVal, &partsData->addressLVal );
	//  フリッカ開始タイミングﾞ 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFlicker, &partsData->addressFlicker );
	//  背景色
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrBackCol, &partsData->addressBackCol );
	//  設定通知
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrNotice, &partsData->addressNotice );
	//  文字色指定用アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol, &partsData->addressCol );
	
	return TRUE;
}

BOOL SUM_SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;

	/* XXX */
	//  表示データ用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrData, &partsData->addressData, SUM_ChgDataType( partsData->nDataType ) );
	//  制御：入力用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput, CHECK_BOOL );
	//  制御：表示用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp, CHECK_BOOL );
	//  制御：有効無効用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlValid, &partsData->addressCtrlValid, CHECK_BOOL );
	//  単位データ用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrUnit, &partsData->addressUnit, CHECK_CHANNEL );
	//  表示上限値 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrUVal, &partsData->addressUVal, SUM_ChgDataType( partsData->nDataType ) );
	//  表示下限値 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrLVal, &partsData->addressLVal, SUM_ChgDataType( partsData->nDataType ) );
	//  フリッカ開始タイミングﾞ 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFlicker, &partsData->addressFlicker, CHECK_BOOL );
	//  背景色
	IPSSDeviceAdr2Local(pHandle, &partsData->numrBackCol, &partsData->addressBackCol, CHECK_CHANNEL );
	//  設定通知
	IPSSDeviceAdr2Local(pHandle, &partsData->numrNotice, &partsData->addressNotice, CHECK_BOOL );
	//  文字色指定用アドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol, &partsData->addressCol, CHECK_CHANNEL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( partsData->addressCtrlInput.nType < TYPE_LOCAL ){
		partsData->nIndirectInput = 0;
	}
	if( partsData->addressCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	return TRUE;
}

/* XXX */
BOOL SUM_SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	WORD wData,wType;
	short nRet=0,nRet2=0,nTemp1,nTemp2,nTemp3,nValid;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;

	switch( partsData->nType ){
		case NUM_SIZE_SHORT:
			if( partsData->nCardinal == CARDINAL_10 ){
				if( partsData->nSign == 0)
					wType = TYPE_WORD;
				else
					wType = TYPE_SHORT;
			}else if( partsData->nCardinal == CARDINAL_16 ){
					wType = TYPE_WORD;
			}
			break;
		case NUM_SIZE_LONG:
			if( partsData->nCardinal == CARDINAL_10 ){
				if( partsData->nSign == 0)
					wType = TYPE_ULONG;
				else
					wType = TYPE_LONG;
			}else if( partsData->nCardinal == CARDINAL_16 ){
					wType = TYPE_ULONG;
			}
			break;
		case NUM_SIZE_FLOAT:
			wType = TYPE_FLOAT;
			break;
		case NUM_SIZE_BCD_SHORT:
		case NUM_SIZE_OB_SHORT:
			if( partsData->nSign == 0)
				wType = TYPE_WORD;
			else
				wType = TYPE_SHORT;
			break;
		case NUM_SIZE_BCD_LONG:
		case NUM_SIZE_OB_LONG:
			if( partsData->nSign == 0)
				wType = TYPE_ULONG;
			else
				wType = TYPE_LONG;
			break;
	}

	//  表示データ用 
	nValid = partsData->numrData.nValid;	// 画面切換後最初はnValid=0であるがその時は変化時のマクロは走らせない
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressData, &partsData->numrData, wType );
	if(nRet && nValid && partsData->nMacroChange && partsData->dMacro[2][1].ulByteSize > 0){
		IPSSCallMacroProgram(pHandle,&partsData->dMacro[2][1],0,0,IPSS_MACRO_VALUE_CHANGE,&partsData->numrData);
	}
	//  制御：入力用 
	IPSSSetNumrData(pHandle, &partsData->addressCtrlInput, &partsData->numrCtrlInput, TYPE_NON );
	//  制御：表示用 
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlDisp,&partsData->numrCtrlDisp, TYPE_NON );
	nRet |= nRet2;
	nTemp1 += IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	//  制御：有効無効用 
	nTemp3 = (partsData->numrCtrlValid.data.wData & 0x1);
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlValid,&partsData->numrCtrlValid, TYPE_NON );
	nRet |= nRet2;
	nTemp3 += (partsData->numrCtrlValid.data.wData & 0x1);
	//  単位データ用 
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressUnit, &partsData->numrUnit, TYPE_NON );
	//  表示上限値 
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressUVal, &partsData->numrUVal, wType );
	//  表示下限値 
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressLVal, &partsData->numrLVal, wType );
	//  背景色
	nTemp2 = IPSSSetNumrData(pHandle, &partsData->addressBackCol, &partsData->numrBackCol, TYPE_NON );
	nRet |= nTemp2;		// 2000.2.15
	//  設定通知
	IPSSSetNumrData(pHandle, &partsData->addressNotice, &partsData->numrNotice, TYPE_NON );
	//  文字色指定用アドレス
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressCol, &partsData->numrCol, TYPE_NON );

	//  フリッカ間接指定
	if(partsData->wFlickerIndex > 0 ){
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

	if(partsData->szLibName[0]){
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)partsData->szLibName,wParam);
	}

	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if( nRet != 0 && nTemp1 != 0 && nTemp3 != 0)
		partsData->nChanged = 1;

	partsData->nChangeFactor = 0;
	if( nTemp1 == 2 && nTemp3 == 2 && partsData->addressBackCol.nType < TYPE_LOCAL && partsData->wFlickerIndex==0)
		partsData->nChangeFactor = 1;
	return TRUE;
}

