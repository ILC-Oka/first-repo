/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifdef __USAGE
%C

%C is The HLK_UNIT of FGW-APT
#endif

/*----------------------------------------------------
 * module version : 1
 *----------------------------------------------------*/
//_asm("_sysedit: equ 1");

#include <stdlib.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>

#include <FgwSyncObj.h>

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>
#include <FgwGenlib.h>
#include <FgwMsgLog.h>

#include "MlkUnit.h"
#include "NspCommon.h"
#include "MlkCommon.h"
#include "mlkque.h"
#include "MlkProfile.h"
#include "MLKEMIF.h"

#define	_CONST_gLogForms_
#include "errmsg.h"

#ifdef NB_V1 //暫定

#define	MSGNUMFROMRUN		(64)					/* RUNからのメッセージ最大個数	*/
#define	MSGNUMFROMRUT		(64)					/* RUTからのメッセージ最大個数	*/
#define	MSGNUMTORUT			(64)					/* RUTへのメッセージ最大個数	*/
#define	MSGLENFROMRUN		(1024)					/* RUNからのメッセージ最大長 	*/
#define	MSGLENFROMRUT		(1024)					/* RUTからのメッセージ最大長 	*/
#define	MSGLENTORUT			(1024)					/* RUTへのメッセージ最大長 		*/
/*------------------------------------------------------------------------
 * global data
 *------------------------------------------------------------------------*/
tUnitLocalInfo				gUnitLocalData;						/* 共有メモリを保有する			*/
pUnitLocalInfo				gUnitLocalInfo = &gUnitLocalData;	/* 共有メモリ内にユニット情報	*/
// pFinsSyswayVarConvertTable	gConvertTable;

extern tQueHnd	hQue_FromRUN ;						/* RUNからの電文を格納するバッファ */
extern tQueHnd	hQue_FromRUT ;						/* RUTからの電文を格納するバッファ */
extern tQueHnd	hQue_ToRUT ;						/* RUTへ送る電文を格納するバッファ */


#else

/*------------------------------------------------------------------------
 * global data
 *------------------------------------------------------------------------*/
tUnitSharedInfo				gpUnitSharedInfo;		/* 共有メモリを保有する			*/

tUnitLocalInfo				ld;						/* ユニット情報	*/
tUnitSharedInfo				sd;

extern	void	MlkTransaction(void);
extern  void	removeMlkQueue( void );
#endif


/*************************************************************
 *	終了ハンドラ(exit呼び出し時)
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
#ifdef NB_V1 //暫定
static void ExitUnit ( void )
{
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	/* Finsログの削除 */
	if ( ld->hLog ) {
		FgwLog_report( ld->hLog, LOG_INFO, InfoStopReceiver, gLogForms ,NULL, 0 , ld->cUnitProcName );
		FgwLog_close( ld->hLog );
		ld->hLog = NULL;
	}

	/* Finsポートの削除 */
	if ( sd ) {
		if ( sd->hFinsReceiver ) {
			Fins_delete( sd->hFinsReceiver );
			sd->hFinsReceiver = NULL;
		}
	}

	/* message log */
	if ( sd->messageLog ) {
		FgwMsgLog_delete();
	}

	/* 共有メモリの解放 */
	if ( ld->hSharedUnitData ){
	    FgwShmem_delete( ld->hSharedUnitData );
		ld->hSharedUnitData = NULL;
	}

	// /* 変換テーブル領域の解放 */
	// if ( gConvertTable ) {
	// 	free ( gConvertTable );
	// 	gConvertTable = NULL;
	// }

	/* イベントメモリの開放 */
	Mlk_EmIf_Quit() ;

	/* 電文格納用バッファの開放 */
	Mlk_Que_RUN_deleteBuffer(hQue_FromRUN) ;
	Mlk_Que_RUN_deleteBuffer(hQue_FromRUT) ;
	Mlk_Que_RUN_deleteBuffer(hQue_ToRUT) ;
}
#else
static void ExitUnit ( void )
{
	/* Finsログの削除 */
	if ( ld.hLog ) {
		FgwLog_report( ld.hLog, LOG_INFO, InfoStopReceiver, gLogForms ,NULL, 0 , ld.cUnitProcName );
		FgwLog_close( ld.hLog );
		ld.hLog = NULL;
	}

	/* Finsポートの削除 */
	if ( sd.hFinsReceiver ) {
		Fins_delete( sd.hFinsReceiver );
		sd.hFinsReceiver = NULL;
	}

	/* message log */
	if ( sd.messageLog ) {
		FgwMsgLog_delete();
	}

	/* 共有メモリの解放 */
	if ( ld.hSharedUnitData ){
	    FgwShmem_delete( ld.hSharedUnitData );
		ld.hSharedUnitData = NULL;
	}

	/* イベントメモリの開放 */
	Mlk_EmIf_Quit() ;

	/* 電文格納用バッファの開放 */
	removeMlkQueue();
}
#endif


/*************************************************************
 *	シグナルハンドラ(SIGINT, SIGTERM発生時)
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
#ifdef NB_V1 //暫定
static void ExitProc( void )
{
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld->hLog, LOG_WARNING, WarnRecvSignal, gLogForms ,NULL, 0 , ld->cUnitProcName );
#endif
	sd->signalOccurred = TRUE;
	// _os_rte();
}


#else
static void ExitProc( int nouse )
{
#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_WARNING, WarnRecvSignal, gLogForms ,NULL, 0 , ld.cUnitProcName );
#endif

	sd.signalOccurred = TRUE;
}
#endif

#ifdef NB_V1 //暫定

/****************************************************************************/
/*モジュール名称: InitialMemory												*/
/*モジュール番号: X.X.X 													*/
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
/*外  部  変  数: gUnitLocalInfo->pSharedUnitInfo シェアードメモリ			*/
/*				: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC  小野   :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static BOOL InitialMemory( void )
{
	char sharedMemoryName[cFGWSHAREDMEM_MEMORYNAME_LENGTH];
	pUnitLocalInfo ld = gUnitLocalInfo;

	sprintf(sharedMemoryName, "%s%s", cMLK_SHMEM_NAME, ld->cUnitProcName);
	ld->hSharedUnitData = FgwShmem_new(
					sharedMemoryName,
					sizeof(tUnitSharedInfo),
					eFgwSyncObj_Type_monitor,
//					NULL,   //Linux対応
					NULL);
    if ( ld->hSharedUnitData == NULL ){
    	FgwLog_report( ld->hLog, LOG_ERR, ErrLogFgwShmem_new, gLogForms, NULL, 0, ld->cUnitProcName );
		return( FALSE );
	}
    ld->pSharedUnitInfo = (pUnitSharedInfo)(ld->hSharedUnitData)->baseAddr->data;

	/* 送受信領域の初期化 */
	memset( &(ld->pSharedUnitInfo->ComResBuf), 0, sizeof( tConvertBuffer ));

	/* RUNからの電文を格納するバッファ */
	hQue_FromRUN = Mlk_Que_RUN_createBuffer(MSGLENFROMRUN, MSGNUMFROMRUN) ;
	if ( hQue_FromRUN < 0 ){		/* バッファ確保失敗	*/
		return ( FALSE ) ;
	}

	/* RUTからの電文を格納するバッファ */
	hQue_FromRUT = Mlk_Que_RUN_createBuffer(MSGLENFROMRUT, MSGNUMFROMRUT) ;
	if ( hQue_FromRUT < 0 ){		/* バッファ確保失敗	*/
		return ( FALSE ) ;
	}

	/* RUTへの電文を格納するバッファ */
	hQue_ToRUT = Mlk_Que_RUN_createBuffer(MSGLENTORUT, MSGNUMTORUT) ;
	if ( hQue_FromRUT < 0 ){		/* バッファ確保失敗	*/
		return ( FALSE ) ;
	}

	/* PTメモリを確保する */
	if ( !Mlk_EmIf_Init() ){
		return ( FALSE ) ;
	}

	return( TRUE );
}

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
	BYTE	byFinsPortName[20];
	char	cLogName[128];
	int		nRet;
	BOOL	bRet;
	pUnitLocalInfo ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd;

	/* ユニット名の作成 */
	strcpy( cLogName, "FGW-" );
	strcat( cLogName, ld->cUnitProcName );

	/* FgwLogのオープン(ユニット名) */
	ld->hLog = FgwLog_open( NULL, cLogName );
	if ( ld->hLog == NULL ){
		ERR_LOGP(("MEMLINK: error: FgwLog_open.\n"));
		exit( EXIT_FAILURE );
	}

	/* ユニットで使用する領域の確保 */
	DBG_LOGP(("MEMLINK: do!! InitialMemory\n" ));
	bRet = InitialMemory();
	if ( bRet == FALSE ){
		ERR_LOGP(("MEMLINK: error: initial work memory.\n"));
		exit( EXIT_FAILURE );
	}
	sd = ld->pSharedUnitInfo;
	DBG_LOGP(("MEMLINK: done: InitialMemory ld=%p sd=%p\n", ld, sd ));

	/* 自ユニット番号取得 */
	if( ( nRet = GetMyUnitNumber( ld ) ) < 0){
		ERR_LOGP(("MEMLINK: error: GetMyUnitNumber.\n"));
		exit( EXIT_FAILURE );
	}
	sd->MyAddr.byUnitAddr = (BYTE)nRet;	
	DBG_LOGP(("MEMLINK: GetMyUnitNumber=%u.\n", sd->MyAddr.byUnitAddr ));

	/* 自ノード番号取得 */
	if( ( nRet = GetMyNodeNumber( ld ) ) < 0){
		ERR_LOGP(("MEMLINK: error: GetMyNodeNumber.\n"));
		exit( EXIT_FAILURE );
	}
	sd->MyAddr.byNodeAddr = (BYTE)nRet;	
	DBG_LOGP(("MEMLINK: GetMyNodeNumber=%u.\n", sd->MyAddr.byNodeAddr ));

	/* Finsポートのオープン(ユニットID) */
	strcpy( byFinsPortName, ld->cUnitProcName );
	sd->hFinsReceiver = Fins_new( sd->MyAddr.byUnitAddr, byFinsPortName );
	if ( sd->hFinsReceiver == NULL ) {
		ERR_LOGP(("MEMLINK: error: Fins_new(%d).\n", sd->MyAddr.byUnitAddr ));
		FgwLog_report( ld->hLog, LOG_ERR, ErrFinsNew, gLogForms ,NULL, 0 , ld->cUnitProcName, byFinsPortName );
		exit( EXIT_FAILURE );
	}
	DBG_LOGP(("MEMLINK: Fins_new=%lu.\n", (DWORD) sd->hFinsReceiver ));
	
	/* NSPとしての登録 */
	nRet = Fins_changeNetworkProvider( sd->hFinsReceiver, sd->MyAddr.byNodeAddr, 2048 );
	if ( nRet ) {
		ERR_LOGP(("MEMLINK: error: Fins_changeNetworkProvider.\n" ));
		FgwLog_report( ld->hLog, LOG_ERR, ErrFinsNet, gLogForms ,NULL, 0 , ld->cUnitProcName, byFinsPortName );
		exit( EXIT_FAILURE );
	}

	DBG_LOGP(("MEMLINK: do!! ReadProfile\n" ));
	/* ユニット情報の取得 */
	bRet = ReadProfile( ld );
	if ( bRet == FALSE ){
		ERR_LOGP(("MEMLINK: error: ReadProfile=%s\n", bRet ? "TRUE":"FALSE" ));
		exit( EXIT_FAILURE );
	}
	DBG_LOGP(("MEMLINK: done ReadProfile\n" ));
#if 0	//TODO: linux
	/* プライオリティの設定 */
	bRet = FgwProfile_setPriorityEx( cFGWPROFILE_FILENAME, ld->cUnitProcName);
	if( bRet == FALSE ){
		FgwLog_report( ld->hLog, LOG_ERR, ErrSetPriority, gLogForms ,NULL, 0 , ld->cUnitProcName, byFinsPortName );
		exit( EXIT_SUCCESS );
	}
#endif

	//フラグ変数の初期化
	sd->sr_ESC = -1;
	sd->sr_msgInp = 0;
	sd->sr_msgOut = 0;
	sd->sr_msgScn = 0;
	sd->sr_msgLen = 0;
}



#endif


void ConfigUnit( int argc, char *argv[] )
{
	int		nDeviceNo = -1;
	HANDLE	hLog = NULL;
	int		opt;
	extern char	*optarg;	/* getopt() */
#ifdef NB_V1 //暫定
	pUnitLocalInfo ld = gUnitLocalInfo;	
#endif

	/* 終了処理の登録 */
	atexit( ExitUnit );

	/* シグナル登録 */
	signal(SIGINT,  ExitProc);	/* (3) keyboard interrupt */
	signal(SIGTERM, ExitProc);	/* (36)termination request */

	/* オプションの確認 */
	while((opt = getopt(argc,argv,"n:")) != -1)
	{
		switch(opt)
		{
		case 'n':
			sscanf(optarg, "%d", &nDeviceNo);
#ifdef NB_V1 //暫定
			sprintf( ld->cUnitProcName, cMLKUNIT_PROCNAME, nDeviceNo);
			ld->nPortNo = nDeviceNo;
#else
			sprintf( ld.cUnitProcName, cMLKUNIT_PROCNAME, nDeviceNo);
			ld.nPortNo = nDeviceNo;
#endif
			break;
		default:  /* 無効なオプション指定 */
			hLog = FgwLog_open( NULL, cMLKUNIT_LOGNAME );
			if ( hLog ) {
				FgwLog_report( hLog, LOG_ERR, ErrArgment, gLogForms ,NULL, 0 , cMLKUNIT_NAME, argc, argv[0] );
				FgwLog_close( hLog );
			}
			exit( EXIT_FAILURE );
			break;
		}
	}

	if(nDeviceNo == -1){
		hLog = FgwLog_open( NULL, cMLKUNIT_LOGNAME );
		if ( hLog ) {
			FgwLog_report( hLog, LOG_ERR, ErrArgment, gLogForms ,NULL, 0 , cMLKUNIT_NAME, argc, argv[0] );
			FgwLog_close( hLog );
		}
		exit( EXIT_FAILURE );
	}
}

/*************************************************************
 *	メイン処理
 **************************************************************/
int main( int argc, char *argv[] )
{
	ConfigUnit( argc, argv );

	/* トランザクションセンタ */
	MlkTransaction();

	/* ユニット終了(ExitUnitが呼ばれる)処理 */
	exit( EXIT_SUCCESS );
	return	0;
}
