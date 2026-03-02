// ============================================================================
// @(h) Local.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用ローカルデバイス I/F 共通API関数群
//	

// 修正履歴: 2004/01/26 新規

#include "runv3commoninclude.h"
#include "dlogrun.h"
#include "TagCheck.h"
#include "TagUtl.h"
#include "AptComDef.h"
#define WINAPI				//[NSV3 Porting]
/*
#include "nsbs.h"
#include <windows.h>
#include <tchar.h>
#include <string.h>
#include <dlogrun.h>
//#include <resource.h>

#include "TagUtl.h"

#include "winemu.h"				 00/10/05
#include "AptComDef.h"
*/
bool g_bit = true;		//NSv3 porting: to resolve build issue
short WINAPI GetTagDeviceString(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							  PADDRESS_NUM paddressV, long _nIndex, _TCHAR szBuf[STRING_MAX] );

/**
 * 1部品のローカルデバイスを文字列に変換しのデバイス登録を行う関数です。\n
 * アドレスからモニタ受信用構造体を初期化しホスト名文字列に変換して返す。
 * @param WORD *pwLocalNum \n
 *         O: 登録したデバイスアクセス番号を返すポインタ
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス構造体
 * @param int nCM \n
 *         I: CM番号（0固定）
 * @param ULONG *pulCount \n
 *         O: 登録したデバイス個数を返すポインタ
 * @param ULONG *pulSize \n
 *         O: 登録したデバイスのモニタ受信サイズを返すポインタ
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PPANEL_RUN_GLOBAL領域構造体のポインタ
 * @param PRECV_MON prmVal \n
 *         O: モニタ受信用用構造体のポインタ
 * @param PENT_MON_HOST pemhLocal \n
 *         O: ローカルデバイスを文字列に変換した値を返すポインタ
 * @return なし
 * @see 
 * @note 
*/
void WINAPI PNLAdr2Local(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
						 ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
						 PRECV_MON prmVal, PENT_MON_HOST pemhLocal, int nDataType )
{
	if ( IsTagDevice( paddressV->nType ) ){
		PNLCheckDataType( paddressV, 1, 0, nDataType, true );
		PNLAdr2TagDevice( pwLocalNum, paddressV, nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, 0 );
	}else{
		PNLAdr2LocalAddress( pwLocalNum, paddressV, nCM,pulCount, pulSize, pprgGlobal, prmVal, pemhLocal );
	}
}

/**
 * 1部品のローカルデバイスを文字列に変換しのデバイス登録を行う関数です。\n
 * アドレスからモニタ受信用構造体を初期化しホスト名文字列に変換して返す。
 * @param WORD *pwLocalNum \n
 *         O: 登録したデバイスアクセス番号を返すポインタ
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス構造体
 * @param int nCM \n
 *         I: CM番号（0固定）
 * @param ULONG *pulCount \n
 *         O: 登録したデバイス個数を返すポインタ
 * @param ULONG *pulSize \n
 *         O: 登録したデバイスのモニタ受信サイズを返すポインタ
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PPANEL_RUN_GLOBAL領域構造体のポインタ
 * @param PRECV_MON prmVal \n
 *         O: モニタ受信用用構造体のポインタ
 * @param PENT_MON_HOST pemhLocal \n
 *         O: ローカルデバイスを文字列に変換した値を返すポインタ
 * @return なし
 * @see 
 * @note 
 * @todo 1.  2005.03.04[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応(procStruct2String,procStruct2StringIndexにﾊﾟﾗﾒｰﾀ追加)
 * @todo 2.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
*/
void WINAPI PNLAdr2LocalAddress(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal)
{
	_TCHAR szBuf[STRING_MAX];
	PNLLDSTRUCT2STRING procStruct2String;
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex;
	PANEL_USER_DLL pudData;

	ASSERT(pprgGlobal != NULL);

	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);

	ULONG ulSize;
	WORD nType;
	long nIndex;	// todo 2.
	int nPC = 0;

	ASSERT(paddressV != NULL);
	ASSERT(nCM >= 0);

	//	ローカルデバイス？
	if ( IPSSIsLocalAddress( paddressV->nType ) )
	{
		procStruct2String = pprgGlobal->getstruct2string(nCM);
		if ( procStruct2String == NULL )
			return;							//	変換関数なし
		
		switch( paddressV->nType ){
		case TYPE_LOCALL:
			//	long
			ulSize = 4;
			nType = TYPE_ULONG;
			break;
		case TYPE_LOCALLL:
			//	long long
			ulSize = 8;
			nType = TYPE_ULINT;
			break;
		default:
//		case TYPE_LOCAL:
			//	short
			ulSize = 2;
			nType = TYPE_WORD;
			break;
		}

// 2006.01.30	[NSV660]nCmNoはマルチベンダ以外で使用不可
//		if ( paddressV->data.localdevDev.nCmNo != nCM )
//			return;							//	CMが違う
		ASSERT(pwLocalNum != NULL);
		ASSERT(pulCount != NULL);

		*pwLocalNum = (WORD)*pulCount;		//	デバイスアクセス番号
		*pulSize = *pulSize + ulSize;		//	受信サイズ

		ASSERT(prmVal != NULL);
		ASSERT(pemhLocal != NULL);

		if(paddressV->data.localdevDev.bIndex){
			procStruct2StringIndex = pprgGlobal->getstruct2stringindex(nCM);
			if(procStruct2StringIndex){
				// index 付き local device名変換
				nIndex = PNLGetIndex(pprgGlobal,paddressV->data.localdevDev.nIndexNo, nPC);
				procStruct2StringIndex(&pudData,&paddressV->data.localdevDev, szBuf,nIndex,0);
			} else {
				procStruct2String(&pudData,&paddressV->data.localdevDev, szBuf,0);
			}
		} else {
			procStruct2String(&pudData,&paddressV->data.localdevDev, szBuf,0);
		}
		pemhLocal[*pulCount].nLen = (WORD)ulSize;//	データ長(2=short 4=long)
		pemhLocal[*pulCount].nPopupAttr = 0;				//	予約
		//	デバイス名はMBCS
#ifdef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
			-1, pemhLocal[*pulCount].szHost,
			sizeof(pemhLocal[*pulCount].szHost), NULL, NULL);
#else
		strcpy( pemhLocal[*pulCount].szHost, szBuf );
#endif
		prmVal[*pulCount].nValid = 0;			//	未受信
		prmVal[*pulCount].nType = nType;		//	数値タイプ
		prmVal[*pulCount].dataRx.ulData = 0;	//	数値
		(*pulCount)++;						//	デバイス個数
	}
}

// MODULE   : PNLAdr2TagDevice
// ABSTRACT : １部品のデータセット(タグ変数用)
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 2008-02-21    植田
// UPDATE   : none
/**
*
*/
void WINAPI PNLAdr2TagDevice(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
						 ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
						 PRECV_MON prmVal, PENT_MON_HOST pemhLocal, long lOffset )
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(paddressV != NULL);
	ASSERT(nCM >= 0);
	ASSERT(pulCount != NULL);
	ASSERT(prmVal != NULL);
	ASSERT(pemhLocal != NULL);
	ASSERT(pwLocalNum != NULL);
	int nPC = 0;

	ULONG ulSize = GetAddressNumDataSize(paddressV->nType);
	WORD nType = GetAddressNumDataType(paddressV->nType);

	*pwLocalNum = (WORD)*pulCount;		//	デバイスアクセス番号
	*pulSize = *pulSize + ulSize;		//	受信サイズ

	_TCHAR szBuf[STRING_MAX] = {0};
	short iRef = GetTagDeviceString( pprgGlobal, nPC, nCM, paddressV, (short)lOffset, szBuf );
	if( iRef == 0 ){
		return; //	変換関数なし
	}

	pemhLocal[*pulCount].nLen = (WORD)ulSize;	//	データ長(2=short 4=long)
	pemhLocal[*pulCount].nPopupAttr = 0;			//	予約
	//	デバイス名はMBCS
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,-1, pemhLocal[*pulCount].szHost,sizeof(pemhLocal[*pulCount].szHost), NULL, NULL);
	prmVal[*pulCount].nValid = 0;			//	未受信
	prmVal[*pulCount].nType = nType;		//	数値タイプ
	prmVal[*pulCount].dataRx.ulData = 0;	//	数値
	(*pulCount)++;							//	デバイス個数
}


/**
 * ローカルデバイスのワード値を取得する関数です。\n
 * 指定したローカルデバイス番号からモニタ受信したワードデバイス値を返す。
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I: PPANEL_RUN_WINDOW pprwGlobal構造体のポインタを指す）
 * @param int nPC \n
 *         I: PC番号（0固定）
 * @param int nCM \n
 *         I: CM番号（0固定）
 * @param WORD wNum \n
 *         I: 取得するローカルアドレス番号
 * @param WORD *pwData \n
 *         O: 取得したローカルデバイス値を返すワードバッファのポインタ
 * @return short -1:範囲外/0:読みだし未完/1:読みだし完
 * @see 
 * @note 
*/
short WINAPI PNLGetLocalWord(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM,
													WORD wNum, WORD *pwData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	ppvmMsg = pprwGlobal->getpvmmsg();

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
		return(-1);							//	接続しない
	}
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
		return(-1);							//	接続していない
	}
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum ){
		return(-1);							//	範囲外
	}

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL ){
		return(-1);							//	範囲外
	}
	prmVal = &prmVal[wNum];

	if( !pprgGlobal->getmessagevalid() ){
		if ( prmVal->nValid == 0 ){
			return(-1);							//	範囲外
		}
	}
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	ASSERT(prmVal != NULL);

	*pwData = prmVal->dataRx.wData;
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}

/**
 * ローカルデバイスのロング値を取得する関数です。\n
 * 指定したローカルデバイス番号からモニタ受信したロングデバイス値を返す。
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I: PPANEL_RUN_WINDOW pprwGlobal構造体のポインタを指す）
 * @param int nPC \n
 *         I: PC番号（0固定）
 * @param int nCM \n
 *         I: CM番号（0固定）
 * @param WORD wNum \n
 *         I: 取得するローカルアドレス番号
 * @param long *plData \n
 *         O: 取得したローカルデバイス値を返すロングバッファのポインタ
 * @return short -1:範囲外/0:読みだし未完/1:読みだし完
 * @see 
 * @note 
*/
short WINAPI PNLGetLocalLong(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM,
													WORD wNum, long *plData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	ppvmMsg = pprwGlobal->getpvmmsg();

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(-1);							//	接続しない
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(-1);							//	接続していない
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

	if( !pprgGlobal->getmessagevalid()){
		if ( prmVal->nValid == 0 )
			return(-1);							//	範囲外
	}
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	ASSERT(plData != NULL);
	*plData = prmVal->dataRx.lData;
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}



#ifndef	_LINUX
/**
 * ローカルデバイスのFLOAT値を取得する関数です。\n
 * 指定したローカルデバイス番号からモニタ受信したFLOATデバイス値を返す。
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I: PPANEL_RUN_WINDOW pprwGlobal構造体のポインタを指す）
 * @param int nPC \n
 *         I: PC番号（0固定）
 * @param int nCM \n
 *         I: CM番号（0固定）
 * @param WORD wNum \n
 *         I: 取得するローカルアドレス番号
 * @param float *pfData \n
 *         O: 取得したローカルデバイス値を返すFLOATバッファのポインタ
 * @return short -1:範囲外/0:読みだし未完/1:読みだし完
 * @see 
 * @note 
*/
short WINAPI PNLGetLocalFloat(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM
,													WORD wNum, float *pfData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	ppvmMsg = pprwGlobal->getpvmmsg();

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(-1);							//	接続しない
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(-1);							//	接続していない
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

	if( !pprgGlobal->getmessagevalid()){
		if ( prmVal->nValid == 0 )
			return(-1);							//	範囲外
	}
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	ASSERT(pfData != NULL);
	*pfData = prmVal->dataRx.fData;
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}
#endif

/**
 * ローカルデバイスの読み込み(通信を実施)を行う関数です。\n
 * SPU対応用に一括読出しを行う関数をランから移植
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 書込み用アドレス構造体 \n
 * @param void *pVal \n
 * 			O: 読出し値を返すバッファのポインタ \n
 * @param long lPoints \n
 * 			I: 読出し要求点数（0～500） \n
 * @param long lOffset \n
 * 			I: アドレスOFFSET値（0～32767） \n
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see PNLBatchReading()
 * @note	2005.12.27 [NSV626B] SPU対応時に一括モニタ処理で使用するために移植
 * @todo 1.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
 */
short WINAPI PNLReadLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							 PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry)
{
	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;

	pprwGlobal = pprgGlobal->getrunwindow();
	ppvmMsg = pprwGlobal->getpvmmsg();		// 2000.1.27
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(-1);							//	接続しない
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(-1);							//	接続していない

	WORD wLen;
	long nIndex;	// todo 1.
	_TCHAR szBuf[STRING_MAX];
	PNLLDSTRUCT2STRING procStruct2String;
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex;
	PANEL_USER_DLL pudData;
	ENT_MON_HOST monbuf;
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);

	//	セマフォの取得
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);	//	データバッファ使用排他

	//	読み出し要求をセット
	procStruct2String = pprgGlobal->getstruct2string(nCM);
	procStruct2StringIndex = pprgGlobal->getstruct2stringindex(nCM);
	if(lPoints > 1 || lOffset != 0 || paddressV->data.localdevDev.bIndex){
		if(procStruct2StringIndex == NULL){
			ReleaseMutex(ppvmMsg->hVal);
			ReleaseMutex(ppvmMsg->hRxTxCM);
			return -1;
		}
	}
	if ( paddressV->data.localdevDev.nCmNo != nCM ){
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return -1;
	}
	if(paddressV->data.localdevDev.bIndex){
		// index 付き local device名変換
		nIndex = PNLGetIndex(pprgGlobal,paddressV->data.localdevDev.nIndexNo, nPC);
		iRet = procStruct2StringIndex(&pudData,&paddressV->data.localdevDev, szBuf,(short)(nIndex+lOffset),0);
	} else if(lOffset > 0){
		nIndex = (short)lOffset;
		paddressV->data.localdevDev.bIndex = 1;
		iRet = procStruct2StringIndex(&pudData,&paddressV->data.localdevDev, szBuf,nIndex,0);
		paddressV->data.localdevDev.bIndex = 0;
	} else {
		iRet = procStruct2String(&pudData, &paddressV->data.localdevDev, szBuf,0);
	}
	if(iRet == 0){		// wrong address
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return -1;
	}

	wLen = 2 * GetAddressNumDataSizeForWord(paddressV->nType);

	//	デバイス名はMBCS
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, monbuf.szHost, HOST_ID_LEN, NULL, NULL);
#else
	strcpy( monbuf.szHost, szBuf );
#endif
	monbuf.nLen = (short)(wLen * lPoints);

	ReleaseMutex(ppvmMsg->hVal);

	///	読み出し要求送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +	CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_READ, FUNC_READREQ1,
						   ppvmMsg->ulSequence[nPC][nCM], HOST_ID_LEN+sizeof(short), (char*)&monbuf,
						   0, pprgGlobal->getvlinks(nPC),
						   PLACE_READ_SEND, nPC, lPoints);

	if(iRet != 1 ) {
		//	セマフォの開放
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return -1;
	}

	///	メッセージ送信時間をセットしておく
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						&ulNum, (char *)pVal, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_MEM_RECV, nPC);
	//	セマフォの開放
	ReleaseMutex(ppvmMsg->hRxTxCM);
	
	return (iRet==1)? 0:-1;
}

/**
 * タグデバイスの文字列情報を取得する関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 書込み用アドレス構造体 \n
 * @param _TCHAR _nIndex \n
 * 			O: 読出し値を返すバッファのポインタ \n
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @todo 1.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる(_nIndexの型をshort→long)
 */
short WINAPI GetTagDeviceString(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							  PADDRESS_NUM paddressV, long _nIndex, _TCHAR szBuf[STRING_MAX] )
{
	PPANEL_RUN_WINDOW pprwGlobal;
	pprwGlobal = pprgGlobal->getrunwindow();
	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);

	int iRet = 0;
	if( _nIndex > 0 ){
		PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex = pprgGlobal->getstruct2stringindex( nCM );
		if( procStruct2StringIndex == NULL ){
			return 0;
		}
		iRet = procStruct2StringIndex( &pudData,&paddressV->data.localdevDev, szBuf, _nIndex, 0 );
	} else {
		PNLLDSTRUCT2STRING procStruct2String = pprgGlobal->getstruct2string( nCM );
		if( procStruct2String == NULL ){
			return 0;
		}

		// インデックス無しの最初のアドレス文字列作成
		iRet = procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, 0 );
	}

	return iRet;
}
