//	@(h) OnComnd.cpp
//	@(s)
//		Data block table部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Data block table部品に関するOnCommand関数群を集めたものである。
//

#include "partscommoninclude.h"
#define PANEL_RUN
#include "DBlock.h"
#include "DBlkRun.h"
#include "StructDBlock.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	DBT_ChgDataType
//
// 機能		:	データブロックのデータ型の値からデータ型比較用の値に変換する
//
// 返り値	:	変換後のデータ型の値 -1:変換対象が存在しない
//
//
int DBT_ChgDataType( int nDataFormate )
{
	switch( nDataFormate ){
		case NUM_SEL_INT: // short
			return IPSS_NUM_SEL_INT;	//0
		case NUM_SEL_UINT: // word
			return IPSS_NUM_SEL_UINT;	//1
		case NUM_SEL_DINT: // long
			return IPSS_NUM_SEL_DINT;	//2
		case NUM_SEL_UDINT:	// ulong
			return IPSS_NUM_SEL_UDINT;	//3
		case NUM_SEL_BCD2:	// BCD2
			return IPSS_NUM_SEL_BCD2;	//5
		case NUM_SEL_BCD2L:	// BCD2L
			return IPSS_NUM_SEL_BCD2L;	//6
		case NUM_SEL_BCD1S:	// BCD1
			return IPSS_NUM_SEL_BCD1S;	//7
		case NUM_SEL_BCD1SL:	// BCD1L
			return IPSS_NUM_SEL_BCD1SL;	//8
		case NUM_SEL_BCD2S:	// BCD2S
			return IPSS_NUM_SEL_BCD2S;	//9
		case NUM_SEL_BCD2SL:	// BCD2SL
			return IPSS_NUM_SEL_BCD2SL;	//10
		case NUM_SEL_REAL:
			return IPSS_NUM_SEL_REAL;	//4
		default:
			return -1;
	}
}

BOOL DBT_InitParts(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	int nLang,i;
#ifdef _LINUX
	int	iRet;
	TCHAR	szTit[64];
	TCHAR	szMes[256];
	TCHAR	szWork[256];
	char	cWork[256];
#endif /*_LINUX*/

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang*2; i++ ){
		partsData->nFontNum[i] = 0;
	}
	// Flicker 登録
	if( partsData->wFlickerIndex > 0 ){		// 2000.2.11 Bugfix
		if( partsData->addressFlicker.nType == TYPE_WORD)
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
	}
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,(LPTSTR)partsData->szLibName,0);
	partsData->nChanged = 1;
    partsData->nOverlap = 0;					//  1:自分が消えたので再描画しない
    partsData->nDisp = 0;					//  1:表示中
    partsData->nBlink = 0;					//  1:
	partsData->nNotDisped = 0;				//  1:表示されなかった 0:表示された
	partsData->nChangeFactor = 0;
	partsData->lTop = 0;
	partsData->lTopX = 0;
	partsData->lPrevRecord = -1;
	partsData->lPrevRecordCnt = -1;			// 2000.2.7

#ifdef _LINUX
	/* 通常はデータロードする、テストモード時はデータロードしない */
	if ( !IPSSIsTestMode( pHandle ) ){
		TRACE1(("Load Dblock Data Start\n"));
		iRet = IPSSAccessDBlock(pHandle,1,partsData->nBlockNo);
		TRACE1(("Load Dblock Data iRet=%d\n", iRet));
		if(iRet != 0){
			IPSSLoadString( pHandle, IDS_APPNAME, szTit );
			/* メッセージ変更 2002.03.04 T.Shimizu */
			IPSSLoadString( pHandle, IDS_DBLK_LOADER1, szMes );
			IPSSLoadString( pHandle, IDS_DBLK_LOADER2, szWork );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szWork, -1, cWork, 256, NULL, NULL);
			/* APT20-166 データブロック番号が１つ小さいので+1する 2002.01.31 T.Shimizu */
			swprintf(szWork,cWork,partsData->nBlockNo+1);		//NSV3 porting: use swprintf instead of _stprintf
			_tcscat( szMes, szWork );
			IPSSMessageBox(pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION);
		}
	}
#endif

	return TRUE;
}

BOOL DBT_QuitParts(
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

BOOL DBT_SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	int i;
	pMem = IPSSGetMyData(pHandle);

	partsData = (PPARTS_STRUCT_RUN)pMem;

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。
	//  制御：入力用
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput );
	//  制御：表示用
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp );
	//  制御：有効・無効用
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlValid, &partsData->addressCtrlValid );
	if(partsData->pField){
		for(i=0;i<partsData->pFile->item.nFieldSize;i++){
			switch(partsData->pField[i].nFieldType){
			case DBLOCK_FIELD_NUM:
				//  単位データ用
				IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->pnumrUnit[i], &partsData->pField[i].dataField.pNum->addressUnit);
				//  入力上限値
				IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->pnumrUVal[i], &partsData->pField[i].dataField.pNum->addressUVal);
				//  入力下限値
				IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->pnumrLVal[i], &partsData->pField[i].dataField.pNum->addressLVal );
				break;
			case DBLOCK_FIELD_STR:
				break;
			case DBLOCK_FIELDONOFF:
				break;
			}
		}
	}
	//  フリッカ開始タイミングﾞ
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFlicker, &partsData->addressFlicker );
	//  設定通知
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrNotice, &partsData->addressNotice );
	//  文字色指定用アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCol, &partsData->addressCol );

	return TRUE;
}

BOOL DBT_SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	int i;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;

	//  制御：入力用
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlInput, &partsData->addressCtrlInput, CHECK_BOOL );
	//  制御：表示用
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp, &partsData->addressCtrlDisp, CHECK_BOOL );
	//  制御：有効・無効用
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlValid, &partsData->addressCtrlValid, CHECK_BOOL );
	if(partsData->pField){
		for(i=0;i<partsData->pFile->item.nFieldSize;i++){
			/* いつも同じところを参照するのを修正 <テストラン反映> 2002.01.22 T.Shimizu */
			switch(partsData->pField[i].nFieldType){
			case DBLOCK_FIELD_NUM:
				//  単位データ用
				IPSSDeviceAdr2Local(pHandle, &partsData->pnumrUnit[i], &partsData->pField[i].dataField.pNum->addressUnit, DBT_ChgDataType( partsData->pField[i].dataField.pNum->nDataType ) );
				//  入力上限値
				IPSSDeviceAdr2Local(pHandle, &partsData->pnumrUVal[i], &partsData->pField[i].dataField.pNum->addressUVal, DBT_ChgDataType( partsData->pField[i].dataField.pNum->nDataType ) );
				//  入力下限値
				IPSSDeviceAdr2Local(pHandle, &partsData->pnumrLVal[i], &partsData->pField[i].dataField.pNum->addressLVal, DBT_ChgDataType( partsData->pField[i].dataField.pNum->nDataType ) );
				break;
			case DBLOCK_FIELD_STR:
				break;
			case DBLOCK_FIELDONOFF:
				break;
			}
		}
	}
	//  フリッカ開始タイミングﾞ
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFlicker, &partsData->addressFlicker, CHECK_BOOL );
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

BOOL DBT_SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	WORD wData;
	short nRet=0,nRet2=0,nTemp1,nTemp2;
	int i,nId;
	RECT rr;
	WORD wType;			// APT02-105 実数の上下限間接指定時のデータ型設定用

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;

	//  表示データ用
	if(partsData->pFile && partsData->pFile->lCurrent != partsData->lPrevRecord){	/* 他の部品でレコード位置が変更になった */
		partsData->lPrevRecord = partsData->pFile->lCurrent;	// 2000.2.7
		if(!partsData->n3D){
			if(partsData->pFile->lCurrent >= 0 && partsData->pFile->lCurrent < partsData->lTop)
				partsData->lTop = partsData->pFile->lCurrent;
			else if(partsData->pFile->lCurrent >= partsData->lTop+partsData->nDispRec)
				partsData->lTop = partsData->pFile->lCurrent-partsData->nDispRec+1;
		}
		nRet |= 1;
	}
	// 2000.2.7
	if(partsData->pFile && partsData->pFile->lRecordCnt != partsData->lPrevRecordCnt){	/* 他の部品でレコード数が変更になった */
		partsData->lPrevRecordCnt = partsData->pFile->lRecordCnt;
		nRet |= 1;
	}
	if(partsData->pFile && partsData->pFile->nChanged){
		nRet |= 1;
		partsData->pFile->nPartsAck = 1;
	}
	/* 他のDBlock部品で値が書きかえられていないか */
	nId = IPSSGetMyID(pHandle);
	IPSSGetMyRect(pHandle,&rr);		// 00.8.8 bugfix
	PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);
	if(pData){
		if(pData->hint.ulFlag[nId/32] & (1 << (nId % 32))){
			pData->hint.ulFlag[nId/32] &= ~(1 << (nId % 32));	/* 自分のIDのﾋﾞｯﾄ位置はOFF */
			if(pData->hint.nBlockNo == partsData->nBlockNo){
				if(partsData->n3D){
					if(pData->hint.lRecordNo == partsData->pFile->lCurrent || pData->hint.lRecordNo==-1)
						nRet |= 1;
				} else {
					if(pData->hint.lRecordNo >= partsData->lTop && pData->hint.lRecordNo < partsData->lTop+partsData->nDispRec)
						nRet |= 1;
				}
			}
		} else if((pData->hint.nPageNo >= 0 && pData->hint.nPageNo != IPSSGetMyPageNo(pHandle)) ||
			(pData->hint.nPos[0] >=0 && (pData->hint.nPos[0] != rr.left || pData->hint.nPos[1] != rr.top))){		// 00.8,8 bugfix IDが重複している時のチェック
			// 2000.2.17 別の画面で同じIDのDblock部品が変更をした
			if(pData->hint.nBlockNo == partsData->nBlockNo){
				if(partsData->n3D){
					if(pData->hint.lRecordNo == partsData->pFile->lCurrent || pData->hint.lRecordNo==-1){
						nRet |= 1;
						pData->hint.nPageNo = -1;
						pData->hint.nPos[0] = -1;		// 00.8.8 bugfix
					}
				} else {
					if(pData->hint.lRecordNo >= partsData->lTop && pData->hint.lRecordNo < partsData->lTop+partsData->nDispRec){
						nRet |= 1;
						pData->hint.nPageNo = -1;
						pData->hint.nPos[0] = -1;		// 00.8.8 bugfix
					}
				}
			}
		}
	}
	//  制御：入力用
	IPSSSetNumrData(pHandle, &partsData->addressCtrlInput, &partsData->numrCtrlInput, TYPE_NON );
	//  制御：表示用
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlDisp,&partsData->numrCtrlDisp, TYPE_NON );
	nRet |= nRet2;
	nTemp1 |= IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);

	//  制御：有効・無効用
	nTemp2 = (partsData->numrCtrlValid.data.wData & 0x1);
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlValid,&partsData->numrCtrlValid, TYPE_NON );
	nRet |= nRet2;
	nTemp2 |= (partsData->numrCtrlValid.data.wData & 0x1);
	if(partsData->pFile && partsData->pField){
		for(i=0;i<partsData->pFile->item.nFieldSize;i++){
			switch(partsData->pField[i].nFieldType){
			case DBLOCK_FIELD_NUM:
				// APT02-105 実数の場合はIPSSSetNumrDataにTYPE_FLOATを渡す必要がある 2003.02.28 T.Shimizu
				if( partsData->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL ){
					wType = TYPE_FLOAT;
				}else{
					wType = TYPE_NON;
				}
				//  単位データ用
				nRet |= IPSSSetNumrData(pHandle, &partsData->pField[i].dataField.pNum->addressUnit,&partsData->pnumrUnit[i],TYPE_NON);
				//  入力上限値
				IPSSSetNumrData(pHandle, &partsData->pField[i].dataField.pNum->addressUVal,&partsData->pnumrUVal[i],wType);
				//  入力下限値
				IPSSSetNumrData(pHandle,  &partsData->pField[i].dataField.pNum->addressLVal,&partsData->pnumrLVal[i],wType);
				break;
			case DBLOCK_FIELD_STR:
				break;
			case DBLOCK_FIELDONOFF:
				break;
			}
		}
	}
	//  設定通知
	IPSSSetNumrData(pHandle, &partsData->addressNotice, &partsData->numrNotice, TYPE_NON );
	//  文字色指定用アドレス
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressCol, &partsData->numrCol, TYPE_NON );

	//  フリッカ間接指定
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
	if(partsData->nChangeFactor & 2){		// 入力キャンセル時は１回は必ず再表示
		nRet |= 1;
		partsData->nChangeFactor &= 1;
	}
	if(partsData->szLibName[0]){
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)partsData->szLibName,wParam);
	}

	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if( nRet != 0 && nTemp1 == 1 && nTemp2 == 1)
		partsData->nChanged = 1;
	if( nRet2 != 0 && nTemp1 == 1 && nTemp2 == 1)
		partsData->nChangeFactor = 1;
	return TRUE;
}
