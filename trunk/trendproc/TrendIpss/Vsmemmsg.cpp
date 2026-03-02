// ============================================================================
// @(h) VSMEMMSG.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用共有メモリアクセス関数群
//	

// 修正履歴: 2004/01/26 新規

/*
#include "nsbs.h"
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <dlogrun.h>

#include <aptComdef.h>
*/
#include "TrendCommonInclude.h"
#include "AptComDef.h"
static void TraceLog(PPANEL_RUN_GLOBAL pp, char *st)
{
	if( pp->getdebugmode() ){
		printf("%s\n",st);
	}
}

/**
 * 通信タスクと接続する関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @return int  1:正常接続した/0:接続に失敗した/-1:失敗したので終了
 * @see 
 * @note 
 * @todo 1. 2004.11.30 [NSv620]通信性能改善対応
*/
int WINAPI PNLConnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nCM >= 0);
	ASSERT(nPC >= 0);

	int iRet;
	ULONG ulRet;
	ULONG ulNum;
	ULONG ulMesIdRec;
	char acRet[10];
	PPANEL_VLK_MSG ppvmMsg;			//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	ppvmMsg = pprwGlobal->getpvmmsg();

	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 1 )
		return(1);							//	接続済み
	
	//	接続要求送信
	ppvmMsg->ulSequence[nPC][nCM] = (nPC + 1) * ( nCM + 1);
	
	/// todo 1. [NSV620]ﾃﾞｰﾀﾛｸﾞｻﾝﾌﾟﾘﾝｸﾞ周期を渡す
	long lInterval=PNLGetDatalogInterval(pprgGlobal);
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_CONNECT, FUNC_CONNECT, 
							ppvmMsg->ulSequence[nPC][nCM], 
							sizeof(lInterval), (char *)&lInterval,
							0, pprgGlobal->getvlinks(nPC), 
							PLACE_CNCT_SEND, nPC, 1);

	if ( iRet != 1 )
		return(iRet);
	
	//	接続要求受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						   &ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_CNCT_RECV1, nPC);
	if ( iRet != 1 && iRet != 2) {
		return(iRet);
	}
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec || ulRet != 0x0L) {		//	自分が送ったものでない
		return(-1);
	}
	ppvmMsg->bConnectCM[nPC][nCM] = 1;
	return(1);
}

/**
 * モニタ登録解除する関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nCM      I:CM番号（0固定）
 * @param int nPC      I:PC番号（0固定）
 * @return int  1:正常に解除した/0:解除に失敗した
 * @see 
 * @note 2005.09.30 [NSV6.27]CPROC接続解除処理にあわせるため追加
*/
int WINAPI PNLDisentmon(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nCM >= 0);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	char acRet[10];
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	// base windowのポインタをセット
	pprgGlobal = pprwGlobal->getrunglobal();
	// base windowのポインタをセット
	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	

	//	登録解除メッセージの送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONCLEAR,
			ppvmMsg->ulSequence[nPC][nCM], 0, NULL,
						   0, pprgGlobal->getvlinks(nPC), 
			PLACE_DMON_SEND, nPC, 0);
	if ( iRet != 1 )
		return(iRet);
	
	//	登録解除メッセージの受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						&ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_DMON_RECV1, nPC);
	if ( iRet != 1 && iRet != 2)
		return(iRet);
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
		return (-1);						//	自分が送ったものでない
	}
	return(1);
}



/**
 * 通信タスクと接続解除する関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @return int  1:正常接続解除した/0:接続解除に失敗した
 * @see 
 * @note 
 * @todo 1. 2005.03.10 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応:ﾃﾞｺｰﾄﾞ情報領域開放 
 * @todo 2. 2005.09.30 [NSV6.27]CPROC接続解除仕様にあわせる
*/
int WINAPI PNLDisconnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nCM >= 0);
	ASSERT(nPC >= 0);

	int iRet;
	ULONG ulRet;
	ULONG ulNum;
	ULONG ulMesIdRec;
	char acRet[10];
	PPANEL_VLK_MSG ppvmMsg;			//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	// base windowのポインタをセット
	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	//	モニタ登録解除
	if ( PNLDisentmon(pprwGlobal, nCM, nPC) != 1 ){
		return(0);
	}
	
	//	接続解除要求送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_CONNECT, FUNC_DISCONNECT, 
							ppvmMsg->ulSequence[nPC][nCM],
						   0L, NULL, 0L, pprgGlobal->getvlinks(nPC),
							PLACE_DCNCT_SEND, nPC, 0);
	if ( iRet != 1 )
		return(iRet);
	
	//	接続解除要求受信
	ulNum = 0;								//	受信データはない
	ulRet = 0;
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						&ulNum, acRet, pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_DCNCT_RECV1, nPC);
	if ( iRet != 1 && iRet != 2)
		return(iRet);
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ) {
		return (-1);						//	自分が送ったものでない
	}
	if ( ulRet != 0x0L ) {
		return(-1);
	}
	ppvmMsg->bConnectCM[nPC][nCM] = 0;
	
	/// todo 1. [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
	PNLFreePlcAreaList(pprgGlobal);
	
	return(1);
}



/**
 * 通信タスクに対してモニタ値の取得要求を行う関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @return int  1:正常に取得した/0:取得に失敗した/-1:失敗したので終了
 * @see 
 * @note 
*/
int WINAPI PNLRequestMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	int nCM;
	PPANEL_RUN_GLOBAL pprgGlobal;
	WORD wSend[2];
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	// base windowのポインタをセット
	ppvmMsg = pprwGlobal->getpvmmsg();

	if ( pprwGlobal->getonerrormes() == 1 )		//	メッセージエラー中はだめ
		return(1);
	
	if ( pprgGlobal->getonerror() == 1 )		//	共有メモリエラー中はだめ
		return(1);
	
	nCM = 0;
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	short nWcnt,nTotal;
	nTotal = pprwGlobal->getlocaldevnum(nCM);
	if ( nTotal == 0 )
		return(1);							//	通信デバイスが無い

	//	セマフォの取得
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他

	//	モニタ値の要求を送信
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +
										CM_MAX * MAX_NETPC;
	wSend[0] = 0;							//	要求先頭
	wSend[1] = ppvmMsg->wLocal[nPC][nCM];	//	要求個数
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_MONITOR, FUNC_MONREQ,
			ppvmMsg->ulSequence[nPC][nCM], sizeof(wSend), (char *)wSend,
						   0, pprgGlobal->getvlinks(nPC), 
			PLACE_READ_SEND, nPC, wSend[1]);

	ReleaseMutex(ppvmMsg->hRxTxCM);

	if ( iRet != 1 )
		return(iRet);
	
	return(1);
}



/**
 * 通信タスクに対してモニタ値の取得結果を受信する関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @return int  2:受信データなし/1:正常に取得した/0:取得に失敗した/-1:失敗したので終了
 * @see 
 * @note 
*/
int WINAPI PNLReceiveMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(nPC >= 0);

	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	int iRet;
	int nCM;
	ULONG ulNum;
	ULONG ulRet;
	ULONG ulMesIdRec;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;
	int i;
	char *p;
	WORD wSize;
	__TIMESTMP__ tsNow;
#ifdef	_LINUX
	unsigned long ulCalc;
#else //_OS9000
	SYSTEMTIME stNow;
	unsigned __int64 ulCalc;
#endif//_OS9000
	
	pprgGlobal = pprwGlobal->getrunglobal();
	ppvmMsg = pprwGlobal->getpvmmsg();
	
	if ( pprwGlobal->getonerrormes() == 1 )		//	メッセージエラー中はだめ
		return(1);
	
	if ( pprgGlobal->getonerror() == 1 )		//	共有メモリエラー中はだめ
		return(1);
	
	nCM = 0;
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
		return(1);							//	接続しない
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
		return(1);							//	接続していない
	
	short nWcnt,nTotal;
	nTotal = pprwGlobal->getlocaldevnum(nCM);
	if ( nTotal == 0 )
		return(1);							//	通信デバイスが無い

	//	セマフォの取得
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);//	通信バッファ使用排他
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);	//	データバッファ使用排他
	
	//	モニタ要求の結果を受信
	ulNum = ppvmMsg->ulRcvSize[nPC][nCM];	//	受信データは送信時計算した値
	ulRet = 0;
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, 
						&ulNum, ppvmMsg->acRxTxCM,pprgGlobal->getmessagetranstime(),
						   pprgGlobal->getvlinks(nPC),
						PLACE_READ_RECV1, nPC);
	if ( iRet == -1 || iRet == 2)
	{
		//	エラー終了
		//	セマフォの開放
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(iRet);
	}
	else if ( iRet == 0 )
	{
		//	受信データが来ていない
		//	受信タイムアウトをチェック
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		
		return(2);
	}
		
	if ( ppvmMsg->ulSequence[nPC][nCM] != ulMesIdRec ){
		return(2);						//	自分が送ったものでない
	}
	if ( ulRet != 0x0L )
	{
		//	セマフォの開放
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(-1);
	}
	
	//	受信データの解析
	//	セマフォの取得
	prmVal = ppvmMsg->prmVal[nPC][nCM];
	p = (char *)ppvmMsg->acRxTxCM;
	if(prmVal != NULL){		// 00.9.12 K.Konomi Null checkを追加 popup close処理でNULLになっている事がある
		for ( i = 0 ; i < (int)ppvmMsg->wLocal[nPC][nCM] ; i++, prmVal++ )
		{
			char buf[8] = {p[0], p[1], 0, 0, 0, 0, 0, 0};
			switch( prmVal->nType ){
			case TYPE_ULONG:
			case TYPE_LONG:
			case TYPE_FLOAT:
				buf[2] = p[3];
				buf[3] = p[4];
				prmVal->nValid = (WORD)(p[2] & p[5]);
				wSize = sizeof(LONG);
				p += 6;
				break;
			case TYPE_LINT:
			case TYPE_ULINT:
			case TYPE_DOUBLE:
				buf[2] = p[3];
				buf[3] = p[4];
				buf[4] = p[6];
				buf[5] = p[7];
				buf[6] = p[9];
				buf[7] = p[10];
				prmVal->nValid = (WORD)(p[2] & p[5] & p[8] & p[11]);
				wSize = sizeof(double);
				p += 12;
				break;
			default:
				prmVal->nValid = (WORD)p[2];
				wSize = sizeof(WORD);
				p += 3;
			}
			//	dataはunionなので型に関係なくwDataに転送する
			memcpy(&prmVal->dataRx.wData, buf, wSize);
			if(prmVal->nSend==1){
				prmVal->nSend = 0;			// 送信したデータがちゃんと読めた
			}
		}
	}
	//	セマフォの開放
	ReleaseMutex(ppvmMsg->hVal);
	ReleaseMutex(ppvmMsg->hRxTxCM);
	
	return(1);
}

/**
 * 通信処理へメッセージの送信を行う関数です \n
 * 通信処理へ処理CMND、FUNCおよびデータを送信し、各要求処理を実行させる。
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I: RUN用Window毎Global構造体ポインタ
 * @param ULONG ulCM \n
 *         I: CM番号（NS０固定）
 * @param ULONG ulCg \n
 *         I: 要求CMND
 * @param ULONG ulFunc \n
 *         I: 要求FUNC
 * @param ULONG ulSeq \n
 *         I: シーケンス番号（送受信で一意に管理するための番号として使用する）
 * @param ULONG ulSize \n
 *         I: メッセージ送信サイズ
 * @param PCHAR pcData \n
 *         I: メッセージ送信データのポインタ
 * @param ULONG ulTime \n
 *         I: 送信フラグ（NS未使用）
 * @param HANDLE hVlk \n
 *         I: Vlinkオープンハンドル
 * @param int nPlace \n
 *         I: 呼び出し場所（NS未使用）
 * @param int nPC \n
 *         I: PC番号（０=自PC 現状０のみサポート）
 *
 * @return short 1:成功／0:未受信／-1:失敗したので終了
 *
 * @see PNLConnectCM(),PNLDisconnectCM(),PNLEntmon(),PNLDisentmon(),PNLRequestMon(),PNLReceiveMon()
 * @see PNLReceiveMonSmem(),PNLWriteSendMsg(),IPSSSendFinsCmd()
 * @note ﾃﾞｰﾀﾛｸﾞﾀｽｸからの送信ﾌﾗｸﾞは、常にDLOG_MON_ADD_NO(100)とする
 *
 */
int WINAPI PNLVLA_SendMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG ulCg, 
		ULONG ulFunc, ULONG ulSeq, ULONG ulSize, PCHAR pcData,
		ULONG ulTime, HANDLE hVlk, int nPlace, int nPC, ULONG ulCmdNum)
{
	ASSERT(pprwGlobal != NULL);

	ULONG rc;
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	PANEL_USER_DLL pudData;		/* 関数の途中で変数を取らないようにする 2000.12.07 */
	ULONG ulCMID=0;

	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	rc = VLA_ExSendMsg(&pudData, ulCMID, ulCg, ulFunc, ulSeq, ulSize, 
									pcData, 1, ulCmdNum);
	if( rc != 0 ) {
		return(-1);
	}
	return(1);
}


/**
 * 通信タスクに対してメッセージの受信をする関数です。\n
 * 
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I:PPANEL_RUN_WINDOW Global構造体のポインタ
 * @param int nPC \n
 *         I:PC番号（0固定）
 * @return int  1:正常に取得した/0:取得に失敗した/-1:失敗したので終了
 * @see 
 * @note ﾃﾞｰﾀﾛｸﾞﾀｽｸからの送信ﾌﾗｸﾞは、常にDLOG_MON_ADD_NO(100)とする
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
int WINAPI PNLVLA_RecvMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG *pulRet, 
		ULONG *pulSeq, ULONG *pulSize, PCHAR pcData, ULONG ulTime, 
		HANDLE hVlk, int nPlace, int nPC)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(pulSeq != NULL);
	
	ULONG rc;
	int i;
	PPANEL_RUN_GLOBAL pprgGlobal;
	ULONG ulCMID=0;				/// 0固定(ReadCmem,Finsﾏｸﾛではない)
	PNLLDRECVMSG procRecvMsg;
	PANEL_USER_DLL pudData;		/* 関数の途中で変数を取らないようにする 2000.12.07 */
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	/// SPU対応処理により受信するコマンドを指定する
	switch ( nPlace ) {
	case PLACE_FINS_RECV:		/// FINSマクロの受信時
		ulCMID=CMD_SENDRECV;
		break;
	case PLACE_MEM_RECV:		/// ReadCmemマクロの受信時
		ulCMID=CMD_READ;
		break;
	default:					/// その他受信時
		break;
	}
		
	rc = VLA_ExRecvMsg(&pudData, ulCMID, pulRet, pulSeq, pulSize, pcData, 1);
	if ( rc )		//	通信エラー
	{
		return(-1);
	}
	return(1);
}
