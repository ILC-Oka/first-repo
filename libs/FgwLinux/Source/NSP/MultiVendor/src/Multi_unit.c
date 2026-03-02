/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifdef __USAGE
%C

%C is The MULTI_UNIT of FGW-APT
#endif

/*----------------------------------------------------
 * module version : 1
 *----------------------------------------------------*/
//_asm("_sysedit: equ 1");

#include <stdlib.h>
#include <sys/types.h>
#include <signal.h>
//#include <UNIX/os9def.h>
#include <string.h>

#include <FgwSyncObj.h>

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>
#include <FgwMsgLog.h>

#include "Multi_Unit.h"
#include "Multi_Common.h"
#include "Multi_Profile.h"
#include "Multi_Trans.h"

#include "errmsg.h"

/*------------------------------------------------------------------------
 * global data
 *------------------------------------------------------------------------*/
tUnitLocalInfo				ld;						/* 固有メモリ */
tUnitSharedInfo				sd;						/* 共有メモリ */
pFinsMultiVarConvertTable	gConvertTable;
int							gDeviceNo;	/**< PORTA用に動作している場合は0、PORTB用に動作している場合は1 */


/*************************************************************
 *	シグナルハンドラ(SIGINT, SIGTERM発生時)
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
static void Multi_ExitProc( int signal )
{
	printf("Line:%d signal=%d\n",__LINE__,signal);

#ifdef __FGW_LOG_REPORT__
	FgwLog_report( ld.hLog, LOG_WARNING, WarnRecvSignal, gLogForms ,NULL, 0 , ld.cUnitProcName );
#endif

	sd.signalOccurred = TRUE;
//	_os_rte();
}

/*************************************************************
 *	終了ハンドラ(exit呼び出し時)
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
static void Multi_ExitUnit( void )
{
	/* Finsログの削除 */
	if ( ld.hLog ) {
		FgwLog_report( ld.hLog, LOG_INFO, InfoStopReceiver, gLogForms, NULL, 0 , ld.cUnitProcName );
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

	/* 変換テーブル領域の解放 */
	if ( gConvertTable ) {
		free ( gConvertTable );
		gConvertTable = NULL;
	}
}

/*************************************************************
 *	エリア確保(ユニットで使用する領域)
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 *------------------------------------------------------------
 *	補足説明：コマンド変換用バッファの確保
 **************************************************************/
static BOOL Multi_InitialMemory( void )
{
	char sharedMemoryName[cFGWSHAREDMEM_MEMORYNAME_LENGTH];

	sprintf(sharedMemoryName, "%s%s", cMULTI_SHMEM_NAME, ld.cUnitProcName);

	/* 送受信領域の初期化 */
	Multi_ClearConvertBuffer( -1 );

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
void Multi_StartUnit( void )
{
	char	byFinsPortName[20];
	char	cLogName[128];
	int		nRet;
	BOOL	bRet;

	/* ユニット名の作成 */
	strcpy( cLogName, "FGW-" );
	strcat( cLogName, ld.cUnitProcName );

	/* FgwLogのオープン(ユニット名) */
	ld.hLog = FgwLog_open( NULL, cLogName );
	if ( ld.hLog == NULL )
		exit( EXIT_FAILURE );

	/* ユニットで使用する領域の確保 */
	bRet = Multi_InitialMemory();
	if ( bRet == FALSE )
		exit( EXIT_FAILURE );

	/* 自ユニット番号取得 */
	nRet = Multi_GetMyUnitNumber();
	if( nRet < 0)
		exit( EXIT_FAILURE );
	sd.MyAddr.byUnitAddr = (BYTE)nRet;	

	/* 自ノード番号取得 */
	nRet = Multi_GetMyNodeNumber();
	if( nRet < 0)
		exit( EXIT_FAILURE );
	sd.MyAddr.byNodeAddr = (BYTE)nRet;

	/* Finsポートのオープン(ユニットID) */
	strcpy( byFinsPortName, ld.cUnitProcName );
	sd.hFinsReceiver = Fins_new( sd.MyAddr.byUnitAddr, byFinsPortName );
	if ( sd.hFinsReceiver == NULL ) {
		FgwLog_report( ld.hLog, LOG_ERR, ErrFinsNew, gLogForms ,NULL, 0 , ld.cUnitProcName, byFinsPortName );
		exit( EXIT_FAILURE );
	}
	
	/* NSPとしての登録 */
	nRet = Fins_changeNetworkProvider( sd.hFinsReceiver, sd.MyAddr.byNodeAddr, 2048 );
	if ( nRet ) {
		FgwLog_report( ld.hLog, LOG_ERR, ErrFinsNet, gLogForms ,NULL, 0 , ld.cUnitProcName, byFinsPortName );
		exit( EXIT_FAILURE );
	}

	/* ユニット情報の取得 */
	bRet = Multi_ReadProfile();
	if ( bRet == FALSE )
		exit( EXIT_FAILURE );
	
#if 0
	//TODO: lunux

	/* プライオリティの設定 */
	bRet = FgwProfile_setPriorityEx( cFGWPROFILE_FILENAME, ld.cUnitProcName);
	if( bRet == FALSE ){
		FgwLog_report( ld.hLog, LOG_ERR, ErrSetPriority, gLogForms ,NULL, 0 , ld.cUnitProcName, byFinsPortName );
		exit( EXIT_SUCCESS );
	}
#endif
}

/*************************************************************
 *	メイン処理
 **************************************************************/
int main( int argc, char *argv[] )
{
	char	*pDeviceNo;
	int		nDeviceNo = -1;
	HANDLE	hLog = NULL;
	int		opt;
	extern char	*optarg;

	/* 終了処理の登録 */
	atexit( Multi_ExitUnit );

	/* シグナル登録 */
	signal(SIGINT, Multi_ExitProc);		/* (3) keyboard interrupt */
	signal(SIGTERM, Multi_ExitProc);	/* (36)termination request */

	/* オプションの確認 */
	while((opt=getopt(argc,argv,"n:"))!=-1) 
	{
		switch(opt) 
		{
		case 'n':
			pDeviceNo = optarg;
			sscanf(pDeviceNo, "%d", &nDeviceNo);
			sprintf( ld.cUnitProcName, cMULTIUNIT_PROCNAME, nDeviceNo);
			/* グローバル保持 */
			gDeviceNo = nDeviceNo;
			break;

		default:  /* 無効なオプション指定 */
			hLog = FgwLog_open( NULL, cMULTIUNIT_LOGNAME );
			if ( hLog ) {
				FgwLog_report( hLog, LOG_ERR, ErrArgment, gLogForms ,NULL, 0 , cMULTIUNIT_NAME, argc, argv[0] );
				FgwLog_close( hLog );
			}
			exit( EXIT_FAILURE );
			break;
		}
	}
	if(nDeviceNo == -1){
		hLog = FgwLog_open( NULL, cMULTIUNIT_LOGNAME );
		if ( hLog ) {
			FgwLog_report( hLog, LOG_ERR, ErrArgment, gLogForms ,NULL, 0 , cMULTIUNIT_NAME, argc, argv[0] );
			FgwLog_close( hLog );
		}
		exit( EXIT_FAILURE );
	}

	/* トランザクションセンタ */
	Multi_Transaction();
	
	/* ユニット終了(Multi_ExitUnitが呼ばれる)処理 */
	return	EXIT_SUCCESS;
}

