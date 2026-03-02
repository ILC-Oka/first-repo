/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stddef.h>
#include <stdlib.h>
//#include <sysglob.h>
#include <sys/types.h>
#include <time.h>	/*CLOCKS_PER_SEC*/
#include <string.h>

#include <finsgw.h>
#include <FgwConfig.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>

#include "NspCommon.h"
#include "HlkCommon.h"
#include "errmsg.h"

extern DWORD getTicks(void);
extern int rut_recvT(int usec);

extern pUnitLocalInfo	ld;		/* ユニット情報 */
extern pUnitSharedInfo	sd;

static BOOL GetCurrentNodeInfo();
static DWORD FinsOwnCommand( pFinsMsg pComFins, pFinsMsg pResFins );
static DWORD FinsReceiver(pFinsMsg RecvFins, DWORD dwTimeOut);

/****************************************************************************
 *	自宛て(0501:コントローラ情報の読出し)
 *------------------------------------------------------------
 *	戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0501固定)
 ****************************************************************************/
EXPORT DWORD ControllerInfo(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins
)
{
	DWORD dwDataSize = (DWORD)pComFins->dataSize;	/* コマンド長 */
	pFinsPduControllerInfoResponse response =
					 (pFinsPduControllerInfoResponse)pResFins->data;/* コントローラ情報読出しレスポンスバッファ	*/
	pFinsPduControllerInfoCommand command =
					 (pFinsPduControllerInfoCommand)pComFins->data;	/* コントローラ情報読出しコマンドバッファ	*/

	/* コマンド長の確認 */
	if( dwDataSize != sizeof( tFinsPduCommandCode ) ) {	/* 2Byte以外 */
		pResFins->dataSize = FgwMsgManip_makeResponse(
				pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001 */
		return cEVENT_OWN_COMMAND_0501;
	}

	/* MRC, SRCの格納 */
	response->responseCode.command.MRC = command->commandCode.MRC;
	response->responseCode.command.SRC = command->commandCode.SRC;

	/* 終了コードの格納 */
	response->responseCode.MRES = MRES_OK;
	response->responseCode.SRES = SRES_OK;

	/* 型式、バージョンのコピー */
	memcpy( response->machineInfo.szMachineType, cMODELNAME, sizeof( response->machineInfo.szMachineType ) );
	memcpy( response->machineInfo.szMachineVersion, cVERSIONNAME, sizeof( response->machineInfo.szMachineVersion ) );

	/* データ長の格納 */
	pResFins->dataSize = sizeof( tFinsPduControllerInfoResponse );

	return cEVENT_OWN_COMMAND_0501; /* ControllerInfo処理完了 */
}

/****************************************************************************
 *	自宛て(0801:エコーバックテスト)
 *------------------------------------------------------------
 *	戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0801固定)
 ****************************************************************************/
EXPORT DWORD EchoBack(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins
	)
{
	tFinsPduEchoBackCommand		command;  			/* エコーバックテストコマンドバッファ	*/
	tFinsPduEchoBackResponse	response;			/* エコーバックテストレスポンスバッファ	*/
	DWORD dwDataSize = (DWORD)pComFins->dataSize;	/* コマンド長 */
	BYTE data[FINS_ECHOBACK_MAX];					/* エコーバックテストデータ */
	int nTestDataSize;								/* テストデータ長 */

	/* コマンド長の確認 */
	if( dwDataSize > FINS_ECHOBACK_MAX ) {	/* 2044Byte越える */
		pResFins->dataSize = FgwMsgManip_makeResponse(
				pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001 */
		return cEVENT_OWN_COMMAND_0801;
	}
	if( dwDataSize <= sizeof( tFinsPduCommandCode ) ) {	/* 2Byte未満 */
		pResFins->dataSize = FgwMsgManip_makeResponse(
				pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002 */
		return cEVENT_OWN_COMMAND_0801;
	}

	/* FINSコマンドのデータ保持 */
	memcpy( &command, pComFins->data, sizeof( tFinsPduCommandCode ) );	/* MRC, SRC */
	nTestDataSize = dwDataSize - sizeof( tFinsPduCommandCode );
	memcpy( data, &pComFins->data[2], nTestDataSize );					/* エコーバックデータ */

	/* MRC, SRCの格納 */
	response.responseCode.command.MRC = command.commandCode.MRC;
	response.responseCode.command.SRC = command.commandCode.SRC;

	/* 終了コードの格納 */
	response.responseCode.MRES = MRES_OK;
	response.responseCode.SRES = SRES_OK;

	/* データ長の格納 */
	pResFins->dataSize = nTestDataSize + sizeof( tFinsPduResponseCode );

	/* FINSレスポンスの格納 */
	memcpy( pResFins->data, &response, pResFins->dataSize );
	memcpy( &pResFins->data[4], data, nTestDataSize );

	return cEVENT_OWN_COMMAND_0801;		/* EchoBack処理完了 */
}

/*************************************************************
 *	送受信用データ領域(一時記憶エリア)のクリア
 **************************************************************/
EXPORT void ClearConvertBuffer(	int nArea	)
{
	if ( nArea & cFINSCOMMAND_BACKUP ){		memset( (char*)&(ComResBuf.finsCommand), 0, sizeof( tFinsMsg ) );	}
	if ( nArea & cFINSRESPONSE_BACKUP ){	memset( (char*)&(ComResBuf.finsResponse), 0, sizeof( tFinsMsg ) );	}
	if ( nArea & cSERIALCOMMAND_BACKUP ){	memset( (char*)&(ComResBuf.serialCommand), 0, sizeof( tHlkMsg ) );	}
	if ( nArea & cSERIALRESPONSE_BACKUP ){	memset( (char*)&(ComResBuf.serialResponse), 0, sizeof( tHlkMsg ) );	}
	if ( nArea & cNODEP_BACKUP ){
		if ( ComResBuf.nodep ) {
			ComResBuf.nodep = 0;
		}
	}
}

/*************************************************************
 *	Finsコマンドデータ領域(一時記憶エリア)の設定
 **************************************************************/
static void SetFinsCommand(	pFinsMsg	pComFins	)
{
	memcpy( &(ComResBuf.finsCommand), pComFins, sizeof( tFinsMsg ) );
}

/*************************************************************
 *	送信中フラグの設定
 **************************************************************/
EXPORT void SetDuringSend(
	BOOL flag			/* TRUE:送信中 FALSE:送信中でない */
	)
{
	sd->trans = flag;
}

/*************************************************************
 *	送信中フラグの取得
 **************************************************************/
EXPORT BOOL GetDuringSend(void)
{
	/* TRUE:送信中   FALSE:送信中でない */
	return sd->trans;
}

/****************************************************************************
 *	Appからのコマンド受信
 ****************************************************************************/
EXPORT DWORD RecvCommandFromApp(void)
{
	tFinsMsg	RecvFins;		/* 受信バッファ			*/
	DWORD		dwEvent;		/* イベント変数(受信した際のイベント)	*/

	for (;;) {
		/* メッセージ格納エリアの初期化 */
		memset( &RecvFins, 0, sizeof( tFinsMsg ) );

		/* Appからのコマンド要求を期待 */
		dwEvent = FinsReceiver( &RecvFins, INFINITE );
		switch ( dwEvent ) {
		case cEVENT_OWN_COMMAND:	/* 自宛てコマンド */
			/* 自宛てコマンド処理 */
			{
				tFinsMsg	SendFins;		/* 送信バッファ			*/
				memset( &SendFins, 0, sizeof( tFinsMsg ) );
				dwEvent = FinsOwnCommand( &RecvFins, &SendFins );
			}
			break;

		case cEVENT_OTHER_COMMAND:	/* 他宛てコマンド */
			/* レスポンス生成時に使用するためコマンドを待避	*/
			ClearConvertBuffer( cALL_BACKUP );
			SetFinsCommand( &RecvFins );

			/* 送信先のノード情報取得 */
			if ( GetCurrentNodeInfo() == TRUE ) {
				/* リトライ回数の初期化 */
				sd->retryCnt = 0;
				/* 送信中とする */
				SetDuringSend( TRUE );
				/* 外部へのコマンド発行時のTicksを格納 */
				sd->startTicks = getTicks();
				return	dwEvent;	/* 次の状態遷移(Fins → Serial変換)へ */
			}

			/* レスポンス必要 / 不必要確認 */
			if ( mIsNeedResponse( &(RecvFins.head) ) == TRUE ){
				tFinsMsg	SendFins;		/* 送信バッファ			*/
				memset( &SendFins, 0, sizeof( tFinsMsg ) );
				/* 相手ノードネットワーク未加入レスポンス生成 */	/* 0x0201 */
				MakeResponseHeader( &RecvFins, &SendFins, mMakeFinishCode( MRES_OTHER_ERR, SRES_YOU_NOT_ADD ) );
				/* Fins送信 */
				Fins_sendData( sd->hFinsReceiver, &(SendFins.head), SendFins.data, SendFins.dataSize );
				/* (※)Appへのエラーレスポンス送信エラーの場合、Appからの受信待ちとする */
			}
			break;

		case cEVENT_RECV_SIGNAL:	/* シグナル発生 */
			return	dwEvent;

		default:					/* その他は、無処理 */
			break;
		}
	}
}

/****************************************************************************
 *	Appへレスポンス送信
 ****************************************************************************/
EXPORT int SendResponseToApp(void)
{
	int			nRet = 0;

	/* レスポンス必要 / 不必要確認 */
	if ( mIsNeedResponse( &(ComResBuf.finsCommand.head) ) == TRUE ){
		/* Finsレスポンスの送信 */
		nRet = Fins_sendData( sd->hFinsReceiver, &(ComResBuf.finsResponse.head), ComResBuf.finsResponse.data, ComResBuf.finsResponse.dataSize );
		if ( nRet != ComResBuf.finsResponse.dataSize ){
			nRet = -1;	/* 送信サイズが一致しない場合、エラーとする */
		}
	}

	/* 一時待避用バッファのクリア */
	ClearConvertBuffer( cALL_BACKUP );

	/* 送信中解除 */
	SetDuringSend( FALSE );
	return nRet;
}

/****************************************************************************
 *	FINS受信(Finsを受信し、その内容を返す)
 * 戻り値 : cEVENT_OWN_COMMAND    : 自宛てコマンド受信
 *          cEVENT_OWN_RESPONSE   : 自宛てレスポンス受信
 *          cEVENT_OTHER_COMMAND  : 他宛てコマンド受信
 *          cEVENT_OTHER_RESPONSE : 他宛てレスポンス受信
 *          cEVENT_OTHER_RESPONSE : 他宛てレスポンス受信
 *          cEVENT_RECV_TIMEOUT   : タイムアウト受信
 *          cEVENT_RECV_SIGNAL    : シグナル受信
 ****************************************************************************/
static DWORD FinsReceiver(
	pFinsMsg	pRecvFins,
	DWORD		dwTimeOut
	)
{
	DWORD		dwEvent = 0;
	BOOL		bOwn = FALSE;
	BOOL		bCommand = FALSE;

	pRecvFins->dataSize = Fins_receiveData(	sd->hFinsReceiver, &(pRecvFins->head), pRecvFins->data, sizeof(pRecvFins->data), dwTimeOut );
	DBG_PRINT2("FinsReceiver: len=%d\n", pRecvFins->dataSize);
	/* シグナル発生確認 */
	if(sd->signalOccurred == TRUE){
		dwEvent = cEVENT_RECV_SIGNAL;
		sd->signalOccurred = FALSE;
	} else {
		if ( pRecvFins->dataSize > 0 ){
			switch ( pRecvFins->head.gwPci.usProtoType ) {
			case C_PROTOCOL_FINS:
				bOwn = Fins_IsOwnMessage( sd->hFinsReceiver, &(pRecvFins->head) );
				bCommand = mIsFinsCommand( &(pRecvFins->head) );
				if (( bOwn == TRUE ) && ( bCommand == TRUE))	dwEvent = cEVENT_OWN_COMMAND;
				if (( bOwn == TRUE ) && ( bCommand == FALSE))	dwEvent = cEVENT_OWN_RESPONSE;
				if (( bOwn == FALSE ) && ( bCommand == TRUE))	dwEvent = cEVENT_OTHER_COMMAND;
				if (( bOwn == FALSE ) && ( bCommand == FALSE))	dwEvent = cEVENT_OTHER_RESPONSE;
				break;
			default:
				break;
			}
		} else {
			/* タイムアウト発生 */
			dwEvent = cEVENT_RECV_TIMEOUT;
		}
	}
	return dwEvent;
}

/****************************************************************************
 *	自宛てコマンド受信処理
 * 戻り値 : TRUE  : 送信必要(自宛てコマンド)
 *          FALSE : 送信不要(自宛てレスポンス)
 ****************************************************************************/
static DWORD FinsOwnCommand(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins
)
{
	DWORD	dwEvent = 0;		/* 完了処理内容 */
	BOOL	bNeedResponse = FALSE;

	/* レスポンス必要 / 不必要確認 */
	bNeedResponse = mIsNeedResponse( &(pComFins->head) );

	switch ( mMakeCommandCode( pComFins->data[0], pComFins->data[1] ) ) {
	case 0x0501:	/* Appからの受信:機種情報 */
		dwEvent = ControllerInfo(pComFins, pResFins);
		break;
	case 0x0801:	/* Appからの受信：エコーバック */
		dwEvent = EchoBack(pComFins, pResFins);
		break;
	default:
		pResFins->dataSize = FgwMsgManip_makeResponse( pComFins->data, pResFins->data, MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
		break;
	}

	if ( bNeedResponse == TRUE ) {
		/* レスポンス生成 */
		FinsHead_composeResponse( &(pComFins->head), &(pComFins->head) );
		memcpy( &(pResFins->head), &(pComFins->head), sizeof(FINSHEAD) );
		if ( pResFins->head.finsPci.SA1 == C_FINS_PCI_DA1_BROADCAST ) {
			pResFins->head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
		}
		/* FINS送信 */
		Fins_sendData( sd->hFinsReceiver, &(pResFins->head), pResFins->data, pResFins->dataSize );
		/* (※)Appへの正常レスポンス(0501,0801)送信エラーの場合、現在の処理を継続する */
	}

	return dwEvent;
}

/****************************************************************************
 *	RUTへの送信データ書込関数
 *  (※)msg → frame[index]へ格納する。
 ****************************************************************************/
EXPORT void WriteSendSerialData(void)
{
	DWORD	dwIndex    = ComResBuf.serialCommand.frameCount;	/* 現在格納されているフレーム数の取得 */
	DWORD	dwTotalLen = ComResBuf.serialCommand.msgLen;		/* 送信コマンド長の取得(ターミネータまで含む) */

	/* 送信コマンド長の格納 */
	ComResBuf.serialCommand.frameLen[dwIndex] = dwTotalLen;

	/* 送信コマンドの格納 */
	memcpy( ComResBuf.serialCommand.frame[dwIndex], ComResBuf.serialCommand.msg, dwTotalLen);

	/* 送信コマンド数のインクリメント */
	dwIndex++;
	ComResBuf.serialCommand.frameCount = dwIndex;

	/* メッセージバッファのクリア */
	memset( ComResBuf.serialCommand.msg, 0, ComResBuf.serialCommand.msgLen );
	ComResBuf.serialCommand.msgLen = 0;
}

/****************************************************************************/
/*	RUTからの受信データ書込関数												*/
/****************************************************************************/
EXPORT void WriteRecvSerialData(
	BYTE*			recvData,
	size_t			size
	)
{
	DWORD	dwIndex;

	/* 現在格納されているメッセージ長の取得 */
	dwIndex = ComResBuf.serialResponse.msgLen;

	/* 現在格納されているメッセージの直後に受信データを連結 */
	memcpy( &ComResBuf.serialResponse.msg[dwIndex], recvData, size );

	/* メッセージバッファデータ長の更新 */
	DBG_PRINT3("Recv:%d+%d=", dwIndex, size);
	dwIndex += size;
	ComResBuf.serialResponse.msgLen = dwIndex;
	DBG_PRINT2("%d\n", dwIndex);
}

/*************************************************************
 *	ノード情報の取得(SYSWAY/SYSWAY-CVのみ使用する)
 **************************************************************/
static BOOL GetCurrentNodeInfo(void)
{
	NODEID	nodeId;		/* 送信先ノードアドレス */
	LPFINSHEAD	pHead;	/* FINSヘッダ */
	BYTE	byCnt;
	int		i = 0;
	BOOL	bRet = FALSE;
	pNodeInfo nodep = (pNodeInfo)&(sd->NodeInfo[0]);

	/* 送信先ノードアドレスの格納(中継の場合、中継ノードアドレスを取得) */
	pHead = &ComResBuf.finsCommand.head;
	nodeId = mTestProperty(pHead->gwPci, C_PROPERTY_TO_OTHER_NET)? pHead->gwPci.u.relay.byNodeAddr : pHead->finsPci.DA1;

//	DBG_PRINT4("NodeInf:tst=%d,rem=%d,nod=%d\n", mTestProperty(pHead->gwPci, C_PROPERTY_TO_OTHER_NET)
//					, pHead->gwPci.u.relay.byNodeAddr
//					, pHead->finsPci.DA1);

	for ( byCnt = 0; byCnt < sd->nodeNum; byCnt++, nodep++ ) {
		if ( nodep->finsNode == nodeId ) {
			ComResBuf.nodep = nodep;
			bRet = TRUE;
			if( ++i > 1 ){
				_FgwLogRepo2( LOG_WARNING, WarnNodeDuplicate, ld->cUnitProcName, nodep->finsNode );
			}
		}
	}
	DBG_PRINT2("NodeInf:=%d\n", bRet );
	return ( bRet );
}

/****************************************************************************
 *	レスポンス生成
 ****************************************************************************/
EXPORT void MakeResponseHeader(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins,
	DWORD dwEndCode
	)
{
	if ( dwEndCode ) {
		/* 異常レスポンス生成 */
		pResFins->data[0] = pComFins->data[0];	/* MRC */
		pResFins->data[1] = pComFins->data[1];	/* SRC */
		/* データ長を格納 */
		pResFins->dataSize = FgwMsgManip_makeResponse2( pResFins->data, pResFins->data, dwEndCode);
		/* 中継異常時の処理 */
		if ( MRES_BIT_RELAYERROR & HIWORD(dwEndCode) ){
			pResFins->data[4] = sd->MyAddr.byNetAddr;
			pResFins->data[5] = sd->MyAddr.byNodeAddr;
			pResFins->dataSize += 2;
		}
	}

	FinsHead_composeResponse( &(pComFins->head), &(pComFins->head) );
	memcpy( &(pResFins->head), &(pComFins->head), sizeof( FINSHEAD ));
	if ( mIsBroadcast( &pResFins->head )) {
		pResFins->head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
	}
}

