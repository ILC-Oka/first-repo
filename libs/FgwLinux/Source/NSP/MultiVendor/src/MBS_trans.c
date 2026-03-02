/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2005
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <time.h>
//#include <stddef.h>
//#include <sysglob.h>
#include <string.h>
#include <finspdu.h>
#include <FinsResp.h>

typedef	long	int32;
typedef unsigned long	u_int32;

#include "Multi_Unit.h"
#include "Multi_Trans.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"
#include "MBS_Trans.h"
#include "MBS_Proc.h"

extern	long			g_MBSCmdDelay;		/* コマンド送信ディレイ */
extern	BYTE			gRecvOTHER_FINS2804;/* FINS2804他宛て受信フラグ */

extern		void MBS_ReadProfile_Hosttbl(void);
extern		void wait_ms(int msec);

/****************************************************************************/
/*	MBS_ConvFins(Finsコマンドに変換)										*/
/****************************************************************************/
DWORD MBS_Deco(void)
{
	DWORD	dwNextMode;
	DWORD	dwRet;


	/* 状態遷移の初期化 */
	dwNextMode = sd.nspMode;

	/* シリアルからFINSへの変換 */
	dwRet = MBS_SerialtoFINS();

	/* 正常系シーケンスの場合 */
	/* FINSヘッダ生成 */
	Multi_MakeResponseHeader( &sd.finsCommand,  &sd.finsResponse, dwRet );

	/* 次状態(Fins送信(to App))へ遷移 */
	dwNextMode = M_SEND_FINS;

	return( dwNextMode );
}
/****************************************************************************/
/*	MBS_ConvSerial(MBSコマンドに変換)										*/
/****************************************************************************/
DWORD MBS_Enc(void)
{
	DWORD	dwNextMode;
	DWORD	dwRet;


	/* 状態遷移の初期化 */
	dwNextMode = sd.nspMode;

	/* FINSコマンドから上位リンクコマンドへの変換 */
	dwRet = MBS_FINStoSerial();

	if(dwRet == 0){
		/* 次状態(正常により上位リンクコマンドを送信(to RUT))へ遷移 */
		dwNextMode = M_SEND_SERIAL;
	}
	else{
		/* dwRetにエラーレスポンス用の終了コードが格納されている */
		Multi_MakeResponseHeader( &sd.finsCommand,  &sd.finsResponse, dwRet );
		/* 次状態(異常によりFINS送信(to App))へ遷移 */
		dwNextMode = M_SEND_FINS;
	}

	return( dwNextMode );
}


/****************************************************************************/
/*	MBS_RecvSerial(MBSコマンド受信待ち(from RUT))							*/
/****************************************************************************/
/* rv * date     * reason
 ****************************************************************************
 *<MD>*2008/01/17* Modbus対応										TCS 若森
 ****************************************************************************/
DWORD MBS_RxS( void )
{
	DWORD	dwNextMode;
	DWORD	dwRet;	/* <MD> */
	BOOL	bReturn;
	BYTE	slaveId;
	int		len;

	/* 状態遷移の初期化 */
	dwNextMode = sd.nspMode;

	/* 送信したシリアルコマンドのスレーブアドレスを取得 */
	slaveId = MBS_GetSlaveAddr( &(sd.serialCommand) );
	/* スレーブアドレスが0の場合 */
	if( slaveId == 0 ){
		DBGP(("Line:%d SlaveId=%02X: non response.\n",__LINE__,slaveId));
		/* レスポンスコマンドが存在しないので、無条件OKとする */
		MBS_MakeResponseHeader( &sd.finsCommand, &sd.finsResponse, mMakeFinishCode(MRES_OK,SRES_OK) );
		/* Fins送信状態に遷移 */
		return( M_SEND_FINS );
	}


	/* RUTからのレスポンス受信 */
	len = Multi_RecvSerialData();

	if ( len > 0 ){
		if((sd.finsCommand.data[0] == 0x28 ) && (sd.finsCommand.data[1] == 0x04 )){
			/* FINS2804の場合は受信完了のチェック方法が異なる */
			bReturn = MBS_CheckRecvComp_2804( &sd.serialResponse );
			if( bReturn ){
				/* 正常に受信を完了したため、次フレーム抽出 */
				Multi_NextSendSerialData();
				/* 次状態(上位リンクコマンド送信(to RUT))へ遷移 */
				dwNextMode = M_SEND_SERIAL;
			}
			else{
				/* 無処理 継続して受信を行う */
			}
		}
		else{
			/* 受信が完了したかどうかの処理 */
			dwRet = MBS_RecvSerialData( &sd.serialResponse, &sd.serialCommand );
			if( dwRet == 1 ){
/* <MD> ↑ */
				/* 受信完了 */
				bReturn = MBS_CheckResponse( &sd.serialResponse );
				if (bReturn == TRUE) {
					/* 正常に受信を完了したため、次フレーム抽出 */
					Multi_NextSendSerialData();
					/* 次状態(上位リンクコマンド送信(to RUT))へ遷移 */
					dwNextMode = M_SEND_SERIAL;
				}
				else {
					/* コマンドフォーマット異常をAppに通知 */
					Multi_MakeResponseHeader(&sd.finsCommand, &sd.finsResponse,
										mMakeFinishCode(MRES_UNIT_ERR, SRES_CHK_ERR)); /* 0x2502 */
					/* 次状態(Fins送信(to App))へ遷移 */
					dwNextMode = M_SEND_FINS;
				}
/* <MD> ↓ */
			}
			else if( dwRet == mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR)){
				/* コマンドフォーマットエラーをAppに通知 : 0x1004 */
				Multi_MakeResponseHeader( &sd.finsCommand, &sd.finsResponse, dwRet );
				/* 次状態(Fins送信(to App))へ遷移 */
				dwNextMode = M_SEND_FINS;
/* <MD> ↑ */
			}
			else{
				/* 無処理 継続して受信を行う */
			}
		}
	}else{
		if ( 0 == Multi_CheckRutTime() ){
			/* タイムアウト */
			/* 次状態(エラー時処理)へ遷移 */
			dwNextMode = M_ERROR;
		}
	}

	return	dwNextMode;
}

/****************************************************************************/
/*	MBS_CommParam(RUT通信条件設定)										    */
/****************************************************************************/
DWORD MBS_Para(void)
{
	DWORD		dwNextMode;

	dwNextMode = m_Para();
	if ( M_RECV_FINS == dwNextMode ){		
		if ( 0 != rut_setRS485flag(1) ){	/* シリアルドライバの制御 485対策 */
			/* 次状態(異常によりRUT切断処理)へ遷移 */
			return	M_DISCONNECT;
		}
	}

	return	dwNextMode;
}

/****************************************************************************
 *	MBS_Initial(Unit初期化処理)
 ****************************************************************************/
/* rv * date     * reason
 ****************************************************************************
 *<MD>*2008/01/11* Modbus対応										TCS 若森
 ****************************************************************************/
DWORD MBS_Ini(void)
{
	DWORD dwNextMode;


	/* マルチの処理を実行 */
	dwNextMode = m_Ini();

	/* コマンド送信ディレイ */
	g_MBSCmdDelay = MBS_GetCmdDelay();

	DBGP(("Line:%d MBS Command Delay = %ld(msec)\n",__LINE__,g_MBSCmdDelay));

	/*2006.10.03 最上 安川MP対応*/
	MBS_SetConvertInfo();

/* <MD> ↓ */
	/* INIファイル設定値読込(HostTable.ini) */
	MBS_ReadProfile_Hosttbl();
/* <MD> ↑ */

	return	dwNextMode;
}

/****************************************************************************/
/*	上位リンクコマンド送信(to RUT))											*/
/****************************************************************************/
DWORD MBS_TxS(void)
{
	DWORD	dwNextMode;
	DWORD	dwRet;
	int		nRet;
	BYTE	*sendData;
	size_t	size;

	/* 状態遷移の初期化 */
	dwNextMode = sd.nspMode;

	/* 次の送信データを取得する。 */
	dwRet = Multi_GetSendSerialData( &sendData, &size );

	/* 送信するデータに応じた次の状態を決定する。 */
	switch( dwRet ){
		/* RUTに送信するデータが存在した場合 */
		case cSEND_TERMINATOR:
			DBGP(("Line:%d wait %ld(msec).\n",__LINE__,g_MBSCmdDelay));
			/* コマンドは、24bit+10msecのディレイが必要(マニュアル参照) */
			wait_ms( g_MBSCmdDelay );

			/* RUTにコマンド送信 */
			nRet = rut_send( sendData, size);
			if ( nRet < 0 ){
				FgwLog_report( ld.hLog, LOG_WARNING, WarnCommandSend, gLogForms ,NULL, 0 , ld.cUnitProcName );
				/* 次状態(エラー時処理)へ遷移 */
				return	M_ERROR;
			}

			/* 次状態(上位リンクコマンド受信(from RUT))へ遷移 */
			dwNextMode = M_RECV_SERIAL;			
			break;

	case cSEND_NONE:
	default:
		/* 送信/受信を繰返し、送信データが存在しないため、	*/
		/* 既にレスポンスがある状態に遷移している			*/
		/* 次状態(Finsに変換)へ遷移 */
			dwNextMode = M_CONV_FINS;
		break;
	}

	return	dwNextMode;
}

/****************************************************************************
	MBS_RecvFins(Fins受信(from App))
 ****************************************************************************/
/* rv * date     * reason
 ****************************************************************************
 *    *2008/01/21* 新規		Modbus対応								TCS 若森
 ****************************************************************************/
DWORD MBS_RxF(void)
{
	DWORD			dwNextMode;
	DWORD			dwEvent;


	/* 状態遷移の初期化 */
	dwNextMode = sd.nspMode;

	/* アプリケーションからのコマンド受信 */
	dwEvent = MBS_RecvCommandFromApp();

	switch ( dwEvent ) {
	/* 他宛てコマンド */
	case cEVENT_OTHER_COMMAND:
#ifdef __FGW_LOG_REPORT__
		FgwLog_report( ld.hLog, LOG_INFO, InfoRecvFins, gLogForms ,NULL, 0 , ld.cUnitProcName );
#endif
		if( !gRecvOTHER_FINS2804 ){
			/* 次状態(正常により上位リンクコマンドへの変換)へ遷移 */
			dwNextMode = M_CONV_SERIAL;
		}
		else{
			/* 他宛てコマンドで受信したFINS2804コマンドはサポート外設定異常_未定義コマンドエラー(0x0401) */
			Multi_MakeResponseHeader( &sd.finsCommand, &sd.finsResponse, mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM));
			/* 次状態(異常によりFINS送信(to App))へ遷移 */
			dwNextMode = M_SEND_FINS;
		}
		break;

	default:
		DBGP(("Line:%d Multi_RecvFins Err.\n",__LINE__));
		/* 次状態(異常によりRUT切断処理)へ遷移 */
		dwNextMode = M_DISCONNECT;
		break;
	}

	return	dwNextMode;
}

