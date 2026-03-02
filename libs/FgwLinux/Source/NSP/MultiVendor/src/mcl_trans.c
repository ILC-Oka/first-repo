/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <ctype.h>
#include <time.h>
#include <signal.h>

#include <finspdu.h>
#include <FinsResp.h>
#include <FgwGenlib.h>
#include <FgwProfile.h>

#include "Multi_Unit.h"
#include "Multi_Trans.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"
#include "HMI_Trans.h"

#include	"mcl_trans.h"
#include	"mcl_conv.h"

typedef	unsigned long	u_int32;

extern tMcl_FinsMsg	g_MclSpCommand;	/* 0:分割なし、1:分割送信中、2:分割最後の送信 */
extern long			g_MBSCmdDelay;	/* コマンド送信ディレイ */

tMCAL_Profile	gMCAL_Profile;

extern DWORD MCL_RecvSerialData(	pMultiMsg	pResponseMsg	);
extern DWORD MCL_SerialtoFINS(	void	);
extern	void  wait_ms(int msec);

/****************************************************************************
 *	Multi_Initial(Unit初期化処理)
 ****************************************************************************/
DWORD MCL_Ini( void )
{
	/* 計算機リンク固有の設定を読込む */
	MCL_ReadProfile();

	/* 通常の初期化 */
	/* MultiVendorユニット初期化 */
	Multi_StartUnit();

#ifdef __DEBUG__
	/* Debug中は不要 */
#else
	FgwLog_report(ld.hLog, LOG_INFO, InfoStartReceiver, gLogForms, NULL, 0, ld.cUnitProcName );
#endif

	return	M_COMMPARAM;	/* 次状態(RUT通信条件設定)へ遷移 */
}


/****************************************************************************/
/*	MCL_ConvSerial(計算機リンクコマンドに変換)								*/
/****************************************************************************/
DWORD MCF_Enc(void)
{
	DWORD	dwRet;


	/* FINSコマンドから上位リンクコマンドへの変換 */
	dwRet = MCL_FINStoSerial();

	if(dwRet != 0){
		/* dwRetにエラーレスポンス用の終了コードが格納されている */
		Multi_MakeResponseHeader( &sd.finsCommand,  &sd.finsResponse, dwRet );
		/* 次状態(異常によりFINS送信(to App))へ遷移 */
		return	M_SEND_FINS;
	}

#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_INFO, InfoConvFinsToSerial, gLogForms ,NULL, 0 , ld.cUnitProcName );
#endif

	/* 次状態(正常により上位リンクコマンドを送信(to RUT))へ遷移 */
	return	M_SEND_SERIAL;
}

/****************************************************************************/
/*	MCL_SendSerial(上位リンクコマンド送信(to RUT))						*/
/****************************************************************************/
DWORD MCL_TxS( void )
{
	DWORD	dwNextMode;
	DWORD	dwRet;
	int		nRet;
	BYTE	*sendData;
	size_t	size;


	/* 次の送信データを取得する。 */
	dwRet = Multi_GetSendSerialData( &sendData, &size );

	/* 送信するデータに応じた次の状態を決定する。 */
	switch( dwRet ){
		/* RUTに送信するデータが存在した場合 */
		case cSEND_TERMINATOR:
			/* RUTにコマンド送信 */

			/*2007.03.27 TCS若森 三菱Fx_書込コマンドのレスポンス後、wait処理*/
			/* g_MBSCmdDelayが0以外の時、次のコマンドは間を空けてから送信する */
			if( g_MBSCmdDelay ){
				wait_ms( g_MBSCmdDelay );
			}

			nRet = rut_send( sendData, size );
			if ( nRet < 0 ){
				FgwLog_report( ld.hLog, LOG_WARNING, WarnCommandSend, gLogForms ,NULL, 0 , ld.cUnitProcName );
				/* 次状態(エラー時処理)へ遷移 */
				memset(&g_MclSpCommand,0,sizeof(g_MclSpCommand));
				g_MclSpCommand.wSpComMode = NON_SPLIT;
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
		DBGP(("Line:%d SendSerial finished.\n",__LINE__));
		break;
	}

	return( dwNextMode );
}

/****************************************************************************/
/*	MCL_ConvFins(Finsに変換)	for FX計算機リンク							*/
/****************************************************************************/
DWORD MCF_Deco( void )
{
	DWORD	dwNextMode;
	DWORD	dwRet;


	/* シリアルからFINSへの変換 */
	dwRet = MCL_SerialtoFINS();

	/* FINSヘッダ生成 */
	Multi_MakeResponseHeader( &sd.finsCommand,  &sd.finsResponse, dwRet );

	/* 次状態(Fins送信(to App))へ遷移 */
	dwNextMode = M_SEND_FINS;

	if( g_MclSpCommand.wSpComMode == DRV_SPLIT ){	/* 分割送信中 */
		sd.finsCommand.data[3] = (g_MclSpCommand.wStartAddress >> 8);
		sd.finsCommand.data[4] = g_MclSpCommand.wStartAddress;
		sd.finsCommand.data[6] = (g_MclSpCommand.wAllReadCnt >> 8);
		sd.finsCommand.data[7] = g_MclSpCommand.wAllReadCnt;
		memset(&sd.serialResponse,0,sizeof(tMultiMsg));
		dwNextMode = M_CONV_SERIAL;					/* 再度シリアル変換 */
	}else if( g_MclSpCommand.wSpComMode == END_SPLIT ){
		memset(&g_MclSpCommand,0,sizeof(g_MclSpCommand));
		g_MclSpCommand.wSpComMode = NON_SPLIT;
	}

	g_MclSpCommand.wSpecial_S = 0;
	g_MclSpCommand.wSpecial_TSCS = 0;

	return( dwNextMode );
}

/*************************************************************
 *	計算機リンクのINIファイル設定値を読み込む
 *------------------------------------------------------------
 *	戻り値 : 
 *------------------------------------------------------------
 *	補足説明：読み込んだ情報はグローバルで管理する
 **************************************************************/
void MCL_ReadProfile( void )
{
	char	bySection[64];		/* .ini セクション名		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	int		nValue;				/* キーに対する値(数値)		*/
	int		nRet;				/* 戻り値					*/


	/* セクション名の決定 */
	Multi_GetMySection( bySection );

	/* CPU形式をINIファイルから読み込む */
	/* Aシリーズ・ＦＸシリーズ・ＦＸ３シリーズ */
	nRet = FgwProfile_getString( bySection, MCL_PROFILE_MSubCpu, MCL_PROFILE_MSubCpu_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if( nRet==FALSE || nValue<0 ){
		FgwStringToNumeric( MCL_PROFILE_MSubCpu_DEFAULT, &nValue, 0 );
	}
	gMCAL_Profile.MCAL_Type = (BYTE)nValue;

	/* PTメモリスイッチ値をINIファイルから読み込む */
	/* McalNo */
	nRet = FgwProfile_getString( bySection, MCL_PROFILE_McalNo, MCL_PROFILE_McalNo_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	if( nRet==FALSE ){
		memcpy( &byValue[0],MCL_PROFILE_McalNo_DEFAULT, 2);
	}
	if(byValue[1] != (BYTE)0){
		byValue[0] = (BYTE)toupper(byValue[0]);/* 小文字で登録されていた場合に備え、変換 */
		byValue[1] = (BYTE)toupper(byValue[1]);
	}else{
		byValue[0] = '0';
		byValue[1] = (BYTE)toupper(byValue[0]);
	}
	memcpy( &gMCAL_Profile.MCAL_PLC ,&byValue,sizeof(gMCAL_Profile.MCAL_PLC));

	/* McpuNo */
	nRet = FgwProfile_getString( bySection, MCL_PROFILE_McpuNo, MCL_PROFILE_McpuNo_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	if( nRet==FALSE ){
		memcpy( &byValue[0],MCL_PROFILE_McpuNo_DEFAULT, 2);
	}
	if(byValue[1] != (BYTE)0){
		byValue[0] = (BYTE)toupper(byValue[0]);/* 小文字で登録されていた場合に備え、変換 */
		byValue[1] = (BYTE)toupper(byValue[1]);
	}else{
		byValue[0] = '0';
		byValue[1] = (BYTE)toupper(byValue[0]);
	}
	memcpy( &gMCAL_Profile.PC_No ,&byValue,sizeof(gMCAL_Profile.PC_No));

	/* MWaitNo */
	nRet = FgwProfile_getString( bySection, MCL_PROFILE_WaitTime, MCL_PROFILE_WaitTime_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	if( nRet==FALSE ){
		gMCAL_Profile.Send_Wait = (BYTE)MCL_PROFILE_WaitTime_DEFAULT[0];
	}
	gMCAL_Profile.Send_Wait = (BYTE)toupper(byValue[0]);

	/*2007.03.27 TCS若森 三菱Fx_iniファイルからIntervalの値を読み出す処理*/
	/* Interval */
	nRet = FgwProfile_getString( bySection, MCL_PROFILE_FxInterval, MCL_PROFILE_FxInterval_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if((nRet == FALSE) || (nValue < 0) || (10000 < nValue)) {
		FgwStringToNumeric( MCL_PROFILE_FxInterval_DEFAULT, &nValue, 0 );
	}

	g_MBSCmdDelay = (long)nValue;
}

/****************************************************************************/
/*	MCL_RecvSerial(計算機リンクコマンド受信(from RUT))						*/
/****************************************************************************/
DWORD MCL_RxS( void )
{
	DWORD	dwRet;
	long	lRet;

	/* RUTからのレスポンス受信 */
	lRet = Multi_RecvSerialData();
	if ( lRet > 0 ){

#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld.hLog, LOG_INFO, InfoRecvSerial, gLogForms ,NULL, 0 , ld.cUnitProcName);
#endif

		dwRet = MCL_RecvSerialData(&sd.serialResponse);
		if (cRECV_TERMINATOR == dwRet) {
			/* ターミネータ受信 */
			lRet = MCL_CheckResponse(&sd.serialCommand, &sd.serialResponse);
			if (lRet == 0) {
				/* 正常に受信を完了したため、次フレーム抽出 */
				Multi_NextSendSerialData();
				/* 次状態(上位リンクコマンド送信(to RUT))へ遷移 */
				return	M_SEND_SERIAL;
			}

			/* コマンドフォーマット異常をAppに通知 */
			Multi_MakeResponseHeader(&sd.finsCommand, &sd.finsResponse, mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR));
			/* 次状態(Fins送信(to App))へ遷移 */
			return	M_SEND_FINS;
		}else{
			/* 受信がターミネータで場合継続して受信待ちを行う(受信バッファへ蓄積)	*/
		}
	}else{
		if ( 0 == Multi_CheckRutTime() ){
			/* タイムアウト */
			/* 次状態(エラー時処理)へ遷移 */
			memset(&g_MclSpCommand,0,sizeof(g_MclSpCommand));

			g_MclSpCommand.wSpComMode = NON_SPLIT;
			return	M_ERROR;
		}
	}

	return	sd.nspMode;
}

