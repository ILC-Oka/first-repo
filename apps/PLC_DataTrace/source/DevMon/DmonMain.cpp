// ============================================================================
// @(h) DmonMain.cpp	 	ver 03.00 ( 2002.08.06 清水　剛 )
// @(h) DmonMain.cpp	 	ver 01.10 ( 2001.03.13 清水　剛 )
// @(h) DmonMain.cpp	 	ver 01.01 ( 2001.02.20 S.Nakata )
// @(h) DmonMain.cpp		ver 01.01 ( 2000.09.01 清水　剛 )
// @(h) DmonMain.cpp		ver 01.00 ( 2000.02.08 清水　剛 )
/// [NSV800] 20080324 デバイスモニタのCJ2対応

// @(s)
// デバイスモニタ画面用関数群
// 本ファイルはデバイスモニタ画面用の
// ラン用関数を集めたものである。
//
// ============================================================================

/**
* @file DmonMain.cpp
* デバイスモニタのメイン処理
* ホスト選択・モード変更・各種デバイスモニタ画面の処理行なう
* SwitchBox専用の処理はSbcMain.cpp、SbxSub.cppで処理を行う
*/


// 2000.09.01	NT Linl 1:N 開始時の優先登録を実施しないように変更
// 2000.09.19	異常解除処理追加
//				CS１モードでのステータス読み出し結果取得位置修正
// 2000.09.21	受信待ちの間に再度モニタ要求があったら処理を行わないように変更
// 2000.09.22	連続モニタの範囲外の場合は何も表示しない処理を追加
//				登録モニタで強制状態を保持するよう変更  
// 2000.09.27	TU/CU専用のモニタ処理、強制ｾｯﾄ／ﾘｾｯﾄ処理の追加
// 2000.09.28	CｼﾘｰｽﾞでCIOの場合に255-256をまたいでデータ取得できない件対応
// 2000.10.06	異常処理追加（ホストクリア、ＣＨクリア、リトライ）
// 2000.10.06	通信結果でリトライが返された場合のリトライ処理追加
// 2000.10.12	IOMアドレス算出方法修正
// 2000.10.13	強制コマンド発行をCｼﾘｰｽﾞの場合はDM,EM以外は可能とした
// 				TIM/CNTのフラグ更新を強制コマンドの場合のみ行うように修正
// 2000.10.24	CｼﾘｰｽﾞのEMバンク指定アクセス対応
// 2000.12.27	S.Nakata : ﾎｽﾄ登録ﾃﾞｰﾀの展開でﾒﾓﾘｰﾘｰｸしていしまう件回避
// 2001.02.20	S.Nakata : 英語版対応(暫定)
// 2001.03.13	T.Shimizu: 小型版対応により解像度毎にモニタ数を変更
// 2001.03.29	T.Shimizu: PLC種別追加対応（CJ1,CPM2）
// 2002.08.06	T.Shimizu: SwitchBox機能追加
// 2002.12.13	defineを使用するように変更
// ============================================================================

#include "nsbs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _OPT_PROTOS
// #include <modes.h>

#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"
#include "gwin.h"
#include "gevent.h"

#include "StructDevMonForGen.h"
#include "apt2api.h"
#ifdef NB_V1
#include "utl_win.h"
#include "WINNLS.h"
#else
#include "winemu.h"
#endif

#ifndef NB_V1
#include "vlaevnt.h"
#else
#include "VLA_WIN.h"
#endif
#include "GResource.h"
#include "GPLC_DATATRACE_XGA_GUIStateScreen.h"

#if 0
	#undef		TRACE1
	#define		TRACE1(x)			printf	x

	#define		DEBUG_DUMP_HOSTTABLE
#endif

// ==========================================================================
//	関数宣言
// ==========================================================================
BOOL GetHostAllData( void );		 /*from ConfigDataTrace.c*/
BOOL ExtGetHostData( WORD, HOST * ); /*from DevMonCommon.c*/

// ==========================================================================
//	変数宣言
// ==========================================================================
UF_DMON_CONF		*pDmonConf;					/* デバイスモニタ管理情報	*/
short				nDoChgCol[2];				/* 背景色変更[連続モニタ]	*/
static short		nOldCnt[2];					/* 背景色前の空白数			*/
extern char			cDmonDevNam[37][8];				/* DmonMain.h定義           */

//extern COMMON_DATA	*wincmn;					/* NSV5 */
HANDLE			hWndSys = NULL;					/* ベース画面のハンドル		*/

UF_DMON_CONF*	getDmonConf()			{return(pDmonConf);};

// ==========================================================================
/**
* Dm_MemInitの説明 \n
* デバイスモニタの設定情報用領域の確保を行う \n
* NSV5:領域未確保で$Lに設定情報が保存されている場合は$Lから情報を読み出す
* 
* @param	なし\n
*
* @return	BOOL\n
*					FALSE:	設定領域確保失敗\n
*					TRUE:	設定領域確保成功\n
*
*/
// ==========================================================================
BOOL		Dm_MemInit()
{
	ULONG	ulTop,ulMax;
	short	nSize,nSaveSize;

	// デバイスモニタ領域取得
	if ( pDmonConf == NULL ){
		pDmonConf = (UF_DMON_CONF *)malloc( sizeof(UF_DMON_CONF) );
		if ( pDmonConf == NULL ) return( FALSE );
		memset( pDmonConf, 0x00, sizeof(UF_DMON_CONF) );

		/***** NSV5:デバイスモニタ設定情報を＄Ｌから取得する *****/
		/* $L内のデバイスモニタ保存領域の前側の保存データ情報を取得 */
		// NSV6:固定ｱﾄﾞﾚｽに変更
		PNLInfoSRAM_L(NULL,LDEVMON_NO, &ulTop, &ulMax, 0);
		/* デバイスモニタ情報を＄Lから読み出す */
		/* UF_DMON_CONFサイズが一致しない場合は設定情報を読み出さない */
		nSize = sizeof(UF_DMON_CONF);
		VLA_EvntRead(SMEM_OM_L,ulTop,1,(PSHORT)&nSaveSize);
		if( nSize == nSaveSize ){
			VLA_EvntRead(SMEM_OM_L,(ulTop+1),(nSize/2),(PSHORT)pDmonConf);
		}
	}

	return( TRUE );
}

// ==========================================================================
/**
* Dm_Save (NSV5で追加)\n
* デバイスモニタの設定情報用領域の内容を＄Lに保存する \n
* 
* @param	なし\n
*
* @return	なし\n
*
*/
// ==========================================================================
void		Dm_Save()
{
	ULONG	ulTop,ulMax;
	short	nSize;

	// デバイスモニタ領域取得
	if ( pDmonConf != NULL ){
		PNLInfoSRAM_L(NULL,LDEVMON_NO, &ulTop, &ulMax, 0);
		nSize = sizeof(UF_DMON_CONF);
		VLA_EvntWrite(SMEM_OM_L, ulTop,    1,       (PSHORT)&nSize);
		VLA_EvntWrite(SMEM_OM_L,(ulTop+1),(nSize/2),(PSHORT)pDmonConf);
	}
}

// ==========================================================================
/**
* Dm_Initの説明 \n
* デバイスモニタの初期化処理、共通設定処理を行なう \n
* SerialA、SerialB、Ethernetのいづれも設定されていい場合はﾃﾞﾊﾞｲｽﾓﾆﾀ実行不可とする\n
* NSV5:QVGA画面用の各画面用モニタ点数設定を追加
* 
* @param	short		nFrom		I:切換前の画面種別 \n
* @param	short		nDisp		I:デバイスモニタ先頭画面番号 \n
*
* @return	int\n
*					0:	デバイスモニタ実行不可\n
*					1:	デバイスモニタ実行可能\n
*
*/
// ==========================================================================
int		Dm_Init(
	short			nFrom,		// 切り替え元種別 (システムメニュー=0、ユーザ画面=0以外)
	short			nDisp )		// 画面種別
{
	char			cData[256];		// ワーク領域
	char			*pBuf;			// ＩＮＩ読み込み領域
	short			nret;
	char			cResolution;	// 解像度 2001.03.13

	/* デバイスモニタ用ＩＮＩアクセス設定 */
	const INI_INF	CmuIniDmon[4] = {
		{ "/r0/etc/FgwAPT.ini",		"Services",			"Services",		"RUT0,RUT1,CPU_UNIT,HSV0,HSV1" },
		{ "/r0/etc/NtlPrtTbl.ini",	"NTLK0",			"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/r0/etc/NtlPrtTbl.ini",	"NTLK1",			"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/fr0/etc/system.ini",	"DeviceMonitor",	"MonitorMode",	"0" }
	};

	TRACE1(("DMON : Start Device Monitor\n"));
	// デバイスモニタ領域取得
	nret = (short)Dm_MemInit();
	if ( nret == FALSE ){
		return( -1 );
	}

	if ( NULL == pDmonConf ){
		return	0;
	}

	// 戻り先画面をセット
	if( nFrom == 0 ){
		pDmonConf->nRetPage = IPW_SPECIAL;
	} else {
		pDmonConf->nRetPage = 0;
	}

	/* FgwAPT.iniからFinsGateway通信サービス情報を取得する */
	pBuf = (char *)malloc(2048);
	if ( pBuf == NULL ){ return(-1); }
	GetIniData( CmuIniDmon[0], pBuf );
	TRACE1(("DMON : ComuInf GetIniData\n"));
	pDmonConf->nSerialA = GetSerialA( pBuf );
	pDmonConf->nSerialB = GetSerialB( pBuf );
	pDmonConf->nEtn     = GetEthernet( pBuf );
	pDmonConf->nPLCA    = 0;
	pDmonConf->nPLCA    = 0;

	/* シリアルポートＡの通信種別取得 */
	if ( pDmonConf->nSerialA == PRT_NTLK1 ){
		TRACE1(("----- SerialA : %d -----\n", pDmonConf->nSerialB));
		GetIniData( CmuIniDmon[1], pBuf );
		GetCsvDat( pBuf, cData, 3, 0 );
		if ( cData[2] == 'N' || cData[2] == 'n' ){
			pDmonConf->nSerialA = PRT_NTLKN; /* 1:nなら３に設定 */
		}
	}

	/* シリアルポートＢの通信種別取得 */
	TRACE1(("----- SerialB : %d -----\n", pDmonConf->nSerialB));
	if ( pDmonConf->nSerialB == PRT_NTLK1 ){
		GetIniData( CmuIniDmon[2], pBuf );
		GetCsvDat( pBuf, cData, 3, 0 );
		if ( cData[2] == 'N' || cData[2] == 'n' ){
			pDmonConf->nSerialB = PRT_NTLKN; /* 1:nなら３に設定 */
		}
	}

	///NSJの場合Controllerﾎｽﾄがﾃﾞﾊﾞｲｽﾓﾆﾀ対象となるため,以下のﾁｪｯｸを行わない(NSJ以外の場合のみﾁｪｯｸする) 2005.10.06
	if( !getNSJ() ){
		TRACE1(("DMON NetInfo A=%d, B=%d, E=%d\n",
				pDmonConf->nSerialA, pDmonConf->nSerialB,pDmonConf->nEtn));
		if ((pDmonConf->nSerialA != PRT_NTLK1) && (pDmonConf->nSerialA != PRT_NTLKN) &&			/*A*/
			(pDmonConf->nSerialB != PRT_NTLK1) && (pDmonConf->nSerialB != PRT_NTLKN) &&			/*A*/
			 ( pDmonConf->nEtn == 0 ) ){
			TRACE1(("DEVMON : デバイスモニタ対象通信設定無し\n"));
			free( pBuf );
			free( pDmonConf );
			pDmonConf = NULL;
			return( 0 );
		}
	}

	// NSV5:デバイスモニタのモニタモード取得
	GetIniData( CmuIniDmon[3], pBuf );
	pDmonConf->nMonitorOnly = atoi( pBuf );
	if( pDmonConf->nMonitorOnly != 1 ){
		pDmonConf->nMonitorOnly = 0;
	}

	free( pBuf );

	// 最初の画面をセット
	if( nDisp == IPW_SWITCHBOX ){
	    pDmonConf->nDmonDisp = MONDSP_SWBOX;
	} else {
	    pDmonConf->nDmonDisp = MONDSP_ENTRY;
	}

	// モニタ数の設定 2001.03.13 T.Shimizu
	cResolution = getResolution();
	/* NSV5:デバイスモニタのQVGA画面版対応 */
	if ( cResolution == 'X' ){
		pDmonConf->nEntMonCnt = DMON_ENTRYCNT_X;	// 登録モニタの指定アドレス数
		pDmonConf->n100MonCnt = DMON_100CNT_X;		// 連続モニタの連続CH数
		pDmonConf->n100MonAdr = DMON_100ADR;		// 連続モニタの指定アドレス数
		pDmonConf->nSboxCnt	  = DMON_SBOX_X;		// SwitchBoxのモニタ数
	} else if ( cResolution == 'Q' ){
		pDmonConf->nEntMonCnt = DMON_ENTRYCNT_Q;	// 登録モニタの指定アドレス数
		pDmonConf->n100MonCnt = DMON_100CNT_Q;		// 連続モニタの連続CH数
		pDmonConf->n100MonAdr = DMON_100ADR_Q;		// 連続モニタの指定アドレス数
		pDmonConf->nSboxCnt	  = DMON_SBOX_Q;		// SwitchBoxのモニタ数
	} else if ( cResolution == 'V' ){
		pDmonConf->nEntMonCnt = DMON_ENTRYCNT_V;
		pDmonConf->n100MonCnt = DMON_100CNT_V;
		pDmonConf->n100MonAdr = DMON_100ADR;
		pDmonConf->nSboxCnt	  = DMON_SBOX_V;
	} else {
		pDmonConf->nEntMonCnt = DMON_ENTRYCNT_S;
		pDmonConf->n100MonCnt = DMON_100CNT_S;
		pDmonConf->n100MonAdr = DMON_100ADR;
		pDmonConf->nSboxCnt	  = DMON_SBOX_S;
	}

//	// 通信用パラメータを取得する
//	SetComParam();

	return (1);
}



// **************************************************************************
/**
* Dm_SetDmonDispの説明 \n
* デバイスモニタの各画面（登録モニタ、連続モニタ、故障情報、SwitchBox）の \n
* 初期化処理を行う
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数(ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報)\n
*							（O:pDmonConf->SwBoxInfo->nDmonDisp）\n
*							（O:pDmonConf->SwBoxInfo->nCntWait）\n
*							（O:pDmonConf->SwBoxInfo->nRetryFlg）\n
*							（I:pDmonConf->uf_DmEntry）\n
*							（I:pDmonConf->uf_DmMon100）\n
*							（I:pDmonConf->uf_DmErrInf）\n
*							（I:pDmonConf->uf_DmSwitchBox）\n
* @param	short			nDisp			I:画面種別 \n
*											  MONDSP_ENTRY (1):登録モニタ\n
*											  MONDSP_MON100(2):連続モニタ\n
*											  MONDSP_ERROR (3):故障情報\n
*											  MONDSP_SWBOX (5):SwitchBox\n
*
* @return	None\n
*
* @todo 1. 2009.09.22 [NSV810]画面切換時にはWaitなし
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
void		Dm_SetDmonDisp(
	short			nDisp )		// 画面種別
{
	PUF_DMON_INFO 	pDmInf;
	short			nDevNamePos;
	short			nDevAddrPos;
	short			nDevNum;
	short			i;
	short			nwk=0;
	WORD			wAddrwk;
	WORD			wScrl;

	if ( NULL == pDmonConf ){
		return;
	}

	// どの画面か設定(モニタ登録／連続／故障／SwitchBox)
	if( (nDisp<MONDSP_ENTRY) || (nDisp>MONDSP_SWBOX) ){
		return;
	}

	pDmonConf->nDmonDisp = nDisp;
	/*todo 1. [NSV810]GEN化によりWaitなし*/
	pDmonConf->nCntWait  = 0;
	pDmonConf->nRetryFlg = 0;
	pDmonConf->nStartMon = 0;

	// 戻り先画面番号をセットする
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMNRETURN, 1, (short *)&pDmonConf->nRetPage );

	// 画面毎の初期化処理
	/* 登録モニタ */
	if( nDisp == MONDSP_ENTRY ){
		for( i=0 ; i<pDmonConf->nEntMonCnt ; i++ ){
			pDmInf = &pDmonConf->uf_DmEntry[i];
			TRACE1(("DEVMON ENTRY :[%02d] Flg=%d, DevType=%d, HostName=%s\n", i, pDmInf->nFlg, pDmInf->nDevType, pDmInf->uf_Adr.cHostName));
			/* ホスト選択済みならばホスト名を表示する */
			if ( pDmInf->nFlg ){
				// ホスト名設定
				VLA_EvntWrite(SMEM_OM_SYS,AD_DMENTHOST+(OFF_DMENT*i),8, (short *)pDmInf->uf_Adr.cHostName);

				/* デバイス種別が設定選択済みなら表示する */
				if ( pDmInf->nDevType > LDEV_NON ){
					/* 表示位置算出 */
					nDevNum     = pDmInf->nDevType;
					nDevNamePos = AD_DMENTTYPE + OFF_DMENT*i;
					nDevAddrPos = AD_DMENTADR  + OFF_DMENT*i;
					/* 保持データ書き込み */
					VLA_EvntWrite(SMEM_OM_SYS,nDevNamePos, 3, (short *)cDmonDevNam[nDevNum] );
					VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos, 1, (short *)&pDmInf->wMonAdr );
				}
			}
			else{
			/* 空白設定 */
				VLA_EvntWrite( SMEM_OM_SYS,AD_DMENTHOST+(OFF_DMENT*i),1,(short *)&nwk );
			}
			pDmInf->nPlcType = 0;
		}
	}
	/* 連続モニタ */
	else if ( nDisp == MONDSP_MON100 ){
		if( getResolution() == 'Q' ){
			wScrl = DMON_100_STEP_Q;
		} else if( getResolution() == 'X' ){
			wScrl = DMON_100_STEP_X;
		} else {
			wScrl = DMON_100_STEP_S;
		}
		for( i=0 ; i<pDmonConf->n100MonAdr ; i++ ){
			pDmInf = &pDmonConf->uf_DmMon100[i];
			TRACE1(("DEVMON 100 : [%d] Flg=%d, DevType=%d, HostName=%s\n", i, pDmInf->nFlg, pDmInf->nDevType, pDmInf->uf_Adr.cHostName));
			pDmInf->nPlcType = 0;
			/* ホスト選択済みならばホスト名を表示する */
			if ( pDmInf->nFlg ){
				/* ホスト名設定 */
				VLA_EvntWrite(SMEM_OM_SYS,AD_DMMONHOST+(OFF_DMMON*i),8, (short *)pDmInf->uf_Adr.cHostName);

				/* デバイス種別が設定選択済みなら表示する */
				if ( pDmInf->nDevType > LDEV_NON ){
					/* 表示位置算出 */
					nDevNum     = pDmInf->nDevType;
					nDevNamePos = AD_DMMONTYPE  + OFF_DMMON*i;
					nDevAddrPos = AD_DMMONADRNO + OFF_DMADRNO*i;
					/* 保持データ書き込み */
					VLA_EvntWrite(SMEM_OM_SYS,nDevNamePos, 3, (short *)cDmonDevNam[nDevNum] );
					VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos, 1, (short *)&pDmInf->wMonAdr );

					/* 連続モニタの左側のアドレスオフセット表示 */
					wAddrwk = pDmInf->wMonAdr;
					for( int j=1; j<(pDmonConf->n100MonCnt/wScrl); j++ ){
						wAddrwk += wScrl;
						VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos+j, 1,(short *)&wAddrwk );
					}
				}
			}
			else{
				/* 空白設定 */
				VLA_EvntWrite( SMEM_OM_SYS,AD_DMMONHOST+(OFF_DMMON*i),1,(short *)&nwk );
			}
			/* 受信範囲外は表示しない 2000.09.22 */
			pDmonConf->nEntryNo = i;
			nOldCnt[i] = pDmonConf->n100MonCnt;	/* 空白数初期化 */
			/*todo 1. 2008.09.22 [NSV810]ﾃﾞﾊﾞｲｽﾓﾆﾀXGA化　初期化時は即反映とする*/
			///nDoChgCol[i] = ( i==0 ) ? 2 : 4;
			nDoChgCol[i] = 1;
			Dm_ChgAdrCol( pDmInf, i );
		}
	}
	/* 故障情報 */
	else if ( nDisp == MONDSP_ERROR ){
		pDmInf = &pDmonConf->uf_DmErrInf;
		TRACE1(("ERRINFO : Flg=%d, DevType=%d, HostName=%s\n", pDmInf->nFlg, pDmInf->nDevType, pDmInf->uf_Adr.cHostName));
		pDmInf->nPlcType = 0;
		/* ホスト選択済みならばホスト名を表示する */
		if ( pDmInf->nFlg ){
			/* ホスト名設定 */
			VLA_EvntWrite(SMEM_OM_SYS,AD_DMERRHOST, 8, (short *)pDmInf->uf_Adr.cHostName);
		}
		else{
			/* 空白設定 */
			VLA_EvntWrite( SMEM_OM_SYS,AD_DMERRHOST,1,(short *)&nwk );
		}
	}
	/* SwitchBox */
	else if ( nDisp == MONDSP_SWBOX ){
		pDmInf = &pDmonConf->uf_DmSwitchBox;
		pDmInf->nPlcType = 0;
		pDmInf->nSwBoxMes = 1;
		TRACE1(("SWITCHBOX : Flg=%d, DevType=%d, HostName=%s\n", pDmInf->nFlg, pDmInf->nDevType, pDmInf->uf_Adr.cHostName));
		/* ホスト選択済みならばホスト名を表示する */
		if ( pDmInf->nFlg ){
			/* ホスト名設定 */
			VLA_EvntWrite(SMEM_OM_SYS,AD_SBXHOST, 8, (short *)pDmInf->uf_Adr.cHostName);
		}
		else{
			/* 空白設定 */
			VLA_EvntWrite( SMEM_OM_SYS,AD_SBXHOST,1,(short *)&nwk );
		}
	}
	TRACE1(("DEVMON InitEnd : Cnt=%d\n", i));
}

// **************************************************************************
// ホスト選択 ***************************************************************
// **************************************************************************
// **************************************************************************
//
// 機能		:	ホスト選択（ホスト登録情報取得）
//
// 返り値	:	1 - 取得、設定完了
//              0 - デバイスモニタデータ無し
//
// 機能説明	:	ホスト登録情報を＄ＴＲに設定する
//
// 備考		:	
//
// ==========================================================================
static int		Dm_SetHostInfo()
{
	short	nret;
	short	i;
	short	nwk;
	char	cHostName[20];
	short	nSelFlg[8];
	extern bool VLA_isEipHost( int hostNo );

	if ( NULL == pDmonConf ){
		return	0;
	}

	// 選択可能フラグクリア(有効な行なら、この後１をセットしていく)
	memset( &nSelFlg, 0x00, 16 );
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELCTRL,8,nSelFlg);

	// 選択行番号をクリア(ホスト未選択状態になる)
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELID,1,&nSelFlg[0]);

	// Net.node数値表示制御フラグクリア(FINSホストなら、この後１をセットしていく)
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMNODECTRL,8,nSelFlg);

	for( i=0 ; i<CNT_HOSTDISP ; i++ ){ /* 選択時に８行表示 */
		// FinsComに保持されている情報からホスト情報を取得
		nwk = pDmonConf->nDispTopNo + i;
		nret = (short)ExtGetHostData( (WORD)nwk, &pDmonConf->HostInf[i] ); 
		TRACE1(("HOST : ExtGetHostData nret=%d\n", nret));
		if ( nret == FALSE ){
			pDmonConf->nEndNo = nwk;
			break;
		}

		// ホスト情報を選択画面用領域へ書き出し
		// １ホスト行[OFS_DMSEL==12]： ホスト名[8] Net[1] node[1] HostNo[1] 空き[1] の順
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pDmonConf->HostInf[i].szHostName, -1, cHostName, 17, NULL, NULL);
		VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELHOST+(i*OFS_DMSEL),8,(short *)cHostName);
		VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELNET +(i*OFS_DMSEL),1,(short *)&pDmonConf->HostInf[i].wNetwork);
		VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELNODE+(i*OFS_DMSEL),1,(short *)&pDmonConf->HostInf[i].wNode);
		VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELNO  +(i*OFS_DMSEL),1,&nwk);
		TRACE1(("HOST : %s, Net=%d(TR=%d), Node=%d\n", cHostName, pDmonConf->HostInf[i].wNetwork, AD_DMSELNET + (i * OFS_DMSEL), pDmonConf->HostInf[i].wNode));

		// ホスト行選択を許可する
		nwk = 1;
		VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELCTRL+i,1,&nwk);

		// FINSホストなら、Net.node数値表示を許可する
		if ( ! VLA_isEipHost( pDmonConf->HostInf[i].wHostID ) ){
			nwk = 1;
			VLA_EvntWrite(SMEM_OM_SYS,AD_DMNODECTRL+i,1,&nwk);
		}
	}

	/* 選択不可能な行のデータをクリアする */
	if ( i != 0 && nret == FALSE ){		/* iが０だと表示がなくなってしまう */
		memset( cHostName, 0x00, 20 );
		nwk = 0;
		for( ; i<CNT_HOSTDISP ; i++ ){
			VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELHOST+(i*OFS_DMSEL),8, (short *)cHostName);
			VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELNET +(i*OFS_DMSEL),1, (short *)&nwk);
			VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELNODE+(i*OFS_DMSEL),1, (short *)&nwk);
			VLA_EvntWrite(SMEM_OM_SYS,AD_DMSELNO  +(i*OFS_DMSEL),1, (short *)&nwk);
		}
	}

	// ホスト設定ウィンドウをデバイスモニタ用にする
	nwk = 1;
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMSEL_DMN,1,&nwk);
	nwk = 0;
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMSEL_CIP,1,&nwk);

	return (1);
}


// ================================================================
// 現在処理中のホスト情報への参照ポインタをpDmonConf->uf_wkに設定
// ================================================================
bool Dm_selectDmonInfo(int i){
	if ( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
		pDmonConf->uf_wk = &pDmonConf->uf_DmEntry[i];
	} else if ( pDmonConf->nDmonDisp == MONDSP_MON100 ){
		pDmonConf->uf_wk = &pDmonConf->uf_DmMon100[i];
	} else if ( pDmonConf->nDmonDisp == MONDSP_ERROR ){
		pDmonConf->uf_wk = &pDmonConf->uf_DmErrInf;
	} else if ( pDmonConf->nDmonDisp == MONDSP_SWBOX ){
		pDmonConf->uf_wk = &pDmonConf->uf_DmSwitchBox;
	}else{
		return	false;
	}
	return	true;
}

/**
* Dm_InitHostInfoの説明 \n
* ホスト選択画面表示前の初期化処理 \n
* ホスト登録情報からホスト名称とFinsアドレスを取得して$TRにセットする \n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数(ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報)\n
*							（O:pDmonConf->nEntryNo）\n
*							（O:pDmonConf->nDispTopNo）\n
*							（O:pDmonConf->uf_wk）\n
*							（I:pDmonConf->uf_DmEntry）\n
*							（I:pDmonConf->uf_DmMon100）\n
*							（I:pDmonConf->uf_DmErrInf）\n
*							（I:pDmonConf->uf_DmSwitchBox）\n
* @param	short			nNo				I:画面毎のモニタデータ番号 \n
*
* @return	0:ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報無し\n
*			1:ホスト選択初期化完了
*
* @see		DMONFUNCOnEvent
*/
// ==========================================================================
int		Dm_InitHostInfo(
		short		nNo )		// モニタデータ番号
{
	ASSERT(nNo >= 0);

	TRACE1(("DEVMON : Dm_InitHostInfo Start\n"));
	if ( NULL == pDmonConf ){
		return	0;
	}

	// 操作中ホスト情報ポインタを設定(uf_wk)
	if ( false == Dm_selectDmonInfo( nNo ) ){
		return	0;
	}

	/* 画面の選択データ番号保持	*/
	pDmonConf->nEntryNo = nNo;

	/* ホスト選択初期情報設定 */
	pDmonConf->nDispTopNo = 0;
	Dm_SetHostInfo();

	return( 1 );
}


// ==========================================================================
//
// 機能		:	ホスト選択（PLCの各デバイス最大値取得）
//
// 返り値	:	0 - 成功(他の値は返さない)
//
// 機能説明	:	ＰＬＣ種別の読み出し
//
// 備考     :   2000.09.21追加
//
// ==========================================================================
/**
*
* @Todo 1.TIM/CNT個数は８固定のためFINS0501で取得できない 2000.10.13 
*/
static short Dm_SetPlcDevMax(
		PUF_DMON_INFO		pDmInf, 		// モニタ情報ポインタ
		BYTE				*cData0501 )	// 機種読み出し情報
{
	ASSERT(pDmInf != NULL);
	ASSERT(cData0501 != NULL);

	/* CS/CJで、TIM/CNT個数はFINS0501でも値８固定で正しく取得できない 2000.10.13 */
	const WORD wDevMaxTable_SYSMAC_C[LDEV_EM+1] = {
		//	--,	DM		CIO		TIM		CNT		HR		AR		LR		WR		EM
			0,	 6655,	 255,	 511,	 511,	 99,	 27,	63,		  0,	 1999	};	// SYSMAC-C 固定設定
	const WORD wDevMaxTable_SYSMAC_CSCJCP[LDEV_EM+1] = {
		//	--,	DM		CIO		TIM		CNT		HR		AR		LR		WR		EM
			0,	32767,	6143,	4095,	4095,	511,	959,	 0,		511,	32767	};	// CS/CJ系  固定設定

	if ( NULL == pDmonConf ){
		return	0;
	}
	if ( pDmonConf->nDmonDisp != MONDSP_ENTRY && pDmonConf->nDmonDisp != MONDSP_MON100 ){
		return	0;
	}

	/* デバイスＭＡＸ値設定 */
	if ( isPLC_C_series( pDmInf->nPrtType) ){
		// CｼﾘｰｽﾞはMailBoxで機種読出により得られるデバイス範囲情報を用いる
		BYTE	cFinsCmd[32];
		BYTE	cRcvData[1024] = {0};
		short	nSize;
		short	nret;
		nSize = Fs_GetPlcInfo( cFinsCmd, pDmInf->nPrtType );
		nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );
		if ( nret == 0 ){
			// 正常に受信できたら、取得したデバイス範囲情報を適用する
			Fr_GetPlcInfo( cRcvData, pDmInf->wDevMax, &pDmInf->wDevMaxEmBankCnt, pDmInf->nPlcType );
		} else {
			// 受信できない場合は固定設定を使用
			memcpy( pDmInf->wDevMax, wDevMaxTable_SYSMAC_C, sizeof(wDevMaxTable_SYSMAC_C) );
			pDmInf->wDevMaxEmBankCnt = 0;
		}
	} else {
		// CS1/CJ1/CP1L/CP1H/CJ2シリーズなら固定設定を使用
		memcpy( pDmInf->wDevMax, wDevMaxTable_SYSMAC_CSCJCP, sizeof(wDevMaxTable_SYSMAC_CSCJCP) );

		/// [NSV800] CJ2対応(ARデバイスの上限拡大)
		/// [NSV800] CB/195: CJ2のHR上限は511→1535
		/// [NSV850] NEX対応(CJ2と同様)
		if ( (pDmInf->nPlcType == OMPLC_CJ2)||(pDmInf->nPlcType == OMPLC_NJ1) ){
			pDmInf->wDevMax[LDEV_AR] = RANGE_PLC_CJ2_AR_H1;
			pDmInf->wDevMax[LDEV_HR] = RANGE_PLC_CJ2_HR_H0;
		}

		pDmInf->wDevMaxEmBankCnt = (WORD)(cData0501[45]);
	}
	return	0;
}



// ==========================================================================
//
// 機能		:	デバイスの最大サイズ取得
//
// 返り値	:	デバイス最大サイズ
//
// 機能説明	:	現在モニタ中のデバイスの最大サイズを取得する
//
// 備考     :   2000.09.21追加
//
WORD Dm_GetDevMax(
	PUF_DMON_INFO	pDmInf,			// モニタ情報ポインタ
	short			nDevNo    )		// デバイス番号
{
	ASSERT(pDmonP != NULL);
	ASSERT(nDevNo >= 0);

	WORD			wRangeMax;

	if ( NULL == pDmonConf ){
		return	0;
	}
	if ( pDmonConf->nDmonDisp != MONDSP_ENTRY && pDmonConf->nDmonDisp != MONDSP_MON100 ){
		return	0;
	}

	/* 現在の設定を取得 */
	if ( nDevNo > LDEV_EM ) nDevNo = LDEV_EM;
	wRangeMax = pDmInf->wDevMax[nDevNo];

	// CJ2のARの上限値補正
	// [NSV850] NEX対応(CJ2と同様)
	if ( ((OMPLC_CJ2 == pDmInf->nPlcType)||(OMPLC_NJ1 == pDmInf->nPlcType)) && (LDEV_AR == nDevNo) ){
		wRangeMax = RANGE_PLC_CJ2_AR_H1;
	}

	return	wRangeMax;
}

// ==========================================================================
//
// 機能		:	連続モニタのアドレス色変更
//
// 機能説明	:	アドレス範囲外のモニタ表示の色をグレー表示する
//
// 備考     :   2000.09.22追加
//
// todo 1.	2008.10.04	色変更は即座に反映するようにする
//
void Dm_ChgAdrCol(
		PUF_DMON_INFO		pDmInf,		// モニタ情報ポインタ
		short				nNo		)	// 連続モニタ番号
{
	ASSERT(pDmInf != NULL);
	ASSERT(nNo >= 0);

	short	nDevType;
	WORD	wMaxAddr;
	WORD	wNowAdr;
	WORD	wPos;
	WORD	i;
	WORD	wDisp=0;
	WORD	wClr =7;
	short	nClrCnt;

	/* NSV5:NS5で黒字の時ににじむ件の対策 */
	char	cLCD = getLCDtype();
	if( cLCD == 'S' ){
		wDisp = 8;		/* STNの時は濃い灰色にする */
	}else{
		wDisp = 0;		/* TFTの時は白にする */
	}

	if ( NULL == pDmonConf ){
		return;
	}

	if ( pDmonConf->nDmonDisp != MONDSP_MON100 ) return;

	nDevType = pDmInf->nDevType;
	wMaxAddr = Dm_GetDevMax( pDmInf, nDevType );

	// 特定PLC機種の不連続アドレスに対する処理
	Dm_round_unlinearAddr( pDmInf->nPlcType, nDevType, pDmInf->wMonAdr, wMaxAddr, true );

	wNowAdr = pDmInf->wMonAdr;

	/* 空白の数を算出 */
	if ( nDoChgCol[nNo] == 0 ){
		wMaxAddr = 0;
		nClrCnt = pDmonConf->n100MonCnt;
	} else {
		nClrCnt = pDmonConf->n100MonCnt - ((wMaxAddr+1) - wNowAdr);
		if ( nClrCnt < 0   ) nClrCnt = 0;
		if ( nClrCnt > pDmonConf->n100MonCnt ) nClrCnt = pDmonConf->n100MonCnt;
	}

	TRACE1(("Dm_ChgAdrCol[%d]: Flg=%d, wNowAdr=%d, wMaxAddr=%d, nClrCnt=%d, nOldCnt=%d\n",
			nNo, nDoChgCol[nNo], wNowAdr, wMaxAddr, nClrCnt, nOldCnt[nNo]));

	/* モニタ値色変更（範囲外はライトグレー）*/
	for( i=0 ; i<pDmonConf->n100MonCnt ; i++ ){
		/*todo 1. 2008.10.04 判定削除*/
		////* 空白の数が変化していた場合はモニタ値の文字色を変更しない 2000.10.27 */
		///if ( nDoChgCol[nNo] ){
		///	if ( nOldCnt[nNo] != nClrCnt ) break;
		///}
		wPos = AD_DMMONCLR0 + (OFF_DMADRMON*nNo) + i;
		if ( wNowAdr + i > wMaxAddr || wMaxAddr == 0 ){
			VLA_EvntWrite(SMEM_OM_SYS, wPos, 1, (short *)&wClr );
		} else {
			VLA_EvntWrite(SMEM_OM_SYS, wPos, 1, (short *)&wDisp );
		}
	}

	/* 左端アドレス色変更（範囲外はライトグレー）*/
	wPos = ( nNo == 0 ) ? AD_DMMONCLRAD0 : AD_DMMONCLRAD1;
	for( i=0 ; i<(pDmonConf->n100MonCnt / DMON_100_STEP_X) ; i++ ){
		if ( wNowAdr + i*DMON_100_STEP_X > wMaxAddr || wMaxAddr == 0 ){
			VLA_EvntWrite(SMEM_OM_SYS, (wPos+i), 1, (short *)&wClr );
		} else {
			/*todo 1. 2008.10.04 判定削除*/
			///if ( nDoChgCol[nNo] ){
			///	if ( nClrCnt < nOldCnt[nNo] ) break;
			///}
			VLA_EvntWrite(SMEM_OM_SYS, (wPos+i), 1, (short *)&wDisp );
		}
	}

	/* 空白の数を保存 */
	nOldCnt[nNo] = nClrCnt;

}

/*todo 1. [NSV810]CJ2機種判別対応*/
/*機種名からCPU機種取得*/
static	WORD	GetCJ2PlcModel(char *pszPlc)
{
	WORD	i		= 0,
			wModel	= CJ2_PLC_MODEL_68;

	static	HOST_CL2_PLC_MOEL		arrayHostPlcModelTable[] = 
	{
		{CJ2_PLC_MODEL_68,	"CPU68"},
		{CJ2_PLC_MODEL_67,	"CPU67"},
		{CJ2_PLC_MODEL_66,	"CPU66"},
		{CJ2_PLC_MODEL_65,	"CPU65"},
		{CJ2_PLC_MODEL_64,	"CPU64"},
	};
	#define	HOST_PLC_MOEL_COUNT		(sizeof(arrayHostPlcModelTable)/sizeof(HOST_CL2_PLC_MOEL))

	/*設定ﾃｰﾌﾞﾙ検索*/
	for (i = 0; i < HOST_PLC_MOEL_COUNT; i++) {
		if (NULL != strstr(pszPlc, arrayHostPlcModelTable[i].szModel)) {
			wModel = arrayHostPlcModelTable[i].wModel;
			break;
		}
	}
	return(wModel);
}

// ==========================================================================
/**
* SetPlcTypeの説明 \n
* 指定したホストにPLCの機種読出しを行いPLC種別を識別して返す \n
* SwitchBox機能追加時にCS1/CJ1のみ有効とするため、nCheckModeパラメータ追加\n
* 
* @param	PUF_DMON_INFO	pDmInf		0:モニタ情報ポインタ\n
*							（O:pDmInf->nPlcType）\n
*							（O:pDmInf->nPrtType）\n
* pparam	short			nCheckMode		I:有効PLC範囲\n
*											  0:制限なし\n
*											  1:CS1のみ : SwitchBox用\n
*											  2:NJ1以外 : 故障情報の除外用\n
*
* @return	-1:対象外のPLC\n
* 			 0:機種読出し失敗\n
*			 1:PLC識別番号\n
*
* @todo 1. 2008/10/22 [NSV810]CJ2機種判別対応
* @see		Dm_SelectHost
*/
// ==========================================================================
short Dm_SetPlcType(
		PUF_DMON_INFO		pDmInf,		// モニタ情報ポインタ
		short				nCheckMode		// 有効PLC範囲
){
	ASSERT(pDmInf != NULL);

	BYTE		cFinsCmd[2] = { 0x05, 0x01 };
	BYTE		cRcvData[1024] = {0};
	short		nPLC = OMPLC_NOUSE;			/* 初期値は未対応PLC */
	int			nComRet;

	if ( NULL == pDmonConf ){
		return	0;
	}

	TRACE1(("Dm_SetPlcType\n"));
	/* 機種読み出し実行 */
	nComRet = FinsSndRcv( pDmInf, cFinsCmd, sizeof(cFinsCmd), cRcvData );
	/* リトライ処理 */
	while( nComRet == DMERR_RETRY ){
		Sleep( 200 );
		nComRet = FinsSndRcv( pDmInf, cFinsCmd, sizeof(cFinsCmd), cRcvData );
	}
	TRACE1(("Dm_SetPlcType#FinsCommand 0501 nComRet=%02X\n", nComRet));
	if( nComRet != 0 ){
		/* 機種読み出し失敗の場合は関連ホスト情報をクリアする */
		/* ホスト情報クリア 2000.10.05 */
		if( nComRet >= DMERR_HOSTCLR_CHECK ){
			Dm_ClearHost( pDmonConf->nEntryNo );
		}
		return	0;
	}

	/* 成功なら受信バッファの４バイト目以降のPLC名を確認 */
	do {
		int			nret;
		char*		cPLC_String = (char*)&cRcvData[4];

		TRACE1(("Dm_SetPlcType#cPLC_String=[%s]\n", cPLC_String));
		nret = strncmp( cPLC_String, PLCTYPE_CV, 2 );
		if( nret == 0 ){
			nPLC = OMPLC_CV;	/* CV  */
			break;
		}

		nret  = strncmp( cPLC_String, PLCTYPE_CS1, 3 );
		if( nret ==0 ){
			nPLC = OMPLC_CS1;	/* CS1 */
			break;
		}

		/* NSV1.1 : CJ1シリーズに対応 2001.03.29 T.Shimizu */
		nret = strncmp( cPLC_String, PLCTYPE_CJ1, 3 );
		if( nret == 0 ){
			nPLC = OMPLC_CS1;	/* CS1 */
			break;
		}

		/* NSV6.5 : NSJシリーズに対応 */
		nret  = strncmp( cPLC_String, PLCTYPE_NSJ, 3 );
		if( nret == 0 ){
			nPLC = OMPLC_CS1;	/* CS1 */
			break;
		}

		// [NSV800] CJ2シリーズに対応
		nret  = strncmp( cPLC_String, PLCTYPE_CJ2, 3 );
		if ( nret == 0 ){
			nPLC = OMPLC_CJ2;	/* CJ2 */
			/*todo 1. [NSV810]CJ2ならPLC機種取得*/
			pDmInf->nPlcModel = GetCJ2PlcModel(cPLC_String);
			break;
		}

		// NSV8.0 : CP1L-Lシリーズに対応
		nret  = strncmp( cPLC_String, PLCTYPE_CP1LL, 6 );
		if( nret == 0 ){
			nPLC = OMPLC_CP1LL;	// OMPLC_CP1LL
			nPLC = OMPLC_CS1;	// CS1				// CP1L-LもCS1相当とみなす
			break;
		}
		
		// NSV8.0 : CP1L-Mシリーズに対応
		nret  = strncmp( cPLC_String, PLCTYPE_CP1L, 4 );
		if( nret == 0 ){
			nPLC = OMPLC_CS1;	// CS1
			break;
		}
		
		// NSV8.0 : CP1Hシリーズに対応
		nret  = strncmp( cPLC_String, PLCTYPE_CP1H, 4 );
		if( nret == 0 ){
			nPLC = OMPLC_CS1;	/* CS1 */
			break;
		}
		
		// NSV8.5 : NJシリーズに対応
		nret  = strncmp( cPLC_String, PLCTYPE_NJ1, 2 );
		if( nret == 0 ){
			nPLC = OMPLC_NJ1;	/* NJ1 */
			break;
		}
		
		nret = strncmp( cPLC_String, PLCTYPE_CQM1H, 5 );
		if( nret == 0 ){
			nPLC = OMPLC_CQM1H;		/* CQM1H */
			break;
		}

		nret = strncmp( cPLC_String, PLCTYPE_CQM1, 4 );
		if( nret == 0 ){
			nPLC = OMPLC_CQM1;		/* CQM1 */
			break;
		}

		nret = strncmp( cPLC_String, PLCTYPE_C200H, 5 );
		if( nret == 0 ){
			if( (cRcvData[9]=='E') || (cRcvData[9]=='G') || (cRcvData[9]=='X') ){
				nPLC = OMPLC_CA;	/* SYSMAC-C200Hα */
			}else{
				nPLC = OMPLC_C;		/* SYSMAC-C (C200H, C200HS) */
			}
			break;
		}

		/* V1.1からのCPM2に対応 2001.03.29 T.Shimizu */
		nret = strncmp( cPLC_String, PLCTYPE_CPM, 3 );
		if( nret == 0 ){
			nPLC = OMPLC_C;			/* SYSMAC-C  */
		}

	}while( false );

	TRACE1(("Dm_SetPlcType#PLC_type=%d\n", nPLC));

	// NSV8.50: NEX対応
	/* 有効PLC範囲が[2]の場合はNJ1を対象外とする */
	if( (nCheckMode==2) && (nPLC==OMPLC_NJ1) ){
		nPLC = OMPLC_NOUSE;
	}

	/* 有効PLC範囲が[1]の場合はCS1,CJ1以外を対象外とする */
	/* (SwitchBox機能追加時にチェック処理追加) */
	if( (nCheckMode==1) && (nPLC!=OMPLC_CS1) && (nPLC!=OMPLC_CJ2) && (nPLC!=OMPLC_CP1LL) ){
		nPLC = OMPLC_NOUSE;
	}

	/* PLC種別がデバイスモニタ対象外(OMPLC_NOUSEとOMPLC_CV)の場合はリターン */
	if( nPLC < 0 ){
		return	nPLC;
	}

	pDmInf->nPlcType = nPLC;

	// nPrtTypeの設定

	/* ===== CS1/CJ1/CJ2/CP1L/NJ1ｼﾘｰｽﾞ ======================= */
	if( (nPLC == OMPLC_CS1) || (nPLC == OMPLC_CJ2) || (nPLC == OMPLC_CP1LL) || (nPLC == OMPLC_NJ1) ){
		/* NTLink */
		if( (pDmInf->uf_Adr.nNet==NETNO_SERIAL_A) || (pDmInf->uf_Adr.nNet==NETNO_SERIAL_B) ){
			pDmInf->nPrtType = PLC_FINS_NT1N;
		}
		/* EtherNet (Etnはユーザー指定のNet番号) */
		else{
			pDmInf->nPrtType = PLC_FINS_ETN;
		}
	}
	/* ===== CVｼﾘｰｽﾞ （未対応）========================== */
	/* ===== Cｼﾘｰｽﾞ ===================================== */
	else if ( nPLC >= OMPLC_C ){
		/* NTLink */
		if( (pDmInf->uf_Adr.nNet==NETNO_SERIAL_A) || (pDmInf->uf_Adr.nNet==NETNO_SERIAL_B) ){
			/* 1:1 */
			if( (pDmInf->uf_Adr.nNet == NETNO_SERIAL_A) && (pDmonConf->nSerialA    == PRT_NTLK1     ) ||
				(pDmInf->uf_Adr.nNet == NETNO_SERIAL_B) && (pDmonConf->nSerialB    == PRT_NTLK1     ) ){
				if( nPLC == OMPLC_CA ){ /* α（ C200HE/HG/HX ） */
					pDmInf->nPrtType = PLC_MBOX_NTA1;
				}
				else{
					pDmInf->nPrtType = PLC_MBOX_NT11;
				}
			}
			/* 1:N */
			else{
				if( nPLC == OMPLC_CA ){ /* α（ C200HE/HG/HX ） */
					pDmInf->nPrtType = PLC_MBOX_NTAN;
				}
				else{
					pDmInf->nPrtType = PLC_MBOX_NT1N;
				}
			}
		}
		/* EtherNet (Cｼﾘｰｽﾞは未対応) */
	}

	TRACE1(("Dm_SetPlcType#nPrtType=%d\n", pDmInf->nPrtType));
	/* デバイスＭＡＸ値取得 2000.09.21 */
	Dm_SetPlcDevMax( pDmInf, cRcvData );
	return( pDmInf->nPrtType );
}



// ==========================================================================
// シリアルポート接続時にデバイスモニタ接続可能な設定かどうかのチェック
//  (NOUSE、NTLK、BCRは使用不可、NTLKのみ使用可能)
// ==========================================================================
static inline bool isUnavailableDmon_Serial( short nNet ){
	if ( NULL == pDmonConf ){
		return	false;
	}
	if( nNet == NETNO_SERIAL_A ){
		if ((pDmonConf->nSerialA == PRT_NONE) || (pDmonConf->nSerialA == PRT_HLK) || (pDmonConf->nSerialA == PRT_BCR)) {	/*A*/
			return	true;
		}
	}
	else if ( nNet == NETNO_SERIAL_B ){
		if ((pDmonConf->nSerialB == PRT_NONE) || (pDmonConf->nSerialB == PRT_HLK) || (pDmonConf->nSerialB == PRT_BCR)) {	/*A*/
			return	true;
		}
	}
	else if ( (nNet==NETNO_SERIAL_RUTA) || (nNet==NETNO_SERIAL_RUTB) ){
		return	true;
	}
	return	false;
}

#if defined(DEBUG_DUMP_HOSTTABLE)	// ホストテーブルをデバッグプリント
	#include "ConfigData.h"
#endif

// ==========================================================================
/**
* Dm_SelectHostの説明 \n
* ホスト選択画面の［選択］ボタン押下時処理 \n
* 選択したホストのPLC種別を取得する \n
* 正常終了時はホスト名、Finsアドレスをﾃﾞﾊﾞｲｽﾓﾆﾀ管理領域に保存する \n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数(ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報)\n
*							（I:pDmonConf->nSelectNo）\n
*							（I:pDmonConf->uf_DmEntry）\n
*							（I:pDmonConf->uf_DmMon100）\n
*							（I:pDmonConf->uf_DmErrInf）\n
*							（I:pDmonConf->uf_DmSwitchBox）\n
*
* @return	-1:ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報無し\n
* 			 0:ホスト選択失敗（接続されているＰＬＣが正しく無い）\n
*			 1:ホスト選択完了
*
* @see		DMONFUNCOnEvent
*/
// ==========================================================================
int		Dm_SelectHost(
		void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	short	nHostID;		// ホストＩＤ
	short	nPos;			// 選択画面での選択位置
	short	nEntry;			// 選択画面でのホスト情報位置
	short	nNet;			// ネットワーク番号
	short	nNode;			// ノード番号
	char	cHostName[20];	// ホスト名称
	short	nret;			// 戻り値
	TCHAR	szMes[STRING_MAX] = {0};
	TCHAR	szTit[STRING_MAX] = {0};

	/* NS_V11-119 PLC情報取得異常時の設定戻し用 2001.06.08 T.Shimizu */
	UF_DMON_ADR		Adr_B;
	short			nHostID_B;			// ホストＩＤ保存用ワーク
	WORD			wHostID_B;			// ホストＩＤ保存用ワーク

	PUF_DMON_INFO	pDmInf;

	if ( NULL == pDmonConf ){
		return	-1;
	}

	/* 選択されているのは何番目かを取出す */
	VLA_EvntRead(SMEM_OM_SYS,AD_DMSELID,1,&pDmonConf->nSelectNo);
	if ( pDmonConf->nSelectNo == 0 ){
		return	0;
	}

	/* ホストＩＤ、リスト中選択位置、画面別の登録番号の取出し */
	nHostID = pDmonConf->nDispTopNo + pDmonConf->nSelectNo;
	nPos    = pDmonConf->nSelectNo - 1;
	nEntry  = pDmonConf->nEntryNo;

	/* 選択されたホスト情報を選択番号を元に取出す */
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pDmonConf->HostInf[nPos].szHostName, -1, cHostName, 17, NULL, NULL);
	nNet  = pDmonConf->HostInf[nPos].wNetwork;
	nNode = pDmonConf->HostInf[nPos].wNode;
	TRACE1(("選択ホスト名：%s (%d.%d)\n", cHostName, nNet, nNode ));

	#if defined(DEBUG_DUMP_HOSTTABLE)	// ホストテーブルをデバッグプリント
	{
		ConfigData	cfg;
		int		xn;
		TRACE1(("ConfigData#\n"));
		for ( xn = 0; xn < cfg.getHostNum(); xn++ ){
			TRACE1(( "host[%d:%d] name[%s]\n", xn, (cfg.getHostTable())[xn].hostId, (cfg.getHostTable())[xn].name ));
		}
		TRACE1(("UF_DMON_CONF#HOST#\n"));
		for ( xn = 0; xn < CNT_HOSTDISP; xn++ ){
			char	cHostName[20];
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pDmonConf->HostInf[xn].szHostName, -1, cHostName, 17, NULL, NULL);
			TRACE1(( "host[%d:%d] name[%s]\n", xn, pDmonConf->HostInf[xn].wHostID, cHostName ));
		}
	}
	#endif

	/* 接続できないシリアルかのチェック (使用なし、上位ﾘﾝｸ、ﾊﾞｰｺｰﾄﾞは使用不可)*/
	if ( isUnavailableDmon_Serial( nNet) ){
		LoadString( 0, IDS_DMON_TITLE,  szTit, sizeof(szTit) );
		LoadString( 0, IDS_DMON_FINS_6, szMes, sizeof(szMes) );
		MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		TRACE1(("DEVMON : Net=%d : Unavailable Serial !\n", nNet));
		return	0;
	}

	ULONG	nEmHostName;
	short	nCheckMode;

	/* 画面情報にホスト情報を設定し、ホスト名領域にホスト名を書き出す */
	/* 登録モニタ */
	if ( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
		pDmInf = &(pDmonConf->uf_DmEntry[nEntry]);
		nEmHostName = AD_DMENTHOST + (OFF_DMENT * nEntry);
		nCheckMode = 0;
	}
	/* 連続モニタ */
	else if ( pDmonConf->nDmonDisp == MONDSP_MON100 ){
		pDmInf   = &(pDmonConf->uf_DmMon100[nEntry]);
		nEmHostName = AD_DMMONHOST + (OFF_DMMON * nEntry);
		nCheckMode  = 0;

		nOldCnt[nEntry] = pDmonConf->n100MonCnt;	/* 空白数初期化 */
	}
	/* 故障情報 */
	else if ( pDmonConf->nDmonDisp == MONDSP_ERROR ){
		pDmInf   = &(pDmonConf->uf_DmErrInf);
		nEmHostName = AD_DMERRHOST;
		nCheckMode  = 2;	// NSV8.50 : NJ1は接続不可
	}
	/* SwitchBox */
	else if ( pDmonConf->nDmonDisp == MONDSP_SWBOX ){
		pDmInf   = &(pDmonConf->uf_DmSwitchBox);
		nEmHostName = AD_SBXHOST;
		nCheckMode  = 1;
	}else{
		return	0;
	}

	wHostID_B = pDmInf->wHostTblID;
	pDmInf->wHostTblID = pDmonConf->HostInf[nPos].wHostID;
	
	/* 現在のHost,Net,Nodeを保存 */
	nHostID_B = pDmInf->nHostID;
	memcpy( &Adr_B, &pDmInf->uf_Adr, sizeof(UF_DMON_ADR) );

	/* 新規分のHost,Net,Nodeで更新 */
	pDmInf->nHostID      = nHostID;
	pDmInf->uf_Adr.nNet  = nNet;
	pDmInf->uf_Adr.nNode = nNode;
	strcpy( pDmInf->uf_Adr.cHostName, cHostName );

	TRACE1(("pDmInf->wHostID#%d[%s]\n",pDmInf->wHostTblID, cHostName ));

	/* PLCタイプを取得する */
	nret = Dm_SetPlcType( pDmInf, nCheckMode );

	if ( nret <= 0 ){
		/// PLCタイプの取得が出来なかった場合、前の接続先設定に戻す
		pDmInf->nHostID = nHostID_B;
		pDmInf->wHostTblID = wHostID_B;
		memcpy( &pDmInf->uf_Adr, &Adr_B, sizeof(UF_DMON_ADR) );

		/* ０なら機種読出異常、マイナスなら対象外のPLC */
		TRACE1(("DEVMON : 0501 Error !:%d\n", nret));
		if ( nret < 0 ){
			/// [接続できないＰＬＣです]
			LoadString( 0, IDS_DMON_TITLE,  szTit, sizeof(szTit) );
			LoadString( 0, IDS_DMON_NO_PLC, szMes, sizeof(szMes) );
			MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
			Sleep(100);
		}
		return	0;
	}

	/// 接続できるＰＬＣの場合

	/// ホスト名を表示
	VLA_EvntWrite(SMEM_OM_SYS, nEmHostName, 8, (short *)pDmInf->uf_Adr.cHostName);

	/* ホスト選択完了 */
	TRACE1(("ホスト選択完了 [PLC=%d]\n", nret));
	pDmonConf->uf_wk->nFlg = TRUE;
	return	1;
}

// ==========================================================================
//
// 機能		:	ホスト選択（スクロール）
//
// 返り値	:	1:下へスクロール／-1:上へスクロール／0:スクロール無し
//
// 機能説明	:	ホスト選択画面の仮想スクロール処理
//
// ==========================================================================
short Dm_ScrHost(
		short		nDir )		// スクロール方向（1-下，その他-上）
{
	HOST			HostWk;                             // ホスト情報ワーク領域
	short			nTop = pDmonConf->nDispTopNo;       // ホスト選択表示先頭 位置
	short			nNo;                                // ホスト情報取出し番号
	short			nret;                               // 戻り値
	short			nScr;								// NSV5:スクロール量

	/* NSV5:QVGAの時はスクロール量が異なる */
	if( getResolution() == 'Q' ){
		nScr = 7;
	} else {
		nScr = 8;
	}

	if ( NULL == pDmonConf ){
		return	0;
	}

	if ( nDir == 1 ){	/* ↓(＋)方向ボタン */
		// 次を試し読み
		nNo = pDmonConf->nDispTopNo + nScr;
		nret = (short)ExtGetHostData( (WORD)nNo, &HostWk ); 
		TRACE1(("ExtGetHostData nNo=%d, nret=%d\n", nNo, nret));
		// 読めればスクロール実行
		if ( nret == TRUE ){
			nTop += nScr;
			pDmonConf->nDispTopNo += nScr;
			Dm_SetHostInfo();
		}
		return( 1 );
	}
	else{				/* ↑(－)方向ボタン */
		if ( pDmonConf->nDispTopNo == 0 ){
			return( 0 );
		}
		pDmonConf->nDispTopNo -= nScr;
		if ( pDmonConf->nDispTopNo < 0 ){
			pDmonConf->nDispTopNo = 0;
		}
		Dm_SetHostInfo();
		return( -1 );
	}
}

// **************************************************************************
// モード変更 ***************************************************************
// **************************************************************************
/**
* Dm_ModeChangeInitの説明 (モード変更の起動時処理)\n
* ＰＬＣモード変更の初期化処理 \n
* 現在のモード文字列をモード変更画面用$TRにセットする \n
* まだ通信していない場合や、モード取得できていない場合は実行しない
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数(ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報)\n
*							（I:pDmonConf->nDmonDisp）\n
*							（I:pDmonConf->uf_DmEntry）\n
*							（I:pDmonConf->uf_DmMon100）\n
*							（I:pDmonConf->uf_DmErrInf）\n
*							（I:pDmonConf->uf_DmSwitchBox）\n
*
* @return	 0:モード変更初期化失敗\n
*				ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報無し\n
*				ホスト未選択\n
*				モード未取得\n
*			 1:モード変更初期化完了
*
* @see		DMONFUNCOnEvent
*/
// ==========================================================================
short	Dm_ModeChangeInit(
		short		nNo )		// モニタデータ番号
{
	ASSERT(nNo >= 0);

	short	nMode;

	if ( NULL == pDmonConf ){
		return	0;
	}

	// 操作中ホスト情報ポインタを設定(uf_wk)
	if ( false == Dm_selectDmonInfo( nNo ) ){
		return	0;
	}

	// ホスト選択が未選択
	if( pDmonConf->uf_wk->nFlg == 0 ){
		return	0;
	}

	// ＰＬＣモード未取得
	if( pDmonConf->uf_wk->nPlcMode <= 0 ){
		return	0;
	}

	/* NSV5:モニタモードが「ﾓﾆﾀｵﾝﾘｰ」の場合はリターン */
	if( pDmonConf->nMonitorOnly ){
		TCHAR	szMes[STRING_MAX] = {0};
		TCHAR	szTit[64];
		LoadString( 0, IDS_DMON_MONONLY2, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		return	0;
	}

	/* 画面の選択データ番号保持	*/
	pDmonConf->nEntryNo = nNo;





	/* 現在のモードを設定 */
	nMode = ( pDmonConf->uf_wk->nPlcMode == PLCMODE_RUN ) ? 0 : // RUN
			( pDmonConf->uf_wk->nPlcMode == PLCMODE_MON ) ? 1 :	// MONITOR
															2 ;	// PROGRAM
	VLA_EvntWrite( SMEM_OM_SYS, AD_DMPLCMODE, 1, (short *)&nMode );

	return	1;
}

// ==========================================================================
/**
* ＰＬＣモード取得処理 \n
*
* @param	char	*pMode		O:モード文字列
* @param	char	*pRcvBuff	I:ステータス読み出しの受信データ
* @param	short	nPLC		I:PLC種別
*
* @return	-1 : パラメータ異常 \n
*			 0 : モード不明（ステータス読み出しが失敗している） \n
*			 1 : PROGRAMモード \n
*			 2 : MONITORモード \n
*			 4 : RUNモード     \n
*
*/
// ==========================================================================
static short	Dm_ModeName(
		char*		pModeStr,	// モード文字列
		char*		pRcvData,	// 受信データ領域
		PUF_DMON_INFO pDmInf )	// モニタ情報構造体([V850])
//		short		nPROT )		// ＰＬＣプロトコル種別
{
	short		rMode=0;		// ＰＬＣから得たモード
	const char	cModeString[3][8] = { "PROGRAM", "MONITOR", "RUN" };
	short		nPROT = pDmInf->nPrtType;

	/* パラメータチェック */
	if ( pModeStr == NULL ){ return( -1 ); }
	if ( pRcvData == NULL ){ return( -1 ); }

	Fr_StatRead( pRcvData, &rMode, nPROT );

	switch( rMode ){
	case 3:		// PROGRAM
		strcpy( pModeStr, cModeString[0] );
		rMode = PLCMODE_PRG;
		break;

	case 5:		// MONITOR
		//[V850] NEX対応(NEXではMONmodeをRUNmodeに見せかける
		//       既存機種は従来通りのmode
		if ( OMPLC_NJ1 == pDmInf->nPlcType ){
			strcpy( pModeStr, cModeString[2] );
			rMode = PLCMODE_RUN;
		}else{
			strcpy( pModeStr, cModeString[1] );
			rMode = PLCMODE_MON;
		}
		break;

	case 6:		// RUN
		strcpy( pModeStr, cModeString[2] );
		rMode = PLCMODE_RUN;
		break;

	default:	// error
		pModeStr[0] = '\0';
		rMode = 0;
		break;
	}
	return	rMode;
}


// ==========================================================================
//	機能：	ホストからＰＬＣステータスを読み出して、表示する
// ==========================================================================
short	Dm_modeMon_Disp( PUF_DMON_INFO pDmInf, BYTE* cFinsCmd, BYTE* cRcvData, short nEntry, char* pModeStr )
{
	short	nSize;
	short	nret;
	ULONG	offset;
	char	cModeStr[8] = {0};

	nSize = Fs_StatRead( (char*)cFinsCmd, pDmInf->nPrtType );
	nret  = FinsSndRcv( pDmInf, cFinsCmd, nSize, (BYTE *)cRcvData );
	if ( nret != 0 ){
		return	nret;
	}

	/* モード種別書き出し */
	switch( pDmonConf->nDmonDisp ){
	case	MONDSP_ENTRY:
		/* 登録モニタ */
		offset = AD_DMENTMODE+(OFF_DMENT*nEntry);
		break;
	case	MONDSP_MON100:
		/* 連続モニタ */
		offset = AD_DMMONMODE+(OFF_DMMON*nEntry);
		break;
	case	MONDSP_ERROR:
		/* 故障情報 */
		offset = AD_DMERRMODE;
		break;
	case	MONDSP_SWBOX:
		/* SwitchBox */
		offset = AD_SBXMODE;
		break;
	default:
		offset = 0;
		break;
	}

	if ( NULL == pModeStr ){
		pModeStr = cModeStr;
	}

	//[V850] NEX対応(MONmodeをRUNmodeに見せかける)
	pDmInf->nPlcMode = Dm_ModeName( pModeStr, (char*)cRcvData, pDmInf );
//	pDmInf->nPlcMode = Dm_ModeName( pModeStr, (char*)cRcvData, pDmInf->nPrtType );
	if ( offset != 0 ){
		VLA_EvntWrite( SMEM_OM_SYS, offset, 4, (short *)pModeStr );
	}

	return	0;
}

// ==========================================================================
/**
* ＰＬＣモード変更実行処理 \n
*
* @param	short	nMode		I:変更するモード種別 \n
*								 0 : PROGRAMモード \n
*								 2 : MONITORモード \n
*								 4 : RUNモード     \n
*
* @return	 0 : モード変更未実施 \n
*				（パラメータ異常、通信異常、確認時にやめた） \n
*			 1 : モード変更実行 \n
*
*/
short		Dm_ModeChange(
		short		nMode )		// モード番号
{
	char	cModeStr[8];
	BYTE	cFinsCmd[32];
	BYTE	cRcvData[1024] = {0};
	TCHAR	szTit[32];
	TCHAR	szMes[256];
	short	nSize;
	short	nret;
	short	nEntry;
	ULONG	offset;
	PUF_DMON_INFO 	pDmInf;

	/* パラメータチェック */
	if ( NULL == pDmonConf ){
		return	0;
	}
	pDmInf = pDmonConf->uf_wk;
	if ( pDmInf == NULL ){ return( 0 ); }

	/* 現在の処理中番号取得 */
	nEntry  = pDmonConf->nEntryNo;

	/* モード変更確認 */
	LoadString( 0, IDS_DMON_TITLE,   szTit, sizeof(szTit) );
	LoadString( 0, IDS_DMON_CHGMODE, szMes, sizeof(szMes) );
	nret = MessageBox( hWndSys, szMes, szTit, MB_YESNO|MB_ICONQUESTION );
	if( nret != IDYES ){
		return( 0 );
	}

	/* モード変更 */
	nSize = Fs_StatChange( (char*)cFinsCmd, pDmInf->nPrtType, nMode );
	nret  = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );
	/* リトライ処理 */
	while( nret == DMERR_RETRY ){
		Sleep( 200 );
		nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );
	}

	/* モード変更結果チェック */
	if ( nret != 0 ){
		/* ホスト情報クリア 2000.10.05 */
		if ( nret >= DMERR_HOSTCLR_CHECK ){
			Dm_ClearHost( nEntry );
		}
		return( 0 );
	}

	/* モード読み出し */
	Sleep( 10 );
	nret = Dm_modeMon_Disp( pDmInf, cFinsCmd, cRcvData, nEntry, NULL );
	if ( nret != 0 ){
		return	nret;
	}

	// ステータス切換のラジオボタンを更新
	/* 現在のモードを設定 */
	nMode = ( pDmInf->nPlcMode == PLCMODE_RUN ) ? 0 :	// RUN
			( pDmInf->nPlcMode == PLCMODE_MON ) ? 1 :	// MONITOR
												 2 ;	// PROGRAM
	VLA_EvntWrite( SMEM_OM_SYS, AD_DMPLCMODE, 1, (short *)&nMode );
	return	0;
}



// **************************************************************************
// デバイス選択 *************************************************************
// **************************************************************************

// ==========================================================================
//
// 機能		:	デバイス選択（起動時処理）
//
// 返り値	:	0 - 設定完了
//              1 - 設定不可
//
// 機能説明	:	デバイス選択した情報を設定する
//
// ==========================================================================
short Dm_SetDevInfo(
		short		nMonNo )		// モニタデータ番号
{
	ASSERT(nMonNo >= 0);

	short	nDevType;
	WORD	wDevAddr;
	short	nPlc; 
	WORD	wMaxAddr;

	if ( NULL == pDmonConf ){
		return	0;
	}

	/* デバイス指定可能な画面のみ対象 */
	if( pDmonConf->nDmonDisp != MONDSP_ENTRY && pDmonConf->nDmonDisp != MONDSP_MON100 ){
		return	0;
	}

	// 操作中ホスト情報ポインタを設定(uf_wk)
	if ( false == Dm_selectDmonInfo( nMonNo ) ){
		return	0;
	}

	/* ホスト選択済みかチェック */
	if( pDmonConf->uf_wk->nFlg == 0 ){ return( 0 ); }

	/* 画面の選択データ番号保持	*/
	pDmonConf->nEntryNo = nMonNo;

	/* ＰＬＣタイプを取得 */
	nPlc = pDmonConf->uf_wk->nPlcType;
	if( nPlc == 0 ){
		return( 0 );
	}

	/* 設定済みのデバイスとアドレスを取得 */
	nDevType = pDmonConf->uf_wk->nDevType;
	wDevAddr  = pDmonConf->uf_wk->wMonAdr;

	/* 選択中デバイス最大値取得、設定 2000.10.12 */
	if( nDevType == 0 ){ nDevType = LDEV_DM; }
	pDmonConf->nDevType = nDevType;
	wMaxAddr = Dm_GetDevMax( pDmonConf->uf_wk, nDevType );
	if( wMaxAddr == 0 ){ wMaxAddr = 32767; }
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMMONJPMAX,1,(short *)&wMaxAddr );

	// 特定PLC機種の不連続アドレスに対する処理
	Dm_round_unlinearAddr( nPlc, nDevType, wDevAddr, wMaxAddr, true );

	/* 最初のデバイス名とアドレスを送付 */
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMDEVNAME,4,(short *)cDmonDevNam[nDevType]);
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMDEVADDR,1,(short *)&wDevAddr);
	TRACE1(("DEVMON : Dm_SetDevInfo NameTR=%d (DevType=%d, DevName=%s, DevAddr=%d)\n",
			AD_DMDEVNAME, nDevType, cDmonDevNam[nDevType], wDevAddr));

	return( 1 );
}

// ==========================================================================
//
// 機能		:	デバイス選択（スクロール）
//
// 返り値	:	０固定
//
// 機能説明	:	デバイス選択画面の仮想スクロール処理
//
// ==========================================================================
short		Dm_ScrDevInfo(
		short		nDir )		// スクロール方向（1-下，その他-上）
{
	short	nDevType = pDmonConf->nDevType;	//選択されているデバイス種別番号
	short	nMax;
	short	nPlc; 
	WORD	wMaxAddr;

	if ( NULL == pDmonConf ){
		return	0;
	}

	/* ＰＬＣタイプと現在のデバイス種別を取得 */
	nPlc = pDmonConf->uf_wk->nPlcType;

	/* ＰＬＣタイプより表示デバイス種別制限を設定 */
	/* NS_V11-051 CS1ｼﾘｰｽﾞの場合もEMバンク数を設定する 2001.06.07 T.Shimizu */
	if( nPlc == OMPLC_CQM1 ){
		nMax = LDEV_LR;
	} else if( pDmonConf->uf_wk->wDevMaxEmBankCnt == 0 ){
		/* V30_DB_5061 CS1ｼﾘｰｽﾞでもEMが無い機種に対応 2002.12.04 T.Shimizu */
		/* [V850] NEX対応 */
		if( (nPlc == OMPLC_CS1) || (nPlc == OMPLC_CJ2) || (nPlc == OMPLC_CP1LL) || (nPlc == OMPLC_NJ1) ){
			nMax = LDEV_WR;
		} else {
			nMax = LDEV_LR;
		}
	} else {
		nMax = LDEV_EM + pDmonConf->uf_wk->wDevMaxEmBankCnt;
	}

	// 引数を(+1 or -1)のいずれかに正規化する
	if ( nDir != 1 ){
		nDir == -1;
	}

	/* 増加減方向によりデバイス種別番号を増減 */
	nDevType += nDir;

	/* [V850] NEX対応 */
	if ( (nPlc == OMPLC_CS1) || (nPlc == OMPLC_CJ2) || (nPlc == OMPLC_CP1LL) || (nPlc == OMPLC_NJ1) ){
		// CS/CJ/CP1L/CP1H/CJ2はLRデバイスが無いので飛ばす
		if (nDevType == LDEV_LR ){
			nDevType += nDir;
		}
	}else{
		// CS/CJ/CJ2以外はWRデバイスが無いので飛ばす
		if ( nDevType == LDEV_WR ){
			nDevType += nDir;
		}
	}

	/* 折り返し処理 */
	if ( nDevType > nMax ){
		nDevType = LDEV_NON;	// LDEV_NON の時は、[CLEAR]を指す
	}
	if ( nDevType < LDEV_NON ) {
		nDevType = nMax;
	}

	// 次に選択されるデバイス種別を確定
	pDmonConf->nDevType = nDevType;
	
	/* 選択デバイス最大値取得、設定 2000.10.12 */
	wMaxAddr = Dm_GetDevMax( pDmonConf->uf_wk, nDevType );
	if ( wMaxAddr == 0 ){ wMaxAddr = 32767; }
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMMONJPMAX,1,(short *)&wMaxAddr );

	/* デバイス文字列設定 */
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMDEVNAME,4,(short *)cDmonDevNam[nDevType]);
	TRACE1(("DEVMON : Dm_ScrDevInfo NameTR=%d (DevType=%d, DevName=%s)\n", AD_DMDEVNAME, nDevType, cDmonDevNam[nDevType]));

	return( 0 );
}


// デバイス選択（選択ボタン）=================================================
/**
* Dm_SelectDev関数の説明 (デバイス選択の選択ボタンとホストクリア処理)\n
* デバイス選択時にデバイス種別と通信用アドレスを設定する \n
* pDmonConf->nDevTypeが[0]の場合は選択状態のクリア処理を行う\n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数(ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報)\n
*							（I:pDmonConf->nDevType）\n
*							（I:pDmonConf->uf_DmEntry）\n
*							（I:pDmonConf->uf_DmMon100）\n
*							（I:pDmonConf->uf_DmErrInf）\n
*							（I:pDmonConf->uf_DmSwitchBox）\n
* @param	short			nMonNo			I:画面内のモニタ番号
*
* @return	 1 :デバイスアドレス設定完了\n
*			 0 :デバイスアドレスクリア／未処理\n
*			 -1:アドレスが範囲外\n
*
* @see		DMONFUNCOnEvent, Dm_ClearHost
*/
short		Dm_SelectDev(
	short	nMonNo )		// 選択番号
{
	ASSERT(nMonNo >= 0);

	WORD	wAddrwk;
	short	i;
	short	nDevType;
	short	nDevHostPos;
	short	nDevModePos;
	short	nDevNamePos;
	short	nDevAddrPos;
	short	nDevDataPos;
	short	nDevFlgPos;
	short	nDevBinPos;
	WORD	wMaxAddr;		// 2001.06.07

	if ( NULL == pDmonConf ){
		return	0;
	}

	// 操作中ホスト情報ポインタを設定(uf_wk)
	if ( false == Dm_selectDmonInfo( nMonNo ) ){
		return	0;
	}

	/* ホスト選択済みかチェック */
	if ( pDmonConf->uf_wk->nFlg == 0 ){
		return	0;
	}

	/* ＰＬＣタイプと現在のデバイス種別を取得 */
	nDevType = pDmonConf->nDevType;

	// デバイス設定結果を表示する

	/* デバイス情報設定位置取得 */
	/* 登録モニタ */
	if ( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
		nDevHostPos = AD_DMENTHOST + OFF_DMENT*nMonNo;
		nDevModePos = AD_DMENTMODE + OFF_DMENT*nMonNo;
		nDevNamePos = AD_DMENTTYPE + OFF_DMENT*nMonNo;
		nDevAddrPos = AD_DMENTADR  + OFF_DMENT*nMonNo;
		nDevDataPos = AD_DMENTDATA + OFF_DMENTDAT*nMonNo;
		nDevFlgPos  = AD_DMENTFLG  + OFF_DMENTDAT*nMonNo;
		nDevBinPos  = AD_DMENTBIN  + OFF_DMENTDAT*nMonNo;
	}
	/* 連続モニタ */
	else if ( pDmonConf->nDmonDisp == MONDSP_MON100 ) {
		nDevHostPos = AD_DMMONHOST   + OFF_DMMON*nMonNo;
		nDevModePos = AD_DMMONMODE   + OFF_DMMON*nMonNo;
		nDevNamePos = AD_DMMONTYPE   + OFF_DMMON*nMonNo;
		nDevAddrPos = AD_DMMONADRNO  + OFF_DMADRNO*nMonNo;
		nDevDataPos = AD_DMMONADRDAT + OFF_DMADRMON*nMonNo;
	}
	/* 故障情報 */
	else if ( pDmonConf->nDmonDisp == MONDSP_ERROR ){ /* MONDSP_ERROR */
		nDevHostPos = AD_DMERRHOST;
		nDevModePos = AD_DMERRMODE;
	}
	/* SwitchBox */
	else if ( pDmonConf->nDmonDisp == MONDSP_SWBOX ){
		/* SwitchBoxはクリアのみ対応する */
		if( nDevType != LDEV_NON ){
			return	0;
		} 
		nDevHostPos = AD_SBXHOST;
		nDevModePos = AD_SBXMODE;
	}

	/* デバイスタイプ無しならクリア処理 */
	if ( nDevType == LDEV_NON ){
		short	nWK[256] = {0};
		char	cWK[16] = {0};

		/* 共通のクリア処理 */
		pDmonConf->uf_wk->nFlg     = 0;
		pDmonConf->uf_wk->nHostID  = 0;
		pDmonConf->uf_wk->nDevType = LDEV_NON;
		pDmonConf->uf_wk->wMonAdr  = 0;
		memset( pDmonConf->uf_wk->bBitData, 0x00, 8 );
		pDmonConf->uf_wk->bFlgData[0] = 0x00;
		memset( cWK, 0x00, 16 );
		VLA_EvntWrite(SMEM_OM_SYS,nDevHostPos, 8,(short *)cWK );
		VLA_EvntWrite(SMEM_OM_SYS,nDevModePos, 4,(short *)cWK );
		/* 登録モニタ */
		if ( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
			short	nChk = 0;
			VLA_EvntWrite(SMEM_OM_SYS,nDevNamePos, 3,(short *)cWK );
			VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos, 1,(short *)&nChk );
			VLA_EvntWrite(SMEM_OM_SYS,nDevDataPos, 1,(short *)&nChk );
			VLA_EvntWrite(SMEM_OM_SYS,nDevFlgPos,  1,(short *)&nChk );
			VLA_EvntWrite(SMEM_OM_SYS,nDevBinPos,  8,(short *)&cWK );
		}
		/* 連続モニタ */
		else if ( pDmonConf->nDmonDisp == MONDSP_MON100 ){
			short	nChk = 0;
			VLA_EvntWrite(SMEM_OM_SYS,nDevNamePos, 3,(short *)cWK );
			VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos, 1,(short *)&nChk );
			VLA_EvntWrite(SMEM_OM_SYS,nDevDataPos, 1,(short *)&nChk );
			for( i=0 ; i<pDmonConf->n100MonCnt ; i++ ){
				nWK[i] = 0x07;
			}
			nDevAddrPos = AD_DMMONCLRAD0 + OFF_DMADRNO*nMonNo;
			nDevDataPos = AD_DMMONCLR0   + OFF_DMADRMON*nMonNo;
			WORD	wScrl;
			if( getResolution() == 'Q' ){
				wScrl = DMON_100_STEP_Q;
			} else if( getResolution() == 'X' ){
				wScrl = DMON_100_STEP_X;
			} else {
				wScrl = DMON_100_STEP_S;
			}
			VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos, (pDmonConf->n100MonCnt/wScrl), (short *)nWK );
			VLA_EvntWrite(SMEM_OM_SYS,nDevDataPos, pDmonConf->n100MonCnt ,(short *)nWK );
		}
		/* 故障情報 */
		else if ( pDmonConf->nDmonDisp == MONDSP_ERROR ){ /* MONDSP_ERROR */
			memset( nWK, 0x00, 200 );
			for ( i=0 ; i < CNT_ERRTYPEMAX ; i++ ){
				nDevDataPos = AD_DMERRINFO + OFF_DMERR*i;
				VLA_EvntWrite(SMEM_OM_SYS, nDevDataPos, 15, (short *)nWK );
			}
		}
		/* SwitchBox */
		else if ( pDmonConf->nDmonDisp == MONDSP_SWBOX ){
			SBX_ClrRcvData( pDmonConf );
			SBX_DispMonitorInfo( pDmonConf );
		}
		return	0;
	}

	// ＰＬＣタイプを確認
	if ( pDmonConf->uf_wk->nPlcType <= 0 ){
		return	0;
	}

	/* 設定されたモニタ開始デバイスアドレスを取出す */
	VLA_EvntRead(SMEM_OM_SYS,AD_DMDEVADDR,1,(short *)&wAddrwk);

	/* NS_V11-054 アドレス最大値チェック 2001.06.07 T.Shimizu↓ */
	wMaxAddr = Dm_GetDevMax( pDmonConf->uf_wk,  pDmonConf->nDevType );
	if ( wMaxAddr == 0 ){
		wMaxAddr = 32767;
	}
	if ( wAddrwk > wMaxAddr ){
		return	-1;
	}
	/* NS_V11-054 アドレス最大値チェック 2001.06.07 T.Shimizu↑ */

	// 特定PLC機種の不連続アドレスを丸める処理
	Dm_round_unlinearAddr( pDmonConf->uf_wk->nPlcType, pDmonConf->nDevType, wAddrwk, wMaxAddr, true );

	/* エラーは無いのでデバイス種別とデバイスアドレスを更新する 2002.11.28 */
	pDmonConf->uf_wk->nDevType = pDmonConf->nDevType;	//デバイス種別
	pDmonConf->uf_wk->wMonAdr = wAddrwk;				//デバイスアドレス(画面表示用)

	/* 設定されたデバイス種別/デバイスアドレスを書き込む */
	VLA_EvntWrite(SMEM_OM_SYS, nDevNamePos, 3, (short *)cDmonDevNam[nDevType] );
	VLA_EvntWrite(SMEM_OM_SYS, nDevAddrPos, 1, (short *)&pDmonConf->uf_wk->wMonAdr );

	if( pDmonConf->nDmonDisp == MONDSP_MON100 ){
		// 連続モニタの場合、左列のアドレス番号表示を描画する
		short	i;
		WORD	wScrl;
		if( getResolution() == 'Q' ){
			wScrl = DMON_100_STEP_Q;
		} else if( getResolution() == 'X' ){
			wScrl = DMON_100_STEP_X;
		} else {
			wScrl = DMON_100_STEP_S;
		}

		wAddrwk = pDmonConf->uf_wk->wMonAdr;
		for (i = 1; i < (pDmonConf->n100MonCnt/wScrl); i++) {
			wAddrwk += wScrl;
			VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos+i, 1,(short *)&wAddrwk );
		}
	}

	/* 連続モニタの場合は範囲外を表示しないようにする 2000.09.22 */
	if( pDmonConf->nDmonDisp == MONDSP_MON100 ){
		TRACE1((" Select Dev nMonNo=%d\n", nMonNo));
		pDmonConf->nEntryNo = nMonNo;
		nDoChgCol[nMonNo] = 1;
		Dm_ChgAdrCol( pDmonConf->uf_wk, nMonNo );
	}

	/* 読み込みデータの文字列情報をクリアする 2000.09.22 */
	memset( pDmonConf->uf_wk->bBitData, 0x00, 16 );
	memset( pDmonConf->uf_wk->bFlgData, 0x00, 2 );

	return	1;
}

// **************************************************************************
// 選択状態クリア ***********************************************************
// **************************************************************************
/**
* Dm_ClearHost関数の説明 (通信エラーでホスト情報をクリアする時に使用する)\n
* 選択中のデバイス種別を「なし」にしてデバイス設定処理を呼び出す\n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数(ﾃﾞﾊﾞｲｽﾓﾆﾀ用管理情報)\n
*							（O:pDmonConf->nDevType）\n
*							（I:pDmonConf->uf_DmEntry）\n
*							（I:pDmonConf->uf_DmMon100）\n
*							（I:pDmonConf->uf_DmErrInf）\n
*							（I:pDmonConf->uf_DmSwitchBox）\n
* @param	short			nNo				I:クリアするデータ番号
*
* @return	 0 :０のみ
*
* @see		DMONFUNCOnEvent, Dm_SetPlcType
* @see		Dm_MonEntry, Dm_Mon100, Dm_ErrInfo, Dm_SwitchBox
*/
short		Dm_ClearHost(
		short nNo )					// クリアする行番号
{
	ASSERT(nNo >= 0);

	short			i;
	short			nMax;
	short			nHostID;

	if ( NULL == pDmonConf ){
		return	0;
	}

	/* 設定クリア */
	pDmonConf->nDevType = LDEV_NON;

	/* 画面の最大監視数を設定 */
	switch ( pDmonConf->nDmonDisp ){
	case	MONDSP_ENTRY:		/* 登録モニタ */
		nMax = pDmonConf->nEntMonCnt;
		break;

	case	MONDSP_MON100:		///連続モニタ
		nMax = pDmonConf->n100MonAdr;
		break;

	case	MONDSP_ERROR:		/* 故障情報 */
	case	MONDSP_SWBOX:		/* SwitchBox */
		nMax = 1;
		break;

	default:
		return	0;
	}

	nHostID = pDmonConf->uf_wk->nHostID;

	/* 同一ホストのクリア処理 */
	for( i=0 ; i < nMax ; i++ ){
		// 操作中ホスト情報ポインタを設定(uf_wk)
		if ( false == Dm_selectDmonInfo( i ) ){
			continue;
		}

		/* ホスト情報クリア */
		if ( nHostID == pDmonConf->uf_wk->nHostID ){
			pDmonConf->nEntryNo = i;
			Dm_SelectDev(i);
			/* ホスト選択済みフラグはここでクリアする 2000.12.01 */
			pDmonConf->uf_wk->nFlg=0;
		}
	}

	// ホスト情報クリア時に、uf_wkの値が書き換えられてしまうので
	// 操作中ホスト情報ポインタを設定(uf_wk)しなおす
	Dm_selectDmonInfo( nNo );

	return( 0 );
}

// ==========================================================================
/**
* Dm_MemTermの説明 \n
* デバイスモニタの設定情報用領域の開放を行う関数です。
* @param	なし\n
* @return	なし
* @note 2003.10.23 NSV6:ラン終了処理対応により、新規追加
*/
// ==========================================================================
VOID		Dm_MemTerm()
{
//	FreeMacroData();
//	FreeProjectFileData();
	
	if ( pDmonConf ){
		free(pDmonConf);
		pDmonConf = NULL;
	}
}
