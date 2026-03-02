/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stddef.h>
#include <stdlib.h>
//#include <sysglob.h>
#include <sys/types.h>
#include <time.h>	/*CLOCKS_PER_SEC*/
#include <sys/time.h>	/*gettimeofday()*/

#include <finsgw.h>
#include <FgwConfig.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>
#include <mlkque.h>
#include <MlkUnit.h>
#include <MlkCommon.h>
#include <EvtMem.h>

#include "NspCommon.h"
#include "errmsg.h"

#include	<MlkParsing.h>
#include	<MLKEMIF.h>

/****************************************/
/*	デファイン定義						*/
/****************************************/
#define	CONNECTION_REQ_RETRY_NUM	(5)	/* 接続要求再試行回数	*/
#define	CONNECTION_RES_RETRY_NUM	(5)	/* 接続応答再試行回数	*/

#define	MSGNUMFROMRUN		(64)					/* RUNからのメッセージ最大個数	*/
#define	MSGNUMFROMRUT		(64)					/* RUTからのメッセージ最大個数	*/
#define	MSGNUMTORUT			(64)					/* RUTへのメッセージ最大個数	*/
#define	MSGLENFROMRUN		(1024)					/* RUNからのメッセージ最大長 	*/
#define	MSGLENFROMRUT		(1024)					/* RUTからのメッセージ最大長 	*/
#define	MSGLENTORUT			(1024)					/* RUTへのメッセージ最大長 		*/

#ifdef NB_V1
#define	IsReconnectionRequest(msg)			(((msg)[0]==0x32)&&((msg)[1]==0x25)&&((msg)[18]==0x00)&&((msg)[19]==0x00)&&((msg)[20]==0x00)&&((msg)[21]==0x06))
#endif
#define	IsControllerInfo(msg)				(((msg)[0]==0x05)&&((msg)[1]==0x01))


#ifdef NB_V1 //暫定
// ld. を ld-> に変更
// sd. を sd-> に変更
//
extern tUnitLocalInfo				gUnitLocalData;						/* 共有メモリを保有する			*/
extern pUnitLocalInfo				gUnitLocalInfo;
#else
extern tUnitLocalInfo	ld;		/* ユニット情報 */
extern tUnitSharedInfo	sd;
#endif

extern	void*	memcpy( void*, const void*, unsigned int);
extern	void*	memset( void*, int, unsigned int);
extern	int		memcmp( const void*, const void*, unsigned int);

extern	char*	rut_rbuf(void);
extern	int 	rut_send(char* ptr, int len);
extern	int 	rut_recv(void);
extern	int		rut_rlen(void);
extern	void	rut_rFlush(void);

extern	int		Mlk_Que_RUN_storeFrame(tQueHnd Que, unsigned char *pData, int nLen);

/*  */
#ifdef NB_V1
extern tQueHnd	hQue_FromRUN ;						/* RUNからの電文を格納するバッファ */
extern tQueHnd	hQue_FromRUT ;						/* RUTからの電文を格納するバッファ */
extern tQueHnd	hQue_ToRUT ;						/* RUTへ送る電文を格納するバッファ */
#else
tQueHnd						hQue_FromRUN ;			/* RUNからの電文を格納するバッファ */
tQueHnd						hQue_FromRUT ;			/* RUTからの電文を格納するバッファ */
tQueHnd						hQue_ToRUT ;			/* RUTへ送る電文を格納するバッファ */
#endif

DWORD getTicks(void)
{
	DWORD	ticks;
	struct timeval now;
	gettimeofday(&now, NULL);

	now.tv_sec &= 0xFFFF;
	now.tv_usec /= 1000;

	ticks = (now.tv_sec * 1000) + now.tv_usec;

	return	ticks;
}

#ifdef NB_V1 //暫定
#else

/****************************************************************************/
/*モジュール名称: InitialMemory												*/
/*モジュール説明: 各種メモリの準備											*/
/*呼 出 し 形 式: D_AMtrCmn(prtupdt, gdata, amtrinfo, amtrdisp)				*/
/*--------------------------------------------------------------------------*/
/*引		  数: 無し														*/
/*リ タ ー ン 値: BOOL		TRUE		 			正常終了				*/
/*				: 			FALSE					待ち発生				*/
/*機		  能: MLKで使用されるメモリを準備する							*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: ・送受信に使う領域をシェアードに確保する					*/
/*				: ・以下のキューを確保する									*/
/*				:     ・RUNからの電文を格納するキュー						*/
/*				:     ・RUTからの電文を格納するキュー						*/
/*				:     ・RUTに送出する電文を一時格納するキュー				*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数:															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC  小野   :02/05/22:新規作成							*/
/****************************************************************************/
EXPORT BOOL allocMlkQueue( void )
{
	/* RUNからの電文を格納するバッファ */
	hQue_FromRUN = Mlk_Que_RUN_createBuffer(MSGLENFROMRUN, MSGNUMFROMRUN) ;
	if ( hQue_FromRUN < 0 ){		/* バッファ確保失敗	*/
		ERR_LOGP(("MEMLINK: err: MSGLENFROMRUN\n"));
		return ( FALSE ) ;
	}

	/* RUTからの電文を格納するバッファ */
	hQue_FromRUT = Mlk_Que_RUN_createBuffer(MSGLENFROMRUT, MSGNUMFROMRUT) ;
	if ( hQue_FromRUT < 0 ){		/* バッファ確保失敗	*/
		ERR_LOGP(("MEMLINK: err: MSGLENFROMRUT\n"));
		return ( FALSE ) ;
	}

	/* RUTへの電文を格納するバッファ */
	hQue_ToRUT = Mlk_Que_RUN_createBuffer(MSGLENTORUT, MSGNUMTORUT) ;
	if ( hQue_ToRUT < 0 ){		/* バッファ確保失敗	*/
		ERR_LOGP(("MEMLINK: err: MSGLENTORUT\n"));
		return ( FALSE ) ;
	}

	/* PTメモリを確保する */
	if ( !Mlk_EmIf_Init() ){
		ERR_LOGP(("MEMLINK: err: Mlk_EmIf_Init\n"));
		return ( FALSE ) ;
	}

	return( TRUE );
}

/* 電文格納用バッファの開放 */
EXPORT void removeMlkQueue(void)
{
	Mlk_Que_RUN_deleteBuffer(hQue_FromRUN) ;
	Mlk_Que_RUN_deleteBuffer(hQue_FromRUT) ;
	Mlk_Que_RUN_deleteBuffer(hQue_ToRUT) ;
}
#endif

/****************************************************************************/
/*モジュール名称: Mlk_send3225												*/
/*モジュール説明: 3225コマンド送信											*/
/*呼 出 し 形 式: #include	<NspCommon.h>									*/
/*				  BOOL Mlk_send3225(BYTE *pMsg, DWORD Len) ;				*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE	*pMsg	  送出する電文(メモリリンクコマンド)		*/
/*				  DWORD Len 	  その電文長さ								*/
/*リ タ ー ン 値: BOOL	  TRUE		正常終了								*/
/*						  FALSE 	失敗									*/
/*機		  能: 3225コマンドを送信する									*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) メモリリンクコマンドを3225の書式に格納する。			*/
/*				  (2) FINSヘッダを作成する									*/
/*				  (3) 作成されたヘッダに自アドレスも格納する				*/
/*				  (4) FinsGWのAPIを使ってRUTに作成された電文を送出する		*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC 小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*	*A*	 :		: OSK 大貫	  :02/06/05:送信元アドレス変更					*/
/****************************************************************************/
BOOL	Mlk_send3225(BYTE *pMsg, DWORD Len)
{
	//TODO これがRUTを内蔵したことによる変化なのかどうか確認
	return	rut_send( (char*)pMsg, Len );
}

#ifdef NB_V1
/*************************************************************
 *	送受信用データ領域(一時記憶エリア)のクリア
 **************************************************************/
void ClearConvertBuffer(
	pConvertBuffer pConvBuf,
	int nArea
	)
{
	if ( nArea & cFINSCOMMAND_BACKUP )	 	memset( (char*)&(pConvBuf->finsCommand), 0, sizeof( tFinsMsg ) );
	if ( nArea & cFINSRESPONSE_BACKUP ) 	memset( (char*)&(pConvBuf->finsResponse), 0, sizeof( tFinsMsg ) );
	if ( nArea & cSERIALCOMMAND_BACKUP )	memset( (char*)&(pConvBuf->serialCommand), 0, sizeof( tMlkMsg ) );
	if ( nArea & cSERIALRESPONSE_BACKUP )	memset( (char*)&(pConvBuf->serialResponse), 0, sizeof( tMlkMsg ) );
	if ( nArea & cNODEP_BACKUP ){
		if ( pConvBuf->nodep ) {
			pConvBuf->nodep = 0;
		}
	}
}

#endif


#ifndef NB_V1

/****************************************************************************
 *	自宛て(0501:コントローラ情報の読出し)
 *------------------------------------------------------------
 *	戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0501固定)
 ****************************************************************************/
DWORD ControllerInfo(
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
		return ( cEVENT_OWN_COMMAND_0501 );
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

	return ( cEVENT_OWN_COMMAND_0501 ); /* ControllerInfo処理完了 */
}
#endif

/****************************************************************************
 *	FINS受信(Finsを受信し、その内容を返す)
 * 戻り値 : cEVENT_OWN_COMMAND	  : 自宛てコマンド受信
 *			cEVENT_OWN_RESPONSE   : 自宛てレスポンス受信
 *			cEVENT_OTHER_COMMAND  : 他宛てコマンド受信
 *			cEVENT_OTHER_RESPONSE : 他宛てレスポンス受信
 *			cEVENT_OTHER_RESPONSE : 他宛てレスポンス受信
 *			cEVENT_RECV_TIMEOUT   : タイムアウト受信
 *			cEVENT_RECV_SIGNAL	  : シグナル受信
 ****************************************************************************/
DWORD FinsReceiver(
	pFinsMsg	pRecvFins,
	DWORD		dwTimeOut
	)
{
	DWORD		dwEvent = 0;
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif

	pRecvFins->dataSize = Fins_receiveData(	sd->hFinsReceiver, &(pRecvFins->head), pRecvFins->data, sizeof(pRecvFins->data), dwTimeOut );

	if(sd->signalOccurred == TRUE){
		/* シグナル発生 */
		dwEvent = cEVENT_RECV_SIGNAL;
		sd->signalOccurred = FALSE;

		#ifdef __FGW_DETAIL_MESSAGE__
		DBG_LOGP(("[FinsReceiver] exitFlag ON.\n"));
		#endif
	} else if ( pRecvFins->dataSize > 0 ){
		/* FINSメッセージ受信あり */
		if ( C_PROTOCOL_FINS == pRecvFins->head.gwPci.usProtoType ) {
			BOOL	bOwn = Fins_IsOwnMessage( sd->hFinsReceiver, &(pRecvFins->head) );
			BOOL	bCommand = mIsFinsCommand( &(pRecvFins->head) );
			if (( bOwn == TRUE  ) && ( bCommand == TRUE ))	dwEvent = cEVENT_OWN_COMMAND;
			if (( bOwn == TRUE  ) && ( bCommand == FALSE))	dwEvent = cEVENT_OWN_RESPONSE;
			if (( bOwn == FALSE ) && ( bCommand == TRUE ))	dwEvent = cEVENT_OTHER_COMMAND;
			if (( bOwn == FALSE ) && ( bCommand == FALSE))	dwEvent = cEVENT_OTHER_RESPONSE;
		}
	} else {
		/* タイムアウト発生 */
		dwEvent = cEVENT_RECV_TIMEOUT;
	}

	return ( dwEvent );
}

/****************************************************************************
 *	自宛てコマンド受信処理
 * 戻り値 : TRUE  : 送信必要(自宛てコマンド)
 *			FALSE : 送信不要(自宛てレスポンス)
 ****************************************************************************/
#ifdef NB_V1
DWORD FinsOwnCommand(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins
)
{
	BYTE	*command = pComFins->data;
	DWORD	dwEvent = 0;		/* 完了処理内容 */
	BOOL	bNeedResponse = FALSE;
	int		nRet;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(sd->ComResBuf);

	/* レスポンス必要 / 不必要確認 */
	bNeedResponse = mIsNeedResponse( &(pComFins->head) );

	switch ( mMakeCommandCode( command[0], command[1] ) ) {
	case 0x0501:	/* Appからの受信 */
		dwEvent = ControllerInfo(pComFins, pResFins);
		break;
	case 0x3225:	/* RUTからの受信 */
		dwEvent = InterfaceMethod(pComFins, pResFins, pConvBuf);
		break;
	default:
		pResFins->dataSize = FgwMsgManip_makeResponse(
						pComFins->data, pResFins->data, MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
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
		nRet = Fins_sendData( sd->hFinsReceiver, &(pResFins->head), pResFins->data, pResFins->dataSize );
		/* (※)Appへの正常レスポンス(0501,0801)送信エラーの場合、現在の処理を継続する */
	}

	return ( dwEvent );
}

/****************************************************************************
 *	自宛てレスポンス処理
 * 戻り値 : cEVENT_OWN_RESPONSE_SUCCESS  : 正常レスポンス
 *			cEVENT_OWN_RESPONSE_ERROR	 : 異常レスポンス
 ****************************************************************************/
DWORD FinsOwnResponse(
	pFinsMsg	pRecvFins,
	int			commandType,
	BYTE		*outputBuffer,
	size_t		outputSize
	)
{
	tFinsPduExecuteMethodResponse	*ResBuf;
	DWORD	dwEvent = cEVENT_OWN_RESPONSE_ERROR;		/* 完了処理内容 */
	DWORD	dwDispID;

	ResBuf = (tFinsPduExecuteMethodResponse*)(pRecvFins->data);
	/* RUTからのレスポンスであるかの確認 */
	if ( ( ResBuf->code.command.MRC == 0x32 ) && ( ResBuf->code.command.SRC == 0x25 ) ) {
		/* 正常確認 */
		if ( ( ResBuf->code.MRES == 0x00 ) && ( ResBuf->code.SRES == 0x00 ) ) {
			/* ステータス確認 */
			if ( ( GETCHANNEL( ResBuf->status.status1 ) == 0x00 ) &&
				 ( GETCHANNEL( ResBuf->status.status2 ) == 0x00 ) ) {
				/* UUID確認 */
				if ( memcmp(ResBuf->uuid, gUUID, cUUID_SIZE) == 0){
					mBytearrayToDword(&dwDispID, (BYTE*)&ResBuf->dispId);
					/* 送信したコマンドに対するレスポンスであるかの確認 */
					if ( dwDispID == commandType ) {
						dwEvent = cEVENT_OWN_RESPONSE_SUCCESS;
						if ( outputSize ){
							memcpy( outputBuffer, ResBuf->args, outputSize);
						}
					}
				}
			}
		}
	}

	return ( dwEvent );
}

/****************************************************************************
 *	RUTへの送信データ書込関数
 *	(※)msg → frameへ格納する。
 ****************************************************************************/
void WriteSendSerialData(
	pMlkMsg	pSerialMsg
	)
{
	DWORD	dwIndex;
	DWORD	dwTotalLen;

	/* 現在格納されているフレーム数の取得 */
	dwIndex = pSerialMsg->frameCount;

	/* 送信コマンド長の取得(ターミネータまで含む) */
	dwTotalLen = pSerialMsg->msgLen;

	/* 送信コマンド長の格納 */
	pSerialMsg->frameLen[dwIndex] = dwTotalLen;

	/* 送信コマンドの格納 */
	memcpy( &(pSerialMsg->frame[dwIndex][0]), &(pSerialMsg->msg[0]), dwTotalLen);

	/* 送信コマンド数のインクリメント */
	dwIndex++;
	pSerialMsg->frameCount = dwIndex;

	/* メッセージバッファのクリア */
	memset( pSerialMsg->msg, 0, pSerialMsg->msgLen );
	pSerialMsg->msgLen = 0;
}

/****************************************************************************/
/*	RUTからの受信データ書込関数												*/
/****************************************************************************/
void WriteRecvSerialData(
	pConvertBuffer	pConvBuf,
	BYTE			*recvData,
	size_t			size
	)
{
	DWORD	dwIndex;

	/* 現在格納されているメッセージ長の取得 */
	dwIndex = pConvBuf->serialResponse.msgLen;

	/* 現在格納されているメッセージの直後に受信データを連結 */
	memcpy( &pConvBuf->serialResponse.msg[dwIndex], recvData, size );

	/* メッセージバッファデータ長の更新 */
	dwIndex += size;
	pConvBuf->serialResponse.msgLen = dwIndex;
}

/*************************************************************
 *	ノード情報の取得(SYSWAY/SYSWAY-CVのみ使用する)
 **************************************************************/
static BOOL GetCurrentNodeInfo(
	pConvertBuffer pConvBuf
	)
{
	NODEID	nodeId;		/* 送信先ノードアドレス */
	LPFINSHEAD	pHead;	/* FINSヘッダ */
	BYTE	byCnt;
	int		i = 0;
	BOOL	bRet = FALSE;
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;
	pNodeInfo nodep = (pNodeInfo)&(sd->NodeInfo[0]);

	/* 送信先ノードアドレスの格納(中継の場合、中継ノードアドレスを取得) */
	pHead = &pConvBuf->finsCommand.head;
	nodeId = mTestProperty(pHead->gwPci, C_PROPERTY_TO_OTHER_NET)? pHead->gwPci.u.relay.byNodeAddr : pHead->finsPci.DA1;

	for ( byCnt = 0; byCnt < sd->nodeNum; byCnt++, nodep++ ) {
		if ( nodep->finsNode == nodeId ) {
			pConvBuf->nodep = nodep;
			bRet = TRUE;
			if( ++i > 1 ){
				FgwLog_report( ld->hLog, LOG_WARNING, WarnNodeDuplicate, gLogForms ,NULL, 0 , ld->cUnitProcName, nodep->finsNode );
			}
		}
	}
	return ( bRet );
}

/****************************************************************************
 *	レスポンス生成
 ****************************************************************************/
void MakeResponseHeader(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins,
	DWORD dwEndCode
	)
{
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;

	if ( dwEndCode ) {
		/* 異常レスポンス生成 */
		pResFins->data[0] = pComFins->data[0];	/* MRC */
		pResFins->data[1] = pComFins->data[1];	/* SRC */
		/* データ長を格納 */
		pResFins->dataSize = FgwMsgManip_makeResponse2(
					pResFins->data, pResFins->data, dwEndCode);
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

#else
DWORD FinsOwnCommand(
	pFinsMsg	pComFins
)
{
	DWORD		dwEvent;			/* 完了処理内容 */
	tFinsMsg	SendFins;			/* 送信バッファ				*/

	switch ( mMakeCommandCode( pComFins->data[0], pComFins->data[1] ) ) {
	case 0x0501:	/* Appからの受信 */
		dwEvent = ControllerInfo(pComFins, &SendFins);
		break;

	default:		/* 未定義コマンド: 0x0401 */
		SendFins.dataSize = FgwMsgManip_makeResponse(pComFins->data, SendFins.data, MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
		dwEvent = 0;
		break;
	}

	if ( mIsNeedResponse( &(pComFins->head) ) == TRUE ) {
		/* レスポンス生成 */
		FinsHead_composeResponse( &(SendFins.head), &(pComFins->head) );
		if ( SendFins.head.finsPci.SA1 == C_FINS_PCI_DA1_BROADCAST ) {
			SendFins.head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
		}

		/* FINS送信 */
		Fins_sendData( sd->hFinsReceiver, &(SendFins.head), SendFins.data, SendFins.dataSize );
		/* (※)Appへの正常レスポンス(0501,0801)送信エラーの場合、現在の処理を継続する */
	}

	return ( dwEvent );
}
#endif

/****************************************************************************/
/*モジュール名称: Res_Command0102											*/
/*モジュール説明: メモリリンク向け0102処理関数								*/
/*呼 出 し 形 式: #include	<MlkCommon.h>									*/
/*				  int Res_Command0102(tFinsMsg);							*/
/*--------------------------------------------------------------------------*/
/*引		  数: tFinsMsg RecvFins											*/
/*リ タ ー ン 値: 成功/失敗													*/
/*				  	MLKPARSE_RTN_SUCCEED 	処理成功						*/
/*					MLKPARSE_RTN_ILGCOM		処理失敗						*/
/*機		  能: 0102を受けて、イベントメモリに書き込み、レスポンスを送信	*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) RecvFins.dataの解析									*/
/*				  (2) イベントメモリの書込み＆レスポンス返答を行う			*/
/*				  (3) コマンドが不正であれば、異常レスポンスを返し、失敗する*/
/*				  (4) 正常に処理が完了すれば成功を返す						*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: HMI 大谷	  :04/03/08:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* *FV6* :		: HMI 大谷	  :04/06/12:イベントメモリ書込みを行わない		*/
/*		 :		:			  :		   :(RUN側で書き込みを行う）			*/
/****************************************************************************/
#ifdef NB_V1
static int Res_Command_0102(tFinsMsg RecvFins)
{
	BYTE					area_type;
	DWORD					numWords;
	DWORD					requireBytes;
	int						nRet;
	int						iRtn ;
	HNET					argHNet;
	EM_ADDRESS				emAddr;
	tFinsMsg				response;
	pFinsMsg				pComFins;
	pFinsMsg				pResFins;
	pFinsPduWriteCommand	command;

	/* Get Fins Handle */
	argHNet = gUnitLocalInfo->pSharedUnitInfo->hFinsReceiver ;
	/* Initial Response */
	memset( &response, 0, sizeof(tFinsMsg) );
	/* Initial Command */
	command = (pFinsPduWriteCommand)&RecvFins.data;
	/* Copy Command code(MRC/SRC) to Response */
	response.data[0] = 0x01;
	response.data[1] = 0x02;
	/* Copy DataSize to Response */
	response.dataSize = 4;

	/*----------------------------------------------*/
	/* CHECK: client command size                   */
	/*----------------------------------------------*/
	if ( RecvFins.dataSize < sizeof(tFinsPduWriteCommand) ){
		response.data[2] = 0x10;
		response.data[3] = 0x02;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}
	numWords = GETCHANNEL(command->factor);
	switch ( RecvFins.data[2] & 0xC0 ){
		case 0x00:	/* bit acccess */
			emAddr.byTypeOfFactor = EM_BIT_TYPE;
			emAddr.byLocateOnWord = command->var.relay;
			emAddr.dwWordOffset = GETCHANNEL(command->var.offset);
			emAddr.dwNumberOfFactors = numWords;
			requireBytes = numWords*sizeof(BYTE);
			break;
		case 0x40:	/*byte access*/
			break;
		case 0x80:	/*word access*/
			emAddr.byTypeOfFactor = EM_WORD_TYPE;
			emAddr.byLocateOnWord = 0;
			emAddr.dwWordOffset = GETCHANNEL(command->var.offset);
			emAddr.dwNumberOfFactors = numWords;
			requireBytes = numWords*sizeof(WORD);
			break;
		case 0xc0:	/*dword access*/
			break;
		default:
			/*ERROR: not such area type*/
			response.data[2] = 0x11;
			response.data[3] = 0x01;
			nRet = MLKPARSE_RTN_ILGCOM;
			goto SEND_RES;
	}
	/*----------------------------------------------*/
	/* CHECK: response data length                  */
	/*----------------------------------------------*/
	if ( requireBytes > RecvFins.dataSize){
		response.data[2] = 0x10;
		response.data[3] = 0x01;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}
	if ( (sizeof(tFinsPduWriteCommand)-1+requireBytes) != RecvFins.dataSize ){
		response.data[2] = 0x10;
		response.data[3] = 0x03;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}
	/*	CHECK: locate on word */
	if ( emAddr.byLocateOnWord > 0x0F ) {
		response.data[2] = 0x11;
		response.data[3] = 0x03;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}

	area_type = command->var.type & 0x0F;
	switch( area_type ){
		case 0x00:
			break;
		case 0x02:
			break;
		case 0x0C:
			break;
		case 0x0E:
			break;
		default:
			response.data[2] = 0x11;
			response.data[3] = 0x01;
			nRet = MLKPARSE_RTN_ILGCOM;
			goto SEND_RES;
	}
	response.data[2] = 0x00;
	response.data[3] = 0x00;
	nRet = MLKPARSE_RTN_SUCCEED;

SEND_RES:
	pComFins = &RecvFins;
	pResFins = &response;
	/* レスポンス用ヘッダ作成 */
	FinsHead_composeResponse( &(pComFins->head), &(pComFins->head) );
	memcpy( &(pResFins->head), &(pComFins->head), sizeof(FINSHEAD) );
	/* 上位アプリへレスポンス送信 */
	iRtn = Fins_sendData(
		argHNet,						/* FINSポート				*/
		&(pResFins->head),				/* FINSヘッダ				*/
		pResFins->data,					/* レスポンス				*/
		pResFins->dataSize);			/* コマンド長さ				*/

	if ( iRtn != response.dataSize){
		return MLKPARSE_RTN_ILGCOM;
	}
	else{
		nRet = MLKPARSE_RTN_SUCCEED;
	}
	return nRet;
}

#else
static int Res_Command_0102(pFinsMsg RecvFins)
{
	DWORD					numWords;
	DWORD					requireBytes;
	int						iRtn ;
	EM_ADDRESS				emAddr;
	FINSHEAD				head;
	BYTE					response[4];
	BYTE					area_type;
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif

	/* Initial Command */
	pFinsPduWriteCommand	command = (pFinsPduWriteCommand)& RecvFins->data;

	/*----------------------------------------------*/
	/* CHECK: client command size                   */
	/*----------------------------------------------*/
	if ( RecvFins->dataSize < sizeof(tFinsPduWriteCommand) ){
		response[2] = 0x10;
		response[3] = 0x02;
		goto SEND_RES;
	}

	area_type = command->var.type & 0x0F;
	switch( area_type ){
		case 0x00:		// $B
		case 0x02:		// $W
		case 0x0C:		// $HB
		case 0x0E:		// $HW
			response[2] = 0x00;
			response[3] = 0x00;
			break;

		default:
			response[2] = 0x11;
			response[3] = 0x01;
			break;
	}

	numWords = GETCHANNEL(command->factor);
	switch ( RecvFins->data[2] & 0xC0 ){
		case 0x00:	/* bit acccess */
			emAddr.byTypeOfFactor = EM_BIT_TYPE;
			emAddr.byLocateOnWord = command->var.relay;
			emAddr.dwWordOffset = GETCHANNEL(command->var.offset);
			emAddr.dwNumberOfFactors = numWords;
			requireBytes = numWords * sizeof(BYTE);
			break;

		case 0x80:	/*word access*/
			emAddr.byTypeOfFactor = EM_WORD_TYPE;
			emAddr.byLocateOnWord = 0;
			emAddr.dwWordOffset = GETCHANNEL(command->var.offset);
			emAddr.dwNumberOfFactors = numWords;
			requireBytes = numWords * sizeof(WORD);
			break;

		case 0x40:	/*byte access*/
			break;

		case 0xc0:	/*dword access*/
			break;

		default:
			/*ERROR: not such area type*/
			response[2] = 0x11;
			response[3] = 0x01;
			goto SEND_RES;
	}

	/*----------------------------------------------*/
	/* CHECK: response data length                  */
	/*----------------------------------------------*/
	if ( requireBytes > RecvFins->dataSize){
		response[2] = 0x10;
		response[3] = 0x01;
		goto SEND_RES;
	}
	if ( (sizeof(tFinsPduWriteCommand)-1+requireBytes) != RecvFins->dataSize ){
		response[2] = 0x10;
		response[3] = 0x03;
		goto SEND_RES;
	}
	/*	CHECK: locate on word */
	if ( emAddr.byLocateOnWord > 0x0F ) {
		response[2] = 0x11;
		response[3] = 0x03;
		goto SEND_RES;
	}

	// TODO: ここにイベントメモリへの書き込み処理を実装

SEND_RES:
	/* Copy Command code(MRC/SRC) to Response */
	response[0] = 0x01;
	response[1] = 0x02;

	/* レスポンス用ヘッダ作成 */
	FinsHead_composeResponse( &head, &(RecvFins->head) );
	
	/* 上位アプリへレスポンス送信 */
	iRtn = Fins_sendData( sd->hFinsReceiver, &head, response, 4 );
		if ( iRtn != 4){
		return MLKPARSE_RTN_ILGCOM;
	}

	return MLKPARSE_RTN_SUCCEED;
}
#endif

/****************************************************************************/
/*モジュール名称: Res_Command2301											*/
/*モジュール説明: メモリリンク向け2301処理関数								*/
/*呼 出 し 形 式: #include	<MlkCommon.h>									*/
/*				  int Res_Command2301(tFinsMsg);							*/
/*--------------------------------------------------------------------------*/
/*引		  数: pFinsMsg RecvFins											*/
/*リ タ ー ン 値: 成功/失敗													*/
/*				  	MLKPARSE_RTN_SUCCEED 	処理成功						*/
/*					MLKPARSE_RTN_ILGCOM		処理失敗						*/
/*機		  能: 2301を受けて、イベントメモリに書き込み、レスポンスを送信	*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) RecvFins->dataの解析									*/
/*				  (2) イベントメモリの書込み＆レスポンス返答を行う			*/
/*				  (3) コマンドが不正であれば、異常レスポンスを返し、失敗する*/
/*				  (4) 正常に処理が完了すれば成功を返す						*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: HMI 大谷	  :04/03/08:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* *FV6* :		: HMI 大谷	  :04/06/12:イベントメモリ書込みを行わない		*/
/*		 :		:			  :		   :(RUN側で書き込みを行う）			*/
/****************************************************************************/
#ifdef NB_V1
int Res_Command_2301(tFinsMsg RecvFins)
{
	HNET					argHNet;
	int						SRInfo_Num;
	int						nRet;
	int						iRtn;
	DWORD					cmdVarLen;
	FINSADDR				address;
	tFinsMsg				response;
	pFinsMsg				pComFins;
	pFinsMsg				pResFins;
	pFinsPduSetResetCommand command;

	/* Get Fins Handle */
	argHNet = gUnitLocalInfo->pSharedUnitInfo->hFinsReceiver ;
	/* Initial Response */
	memset( &response, 0, sizeof(tFinsMsg) );
	/* Initial Command */
	command = (pFinsPduSetResetCommand)&RecvFins.data;

	/* Copy Command code(MRC/SRC) to Response */
	response.data[0] = 0x23;
	response.data[1] = 0x01;
	/* Copy DataSize to Response */
	response.dataSize = 4;

	/*----------------------------------------------*/
	/* CHECK: client command size                   */
	/*----------------------------------------------*/
	if ( RecvFins.dataSize < sizeof(tFinsPduSetResetCommand) ){
		response.data[2] = 0x10;
		response.data[3] = 0x02;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}
	cmdVarLen = RecvFins.dataSize - sizeof(tFinsPduCommandCode)
								  - sizeof(command->num);
	SRInfo_Num = GETCHANNEL(command->num);
	/*----------------------------------------------*/
	/*	CHECK: client command format                */
	/*----------------------------------------------*/
	if( 63 < SRInfo_Num ){ 	/* Command too long */
		response.data[2] = 0x10;
		response.data[3] = 0x01;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}
	if( 0 != cmdVarLen % (sizeof(command->setReset) + sizeof(command->varInfo)) ){
							/* Command format error */
		response.data[2] = 0x10;
		response.data[3] = 0x04;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}
	if( SRInfo_Num != cmdVarLen / (sizeof(command->setReset) + sizeof(command->varInfo)) ){
							/* Response mismatch factor */
		response.data[2] = 0x10;
		response.data[3] = 0x03;
		nRet = MLKPARSE_RTN_ILGCOM;
		goto SEND_RES;
	}
SEND_RES:
	pComFins = &RecvFins;
	pResFins = &response;
	/* レスポンス用ヘッダ作成 */
	FinsHead_composeResponse( &(pComFins->head), &(pComFins->head) );
	memcpy( &(pResFins->head), &(pComFins->head), sizeof(FINSHEAD) );
	/* 上位アプリへレスポンス送信 */
	iRtn = Fins_sendData(
		argHNet,						/* FINSポート				*/
		&(pResFins->head),				/* FINSヘッダ				*/
		pResFins->data,					/* レスポンス				*/
		pResFins->dataSize) ;			/* コマンド長さ				*/
	if ( iRtn != response.dataSize){
		return MLKPARSE_RTN_ILGCOM;
	}
	else{
		nRet = MLKPARSE_RTN_SUCCEED;
	}
	return nRet;
}

#else
int Res_Command_2301(pFinsMsg RecvFins)
{
	int						SRInfo_Num;
	int						iRtn;
	DWORD					cmdVarLen;
	FINSHEAD				head;
	BYTE					response[4];
	pFinsPduSetResetCommand command;
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif

	/* Initial Command */
	command = (pFinsPduSetResetCommand)&RecvFins->data;

	/*----------------------------------------------*/
	/* CHECK: client command size                   */
	/*----------------------------------------------*/
	if ( RecvFins->dataSize < sizeof(tFinsPduSetResetCommand) ){
		response[2] = 0x10;
		response[3] = 0x02;
		goto SEND_RES;
	}

	SRInfo_Num = GETCHANNEL(command->num);

	/*----------------------------------------------*/
	/*	CHECK: client command format                */
	/*----------------------------------------------*/
	if( 63 < SRInfo_Num ){ 	/* Command too long */
		response[2] = 0x10;
		response[3] = 0x01;
		goto SEND_RES;
	}

	cmdVarLen = RecvFins->dataSize - sizeof(tFinsPduCommandCode)
								  - sizeof(command->num);

	if( 0 != cmdVarLen % (sizeof(command->setReset) + sizeof(command->varInfo)) ){
							/* Command format error */
		response[2] = 0x10;
		response[3] = 0x04;
		goto SEND_RES;
	}

	if( SRInfo_Num != cmdVarLen / (sizeof(command->setReset) + sizeof(command->varInfo)) ){
							/* Response mismatch factor */
		response[2] = 0x10;
		response[3] = 0x03;
		goto SEND_RES;
	}

SEND_RES:
	/* Copy Command code(MRC/SRC) to Response */
	response[0] = 0x23;
	response[1] = 0x01;

	/* レスポンス用ヘッダ作成 */
	FinsHead_composeResponse( &head, &(RecvFins->head) );
	memcpy( &head, &(RecvFins->head), sizeof(FINSHEAD) );

	/* 上位アプリへレスポンス送信 */
	iRtn = Fins_sendData( sd->hFinsReceiver, &head, response, 4) ;
	if ( iRtn != 4 ){
		return MLKPARSE_RTN_ILGCOM;
	}

	return	MLKPARSE_RTN_SUCCEED;
}
#endif

#ifdef NB_V1
/****************************************************************************
 *	RUTへコマンド送信
 ****************************************************************************/
int SendCommandToRut(
	BYTE	sendType,
	int		commandType,
	BYTE	*inputBuffer,
	size_t	inputSize
	)
{
	int			nRet;
	tFinsMsg	ComFins;
	tFinsPduExecuteMethodCommand	*CmdBuf;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;

	/* RUTに対するコマンド生成(3225コマンドのヘッダ生成) */
	CmdBuf = (tFinsPduExecuteMethodCommand*)(ComFins.data);
	CmdBuf->code.MRC = 0x32;
	CmdBuf->code.SRC = 0x25;
	memcpy(CmdBuf->uuid, gUUID, cUUID_SIZE);
	mDwordToBytearray((BYTE*)&CmdBuf->dispId, commandType);
	ComFins.dataSize = 22;

	if ( inputSize ){
		memcpy(CmdBuf->args, inputBuffer, inputSize);
		ComFins.dataSize += inputSize;
	} else {
		int nSize = sizeof(CmdBuf->args) - ComFins.dataSize;
		memset( (BYTE *)CmdBuf->args, 0, nSize );
	}

	/* Finsヘッダの生成 */
	FinsHead_compose( &(ComFins.head), sendType, &sd->RutAddr, -1 );
	ComFins.head.finsPci.SNA = sd->MyAddr.byNetAddr;
	ComFins.head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
	ComFins.head.finsPci.SA2 = sd->MyAddr.byUnitAddr;

	/* Finsコマンド送信 */
	nRet = Fins_sendData( sd->hFinsReceiver, &(ComFins.head), ComFins.data, ComFins.dataSize );
	if ( nRet != ComFins.dataSize )
		nRet = -1;	/* 送信サイズが一致しない場合、エラーとする */

	return( nRet );
}


/****************************************************************************
 *	RUTからのレスポンス受信
 ****************************************************************************/
DWORD RecvResponseFromRut(
	int		commandType,
	BYTE	*outputBuffer,
	size_t	outputSize
	)
{
	tFinsMsg	RecvFins;		/* 受信バッファ */
	tFinsMsg	SendFins;		/* 送信バッファ */
	BOOL		bLoop = FALSE;	/* ループ条件	*/
	DWORD		dwEvent;		/* イベント変数(受信した際のイベント)	*/
	BOOL		bNeedResponse;	/* レスポンス必要 / 不必要判定フラグ 	*/
	int			nRet;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;

	while ( bLoop == FALSE ) {
		/* メッセージ格納エリアの初期化 */
		RecvFins.dataSize = 0;
		SendFins.dataSize = 0;

		/* RUTからのレスポンス待ち						  	*/
		/* CONNECT, DISCONNECT, COMMPARAMのレスポンスを期待	*/
		dwEvent = FinsReceiver( &RecvFins, sd->timeOut );
		switch ( dwEvent ) {
		case cEVENT_OWN_COMMAND:
			dwEvent = FinsOwnCommand( &RecvFins, &SendFins );
			if ( dwEvent == cEVENT_OWN_COMMAND_3225_CONNECTED ){	/* 再接続通知 */
				bLoop = TRUE;
			}
			break;
		case cEVENT_OWN_RESPONSE:
			dwEvent = FinsOwnResponse( &RecvFins, commandType, outputBuffer, outputSize );
			bLoop = TRUE;
			break;
		case cEVENT_OTHER_COMMAND:
			/* レスポンス必要 / 不必要確認 */
			bNeedResponse = mIsNeedResponse( &(RecvFins.head) );
			if ( bNeedResponse == TRUE ){
				/* ビジーレスポンス生成 */
				MakeResponseHeader( &RecvFins, &SendFins, mMakeFinishCode( MRES_OTHER_ERR, SRES_BUF_BUSY ) );
				/* Fins送信 */
				nRet = Fins_sendData( sd->hFinsReceiver, &(SendFins.head), SendFins.data, SendFins.dataSize );
				/* (※)Appへのビジーレスポンス送信エラーの場合、継続してRUTからのレスポンス待ちとする */
			}
			break;
		case cEVENT_RECV_TIMEOUT:
		case cEVENT_RECV_SIGNAL:
			bLoop = TRUE;
			break;
		default:					/* その他は、無処理 */
			break;
		}
	}

	return ( dwEvent );
}





BOOL	IsCharIncluded(BYTE *Data, DWORD Len, char Chr)
{
	int		ctr ;			/* 単純ループ・カウンタ		*/

	for ( ctr = 0; ctr < Len; ctr++ ){
		if ( Data[ctr] == Chr ){
			return TRUE ;
		}
	}
	return FALSE ;
}



#endif

/****************************************************************************/
/*モジュール名称: RecvCommand												*/
/*モジュール説明: RUNからのコマンド受信										*/
/*呼 出 し 形 式: #include	<NspCommon.h>									*/
/*				  DWORD RecvCommand(void) ;									*/
/*--------------------------------------------------------------------------*/
/*引		  数: 無し														*/
/*リ タ ー ン 値: 次状態のイベントトリガー									*/
/*				  int	  cEVENT_STATUS_QUO 	同じ状態を次も行う			*/
/*						  cEVENT_FAILED 		処理の途中でエラーが発生	*/
/*						  cEVENT_OWN_COMMAND_3225_CONNECTED  再接続通知		*/
/*						  cEVENT_OWN_COMMAND_3225_WRITE 	 Write要求		*/
/*機		  能: RUNとRUTからのコマンド受信を行う							*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) FinsReceiverを使ってFinsGWから受信をする				*/
/*				  (2) 受け取った電文がRUNからのものなら即時処理をする		*/
/*				  (3) 受け取った電文がRUTからのものなら同じ状態を維持する	*/
/*				  (4) (3)において1電文が完了しているのなら対応する処理をする*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC 小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* B     :		: TCC 小野	  :02/06/05:SM・SB電文分割送信対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/*	*C*	 :		: OSK 大貫	  :02/06/06:FINS 0501コマンド対応追加			*/
/*-------:------:-------------:--------:------------------------------------*/
/* *DL*  :		: OSK 山本	  :03/08/28:ESC〜CRまで一電文できたとき、CR待ち */
/*		 :		:			  :		   :となってしまう不具合修正			*/
/*-------:------:-------------:--------:------------------------------------*/
/* *EV6* :		: HMI 大谷	  :04/03/04:Cproc対応							*/
/*		 :		:			  :		   :  ・0102/2301に対してレスポンス返す	*/
/*		 :		:			  :		   :  ・自分でイベントメモリに書く		*/
/*		 :		:			  :		   :  ・0801エラー通知の廃止			*/
/****************************************************************************/
#ifdef NB_V1
DWORD RecvCommand()
{
	DWORD			dwEvent;			/* 受信した際のイベント		*/
	tFinsMsg		RecvFins;			/* 受信バッファ				*/
	tFinsMsg		SendFins;			/* 送信バッファ				*/
	BOOL			bCompletedAFrame ;	/* ループ条件				*/
#ifndef NB_V1
	glob_buff		ticksBuf;			/* 現在のTicksを格納		*/
#endif
	static BOOL 	bOnReceptionFromRut	/* RUTから受信中か否か？	*/
	 				= FALSE ;
	DWORD			dwTimeOut			/* タイムアウト時間			*/
	 				= gUnitLocalInfo->pSharedUnitInfo->timeOut ;
	WORD		adr ;
	WORD		wid ;
	WORD		numofelements ;
	WORD		cnt ;					/* simple loop counter		*/
	int			FrmNum ;				/* message frame number		*/

	DWORD		nLen ;
	BOOL		bNeedResponse;				/* レスポンス必要 / 不必要判定フラグ 	*/
	BOOL		bRet;
	int			nRet;
	tMlkMsg		SendSerial ;				/*	SendSerialがRUNからのFINSコマンド受信バッファをメモリリンクコマンドに変換したデータの格納場所です */
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
	DWORD		dwRutTime;					/* RUT間のタイムアウト値(ms)	*/
	DWORD		wStartNo ;					/* FINS読込開始アドレス		*/
	DWORD		CRet ;						/* FINS読込開始アドレス判定返却値 */
	DWORD		dwClock_LastTimeAsReceivedFromRut ; /* 最後にRUTから受信したチック */
	DWORD		dwClock_Current ;			 /* 現在のチック */
	tSerialMsg	SerialMsg ;
	char		SerialResponse[1024] ;
	pNodeInfo	NULL_nodep ;				/* 空データ */
	int			CalcType ;					/* WMの演算種別 */
	int			NumberOfFrames ;			/* 全部でいくつのフレーム数か */

	int			iRtn ;


	bCompletedAFrame = FALSE ;

	while ( bCompletedAFrame == FALSE){
		dwEvent = FinsReceiver(&RecvFins, dwTimeOut) ;
		switch(dwEvent){
		case cEVENT_OWN_COMMAND   : /* 自宛１バイト */

			if (IsControllerInfo(RecvFins.data)) {		/* FINS 0501	 *C*/
				dwEvent = FinsOwnCommand(&RecvFins, &SendFins);			/*C*/
				return (dwEvent);										/*C*/
			}															/*C*/

			/* 再接続要求対応 */
			if ( IsReconnectionRequest(RecvFins.data) ){
				return cEVENT_OWN_COMMAND_3225_CONNECTED ;
			}

			if ( bOnReceptionFromRut ){   /* ESC～CRの間の状態である */
#ifndef NB_V1
				if ( _os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0 ){
					dwClock_LastTimeAsReceivedFromRut = ticksBuf.lng ; /* 現在のチック */
				}
				else { /* クロック・チック取り出し失敗：ありえないケース */
					dwClock_LastTimeAsReceivedFromRut = 0 ;
				}
#endif
				/* 0801は殺したFinsOwnCommandを呼び出す */
				dwEvent = FinsOwnCommand( &RecvFins, &SendFins ) ;

				/* 3225+UUID+DispID分シフト */
				memcpy(RecvFins.data, RecvFins.data+22, RecvFins.dataSize-22) ;
				RecvFins.dataSize -= 22 ;


				if ( IsCharIncluded(RecvFins.data, RecvFins.dataSize, CHR_CR) ){	/* 最後のCRは届いた */
					dwTimeOut = gUnitLocalInfo->pSharedUnitInfo->timeOut ;
					bOnReceptionFromRut = FALSE ;
					/* シェアードメモリに電文(１バイト、CR)を蓄積する。 ; すでにFinsOwnCommandでされている */
					/* シェアードメモリに蓄積された電文を取り出してバッファに詰める(下からバッファ) ; */
					nRet = Mlk_Que_RUN_storeFrame(hQue_FromRUT, sd->ComResBuf.serialResponse.msg, sd->ComResBuf.serialResponse.msgLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
					ClearConvertBuffer( &(sd->ComResBuf), cALL_BACKUP );
					bCompletedAFrame = TRUE ;
				}
				else{
					/* シェアードメモリに電文(１バイト)を蓄積する。; すでにFinsOwnCommandでされている */
					dwTimeOut = gUnitLocalInfo->pSharedUnitInfo->timeOut ;
				}
			}
			else{	/* ひたすらESCを待っている状態である */
				if ( RecvFins.data[22] == CHR_ESC ){	/* 受け取った内容がESCだった */
#ifndef NB_V1
					if ( _os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0 ){
						dwClock_LastTimeAsReceivedFromRut = ticksBuf.lng ; /* 現在のチック */
					}
					else { /* クロック・チック取り出し失敗：ありえないケース */
						dwClock_LastTimeAsReceivedFromRut = 0 ;
					}
					dwTimeOut = gUnitLocalInfo->pSharedUnitInfo->timeOut ;
#endif
					/* 0801は殺したFinsOwnCommandを呼び出す。これでシェアードメモリに電文は蓄積される */
					dwEvent = FinsOwnCommand( &RecvFins, &SendFins ) ;

					/* ESC受信後一電文受信してるケースの対応
					   CRまで受信していたら、一電文処理をする 2003.8.28 *//*DL*//*↓↓*/
					/* 3225+UUID+DispID分シフト */
					memcpy(RecvFins.data, RecvFins.data+22, RecvFins.dataSize-22) ;
					RecvFins.dataSize -= 22 ;

					if ( IsCharIncluded(RecvFins.data, RecvFins.dataSize, CHR_CR) ){	/* 最後のCRは届いた */
						/* シェアードメモリに蓄積された電文を取り出してバッファに詰める(下からバッファ) ; */
						nRet = Mlk_Que_RUN_storeFrame(hQue_FromRUT, sd->ComResBuf.serialResponse.msg, sd->ComResBuf.serialResponse.msgLen) ;
						if ( nRet != MLKQUE_RTN_SUCCEED ){
							return cEVENT_FAILED ;
						}
						ClearConvertBuffer( &(sd->ComResBuf), cALL_BACKUP );
						bCompletedAFrame = TRUE ;
					}else{
						bOnReceptionFromRut = TRUE ;
					}
				}														/*DL*//*↑↑*/
				/* else{
					CRからESCの間は無視 & 破棄
				} */
			}
			break ;


		case cEVENT_OTHER_COMMAND : /* 他宛１フレーム */
			if ( bOnReceptionFromRut ){   /* ESC～CRの間の状態である */
#ifndef NB_V1
				if ( _os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0 ){
					dwClock_Current = ticksBuf.lng ; /* 現在のチック */
				}
				else { /* クロック・チック取り出し失敗：ありえないケース */
					dwClock_Current = 0 ;
				}
#endif
				dwTimeOut = gUnitLocalInfo->pSharedUnitInfo->timeOut
							- (dwClock_Current - dwClock_LastTimeAsReceivedFromRut) ;
			}
			/* 受け取ったフレームをバッファに詰める(上からバッファ) ; */
			nRet = Mlk_Que_RUN_storeFrame(hQue_FromRUN, RecvFins.data, RecvFins.dataSize) ;
			if ( nRet != MLKQUE_RTN_SUCCEED ){
				return cEVENT_FAILED ;
			}
			bCompletedAFrame = TRUE ;			/* ループから脱出 */
			break ;


		case cEVENT_RECV_TIMEOUT :
			if ( bOnReceptionFromRut ){
				/* 0801をRUNに送る */
#if 0			/* 0801は送信しない(Hostへのエラー通知のみ) */				/*EV6*/
				if ( !Mlk_send0801(ERRTYPE0801_TIMEOUT, 0, NULL) ){
					dwEvent = cEVENT_FAILED ;
				}
				else{
					dwEvent = cEVENT_STATUS_QUO ;
				}
#endif
				/* Host へのエラー通知 */
				if ( !Mlk_SendErrorMessageToHost(MLKPARSE_RTN_TIMEOUT) ){
					dwEvent = cEVENT_FAILED ;
				}
				else{
					dwEvent = cEVENT_STATUS_QUO ;
				}
				bOnReceptionFromRut = FALSE ;
				return cEVENT_STATUS_QUO ;
			}

		case cEVENT_RECV_SIGNAL :
			dwTimeOut = gUnitLocalInfo->pSharedUnitInfo->timeOut ;
			bOnReceptionFromRut = FALSE ;
			bCompletedAFrame = TRUE ;	/* ループからの脱出 */
			break ;
		}
	}

	/* 上からバッファに電文がある間 */
	while ( Mlk_Que_RUN_getNumberOfFrames(hQue_FromRUN) > 0 ){
		if ( (RecvFins.dataSize = Mlk_Que_RUN_getLengthOfNextFrame(hQue_FromRUN)) <= 0 ){
			return cEVENT_FAILED ;
		}
		nRet = Mlk_Que_RUN_getFrame(hQue_FromRUN, RecvFins.data, sizeof(RecvFins.data)) ;
		if ( nRet < MLKQUE_RTN_SUCCEED ){
			return cEVENT_FAILED ;
		}

		/* 上からの電文を解析して下に投げる電文を作成して投げる */
		for (FrmNum = 0, NumberOfFrames = 1; FrmNum < NumberOfFrames; FrmNum++ ) {					/*B*/
			/* 0102,2301のコマンド判断																/*EV6*/
			if ( RecvFins.data[0] == 0x01 && RecvFins.data[1] == 0x02 ){							/*EV6*/
				nRet = Res_Command_0102(RecvFins);													/*EV6*/
				if ( nRet != MLKPARSE_RTN_SUCCEED ){												/*EV6*/
					return cEVENT_STATUS_QUO ;														/*EV6*/
				}																					/*EV6*/
			}																						/*EV6*/
			else if ( RecvFins.data[0] == 0x23 && RecvFins.data[1] == 0x01 ){						/*EV6*/
				nRet = Res_Command_2301(RecvFins);													/*EV6*/
				if ( nRet != MLKPARSE_RTN_SUCCEED ){												/*EV6*/
					return cEVENT_STATUS_QUO ;														/*EV6*/
				}																					/*EV6*/
			}																						/*EV6*/
			else {																					/*EV6*/
				return cEVENT_STATUS_QUO ;															/*EV6*/
			}																						/*EV6*/
			/* RUNからの電文を解析して、HOSTに投げる電文を作成する */								/*B*/
			nRet = Mlk_BuildSerialMsg_Passing(RecvFins.data, &SendFins, FrmNum, &NumberOfFrames) ;	/*B*/
			if ( nRet != MLKPARSE_RTN_SUCCEED ){													/*B*/
				return cEVENT_STATUS_QUO ;															/*B*/
			}																						/*B*/
			/* 作成された電文を下に投げる */														/*B*/
			if ( !Mlk_send3225(SendFins.data, SendFins.dataSize) ){									/*B*/
				return cEVENT_STATUS_QUO ;															/*B*/
			}																						/*B*/
		}																							/*B*/
	}																								/*B*/


	/* 下からの電文に対応する */
	if ( Mlk_Que_RUN_getNumberOfFrames(hQue_FromRUT) > 0 ){

		RecvFins.dataSize = Mlk_Que_RUN_getLengthOfNextFrame(hQue_FromRUT) ;
		if ( RecvFins.dataSize < 0 ){
			return cEVENT_STATUS_QUO ;
		}

		nRet = Mlk_Que_RUN_getFrame(hQue_FromRUT, RecvFins.data, sizeof(RecvFins.data)) ;
		if ( nRet != MLKQUE_RTN_SUCCEED ){
			return cEVENT_STATUS_QUO ;
		}

		/* 電文をパーシングする */
		nRet = ParseSerialCommand(RecvFins.data, RecvFins.dataSize, &SerialMsg) ;
		if ( nRet != MLKQUE_RTN_SUCCEED ){
			return cEVENT_FAILED ;
		}

		/* コマンド種別を判断する */
		/* 解析内容にしたがって処理する */
		switch(SerialMsg.ComTyp){
			case MLKPARSE_MSGTYP_RM :
				for ( FrmNum = 0; (FrmNum*50) < SerialMsg.NumOrEnd; FrmNum++ ){
					bRet = Mlk_EmReadWord(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd) ;
					if ( !bRet ){
						return cEVENT_FAILED ;
					}

					/* 電文を編集する */
					nLen = Mlk_BuildSerialMsg_Response_RM(&SerialMsg, FrmNum, SerialResponse) ;
					/* 下むけバッファに詰める */
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_RB :
				bRet = Mlk_EmReadBit(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd) ;
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				nLen = Mlk_BuildSerialMsg_Response_RB(&SerialMsg, SerialResponse) ;
				nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
				if ( nRet != MLKQUE_RTN_SUCCEED ){
					return cEVENT_FAILED ;
				}
				break ;

			case MLKPARSE_MSGTYP_WM :
				switch(SerialMsg.SumTyp){
					case 0 : case 1 :
					case 8 : case 9 :
						CalcType = MLK_PTMEM_CALC_SET ;
						break ;
					case 2 : case 3 :
						CalcType = MLK_PTMEM_CALC_AND ;
						break ;
					case 4 : case 5 :
						CalcType = MLK_PTMEM_CALC_OR ;
						break ;
					case 6 : case 7 :
						CalcType = MLK_PTMEM_CALC_XOR ;
						break ;
				}
				bRet = Mlk_EmWriteWord(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd, CalcType) ;
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					nLen = Mlk_BuildSerialMsg_Response_WM(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_WB :
				bRet = Mlk_EmWriteBit(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd) ;
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					nLen = Mlk_BuildSerialMsg_Response_WB(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_FM :
				bRet = Mlk_EmFillWord(SerialMsg.StartAddr, SerialMsg.Data[0], SerialMsg.NumOrEnd - SerialMsg.StartAddr + 1) ;
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					nLen = Mlk_BuildSerialMsg_Response_FM(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_FB :
				bRet = Mlk_EmFillBit(SerialMsg.StartAddr, SerialMsg.Data[0], SerialMsg.NumOrEnd - SerialMsg.StartAddr + 1) ;
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					nLen = Mlk_BuildSerialMsg_Response_FB(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;
		}

	}


	/* RUT方向に電文を送出する */
	/* 送出に向けて、FINSヘッダを作成しておく */
										/* 下向けバッファに電文がある */
	while ( Mlk_Que_RUN_getNumberOfFrames(hQue_ToRUT) > 0 ){
		SendFins.dataSize = Mlk_Que_RUN_getLengthOfNextFrame(hQue_ToRUT) ;
		if ( SendFins.dataSize < 0 ){
			return cEVENT_FAILED ;
		}
		nRet = Mlk_Que_RUN_getFrame(hQue_ToRUT, SendFins.data, sizeof(SendFins.data)) ;
		if ( nRet != MLKQUE_RTN_SUCCEED ){
			return cEVENT_FAILED ;
		}

		/* RUTに投げる */
		if ( !Mlk_send3225(SendFins.data, SendFins.dataSize) ){
			return cEVENT_FAILED ;
		}
	}

	return dwEvent ;
}
#else
DWORD RecvCommand(void)
{
	tFinsMsg		RecvFins;					/* 受信バッファ				*/
	DWORD			dwEvent;					/* 受信した際のイベント		*/

#define		CH_ESC	0x1B	//TODO:linux

	for (;;){
		dwEvent = FinsReceiver(&RecvFins, sd->timeOut) ;

		switch(dwEvent){
		case cEVENT_OWN_COMMAND   : /* 自宛 (主に0501など)*/
			dwEvent = FinsOwnCommand( &RecvFins ) ;
			break;

		case cEVENT_OTHER_COMMAND : /* 他宛１フレーム */
			/* 受け取ったフレームをバッファに詰める(上からバッファ) ; */
			{
				int nRet = Mlk_Que_RUN_storeFrame(hQue_FromRUN, RecvFins.data, RecvFins.dataSize) ;
				if ( nRet != MLKQUE_RTN_SUCCEED ){
					return cEVENT_FAILED ;
				}
			}

#ifdef __FGW_LOG_REPORT__
			FgwLog_report( ld->hLog, LOG_INFO, InfoRecvFins, gLogForms ,NULL, 0 , ld->cUnitProcName );
#endif
			return cEVENT_OTHER_COMMAND;	/* ループから脱出 */

		case cEVENT_RECV_TIMEOUT :
			break;

		case cEVENT_RECV_SIGNAL :
			return cEVENT_RECV_SIGNAL;	/* ループからの脱出 */
		}
	}
}
#endif

//-------------------------------------------------------------------------------------------

int Mlk_Do_Run_Request(void)
{
	tFinsMsg		RecvFins;					/* 受信バッファ				*/
	tFinsMsg		SendMsg;					/* 送信バッファ				*/

	while ( Mlk_Que_RUN_getNumberOfFrames(hQue_FromRUN) > 0 ){
		int				NumberOfFrames = 1;			/* 全部でいくつのフレーム数か */
		int				FrmNum ;
		int				nRet;

		RecvFins.dataSize = Mlk_Que_RUN_getLengthOfNextFrame(hQue_FromRUN);
		if ( RecvFins.dataSize <= 0 ){
			return cEVENT_FAILED ;
		}

		nRet = Mlk_Que_RUN_getFrame(hQue_FromRUN, RecvFins.data, sizeof(RecvFins.data)) ;
		if ( nRet < MLKQUE_RTN_SUCCEED ){
			return cEVENT_FAILED ;
		}

		/* RUNからのFINSコマンドを解析してRUT/HOST宛て電文を作成 */
		for (FrmNum = 0; FrmNum < NumberOfFrames; FrmNum++ ) {
			/* 0102,2301のコマンド判断		*/
			if ( RecvFins.data[0] == 0x01 && RecvFins.data[1] == 0x02 ){
#ifdef NB_V1
				nRet = Res_Command_0102(RecvFins);
#else
				nRet = Res_Command_0102(&RecvFins);
#endif
				if ( nRet != MLKPARSE_RTN_SUCCEED ){
					return cEVENT_STATUS_QUO ;
				}
			}
			else if ( RecvFins.data[0] == 0x23 && RecvFins.data[1] == 0x01 ){
#ifdef NB_V1
				nRet = Res_Command_2301(RecvFins);
#else
				nRet = Res_Command_2301(&RecvFins);
#endif
				if ( nRet != MLKPARSE_RTN_SUCCEED ){
					return cEVENT_STATUS_QUO ;
				}
			}
			else {
				return cEVENT_STATUS_QUO ;															
			}

			/* RUNからのFINSコマンドを解析して、RUT/HOSTに投げる電文を作成する */
			nRet = Mlk_BuildSerialMsg_Passing(RecvFins.data, &SendMsg, FrmNum, &NumberOfFrames) ;
			if ( nRet != MLKPARSE_RTN_SUCCEED ){
				return cEVENT_STATUS_QUO ;
			}

			/* 作成された電文をRUT/HOSTに投げる */
			if ( !Mlk_send3225(SendMsg.data, SendMsg.dataSize) ){
				return cEVENT_STATUS_QUO ;
			}
		}																							
	}

	return	0;
}

// メモリリンクコマンドの実行
int	Mlk_Do_RUT_Request(void)
{
	int				idx;
	int				CalcType;					/* WMの演算種別 */
	int				nRet;
	int				FrmNum;
	DWORD			nLen;
	BOOL			bRet;
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif

	if ( Mlk_Que_RUN_getNumberOfFrames(hQue_FromRUT) > 0 ){
		tSerialMsg		SerialMsg ;
		BYTE			SerialResponse[1024] ;
		BYTE			RecvMsg[1024];		/* 受信バッファ				*/
		int				RecvLen;			/* 受信バイト数				*/

		RecvLen = Mlk_Que_RUN_getLengthOfNextFrame(hQue_FromRUT) ;
		if ( RecvLen < 0 ){
			return cEVENT_STATUS_QUO ;
		}

		nRet = Mlk_Que_RUN_getFrame(hQue_FromRUT, RecvMsg, sizeof(RecvMsg)) ;
		if ( nRet != MLKQUE_RTN_SUCCEED ){
			return cEVENT_STATUS_QUO ;
		}

		/* 電文をパースする */
		nRet = ParseSerialCommand(RecvMsg, RecvLen, &SerialMsg) ;
		if ( nRet != MLKQUE_RTN_SUCCEED ){
			return cEVENT_FAILED ;
		}

		/* コマンド種別を判断する */
		/* 解析内容にしたがって処理する */
		switch(SerialMsg.ComTyp){
			case MLKPARSE_MSGTYP_RB :
			case MLKPARSE_MSGTYP_WB :
			case MLKPARSE_MSGTYP_FB :	idx = 0;	break;	// $B

			case MLKPARSE_MSGTYP_RM :
			case MLKPARSE_MSGTYP_WM :
			case MLKPARSE_MSGTYP_FM :	idx = 1;	break;	// $W

			case MLKPARSE_MSGTYP_RH :
			case MLKPARSE_MSGTYP_WH :
			case MLKPARSE_MSGTYP_FH :	idx = 2;	break;	// $HB

			case MLKPARSE_MSGTYP_RD :
			case MLKPARSE_MSGTYP_WD :
			case MLKPARSE_MSGTYP_FD :	idx = 3;	break;	// $HW
		}

		switch(SerialMsg.ComTyp){
			case MLKPARSE_MSGTYP_RM :
			case MLKPARSE_MSGTYP_RD :
				for ( FrmNum = 0; (FrmNum * 50) < SerialMsg.NumOrEnd; FrmNum++ ){
#ifdef NB_V1
					bRet = Mlk_EmReadWord(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd) ;
#else
					bRet = Mlk_EmReadWord(idx, SerialMsg.StartAddr, SerialMsg.pWord, SerialMsg.NumOrEnd) ;
#endif
					if ( !bRet ){
						return cEVENT_FAILED ;
					}

					/* 電文を編集する */
					nLen = Mlk_BuildSerialMsg_Response_Word(&SerialMsg, FrmNum, SerialResponse) ;
					/* RUT向けキューを積む */
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_RB :
			case MLKPARSE_MSGTYP_RH :
#ifdef NB_V1
				bRet = Mlk_EmReadBit(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd) ;
#else
				bRet = Mlk_EmReadBit(idx, SerialMsg.StartAddr, SerialMsg.pWord, SerialMsg.NumOrEnd) ;
#endif
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				nLen = Mlk_BuildSerialMsg_Response_Bit(&SerialMsg, SerialResponse) ;
				nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
				if ( nRet != MLKQUE_RTN_SUCCEED ){
					return cEVENT_FAILED ;
				}
				break ;

			case MLKPARSE_MSGTYP_WM :
			case MLKPARSE_MSGTYP_WD :
				switch(SerialMsg.SumTyp){
					case 0 : case 1 :
					case 8 : case 9 :	CalcType = MLK_PTMEM_CALC_SET ;		break ;
					case 2 : case 3 :	CalcType = MLK_PTMEM_CALC_AND ;		break ;
					case 4 : case 5 :	CalcType = MLK_PTMEM_CALC_OR ;		break ;
					case 6 : case 7 :	CalcType = MLK_PTMEM_CALC_XOR ;		break ;
				}

#ifdef NB_V1
				bRet = Mlk_EmWriteWord(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd, CalcType) ;
#else
				bRet = Mlk_EmWriteWord(idx, SerialMsg.StartAddr, SerialMsg.pWord, SerialMsg.NumOrEnd, CalcType) ;
#endif
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					DWORD	nLen = Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_WB :
			case MLKPARSE_MSGTYP_WH :
#ifdef NB_V1
				bRet = Mlk_EmWriteBit(SerialMsg.StartAddr, SerialMsg.Data, SerialMsg.NumOrEnd) ;
#else
				bRet = Mlk_EmWriteBit(idx, SerialMsg.StartAddr, SerialMsg.pWord, SerialMsg.NumOrEnd) ;
#endif
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					nLen = Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_FM :
			case MLKPARSE_MSGTYP_FD :
#ifdef NB_V1
				bRet = Mlk_EmFillWord(SerialMsg.StartAddr, SerialMsg.Data[0], SerialMsg.NumOrEnd - SerialMsg.StartAddr + 1) ;
#else
				bRet = Mlk_EmFillWord(idx, SerialMsg.StartAddr, SerialMsg.pWord[0], SerialMsg.NumOrEnd - SerialMsg.StartAddr + 1) ;
#endif
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					nLen = Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;

			case MLKPARSE_MSGTYP_FB :
			case MLKPARSE_MSGTYP_FH :
#ifdef NB_V1
				bRet = Mlk_EmFillBit(SerialMsg.StartAddr, SerialMsg.Data[0], SerialMsg.NumOrEnd - SerialMsg.StartAddr + 1) ;
#else
				bRet = Mlk_EmFillBit(idx, SerialMsg.StartAddr, SerialMsg.pWord[0], SerialMsg.NumOrEnd - SerialMsg.StartAddr + 1) ;
#endif
				if ( !bRet ){
					return cEVENT_FAILED ;
				}

				if ( sd->Response ){			/* レスポンスをする設定 */
					nLen = Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(&SerialMsg, SerialResponse) ;
					nRet = Mlk_Que_RUN_storeFrame(hQue_ToRUT, SerialResponse, nLen) ;
					if ( nRet != MLKQUE_RTN_SUCCEED ){
						return cEVENT_FAILED ;
					}
				}
				break ;
		}
	}

	/* RUT向けバッファに電文がある */
	{
		BYTE	SendMsg[1024];		//送信データ
		int		SendLen;			//送信データ長

		while ( Mlk_Que_RUN_getNumberOfFrames(hQue_ToRUT) > 0 ){
			SendLen = Mlk_Que_RUN_getLengthOfNextFrame(hQue_ToRUT) ;
			if ( SendLen < 0 ){
				return cEVENT_FAILED ;
			}

			nRet = Mlk_Que_RUN_getFrame(hQue_ToRUT, SendMsg, sizeof(SendMsg)) ;
			if ( nRet != MLKQUE_RTN_SUCCEED ){
				return cEVENT_FAILED ;
			}

			/* RUTに投げる */
			if ( !Mlk_send3225(SendMsg, SendLen) ){
				return cEVENT_FAILED ;
			}
		}
	}

	return	0;
}

// 受信リングバッファに受信データを格納
int AppendRecvSerialData(
	BYTE* pData, int nLen
){
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif
	if ( (sd->sr_msgLen + nLen) > cCOMRECEIVELENMAX ){
		// リングバッファがあふれた → バッファをフラッシュする
		sd->sr_msgLen = sd->sr_msgInp = sd->sr_msgOut = 0;
		return	1;
	}
	
	if ( (sd->sr_msgInp + nLen) < cCOMRECEIVELENMAX ){
		// リングバッファ折り返し不要なので、そのままコピー
		memcpy( & sd->sr_msg[sd->sr_msgInp], rut_rbuf(), nLen );
		sd->sr_msgLen += nLen;
		sd->sr_msgInp += nLen;
	}else{
		// リングバッファの終端に届くので、終端までコピーし、折り返して残りをコピー
		int		len1 = cCOMRECEIVELENMAX - sd->sr_msgInp;
		int		len2 = nLen - len1;

		memcpy( & sd->sr_msg[sd->sr_msgInp], rut_rbuf(), len1 );
		memcpy( & sd->sr_msg[0], rut_rbuf() + len1, len2 );
		sd->sr_msgLen += nLen;
		sd->sr_msgInp += nLen;
	}

	sd->sr_msgInp &= (cCOMRECEIVELENMAX-1);
	return 0;
}

// 受信リングバッファから１バイト取り出す(FIFO出力部分で１バイトのみの出力)。
int ReadRecvSerialData(
	BYTE*	pCH
){
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif
	int		len = (cCOMRECEIVELENMAX + sd->sr_msgInp - sd->sr_msgScn) & (cCOMRECEIVELENMAX-1);

	if ( len && pCH ){
		// 取り出せるデータが有る
		*pCH = sd->sr_msg[sd->sr_msgScn++];
		sd->sr_msgScn &= (cCOMRECEIVELENMAX-1);
		return	1;
	}else{
		// 取り出せるデータが無い
		return	0;
	}
}

// 受信リングバッファから１フレーム取り出す。
int ReadFrameRecvSerialData(void){
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif
	// リングバッファから、先頭 sd->sr_ESC から 終端 sd->sr_msgScn まで取り出す。
	int		idx = sd->sr_ESC;
	int		len = 0;

	while( idx != sd->sr_msgScn ){
		sd->sr_str[len++] = sd->sr_msg[idx];
		idx++;
		idx &= (cCOMRECEIVELENMAX-1);
	}

	sd->sr_msgLen -= len;

	return	len;
}

void Mlk_recvSerial(void)
{
	int				nPos;
	int				rlen;
	BYTE			CH;
#ifdef NB_V1 //暫定
	pUnitLocalInfo	ld = gUnitLocalInfo;
	pUnitSharedInfo	sd = gUnitLocalInfo->pSharedUnitInfo;
#endif

#define		CH_ESC	0x1B	//TODO:linux

	// RUTに届いた受信データの有無を確認。
	rlen = rut_recv();
	if ( rlen > 0 ){
		// rlen>0なので、rut_rbuf()からrlenバイトの領域に、受信データが格納されている
		if ( AppendRecvSerialData( (BYTE*) rut_rbuf(), rlen ) ){
			// リングバッファがあふれた
			DBG_LOGP(("<OVF>"));
			Mlk_SendErrorMessageToHost(MLKPARSE_RTN_TIMEOUT);
			rlen = 0;
		}

		rut_rFlush();

		nPos = sd->sr_msgScn;

		/* リングバッファから受信データを１バイトずつ取り出し、メモリリンクコマンドフレームを切り出し、キューに積む*/
		while( ReadRecvSerialData(&CH) ){
			if ( sd->sr_ESC >= 0 ){
				if ( CH == CHR_CR ){
					/* CRが届いたのでコマンド１個受信完了*/
					// リングバッファからフレームを取り出す（ストレートバッファに展開）
					rlen = ReadFrameRecvSerialData();

					sd->sr_str[rlen] = 0;
					DBG_LOGP(("ESC-CR![%s]\n", sd->sr_str+1 ));

					// フレームをキューに積む
					Mlk_Que_RUN_storeFrame(hQue_FromRUT, sd->sr_str, rlen);
					sd->sr_ESC = -1;
				}else if ( CH == CHR_ESC ){
					/* CRより先にESCが届いたのでフォーマット異常とし受信データを読み捨て */
					Mlk_SendErrorMessageToHost(MLKPARSE_RTN_TIMEOUT);
					sd->sr_ESC = nPos;
				}
			}else{
				if ( CH == CH_ESC ){
					/* ESCが届いたので、これ以降をMEMLINK電文として扱う */
					sd->sr_ESC = nPos;
				}
			}

			nPos = sd->sr_msgScn;
		}
	}
}

//スレッド駆動
int		rut_receiver(void)
{
	int				nRet;

	// RUTから受信したコマンドをリングバッファに蓄積し、コマンドフレームが得られればキューに積む
	Mlk_recvSerial();

	/* RUNからの電文に対応する */
	nRet = Mlk_Do_Run_Request();
	if ( nRet ){
		return	nRet;
	}

	/* RUTからの電文に対応する */
	nRet = Mlk_Do_RUT_Request();

	return	nRet;
}

