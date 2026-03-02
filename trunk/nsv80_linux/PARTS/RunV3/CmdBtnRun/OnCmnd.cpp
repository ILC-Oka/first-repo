//	@(h) CmdBtnRun.cpp

// @(s) 
//		Commandﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Commandﾎﾞﾀﾝ部品に関するOnCommand関数群を集めたものである。
//

#include "partscommoninclude.h"
#include "StructCmdBtn.h"
#include "CmdBtnRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* InitParts（初期化処理）\n
* コマンドボタン部品の情報を初期化する
*
* @param	void*	pHandle		I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	BOOL	TRUE : 初期設定完了
*/
BOOL PBC_InitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PPANEL_BUTTON3_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON3_RUN)pMem;

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		partsData->nFontNum[i] = 0;
	}

	// Flicker 登録
	if(partsData->wFlickerIndex > 0){	// 2000.2.11 Bugfix
		if(partsData->addressFlicker.nType==TYPE_WORD)
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
	}
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,(TCHAR *)partsData->szLibName,0);

	partsData->nState = 0;                 //  1:ボタンON状態(ラン)
    partsData->nChanged = 0;	                //  
    partsData->nOverlap = 0;	                //  
    partsData->nDisp = 0;	                    //  
    partsData->nBlink = 0;	                //  
	partsData->nCommOK = 0;			// 00.8.10 通信後にイベントを有効にするため
	
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* QuitParts(終了処理)\n
*   部品の終了処理を行う
*
* @param	void*	pHandle		I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	 BOOL	TRUE : 終了処理完了
*/
BOOL PBC_QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON3_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON3_RUN)pMem;
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,(TCHAR *)partsData->szLibName,0);// Y.Tsuji 95対応

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 部品データのADDRESS_NUMをラン用データのNUM_NUM_RUNに設定する\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	BOOL	0 : 常に0\n
*
* @note		2004-06-21 NSV62:データブロック操作設定時の処理追加 \n
*/
BOOL PBC_SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON3_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);

	partsData = (PPANEL_BUTTON3_RUN)pMem;

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し初期データの設定を行う。
	// Page指定アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrPage,
									&partsData->addressPage );
	// Page No.書き込みアドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrPageNo,
									&partsData->addressPageNo );
	// 色1
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol1,
									&partsData->addressCol1 );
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

	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PLC間設定
	if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT ){
		PPANEL_DBLK_DIRECT_ADDRESS	pAddr;
		pAddr = partsData->func.DblkDirect.pAddress;
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrGroupIndirect,
										&pAddr->GroupIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrRecNoIndirect,
										&pAddr->RecordIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFilePlaceIndirect,
										&pAddr->FilePlaceIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrSaveTypeIndirect,
										&pAddr->FileSaveIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrTriger,
										&pAddr->TriggerAddress );
	}
	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PT-PLC間設定
	else if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ){
		PPANEL_DBLK_INDIRECT_ADDRESS	pAddr;
		pAddr = partsData->func.DblkInDirect.pAddress;
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrGroupIndirect,
										&pAddr->GroupIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrRecNoIndirect,
										&pAddr->RecordIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFilePlaceIndirect,
										&pAddr->FilePlaceIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrSaveTypeIndirect,
										&pAddr->FileSaveIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrTriger,
										&pAddr->TriggerAddress );
	}
	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - コメント読出し設定
	else if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT ){
		PPANEL_DBLK_RECORDCOMMENT_ADDRESS	pAddr;
		pAddr = partsData->func.RecComment.pAddress;
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrGroupIndirect,
										&pAddr->GroupIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrRecNoIndirect,
										&pAddr->TopRecordIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFilePlaceIndirect,
										&pAddr->FilePlaceIndirectAddress );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrTriger,
										&pAddr->TriggerAddress );
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 部品データのモニタを行うアドレスを登録する\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	BOOL	0 : 常に0\n
*
* @note		2004-06-21 NSV62:データブロック操作設定時の処理追加 \n
*/
BOOL PBC_SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON3_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON3_RUN)pMem;

	// Page指定アドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrPage, &partsData->addressPage, CHECK_CHANNEL );
	// Page No.書き込みアドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrPageNo, &partsData->addressPageNo, CHECK_CHANNEL );
	// 色1
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCol1, &partsData->addressCol1, CHECK_CHANNEL );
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

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( partsData->addressCtrlInput.nType < TYPE_LOCAL ){
		partsData->nIndirectInput = 0;
	}
	if( partsData->addressCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PLC間設定
	if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT ){
		PPANEL_DBLK_DIRECT_ADDRESS	pAddr;
		pAddr = partsData->func.DblkDirect.pAddress;
		///< ｸﾞﾙｰﾌﾟ番号
		IPSSDeviceAdr2Local(pHandle, &partsData->numrGroupIndirect,
										&pAddr->GroupIndirectAddress, CHECK_CHANNEL );
		///< ﾚｺｰﾄﾞ番号
		IPSSDeviceAdr2Local(pHandle, &partsData->numrRecNoIndirect,
										&pAddr->RecordIndirectAddress, CHECK_CHANNEL );
		///< ﾌｧｲﾙ格納場所
		IPSSDeviceAdr2Local(pHandle, &partsData->numrFilePlaceIndirect,
										&pAddr->FilePlaceIndirectAddress, CHECK_BOOL );
		///< ﾌｧｲﾙ保存方法
		IPSSDeviceAdr2Local(pHandle, &partsData->numrSaveTypeIndirect,
										&pAddr->FileSaveIndirectAddress, CHECK_BOOL );
		///< ﾄﾘｶﾞｱﾄﾞﾚｽ
		IPSSDeviceAdr2Local(pHandle, &partsData->numrTriger,
										&pAddr->TriggerAddress, CHECK_BOOL );
	}
	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PT-PLC間設定
	else if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ){
		PPANEL_DBLK_INDIRECT_ADDRESS	pAddr;
		pAddr = partsData->func.DblkInDirect.pAddress;
		///< ｸﾞﾙｰﾌﾟ番号
		IPSSDeviceAdr2Local(pHandle, &partsData->numrGroupIndirect,
										&pAddr->GroupIndirectAddress, CHECK_CHANNEL );
		///< ﾚｺｰﾄﾞ番号
		IPSSDeviceAdr2Local(pHandle, &partsData->numrRecNoIndirect,
										&pAddr->RecordIndirectAddress, CHECK_CHANNEL );
		///< ﾌｧｲﾙ格納場所
		IPSSDeviceAdr2Local(pHandle, &partsData->numrFilePlaceIndirect,
										&pAddr->FilePlaceIndirectAddress, CHECK_BOOL );
		///< ﾌｧｲﾙ保存方法
		IPSSDeviceAdr2Local(pHandle, &partsData->numrSaveTypeIndirect,
										&pAddr->FileSaveIndirectAddress, CHECK_BOOL );
		///< ﾄﾘｶﾞｱﾄﾞﾚｽ
		IPSSDeviceAdr2Local(pHandle, &partsData->numrTriger,
										&pAddr->TriggerAddress, CHECK_BOOL );
	}
	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - コメント読出し設定
	else if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT ){
		PPANEL_DBLK_RECORDCOMMENT_ADDRESS	pAddr;
		pAddr = partsData->func.RecComment.pAddress;
		///< ｸﾞﾙｰﾌﾟ番号
		IPSSDeviceAdr2Local(pHandle, &partsData->numrGroupIndirect,
										&pAddr->GroupIndirectAddress, CHECK_CHANNEL );
		///< 先頭ﾚｺｰﾄﾞ番号
		IPSSDeviceAdr2Local(pHandle, &partsData->numrRecNoIndirect,
										&pAddr->TopRecordIndirectAddress, CHECK_CHANNEL );
		///< ﾌｧｲﾙ格納場所
		IPSSDeviceAdr2Local(pHandle, &partsData->numrFilePlaceIndirect,
										&pAddr->FilePlaceIndirectAddress, CHECK_BOOL );
		///< ﾄﾘｶﾞｱﾄﾞﾚｽ
		IPSSDeviceAdr2Local(pHandle, &partsData->numrTriger,
										&pAddr->TriggerAddress, CHECK_BOOL );
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* モニタ結果を部品に反映し、表示更新が必要な場合は変更フラグをONする\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	BOOL	TRUE : 常にTRUE\n
*
* @note		2004-06-21 NSV62:データブロック操作設定時の監視処理追加 \n
*/
BOOL PBC_SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON3_RUN partsData;
	void* pMem;
	WORD wData;
	short nRet = 0,nTemp1,nTemp2;
	short nValid,nChg,nOld,nNew;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON3_RUN)pMem;

	// Page書込みアドレス値取り込み
	IPSSSetNumrData( pHandle, &partsData->addressPage, 
								&partsData->numrPage,	TYPE_NON );		// 前回から変化したときにリターン値が１
	// PageNo.書き込み値 値取得
	IPSSSetNumrData( pHandle, &partsData->addressPageNo,
								&partsData->numrPageNo, TYPE_NON );
	// 色指定アドレス1
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCol1,
								&partsData->numrCol1, TYPE_NON );
	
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
	nTemp1 = (partsData->numrCtrlParts.data.wData & 0x1 );
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCtrlParts,
								&partsData->numrCtrlParts, TYPE_NON );
	nTemp1 |= (partsData->numrCtrlParts.data.wData & 0x1 );

	// 入力制御の値取得
	IPSSSetNumrData( pHandle, &partsData->addressCtrlInput,
						&partsData->numrCtrlInput, TYPE_NON );

	// 表示制御用アドレス値取得
	// NSV5:制御フラグＢ接対応
	nTemp2 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	nRet |= IPSSSetNumrData( pHandle, &partsData->addressCtrlDisp, 
								&partsData->numrCtrlDisp, TYPE_NON );
	nTemp2 |= IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);

	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PLC間設定
	if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT   ||
		 partsData->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ||
		 partsData->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT  ){
		ADDRESS_NUM	TriggerAdr;
		if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT ){
			PPANEL_DBLK_DIRECT			pDirect;
			PPANEL_DBLK_DIRECT_ADDRESS	pAddr;
			pDirect = &partsData->func.DblkDirect;
			pAddr = partsData->func.DblkDirect.pAddress;
			if( pDirect->nGroupNoIndirect ){	/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->GroupIndirectAddress,
									&partsData->numrGroupIndirect, TYPE_NON );
			}
			if( pDirect->nRecordNoIndirect ){	/* ﾚｺｰﾄﾞ番号間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->RecordIndirectAddress,
									&partsData->numrRecNoIndirect, TYPE_NON );
			}
			if( pDirect->nFilePlaceIndirect ){	/* ﾌｧｲﾙ保管場所間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->FilePlaceIndirectAddress,
									&partsData->numrFilePlaceIndirect, TYPE_NON );
			}
			if( pDirect->nFileSaveIndirect ){	/* ﾌｧｲﾙ保存方法間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->FileSaveIndirectAddress,
									&partsData->numrSaveTypeIndirect, TYPE_NON );
			}
			memcpy( &TriggerAdr, &pAddr->TriggerAddress, sizeof(ADDRESS_NUM) );
		}
		// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PT-PLC間設定
		else if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ){
			PPANEL_DBLK_INDIRECT			pInDirect;
			PPANEL_DBLK_INDIRECT_ADDRESS	pAddr;
			pInDirect = &partsData->func.DblkInDirect;
			pAddr = partsData->func.DblkInDirect.pAddress;
			if( pInDirect->nGroupNoIndirect ){	/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->GroupIndirectAddress,
									&partsData->numrGroupIndirect, TYPE_NON );
			}
			if( pInDirect->nRecordNoIndirect ){	/* ﾚｺｰﾄﾞ番号間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->RecordIndirectAddress,
									&partsData->numrRecNoIndirect, TYPE_NON );
			}
			if( pInDirect->nFilePlaceIndirect ){	/* ﾌｧｲﾙ保管場所間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->FilePlaceIndirectAddress,
									&partsData->numrFilePlaceIndirect, TYPE_NON );
			}
			if( pInDirect->nFileSaveIndirect ){	/* ﾌｧｲﾙ保存方法間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->FileSaveIndirectAddress,
									&partsData->numrSaveTypeIndirect, TYPE_NON );
			}
			memcpy( &TriggerAdr, &pAddr->TriggerAddress, sizeof(ADDRESS_NUM) );
		}
		// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - コメント読出し設定
		else if ( partsData->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT ){
			PPANEL_DBLK_RECORDCOMMENT			pRecComment;
			PPANEL_DBLK_RECORDCOMMENT_ADDRESS	pAddr;
			pRecComment = &partsData->func.RecComment;
			pAddr = partsData->func.RecComment.pAddress;
			if( pRecComment->nGroupNoIndirect ){	/* ｸﾞﾙｰﾌﾟ番号間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->GroupIndirectAddress,
									&partsData->numrGroupIndirect, TYPE_NON );
			}
			if( pRecComment->nTopRecordNoIndirect ){	/* ﾚｺｰﾄﾞ番号間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->TopRecordIndirectAddress,
									&partsData->numrRecNoIndirect, TYPE_NON );
			}
			if( pRecComment->nFilePlaceIndirect ){	/* ﾌｧｲﾙ保管場所間接指定時処理 */
				IPSSSetNumrData(pHandle, &pAddr->FilePlaceIndirectAddress,
									&partsData->numrFilePlaceIndirect, TYPE_NON );
			}
			memcpy( &TriggerAdr, &pAddr->TriggerAddress, sizeof(ADDRESS_NUM) );
		}
		nValid = partsData->numrTriger.nValid;
		nOld = (partsData->numrTriger.data.wData & 0x1 );
		nChg = IPSSSetNumrData(pHandle, &TriggerAdr, &partsData->numrTriger, TYPE_NON );
		nNew = (partsData->numrTriger.data.wData & 0x1 );
		if( nValid && nChg && nOld==0 && nNew==1 ){
			DblkEvent( pHandle, partsData );
		}
	}

	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(TCHAR *)partsData->szLibName,wParam);// Y.Tsuji 95対応
	}
	if( nRet != 0 && nTemp1 == 1 && nTemp2 == 1)
		partsData->nChanged = 1;

	return TRUE;
}

