/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
//#include <sysglob.h>
#include <sys/types.h>
#include <time.h>	/*CLOCKS_PER_SEC*/
#include <sys/time.h>	/*gettimeofday*/
#include <string.h>

#include <finsgw.h>
#include <FgwConfig.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>

#include "Multi_Unit.h"
#include "Multi_Common.h"
#include "Multi_Profile.h"
#include "errmsg.h"

//msec単位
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

int checkTicks(DWORD old, DWORD now, DWORD diff)
{
	long	tc;

	if ( now < old ){
		tc = old - now;
		tc %= 100000000L;
	}else{
		tc = now - old;
	}

	return ( tc >= diff );
}

/****************************************************************************
 *	自宛て(0501:コントローラ情報の読出し)
 *------------------------------------------------------------
 *	戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0501固定)
 ****************************************************************************/
DWORD Multi_ControllerInfo(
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
		return	cEVENT_OWN_COMMAND_0501;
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

	return	cEVENT_OWN_COMMAND_0501; /* Multi_ControllerInfo処理完了 */
}

/****************************************************************************
 *	自宛て(0801:エコーバックテスト)
 *------------------------------------------------------------
 *	戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0801固定)
 ****************************************************************************/
DWORD Multi_EchoBack(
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
		return	cEVENT_OWN_COMMAND_0801;
	}

	if( dwDataSize <= sizeof( tFinsPduCommandCode ) ) {	/* 2Byte未満 */
		pResFins->dataSize = FgwMsgManip_makeResponse(
				pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002 */
		return	cEVENT_OWN_COMMAND_0801;
	}

	/* FINSコマンドのデータ保持 */
	memcpy ( &command, pComFins->data, sizeof( tFinsPduCommandCode ) );	/* MRC, SRC */
	nTestDataSize = dwDataSize - sizeof( tFinsPduCommandCode );
	memcpy ( data, &pComFins->data[2], nTestDataSize );					/* エコーバックデータ */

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

	return	cEVENT_OWN_COMMAND_0801;		/* Multi_EchoBack処理完了 */
}

/*************************************************************
 *	送受信用データ領域(一時記憶エリア)のクリア
 **************************************************************/
void Multi_ClearConvertBuffer(
	int nArea
	)
{
	if ( nArea & cFINSCOMMAND_BACKUP )	 	memset( (char*)&(sd.finsCommand), 0, sizeof( tFinsMsg ) );
	if ( nArea & cFINSRESPONSE_BACKUP ) 	memset( (char*)&(sd.finsResponse), 0, sizeof( tFinsMsg ) );
	if ( nArea & cSERIALCOMMAND_BACKUP )	memset( (char*)&(sd.serialCommand), 0, sizeof( tMultiMsg ) );
	if ( nArea & cSERIALRESPONSE_BACKUP )	memset( (char*)&(sd.serialResponse), 0, sizeof( tMultiMsg ) );
	if ( nArea & cNODEP_BACKUP ){
		if ( sd.nodep ) {
			sd.nodep = 0;
		}
	}
}

/*************************************************************
 *	Finsコマンドデータ領域(一時記憶エリア)の設定
 **************************************************************/
void Multi_SetFinsCommand(
	pFinsMsg pComFins
	)
{
	memcpy( &(sd.finsCommand), pComFins, sizeof( tFinsMsg ) );
}

/*************************************************************
 *	Finsレスポンスデータ領域(一時記憶エリア)の設定
 **************************************************************/
void Multi_SetFinsResponse(
	pFinsMsg pResFins
	)
{
	memcpy( &(sd.finsResponse), pResFins, sizeof( tFinsMsg ) );
}

/*************************************************************
 *	Serialコマンドデータ領域(一時記憶エリア)の設定
 **************************************************************/
void Multi_SetSerialCommand(
	pMultiMsg	pComMsg
	)
{
	memcpy( &(sd.serialCommand), pComMsg, sizeof( tMultiMsg ) );
}
/*************************************************************
 *	Serialレスポンスデータ領域(一時記憶エリア)の設定
 **************************************************************/
void Multi_SetSerialResponse(
	pMultiMsg	pResMsg
	)
{
	memcpy( &(sd.serialResponse), pResMsg, sizeof( tMultiMsg ) );
}

/*************************************************************
 *	送信中フラグの設定
 **************************************************************/
void Multi_SetDuringSend(
	BOOL flag			/* TRUE:送信中 FALSE:送信中でない */
	)
{
	sd.trans = flag;
}

/*************************************************************
 *	送信中フラグの取得
 **************************************************************/
BOOL Multi_GetDuringSend()
{
	/* TRUE:送信中	 FALSE:送信中でない */
	return ( sd.trans );
}

/****************************************************************************
 *	Appからのコマンド受信
 ****************************************************************************/
DWORD Multi_RecvCommandFromApp( void )
{
	tFinsMsg		RecvFins;			/* 受信バッファ							*/
	tFinsMsg		SendFins;			/* 送信バッファ							*/
	BOOL			bLoop	= FALSE;	/* ループ条件							*/
	DWORD			dwEvent;			/* イベント変数(受信した際のイベント)	*/


	while ( bLoop == FALSE ) {
		/* メッセージ格納エリアの初期化 */
		RecvFins.dataSize = 0;
		SendFins.dataSize = 0;

		/* Appからのコマンド要求を期待 */
		dwEvent = Multi_FinsReceiver( &RecvFins, INFINITE );

#ifdef __DEBUG__
		{
			int		iLoop;

			DBGP(("Line:%d RecvFromApp(%d):",__LINE__,RecvFins.dataSize));
			for( iLoop=0; iLoop<RecvFins.dataSize; iLoop++ ){
				DBGP(("%02X ",RecvFins.data[iLoop]));
			}
			DBGP(("\n"));
		}
#endif

		switch( dwEvent ){
		/* 自宛てコマンド */
		case cEVENT_OWN_COMMAND:
			/* 自宛てコマンド処理 */
			dwEvent = Multi_FinsOwnCommand( &RecvFins, &SendFins );
			break;

		/* 他宛てコマンド */
		case cEVENT_OTHER_COMMAND:
			/* レスポンス生成時に使用するためコマンドを待避	*/
			Multi_ClearConvertBuffer( cALL_BACKUP );
			Multi_SetFinsCommand( &RecvFins );

			/* リトライ回数の初期化 */
			sd.retryCnt = 0;
			/* 送信中とする */
			Multi_SetDuringSend( TRUE );
			/* 外部へのコマンド発行時のTicksを格納 */
			Multi_StartRutTime();
			bLoop = TRUE;	/* 次の状態遷移(Fins → Serial変換)へ */
			break;

		case cEVENT_RECV_SIGNAL:	/* シグナル発生 */
			bLoop = TRUE;
			break;

		default:					/* その他は、無処理 */
			break;
		}
	}

	return ( dwEvent );
}

/****************************************************************************
 *	Appへレスポンス送信
 ****************************************************************************/
int Multi_SendResponseToApp( void )
{
	BOOL	bNeedResponse;	/* レスポンス必要 / 不必要判定フラグ */
	int		nRet = 0;

	/* レスポンス必要 / 不必要確認 */
	bNeedResponse = mIsNeedResponse( &(sd.finsCommand.head) );
	if ( bNeedResponse == TRUE ){

#ifdef __DEBUG__
		{
			int		iLoop;

			DBGP(("SendResponseToApp(%d):", sd.finsResponse.dataSize));
			for( iLoop=0; iLoop < sd.finsResponse.dataSize; iLoop++ ){
				DBGP(("%02X ", sd.finsResponse.data[iLoop]));
			}
			DBGP(("\n"));
		}
#endif

		/* Finsレスポンスの送信 */
		nRet = Fins_sendData( sd.hFinsReceiver, &(sd.finsResponse.head), sd.finsResponse.data, sd.finsResponse.dataSize );
		if ( nRet != sd.finsResponse.dataSize )
			nRet = -1;	/* 送信サイズが一致しない場合、エラーとする */
	}

	/* 一時待避用バッファのクリア */
	Multi_ClearConvertBuffer( cALL_BACKUP );

	/* 送信中解除 */
	Multi_SetDuringSend( FALSE );

	return( nRet );
}

/*************************************************************
 *	RUTからの受信 : 待ち時間
 *------------------------------------------------------------
 *	戻り値 : 受信データ長 (０ならタイムアウト)
 **************************************************************/
DWORD Multi_RecvSerialData(void)
{
	DWORD	len;

	rut_rFlush();
	len = rut_recv();

	if ( len > 0 ) {
		memcpy( sd.serialResponse.msg + sd.serialResponse.msgLen, rut_rbuf(), len );
		sd.serialResponse.msgLen += len;

#ifdef __DEBUG__
		{
			int		iLoop;
			DBGP(("Line:%d RecvRUT(%lu):",__LINE__,len));
			for( iLoop=0; iLoop<len; iLoop++ ){
				DBGP(("%02X ",sd.serialResponse.msg[iLoop]));
			}
			DBGP(("\n"));
		}
#endif
	}

	return	len;
}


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
DWORD Multi_FinsReceiver(
	pFinsMsg	pRecvFins,
	DWORD		dwTimeOut
	)
{
	DWORD		dwEvent = 0;
	BOOL		bOwn = FALSE;
	BOOL		bCommand = FALSE;


	pRecvFins->dataSize = Fins_receiveData(	sd.hFinsReceiver, &(pRecvFins->head), pRecvFins->data, sizeof(pRecvFins->data), dwTimeOut );
	/* シグナル発生確認 */
	if(sd.signalOccurred == TRUE){
		dwEvent = cEVENT_RECV_SIGNAL;
		sd.signalOccurred = FALSE;
		DBGP(("[FinsReceiver] exitFlag ON.\n"));
	} else {
		if ( pRecvFins->dataSize > 0 ){
			if ( C_PROTOCOL_FINS == pRecvFins->head.gwPci.usProtoType ) {
				bOwn = Fins_IsOwnMessage( sd.hFinsReceiver, &(pRecvFins->head) );
				bCommand = mIsFinsCommand( &(pRecvFins->head) );
				if (( bOwn == TRUE ) && ( bCommand == TRUE))	dwEvent = cEVENT_OWN_COMMAND;
				if (( bOwn == TRUE ) && ( bCommand == FALSE))	dwEvent = cEVENT_OWN_RESPONSE;
				if (( bOwn == FALSE ) && ( bCommand == TRUE))	dwEvent = cEVENT_OTHER_COMMAND;
				if (( bOwn == FALSE ) && ( bCommand == FALSE))	dwEvent = cEVENT_OTHER_RESPONSE;
			}
		} else {
			/* タイムアウト発生 */
			dwEvent = cEVENT_RECV_TIMEOUT;
		}
	}
	return	dwEvent;
}

/****************************************************************************
 *	自宛てコマンド受信処理
 * 戻り値 : TRUE  : 送信必要(自宛てコマンド)
 *			FALSE : 送信不要(自宛てレスポンス)
 ****************************************************************************/
DWORD Multi_FinsOwnCommand(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins
)
{
	BYTE			*command		= pComFins->data;
	DWORD			dwEvent			= 0;		/* 完了処理内容 */
	BOOL			bNeedResponse;


	/* レスポンス必要 / 不必要確認 */
	bNeedResponse = mIsNeedResponse( &(pComFins->head) );

	switch ( mMakeCommandCode( command[0], command[1] ) ) {
		case 0x0501:	/* Appからの受信 */
			dwEvent = Multi_ControllerInfo(pComFins, pResFins);
			break;
		case 0x0801:	/* Appからの受信 */
			dwEvent = Multi_EchoBack(pComFins, pResFins);
			break;

		default:
			pResFins->dataSize = FgwMsgManip_makeResponse(	pComFins->data, pResFins->data, 
															MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
			break;
	}

	if ( bNeedResponse == TRUE ) {
		/* レスポンス生成 */
		FinsHead_composeResponse( &(pComFins->head), &(pComFins->head) );
		memcpy( &(pResFins->head), &(pComFins->head), sizeof(FINSHEAD) );
		if ( pResFins->head.finsPci.SA1 == C_FINS_PCI_DA1_BROADCAST ) {
			pResFins->head.finsPci.SA1 = sd.MyAddr.byNodeAddr;
		}

#ifdef MVEN_MSG_DUMP
	{
		int				iLoop;

		DBGPRN(("SendOwnCommandRes(%d):",pResFins->dataSize));
		for( iLoop=0; iLoop<pResFins->dataSize; iLoop++ ){
			DBGPRN(("%02X ",pResFins->data[iLoop]));
		}
		DBGPRN(("\n"));
	}
#endif
		/* FINS送信 */
		Fins_sendData( sd.hFinsReceiver, &(pResFins->head), pResFins->data, pResFins->dataSize );
		/* (※)Appへの正常レスポンス(0501,0801)送信エラーの場合、現在の処理を継続する */
	}

	return ( dwEvent );
}


/****************************************************************************
 *	RUTへの送信データ書込関数
 *	(※)msg → frameへ格納する。
 ****************************************************************************/
void Multi_WriteSendSerialData(
	pMultiMsg	pSerialMsg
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
	memcpy( &(pSerialMsg->frame[dwIndex][0]), pSerialMsg->msg, dwTotalLen);

	/* 送信コマンド数のインクリメント */
	dwIndex++;
	pSerialMsg->frameCount = dwIndex;

	/* メッセージバッファのクリア */
	memset( pSerialMsg->msg, 0, pSerialMsg->msgLen );
	pSerialMsg->msgLen = 0;

#ifdef MVEN_MSG_DUMP
	{
		int		iLoop;
		DBGPRN(("Line:%d SerialSendFrame[%lu](%lu):",__LINE__,dwIndex-1,dwTotalLen));
		for( iLoop=0; iLoop<dwTotalLen; iLoop++ ){
			DBGPRN(("%02X ",pSerialMsg->frame[dwIndex-1][iLoop]));
		}
		DBGPRN(("\n"));
	}
#endif
}


/****************************************************************************
 *	レスポンス生成
 ****************************************************************************/
void Multi_MakeResponseHeader(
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
		pResFins->dataSize = FgwMsgManip_makeResponse2(
					pResFins->data, pResFins->data, dwEndCode);
		/* 中継異常時の処理 */
		if ( MRES_BIT_RELAYERROR & HIWORD(dwEndCode) ){
			pResFins->data[4] = sd.MyAddr.byNetAddr;
			pResFins->data[5] = sd.MyAddr.byNodeAddr;
			pResFins->dataSize += 2;
		}
	}

	FinsHead_composeResponse( &(pComFins->head), &(pComFins->head) );
	memcpy( &(pResFins->head), &(pComFins->head), sizeof( FINSHEAD ));

	if ( mIsBroadcast( &pResFins->head )) {
		pResFins->head.finsPci.SA1 = sd.MyAddr.byNodeAddr;
	}
}

/*************************************************************
 *	RUT間のタイムアウト値(ms)を取得し、タイムアウトしていないか確認する
 *------------------------------------------------------------
 *	戻り値 : ０はタイムアウト、１は未タイムアウト
 *------------------------------------------------------------
 *	補足説明：シリアルコマンドを送信してからの残り時間を計測する
 **************************************************************/
DWORD Multi_CheckRutTime(void)
{
	DWORD			dwRutTime;
	DWORD			ticks;

	/* 外部へのコマンド発行時からの経過Ticksでタイムアウトを判断 */
	ticks = getTicks();
	dwRutTime = ticks - sd.startTicks;
	if ( dwRutTime >= sd.timeOut){
		return	0;		/* タイムアウト */
	}

	return	1;
}

void Multi_StartRutTime(void)
{
	sd.startTicks = getTicks();
}

#ifdef MVEN_MSG_DUMP
/****************************************************************************
 *	バッファダンプ
 ****************************************************************************/
void Multi_dispBufDump( BYTE *buf,int len )
{
	BYTE	c;
	int		i,j;

	puts( "ADDR  0  1  2  3  4  5  6  7   8  9  A  B  C  D  E  F      ASCII" );
	puts( "-----------------------------------------------------------------------" );
	for ( i=0; i<len; i+=16 ) {
		DBGPRN(( "%04X:",i ));
		for ( j=0; j<16; j++ ) {
			DBGPRN(( "%02X ",*(buf+j) ));
			if ( j == 7 ) DBGPRN(( " " ));
		}
		for ( j=0; j<16; j++ ) {
			c = *(buf+j);
			if ( c < 0x20 || c > 0x7f ) {
				DBGPRN(( "." ));
			} else {
				DBGPRN(( "%c",c ));
			}
		}
		buf += 16;
		puts( "" );
	}
}
#endif

tFgwLogMessageForm gLogForms[] =
{
	{ ErrArgment,		"[%s] Error : Argument mismatch.(argc = %d, argv[0] = %s)" },
	{ ErrUnitID,		"[%s] Error : my UnitID (%d)" },
	{ ErrNodeID,		"[%s] Error : my NodeID (%d)" },
	{ ErrFinsNew,		"[%s] Error : Fins_new failed.(%s)" },
	{ ErrConnectRut,	"[%s] Error : It didn't connect with RUT."}, 
	{ ErrConnectSend,	"[%s] Error : It failed to the transmission of connect (to Rut)."}, 
	{ ErrDisConnectRut,	"[%s] Error : It didn't disconnect with RUT."}, 
	{ ErrDisConnectSend,"[%s] Error : It failed to the transmission of disconnect (to Rut)."},
	{ ErrSetComParam,	"[%s] Error : A communication condition wasn't set up."}, 
	{ ErrSetComParamSend,"[%s] Error : It failed to the transmission of setcomparam (to Rut)."},
	{ ErrFinsNet,		"[%s] Error : Fins_changeNetworkProvider failed." },
	{ ErrSetPriority,	"[%s] Error : Fgw_setPriority failed." },
	{ ErrNotExistUnit,	"[%s] Error : Not exist unit." },
	{ ErrNotExistRUTName,"[%s] Error : Not exist RemoteUART.(Name:%s)" },
	{ ErrLogFgwShmem_new,"[%s] Error : FgwShmem_new faild." },
	{ WarnMallocConvertTable,	"[%s] Warning : No RAM available(malloc ConvertTable)." },
	{ WarnNotExistSectionNetworkTable,	"[%s] Warning : Section is not registered to Network Table" },
	{ WarnNotExistDataNetworkTable,		"[%s] Warning : The node is not registered to Network Table" },
	{ WarnFileOpenConvertTable,	"[%s] Warning : convert table don't exist, or don't open." },
	{ WarnFileReadConvertTable,	"[%s] Warning : convert table can't read. (section num)" },
	{ WarnFileOpenNetworkTable,	"[%s] Warning : NetTable don't exist, or don't open." },
	{ WarnComParameter,	"[%s] Warning : The COM parameter is wrong.(%s)" },
	{ WarnNetTblPath,	"[%s] Warning : Not found NetTblPath section." },
	{ WarnDataPath,		"[%s] Warning : Not found DataPath section." },
	{ WarnNetID,		"[%s] Warning : my NetID.(%d)" },
	{ WarnTimeOut,		"[%s] Warning : Timeout value (%s)" },
	{ WarnRetryCount,	"[%s] Warning : Retry count (%s)" },
	{ WarnRetryOver,	"[%s] Warning : Retry count over. (%d)" },
	{ WarnRecvSignal,	"[%s] Warning : receive signal" },
	{ WarnFinsNode,		"[%s] Warning : to FinsNode address(line:%d)" },
	{ WarnGokiNo,		"[%s] Warning : Goki number don't convert to numeric(line:%d)" },
	{ WarnProtocolType,	"[%s] Warning : Protocol type don't defined.(line:%d)" },
	{ WarnNotExistPLC,	"[%s] Warning : PLC type don't defined.(line:%d)" },
	{ WarnNodeDuplicate,"[%s] Warning : FinsNode address already used.(NodeID = %d)" },
	{ WarnAppNotifyCode,"[%s] Warning : It didn't understand notify code.(AppNotify Code = 0x%X)" },
	{ WarnDispID,		"[%s] Warning : It didn't understand dispID.(DispID = 0x%X)" },
	{ WarnResponseFinsSend,"[%s] Warning : It failed to the transmission of fins response (to App)."},
	{ WarnDelimitorSend,"[%s] Warning : It failed to the transmission of Delimitor (to Rut)."},
	{ WarnCommandSend,"[%s] Warning : It failed to the transmission of command (to Rut)."},
	{ WarnAbortCommandSend,"[%s] Warning : It failed to the transmission of Abort command (to Rut)."},
	{ InfoStartReceiver,"[%s] Info : start to running." },
	{ InfoConnectRut,	"[%s] Info : It connected with RUT."}, 
	{ InfoSetComParam,	"[%s] Info : A communication condition was set up."}, 
	{ InfoDisconnectRut,"[%s] Info : It disconnected with RUT."}, 
	{ InfoRecvFins,		"[%s] Info : FINS message was received."}, 
	{ InfoSendFins,		"[%s] Info : FINS message was transmitted."}, 
	{ InfoRecvSerial,	"[%s] Info : Serial message was received."}, 
	{ InfoSendSerial,	"[%s] Info : Serial message was transmitted."}, 
	{ InfoConvFinsToSerial,"[%s] Info : FINS message was transformed into serial message."}, 
	{ InfoStopReceiver,	"[%s] Info : stop to running." },
	{ InfoAppNotify,	"[%s] Info : AppNotify message was received." },
	{ InfoAppNotifyConnected,	"[%s] Info : AppNotify(Connected) message was received." },
	{ InfoAppNotifyDisconnected,"[%s] Info : AppNotify(Disconnected) message was received." },
	{ InfoAppNotifyLinestat,	"[%s] Info : AppNotify(Linestat) message was received.(Param2 = 0x%X)" },
	{ eLogEnd, NULL }
};

