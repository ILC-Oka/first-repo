/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <ctype.h>

#include <finspdu.h>
#include <FinsResp.h>

#include "Multi_Unit.h"
#include "Multi_Trans.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"
#include "HMI_Trans.h"

#include "mclQ_Trans.h"
#include "mclQ_conv.h"


/****************************************************************************
 *	Multi_Initial(Unit初期化処理)
 ****************************************************************************/
DWORD MCQ_Ini(void)
{
	DBG_CP
	/* 計算機リンク固有の設定を読込む(FgwHlk.ini) */
	MCLQ_ReadProfile();

	/* 計算機リンク固有の設定を読込む(Hosttable.ini) */
	MCLQ_ReadNetworkAddr();

	/* 通常の初期化 */
	/* MultiVendorユニット初期化 */
	Multi_StartUnit();

#ifdef __DEBUG__
	/* Debug中は不要 */
#else
	FgwLog_report(ld.hLog, LOG_INFO, InfoStartReceiver, gLogForms ,NULL, 0 , ld.cUnitProcName );
#endif

	DBG_CP

	/* 次状態(RUT通信条件設定)へ遷移 */
	return	M_COMMPARAM;
}

/****************************************************************************/
/*	MCLQ_ConvSerial(計算機リンクコマンドに変換)								*/
/****************************************************************************/
DWORD MCQ_Enc(void)
{
	DWORD	dwRet;


	DBG_CP
	/* FINSコマンドから上位リンクコマンドへの変換 */
	dwRet = MCLQ_FINStoSerial();

	if(dwRet != 0){
		/* dwRetにエラーレスポンス用の終了コードが格納されている */
		Multi_MakeResponseHeader( &sd.finsCommand,  &sd.finsResponse, dwRet );
		/* 次状態(異常によりFINS送信(to App))へ遷移 */
		DBG_CP
		return	M_SEND_FINS;
	}

#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_INFO, InfoConvFinsToSerial, gLogForms ,NULL, 0 , ld.cUnitProcName );
#endif
	/* 次状態(正常により上位リンクコマンドを送信(to RUT))へ遷移 */
	DBG_CP
	return	M_SEND_SERIAL;
}

/****************************************************************************/
/*	MCLQ_ConvFins(Finsコマンドに変換)										*/
/****************************************************************************/
DWORD MCQ_Deco(void)
{
	DWORD	dwRet;


	DBG_CP
	/* シリアルからFINSへの変換 */
	dwRet = MCLQ_SerialtoFINS();

	/* 正常系シーケンスの場合 */
	/* FINSヘッダ生成 */
	Multi_MakeResponseHeader( &sd.finsCommand,  &sd.finsResponse, dwRet );

	/* 次状態(Fins送信(to App))へ遷移 */
	DBG_CP
	return	M_SEND_FINS;
}

/****************************************************************************/
/*	MCLQ_RecvSerial(計算機リンクコマンド受信(from RUT))						*/
/****************************************************************************/
DWORD MCQ_RxS(void)
{
	DWORD	dwNextMode;
	DWORD	dwRet;
	DWORD	dwReturn;
	int		len;

	DBG_CP
	/* 状態遷移の初期化 */
	dwNextMode = sd.nspMode;

	/* RUTからのレスポンス受信 */
	len = Multi_RecvSerialData();
	if ( len > 0 ){
		/* 受信が完了したかどうかの処理 */
		dwRet = MCLQ_RecvSerialData( &sd.serialResponse );
		if( cRECV_TERMINATOR == dwRet ){
			/* 終端がターミネータのデータを受信 */
			/*	レスポンスデータチェック	*/
			dwReturn = MCLQ_CheckResponse( &sd.serialResponse );
			if( !dwReturn ) {
				/* 正常に受信を完了したため、次フレーム抽出 */
				Multi_NextSendSerialData();
				/* 次状態(上位リンクコマンド送信(to RUT))へ遷移 */
				dwNextMode = M_SEND_SERIAL;
			}else{/* エラーレスポンス */
				/* コマンドフォーマット異常をAppに通知 */
				Multi_MakeResponseHeader( &sd.finsCommand,
									&sd.finsResponse, dwReturn );
				/* 次状態(Fins送信(to App))へ遷移 */
				dwNextMode = M_SEND_FINS;
			}
		}else{
			/* 受信が完了していないため、継続して受信待ちを行う。(受信バッファへ蓄積) */
		}
	}else{
		if ( 0 == Multi_CheckRutTime() ){
			/* タイムアウト */
			/* 次状態(エラー時処理)へ遷移 */
			dwNextMode = M_ERROR;
		}else{
			/* タイムアウトしていないため、継続して受信待ちを行う。(受信バッファへ蓄積) */
		}
	}

	DBG_CP
	DBGP(("dwNextMode=%lu\n",dwNextMode ));
	return( dwNextMode );
}

