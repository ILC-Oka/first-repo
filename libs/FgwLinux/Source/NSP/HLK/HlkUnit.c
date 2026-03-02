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
//#include <UNIX/os9def.h>

#include <FgwSyncObj.h>

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>
#include <FgwMsgLog.h>

#include "HlkUnit.h"
#include "NspCommon.h"
#include "HlkCommon.h"
#include "HlkProfile.h"
#include "errmsg.h"

/*------------------------------------------------------------------------
 * global data
 *------------------------------------------------------------------------*/
tUnitLocalInfo				gUnitLocalData;			/* ローカル広域メモリの領域確保	*/
tUnitSharedInfo				gUnitShareData;
pUnitLocalInfo				ld = &gUnitLocalData;	/* ローカル広域メモリのポインタ	*/
pUnitSharedInfo				sd = &gUnitShareData;
pFinsSyswayVarConvertTable	gConvertTable;
tConvertBuffer				ComResBuf;					/* 送受信用バッファ			*/

/*************************************************************
 *	シグナルハンドラ(SIGINT, SIGTERM発生時)
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
static void ExitProc( int Sig )
{
	_FgwLogRepo1( LOG_WARNING, WarnRecvSignal, ld->cUnitProcName );
	sd->signalOccurred = TRUE;
//	_os_rte();
}

/*************************************************************
 *	終了ハンドラ(exit呼び出し時)
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
static void ExitUnit ( void )
{
	/* Finsログの削除 */
	if ( ld->hLog ) {
		_FgwLogRepo1( LOG_INFO, InfoStopReceiver, ld->cUnitProcName );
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
static BOOL InitialMemory( void )
{
	/* 送受信領域の初期化 */
	memset( &ComResBuf, 0, sizeof( tConvertBuffer ));
	sd->pComResBuf = &ComResBuf;
	return TRUE;
}

/*************************************************************
 *	ユニット起動時の初期処理
 *------------------------------------------------------------
 *	戻り値 : なし
 *------------------------------------------------------------
 *	補足説明：シリアルユニットとしての初期化処理
 *			：(ユニット情報取得、FinsGateway初期化処理)
 **************************************************************/
static void StartUnit( void )
{
	char	cLogName[32];
	int		nRet;
	BOOL	bRet;

	/* ユニット名の作成 */
	strcpy( cLogName, "FGW-" );
	strcat( cLogName, ld->cUnitProcName );

	/* FgwLogのオープン(ユニット名) */
	ld->hLog = FgwLog_open( NULL, cLogName );
	DBG_PRINT2( "HLK: log name:%s\n", cLogName );
	if ( ld->hLog == NULL ){
		exit( EXIT_FAILURE );
	}

	/* ユニットで使用する領域の確保 */
	bRet = InitialMemory();
	DBG_PRINT( "HLK: InitialMamory\n" );
	if ( bRet == FALSE ){
		exit( EXIT_FAILURE );
	}

	/* 自ユニット番号取得 */
	if( ( nRet = GetMyUnitNumber() ) < 0){
		exit( EXIT_FAILURE );
	}
	sd->MyAddr.byUnitAddr = (BYTE)nRet;
	DBG_PRINT2( "HLK: UnitAddr=%d\n", nRet );

	/* 自ノード番号取得 */
	if( ( nRet = GetMyNodeNumber() ) < 0){
		exit( EXIT_FAILURE );
	}
	sd->MyAddr.byNodeAddr = (BYTE)nRet;
	DBG_PRINT2( "HLK: NodeAddr=%d\n", nRet );

	/* Finsポートのオープン(ユニットID) */
	sd->hFinsReceiver = Fins_new( sd->MyAddr.byUnitAddr, ld->cUnitProcName );
	if ( sd->hFinsReceiver == NULL ) {
		_FgwLogRepo2( LOG_ERR, ErrFinsNew, ld->cUnitProcName, ld->cUnitProcName );
		exit( EXIT_FAILURE );
	}
	DBG_PRINT( "HLK: Fins_new\n" );

	/* NSPとしての登録 */
	nRet = Fins_changeNetworkProvider( sd->hFinsReceiver, sd->MyAddr.byNodeAddr, 2048 );
	if ( nRet ) {
		_FgwLogRepo2( LOG_ERR, ErrFinsNet, ld->cUnitProcName, ld->cUnitProcName );
		exit( EXIT_FAILURE );
	}
	DBG_PRINT( "HLK: set as NSP\n" );

	/* ユニット情報の取得 */
	bRet = ReadProfile();
	if ( bRet == FALSE ){
		exit( EXIT_FAILURE );
	}

	/* プライオリティの設定 */
/*	Linux
	bRet = FgwProfile_setPriorityEx( cFGWPROFILE_FILENAME, ld->cUnitProcName);
	if( bRet == FALSE ){
		_FgwLogRepo2( LOG_ERR, ErrSetPriority, ld->cUnitProcName, ld->cUnitProcName );
		exit( EXIT_SUCCESS );
	}
*/
}

/*************************************************************
 *	メイン処理
 **************************************************************/
EXPORT int main( int argc, char *argv[] )
{
	int		nDeviceNo = -1;
	HANDLE	hLog = NULL;
	int		opt;
	extern char	*optarg;

	/* 終了処理の登録 */
	atexit( ExitUnit );

	/* シグナル登録 */
	signal(SIGINT,  ExitProc);	/* ( 3) keyboard interrupt  */
	signal(SIGTERM, ExitProc);	/* (36) termination request */

	/* オプションの確認 */
	while((opt=getopt(argc,argv,"n:"))!=-1)
	{
		switch(opt)
		{
		case 'n':
			nDeviceNo = atoi( optarg );
			DBG_PRINT2( "nDeviceNo == %d\n", nDeviceNo );
			sprintf( ld->cUnitProcName, cHLKUNIT_PROCNAME, nDeviceNo);
			sd->nDeviceNo = nDeviceNo;
			break;
		default:  /* 無効なオプション指定 */
			ld->hLog = FgwLog_open( NULL, cHLKUNIT_LOGNAME );
			if ( ld->hLog ) {
				_FgwLogRepo3( LOG_ERR, ErrArgment, cHLKUNIT_NAME, argc, argv[0] );
				FgwLog_close( ld->hLog );
			}
			exit( EXIT_FAILURE );
			break;
		}
	}
	if(nDeviceNo == -1){
		DBG_PRINT( "nDeviceNo == -1\n" );
		ld->hLog = FgwLog_open( NULL, cHLKUNIT_LOGNAME );
		if ( ld->hLog ) {
			_FgwLogRepo3( LOG_ERR, ErrArgment, cHLKUNIT_NAME, argc, argv[0] );
			FgwLog_close( hLog );
		}
		exit( EXIT_FAILURE );
	}

	/* Swayユニット初期化 */
	DBG_PRINT( "HLK: Init Unit!\n" );
	StartUnit();

	/* トランザクションセンタ */
	DBG_PRINT( "HLK: Transaction!\n" );
	SwayTransaction();

	/* ユニット終了 */
	return	EXIT_SUCCESS;
}

