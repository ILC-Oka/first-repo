/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#ifdef NB_V1
#else
#include <types.h>
#endif
#include <string.h>

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwSerialUtil.h>
#include <RutMethodDefs.h>

#include "MlkUnit.h"
#include "NspCommon.h"
#include "MlkCommon.h"
#include "errmsg.h"

#ifdef __FGW_LOG_REPORT__
extern pUnitLocalInfo	gUnitLocalInfo;
#endif

/*************************************************************
 *	C/FA終了コードをFINS終了コードに変換する。
 *------------------------------------------------------------
 *	戻り値 : FINS終了コード
 **************************************************************/
DWORD  HLK_SerialtoFinsEndCode(
	char *pSerialEnd,	/* SYSWAY/SYSWAY-CVの終了コード	*/
	char *pFinsEnd		/* FINSの終了コード				*/
	)
{
	int		nErrCode;	/* SYSWAY/SYSWAY-CVの終了コード */
	BYTE	byMRES;		/* FINSのMRES */
	BYTE	bySRES;		/* FINSのSRES */
	DWORD	dwRet;

	sscanf(pSerialEnd, "%2X", &nErrCode);

	/* 終了コード変換処理 */
	switch(nErrCode) {
	case 0x00:	byMRES = MRES_OK;			bySRES = SRES_OK;				break;
	case 0x01:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE4;		break;
	case 0x02:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE3;		break;
	case 0x04:	byMRES = MRES_PARA_ERR;		bySRES = SRES_ADDR_RANGE_ERR;	break;
	case 0x0B:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE1;		break;
	case 0x0C:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE2;		break;
	case 0x10:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x11:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x12:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x13:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x14:	byMRES = MRES_FORM_ERR;		bySRES = SRES_FORM_ERR;			break;
	case 0x15:	byMRES = MRES_PARA_ERR;		bySRES = SRES_START_ADDR_ERR;	break;
	case 0x18:	byMRES = MRES_FORM_ERR;		bySRES = SRES_COM_LEN_OVER;		break;
	case 0x19:	byMRES = MRES_UNIT_ERR;		bySRES = SRES_MEM_ERR;			break;
	case 0x20:	byMRES = MRES_UNIT_ERR;		bySRES = SRES_IO_SET_ERR;		break;
	case 0x23:	byMRES = MRES_DIS_WRITE;	bySRES = SRES_PROTECT;			break;
	case 0xA0:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA1:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA2:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA3:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA4:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA5:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA8:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	default:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	}
	*pFinsEnd++ = byMRES;
	*pFinsEnd++ = bySRES;
	dwRet = mMakeFinishCode(byMRES, bySRES);
	return(dwRet);
}

/***********************************************************************
 * RUTからFINSコマンド受信時のデータ格納
 *------------------------------------------------------------
 *	戻り値 : 受信予測データ数分受信済み(cRECV_TERMINATOR)
 *		   : それ以外(0)
 ***********************************************************************/
DWORD MLK_RecvSerialData(
	pMlkMsg pResponseMsg		/* COM receive data structure pointer	*/
	)
{
	DWORD	dwIndex;
	DWORD	dwMsgLen;
	DWORD	bFrameLen;
	DWORD	dwRet = cRECV_NONE;

	/* 受信データ格納位置の取得 */
	dwMsgLen = pResponseMsg->msgLen;

	/* ３バイト以上受信するまでは、受信完了のチェックはしない	*/
	if (dwMsgLen >= 3) {
		/* 受信予定バイト数の取得	*/
		switch (pResponseMsg->msg[1]) {
		case 0x01:	/* コイルの状態読み出し			*/
		case 0x02:	/* 入力リレーの状態読み出し		*/
		case 0x03:	/* 保持レジスタの内容読み出し	*/
		case 0x04:	/* 入力レジスタの内容読み出し	*/
			bFrameLen = pResponseMsg->msg[2] + 5;
			break;

		case 0x05:	/* 単一コイルの状態変更	*/
		case 0x10:	/* 保持レジスタへの書き込み	*/
			bFrameLen = 8;
			break;

		default:	/* エラーレスポンス	*/
			bFrameLen = 4;
			break;
		}

		if (dwMsgLen >= bFrameLen) {
			dwRet = cRECV_TERMINATOR;
			/* 全受信予定バイト数を受信完了した場合 */
			/* メッセージをframeに分割する		*/
			dwIndex = pResponseMsg->frameCount;
			memcpy(&pResponseMsg->frame[dwIndex], pResponseMsg->msg, (int)bFrameLen);
			pResponseMsg->frameLen[dwIndex] = bFrameLen;
			pResponseMsg->frameCount++;
			/* メッセージエリアの初期化 */
			memset((BYTE *)pResponseMsg->msg, 0, pResponseMsg->msgLen);
			pResponseMsg->msgLen = 0;
		}
	}
	else {
		/* その他の場合は有効受信データなしで終了*/
	}
	return (dwRet);
}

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

/****************************************************************************
 *	自宛て(0801:エコーバックテスト)
 *------------------------------------------------------------
 *	戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0801固定)
 ****************************************************************************/
DWORD EchoBack(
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
		return ( cEVENT_OWN_COMMAND_0801 );
	}
	if( dwDataSize <= sizeof( tFinsPduCommandCode ) ) {	/* 2Byte未満 */
		pResFins->dataSize = FgwMsgManip_makeResponse(
				pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002 */
		return ( cEVENT_OWN_COMMAND_0801 );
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

	return ( cEVENT_OWN_COMMAND_0801 );		/* EchoBack処理完了 */
}

/****************************************************************************
 *	自宛て(3225:固有インタフェースのメソッド実行)
 *------------------------------------------------------------
 *	戻り値 : 処理完了イベント
 *		   : ■AppNotifyの通知コード
 *		   :   再接続通知(cRUT_APPNOTIFY_CONNECTED)
 *		   :   切断通知  (cRUT_APPNOTIFY_DISCONNECTED)
 *		   :   ラインステータス変更通知(cRUT_APPNOTIFY_LINESTAT) (※)ありえない
 *		   : ■その他のDispID
 *		   :   Write要求(cRUT_WRITE)
 ****************************************************************************/
DWORD InterfaceMethod(
	pFinsMsg pComFins,
	pFinsMsg pResFins,
	pConvertBuffer pConvBuf
	)
{
	tFinsPduExecuteMethodCommand	*pCmdBuf;
	pRutAppNotifyParameter	pNotifyParam;
	DWORD	dwDispId;			/* DispID			*/
	WORD	wNotifyCode = 0;	/* 通知コード番号	*/
	DWORD	dwEvent = 0;		/* 発生イベント		*/
	DWORD	length;

	pCmdBuf = (tFinsPduExecuteMethodCommand*)(pComFins->data);

	/* UUID確認 */
	if ( memcmp( pCmdBuf->uuid, gUUID, cUUID_SIZE ) == 0 ){
		mBytearrayToDword( &dwDispId, (BYTE*)&pCmdBuf->dispId );
		/* DispID確認 */
		switch ( dwDispId ) {
		case cRUT_DISPID_WRITE:		/* Write */
			length = pComFins->dataSize - cUUID_SIZE - sizeof(DWORD) - 2;
			WriteRecvSerialData( pConvBuf, pCmdBuf->args, length );
			dwEvent = cEVENT_OWN_COMMAND_3225_WRITE;
			break;
		case cRUT_DISPID_APPNOTIFY: /* App Notify */
#ifdef __FGW_LOG_REPORT__
			FgwLog_report( gUnitLocalInfo->hLog, LOG_INFO, InfoAppNotify, gLogForms ,NULL, 0 , gUnitLocalInfo->cUnitProcName );
#endif
			pNotifyParam = (pRutAppNotifyParameter)pCmdBuf->args;
			wNotifyCode = GETCHANNEL(pNotifyParam->param1);
			switch ( wNotifyCode ) {
			case cRUT_NOTIFY_CONNECTED:		/* 0x0001 */
#ifdef __FGW_LOG_REPORT__
				FgwLog_report( gUnitLocalInfo->hLog, LOG_INFO, InfoAppNotifyConnected, gLogForms ,NULL, 0 , gUnitLocalInfo->cUnitProcName );
#endif
				dwEvent = cEVENT_OWN_COMMAND_3225_CONNECTED;
				break;
			case cRUT_NOTIFY_DISCONNECTED:	/* 0x0002 */
#ifdef __FGW_LOG_REPORT__
				FgwLog_report( gUnitLocalInfo->hLog, LOG_INFO, InfoAppNotifyDisconnected, gLogForms ,NULL, 0 , gUnitLocalInfo->cUnitProcName );
#endif
				dwEvent = cEVENT_OWN_COMMAND_3225_DISCONNECTED;
				break;
			case cRUT_NOTIFY_LINESTAT:		/* 0x0003 */
#ifdef __FGW_LOG_REPORT__
				FgwLog_report( gUnitLocalInfo->hLog, LOG_INFO, InfoAppNotifyLinestat, gLogForms ,NULL, 0 , gUnitLocalInfo->cUnitProcName, GETCHANNEL(pNotifyParam->param2) );
#endif
				dwEvent = cEVENT_OWN_COMMAND_3225_LINESTAT;
				break;
			default:
#ifdef __FGW_LOG_REPORT__
				FgwLog_report( gUnitLocalInfo->hLog, LOG_WARNING, WarnAppNotifyCode, gLogForms ,NULL, 0 , gUnitLocalInfo->cUnitProcName, (int)wNotifyCode );
#endif
				break;
			}
			break;
		default:
#ifdef __FGW_LOG_REPORT__
			FgwLog_report( gUnitLocalInfo->hLog, LOG_WARNING, WarnDispID, gLogForms ,NULL, 0 , gUnitLocalInfo->cUnitProcName, (int)dwDispId );
#endif
			break;
		}
	}

	return ( dwEvent );
}
