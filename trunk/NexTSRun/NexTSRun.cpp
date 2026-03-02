/*
 @file NexTSRun.cpp
 NEXトラブルシュータの異常監視における処理群（For TrenProc）
*/

#if 0
#include "nsbs.h"
#ifdef	_OS9000
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#include <memory.h>
#include <types.h>

#include <dir.h>
#undef DM_COPY					/* windef.hで定義されている */
#include <sg_codes.h>
#include <srvcb.h>	 
#include <ctype.h>	 
#include "unix\stat.h"

#else /* _OS9000 */
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#ifdef _WIN32_WCE
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif /* _OS9000 */
#include "dlogrun.h"
#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>
#include <PnlOpelog.h>
#ifndef _WIN32_WCE
#include <io.h>
#include <time.h>
#endif

#include "TagUtl.h"

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */

#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>

#include <PnlDlog.h>
#include <StructOpelog.h>
#include "CodeUtility.h"

#include <NSConst.h>
#endif //0
#include "runv3commoninclude.h"
#include "CodeUtility.h"

#ifdef	_LINUX
#include "host.h"
#include "CFfuncs.h"	// CFアクセス関数用
#define DllExport

#else //_OS9000
#define DllExport    __declspec( dllexport )
#endif //_OS9000

/**
 NEXトラブルシュータの異常監視情報の共有用データモジュールを作成する。
 
 @param		pHandle I:PPANEL_USER_DLLのポインタ
 @param		*nRetCode O:リターンコード
 @param		nMode I:モード（未使用）
 
 @return	int 0：異常なし/0以外：異常発生
 
 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
int NexTSObserveInfoInit( PPANEL_RUN_GLOBAL pprgGlobal )
{
	char				txtbuf[64]		= { 0 };						// ﾌｧｲﾙﾊﾟｽ
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmTSname		= PANEL_NEX_TS_ERROR_DATA_NAME;	// NEXﾄﾗﾌﾞﾙｼｭｰﾀ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	FILE*				file			= NULL;
	char              check_data_module[64] = {0};
	
	int nRet = 0;

	if( !pprgGlobal ){ return -3; }

	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();	
	
	// 異常監視情報格納用のデータモジュールを作成する
	int Size = sizeof( long ) + sizeof( TS_ERRORHOST_INFO ) * pTbShootCfg->observeFault.numOfHosts;
	//[NSV3 Porting]::if shared memory PANEL_NEX_TS_ERROR_DATA_NAME does not exist create it and inialise it, else just link it Planio:657
	snprintf(check_data_module, sizeof(check_data_module), "%s/%s-%d","/dev/shm", PANEL_NEX_TS_ERROR_DATA_NAME,getuid() );
	if (access(check_data_module,F_OK) != 0)
	{
		if( ( ec = _os_datmod( pmTSname,
							Size,
							&attr_rev, 
							&type_lang, 
     						( MP_OWNER_READ | MP_OWNER_WRITE ), 
     						( void** )&pmod_exec, 
     						( Mh_data* )&pmod_head ) ) != SUCCESS ){
			// エラーの場合は出来ているとしてリンクする。
		}else{
			/* 作成されたデータモジュールを初期化しておく */
			void* DataTemp = pmod_exec;
			memset( DataTemp, 0, Size );
			pprgGlobal->setNexErrorInfoHead( ( void* )pmod_head );
		}
	}
	else
	{
		ec = _os_link( &pmTSname, &pmod_head, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			return -3;
		}
	}
	
	/* データモジュールのポインタをセット */
	pprgGlobal->setNexErrorInfo( pmod_exec );
	pprgGlobal->setNexErrorInfoHead( ( void* )pmod_head );

	return 0;
}

/**
 NEXトラブルシュータの初期化を行う。(For TrendProc)
 Tbshoot.cfgの読み込みと異常監視情報のメモリ確保を行う
 
 @param		pHandle I:PPANEL_USER_DLLのポインタ
 @param		*nRetCode O:リターンコード
 @param		nMode I:モード（未使用）
 
 @return	void pointer（未使用）
 
 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void *NexTSInit(void *pHandle,int *nRetCode, int nMode)
{
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	void*				pErrorInfo		= NULL;
	char*				pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	PPANEL_SHARE_DATA 	pShareData 		= NULL;
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	FILE * fp = NULL;
	int nSize = 0;
#ifdef NB_V1
	unsigned long* pHostNum;
	PTS_ERRORHOST_INFO	pTsErrorHost;

	// _ErrSta
	NUM_NUM_RUN* NumError = NULL;
	ADDRESS_NUM* AddrError = NULL;

	// _AlarmFlg
	NUM_NUM_RUN* NumAlarmFlg = NULL;
	ADDRESS_NUM* AddrAlarmFlg = NULL;
	
	///////////////////////////////////////////////////////////////////
	// システム変数の情報をセットします。
	WORD HostNum;	// ホストの個数をセットします。
	unsigned long* ErrStaKey = NULL;
	unsigned long* AlarmFlgKey = NULL;

#endif

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	if( !pprgGlobal ){ return; }
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	/* データモジュールとリンク済み */
	if( pShareData ){
		;
	/* データモジュールとリンクしてない場合、リンクする */
	}else{
		ec = _os_link( &pmname, &pmod_head, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			*nRetCode = -3;
			return NULL;
		}
		pShareData = ( PPANEL_SHARE_DATA )pmod_exec;
		/* データモジュールのポインタをセット */
		pprgGlobal->setShareData( pShareData );
	}

	// Tbshoot.cfgのロード
	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();	
	loadTbshootCfg( pTbShootCfg, sizeof( TBSHOOT_CONFIG ) );
	
	// 異常監視用データモジュール作成
	*nRetCode = NexTSObserveInfoInit( pprgGlobal );
	if( *nRetCode != 0 ){
		goto INIT_ERROR;
	}
	
	// NEX異常監視情報のポインタを取得
	pErrorInfo = pprgGlobal->getNexErrorInfo();
#ifdef NB_V1
	pHostNum = ( unsigned long* )pErrorInfo;
#else
	unsigned long* pHostNum = ( unsigned long* )pErrorInfo;
#endif
	if( !pHostNum ){ *nRetCode = -1; goto INIT_ERROR; }

	// データモジュールにTbShoot.cfgの情報をセット
	*pHostNum = pTbShootCfg->observeFault.numOfHosts;
#ifdef NB_V1
	pTsErrorHost = ( PTS_ERRORHOST_INFO )( ( char* )pHostNum + sizeof( long ) );
#else
	PTS_ERRORHOST_INFO	pTsErrorHost = ( PTS_ERRORHOST_INFO )( ( char* )pHostNum + sizeof( long ) );
#endif
	for( int i = 0; i < pTbShootCfg->observeFault.numOfHosts; i++ ){
		pTsErrorHost[i].hostId =  pTbShootCfg->observeFault.hostInfo[i].hostId;
		pTsErrorHost[i].TSStatus = NEX_TS_ERROR_NON;
	}
	
#ifdef NB_V1
	// _ErrSta
	NumError = NULL;
	AddrError = NULL;

	// _AlarmFlg
	NumAlarmFlg = NULL;
	AddrAlarmFlg = NULL;
	
	///////////////////////////////////////////////////////////////////
	// システム変数の情報をセットします。
	HostNum = pTbShootCfg->observeFault.numOfHosts;	// ホストの個数をセットします。
	ErrStaKey = NULL;
	AlarmFlgKey = NULL;
#else
	// _ErrSta
	NUM_NUM_RUN* NumError = NULL;
	ADDRESS_NUM* AddrError = NULL;

	// _AlarmFlg
	NUM_NUM_RUN* NumAlarmFlg = NULL;
	ADDRESS_NUM* AddrAlarmFlg = NULL;
	
	///////////////////////////////////////////////////////////////////
	// システム変数の情報をセットします。
	WORD HostNum = pTbShootCfg->observeFault.numOfHosts;	// ホストの個数をセットします。
	unsigned long* ErrStaKey = NULL;
	unsigned long* AlarmFlgKey = NULL;
#endif
	// ホストの個数分、メモリを確保します。
	ErrStaKey = ( unsigned long* )calloc( HostNum, sizeof( unsigned long ) );
	AlarmFlgKey = ( unsigned long* )calloc( HostNum, sizeof( unsigned long ) );

	// 異常検知システム変数のキーをセットします。Nはホスト番号。
	//0xFFFF 0023 + (N-1) *0x0000 0080	_ErrSta		WORD
	//0xFFFF 0024 + (N-1) *0x0000 0080	_AlarmFlag	WORD
	for( int i = 0; i < HostNum; i++ )
	{
		ErrStaKey[i] = NEX_TS_CONTROLLER_ERROR_STATUS_VARIABLE_KEY + ((pTbShootCfg->observeFault.hostInfo[i].hostId-1)*NEX_TS_SYSTEM_VARIABLE_OFFSET);
		AlarmFlgKey[i] = NEX_TS_USER_ERROR_STATUS_VARIABLE_KEY + ((pTbShootCfg->observeFault.hostInfo[i].hostId-1)*NEX_TS_SYSTEM_VARIABLE_OFFSET);
	}

	// 異常監視を行うホスト数分メモリを確保する
	if( pTbShootCfg->observeFault.numOfHosts > 0 ){
		// 異常監視タグ用アドレス ErrSta
		NumError = pprgGlobal->getnumTSErrStaTag();
		AddrError = pprgGlobal->getTSErrStaTag();
		NumError = ( NUM_NUM_RUN* )calloc( pTbShootCfg->observeFault.numOfHosts, sizeof( NUM_NUM_RUN ) );
		if( !NumError ){ *nRetCode = -4; goto INIT_ERROR; }
		pprgGlobal->setnumTSErrStaTag( NumError );
		
		AddrError = ( ADDRESS_NUM* )calloc( pTbShootCfg->observeFault.numOfHosts, sizeof( ADDRESS_NUM ) );
		if( !AddrError ){ *nRetCode = -5; goto INIT_ERROR; }
		 pprgGlobal->setTSErrStaTag( AddrError );

		// モニタ情報の登録
		// @todo デバッグ用コード
		for( int i = 0; i < pTbShootCfg->observeFault.numOfHosts; i++ ){
			if( pTbShootCfg->observeFault.hostInfo[i].observerFlag == 2
			|| pTbShootCfg->observeFault.hostInfo[i].observerFlag == 3 ){
			PTAG_DEVICE pTagErrSta = ( PTAG_DEVICE )&AddrError[i].data.localdevDev;
			AddrError[i].nType = TYPE_TAGDEVICE;
			pTagErrSta->dwKey = ErrStaKey[i];
			pTagErrSta->nDev = TAG_AREANO;
			pTagErrSta->wHostID = pTbShootCfg->observeFault.hostInfo[i].hostId;
			}
		}
			
		// 異常監視タグ用アドレス AlarmFlg
		NumAlarmFlg = pprgGlobal->getnumTSAlarmFlgTag();
		AddrAlarmFlg = pprgGlobal->getTSAlarmFlgTag();
		NumAlarmFlg = ( NUM_NUM_RUN* )calloc( pTbShootCfg->observeFault.numOfHosts, sizeof( NUM_NUM_RUN ) );
		if( !NumAlarmFlg ){ *nRetCode = -6; goto INIT_ERROR; }
		pprgGlobal->setnumTSAlarmFlgTag( NumAlarmFlg );
		
		AddrAlarmFlg = ( ADDRESS_NUM* )calloc( pTbShootCfg->observeFault.numOfHosts, sizeof( ADDRESS_NUM ) );
		if( !AddrAlarmFlg ){ *nRetCode = -7; goto INIT_ERROR; }
		pprgGlobal->setTSAlarmFlgTag( AddrAlarmFlg );
		
		// モニタ情報の登録
		// @todo デバッグ用コード
		for( int i = 0; i < pTbShootCfg->observeFault.numOfHosts; i++ ){
			if( pTbShootCfg->observeFault.hostInfo[i].observerFlag == 1
			|| pTbShootCfg->observeFault.hostInfo[i].observerFlag == 3 ){
			PTAG_DEVICE pTagAlarm = ( PTAG_DEVICE )&AddrAlarmFlg[i].data.localdevDev;
			AddrAlarmFlg[i].nType = TYPE_TAGDEVICE;
			pTagAlarm->dwKey = AlarmFlgKey[i];
			pTagAlarm->nDev = TAG_AREANO;
			pTagAlarm->wHostID = pTbShootCfg->observeFault.hostInfo[i].hostId;
			}
		}
	}
	
	*nRetCode = 0;

	// m.sato For Debug	
	NS_MEM_FREE( ErrStaKey );
	NS_MEM_FREE( AlarmFlgKey );

	return NULL;


INIT_ERROR:
	NS_MEM_FREE( NumError );
	NS_MEM_FREE( AddrError );
	NS_MEM_FREE( NumError );
	NS_MEM_FREE( NumAlarmFlg );
	NS_MEM_FREE( AddrAlarmFlg );

	UnloadTbshootCfg( pTbShootCfg );
	return NULL;
}


/**
 NEXトラブルシュータのモニタ登録を行う。
 
 @param		pHandle I:PPANEL_USER_DLLのポインタ
 @param		nType I:タイプ（0：モニタ登録 1:デフォルト登録）

 @return	none
 
 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void NexTSSetAddress(void *pHandle,short nType)
{
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_RUN_WINDOW pprwGlobal = NULL;

	if( !pHandle ){ return; }

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pprwGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprwGlobal();

	if( !pprgGlobal ){ return; }

	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();

	NUM_NUM_RUN* NumErrSta = pprgGlobal->getnumTSErrStaTag();
	if( !NumErrSta ){ return; }
	ADDRESS_NUM* AddrErrSta = pprgGlobal->getTSErrStaTag();
	if( !AddrErrSta ){ return; }
	NUM_NUM_RUN* NumAlarmFlg = pprgGlobal->getnumTSAlarmFlgTag();
	if( !NumAlarmFlg ){ return; }
	ADDRESS_NUM* AddrAlarmFlg = pprgGlobal->getTSAlarmFlgTag();
	if( !AddrAlarmFlg ){ return; }
	
	// _ErrStaの登録
	// _AlarmFlgの登録
	switch( nType ){
	case 1:
		for( int i = 0; i < pTbShootCfg->observeFault.numOfHosts; i++ ){
			if( pTbShootCfg->observeFault.hostInfo[i].observerFlag == 2
			|| pTbShootCfg->observeFault.hostInfo[i].observerFlag == 3 ){
				IPSSDeviceAdrCopy2NumDefault( pHandle, &NumErrSta[i], &AddrErrSta[i] );
			}
			if( pTbShootCfg->observeFault.hostInfo[i].observerFlag == 1
			|| pTbShootCfg->observeFault.hostInfo[i].observerFlag == 3 ){
				IPSSDeviceAdrCopy2NumDefault( pHandle, &NumAlarmFlg[i], &AddrAlarmFlg[i] );
			}
		}
		break;
		
	case 0:
		for( int i = 0; i < pTbShootCfg->observeFault.numOfHosts; i++ ){
			if( pTbShootCfg->observeFault.hostInfo[i].observerFlag == 2
			|| pTbShootCfg->observeFault.hostInfo[i].observerFlag == 3 ){
				IPSSDeviceAdr2Local( pHandle, &NumErrSta[i], &AddrErrSta[i], CHECK_CHANNEL );
			}
			if( pTbShootCfg->observeFault.hostInfo[i].observerFlag == 1
			|| pTbShootCfg->observeFault.hostInfo[i].observerFlag == 3 ){
				IPSSDeviceAdr2Local( pHandle, &NumAlarmFlg[i], &AddrAlarmFlg[i], CHECK_CHANNEL );
			}
		}
		break;
		
	default:
		break;
	}
	
	return;
}

/// コントローラ異常が発生しているかどうかチェックする
static BOOL CheckErrSta( WORD ErrSta )
{
	// 上位3ビットのどれかににフラグが立っていればエラー
	if( ErrSta & NEX_TS_CONTROLLER_ERROR_FLAG ){
		return TRUE;
	}else{
		return FALSE;
	}
}

/// ユーザ異常が発生しているかどうかチェックする
static BOOL CheckAlarmFlg( WORD AlarmFlg )
{
	// 下位7ビットのどれかのビットにフラグが立っていればエラー
	if( AlarmFlg & NEX_TS_USER_ERROR_FLAG ){
		return TRUE;
	}else{
		return FALSE;
	}
}
/**
 NEXトラブルシュータのモニタを行う。
 
 @param		pHandle I:PPANEL_USER_DLLのポインタ
 
 @return	none
 
 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void NexTSCheck(void *pHandle)
{
	static short InitialCount = 2;
	if( InitialCount != 0 ){
		// NEXトラブルシュータ再起動後、初回のモニタ値に前回値が入っている。
		// 本来はCPROCを修正するべきだが、現状は暫定でモニタをスルーする処理を入れておく
		InitialCount--;
		return;
	}
	
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	if( !pprgGlobal ){ return; }

	// NEX異常監視情報のポインタを取得
	unsigned long* pHostNum = ( unsigned long* )(pprgGlobal->getNexErrorInfo());
	if( !pHostNum ){ return; }

	PTS_ERRORHOST_INFO	pTsErrorHost = ( PTS_ERRORHOST_INFO )( ( char* )pHostNum + sizeof( long ) );

	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();	
	
	NUM_NUM_RUN* NumErrSta = pprgGlobal->getnumTSErrStaTag();
	if( !NumErrSta ){ return; }
	ADDRESS_NUM* AddrErrSta = pprgGlobal->getTSErrStaTag();
	if( !AddrErrSta ){ return; }
	NUM_NUM_RUN* NumAlarmFlg = pprgGlobal->getnumTSAlarmFlgTag();
	if( !NumAlarmFlg ){ return; }
	ADDRESS_NUM* AddrAlarmFlg = pprgGlobal->getTSAlarmFlgTag();
	if( !AddrAlarmFlg ){ return; }
	
	// _ErrStaのチェック
	// AlaramFlgのチェック
	WORD AlarmFlg	= 0;
	WORD ErrSta		= 0;
	
	for( int i = 0; i < pTbShootCfg->observeFault.numOfHosts; i++ ){
		IPSSSetNumrData( pHandle, &AddrErrSta[i], &NumErrSta[i], TYPE_NON );
		IPSSSetNumrData( pHandle, &AddrAlarmFlg[i], &NumAlarmFlg[i], TYPE_NON );

		IPSSIsNumrData( &NumErrSta[i], ( void* )&ErrSta );
		IPSSIsNumrData( &NumAlarmFlg[i], ( void* )&AlarmFlg );
		
		switch( pTbShootCfg->observeFault.hostInfo[i].observerFlag ){
		case 1:
			if( CheckAlarmFlg( AlarmFlg ) ){
				if(0 == pTsErrorHost[i].userInvoked)
				{	// まだ一度もトラブルシュータを起動していない場合
					pTsErrorHost[i].userInvoked=1;
					pTsErrorHost[i].TSStatus = NEX_TS_USER_ERROR;
				}
				else
				{	// 既に一度トラブルシュータを起動している場合
					// 何もしない。
				}
			}else{
				// トラブルシュータ起動済みフラグを落とす。
				pTsErrorHost[i].userInvoked=0;
			}
			break;
		case 2:
			if( CheckErrSta( ErrSta ) ){
				if(0 == pTsErrorHost[i].controllerInvoked)
				{	// まだ一度もトラブルシュータを起動していない場合
					pTsErrorHost[i].controllerInvoked=1;
					pTsErrorHost[i].TSStatus = NEX_TS_CTRL_ERROR;
				}
				else
				{	// 既に一度トラブルシュータを起動している場合
					// 何もしない。
				}
			}else{
				// トラブルシュータ起動済みフラグを落とす。
				pTsErrorHost[i].controllerInvoked=0;
			}
			break;
		case 3:
			// コントローラとユーザの両方が発生している場合は、ユーザ異常を優先する。（操作する人を優先で考える。）
			// ただし、ユーザ異常が起動できないまま、2回目のチェックを行った場合はコントローラ異常の画面で起動する。
			if( CheckAlarmFlg( AlarmFlg ) )
			{	// ユーザ異常が発生中の場合
				if(0 == pTsErrorHost[i].userInvoked)
				{	// まだ一度もトラブルシュータを起動していない場合
					pTsErrorHost[i].userInvoked=1;
					pTsErrorHost[i].TSStatus = NEX_TS_USER_ERROR;
					return;
				}
				else
				{	// 既に一度トラブルシュータを起動している場合
					// 何もせず、コントローラ異常のチェックを行う。
				}
			}else
			{	// ユーザ異常が発生中でない場合
				// トラブルシュータ起動済みフラグを落とす。
				pTsErrorHost[i].userInvoked=0;
			}
			if( CheckErrSta( ErrSta ) )
			{	// コントローラ異常が発生中の場合
				if(0 == pTsErrorHost[i].controllerInvoked)
				{	// まだ一度もトラブルシュータを起動していない場合
					pTsErrorHost[i].controllerInvoked=1;
					pTsErrorHost[i].TSStatus = NEX_TS_CTRL_ERROR;
					return;
				}
				else
				{	// 既に一度トラブルシュータを起動している場合
					// 何もしない。
				}
			}else
			{	// コントローラ異常が発生中でない場合
				// トラブルシュータ起動済みフラグを落とす。
				pTsErrorHost[i].controllerInvoked=0;
			}
			break;
		default:
			break;
		}
	}
	return;
}

/**
 NEXトラブルシュータの開放処理を行う。
 
 @param		pHandle I:PPANEL_USER_DLLのポインタ

 @return	none
 
 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void NexTSQuit(void *pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	if( !pprgGlobal ){ return; }
	
	// トラブルシュータ情報の破棄
	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();	
	
	if( pTbShootCfg->observeFault.numOfHosts > 0 ){
		// 異常監視タグ用アドレス ErrSta
		NUM_NUM_RUN* NumError = pprgGlobal->getnumTSErrStaTag();
		ADDRESS_NUM* AddrError = pprgGlobal->getTSErrStaTag();
		NS_MEM_FREE( NumError );
		NS_MEM_FREE( AddrError );
		pprgGlobal->setnumTSErrStaTag( NULL );
		pprgGlobal->setTSErrStaTag( NULL );

		// 異常監視タグ用アドレス AlarmFlg
		NUM_NUM_RUN* NumAlarmFlg = pprgGlobal->getnumTSAlarmFlgTag();
		ADDRESS_NUM* AddrAlarmFlg = pprgGlobal->getTSAlarmFlgTag();
		NS_MEM_FREE( NumAlarmFlg );
		NS_MEM_FREE( AddrAlarmFlg );
		pprgGlobal->setnumTSAlarmFlgTag( NULL );
		pprgGlobal->setTSAlarmFlgTag( NULL );
	}

	// データモジュールの開放
	Mh_com pmod_head = NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	void* pInfo = pprgGlobal->getNexErrorInfo();

	if( pInfo ){
		pmod_head = (Mh_com)pprgGlobal->getNexErrorInfoHead();
		if( pmod_head != NULL ){
			_os_unlink( pmod_head );
		}
	}
	pprgGlobal->setNexErrorInfo( NULL );
	pprgGlobal->setNexErrorInfoHead( ( void* )NULL );
	
	UnloadTbshootCfg( pTbShootCfg );
}
