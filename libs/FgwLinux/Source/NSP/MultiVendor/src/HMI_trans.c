/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2005
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stddef.h>
//#include <sysglob.h>
#include <finspdu.h>
#include <FinsResp.h>

#include "Multi_Unit.h"
#include "Multi_Trans.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"
#include "HMI_Trans.h"
#include "HMI_Proc.h"

extern	tHMI_ConnectRetryTbl	g_HMICntRetryInfo;	/* 接続確認コマンドのリトライ情報 */

extern		DWORD HMI_SetResponseCmd(void);
extern		DWORD HMI_RecvRutResponse(	DWORD	dwTimeOut	);


/****************************************************************************/
/*	HMI_Deco(Finsに変換)												*/
/****************************************************************************/
DWORD HMI_Deco(void)
{
	DWORD	dwRet;


	/* シリアルからFINSへの変換 */
	dwRet = HMI_SerialtoFINS();

	/* 通信エラー中にFINS0101,0102,2301が要求された為、FINS0501を強制実行した場合 */
	if( g_HMICntRetryInfo.finsMsg.bFlg == TRUE ){
		/* [CProcにエラー復帰する]or[本来のMsgを再実行する]を判定・処理する */
		return	HMI_SetBackFinsMsg();
	}

	/* 正常系シーケンスの場合 */
	/* FINSヘッダ生成 */
	Multi_MakeResponseHeader( &sd.finsCommand,  &sd.finsResponse, dwRet );

	/* 次状態(Fins送信(to App))へ遷移 */
	return	M_SEND_FINS;
}

/****************************************************************************/
/*	HMI_ConvSerial(上位リンクコマンドに変換)								*/
/****************************************************************************/
DWORD HMI_Enc(void)
{
	DWORD	dwRet;


	/* FINSコマンドから上位リンクコマンドへの変換 */
	dwRet = HMI_FINStoSerial();

	if(dwRet != 0){
		/* dwRetにエラーレスポンス用の終了コードが格納されている */
		Multi_MakeResponseHeader( &sd.finsCommand, &sd.finsResponse, dwRet );
		/* 次状態(異常によりFINS送信(to App))へ遷移 */
		return	M_SEND_FINS;
	}

	/* 次状態(正常により上位リンクコマンドを送信(to RUT))へ遷移 */
	return	M_SEND_SERIAL;
}

/****************************************************************************/
/*	HMI_SendSerial(上位リンクコマンド送信(to RUT))						*/
/****************************************************************************/
DWORD HMI_TxS(void)
{
	DWORD	dwNextMode;
	DWORD	dwRet;
	BYTE	*sendData;
	size_t	size;


	/* 次の送信データを取得する。 */
	dwRet = Multi_GetSendSerialData( &sendData, &size);

	/* 送信するデータに応じた次の状態を決定する。 */
	switch( dwRet ){
		/* RUTに送信するデータが存在した場合 */
		case cSEND_TERMINATOR:
			/* RUTにコマンド送信 */
			dwNextMode = HMI_SendCmdToRut( sendData, size );
			break;

	case cSEND_NONE:
	default:
		/* 送信/受信を繰返し、送信データが存在しないため、	*/
		/* 既にレスポンスがある状態に遷移している			*/
		/* 次状態(Finsに変換)へ遷移 */
		dwNextMode = M_CONV_FINS;
		DBGP(("Line:%d SendSerial finished.\n",__LINE__));
		break;
	}

	return( dwNextMode );
}

/****************************************************************************/
/*	HMI_RecvSerial(上位リンクコマンド受信(from RUT))						*/
/****************************************************************************/
DWORD HMI_RxS(void)
{
	DWORD			dwNextMode;
	DWORD			len;

	/* RUTからのレスポンス受信&グローバルMsgに格納 */
	len = HMI_RutReceiver();
	if ( len > 0 ){
		/* RUTからのレスポンスをCheck */
		dwNextMode = HMI_SetResponseCmd();
	}else{
		/* タイムアウト */
		/* 次状態(エラー時処理)へ遷移 */
		dwNextMode = M_ERROR;
	}

	return	dwNextMode;
}

/****************************************************************************/
/*	HMI_Error(エラー時処理)													*/
/****************************************************************************/
DWORD HMI_Error(void)
{
	/* 通信エラー中FLGをON */
	g_HMICntRetryInfo.bErrFlg = TRUE;

	DBGP(("Line:%d HMI_Error called.\n",__LINE__));

	/* 共通エラー処理を実行 */
	return	m_Error();
}

