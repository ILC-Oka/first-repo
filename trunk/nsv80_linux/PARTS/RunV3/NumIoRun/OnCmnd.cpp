//	@(h) OnComnd.cpp
//	@(s) 
//		数値表示＆入力部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		数値表示＆入力部品に関するOnCommand関数群を集めたものである。
//

#include "partscommoninclude.h"
#include "_NumIo.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	NUM_ChgDataType
//
// 機能		:	数値表示部品のデータ型の値からデータ型比較用の値に変換する
//              定義IDが同じだったため何もしない。
//
// 返り値	:	変換後のデータ型の値 -1:変換対象が存在しない
//
//
/**
* @todo 1. 2008/08/26 [NSV810] 画面切替性能改善用フラグ追加
*/
int NUM_ChgDataType( int nType )
{
	return nType;
}

//////////////////////////////////////////////////
/**
 プロジェクトのバージョンをチェックし、
 850以上であればnType2の値を取得して返す。

 @param		ppNR		I:数値入力部品情報

 @return	unsigned short データ型（PNLCOMM.hに定義）

 @see		各所

*/
unsigned short NUM_nType( void* pHandle, PPANEL_NUM_RUN ppNR )
{
	unsigned short	nType;

	if( IPSSIsSystemMenu( pHandle, -1 ) ){		//システムメニューの場合はnTypeタイプに固定
		//IPSSGetVersionInfo()内でもシステムメニューの判定を行っているので本処理は冗長だが
		//他の処理に与える影響を考慮して本関数で対応を行う
		//IPSSGetVersionInfo()内で呼ばれるgetVersion()は実行時間が非常にかかるためcallしない
		nType = ppNR->nType;	// 数値のタイプ
	}else{
		if( IPSSGetVersionInfo( pHandle ) < 0x850 ){
			nType = ppNR->nType;	// 数値のタイプ
		}else{
			nType = ppNR->nType2;	// 数値のタイプ
		}
	}
	return	nType;
}


//////////////////////////////////////////////////
/**
 数値表示&入力部品に設定されている入力形式から、
 RUN内部で認識できるデータ型を取得する。

 @param		pHandle		I:ユーザーDLLハンドル
 @param		partsData	I:数値入力部品の情報

 @return	WORD データ型（PNLCOMM.hに定義）

 @see		SetDeviceData()

*/
inline static WORD NUM_GetDataType( void* pHandle, PPANEL_NUM_RUN partsData )
{
	WORD	wType;

	wType = 0;

	switch( NUM_nType( pHandle, partsData ) ){
	// SINT,USINT
	case NUM_SIZE_BYTE:
	// INT,UINT
	case NUM_SIZE_SHORT:
		if( partsData->nCardinal == CARDINAL_10 ){
			if( partsData->nSign == 0){
				wType = TYPE_WORD;
			}else{
				wType = TYPE_SHORT;
			}
		}else if( partsData->nCardinal == CARDINAL_16 ){
			wType = TYPE_WORD;
		}
		break;
	// DINT,UDINT
	case NUM_SIZE_LONG:
		if( partsData->nCardinal == CARDINAL_10 ){
			if( partsData->nSign == 0){
				wType = TYPE_ULONG;
			}else{
				wType = TYPE_LONG;
			}
		}else if( partsData->nCardinal == CARDINAL_16 ){
			wType = TYPE_ULONG;
		}
		break;
	// LINT,ULINT
	case NUM_SIZE_LLONG:
		if( partsData->nCardinal == CARDINAL_10 ){
			if( partsData->nSign == 0){
				wType = TYPE_ULINT;
			}else{
				wType = TYPE_LINT;
			}
		}
		break;
	// REAL
	case NUM_SIZE_FLOAT:
		wType = TYPE_FLOAT;
		break;
	// LREAL
	case NUM_SIZE_DOUBLE:
		wType = TYPE_DOUBLE;
		break;
	// BCD/OCT/BIN : BYTE/SHORT
	case NUM_SIZE_OB_BYTE:
	case NUM_SIZE_BCD_SHORT:
	case NUM_SIZE_OB_SHORT:
		if( partsData->nSign == 0){
			wType = TYPE_WORD;
		}else{
			wType = TYPE_SHORT;
		}
		break;
	// BCD/OCT/BIN : LONG
	case NUM_SIZE_BCD_LONG:
	case NUM_SIZE_OB_LONG:
		if( partsData->nSign == 0){
			wType = TYPE_ULONG;
		}else{
			wType = TYPE_LONG;
		}
		break;
	}

	return wType;
}


BOOL NUM_InitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_NUM_RUN	partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
	int		nLang = IPSSGetLanguageNum(pHandle);
	int		i;

	for( i = 0; i < nLang; i++ ){
		partsData->nFontNum[i] = 0;
	}
	// Flicker 登録
	if( partsData->wFlickerIndex > 0 ){
		if(partsData->addressFlicker.nType==TYPE_WORD){
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
		}
	}

	IPSSSetMyExUsrData( pHandle, partsData->dwUserDataSize, partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,(LPTSTR)partsData->szLibName,0);
	partsData->nChanged = 0;
    partsData->nOverlap = 0;					//  1:自分が消えたので再描画しない
    partsData->nDisp = 0;					//  1:表示中
    partsData->nBlink = 0;					//  1:
	partsData->nNotDisped = 1;				//  1:表示されなかった 0:表示された
	partsData->nChangeFactor = 0;				
	partsData->nBeforeColor = -1;

	partsData->nValidInput=1;				// [NSV6]値表示有効にしておく
	if( partsData->nOption && partsData->pOption){
		partsData->pOption->nSameMacroExec=0;	// [NSv6.1]ﾓﾆﾀ値=設定値比較ﾏｸﾛ実行ﾌﾗｸﾞ初期化
		partsData->pOption->nUpMacroExec=0;		// [NSv6.1]ﾓﾆﾀ値>設定値比較ﾏｸﾛ実行ﾌﾗｸﾞ初期化
		partsData->pOption->nDownMacroExec=0;	// [NSv6.1]ﾓﾆﾀ値<設定値比較ﾏｸﾛ実行ﾌﾗｸﾞ初期化
	}
	/// todo 1. [NSV810] 数値部品表示フラグON(背景塗りつぶしあり)しておく
	partsData->bNumDisp=1;
	
	return TRUE;
}

BOOL NUM_QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_NUM_RUN	partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);

	IPSSSetMyExUsrData( pHandle, partsData->dwUserDataSize, partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,(LPTSTR)partsData->szLibName,0);

	return TRUE;
}

BOOL NUM_SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_NUM_RUN	partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。
	//  表示データ用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrData, &partsData->addressData );
	//  制御：入力用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput );
	//  制御：表示用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp );
	//  単位データ用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrUnit, &partsData->addressUnit );
	//  表示上限値 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrUpper, &partsData->addressUpper );
	//  表示下限値 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrUnder, &partsData->addressUnder );
	//  入力上限値 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrInpUpper, &partsData->addressInpUpper );
	//  入力下限値 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrInpUnder, &partsData->addressInpUnder );
	//  フリッカ開始タイミングﾞ 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFlicker, &partsData->addressFlicker );
	//  背景色
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrBkColor, &partsData->addressBkColor );
	//  数値表示有効／無効	// 2000.2.3
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDispNum, &partsData->addressCtrlDispNum );
	//  有効／無効
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlValid, &partsData->addressCtrlValid );
	//  周辺枠指定
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrOutline, &partsData->addressOutline );
	//  設定通知
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrNotice, &partsData->addressNotice );
	//  文字色指定用アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrNumCol, &partsData->addressNumCol );
	
	return TRUE;
}

BOOL NUM_SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_NUM_RUN	partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);

	//  表示データ用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrData, &partsData->addressData, NUM_ChgDataType( partsData->nDataType ) );
	//  制御：入力用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput, CHECK_BOOL );
	//  制御：表示用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp, CHECK_BOOL );
	//  単位データ用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrUnit, &partsData->addressUnit, CHECK_CHANNEL );
	//  表示上限値 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrUpper, &partsData->addressUpper, NUM_ChgDataType( partsData->nDataType ) );
	//  表示下限値 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrUnder, &partsData->addressUnder, NUM_ChgDataType( partsData->nDataType ) );
	//  入力上限値 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrInpUpper, &partsData->addressInpUpper, NUM_ChgDataType( partsData->nDataType ) );
	//  入力下限値 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrInpUnder, &partsData->addressInpUnder, NUM_ChgDataType( partsData->nDataType ) );
	//  フリッカ開始タイミングﾞ 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFlicker, &partsData->addressFlicker, CHECK_BOOL );
	//  背景色
	IPSSDeviceAdr2Local(pHandle, &partsData->numrBkColor, &partsData->addressBkColor, CHECK_CHANNEL );
	//  数値表示有効／無効	// 2000.2.3
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDispNum, &partsData->addressCtrlDispNum, CHECK_BOOL );
	//  有効／無効
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlValid, &partsData->addressCtrlValid, CHECK_BOOL );
	//  周辺枠指定
	IPSSDeviceAdr2Local(pHandle, &partsData->numrOutline, &partsData->addressOutline, CHECK_BOOL );
	//  設定通知
	IPSSDeviceAdr2Local(pHandle, &partsData->numrNotice, &partsData->addressNotice, CHECK_BOOL );
	//  文字色指定用アドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrNumCol, &partsData->addressNumCol, CHECK_CHANNEL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( partsData->addressCtrlInput.nType < TYPE_LOCAL ){
		partsData->nIndirectInput = 0;
	}
	if( partsData->addressCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDispAll = 0;
	}
	if( partsData->addressCtrlDispNum.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	return TRUE;
}

#define		isTYPE_BCD1(tp)		((tp ==_NUM_CMB_SEL_BCD1) || (tp ==_NUM_CMB_SEL_BCD1S1) || (tp ==_NUM_CMB_SEL_BCD1S2))
#define		isTYPE_BCD2(tp)		((tp ==_NUM_CMB_SEL_BCD2) || (tp ==_NUM_CMB_SEL_BCD2S1) || (tp ==_NUM_CMB_SEL_BCD2S2))
#define		isTYPE_VA64(tp)		((tp ==_NUM_CMB_SEL_REAL) || (tp ==_NUM_CMB_SEL_LINT  ) || (tp==_NUM_CMB_SEL_ULINT  ))

//////////////////////////////////////////////////////////////////////////////
/**
 NUM_SetDeviceDataの説明\n
	 数値表示＆入力のアドレス指定したモニタ値を取得する関数\n
	 値が変化している場合は変化フラグをONして次回描画処理時に再描画をさせる

 @param pHandle		I:部品ハンドル
 @param wParam		I:メッセージ番号(IPPI_COMMAND_SET_DEVICE_DATA)
 @param lParam		I:メッセージのパラメータ(未使用)
 @param pResult		O:処理結果･･･変更しない

 @return	TUREのみ\n

 @see NUM_IPPIOnCommand()

 @todo 1. [NSV6.1]ﾏｸﾛ実行条件追加(値=設定値、値>設定値、値<設定値)
 @todo 2. [NSV840]NEX対応 SINT型とLINT型の追加
*/
BOOL NUM_SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	WORD  wData, wType;
	short nRet,  nRet2;
	short nTemp1,nTemp2;
	short nValid;
	PPANEL_NUM_RUN	partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);

	// todo 2. SINT,LINT系のデータ型の追加
	wType = NUM_GetDataType( pHandle, partsData );

	//  表示データ用 
	nValid = partsData->numrData.nValid;	// 画面切換後最初はnValid=0であるがその時は変化時のマクロは走らせない

	NUM_NUM_RUN numr = partsData->numrData;		// [NSV6]値有効／無効検査用ワーク
	nRet = IPSSSetNumrData(pHandle, &partsData->addressData, &partsData->numrData, wType );

	// SINT,USINT で 上位バイトのみの変化は変化なしとする
	if( nRet && nValid && (NUM_SIZE_BYTE == NUM_nType( pHandle, partsData )) ){
		if ( ((numr.data.wData ^ partsData->numrData.data.wData) & 0xFF) == 0 ){
			nRet = 0;
		}
	}

	if(!partsData->nValidInput) {			// [NSV6]入力後値が無効の時は、再描画しない
		if ( memcmp(&numr,&partsData->numrData,sizeof(numr))==0 ) {	// 値が同じ場合でもﾏｸﾛが動作してしまう不具合対応
			nValid = 0;						// 値が同じためﾏｸﾛを動作させない
		}

		numr.nValid = 0;
		IPSSSetNumrData( pHandle, &partsData->addressData, &numr, wType );
		if(numr.nValid ){
			if( !partsData->nValidInput && !nRet ) {
				nRet = 1;					// No6156:値が有効になったら初回描画を行う
			}

			partsData->nValidInput = 1;		// [NSV6]値が有効の時表示有効をセット
		}
	}

	if(nRet && nValid && partsData->nMacroChange && partsData->dMacro[3][1].ulByteSize > 0){
		IPSSCallMacroProgram(pHandle,&partsData->dMacro[3][1],0,0,IPSS_MACRO_VALUE_CHANGE,&partsData->numrData);
	}

	// [NSV6.1]モニタ値と設定値比較条件追加
	if( partsData->nOption && partsData->pOption ) {
		PPANEL_NUM_OPTION	pOPT = partsData->pOption;

		if( nRet && nValid && pOPT->nCompMacro ) {
			NUM_NUM		aNum;
			NUM_NUM		bNum;
			double		d1 = 0.0;
			double		d2 = 0.0;
			short		fErr = 0;
			short		nMacroExec = 0;

			memcpy(&aNum,&partsData->numrData,sizeof(aNum));			// ﾓﾆﾀ値
			memcpy(&bNum,&pOPT->addressValue,sizeof(bNum));// 設定値
			aNum.nValid = bNum.nValid = 1;

			if( isTYPE_BCD1(partsData->nDataType) ){
				// BCD 16bit
				WORD		wBCD;
				IPSSIsNumData( &aNum, (void*)&wBCD );
				d1 = (double)IPSSConvBcd2Bin(wBCD,partsData->nSign,partsData->nCardinal,&fErr,partsData->nInt);
				if( !fErr ) {
					IPSSIsNumData( &bNum, (void*)&d2 );
				}
			}else if( isTYPE_BCD2(partsData->nDataType) ){
				// BCD 32bit
				ULONG		ulBCD;
				IPSSIsNumData( &aNum, (void*)&ulBCD );	
				d1 = (double)IPSSConvDBcd2Bin(ulBCD,partsData->nSign,partsData->nCardinal,&fErr,partsData->nInt);
				if( !fErr ) {
					IPSSIsNumData( &bNum, (void*)&d2 );
				}
			}else{
				TCHAR	szConvert[(STRING_MAX_CHAR+1)*2];

				if( partsData->nDataType == _NUM_CMB_SEL_REAL ) {
					// float(32bit)型
					float	fData;
					IPSSIsNumData( &aNum, (void*)&fData );
#ifdef _OS9000
					_stprintf(szConvert,"%.7g",fData);
					_stscanf(szConvert,"%lf",&d1);
#else /* _OS9000 */
					_stprintf(szConvert,TEXT("%.7g"),fData);
					_stscanf(szConvert,TEXT("%lf"),&d1);
#endif /* _OS9000 */
				} else{
					// double(64bit)型
#ifdef _LINUX
					if ( isTYPE_VA64(partsData->nDataType) ){
						// 64bit
						if( partsData->numrData.nType == TYPE_DOUBLE ){
							// LREAL型,
							d1 = IPSSIsNumrDoubleLREAL( &partsData->numrData );
						}else{
							// LINT/ULINT型 (64bit)
							d1 = IPSSIsNumrDoubleINT64( &partsData->numrData, partsData->nSign );
						}
					}else{
						// 8bit/16bit/32bit
						d1 = IPSSIsNumDouble(&aNum);
					}
#else
					d1 = IPSSIsNumDouble(&aNum);
#endif

#ifdef _OS9000
					_stprintf(szConvert,"%lf",d1);
					_stscanf(szConvert,"%lf",&d1);
#else /* _OS9000 */
					_stprintf(szConvert,TEXT("%lf"),d1);
					_stscanf(szConvert,TEXT("%lf"),&d1);
#endif /* _OS9000 */
				}

				d2 = IPSSIsNumDouble(&bNum);
#ifdef _OS9000
				_stprintf(szConvert,"%lf",d2);
				_stscanf(szConvert,"%lf",&d2);
#else /* _OS9000 */
				_stprintf(szConvert,TEXT("%lf"),d2);
				_stscanf(szConvert,TEXT("%lf"),&d2);
#endif /* _OS9000 */
			}

			if( !fErr ) {
				if(d1 == d2){									// 数値 = 設定値
					if( !pOPT->nSameMacroExec && pOPT->nSameMacro ) {	// 数値 = 設定値時ﾏｸﾛ実行無?
						nMacroExec = 1;						// 数値 = 設定値ﾏｸﾛ実行
						pOPT->nSameMacroExec = 1;
					}

					pOPT->nUpMacroExec   = 0;
					pOPT->nDownMacroExec = 0;
				} else if ( d1 > d2 ) {							// 数値 > 設定値
					if( !pOPT->nUpMacroExec && pOPT->nUpMacro ) {	// 数値 > 設定値時ﾏｸﾛ実行無?
						nMacroExec = 2;						// 数値 > 設定値ﾏｸﾛ実行
						pOPT->nUpMacroExec=1;
					}

					pOPT->nSameMacroExec = 0;
					pOPT->nDownMacroExec = 0;
				} else if ( d1 < d2 ) {							// 数値 < 設定値
					if( !pOPT->nDownMacroExec && pOPT->nDownMacro ) {	// 数値 < 設定値時ﾏｸﾛ実行無?
						nMacroExec = 3;						// 数値 < 設定値ﾏｸﾛ実行
						pOPT->nDownMacroExec=1;
					}

					pOPT->nSameMacroExec = 0;
					pOPT->nUpMacroExec   = 0;
				}
			}

			if( nMacroExec ) {									// ﾏｸﾛ実行あり?
				if( pOPT->dOptMacro[(nMacroExec-1)][1].ulByteSize > 0) {
					IPSSCallMacroProgram(pHandle,&pOPT->dOptMacro[(nMacroExec-1)][1],0,0,IPSS_MACRO_VALUE_CHANGE,&partsData->numrData);
				}
			}
		} else {
			pOPT->nSameMacroExec = 0;
			pOPT->nDownMacroExec = 0;
			pOPT->nUpMacroExec   = 0;
		}
	}

	if( partsData->addressCtrlDispNum.data.wData == 0 && IPSSGetDrawStatus(pHandle) == DRAWSTATUS_PREFERENCEDRAW_2ND ){
		//数値を非表示にする場合は、更新する必要がないので
		//更新フラグを落とす。
		nRet = 0;	
	}

	//  制御：入力用 
	IPSSSetNumrData(pHandle, &partsData->addressCtrlInput, &partsData->numrCtrlInput, TYPE_NON );
	//  制御：表示用 
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDispAll);
	nRet2 = IPSSSetNumrData(pHandle, &partsData->addressCtrlDisp,&partsData->numrCtrlDisp, TYPE_NON );
	nRet |= nRet2;
	nTemp1 |= IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDispAll);

	//  単位データ用 
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressUnit, &partsData->numrUnit, TYPE_NON );
	//  表示上限値 
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressUpper, &partsData->numrUpper, wType );
	//  表示下限値 
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressUnder, &partsData->numrUnder, wType );
	//  入力上限値 
	IPSSSetNumrData(pHandle, &partsData->addressInpUpper, &partsData->numrInpUpper, wType );
	//  入力下限値 
	IPSSSetNumrData(pHandle, &partsData->addressInpUnder, &partsData->numrInpUnder, wType );
	//  背景色
#ifdef _LINUX /* 背景色変化時に文字のみ再描画する件修正 */
	nTemp2 = IPSSSetNumrData(pHandle, &partsData->addressBkColor, &partsData->numrBkColor, TYPE_NON );
	nRet  |= nTemp2;
	nRet2 |= nTemp2;
#else
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressBkColor, &partsData->numrBkColor, TYPE_NON );
#endif /*OS9000*/
	//  有効／無効
	nTemp2 = (partsData->numrCtrlValid.data.wData & 0x1);
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlValid, &partsData->numrCtrlValid, TYPE_NON );
	nRet |= nRet2;
	nTemp2 |= (partsData->numrCtrlValid.data.wData & 0x1);
	//  数値の表示非表示
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlDispNum, &partsData->numrCtrlDispNum, TYPE_NON );
	nRet |= nRet2;
	//  周辺枠指定
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressOutline, &partsData->numrOutline, TYPE_NON );
	//  設定通知
	IPSSSetNumrData(pHandle, &partsData->addressNotice, &partsData->numrNotice, TYPE_NON );
	//  文字色指定用アドレス
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressNumCol, &partsData->numrNumCol, TYPE_NON );

	//  フリッカ間接指定
	if(partsData->wFlickerIndex > 0 ){
		// フリッカアドレス値取得
		if(IPSSSetNumrData( pHandle, &partsData->addressFlicker, &partsData->numrFlicker, TYPE_NON )){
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

	if(partsData->nChangeFactor & 2){		// 入力キャンセル時は１回は必ず再表示
		nRet |= 1;
		partsData->nChangeFactor &= 1;
#ifdef _LINUX		// 00.12.5 K.Konomi 全部描きなおすようにする
		partsData->nChangeFactor |= 1;
#endif
	}

	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, partsData->dwUserDataSize, partsData->pvUserData );
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)partsData->szLibName,wParam);
	}

	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if (nTemp1 == 1 && nTemp2 == 1){
		if( nRet != 0 ){
			partsData->nChanged = 1;
		}
		if( nRet2 != 0 ){
			partsData->nChangeFactor = 1;
		}
	}

	return TRUE;
}
