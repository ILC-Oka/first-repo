/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2002								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: MlkTrans.c													*/
/* 処 理 概 要: メモリリンクのトランザクションCB							*/
/****************************************************************************/


/****************************************/
/*	インクルードファイル				*/
/****************************************/
#include <errno.h>
#include <stddef.h>
#include <sys/types.h>
#include <time.h>	/*CLOCKS_PER_SEC*/

#include <finspdu.h>
#include <FinsResp.h>
#include <FgwSerialUtil.h>
#include <FgwLog.h>
#include <FgwMsgLog.h>
#include <FgwProfile.h>

#include "MlkUnit.h"
#include "NspCommon.h"
#include "MlkCommon.h"
#include "MlkTrans.h"
#include "errmsg.h"
#include <mlkque.h>
#include "MlkProfile.h"


#ifdef NB_V1 //暫定
static DWORD Mlk_Initial(pUnitLocalInfo ld);
static DWORD Mlk_Connect(pUnitLocalInfo ld);
static DWORD Mlk_CommParam(pUnitLocalInfo ld);
static DWORD Mlk_Comm(pUnitLocalInfo ld);
static DWORD Mlk_DisConnect(pUnitLocalInfo ld);
static DWORD Mlk_Terminate(pUnitLocalInfo ld);

/****************************************/
/*	デファイン定義						*/
/****************************************/
#define	CONNECTION_REQ_RETRY_NUM	(5)	/* 接続要求再試行回数	*/
#define	CONNECTION_RES_RETRY_NUM	(5)	/* 接続応答再試行回数	*/

enum{
	M_INITIAL,
	M_CONNECT,		// TODO: NB_V1 RUTは存在しないのでこの状態は不要
	M_COMMPARAM,		// TODO: NB_V1 RUTは存在しないのでこの状態は不要
	M_COMM,
	M_DISCONNECT,
	M_TERMINATE,
	M_END
};

typedef struct {
	DWORD	dwMode;
	DWORD	(*func)( pUnitLocalInfo pLocalInfo );
} tFuncTable, *pFuncTable;

static	tFuncTable	gFuncTable[] =
{
	{ M_INITIAL,		Mlk_Initial		},	/* Sway初期化処理		*/
	{ M_CONNECT,		Mlk_Connect		},	/* RUT接続処理			*/
	{ M_COMMPARAM,		Mlk_CommParam		},	/* RUT通信条件設定		*/
	{ M_COMM,			Mlk_Comm			},	/* Fins通信処理 */
	{ M_DISCONNECT,		Mlk_DisConnect		},	/* RUT切断処理			*/
	{ M_TERMINATE,		Mlk_Terminate		},	/* SWAY終了処理			*/
	{ M_END,			NULL				}
};

/****************************************/
/*	外	部	宣	言						*/
/****************************************/
extern pUnitLocalInfo	gUnitLocalInfo;		/* ユニット情報 */
tQueHnd	hQue_FromRUN ;						/* RUNからの電文を格納するバッファ */
tQueHnd	hQue_FromRUT ;						/* RUTからの電文を格納するバッファ */
tQueHnd	hQue_ToRUT ;						/* RUTへ送る電文を格納するバッファ */


#else
enum{
	M_COMM,
	M_END
};

/****************************************/
/*	外	部	宣	言						*/
/****************************************/
extern tUnitLocalInfo	ld;		/* ユニット情報 */
extern tUnitSharedInfo	sd;
#endif

extern	BOOL	Mlk_EmIf_Init(void);
extern	int		rut_start(int nPortNo, DWORD spd, BYTE wid, BYTE stp, BYTE par );
extern	int		rut_comm_close(void);
extern	DWORD	RecvCommand(void);
extern  BOOL	allocMlkQueue( void );

extern	void	MlkTransaction(void);

#ifdef NB_V1 //暫定
#else

/*************************************************************
 *	ユニット起動時の初期処理
 *------------------------------------------------------------
 *	戻り値 : なし
 *------------------------------------------------------------
 *	補足説明：シリアルユニットとしての初期化処理
 *          ：(ユニット情報取得、FinsGateway初期化処理)
 **************************************************************/
void StartUnit( void )
{
	int		nRet;
	BOOL	bRet;

	{
		/* ユニット名の作成 */
		char	cLogName[128];
		strcpy( cLogName, "FGW-" );
		strcat( cLogName, ld.cUnitProcName );

		/* FgwLogのオープン(ユニット名) */
		ld.hLog = FgwLog_open( NULL, cLogName );
		if ( ld.hLog == NULL ){
			ERR_LOGP(("MEMLINK: error: FgwLog_open.\n"));
			exit( EXIT_FAILURE );
		}
	}

	/* ユニットで使用する領域の確保 */
	DBG_LOGP(("MEMLINK: do!! InitialMemory\n" ));
	bRet = allocMlkQueue();
	if ( bRet == FALSE ){
		ERR_LOGP(("MEMLINK: error: initial work memory.\n"));
		exit( EXIT_FAILURE );
	}
	DBG_LOGP(("MEMLINK: done: InitialMemory\n" ));

	/* 自ユニット番号取得 */
	if( ( nRet = GetMyUnitNumber() ) < 0){
		ERR_LOGP(("MEMLINK: error: GetMyUnitNumber.\n"));
		exit( EXIT_FAILURE );
	}
	sd.MyAddr.byUnitAddr = (BYTE)nRet;
	DBG_LOGP(("MEMLINK: GetMyNodeNumber=%u.\n", sd.MyAddr.byUnitAddr ));

	/* 自ノード番号取得 */
	if( ( nRet = GetMyNodeNumber() ) < 0){
		ERR_LOGP(("MEMLINK: error: GetMyNodeNumber.\n"));
		exit( EXIT_FAILURE );
	}
	sd.MyAddr.byNodeAddr = (BYTE)nRet;
	DBG_LOGP(("MEMLINK: GetMyNodeNumber=%u.\n", sd.MyAddr.byNodeAddr ));

	/* Finsポートのオープン(ユニットID) */
	sd.hFinsReceiver = Fins_new( sd.MyAddr.byUnitAddr, ld.cUnitProcName );
	if ( sd.hFinsReceiver == NULL ) {
		ERR_LOGP(("MEMLINK: error: Fins_new(%d).\n", sd.MyAddr.byUnitAddr ));
		FgwLog_report( ld.hLog, LOG_ERR, ErrFinsNew, gLogForms ,NULL, 0 , ld.cUnitProcName, ld.cUnitProcName );
		exit( EXIT_FAILURE );
	}
	DBG_LOGP(("MEMLINK: Fins_new=%lu.\n", (DWORD) sd.hFinsReceiver ));

	/* NSPとしての登録 */
	nRet = Fins_changeNetworkProvider( sd.hFinsReceiver, sd.MyAddr.byNodeAddr, 2048 );
	if ( nRet ) {
		ERR_LOGP(("MEMLINK: error: Fins_changeNetworkProvider.\n" ));
		Fins_delete( sd.hFinsReceiver );
		FgwLog_report( ld.hLog, LOG_ERR, ErrFinsNet, gLogForms ,NULL, 0 , ld.cUnitProcName, ld.cUnitProcName );
		exit( EXIT_FAILURE );
	}

	DBG_LOGP(("MEMLINK: do!! ReadProfile\n" ));
	/* ユニット情報の取得 */
	bRet = ReadProfile();
	if ( bRet == FALSE ){
		ERR_LOGP(("MEMLINK: error: ReadProfile.\n" ));
		Fins_delete( sd.hFinsReceiver );
		exit( EXIT_FAILURE );
	}
	DBG_LOGP(("MEMLINK: done ReadProfile\n" ));

#if 0	//TODO: linux
	/* プライオリティの設定 */
	bRet = FgwProfile_setPriority( cFGWPROFILE_FILENAME, ld.cUnitProcName);
	if( bRet == FALSE ){
		ERR_LOGP(("MEMLINK: error: FgwProfile_setPriorityEx.\n" ));
		Fins_delete( sd.hFinsReceiver );
		FgwLog_report( ld.hLog, LOG_ERR, ErrSetPriority, gLogForms ,NULL, 0 , ld.cUnitProcName, ld.cUnitProcName );
		exit( EXIT_SUCCESS );
	}
#endif

	//フラグ変数の初期化
	sd.sr_ESC = -1;
	sd.sr_msgInp = 0;
	sd.sr_msgOut = 0;
	sd.sr_msgScn = 0;
	sd.sr_msgLen = 0;
}
#endif

/****************************************************************************
 *	Mlk_Initial(MLK初期化処理)
 ****************************************************************************/
#ifndef NB_V1 //暫定
static void Mlk_Initial(void)
{
	StartUnit();

	FgwLog_report(ld.hLog, LOG_INFO, InfoStartReceiver, gLogForms, NULL, 0 , ld.cUnitProcName );

	rut_start( ld.nPortNo,
			sd.ComStat.baudRate,
			sd.ComStat.dataBits,
			sd.ComStat.stopBits,
			sd.ComStat.parity
	);
}



/****************************************************************************/
/*	Mlk_DisConnect(RUT切断処理)												*/
/****************************************************************************/
static void Mlk_DisConnect(void)
{
	rut_comm_close();
}


#else
static DWORD Mlk_Initial(
	pUnitLocalInfo ld
	)
{
	DWORD	dwNextMode;
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	/* Swayユニット初期化 */
	StartUnit();
	DBG_LOGP(("MEMLINK: Mlk_Initial: done StartUnit\n" ));
	FgwLog_report(ld->hLog, LOG_INFO, InfoStartReceiver, gLogForms ,NULL, 0 , ld->cUnitProcName );

#ifdef NB_V1
	/* 次状態(RUTは存在しないのでFINS通信)に遷移 */
	dwNextMode = M_COMM;
#else
	/* 次状態(RUT接続処理)へ遷移 */
	dwNextMode = M_CONNECT;
#endif

	// sdはStartUnitで初期化されているので、ここで設定する
	sd = ld->pSharedUnitInfo;

	DBG_LOGP(("MEMLINK: Mlk_Initial: do rut_start ld=%p sd=%p\n", ld, sd ));
	DBG_LOGP(("MEMLINK: Mlk_Initial: ld->nPortNo[%d] sd->ComStat.baudRate[%d] sd->ComStat.dataBits[%d] sd->ComStat.stopBits[%d] sd->ComStat.parity[%d] \n",
			ld->nPortNo,
			sd->ComStat.baudRate,
			sd->ComStat.dataBits,
			sd->ComStat.stopBits,
			sd->ComStat.parity));
	rut_start( ld->nPortNo,
			sd->ComStat.baudRate,
			sd->ComStat.dataBits,
			sd->ComStat.stopBits,
			sd->ComStat.parity
	);
	DBG_LOGP(("MEMLINK: Mlk_Initial: done rut_start\n" ));

	return( dwNextMode );
}



/****************************************************************************
 *	Mlk_Connect(RUT接続処理)
 ****************************************************************************/
static DWORD Mlk_Connect(
	pUnitLocalInfo ld
	)
{
	DWORD	dwEvent;
	DWORD	dwNextMode;
	int		nRet;
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;
	int 	count;

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* RUTとの接続(コマンド送信) */
	for ( count = 0; count < CONNECTION_REQ_RETRY_NUM; count++ ) {

		/* Connectコマンド設定 */
		nRet = SendCommandToRut(
					C_FINS_PCI_ICF_USE_BRIDGE,
					cRUT_DISPID_CONNECT,
					NULL,
					0
					);
		if ( nRet >= 0 ) {
			dwNextMode = M_COMMPARAM;
			break;
		}

		FgwLog_report(
			ld->hLog,
			LOG_ERR,
			ErrConnectSend,
			gLogForms,
			NULL,
			0,
			ld->cUnitProcName
			);
		dwNextMode = M_TERMINATE;

#ifndef NB_V1 //暫定 ifndef linux
		{
			u_int32 ticks = sd->timeOut * CLOCKS_PER_SEC / 1000;
			u_int32 sigCode;
			_os_sleep(&ticks, &sigCode);
		}
#endif
	}
	if ( dwNextMode == M_TERMINATE ) {
		return dwNextMode;
	}

	/* RUTとの接続(レスポンス受信) */
	for ( count = 0; count < CONNECTION_REQ_RETRY_NUM; count++ ) {

		/* Connectレスポンス確認 */
		dwEvent = RecvResponseFromRut(
					cRUT_DISPID_CONNECT,
					NULL,
					0
					);
		if ( dwEvent == cEVENT_OWN_RESPONSE_SUCCESS ) {
			dwNextMode = M_COMMPARAM;
			break;
		}

		FgwLog_report(
			ld->hLog,
			LOG_ERR,
			ErrConnectRut,
			gLogForms,
			NULL,
			0,
			ld->cUnitProcName
			);
		dwNextMode = M_TERMINATE;
	}

	return( dwNextMode );
}

/****************************************************************************/
/*	Mlk_CommParam(RUT通信条件設定)											*/
/****************************************************************************/
static DWORD Mlk_CommParam(
	pUnitLocalInfo ld
	)
{
	DWORD	dwEvent;
	DWORD	dwNextMode;
	int		nRet;
	tRutSetCOMStatCommandParameter	CmdBuf;	/* COM条件設定用 */
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* SetCommParamコマンド設定 */
	SETDCHANNEL( CmdBuf.baudRate2, CmdBuf.baudRate1, sd->ComStat.baudRate )
	CmdBuf.byteSize = sd->ComStat.dataBits;
	CmdBuf.stopBits = sd->ComStat.stopBits;
	CmdBuf.parity = sd->ComStat.parity;
	nRet = SendCommandToRut( C_FINS_PCI_ICF_USE_BRIDGE, cRUT_DISPID_SETCOMSTAT, (BYTE *)&CmdBuf, sizeof( CmdBuf ) );
	if ( nRet < 0 ){
		FgwLog_report( ld->hLog, LOG_ERR, ErrSetComParamSend, gLogForms ,NULL, 0 , ld->cUnitProcName );
		/* 次状態(異常によりRUT切断処理)へ遷移 */
		dwNextMode = M_DISCONNECT;
		return( dwNextMode );
	}

	/* SetCommParamレスポンス確認 */
	dwEvent = RecvResponseFromRut( cRUT_DISPID_SETCOMSTAT, NULL, 0 );
	switch ( dwEvent ) {
	case cEVENT_OWN_RESPONSE_SUCCESS:		/* 正常レスポンス */
#ifdef __FGW_LOG_REPORT__
		FgwLog_report( ld->hLog, LOG_INFO, InfoSetComParam, gLogForms ,NULL, 0 , ld->cUnitProcName );
#endif
		/* 次状態(正常によりFINS受信(from App))へ遷移 */
/*		dwNextMode = M_RECV_FINS; */
		dwNextMode = M_COMM ;			/* MLKにとなって変更 k.ono */
		break;

	case cEVENT_OWN_COMMAND_3225_CONNECTED:	/* 3225(Connected)通知 */
		/* 自ユニットのキューをクリア */
		Fins_cancelReceivedDataFromQueue( sd->hFinsReceiver, sd->MyAddr.byUnitAddr);
		/* 次状態(再接続通知によりRUT通信条件設定)へ遷移 */
		dwNextMode = M_COMMPARAM;
		break;

	default:
		FgwLog_report( ld->hLog, LOG_ERR, ErrSetComParam, gLogForms ,NULL, 0 , ld->cUnitProcName );
		/* 次状態(異常によりRUT切断処理)へ遷移 */
		dwNextMode = M_DISCONNECT;
		break;
	}

	return ( dwNextMode );
}

/****************************************************************************/
/*	Mlk_Terminate(SWAY終了処理)											*/
/****************************************************************************/
static DWORD Mlk_Terminate(
	pUnitLocalInfo ld
	)
{
	DWORD	dwNextMode;

	/* 終了状態へ遷移 */
	dwNextMode = M_END;

	return ( dwNextMode );
}


/****************************************************************************/
/*	Mlk_DisConnect(RUT切断処理)											*/
/****************************************************************************/
static DWORD Mlk_DisConnect(
	pUnitLocalInfo ld
	)
{
	DWORD	dwEvent;
	DWORD	dwNextMode;
	int		nRet;
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* Disconnectコマンド設定 */
	nRet = SendCommandToRut( C_FINS_PCI_ICF_USE_BRIDGE, cRUT_DISPID_DISCONNECT, NULL, 0 );
	if ( nRet < 0 ){
		FgwLog_report( ld->hLog, LOG_ERR, ErrDisConnectSend, gLogForms ,NULL, 0 , ld->cUnitProcName );
		/* 次状態(異常によりSway終了処理)へ遷移 */
		dwNextMode = M_TERMINATE;
		return( dwNextMode );
	}

	/* Disconnectレスポンス確認 */
	dwEvent = RecvResponseFromRut( cRUT_DISPID_DISCONNECT, NULL, 0 );
	switch ( dwEvent ) {
	case cEVENT_OWN_RESPONSE_SUCCESS:		/* 正常レスポンス */
#ifdef __FGW_LOG_REPORT__
		FgwLog_report( ld->hLog, LOG_INFO, InfoDisconnectRut, gLogForms ,NULL, 0 , ld->cUnitProcName );
#endif
		break;
	default:
		FgwLog_report( ld->hLog, LOG_ERR, ErrDisConnectRut, gLogForms ,NULL, 0 , ld->cUnitProcName );
		break;
	}

	/* 次状態(正常/異常に関らずSway終了処理)へ遷移 */
	dwNextMode = M_TERMINATE;

	return ( dwNextMode );
}


/****************************************************************************/
/*モジュール名称: Mlk_Comm													*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 対RUN&RUT通信処理											*/
/*呼 出 し 形 式: Mlk_Comm(pUnitLocalInfo ld)								*/
/*--------------------------------------------------------------------------*/
/*引		  数: pUnitLocalInfo ld 	 ユニット情報						*/
/*リ タ ー ン 値: DWORD		次状態											*/
/*機		  能: 対RUN&RUT通信処理を行う									*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: ・現在の処理状態を保存する								*/
/*				  ・受信処理を行う											*/
/*				  ・受信処理から返却された状態に従って次の状態を決める		*/
/*				  ・次の状態を返却する										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/*				: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC  小野   :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*	*A*	 :		: OSK 大貫	  :02/06/06:エラー処理削除						*/
/*		 :		:			  :		   :0501コマンド対応追加				*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static DWORD Mlk_Comm(
	pUnitLocalInfo ld
	)
{
	DWORD	dwNextMode;
	DWORD	dwEvent;
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* アプリケーションからのコマンド受信 */
	dwEvent = RecvCommand() ;
	switch ( dwEvent ) {
	case cEVENT_OTHER_COMMAND:				/* 他宛てコマンド */
#ifdef __FGW_LOG_REPORT__
		FgwLog_report( ld->hLog, LOG_INFO, InfoRecvFins, gLogForms ,NULL, 0 , ld->cUnitProcName );
#endif
		/* 次状態(正常により上位リンクコマンドへの変換)へ遷移 */
		dwNextMode = M_COMM ;

		break;

	case cEVENT_OWN_COMMAND_3225_WRITE:	/* 3225(Write)通知 */
		dwNextMode = M_COMM ;
		break ;

	case cEVENT_OWN_COMMAND_3225_CONNECTED:	/* 3225(Connected)通知 */
		/* 自ユニットのキューをクリア */
		Fins_cancelReceivedDataFromQueue( sd->hFinsReceiver, sd->MyAddr.byUnitAddr);
		/* 次状態(再接続通知によりRUT通信条件設定)へ遷移 */
		dwNextMode = M_COMMPARAM;
		break;

	case cEVENT_OWN_COMMAND_0501:	/* FINS 0501	*A*/
		break;						/* 受信を継続	*A*/

	case cEVENT_RECV_TIMEOUT:	/* 暫定 */
		break;					/* 受信状態を継続 */

	case cEVENT_STATUS_QUO:		/* 現状維持 */
		dwNextMode = M_COMM ;
		break ;

	case cEVENT_FAILED :		/* エラーが発生 */
		dwNextMode = M_COMM ;	/*A*/
		break ;

	default:
		/* 次状態(異常によりRUT切断処理)へ遷移 */
		dwNextMode = M_DISCONNECT;
		break;
	}
	return( dwNextMode );
}




#endif



#ifdef NB_V1 //暫定
void MlkTransaction()
{
	DWORD	i;
	DWORD	dwMode = M_INITIAL;
	pConvertBuffer	pConvBuf;
	pFuncTable	pTable;
	pUnitLocalInfo ld = gUnitLocalInfo;

	/* 状態遷移関数の初期化 */
	pTable = gFuncTable;

	do {
		for ( i = M_INITIAL; i < M_END; i++ ){
			if( pTable[i].dwMode == dwMode ){
				DBG_LOGP(("MEMLINK: MlkTransaction pTable[%d].dwMode=%d dwMode=%d gUnitLocalInfo->pSharedUnitInfo=%p\n", i, pTable[i].dwMode, dwMode, gUnitLocalInfo->pSharedUnitInfo ));
				dwMode = pTable[i].func( ld );
				gUnitLocalInfo->pSharedUnitInfo->nspMode = dwMode;
				break;
			}
		}
	} while ( dwMode != M_END );
}
#else
void MlkTransaction(void)
{
	DWORD	dwEvent;

	// COMポートの初期化を行う
	// COMポートからのメモリリンクコマンドの受信とキュー実行を行うスレッドを起動
	Mlk_Initial();

	do{
		//FINSコマンドを監視し、飛んできたFINSコマンドをキューに積む
		//キューは別スレッドで処理される
		dwEvent = RecvCommand();
	}while( cEVENT_RECV_SIGNAL != dwEvent );

	Mlk_DisConnect();
}
#endif
