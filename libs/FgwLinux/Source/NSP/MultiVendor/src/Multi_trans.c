/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <errno.h>
#include <stddef.h>
//#include <sysglob.h>
#include <sys/types.h>
#include <time.h>	/*CLOCKS_PER_SEC*/

#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>
#include "debug_p.h"

#include "Multi_Unit.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "Multi_Profile.h"
#include "errmsg.h"
#include "HMI_Trans.h"	/* Siemens対応	*/
#include "mcl_trans.h"	/* 三菱Fx対応	*/
#include "MBS_Trans.h"	/* memobus対応	*/
#ifdef HITACHI_SUPPORT
#include "../include/Hid_trans.h"	/* 日立対応		*/
#endif
//#include "SNPX_Trans.h"	/* GE対応		 */
//#include "DF1_Trans.h"	/* DF1対応		 */
//#include "Xtra_Trans.h"	/* XtraDrive対応 */
#include "mclQ_Trans.h"	/* 三菱Q対応	 */
//#include "YoPCLK_Trans.h"	/* 横河PCLK対応	 */

typedef	unsigned long	u_int32;

/*-------------------------------------------------------------
 * 状態とFunctionの管理Table
 *-------------------------------------------------------------*/
typedef struct {
	DWORD	( * func )( void );	/* 関数ポインタ	*/
} tFuncTable, *pFuncTable;


#define	SX(x)	static	tFuncTable	x	[M_END]
/* 				初期化		通信条件 	Fins変換	Fins送		Fins受		Seri変換	Seri送		Seri受		エラー時	*/
SX(FtHMI) ={	{m_Ini},	{m_Para},	{HMI_Deco},	{m_TxF},	{m_RxF},	{HMI_Enc},	{HMI_TxS},	{HMI_RxS},	{HMI_Error}	};/* シーメンス FuncTable */
SX(FtMCLF) = {	{MCL_Ini},	{m_Para},	{MCF_Deco},	{m_TxF},	{m_RxF},	{MCF_Enc},	{MCL_TxS},	{MCL_RxS},	{m_Error}	};/* 三菱FX CalcLink FuncTable */
SX(FtMCLQ) = {	{MCQ_Ini},	{m_Para},	{MCQ_Deco},	{m_TxF},	{m_RxF},	{MCQ_Enc},	{m_TxS},	{MCQ_RxS},	{m_Error}	};/* 三菱Q  CalcLink FuncTable */
SX(FtMBS) ={	{MBS_Ini},	{MBS_Para},	{MBS_Deco},	{m_TxF},	{MBS_RxF},	{MBS_Enc},	{MBS_TxS},	{MBS_RxS},	{m_Error}	};/* Modbus FuncTable */

/* テーブルポインタ群 */
static pFuncTable gUnitTable[] =
{	FtHMI, 			/* 0:シーメンス				 */
	FtMCLF,			/* 1:三菱FX					 */
	FtMCLQ,			/* 2:三菱Q					 */
	FtMBS			/* 3:modbus			 		 */
};


extern	void	wait_ms(int msec);
extern	int		rut_start(int spd, int wid, int stp, int par);
extern	int		rut_param(int spd, int wid, int stp, int par);
extern	int		rut_comm_close(void);

#ifdef MVEN_DEBUG
char*	nspModeStrings[] = {
	"Init",
	"setParameter",
	"Decode(F<S)",
	"TxFins",
	"RxFins",
	"Encode(F>S)",
	"TxSerial",
	"RxSerial",
	"Error",
	"End"
};
char* nspModeStr(void){
	if ( 0 <= sd.nspMode && sd.nspMode <= M_END )
		return	nspModeStrings[sd.nspMode];
	else
		return	"Bad mode";
}
#else
	#define	nspModeStr()	""
#endif

/****************************************************************************/
/*	Multi transaction														*/
/****************************************************************************/
void Multi_Transaction( void )
{
	/* 自ユニット種別を取得 */
	int		iMyUnitKind = Multi_GetMyUnitKind();

	sd.nspMode = M_INITIAL;

	do{

		/* FuncTableで定義されている関数をコール */
		sd.nspMode = gUnitTable[ iMyUnitKind ][ sd.nspMode ].func();
		DBGP(("iMyUnitKind=%d sd.nspMode=%s\n", iMyUnitKind, nspModeStr() ));

	} while( sd.nspMode < M_END );

	rut_comm_close();

	DBGP(("Line:%d Unit End.\n",__LINE__));
}

/****************************************************************************
 *	m_Ini(Unit初期化処理)
 ****************************************************************************/
DWORD m_Ini( void )
{
	/* MultiVendorユニット初期化 */
	Multi_StartUnit();

#ifdef __DEBUG__
	/* Debug中は不要 */
#else
	FgwLog_report(ld.hLog, LOG_INFO, InfoStartReceiver, gLogForms, NULL, 0, ld.cUnitProcName );
#endif

	/* 次状態(RUT通信条件設定)へ遷移 */
	return	M_COMMPARAM;
}

/****************************************************************************/
/*	m_Para(RUT通信条件設定)										*/
/****************************************************************************/
DWORD m_Para( void )
{
	int		ret;

	DBG_CP;
#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_INFO, InfoSetComParam, gLogForms, NULL, 0, ld.cUnitProcName );
#endif

	ret = rut_start( sd.ComStat.baudRate, sd.ComStat.dataBits, sd.ComStat.stopBits, sd.ComStat.parity );
	if ( ret < 0 )
	{
		DBG_CP
		return	M_TERMINATE;
	}

	/* 次状態(正常によりFINS受信(from App))へ遷移 */
	DBG_CP
	return	M_RECV_FINS;	//modified
}

/****************************************************************************/
/*	m_DisConnect(RUT切断処理)											*/
/****************************************************************************/
DWORD m_DisConnect( void )
{
	DBGP(("Line:%d m_DisConnect called.\n",__LINE__));

	rut_comm_close();

	/* 終了状態へ遷移 */
	return	M_END;
}

/****************************************************************************/
/*	m_RxF(Fins受信(from App))										*/
/****************************************************************************/
DWORD m_RxF( void )
{
	DWORD			dwEvent;


	DBG_CP
	/* アプリケーションからのコマンド受信 */
	dwEvent = Multi_RecvCommandFromApp();

	if ( cEVENT_OTHER_COMMAND != dwEvent ) {
		DBGP(("Line:%d m_RxF Err.\n",__LINE__));
		DBG_CP

		/* 次状態(異常によりRUT切断処理)へ遷移 */
		return	M_DISCONNECT;
	}

	/* 他宛てコマンド */
#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_INFO, InfoRecvFins, gLogForms, NULL, 0, ld.cUnitProcName );
#endif

	/* 次状態(正常により上位リンクコマンドへの変換)へ遷移 */
	DBG_CP
	return	M_CONV_SERIAL;
}

/****************************************************************************/
/*	m_TxF(Fins送信(to App))											*/
/****************************************************************************/
DWORD m_TxF( void )
{
	int		nRet;


	DBG_CP
	/* アプリケーションへのレスポンス送信 */
	nRet = Multi_SendResponseToApp();
	if ( nRet < 0 ){
		FgwLog_report( ld.hLog, LOG_WARNING, WarnResponseFinsSend, gLogForms, NULL, 0, ld.cUnitProcName );
		/* 次状態(異常においてもよりFins受信(from App))へ遷移 */
		return	M_RECV_FINS;
	}

#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_INFO, InfoSendFins, gLogForms, NULL, 0, ld.cUnitProcName );
#endif

	/* 次状態(Fins受信(from App))へ遷移 */
	DBG_CP
	return	M_RECV_FINS;
}

/****************************************************************************/
/*	m_Error(エラー時処理)												*/
/****************************************************************************/
DWORD m_Error( void )
{
	DBG_CP
	DBGP(("Line:%d m_Error called.\n",__LINE__));

	if(sd.retryCnt >= sd.retryMax){
#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_WARNING, WarnRetryOver, gLogForms, NULL, 0, ld.cUnitProcName , sd.retryCnt );
#endif
		/* レスポンスタイムアウトをAppに通知 */
		Multi_MakeResponseHeader(	&sd.finsCommand,
									&sd.finsResponse,
									mMakeFinishCode( MRES_OTHER_ERR, SRES_RES_TOUT ) ); /* 0205 */

		DBG_CP
		return	M_SEND_FINS;

	}

	/* リトライ回数のインクリメント */
	sd.retryCnt++;

	/* 途中までの受信データが残る可能性があるため、シリアルからの受信バッファをクリア */
	Multi_ClearConvertBuffer( cSERIALRESPONSE_BACKUP );

	/* 外部へのコマンド発行時のTicksを更新 */
	Multi_StartRutTime();

	return	M_SEND_SERIAL;
}

/****************************************************************************/
/*	RUTへの送信データ取得関数												*/
/****************************************************************************/
DWORD Multi_GetSendSerialData(
	BYTE			**sendData,
	size_t			*size
	)
{
	DWORD	index;
	DWORD	dwRet;

	index = sd.serialCommand.frameIndex;
	if(index < sd.serialCommand.frameCount){
		*size = sd.serialCommand.frameLen[index];
		*sendData = &sd.serialCommand.frame[index][0];
		dwRet = cSEND_TERMINATOR;
	}else{
		*sendData = NULL;
		*size = 0;
		dwRet = cSEND_NONE;
	}

	return	dwRet;
}

/****************************************************************************/
/*	RUTへの送信データ取得関数												*/
/****************************************************************************/
void Multi_NextSendSerialData( void )
{
	(sd.serialCommand.frameIndex)++;
}

/****************************************************************************/
/*	m_TxS(上位リンクコマンド送信(to RUT))						*/
/****************************************************************************/
DWORD m_TxS(void)
{
	DWORD	dwRet;
	int		nRet;
	BYTE	*sendData;
	size_t	size;


	DBG_CP
	/* 次の送信データを取得する。 */
	dwRet = Multi_GetSendSerialData( &sendData, &size );

	/* 送信するデータに応じた次の状態を決定する。 */
	if( cSEND_TERMINATOR == dwRet ){
		/* RUTに送信するデータが存在した場合 */
		/* RUTにコマンド送信 */

		nRet = rut_send( sendData, size );
		if ( nRet < 0 ){
			DBG_CP
			FgwLog_report( ld.hLog, LOG_WARNING, WarnCommandSend, gLogForms, NULL, 0, ld.cUnitProcName );
			/* 次状態(エラー時処理)へ遷移 */
			return	M_ERROR;
		}

		/* 次状態(上位リンクコマンド受信(from RUT))へ遷移 */
		return	 M_RECV_SERIAL;	
	}

	// cSEND_NONE:
	// default:
	/* 送信/受信を繰返し、送信データが存在しないため、	*/
	/* 既にレスポンスがある状態に遷移している			*/
	/* 次状態(Finsに変換)へ遷移 */
	return	M_CONV_FINS;
}

