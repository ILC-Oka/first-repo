/*
 *@file C200COM.cpp
 *Communication Manager FisnGateway対応通信処理部
*/
// ============================================================================
// @(h) C200com.cpp		   ver 1.03 ( '00.11.08 S.Nakata )
// @(h) C200com.cpp		   ver 1.02 ( '00.09.05 S.Nakata )
// @(h) C200com.cpp		   ver 1.01 ( '00.07.25 S.Nakata )
// @(h) C200com.cpp        ver 1.00 ( '95.08.23 H.Fuke )

// @(s) Communication Manager C24依存部＆C24通信部
//  
// 修正履歴: 00/09/05 所定のポート番号に変更しリターンするように変更及びフラグ整理
// 修正履歴: 00/11/08 SID管理対応版FinsGateway関数を使用するように変更
// 修正履歴: 00/12/08 画面切替え時空取り処理でﾍﾟｰｼﾞﾀｲﾑｱｳﾄ値使用するように変更
// 修正履歴: 00/12/19 優先登録のﾘﾄﾗｲ処理をﾚｽﾎﾟﾝｽ異常後直ぐに実行するように変更
// 修正履歴: 02/12/17 c200h_headerをへmvCnv.cppへ移動、SetAdrStr/GetAdrStrのI/Fを変更	*A*
//

/****************************************************************************/
/* 	FinsGatewayインクルード													*/
/****************************************************************************/
//#include "nsbs.h"
//#define MAX_PATH C_MAX_PATH
//#define BOOL C_BOOL
//#define BOOLEAN C_BOOLEAN
#include "runv3commoninclude.h"
#include "finsgateway_dummy.h"
#include <Fgw/finsgw.h>

//	2000/07/28 LogDebug
#include <Fgw/FgwMsgLog.h>
#undef MAX_PATH

#include <Fgw/FgwError.h>
#include <Fgw/FinsResp.h>
//#undef BOOLEAN
//#undef BOOL

//#include <aptsidmgr.h>						/* SID管理付きFinsI/O関数定義	*/

/****************************************************************************/
/* 	UltraCインクルード														*/
/****************************************************************************/
//#include <errno.h>

#define _OPT_PROTOS
//#include <alarm.h>
//#include <signal.h>
//#include <modes.h>
//#include <MAUI/MAUI.H>

//#include <stdlib.h>
//#include <stdio.h>
//#include <ctype.h>
//#include <string.h>
//#include <memory.h>
//#include <time.h>
//#include <types.h>

/****************************************************************************/
/* 	RUNインクルード															*/
/****************************************************************************/
#include "OS2.h"
#include "VLC_WIN.h"
#include "VLCM.h"
#include "C200com.h"
#include "host.h"
//#include "winemu.h"


#include "ComuConf.h"
#include "Apt_CommRun.h"
#include "apthwchk.h"
#include "TableIniFunc.h"

#include "Mlkcom.h"				// メモリリンク 2003.5.9

#include "CNSPortPermit.h"
//#include <run.h>
#include "AptComDef.h"			/// APT通信用共通定義  2002.12.05 S.Nakata

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/****************************************************************************/
/*  関数定義																*/
/****************************************************************************/
extern error_code	Event_Wait();
extern void	Event_End();					/* 00/11/30 add by nakata */
// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
extern void Ts_TestLamp_recv(short val);
extern int	 GetIniData(INI_INF	IniInf,char	*pData);

/****************************************************************************/
/*  外部変数定義															*/
/****************************************************************************/
extern C200HCM_GLOBALS 	*pC200Hg;
extern CM_GLOBALS 		*pcmg;

/****************************************************************************/
/*  ローカル変数定義														*/
/****************************************************************************/

//----------------------------------------------------------------------------
//
//  機能     : FinsGatewayオープン
//  
//  機能説明 : 通信関連領域確保及び、FinsGatewayをオープンする
//  
//  返り値   : 0:OK / -1:NG
//  
//  備考     :
//
//----------------------------------------------------------------------------
// ==========================================================================
/**
 * 通信接続処理を行う関数です。\n
* PTメモリのオープン、ＦＧＷのオープン、C200H/CM用データモジュールのLINKを行う。
* 
* @return	short	0 - 成功\n
*					1 - 失敗\n
* @todo 1. 2004.06.17 NSV6:CPROC用ｲﾍﾞﾝﾄID取得
*/
short InitCom(PPANEL_RUN_GLOBAL pprgGlobal);

//short InitCom(PPANEL_RUN_GLOBAL pprgGlobal)					//[NSV3 Porting]: dummy function used in place of this, defined in run_dummy.cpp
//{
////	APIRET rc=0;								/*	戻りコード				*/
//	int		i;
//  	TRACE0(("alloc C200HG size=%ld\n",sizeof(C200HCM_GLOBALS)));
//  	TRACE0(("alloc pcmg size=%ld\n",sizeof(CM_GLOBALS)));
//
//	/************************************************************************/
//	/* 各通信用領域をアロケートする											*/
//	/************************************************************************/
//	if(pC200Hg==NULL) {
//		pC200Hg = (C200HCM_GLOBALS*)LinkData2C200HGlobals( &i );
//		memset(pC200Hg, 0x00, sizeof(C200HCM_GLOBALS));
//  	}
//	if(pcmg==NULL) {
//		pcmg    = (CM_GLOBALS*)LinkData2CmGlobals( &i );
////		memset(pcmg, 0x00, sizeof(CM_GLOBALS));
//	}
//
//	if ( pC200Hg->hfCom != (HANDLE)0 ) return 0;
//
//	/// NSV7 RUNのIDをFgwAPT.iniから取得
//	char			cData[128];
//	int nUnitID=UNIT_ADDR_RUN;
//	GetIniData( CmuIni[39], cData );
//	nUnitID = atoi( cData );
//	/************************************************************************/
//	/* FinsGatewayをオープンする											*/
//	/************************************************************************/
//	Fins_requestVersion( 1, 0 );
//	pC200Hg->hfCom = Fins_new( nUnitID, UNIT_NAME_RUN );
//	TRACE0(("InitCom Fins_new hfCom=%d\n",pC200Hg->hfCom));
//
//	if ( pC200Hg->hfCom == (HANDLE)0 ){
//		pC200Hg->hfCom = (HANDLE)-1;
//		unexpected( "Fins_new ERROR", 0 );
//		return -1;
//	}
//	/************************************************************************/
//	/* 内部メモリー用オープン($B,$W,$SB,$SW,$TR,$L)							*/
//	/************************************************************************/
//	for(i=0;i<MAX_PTMEM_NUM;i++) {
//		VLA_EvntOpen(i);
//	}
//	/************************************************************************/
//	/* エラースタック初期化													*/
//	/************************************************************************/
//	FgwError_new();
//
//	PNLReadConfig(pprgGlobal);/* APT20-224: スタート時のcsvファイル読出しエラーでbeepがならない　VLA_ExSendMsgから移動してきました  2002.01.30 木村 */
//
//	if ( pcmg->sDebug2 ) {		/*	デバッグモード	*/
//		/* ﾒｯｾｰｼﾞﾛｸﾞﾋﾞｭｰ用 */
//		FgwMsgLog_new();
//		FgwMsgLog_addCaptureUnit(UNIT_ADDR_RUN);
//	}
//
//	/************************************************************************/
//	/* todo 1. CPROC用イベントID取得										*/
//	/************************************************************************/
//	pC200Hg->hfCproc = Cproc_new( UNIT_ADDR_RUN, CPROC_ERROR_EVENT );
//	if ( pC200Hg->hfCproc == NULL ){
//		return -1;
//	}
//	return(0);
//}



/**
 * 通信接続解除処理を行う関数です。\n
 * PTメモリのクローズ、ＦＧＷのクローズ、C200H/CM用データモジュールのUNLINKを行う。
 * @param none
 * @return none
 * @see VLA_ExSendMsg()
 * @note 2003.10.23 NSV6:ラン終了処理対応により、再デバッグ実施
 * @todo 1. 2004.06.17 NSV6:CPROC用ｲﾍﾞﾝﾄをUNLINKする
*/
void TermCom(void)
{
	int i;
	TRACE0(("TermCom hfCom=%p\n",pC200Hg->hfCom));

	/************************************************************************/
	/* todo 1. CPROC用イベントID開放										*/
	/************************************************************************/
	Cproc_delete(pC200Hg->hfCproc);

	/************************************************************************/
	/* エラースタック解放													*/
	/************************************************************************/
	FgwError_clear();

	/************************************************************************/
	/* 内部メモリー用クローズ												*/
	/************************************************************************/
	for(i=0;i<MAX_PTMEM_NUM;i++) {
		VLA_EvntClose(i);
	}
	/************************************************************************/
	/* FinsGatewayをクローズする											*/
	/************************************************************************/
	if ( pC200Hg->hfCom != (HANDLE)0 ){
		Fins_delete( (HNET)pC200Hg->hfCom );
	}
	pC200Hg->hfCom = (HANDLE)0;
	
	/************************************************************************/
	/* 各通信用領域解放する													*/
	/************************************************************************/
	ReleaseHostAllData();				// ﾎｽﾄ登録情報開放
	ReleaseComMemory();					// 通信用ﾜｰｸﾒﾓﾘ開放
	ReleaseCMMemory();					// CM用ﾒｯｾｰｼﾞ通信用ﾒﾓﾘ開放
	
	UnLinkData2C200HGlobals();			// C200H用GLobal領域を開放(ﾃﾞｰﾀﾓｼﾞｭｰﾙUNLINK)
  	pC200Hg = NULL;
	UnLinkData2CmGlobals();				// Cm用Global領域を開放(ﾃﾞｰﾀﾓｼﾞｭｰﾙUNLINK)
  	pcmg = NULL;

}


#if 0
/*
//
//  機能     : 現在時間を表示する
//  
//  機能説明 : デバッグ関数
//
*/  
void PrintTime(short mode)
{
	DATETIME dtStartTime;
	
	/*	mode == 0 はデバッグフラグONのときのみ	*/
	if ( (!pcmg->sDebug) && mode == 0 )
		return;
	
	/*	mode > 0  は指定時間経過していれば表示	*/
	if ( mode > 0 )
	{
		static time_t t = -1;
		if ( t < 0 )
			t = time(NULL);
		if ( t + mode > time(NULL) )
			return;
		t = time(NULL);
	}
	
	/*	mode < 0  は常に表示					*/
	
	DosGetDateTime(&dtStartTime);
	printf("\n%04d/%02d/%02d %02d:%02d:%02d",
		(short)dtStartTime.year,
		(short)dtStartTime.month,
		(short)dtStartTime.day,
		(short)dtStartTime.hours,
		(short)dtStartTime.minutes,
		(short)dtStartTime.seconds);
}
#endif

/*---------------------------------------------------------------------------
//
//  機能     : イベントＩＤ取得
//  
//  機能説明 : Ｆｉｎｓで設定されたイベントＩＤを取得する
//  
//  返り値   : イベントＩＤ
//
-----------------------------------------------------------------------------*/
event_id FinsGetEventId(void)
{
	return ( (event_id)Fins_getEventHandle((LPVOID)pC200Hg->hfCom) );
}

/// [NSV800] 20080324 FINSのCPROC経由通信
extern int HostFins_sendData( int hostNo, HNET hnet, LPFINSHEAD pFinsHead, LPVOID pFinsCmdBuf, DWORD sSize );
extern int HostFins_ReceivedData( int hostNo, HNET hnet, LPFINSHEAD pFinsHead, LPVOID pFinsRecvBuf, DWORD bufMaxSize );
/********************************************************************
*																	*
*	CPROC経由でのFINS送受信(無手順)									*
*																	*
*	PBYTE pbBuf  送信データ											*
*	short sSize  送信サイズ											*
*																	*
*	return		受信サイズ    成功									*
*				0			その他エラー							*
*																	*
********************************************************************/
// デバイスモニタおよびNTリンク1:N優先登録/解除でのFINS送受信に使用
short HostSendReceiveData( short sNetAdd, short sNodeAdd, short  sUnitAdd,
					   PBYTE pbSendBuf, short sSize,
					   PBYTE pbHeadBuf, PBYTE pbGetBuf, DWORD timeout, short hostNo )
{
	ASSERT((sNetAdd  >= 0) && (sNetAdd  < 256));
	ASSERT((sNodeAdd >= 0) && (sNodeAdd < 256));
	ASSERT((sUnitAdd >= 0) && (sUnitAdd < 256));
	ASSERT((sSize >= 0) && (timeout >= 0));

	int				nWcnt;
	FINSADR			addr;
	FINSHEAD		FinsHead;

	// FINSヘッダ生成
	addr.byUnitAddr = sUnitAdd;
	addr.byNodeAddr = sNodeAdd;
	addr.byNetAddr  = sNetAdd;
	memset( &FinsHead, 0, sizeof(FINSHEAD) );
	FinsHead_compose(&FinsHead, C_FINS_PCI_ICF_DEFAULT_VALUE, &addr, -1);

	// FINSメッセージ送信
	nWcnt = HostFins_sendData( hostNo, (HNET)pC200Hg->hfCom, (LPFINSHEAD)&FinsHead, (LPVOID)pbSendBuf, (DWORD)sSize );
	if(nWcnt <= 0) {
		//送信エラー
		TRACE4(("HostSendReceiveData#HostFins_sendData#return 0\n"));
		return 0;
	}

	// [NSV8] CB/73 NTリンク1:N優先登録時に例外エラーで停止
	if ( NULL == pbGetBuf ){
		// 送信のみ
		return	0;
	}

	// 通信テスト用送受信ランプ：受信待ち状態
	Ts_TestLamp_recv(2);

	// FINSメッセージ受信
	pcmg->nComRcvCnt = HostFins_ReceivedData( hostNo, (HNET)pC200Hg->hfCom, (LPFINSHEAD)&FinsHead, (LPVOID)pcmg->cComRcvBuf, (DWORD)MAX_FGW_DATASIZE );
	TRACE4(("HostSendReceiveData#HostFins_ReceivedData#rcvCnt=%d\n", pcmg->nComRcvCnt ));

	if ( (pcmg->nComRcvCnt > 0) ){
		// 受信できた

		// 受信FINSヘッダ格納ポインタがNULLでなければ、受信したFINSヘッダをコピー
		if(pbHeadBuf){
			memcpy( pbHeadBuf, &FinsHead, sizeof(FINSHEAD));
		}

		// 受信FINSメッセージ
		memcpy( pbGetBuf, pcmg->cComRcvBuf, pcmg->nComRcvCnt);

		// 通信テスト用送受信ランプ：受信完了状態
		Ts_TestLamp_recv(0);

		return	pcmg->nComRcvCnt;
	}

	// 受信エラー
	return	0;
}



/********************************************************************
*																	*
*	送受信(無手順)     												*
*																	*
*	PBYTE pbBuf  送信データ               							*
*	short sSize  送信サイズ               							*
*																	*
*	return		受信サイズ    成功									*
*				0			その他エラー							*
*																	*
********************************************************************/
/// [NSV800] 20080324 FINSのCPROC経由通信
int No_of_Bytes_snd=0;		//[NSV3 Porting] global variable, will be read in GetMessageW.cpp::Event_Wait()
short SendReceiveData( short sNetAdd, short sNodeAdd, short  sUnitAdd,
					   PBYTE pbSendBuf, short sSize,
					   PBYTE pbHeadBuf, PBYTE pbGetBuf, DWORD timeout)
{
	ASSERT((sNetAdd >= 0) && (sNetAdd < 256));
	ASSERT((sNodeAdd >= 0) && (sNodeAdd < 256));
	ASSERT((sUnitAdd >= 0) && (sUnitAdd < 256));
	ASSERT((sSize >= 0) && (timeout >= 0));

	int		nWcnt;
	error_code  ec;
	FINSADR		addr;
	FINSHEAD	FinsHead;
	TIMESTAMP tsNow, tsLast;
	unsigned long ulCalc;
	short	nSIDwk;		// 2002.02.04

	addr.byUnitAddr = sUnitAdd;
	addr.byNodeAddr = sNodeAdd;
	addr.byNetAddr  = sNetAdd;
	if ( timeout == 0 ) timeout = 3000; /* タイムアウト無しの場合は３秒 */

	FinsHead_compose(&FinsHead, C_FINS_PCI_ICF_DEFAULT_VALUE, &addr, -1);
	/* APT20-159 SIDチェックを行うように変更 2002.02.05 T.Shimizu */
	nSIDwk = FinsHead.finsPci.SID;
	nWcnt = Fins_sendData( (HNET)pC200Hg->hfCom, (LPFINSHEAD)&FinsHead, (LPVOID)pbSendBuf, (DWORD)sSize );
//=======================================================================================
// [NSV3 Porting] if in CommTest N.n.u is "0", Fins_sendData will return 0 : Planio #444
//=======================================================================================
#ifndef _LINUX
	if(nWcnt <= 0) {
#else
	if(nWcnt < 0) {
#endif
		/*
		/// 送信ｺﾏﾝﾄﾞ送信でｴﾗｰ
		*/
		return 0;
	}

	// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
	// $TR890=2 （受信待ち状態）
	Ts_TestLamp_recv(2);

	/* 現在の時間取得 */
	_os_getime( &tsLast.time, &tsLast.tick );

	/* データ受信 */
	while(1){

		/* 00/09/05 mod : 整理
		/// 受信待機処理
		*/
		ec = Event_Wait();
//====================================
//[NSV3 Porting] to break loop after Timeout
//====================================
#ifdef _LINUX
		_os_getime( &tsNow.time, &tsNow.tick );
		ulCalc = PNLTimeMinus(&tsNow ,&tsLast);
		if(ulCalc >= timeout){
			ec = EOS_SIGNAL;
		}	
#endif
										///
		if ( ec == SUCCESS ) { 

			/***************************************************************************
				ＦＧＷからの受信待機なしでデータを取り込む
			 ***************************************************************************/
//==================================================================
//[NSV3 Porting]: using different function to receive data from Fins
//==================================================================
#ifdef _LINUX			
			pcmg->nComRcvCnt = Fins_receiveData(
					(HNET)pC200Hg->hfCom, (LPFINSHEAD)&FinsHead, (LPVOID)pcmg->cComRcvBuf, (DWORD)MAX_FGW_DATASIZE, 0 );
#else			 
			pcmg->nComRcvCnt = Fins_getAndRemoveReceivedDataWithNoWait(
					(HNET)pC200Hg->hfCom, (LPFINSHEAD)&FinsHead, (LPVOID)pcmg->cComRcvBuf, (DWORD)MAX_FGW_DATASIZE );
#endif
					
			/* APT20-159 SIDチェックを行うように変更 2002.02.05 T.Shimizu */
			if ( (pcmg->nComRcvCnt > 0) && (nSIDwk==FinsHead.finsPci.SID) ){
				/* 受信処理 */
				if(pbHeadBuf) memcpy( pbHeadBuf, &FinsHead, sizeof(FINSHEAD));
				memcpy( pbGetBuf, pcmg->cComRcvBuf, pcmg->nComRcvCnt);

				// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
				/* $TR117=0（受信完了）*/
				Ts_TestLamp_recv(0);

				return(pcmg->nComRcvCnt);
			}
		} else {
			/* タイムアウト確認 */
			_os_getime( &tsNow.time, &tsNow.tick );
			ulCalc = PNLTimeMinus(&tsNow ,&tsLast);
			if ( ulCalc >= timeout ) {
				/* 相手ノード異常+レスポンスタイムアウト */
				pbGetBuf[0]=pbSendBuf[0];
				pbGetBuf[1]=pbSendBuf[1];
				pbGetBuf[2]=0x02;
				pbGetBuf[3]=0x05;
				Event_End();		/* 00/11/30 add by Nakata */
				return(4);
			}
		}
		Event_End();				/* 00/11/30 add by Nakata */
	}
	return(0);
}
/********************************************************************
*																	*
*	送信(無手順)     												*
*																	*
*	PBYTE pbBuf  送信データ               							*
*	short sSize  送信サイズ               							*
*																	*
*	return		送信サイズ    成功									*
*				0			その他エラー							*
*																	*
********************************************************************/
short SendNotReceiveData( short sNetAdd, short sNodeAdd, short  sUnitAdd,
					   	  PBYTE pbSendBuf, short sSize)
{
	ASSERT((sNetAdd>=0) && (sNetAdd<256));
	ASSERT((sNodeAdd>=0) && (sNodeAdd<256));
	ASSERT((sUnitAdd>=0) && (sUnitAdd<256));
	ASSERT(sSize >= 0);

	FINSHEAD	FinsHead;
	FINSADR		addr;
	
	addr.byUnitAddr = sUnitAdd;
	addr.byNodeAddr = sNodeAdd;
	addr.byNetAddr  = sNetAdd;

	FinsHead_compose(&FinsHead, C_FINS_PCI_ICF_DEFAULT_VALUE, &addr, FINS_SID_REQ_VAL);
	return( Fins_sendData( (HNET)pC200Hg->hfCom,
						   (LPFINSHEAD)&FinsHead,
						   (LPVOID)pbSendBuf,
						   (DWORD)sSize			) );
}
/********************************************************************
*																	*
*	受信のみ(無手順)     											*
*																	*
*	PBYTE pbGetBuf  受信データ          							*
*																	*
*	return		受信サイズ  成功									*
*				0			その他エラー							*
*																	*
********************************************************************/
short NotSendReceiveData( PBYTE pbGetBuf )
{
	int nRcvCnt = 0;	
	FINSHEAD	FinsHead;
//==================================================================
//[NSV3 Porting]: using different function to receive data from Fins
//==================================================================
#ifdef _LINUX
	nRcvCnt = Fins_receiveData((HNET)pC200Hg->hfCom,
							  (LPFINSHEAD)&FinsHead,
							  (LPVOID)pbGetBuf,
							  (DWORD)256, 0 );
#else
	nRcvCnt = Fins_getAndRemoveReceivedDataWithNoWait(
							  (HNET)pC200Hg->hfCom,
							  (LPFINSHEAD)&FinsHead,
							  (LPVOID)pbGetBuf,
							  (DWORD)256 );
#endif
	/* 00/09/13 add
	/// 通常の通信処理に戻るので、SIDを初期化しておく
	*/
	FinsHead.finsPci.SID = 0;
	if( nRcvCnt > 0 ) {
		return(nRcvCnt);
	} else {
		return(0);
	}	
}

//----------------------------------------------------------------------------
//
//  機能     : デバッグ用関数
//  
//  機能説明 : LEDをOFFにし、チェックライトを出力する
//  
//
//----------------------------------------------------------------------------
#ifdef _DBGLEDOFF
#include "apthwchk.h"
void unexpected( char *str, long l ) {

	int i;
	/* clr: 色指定 下記のうちどちらか */
	/*	#define ZHW_LED_RED		0	 赤色LED指定 */
	/*	#define ZHW_LED_GREEN	1	 緑色LED指定 */
	/* sw: 点灯消灯指定 下記のうちどちらか */
	/*	#define ZHW_LED_OFF		0	 LED 消灯 */
	/*	#define ZHW_LED_ON		1	 LED 点灯 */
		
	hw_ck_led((u_int16)ZHW_LED_GREEN,(u_int16)ZHW_LED_OFF );
	for(i=0;i<5;i++) {
		hw_ch_buzzer( (u_int16)ZHW_BUZ_ON );
		Sleep(500);
		hw_ch_buzzer( (u_int16)ZHW_BUZ_OFF );
		Sleep(500);
	}
	printf("%s(0x%04X)\n",str,l);
	sprintf(&pcmg->sErrMsg[0],"%s(0x%04X)",str,l);
}
#else  /* _DBGLEDOFF */
void unexpected( char *str, long l ) {
	sprintf(&pcmg->sErrMsg[0],"%s(0x%04X)",str,l);
}
#endif /* _DBGLEDOFF */

/**
 * CPROC用イベントＩＤを返す関数です。\n
 *
 * @param HANDLE		hNet \n
 *         I: Cproc_newで返したハンドル
 *
 * @return event_id イベントＩＤ \n
 * 
 * @see GetMessage()
 * @note 2004.06.17 CPROCからｲﾍﾞﾝﾄを受けるため新規作成
 */
event_id CprocGetEventId(void)
{
	return ( (event_id)Cproc_getEventHandle((LPVOID)pC200Hg->hfCproc) );
}
