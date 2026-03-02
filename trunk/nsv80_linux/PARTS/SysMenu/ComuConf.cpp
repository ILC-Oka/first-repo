// ============================================================================
// @(h) ComuConf.cpp 		ver 02.00 ( 2001.08.01 清水　剛 )
// @(h) ComuConf.cpp 		ver 01.01 ( 2000.09.04 清水　剛 )
// @(h) ComuConf.cpp 		ver 01.00 ( 1999.11.17 上原　智良 )

// @(s)
// 通信設定画面関数群
// 本ファイルは通信設定画面で使用する
// 関数を集めたものである。
//
// ============================================================================

// 2000.09.04	LocalNetworksの設定処理追加、1:1の通信速度設定修正
//				IPTable読み込み時のバッファサイズを6144(SZ_INI_IPTABLE)に変更
// 2000.09.05	IPアドレスが「0.0.0.0」の場合はNULLを設定する
//				INIファイルの拡張子を[Ini]から[ini]に変更（FGWに対応）
// 2000.09.07	ServiceにETNの設定が無くてもEthernet関連情報を表示するように変更
// 2001.08.01	CLK設定追加
// 2001.11.03	仕様変更:IPアドレス「0.0.0.0」の時は保存でエラーになうように変更
// 2002.12.13	三菱プロコンポート接続対応	*A*
// 2003.04.15	温調、メモリリンク接続対応	*B*
// ============================================================================

//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "runv3commoninclude.h"

#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "ComuConf.h"
#include "apthwchk.h"
#include "AptComDef.h"	/*A*/
#include "host.h"		/*A*/
#include "LancRst.h"	/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */
//#include "winemu.h"		/*NSV5*/
#include "apt2api.h"
#include "ConfigData.h"
#include "CodeUtility.h"
#ifdef NB_V1
#include "NetworkConfigFuncs.h"
#endif

#ifdef NB_V1
#include "CpyStrCmn.h"
#endif

#define SYS_DBG_PRINT  0  ///< エラー情報出力用

#if SYS_DBG_PRINT
#include <LIB/appdbg.h>
#define SCREENSAVER_TRACE appdbg_printf
#define SYS_DBG_TRACE appdbg_printf
#else
#define SYS_DBG_TRACE noFunc
#endif

//#define SYS_DBG_TRACE printf
// ==========================================================================
//	関数宣言
// ==========================================================================
extern int clk_isAttached( void );		// 2002.03.04 From OMRON MMI

// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA	*wincmn;		/* NSV5 */
FGW_INF				sFgwInf = {0};	/* FinsGateway設定情報			*/

// ==========================================================================
/**
* GetProfieComuInf(通信設定読込み処理) \n
*   通信設定のiniファイルから通信設定情報を取得して$TRにセットする\n
*   NSV4:Ethernetコントローラ有無チェック方法変更\n
*   NSV4:ETN.iniからLAN速度設定の取得を行なう
*   NSV6:上位リンク、モデムの設定の取得を行う
*   NSV66:マルチベンダの設定の取得を行う
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	なし
*
* @see		SYSTMENUInit
*/
// ==========================================================================
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/13:三菱用の処理を追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* *B*	 :		: OSK 山本	  :03/04/16:温調、メモリリンクの処理を追加		*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV6	 :		: 清水		  :04/03/17: モデム処理を追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV7	 :		: 清水		  :05/03/03: IPｱﾄﾞﾚｽﾃｰﾌﾞﾙの読み出し処理追加		*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 中田		  :06/02/15: マルチベンダ処理を追加				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 石井		  :06/05/11:新温調ユニット処理を追加			*/
/****************************************************************************/
void	GetProfieComuInf(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR			szIniFile[_MAX_PATH] = {0};
	short			nNum		= 0;
	char			*pBuf		= NULL;
	short			i			= 0;
	short			nPort		= 0;
	u_int16			rslt		= 0;
	long			lret		= 0;
	char			cData[128]	= {0};
	char			cLocal[32]	= {0};
	BYTE			cMacAdr[8]	= {0};
	const BYTE cMacMin[]	= { 0x00, 0x00, 0x0A, 0x31, 0x00, 0x00, 0x00, 0x3B };
	const BYTE cMacMax[]	= { 0x00, 0x00, 0x0A, 0x31, 0xFF, 0xFF, 0x02, 0x39 };
	long			lSp = 0;
	u_int8			bLANType	= 0;		/* Ethernetﾎﾟｰﾄ有無 */
	short			nCont		= 0;			/* ﾊﾞｰｺｰﾄﾞ連続入力設定 */
	long			nModemSP	= 0;		/* MODEM速度 */
	char			cEtn[16]	= {0};		/* NSJ Etnernet Unit ID */
	//NSv3: addition of VNC and FTP password
	short   vnc_mon_passwd[22] = {0};
	short   vnc_ope_passwd[22] = {0};
	short   num_of_client = 0;
	short   ftp_passwd[22] = {0};

	/* NSV5:pprgGlobal取得 */
	if( pPnlData == NULL ){
		return;
	}
	
	const PPANEL_RUN_GLOBAL pprgGlobal = pPnlData->getprgGlobal();

	pBuf = ( char * )calloc( 1, 1024 );
	if ( pBuf == NULL ) return;

	// 2006.05.11	[NSV660]新温調ユニット対応
	const WORD wVersion = IPSSGetProjectVersion( pvPnlHndl );

	/* System.iniファイルから共通項目読み込み */
	for ( i = 0 ; i < CMU_CNF_NUM+1 ; i++) {
		GetIniFileData( pvPnlHndl, NULL, CmuCnf[i], cData );
	}
	/* NSV6:タイムアウト、リトライ回数、自動復帰を取得 */
	VLA_EvntRead( SMEM_OM_SYS, CmuCnf[1].lAddr, 1, (PSHORT)&sFgwInf.nTimeOut );
	VLA_EvntRead( SMEM_OM_SYS, CmuCnf[2].lAddr, 1, (PSHORT)&sFgwInf.nRetryCnt );
	VLA_EvntRead( SMEM_OM_SYS, CmuCnf[3].lAddr, 1, (PSHORT)&sFgwInf.nAutoRevert );

	/* FgwAPT.iniからFinsGateway通信サービス情報を取得する */
	GetIniData( CmuIni[0], pBuf );
	sFgwInf.nSerialA = GetSerialA( pBuf );
	sFgwInf.nSerialB = GetSerialB( pBuf );
	sFgwInf.nEtn     = GetEthernet( pBuf );
	sFgwInf.nEtherNetIP = GetEtherNetIP( pBuf );
	sFgwInf.nClk     = GetClk( pBuf );
	TRACE1(("Service : SerialA=%d, SerialB=%d, Etn=%d\n",
			sFgwInf.nSerialA, sFgwInf.nSerialB, sFgwInf.nEtn));

	/*=========================================*/
	/*= シリアルポートＡ                      =*/
	/*=========================================*/
	/* HLK Speed */
	GetIniData( CmuIni[1], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	sFgwInf.nHlk0_Sp = atoi( cData );
	sFgwInf.nHlk0_Sp /= 100;

	/* NTLK Speed */
	GetIniData( CmuIni[2], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	lSp = atol( cData );
	if ( lSp == 115200 ) sFgwInf.nNtlk0_Sp = 1;
	else				 sFgwInf.nNtlk0_Sp = 0;

	/* NTLK TYPE  (1:1 or 1:N) */
	GetIniData( CmuIni[3], pBuf );
	GetCsvDat( pBuf, cData, 4, 0 );
	sFgwInf.nNtlk0_No = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	if ((sFgwInf.nSerialA == PRT_NTLK1) && (cData[2] == 'N')) {		/*A*/
		sFgwInf.nSerialA = PRT_NTLKN;								/*A*/
	}

	/* BarCode */
	GetIniData( CmuIni[4], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	sFgwInf.nBar0_Sp = atoi( cData );
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.nBar0_Dat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.nBar0_Stop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.nBar0_Prty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.nBar0_Prty = 1;
	else                        sFgwInf.nBar0_Prty = 0;

	/* NSV6:Modem */
	GetIniData( CmuIni[35], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	nModemSP = atoi( cData );
	sFgwInf.nModem0_Sp = nModemSP / 100;
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.nModem0_Dat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.nModem0_Stop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.nModem0_Prty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.nModem0_Prty = 1;
	else                        sFgwInf.nModem0_Prty = 0;

	/* イベントメモリへ書き出し */
	nPort = sFgwInf.nSerialA;										/*A*/
	VLA_EvntWrite( SMEM_OM_SYS, AD_PORTA, 1, (PSHORT)&nPort );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AUP_SP, 1, (PSHORT)&sFgwInf.nHlk0_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ANT1N_SP, 1, (PSHORT)&sFgwInf.nNtlk0_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ANT1N_NO, 1, (PSHORT)&sFgwInf.nNtlk0_No );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ABAR_SP, 1, (PSHORT)&sFgwInf.nBar0_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ABAR_DAT, 1, (PSHORT)&sFgwInf.nBar0_Dat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ABAR_STOP, 1, (PSHORT)&sFgwInf.nBar0_Stop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ABAR_PARITY, 1, (PSHORT)&sFgwInf.nBar0_Prty );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMODEM_SP, 1, (PSHORT)&sFgwInf.nModem0_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMODEM_DAT, 1, (PSHORT)&sFgwInf.nModem0_Dat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMODEM_STOP, 1, (PSHORT)&sFgwInf.nModem0_Stop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMODEM_PARITY, 1, (PSHORT)&sFgwInf.nModem0_Prty );


	/*=========================================*/
	/*= シリアルポートＢ                      =*/
	/*=========================================*/
	/* HLK Speed */
	GetIniData( CmuIni[5], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	sFgwInf.nHlk1_Sp = atoi( cData );
	sFgwInf.nHlk1_Sp /= 100;

	/* NTLK Speed */
	GetIniData( CmuIni[6], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	lSp = atol( cData );
	if ( lSp == 115200 ) sFgwInf.nNtlk1_Sp = 1;
	else				 sFgwInf.nNtlk1_Sp = 0;

	/* NTLK TYPE  (1:1 or 1:N) */
	GetIniData( CmuIni[7], pBuf );
	GetCsvDat( pBuf, cData, 4, 0 );
	sFgwInf.nNtlk1_No = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	if ((sFgwInf.nSerialB == PRT_NTLK1) && (cData[2] == 'N')) {
		sFgwInf.nSerialB = PRT_NTLKN;
	}

	/* BarCode */
	GetIniData( CmuIni[8], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	sFgwInf.nBar1_Sp = atoi( cData );
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.nBar1_Dat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.nBar1_Stop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.nBar1_Prty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.nBar1_Prty = 1;
	else                        sFgwInf.nBar1_Prty = 0;

	/* NSV6:Modem */
	GetIniData( CmuIni[36], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	nModemSP = atoi( cData );
	sFgwInf.nModem1_Sp = nModemSP / 100;
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.nModem1_Dat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.nModem1_Stop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.nModem1_Prty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.nModem1_Prty = 1;
	else                        sFgwInf.nModem1_Prty = 0;

	/* イベントメモリへ書き出し */
	nPort = sFgwInf.nSerialB;										/*A*/
	VLA_EvntWrite( SMEM_OM_SYS, AD_PORTB, 1, (PSHORT)&nPort );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BUP_SP, 1, (PSHORT)&sFgwInf.nHlk1_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BNT1N_SP, 1, (PSHORT)&sFgwInf.nNtlk1_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BNT1N_NO, 1, (PSHORT)&sFgwInf.nNtlk1_No );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BBAR_SP, 1, (PSHORT)&sFgwInf.nBar1_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BBAR_DAT, 1, (PSHORT)&sFgwInf.nBar1_Dat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BBAR_STOP, 1, (PSHORT)&sFgwInf.nBar1_Stop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BBAR_PARITY, 1, (PSHORT)&sFgwInf.nBar1_Prty );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMODEM_SP, 1, (PSHORT)&sFgwInf.nModem1_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMODEM_DAT, 1, (PSHORT)&sFgwInf.nModem1_Dat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMODEM_STOP, 1, (PSHORT)&sFgwInf.nModem1_Stop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMODEM_PARITY, 1, (PSHORT)&sFgwInf.nModem1_Prty );

	/* NSV5:NS5の場合のみPLCボード設定を取得する */
	if( wincmn->getcResolution() == 'Q' ){
		GetIniData( CmuIni[34], pBuf );
		sFgwInf.nPLCboard = atoi( pBuf );
		if( sFgwInf.nPLCboard != 1 ){
			sFgwInf.nPLCboard = 0;
		}
		VLA_EvntWrite( SMEM_OM_SYS, AD_PLCBOARD, 1, (PSHORT)&sFgwInf.nPLCboard );
	}

	// 三菱プロコンポートの設定を取得	*A*
	miGetProfieComuInf(pvPnlHndl);

	// 温調接続の設定を取得				*B*
// 2006.05.11	[NSV660]新温調ユニット対応
	if(wVersion >= 0x660){
		// Ver6.6以降は新温調ユニットの設定を取得
		cwGetProfieComuInf(pvPnlHndl);
	}else{
		// Ver6.5以前は旧温調ユニットの設定を取得
		thGetProfieComuInf(pvPnlHndl);
	}

	// メモリリンク設定を取得			*B*
	memGetProfieComuInf(pvPnlHndl);

	// [NSV660]マルチベンダ設定を取得
	mltGetProfieComuInf(pvPnlHndl);

	/*=========================================*/
	/*= NSV5:バーコード連続入力設定           =*/
	/*=========================================*/
	nCont = (short)PNLGetBarcodeInputMode( pprgGlobal->getrunwindow() );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BAR_CONTINU, 1, (PSHORT)&nCont );

	/*=========================================*/
	/*= イーサネット                          =*/
	/*=========================================*/
	/* ServiceにETNの設定が無くてもETN関連の設定情報は表示する 2000.09.07*/
	/* Ver4 APTモデルチェック（EtherNet有無）を関数で行なう  　2003.01.06 */
	bLANType = getLANcinfo();
	if(bLANType != 1){
 		sFgwInf.nEtn = 0;	/* XX00 Ethernet無しモデル */
	}
	GetIniData( CmuIni[38], pBuf );		/* NSV7:Ethernet Unit ID 取得 */
	strcpy( cEtn, pBuf );
	GetIniData( CmuIni[9], pBuf );
	/* ETNの設定読み込み時不具合修正 2000.09.07 */
	sFgwInf.nNet = 0;
	for( i=0 ; i<MAX_LOCALNETWORKS ; i++ ){
		lret = GetFgwDat( pBuf, cLocal, i+1, 0 );
		if ( lret <= 0 ) break;
		lret = GetCsvDat( cLocal, cData, 2, 0 );
		if ( lret <= 0 ) break;
		lret = strcmp( cData, cEtn );	/* 17(NS)or229(NSJ)がEthernet */
		if ( lret == 0 ){
			GetCsvDat( cLocal, cData, 1, 0 );
			sFgwInf.nNet = atoi( cData );
			break;
		}
	}

	/* Node番号設定 */
	GetIniData( CmuIni[10], pBuf );
	sFgwInf.nNode = atoi( pBuf );
	/* IPアドレス設定 */
	GetIniData( CmuIni[12], pBuf );
	ChgIP_Str2Num( pBuf, sFgwInf.nIP );
	GetIniData( CmuIni[13], pBuf );
	ChgIP_Str2Num( pBuf, sFgwInf.nSub );
	GetIniData( CmuIni[14], pBuf );
	ChgIP_Str2Num( pBuf, sFgwInf.nGW );

	memset( cData, 0x00, 6 );
#ifndef _LINUX
	hw_ck_mac( ZHW_MAC_READ, (MACAddress *)&cMacAdr[0], &rslt,
			   (MACAddress *)cMacMin, (MACAddress *)cMacMax );
	/* APT20-440 charをBYTEに変更 2002.03.08 T.Shimizu */
	sprintf( sFgwInf.cMac, "%02X%02X%02X%02X%02X%02X\0",
			 cMacAdr[0], cMacAdr[1], cMacAdr[2], cMacAdr[3], cMacAdr[4], cMacAdr[5] );
#else
	FILE *fp = fopen("/sys/class/net/eth0/address", "r");			//[NSV3 Porting]: to retrieve MAC address
	if(fp){
		char ch;
		int i =0 ;
		do{
			ch = fgetc(fp);
			if(ch != ':'){
				sFgwInf.cMac[i++] = ch;
			}
		}while(!feof(fp));
		sFgwInf.cMac[i] = '\0';
		fclose(fp);
	}																///
#endif
	/* Ver4 LAN速度設定 */
	GetIniData( CmuIni[21], pBuf );
	sFgwInf.nSpeed = atoi( pBuf );


	/* NSV5:FTP有効／無効 */
	ftpflag( 0, &sFgwInf.nFTP );

	//NSv3: addition of VNC and FTP password
	
	GetIniData( CmuIni[68], pBuf );
	ChgPsw_Str2Num( pBuf, vnc_mon_passwd );
	GetIniData( CmuIni[69], pBuf );
	ChgPsw_Str2Num( pBuf, vnc_ope_passwd );
	GetIniData( CmuIni[70], pBuf );
	num_of_client = atoi( pBuf );
	GetIniData( CmuIni[71], pBuf );
	ChgPsw_Str2Num( pBuf, ftp_passwd );

	if( sFgwInf.nFTP != 1 ){		/* 1以外の時は0に設定する */
		sFgwInf.nFTP = 0;
	}

	TRACE1(("MAC_ADDR : %s\n", sFgwInf.cMac));
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN, 1, (PSHORT)&sFgwInf.nEtn );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_NET, 1, (PSHORT)&sFgwInf.nNet );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_NODE, 1, (PSHORT)&sFgwInf.nNode );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_IP1, 4, (PSHORT)sFgwInf.nIP );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_SUB1, 4, (PSHORT)sFgwInf.nSub );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_GW1, 4, (PSHORT)sFgwInf.nGW );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_MAC, 6, (PSHORT)sFgwInf.cMac );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_SPEED, 1, (PSHORT)&sFgwInf.nSpeed );
	VLA_EvntWrite( SMEM_OM_SYS, AD_ETN_FTP, 1, (PSHORT)&sFgwInf.nFTP );
	//NSv3: addition of VNC and FTP password
	VLA_EvntWrite( SMEM_OM_SYS, AD_FTP_PSW, 20, (PSHORT)&ftp_passwd);
	VLA_EvntWrite( SMEM_OM_SYS, AD_VNC_MON, 20, (PSHORT)&vnc_mon_passwd);
	VLA_EvntWrite( SMEM_OM_SYS, AD_VNC_OPE, 20, (PSHORT)&vnc_ope_passwd);
	VLA_EvntWrite( SMEM_OM_SYS, AD_VNC_CLIENTS, 1, (PSHORT)&num_of_client);

	/* NSV7:Eternetありの場合はIPｱﾄﾞﾚｽﾃｰﾌﾞﾙを読み出す */
	ReadIpTable( pvPnlHndl, CmuIni[15] );

	/*=========================================*/
	/*= Controler Link 2001.08.01             =*/
	/*=========================================*/
	/* APT20-012 CLKボード有無チェック追加 2002.03.04 T.Shimizu */
	if ( clk_isAttached()!=1 ){
		sFgwInf.nClk = 0;
	}
	sFgwInf.nClkNet = 0;
	/* LocalNetworksを取得しCLKのNetwork番号を取得 */
	GetIniData( CmuIni[9], pBuf );
	for( i=0 ; i<MAX_LOCALNETWORKS ; i++ ){
		lret = GetFgwDat( pBuf, cLocal, i+1, 0 );
		if ( lret <= 0 ) break;
		lret = GetCsvDat( cLocal, cData, 2, 0 );
		if ( lret <= 0 ) break;
		lret = strcmp( cData, "18" );	/* 18がCLK? ->MMIにて決定する */
		if ( lret == 0 ){
			GetCsvDat( cLocal, cData, 1, 0 );
			sFgwInf.nClkNet = atoi( cData );
			break;
		}
	}

	/* CLK情報設定 */
	GetIniData( CmuIni[19], pBuf );
	sFgwInf.nClkNode = atoi( pBuf );
	GetIniData( CmuIni[20], pBuf );
	sFgwInf.nClkSp = atoi( pBuf );
	GetIniFileData( pvPnlHndl, NULL, CmuCnf[7], cData );
	GetIniFileData( pvPnlHndl, NULL, CmuCnf[8], cData );

	VLA_EvntWrite( SMEM_OM_SYS, AD_CLK, 1, (PSHORT)&sFgwInf.nClk );
	VLA_EvntWrite( SMEM_OM_SYS, AD_CLK_NET, 1, (PSHORT)&sFgwInf.nClkNet );
	VLA_EvntWrite( SMEM_OM_SYS, AD_CLK_NODE, 1, (PSHORT)&sFgwInf.nClkNode );
	VLA_EvntWrite( SMEM_OM_SYS, AD_CLK_SP, 1, (PSHORT)&sFgwInf.nClkSp );

	/* 終了 */
	NS_MEM_FREE( pBuf );
}


// ==========================================================================
/**
* SetProfieComuInf(通信設定保存処理) \n
*   通信設定画面で設定された各種データをiniファイルに書き込む\n
*   書込み後にリセットの確認を行なうメッセージを表示する\n
*   NSV4:ETN.iniへLAN速度設定の書込みを行なう
*   NSV4:リセット実行を関数で行なうように変更する
*   NSV6:上位リンク、モデムの設定の書込みを行う
*   NSV66:マルチベンダの設定の書込みを行う
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	なし
*
* @see		SYSTMENUOffEvent
*/
// ==========================================================================
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/13:三菱用の処理を追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* *B*	 :		: OSK 山本	  :03/04/16:温調、メモリリンクの処理を追加		*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV6	 :		: 清水		  :04/03/17: モデム処理を追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV7	 :		: 清水		  :05/03/03: IPｱﾄﾞﾚｽﾃｰﾌﾞﾙの書込み処理追加		*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 中田		  :06/02/15: マルチベンダ処理を追加				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 石井		  :06/05/11: 新温調ユニット処理を追加			*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 石井		  :06/06/23: 三菱計算機リンク処理を追加			*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV67 :		: 中田		  :06/08/24: YASKAWA MemobusRTU対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV672:		: 中田		  :07/04/16: ﾎｽﾄ情報更新処理対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV700:		: 佐藤		  :07/06/20: XtraDrive対応						*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV70D:		: 佐藤		  :07/08/07:三菱Qシリーズ（MCプロトコル）追加	*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV800 :		: 佐藤		  :07/09/27: Rockwell DF1対応					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV700:		: TCS若森	  :08/04/21:横河FA-M3対応						*/
/****************************************************************************/

void	SetProfieComuInf(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nNum = 0;
	TCHAR			szBuf[STRING_MAX] = {0};
	TCHAR			szErrorBuf[STRING_MAX] = {0}; //NSV3 : array to store error msg
	TCHAR			szTit[32]={0};
	int				nSts = 0;
	char			cData[128]={0};
	char			cWk[32]={0};
	char			cSerialA[16]={0};
	char			cSerialB[16]={0};
	char			cEtn[16]={0};
	char			cEtnIP[16]={0};
	char			cClk[16]={0};			// CLK追加 2001.08.01
	char			cParity = 0;
	short			nFlg = 0;
	short			nFrame = 0;
	short			nPort = 0;
	char			*pBuf = NULL;
	short			i = 0;
	long			lSp = 0;
	long			lret=0;
	short 			nRet = 0;
	short			nNSJ=0;				// NSJ (0=NSJではない, 1=NSJ)
	//NSv3: addition of VNC and FTP password
	short   vnc_mon_passwd[22] = {0};
	short   vnc_ope_passwd[22] = {0};
	short   num_of_client = 0;
	short   ftp_passwd[22] = {0};

	// ホストのPLCタイプとプロトコルをチェックする	*A*
	nRet = CheckSerialPortProtocol(pvPnlHndl, (unsigned char)CP_ALL);
	if (nRet) {
		return;
	}

	/* 書き込み前には確認メッセージを表示する 2001.06.18 T.Shimizu↓ */
	LoadString( 0, IDS_WRITE_YESNO, szBuf, sizeof(szBuf) );
	LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
	nRet = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION );
	/* APT20-338 MessageBox戻り値の判断をIDYESに変更 2002.02.20 T.Shimizu */
	if ( nRet != IDYES ) return;
	/* 書き込み前には確認メッセージを表示する 2001.06.18 T.Shimizu↑ */

	/* todo 1. [NSV672] ホスト設定変更箇所更新 */
	if( SettingHostInfo_Write() != SELECTHOST_SUCCESS ) {
		LoadString( 0, IDS_MSG_NET_NODE_ERR, szBuf, sizeof(szBuf) );
		LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		nRet = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONQUESTION );
		return;
	}


	pBuf = ( char * )calloc( 1, 1024 );
	if ( pBuf == NULL ) return;

	/* APT01-160 仕様変更 IPアドレスが「0.0.0.0」の時はエラーとする 2001.11.3 T.Shimizu↓ */
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN, 1, (PSHORT)&nPort );
	if ( nPort == 1 ){	// Ethernet使用時のみとする
		VLA_EvntRead( SMEM_OM_SYS, AD_ETN_IP1, 4, (PSHORT)sFgwInf.nIP );
		if( ChgIP_Num2Str(pBuf, sFgwInf.nIP) == 0 ){
			LoadString( 0, IDS_IPADR_ERROR, szBuf, sizeof(szBuf) );
			LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONERROR );
			NS_MEM_FREE ( pBuf );
			return;
		}
	}
	/* APT01-160 仕様変更 IPアドレスが「0.0.0.0」の時はエラーとする 2001.11.3 T.Shimizu↑ */

	/* System.iniファイルへ共通項目書き出し */
	for ( i = 0 ; i < CMU_CNF_NUM ; i++) {
		SetIniFileData( pvPnlHndl, NULL, CmuCnf[i], pBuf );
	}

	/* FgwNtlk.iniファイルへタイムアウト情報書き出し 2000.11.08 */
	for ( i = CMU_NTLK_TIME_STR ; i <= CMU_NTLK_TIME_END ; i++) {
		SetIniFileData( pvPnlHndl, NULL, CmuCnf[i], pBuf );
	}

	VLA_EvntRead( SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nFrame );

	/* NSV6:バージョン番号取得 */
	const WORD wVersion = IPSSGetProjectVersion( pvPnlHndl );

	/*=========================================*/
	/*= シリアルポートＡ                      =*/
	/*=========================================*/
	/* イベントメモリ読み出し */
	VLA_EvntRead( SMEM_OM_SYS, AD_PORTA, 1, (PSHORT)&nPort );

	/* NSV6:HostTable.iniの書込み */
	if( (wVersion >= 0x0600) && (sFgwInf.nSerialA != nPort) ){
		SetSerialInfo( pvPnlHndl, 2, nPort, pBuf );
	}
	sFgwInf.nSerialA = nPort;
    TRACE1(("SerialA Type : %d\n", sFgwInf.nSerialA));

	VLA_EvntRead( SMEM_OM_SYS, AD_AUP_SP, 1, (PSHORT)&sFgwInf.nHlk0_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_ANT1N_SP, 1, (PSHORT)&sFgwInf.nNtlk0_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_ANT1N_NO, 1, (PSHORT)&sFgwInf.nNtlk0_No );
	VLA_EvntRead( SMEM_OM_SYS, AD_ABAR_SP, 1, (PSHORT)&sFgwInf.nBar0_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_ABAR_DAT, 1, (PSHORT)&sFgwInf.nBar0_Dat );
	VLA_EvntRead( SMEM_OM_SYS, AD_ABAR_STOP, 1, (PSHORT)&sFgwInf.nBar0_Stop );
	VLA_EvntRead( SMEM_OM_SYS, AD_ABAR_PARITY, 1, (PSHORT)&sFgwInf.nBar0_Prty );
	VLA_EvntRead( SMEM_OM_SYS, AD_AMODEM_SP, 1, (PSHORT)&sFgwInf.nModem0_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_AMODEM_DAT, 1, (PSHORT)&sFgwInf.nModem0_Dat );
	VLA_EvntRead( SMEM_OM_SYS, AD_AMODEM_STOP, 1, (PSHORT)&sFgwInf.nModem0_Stop );
	VLA_EvntRead( SMEM_OM_SYS, AD_AMODEM_PARITY, 1, (PSHORT)&sFgwInf.nModem0_Prty );

	if (sFgwInf.nSerialA == PRT_HLK) {	/* A:上位ﾘﾝｸ *//*A*/
		sprintf( pBuf, "%d,7,2,E", sFgwInf.nHlk0_Sp*100 );
		SetIniData( CmuIni[1], pBuf );
	}
	else if (sFgwInf.nSerialA == PRT_NTLK1) {	/* A:NT Link 1:1 *//*A*/
		/* 1:1の時に通信設定がかわらない件修正 2000.09.04 */
		lSp = 19200;
		sprintf( pBuf, "%ld,8,1,O", lSp );
		SetIniData( CmuIni[2], pBuf );
		GetIniData( CmuIni[3], pBuf );
		strcpy( cData, "1:1" );
		ChgCsvDat( pBuf, cData, 3 );
		strcpy( cData, "0" );
		ChgCsvDat( pBuf, cData, 4 );
		SetIniData( CmuIni[3], pBuf );
	}
	else if (sFgwInf.nSerialA == PRT_NTLKN) {	/* A:NT Link 1:N *//*A*/
		if ( sFgwInf.nNtlk0_Sp == 1 ) lSp = 115200;
		else						  lSp = 38400;
		sprintf( pBuf, "%ld,8,1,O", lSp );
		SetIniData( CmuIni[2], pBuf );
		GetIniData( CmuIni[3], pBuf );
		strcpy( cData, "1:N" );
		ChgCsvDat( pBuf, cData, 3 );
		sprintf( cData, "%d", sFgwInf.nNtlk0_No );
		ChgCsvDat( pBuf, cData, 4 );
		SetIniData( CmuIni[3], pBuf );
	}
	// 三菱プロコンポートの設定を保存	*A*
	else if (sFgwInf.nSerialA == PRT_MPRO) {
		miSetProfieComuInf(pvPnlHndl, 0);
	}
	// 温調の設定を保存					*B*
	else if (sFgwInf.nSerialA == PRT_THERMO) {
		thSetProfieComuInf(pvPnlHndl, 0);
	}
	// メモリリンクの設定を保存			*B*
	else if (sFgwInf.nSerialA == PRT_MEMLINK) {
		memSetProfieComuInf(pvPnlHndl, 0);
	}
	else if (sFgwInf.nSerialA == PRT_BCR) {	/* A:ﾊﾞｰｺｰﾄﾞ *//*A*/
		if      ( sFgwInf.nBar0_Prty == 1 ) cParity = 'E';
		else if ( sFgwInf.nBar0_Prty == 2 ) cParity = 'O';
		else                                cParity = 'N';
		sprintf( cData, "%d,%d,%d,%C",
				sFgwInf.nBar0_Sp, sFgwInf.nBar0_Dat, sFgwInf.nBar0_Stop, cParity );
		SetIniData( CmuIni[4], cData );
		SetIniFileData( pvPnlHndl, NULL, CmuCnf[4], pBuf );
	}
	else if (sFgwInf.nSerialA == PRT_HSVM) {	/* NSV6:MODEM */
		if      ( sFgwInf.nModem0_Prty == 1 ) cParity = 'E';
		else if ( sFgwInf.nModem0_Prty == 2 ) cParity = 'O';
		else                                  cParity = 'N';
		sprintf( cData, "%d,%d,%d,%C",
				sFgwInf.nModem0_Sp*100, sFgwInf.nModem0_Dat, sFgwInf.nModem0_Stop, cParity );
		SetIniData( CmuIni[35], cData );
	}
	// [NSV660]マルチベンダの設定を保存
	// 2006.06.23	[NSV660]計算機リンク対応
	// 2006.08.24	[NSV670]YASKAWA Memobus RTU対応
	// 2007.06.20	[NSV700]XtraDrive対応
	// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）対応
	// 2007.09.27	[NSV800]Rockwell DF1対応
	// 2008.04.21	[NSV700]横河FA-M3対応
	else if ( IS_USE_MLTSETPROF( sFgwInf.nSerialA ) ){
		SYS_DBG_TRACE("SetProfieComuInf sFgwInf.nSerialA=%d\n",sFgwInf.nSerialA);
		mltSetProfieComuInf(pvPnlHndl, 0);

	// 2006.05.11	[NSV660]新温調ユニット対応
	}else if(sFgwInf.nSerialA == PRT_CWAYF){
		cwSetProfieComuInf(pvPnlHndl, 0);

	}

	/*=========================================*/
	/*= シリアルポートＢ                      =*/
	/*=========================================*/
	/* イベントメモリ読み出し */
	VLA_EvntRead( SMEM_OM_SYS, AD_PORTB, 1, (PSHORT)&nPort );

	/* NSV6:HostTable.iniの書込み */
	if( (wVersion >= 0x0600) && (sFgwInf.nSerialB != nPort) ){
		SetSerialInfo( pvPnlHndl, 3, nPort, pBuf );
	}
	sFgwInf.nSerialB = nPort;
    TRACE1(("SerialB Type : %d\n", sFgwInf.nSerialB));

	VLA_EvntRead( SMEM_OM_SYS, AD_BUP_SP, 1, (PSHORT)&sFgwInf.nHlk1_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_BNT1N_SP, 1, (PSHORT)&sFgwInf.nNtlk1_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_BNT1N_NO, 1, (PSHORT)&sFgwInf.nNtlk1_No );
	VLA_EvntRead( SMEM_OM_SYS, AD_BBAR_SP, 1, (PSHORT)&sFgwInf.nBar1_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_BBAR_DAT, 1, (PSHORT)&sFgwInf.nBar1_Dat );
	VLA_EvntRead( SMEM_OM_SYS, AD_BBAR_STOP, 1, (PSHORT)&sFgwInf.nBar1_Stop );
	VLA_EvntRead( SMEM_OM_SYS, AD_BBAR_PARITY, 1, (PSHORT)&sFgwInf.nBar1_Prty );
	VLA_EvntRead( SMEM_OM_SYS, AD_BMODEM_SP, 1, (PSHORT)&sFgwInf.nModem1_Sp );
	VLA_EvntRead( SMEM_OM_SYS, AD_BMODEM_DAT, 1, (PSHORT)&sFgwInf.nModem1_Dat );
	VLA_EvntRead( SMEM_OM_SYS, AD_BMODEM_STOP, 1, (PSHORT)&sFgwInf.nModem1_Stop );
	VLA_EvntRead( SMEM_OM_SYS, AD_BMODEM_PARITY, 1, (PSHORT)&sFgwInf.nModem1_Prty );

	/* NSV5:NS5の場合のみPLCボード設定を保存する */
	if( wincmn->getcResolution() == 'Q' ){
		VLA_EvntRead( SMEM_OM_SYS, AD_PLCBOARD, 1, (PSHORT)&sFgwInf.nPLCboard );
		sprintf( pBuf, "%d", sFgwInf.nPLCboard );
		SetIniData( CmuIni[34], pBuf );
	}

	if (sFgwInf.nSerialB == PRT_HLK) {	/* B:上位ﾘﾝｸ *//*A*/
		sprintf( pBuf, "%d,7,2,E", sFgwInf.nHlk1_Sp*100 );
		SetIniData( CmuIni[5], pBuf );
	}
	else if (sFgwInf.nSerialB == PRT_NTLK1) {	/* B:NT Link 1:1 *//*A*/
		/* 1:1の時に通信設定がかわらない件修正 2000.09.04 */
		lSp = 19200;
		sprintf( pBuf, "%ld,8,1,O", lSp );
		SetIniData( CmuIni[6], pBuf );
		GetIniData( CmuIni[7], pBuf );
		strcpy( cData, "1:1" );
		ChgCsvDat( pBuf, cData, 3 );
		strcpy( cData, "0" );
		ChgCsvDat( pBuf, cData, 4 );
		SetIniData( CmuIni[7], pBuf );
	}
	else if (sFgwInf.nSerialB == PRT_NTLKN) {	/* B:NT Link 1:N *//*A*/
		if ( sFgwInf.nNtlk1_Sp == 1 ) lSp = 115200;
		else						  lSp = 38400;
		sprintf( pBuf, "%ld,8,1,O", lSp );
		SetIniData( CmuIni[6], pBuf );
		GetIniData( CmuIni[7], pBuf );
		strcpy( cData, "1:N" );
		ChgCsvDat( pBuf, cData, 3 );
		sprintf( cData, "%d", sFgwInf.nNtlk1_No );
		ChgCsvDat( pBuf, cData, 4 );
		SetIniData( CmuIni[7], pBuf );
	}
	// 三菱プロコンポートの設定を保存	*A*
	else if (sFgwInf.nSerialB == PRT_MPRO) {
		miSetProfieComuInf(pvPnlHndl, 1);
	}
	// 温調の設定を保存					*B*
	else if (sFgwInf.nSerialB == PRT_THERMO) {
		thSetProfieComuInf(pvPnlHndl, 1);
	}
	// メモリリンクの設定を保存			*B*
	else if (sFgwInf.nSerialB == PRT_MEMLINK) {
		memSetProfieComuInf(pvPnlHndl, 1);
	}
	else if (sFgwInf.nSerialB == PRT_BCR) {	/* B:ﾊﾞｰｺｰﾄﾞ *//*A*/
		if      ( sFgwInf.nBar1_Prty == 1 ) cParity = 'E';
		else if ( sFgwInf.nBar1_Prty == 2 ) cParity = 'O';
		else                                cParity = 'N';
		sprintf( cData, "%d,%d,%d,%C",
				sFgwInf.nBar1_Sp, sFgwInf.nBar1_Dat, sFgwInf.nBar1_Stop, cParity );
		SetIniData( CmuIni[8], cData );
		SetIniFileData( pvPnlHndl, NULL, CmuCnf[4], pBuf );
	}
	else if (sFgwInf.nSerialB == PRT_HSVM) {	/* NSV6:MODEM */
		if      ( sFgwInf.nModem1_Prty == 1 ) cParity = 'E';
		else if ( sFgwInf.nModem1_Prty == 2 ) cParity = 'O';
		else                                  cParity = 'N';
		sprintf( cData, "%d,%d,%d,%C",
				sFgwInf.nModem1_Sp*100, sFgwInf.nModem1_Dat, sFgwInf.nModem1_Stop, cParity );
		SetIniData( CmuIni[36], cData );
	}
	// [NSV660]マルチベンダの設定を保存
	// 2006.06.23	[NSV660]計算機リンク対応
	// 2006.08.24	[NSV670]YASKAWA Memobus RTU対応
	// 2007.06.20	[NSV700]XtraDrive対応 
	// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）対応
	// 2007.09.27	[NSV800]Rockwell DF1対応
	// 2008.04.21	[NSV700]横河FA-M3対応
	else if ( IS_USE_MLTSETPROF( sFgwInf.nSerialB ) ){
		SYS_DBG_TRACE("SetProfieComuInf sFgwInf.nSerialB=%d\n",sFgwInf.nSerialB);
		mltSetProfieComuInf(pvPnlHndl, 1);

	// 2006.05.11	[NSV660]新温調ユニット対応
	}else if(sFgwInf.nSerialB == PRT_CWAYF){
		cwSetProfieComuInf(pvPnlHndl, 1);

	}

	/*=========================================*/
	/*= イーサネット                          =*/
	/*=========================================*/
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN, 1, (PSHORT)&nPort );
	sFgwInf.nEtn = nPort;
    TRACE1(("Ethernet Type : %d\n", sFgwInf.nEtn));
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN_NET,  1, (PSHORT)&sFgwInf.nNet );
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN_NODE, 1, (PSHORT)&sFgwInf.nNode );
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN_IP1,  4, (PSHORT)sFgwInf.nIP );
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN_SUB1, 4, (PSHORT)sFgwInf.nSub );
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN_GW1,  4, (PSHORT)sFgwInf.nGW );
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN_SPEED,1, (PSHORT)&sFgwInf.nSpeed );
	VLA_EvntRead( SMEM_OM_SYS, AD_ETN_FTP,  1, (PSHORT)&sFgwInf.nFTP );
	//NSv3: addition of VNC and FTP password
	VLA_EvntRead( SMEM_OM_SYS, AD_FTP_PSW, 20, (PSHORT)&ftp_passwd);
	VLA_EvntRead( SMEM_OM_SYS, AD_VNC_MON, 20, (PSHORT)&vnc_mon_passwd);
	VLA_EvntRead( SMEM_OM_SYS, AD_VNC_OPE, 20, (PSHORT)&vnc_ope_passwd);
	VLA_EvntRead( SMEM_OM_SYS, AD_VNC_CLIENTS, 1, (PSHORT)&num_of_client);
	if ( sFgwInf.nEtn == 1 ){
		sprintf( pBuf, "%d", sFgwInf.nNode );
		SetIniData( CmuIni[10], pBuf );
		ChgIP_Num2Str( pBuf, sFgwInf.nIP );
		SetIniData( CmuIni[12], pBuf );
		ChgIP_Num2Str( pBuf, sFgwInf.nSub );
		SetIniData( CmuIni[13], pBuf );
		ChgIP_Num2Str( pBuf, sFgwInf.nGW );
		SetIniData( CmuIni[14], pBuf );
		/* Ver4 LAN速度設定 */
		sprintf( pBuf, "%d", sFgwInf.nSpeed );
		SetIniData( CmuIni[21], pBuf );
		/* NSV5:FTP有効／無効 */
		if( sFgwInf.nFTP != 1 ){		/* 1以外の時は0に設定する */
			sFgwInf.nFTP = 0;
		}

		ftpflag( 1, &sFgwInf.nFTP );



		/* NSV7:Eternetありの場合はIPｱﾄﾞﾚｽﾃｰﾌﾞﾙを書き込む */
		WriteIpTable( CmuIni[15] );

	}

	//NSv3: addition of VNC and FTP password
	if(sFgwInf.nFTP == 1){
		nSts = LoadString( 0, IDS_WRITE_FAILED, szErrorBuf, sizeof(szErrorBuf) );
		nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
	

//====================================================
// [NSV3 Porting] Planio 357,262,383 chnges for VNC/FTP password and strings  616,615
//====================================================

	#ifdef _LINUX

		 if(GetSystemLang()!=1)   // japanese character search
		 {
			for(int i=0;i<wcslen(vnc_mon_passwd);i++){
				if(vnc_mon_passwd[i]<0x00 || vnc_mon_passwd[i] > 0xFF){
					LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_JAPCHAR_ERR_MON, szErrorBuf, sizeof(szErrorBuf) );
					MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
					return;
				}
			}


			for(int i=0;i<wcslen(vnc_ope_passwd);i++){
				if(vnc_ope_passwd[i]<0x00 || vnc_ope_passwd[i] > 0xFF){
					LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_JAPCHAR_ERR_OPE, szErrorBuf, sizeof(szErrorBuf) );
					MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
					return;
				}
			}

			for(int i=0;i<wcslen(ftp_passwd);i++){
					if(ftp_passwd[i]<0x00 || ftp_passwd[i] > 0xFF){
					LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_JAPCHAR_ERR_FTP, szErrorBuf, sizeof(szErrorBuf) );
					MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
					return;
				}
			}
		}
		if(wcs_spacesearch(vnc_mon_passwd))			// space search
				   {
					LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_SPACE_ERR_MON, szErrorBuf, sizeof(szErrorBuf) );
					MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
					return;
				   }

		if(wcs_spacesearch(vnc_ope_passwd))
					{
						LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_SPACE_ERR_OPE, szErrorBuf, sizeof(szErrorBuf) );
						MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
							return;
					}
		if(wcs_spacesearch(ftp_passwd))
					{
						LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_SPACE_ERR_FTP, szErrorBuf, sizeof(szErrorBuf) );
						MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
						return;
					}

		if(wcs_spclchrsearch(vnc_mon_passwd))
		   {
			LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_MON_ERR, szErrorBuf, sizeof(szErrorBuf) );
			MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
			return;
		   }

		if(wcs_spclchrsearch (vnc_ope_passwd))
			{
				LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_VNC_OPE_ERR, szErrorBuf, sizeof(szErrorBuf) );
				MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
					return;
					}
		if(wcs_spclchrsearch(ftp_passwd))
			{
				LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_FTP_ERR, szErrorBuf, sizeof(szErrorBuf) );
				MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
				return;
			}

		if(wcslen(vnc_mon_passwd) < 5 ||wcslen(vnc_ope_passwd) < 5 ||wcslen(ftp_passwd)  < 5)
		{
			LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_PSWD_LESS_ERR, szErrorBuf, sizeof(szErrorBuf) );
			MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
			return;

		}

		if(!(wcscmp(vnc_mon_passwd,vnc_ope_passwd)))
			{
			LoadString( IPSSGetInstanceRC(pvPnlHndl), IDS_PSWD_SAME_ERR, szErrorBuf, sizeof(szErrorBuf) );
				MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
			return;		
			}
//====================================================
// [NSV3 Porting] Not reqd, same condition above
//====================================================
#if 0
	if(wcslen(vnc_mon_passwd) < 5 ||wcslen(vnc_ope_passwd) < 5 ||wcslen(ftp_passwd)  < 5)
		{
			MultiByteToWideChar(0,0,"Error: Password less than 5 characters.",39,szErrorBuf,39); // change for PLanio 261

					MessageBox( pPnlData->getwnd(),szErrorBuf, szTit, MB_OK|MB_ICONERROR);
			return;
		}
#endif
#endif		
		
		ChgPsw_Num2Str(pBuf, vnc_mon_passwd);
		SetIniData(CmuIni[68], pBuf);
		ChgPsw_Num2Str(pBuf, vnc_ope_passwd);
		SetIniData(CmuIni[69], pBuf);
		sprintf( pBuf, "%d", num_of_client);
		SetIniData(CmuIni[70], pBuf);
		ChgPsw_Num2Str(pBuf, ftp_passwd);
		SetIniData(CmuIni[71], pBuf);
	}

	/*=========================================*/
	/*= Controler Link (2001.08.01)           =*/
	/*=========================================*/
	VLA_EvntRead( SMEM_OM_SYS, AD_CLK, 1, (PSHORT)&nPort );
	sFgwInf.nClk = nPort;
    TRACE1(("Ethernet Type : %d\n", sFgwInf.nEtn));
	VLA_EvntRead( SMEM_OM_SYS, AD_CLK_NET,  1, (PSHORT)&sFgwInf.nClkNet );
	VLA_EvntRead( SMEM_OM_SYS, AD_CLK_NODE, 1, (PSHORT)&sFgwInf.nClkNode );
	VLA_EvntRead( SMEM_OM_SYS, AD_CLK_SP,   1, (PSHORT)&sFgwInf.nClkSp );

	if ( sFgwInf.nClk == 1 ){
		sprintf( pBuf, "%d", sFgwInf.nClkNode );
		SetIniData( CmuIni[19], pBuf );
		sprintf( pBuf, "%d", sFgwInf.nClkSp );
		SetIniData( CmuIni[20], pBuf );
	}

	/*********************************************************/
	/* FgwAPT.iniからLocalNetworks通信サービス情報を取得する */
	/*********************************************************/
	GetIniData( CmuIni[38], pBuf );		/* NSV7:Ethernet Unit ID 取得 */
	strcpy( cEtn, pBuf );
	GetIniData( CmuIni[9], pBuf );

	/* 機種がNSJかどうかを取得する */
	GetIniData( CmuIni[37], cData );
	if ( getNSJ() ){
		nNSJ = 1;
		SetLocalNet_NSJ( pBuf );		/* NSJ */
	}else{
		SetLocalNet( pBuf );			/* 通常のNS */
	}

	/* Ethernet */
	nFlg = 0;
	for( i=0 ; ; i++ ){
		lret = GetFgwDat( pBuf, cData, i+1, 0 );
		if ( lret <= 0 ) break;
		strcpy( cWk, cData );
		GetCsvDat( cWk, cData, 2, 0 );
		lret = strcmp( cData, cEtn );	/* 17(NS)or229(NSJ)がEthernet */
		if ( lret == 0 ){
			nFlg = 1;
			break;
		}
	}
	if (  sFgwInf.nEtn == 1 ){
		sprintf( cData, "(%d,%s)", sFgwInf.nNet, cEtn );
		if ( nFlg == 0 ){
			strcat( pBuf, cData );
		}
		else{
			ChgFgwDat( pBuf, cData, i+1 );
		}
	}
	else{
		DelFgwDat( pBuf, i+1 );
	}

	/* LocalNetworks書き出し */
    TRACE1(("\nLocalNetworks = [%s]\n\n", pBuf));
	SetIniData( CmuIni[9], pBuf );

	/*******************************************************/
	/* FgwAPT.iniからFinsGateway通信サービス情報を取得する */
	/*******************************************************/
	/* SerialA **************************************************************/
	strcpy( pBuf, CmuIni[0].szDef );
	if (sFgwInf.nSerialA == PRT_HLK) {			/*A*/
		strcpy( cSerialA, HLK0 );
	}
	else if ((sFgwInf.nSerialA == PRT_NTLK1) || (sFgwInf.nSerialA == PRT_NTLKN)) {	/*A*/
		strcpy( cSerialA, NTLK0 );
	}
	else if (sFgwInf.nSerialA == PRT_MPRO) {	/*A*/
		strcpy( cSerialA, MPRO0 );				/*A*/
	}											/*A*/
	else if (sFgwInf.nSerialA == PRT_BCR) {		/*A*/
		strcpy(cSerialA, BCR0);
	}
	else if (sFgwInf.nSerialA == PRT_MEMLINK) {	/*B*/
		strcpy(cSerialA, MEMLINK0);
	}
	else if (sFgwInf.nSerialA == PRT_THERMO) {	/*B*/
		strcpy(cSerialA, THERMO0);
	}
	else if (sFgwInf.nSerialA == PRT_HSVM) {	/*NSV6:MODEM*/
		strcpy(cSerialA, HSVM0);
	}

	// [NSV660]マルチベンダの設定を保存
	// 2006.06.23	[NSV660]計算機リンク対応
	// 2006.08.24	[NSV670]YASKAWA Memobus RTU対応
	// 2007.06.20	[NSV700]XtraDrive対応 
	// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）対応
	// 2007.09.27	[NSV800]Rockwell DF1対応
	// 2008.04.21	[NSV700]横河FA-M3対応
	else if ( IS_MVEN( sFgwInf.nSerialA ) ){
		SYS_DBG_TRACE("SetProfieComuInf IS_MVEN sFgwInf.nSerialA=%d\n",sFgwInf.nSerialA);
		strcpy(cSerialA, MVEN0);
	}
	// 2006.05.11	[NSV660]新温調ユニット対応
	else if (sFgwInf.nSerialA == PRT_CWAYF) {	/*NSV660:CWAYF0*/
		strcpy(cSerialA, CWAYF0);
	}
	else {
		cSerialA[0] = '\0';
	}
	if ( cSerialA[0] != '\0' ){
		if ( pBuf[0] != '\0' ) strcat( pBuf, "," );
		strcat( pBuf, cSerialA );
	}

	/* SerialB **************************************************************/
	if (sFgwInf.nSerialB == PRT_HLK) {			/*A*/
		strcpy( cSerialB, HLK1 );
	}
	else if ((sFgwInf.nSerialB == PRT_NTLK1) || (sFgwInf.nSerialB == PRT_NTLKN)) {	/*A*/
		strcpy( cSerialB, NTLK1 );
	}
	else if (sFgwInf.nSerialB == PRT_MPRO) {	/*A*/
		strcpy(cSerialB, MPRO1);				/*A*/
	}											/*A*/
	else if (sFgwInf.nSerialB == PRT_BCR) {		/*A*/
		strcpy( cSerialB, BCR1 );
	}
	else if (sFgwInf.nSerialB == PRT_MEMLINK) {	/*B*/
		strcpy( cSerialB, MEMLINK1 );
	}
	else if (sFgwInf.nSerialB == PRT_THERMO) {	/*B*/
		strcpy( cSerialB, THERMO1 );
	}
	else if (sFgwInf.nSerialB == PRT_HSVM) {	/*NSV6:MODEM*/
		strcpy(cSerialB, HSVM1);
	}

	// [NSV660]マルチベンダの設定を保存
	// 2006.06.23	[NSV660]計算機リンク対応
	// 2006.08.24	[NSV670]YASKAWA Memobus RTU対応
	// 2007.06.20	[NSV700]XtraDrive対応 
	// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）対応
	// 2007.09.27	[NSV800]Rockwell DF1対応
	// 2008.04.21	[NSV700]横河FA-M3対応
	else if ( IS_MVEN( sFgwInf.nSerialB ) ){	
		SYS_DBG_TRACE("SetProfieComuInf IS_MVEN sFgwInf.nSerialB=%d\n",sFgwInf.nSerialB);
		strcpy(cSerialB, MVEN1);
	}
	// 2006.05.11	[NSV660]新温調ユニット対応
	else if (sFgwInf.nSerialB == PRT_CWAYF) {	/*NSV660:CWAYF1*/
		strcpy(cSerialB, CWAYF1);
	}
	else {
		cSerialB[0] = '\0';
	}
	if ( cSerialB[0] != '\0' ){
		if ( pBuf[0] != '\0' ) strcat( pBuf, "," );
		strcat( pBuf, cSerialB );
	}

	/* Ethernet *************************************************************/
	if (  sFgwInf.nEtn == 1 )			strcpy( cEtn, FGWETN );
	else								cEtn[0] = '\0';
	if ( cEtn[0] != '\0' ){
		if ( pBuf[0] != '\0' ) strcat( pBuf, "," );
		strcat( pBuf, cEtn );
	}

	/* EtherNet/IP *************************************************************/
	cEtnIP[0] = '\0';
	if (  sFgwInf.nEtn == 1 ){//ETHを使用していない場合は、CIPCOREも使用不可
		ConfigData cfg;
		if ( NULL == cfg.getHostTable() ){
			cfg.makeHostTable();
		}
		if( cfg.getCipAvailable() ){
			strcpy( cEtnIP, ETN_CIP );
		}
	}

	if ( cEtnIP[0] != '\0' ){
		if ( pBuf[0] != '\0' ) strcat( pBuf, "," );
		strcat( pBuf, cEtnIP );
	}
	
	/* CLK ******************************************************************/
	if (  sFgwInf.nClk == 1 )			strcpy( cClk, CLK );
	else								cClk[0] = '\0';
	if ( cClk[0] != '\0' ){
		if ( pBuf[0] != '\0' ) strcat( pBuf, "," );
		strcat( pBuf, cClk );
	}

	/* NSJ ******************************************************************/
	if ( nNSJ ){
		if ( pBuf[0] != '\0' ){ strcat( pBuf, "," ); }
		strcat( pBuf, CS1INN0 );
	}

	/* 下記処理を入れないと、システムメニューで通信設定保存時、
	   "APETN"がServiceセクションに書き出さないため、リセット後通信できなくなる*/
	/* APETN ******************************************************************/
	if ( getAPETNAvailable() ){
		if ( pBuf[0] != '\0' ) strcat( pBuf, "," );
		strcat( pBuf, APETN );
	}
	
	/* FgwAPT.iniのService書き出し */
	SetIniData( CmuIni[0], pBuf );

	/* NSV6:HostTable.iniへの書き込み(ﾘﾄﾗｲ関連) */
	if( wVersion >= 0x0600 ){
		SetRetryInfo( pvPnlHndl, sFgwInf, pBuf );
	}

	system("echo>+/fr0/etc/FgwAPT.ini");

#ifdef NB_V1
	/* NSV80_LINUX: Update systemd network config before reboot */
	if (sFgwInf.nEtn == 1) {
		char ipBuf[32] = {0};
		char subBuf[32] = {0};
		char gwBuf[32] = {0};
		
		ChgIP_Num2Str(ipBuf, sFgwInf.nIP);
		ChgIP_Num2Str(subBuf, sFgwInf.nSub);
		ChgIP_Num2Str(gwBuf, sFgwInf.nGW);
		
		UpdateSystemdNetworkConfig(ipBuf, subBuf, gwBuf);
	}

	/* HMIIMP-2409 システムメニュー対応 */
	/* 現在のINIファイルをデフォルトにするためfr1へコピーする */
	system(STR_SYST);
	system(STR_BARC);
	system(STR_FGWN);
	system(STR_FGWA);
	system(STR_FGWA2);
	system(STR_FGWA3);
	system(STR_CLK);
	system(STR_FGWH);
	system(STR_NTLP);
	system(STR_ETN);
	system(STR_HOST);
	sync();
#endif

	/* 終了 */
	NS_MEM_FREE ( pBuf );

	/// 終了メッセージを表示する
	nSts = LoadString( 0, IDS_CMUSET_WRT_END, szBuf, sizeof(szBuf) );
	nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION) ) {
		// Ver4 リセット処理を関数化する 2003.01.06
		execute_reset();
	}

	TRACE1(("\n ===== /fr0への書き込み処理終了 =====\n\n"));
}


///////////////////////////////////////////////////////////////////////////////
/**
* Ethernet設定用ページ表示処理
* 指定されたフレーム番号を$TRにセットする
* 
* @param	 void *pvPnlHndl
*					I:ユーザ部品インターフェース構造体
* @param	 UINT unBtn
*					I:クリックしたボタンの機能ID
*
* @return	NONE
* @see		SYSTMENUONEvent()
* @note 	2008.06.18 [NSV802] NS15対応 
*/
void ChangeEthernetPage( void *pvPnlHndl, UINT unBtn )
{
	if( !pvPnlHndl ){
		return;
	}
		
	short	nFramePage = 0;						// ページ番号
	ULONG	ulRet = 0;
	
	if( IsXGAResolution() ){
		nFramePage = 4;
	}else{
		nFramePage = 9;
	}
	
	// $TRにページ番号を設定する
	if( nFramePage >= 0 ){
		ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nFramePage);
	}	
}

///////////////////////////////////////////////////////////////////////////////
/**
* ControllerLink設定用ページ表示処理
* 指定されたフレーム番号を$TRにセットする
* 
* @param	 void *pvPnlHndl
*					I:ユーザ部品インターフェース構造体
* @param	 UINT unBtn
*					I:クリックしたボタンの機能ID
*
* @return	NONE
* @see		SYSTMENUONEvent()
* @note 	2008.06.18 [NSV802] NS15対応 
*/
void ChangeCLKPage( void *pvPnlHndl, UINT unBtn )
{
	if( !pvPnlHndl ){
		return;
	}
	
	short	nFramePage = 0;						// ページ番号
	ULONG	ulRet = 0;
	
	if( IsXGAResolution() ){
		nFramePage = 5;
	}else{
		nFramePage = 10;
	}
	// $TRにページ番号を設定する
	if( nFramePage >= 0 ){
		ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nFramePage);
	}	
	
}

///////////////////////////////////////////////////////////////////////////////
/**
* 使用しない場合のページ設定処理
* 
* @param	 void *pvPnlHndl
*					I:ユーザ部品インターフェース構造体
* @param	 UINT unBtn
*					I:クリックしたボタンの機能ID
*
* @return	NONE
* @see		SYSTMENUONEvent()
* @note 	2008.06.18 [NSV802] NS15対応 
*/
void ChangeNoUsePage( void *pvPnlHndl, UINT unBtn )
{
	if( !pvPnlHndl ){
		return;
	}
	
	short	nFramePage = 0;						// ページ番号
	ULONG	ulRet = 0;

	switch (unBtn) {
	case SMN_COMU_ENON:					// [通信設定] - Ethernet 使用しない
	case SMN_COMU_CNON:					// [通信設定] - Controller Link 使用しない
		/* NSV5:QVGA画面ではﾌﾚｰﾑ切り替え不要 */
		if( wincmn->getcResolution() == 'Q' ){
			nFramePage = -1;
		}else{
			nFramePage = 0;
		}
		break;
	default:
		return;
	}
	
	// $TRにページ番号を設定する
	if( nFramePage >= 0 ){
		ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nFramePage);
	}	
}

//////////////////////////////////////////////////////////////
/**
* NS15でのプロトコル画面切り替え処理
* プロトコル設定画面に切り替え、詳細画面を表示する。
* 
* @param	 void *pvPnlHndl
*					I:ユーザ部品インターフェース構造体
* @param	 UINT unBtn
*					I:クリックしたボタンの機能ID
*
* @return	NONE
* @see		SYSTMENUONEvent()
* @note 	2008.06.18 [NSV802] NS15対応 
* @todo 1.	2008.09.04 [NSV810] 横河FA-M3対応
*/
void ChangeXGAProtocolPage(void *pvPnlHndl, UINT unBtn)
{
	if( !pvPnlHndl || !IsXGAResolution() || ( unBtn != SMN_COMU_ANON && unBtn != SMN_COMU_BNON ) ){
		return;
	}
	
	short	nFramePage = 0;						// ページ番号
	short	nProtocol = 0;					// プロトコル
	HOST	hostData = {0};					// ホスト情報

	const short nXGAPageTable[SERIAL_PORT_NUM][PRT_MAX_NUM] = {
		// シリアルポート用ページ番号テーブル
		{ 9, 0, 1, 2, 11, 4, 13, 15, 3, 17, 0, 3, 1, 5, 13, 7, 0, 11, 11, 11, 9, 15},	//	 シリアルポートA
		{10, 0, 5, 6, 12, 8, 14, 16, 7, 18, 0, 4, 2, 6, 14, 8, 0, 12, 12, 12, 10, 16}	//	 シリアルポートB
	};
	
	BOOL	bRet	 = FALSE;
	SHORT	nRet	 = 0;
	ULONG	ulRet	 = 0;

	int nProtocolAddr	 = ( unBtn == SMN_COMU_ANON ) ? AD_PORTA : AD_PORTB;
	int nPortNum		 = ( unBtn == SMN_COMU_ANON ) ? NS_PORT_A_NUM : NS_PORT_B_NUM;
	int nPortCheck		 = ( unBtn == SMN_COMU_ANON ) ? CP_A : CP_B;
	int nPort			 = ( unBtn == SMN_COMU_ANON ) ? SERIAL_PORTA : SERIAL_PORTB;

	// 機能IDからページ番号テーブルのインデックスを設定する *A*
	nRet = VLA_EvntRead(SMEM_OM_SYS, nProtocolAddr, 1, &nProtocol);
	if (nRet <= 0) {				// Readエラー
		nProtocol = PRT_NONE;		// 「使用しない」を設定
	}
	SYS_DBG_TRACE("ChangeXGAProtocolPage unBtn( %d )nProtocol=%d\n",unBtn,nProtocol);
	if (nProtocol == PRT_MPRO) {	// 三菱プロコンポート
		bRet = ExtGetHostName(nPortNum, &hostData);
		if ((hostData.wTarget == PLC_TYPE_MIQ) || (bRet == FALSE)) {
			nProtocol = 0;
		}
	}

	// シリアルポートプロトコルチェック
	nRet = CheckSerialPortProtocol(pvPnlHndl, (unsigned char)nPortCheck);
	
	SYS_DBG_TRACE("ChangeXGAProtocolPage unBtn( %d )nRet=%d\n",nRet,unBtn);
	if (nRet) {
		return;
	}

	// 切り替えるフレーム番号を取得
	nFramePage = nXGAPageTable[nPort][nProtocol];
	SYS_DBG_TRACE("ChangeXGAProtocolPage nFramePage=%d\n",nFramePage);
	
	short nNowSetting = 1;

	// $TRにページ番号を設定する
	if( nFramePage >= 0 ){
		// 指定のプロトコル設定ページに切り替える
		if( nProtocol == PRT_NONE ){
			// 使用しない場合は画面を切り替えずフレーム番号のみ書き込み
			nFramePage = 0;
		}else if( IS_MVEN( nProtocol ) ){
			ulRet = VLA_EvntWrite( SMEM_OM_SYS, AD_PROTOCOL_SET_XGA, 1, &nNowSetting );
			IPSSPnlCommandButton( pvPnlHndl, 0, PAGE_SYSMENU_PROTOCOL_MULTIVENDER );
			
		}else{
			ulRet = VLA_EvntWrite( SMEM_OM_SYS, AD_PROTOCOL_SET_XGA, 1, &nNowSetting );
			IPSSPnlCommandButton( pvPnlHndl, 0, PAGE_SYSMENU_PROTOCOL_OMRON );
		}
		
		ulRet = VLA_EvntWrite( SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nFramePage );
	}
}

/****************************************************************************/
/*モジュール名称: ChangeComuInfPage											*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 通信条件ページ切替										*/
/*呼 出 し 形 式: void ChangeComuInfPage(pvPnlHndl, unBtn)					*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl	: ユーザ部品インターフェース構造体		*/
/*				: UINT unBtn		: クリックしたボタンの機能ID			*/
/*				: 					: (StructUserFunc.hで定義)				*/
/*リ タ ー ン 値: なし														*/
/*機		  能: 通信設定画面の各種通信選択ボタンをクリックした時の、		*/
/*				: 通信条件設定用フレームのページ番号を変更する.				*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 1.ボタンの機能IDからページ番号を設定する.					*/
/*				: 2.シリアルポートプロトコルチェックを実行する.				*/
/*				: 3.プロトコルが有効な場合は、ページ切替を実行する.			*/
/*				: 															*/
/*				: [ページ番号]												*/
/*				: 	 0:使用しない											*/
/*				: 	 1:シリアルポートA NT Link 1:1							*/
/*				: 	 2:シリアルポートA NT Link 1:N							*/
/*				: 	 3:シリアルポートA 上位リンク							*/
/*				: 	 4:シリアルポートA バーコードリーダ						*/
/*				: 	 5:シリアルポートB NT Link 1:1							*/
/*				: 	 6:シリアルポートB NT Link 1:N							*/
/*				: 	 7:シリアルポートb 上位リンク							*/
/*				: 	 8:シリアルポートB バーコードリーダ						*/
/*				: 	 9:Ethernet												*/
/*				: 	10:Controller Link										*/
/*				: 	11:シリアルポートA 三菱プロコンポート(Q)				*/
/*				: 	12:シリアルポートB 三菱プロコンポート(Q)				*/
/*				: 	13:シリアルポートA 三菱プロコンポート(A)				*/
/*				: 	14:シリアルポートB 三菱プロコンポート(A)				*/
/*				: 															*/
/*				: 	15:シリアルポートA 温度調節器							*/
/*				: 	16:シリアルポートB 温度調節器							*/
/*				: 	17:シリアルポートA メモリリンク							*/
/*				: 	18:シリアルポートB メモリリンク							*/
/*				: 															*/
/*				: 	19:シリアルポートA エラーメッセージ						*/
/*				: 	20:シリアルポートB エラーメッセージ						*/
/*				: 	21:バーコード、メモリリンクAB指定エラーメッセージ		*/
/*				: 															*/
/*				: 	23:[QVGA]シリアル設定									*/
/*				: 	24:[QVGA]ETN,CLK設定									*/
/*				: 															*/
/*				: 	25:シリアルポートA モデム(NSV6)							*/
/*				: 	26:シリアルポートB モデム(NSV6)							*/
/*				: 															*/
/*				: 	27:SerialA接続　三菱計算機リンク(NSV660)				*/
/*				: 	28:SerialB接続　三菱計算機リンク(NSV660)				*/
/*				: 															*/
/*				: 	29:SerialA接続　シーメンス(NSV660)						*/
/*				: 	30:SerialB接続　シーメンス(NSV660)						*/
/*				: 															*/
/*				: 	35:SerialA接続　Modbus(Memobus)RTU(NSV800)				*/
/*				: 	36:SerialB接続　Modbus(Memobus)RTU(NSV800)				*/
/*				: 															*/
/*				: 	※37:ホスト選択用(NSV672)								*/
/*				: 	※38:ホスト選択設定編集用(NSV672)						*/
/*				: 															*/
/*				: 	39:SerialA接続　XtraDrive(NSV700)						*/
/*				: 	40:SerialB接続　XtraDrive(NSV700)						*/
/*				: 															*/
/*				: 	41:SerialA接続　三菱Qシリーズ（MCプロトコル）(NSV700)	*/
/*				: 	43:SerialB接続　三菱Qシリーズ（MCプロトコル）(NSV700)	*/
/*				: 															*/
/*				: 	44:SerialA接続　Allen Bladrey DF1ﾌﾟﾛﾄｺﾙ(NSV800)			*/
/*				: 	45:SerialB接続　Allen Bladrey DF1ﾌﾟﾛﾄｺﾙ(NSV800)			*/
/*				: 															*/
/*				: 	47:SerialA接続　横河FA-M3(NSV700)						*/
/*				: 	48:SerialB接続　横河FA-M3(NSV700)						*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/13:全面改定							*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV6	: 清水		  :04/03/17:モデム設定追加						*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV66: 中田		  :06/02/15:マルチベンダ設定追加				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV66: 石井		  :06/05/11:新温調ユニット設定追加				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV67: 中田		  :06/08/24:YASKAWA MEMOBUS RTU設定追加			*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: 佐藤		  :07/06/20:XtraDrive設定追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: 佐藤		  :07/08/07:三菱Qシリーズ（MCプロトコル）追加	*/	
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV80: 佐藤		  :07/09/27:Rockwell DF1 追加					*/	
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: TCS若森	  :08/04/21:横河FA-M3対応						*/
/****************************************************************************/
void ChangeProtocolPage(void *pvPnlHndl, UINT unBtn)
{
	short	nPage = 0;						// ページ番号
	short	nProtocol = 0;					// プロトコル
	HOST	hostData = {0};					// ホスト情報

	// ※ﾌﾟﾛﾄｺﾙ分の領域を確保しておくこと。※
	/// [NSV670] MEMOBUS RTU PortA=35, PortB=36追加
	/// [NSV700] XtraDrive  PortA=39, PortB=40 追加
	/// [NSV700] 三菱Q  PortA=41, PortB=43 追加
	/// [NSV800] Rockwell DF1  PortA=45, PortB=46 追加（配列番号17～19）
	/// [NSV700] 横河FA-M3  PortA=47, PortB=48 追加
	const short nPageTable[SERIAL_PORT_NUM][PRT_MAX_NUM] = {
		// シリアルポート用ページ番号テーブル
		{11, 0, 1, 2, 13, 4, 15, 17, 3, 25, 0, 0, 27, 31, 15, 35, 39, 45, 45, 45, 41, 47},	//	 シリアルポートA
		{12, 0, 5, 6, 14, 8, 16, 18, 7, 26, 0, 0, 28, 33, 16, 36, 40, 46, 46, 46, 43, 48}	//	 シリアルポートB
	};
	
	BOOL	bRet	 = FALSE;
	SHORT	nRet	 = 0;
	ULONG	ulRet	 = 0;
	

	// 機能IDからページ番号テーブルのインデックスを設定する *A*
	switch (unBtn) {
	case SMN_COMU_ANON:					// [通信設定] - シリアルA 詳細
		nRet = VLA_EvntRead(SMEM_OM_SYS, AD_PORTA, 1, &nProtocol);
		if (nRet <= 0) {				// Readエラー
			nProtocol = PRT_NONE;		// 「使用しない」を設定
		}
		SYS_DBG_TRACE("ChangeComuInfPage(A) nProtocol=%d\n",nProtocol);
		if (nProtocol == PRT_MPRO) {	// 三菱プロコンポート
			bRet = ExtGetHostName(NS_PORT_A_NUM, &hostData);
			if ((hostData.wTarget == PLC_TYPE_MIQ) || (bRet == FALSE)) {
				nProtocol = 0;
			}
		}

		// シリアルポートプロトコルチェック
		nRet = CheckSerialPortProtocol(pvPnlHndl, (unsigned char)CP_A);
		SYS_DBG_TRACE("ChangeComuInfPage(A) nRet=%d\n",nRet);
		if (nRet) {
			return;
		}

		nPage = nPageTable[0][nProtocol];

		/* NSV5:QVGA画面では使用しない時にﾌﾚｰﾑ切り替え不要 */
		if( (nPage==0) && (wincmn->getcResolution()=='Q') ){
			nPage = 23;
		}
		SYS_DBG_TRACE("ChangeComuInfPage(A) nPage=%d\n",nPage);
		break;

	case SMN_COMU_BNON:					// [通信設定] - シリアルB 詳細
		nRet = VLA_EvntRead(SMEM_OM_SYS, AD_PORTB, 1, &nProtocol);
		if (nRet <= 0) {				// Readエラー
			nProtocol = PRT_NONE;		// 「使用しない」を設定
		}
		SYS_DBG_TRACE("ChangeComuInfPage(B) nProtocol=%d\n",nProtocol);
		if (nProtocol == PRT_MPRO) {	// 三菱プロコンポート
			bRet = ExtGetHostName(NS_PORT_B_NUM, &hostData);
			if ((hostData.wTarget == PLC_TYPE_MIQ) || (bRet == FALSE)) {
				nProtocol = 0;
			}
		}

		// シリアルポートプロトコルチェック
		nRet = CheckSerialPortProtocol(pvPnlHndl, (unsigned char)CP_B);
		SYS_DBG_TRACE("ChangeComuInfPage(B) nRet=%d\n",nRet);
		if (nRet) {
			return;
		}

		nPage = nPageTable[1][nProtocol];

		/* NSV5:QVGA画面では使用しない時にﾌﾚｰﾑ切り替え不要 */
		if( (nPage==0) && (wincmn->getcResolution()=='Q') ){
			nPage = 23;
		}
		SYS_DBG_TRACE("ChangeComuInfPage(B) nPage=%d\n",nPage);

		break;

	default:							// ページ切替に関係ないボタン
		return;
	}

	// $TRにページ番号を設定する
	if( nPage >= 0 ){
		ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nPage);
	}
}



/****************************************************************************/
/*モジュール名称: CheckVenderProtocol										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 三菱プロトコルチェック									*/
/*呼 出 し 形 式: short CheckVenderProtocol(pvPnlHndl, ucCFlag)				*/
/*--------------------------------------------------------------------------*/
/*引		  数: unsigned char ucCFlag	: チェックフラグ					*/
/*				: 						:	CP_A	: ポートAチェック		*/
/*				: 						:	CP_B	: ポートBチェック		*/
/*				: int			nKeyBtn	: △▽ボタン						*/
/*				: 						:	KEY_BTN_DWN	: ▽ボタン押下		*/
/*				: 						:	KEY_BTN_UP	: △ボタン押下		*/
/*リ タ ー ン 値: なし														*/
/*機		  能: ▽ボタン押下により通信設定画面に表示するプロトコルタイプを*/
/*				: 変更する													*/
/*				: 上位リンク・モデムを追加する(NSV6)						*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 1.シリアルポートAのチェック								*/
/*				: 2.シリアルポートBのチェック								*/
/*				: 三菱プロトコルの表示は、三菱画面データのみ行うようチェック*/
/*				: する.（ホスト設定に三菱PLCの指定が無ければとばす）		*/
/*				: 3.Versionをチェックしサポートするプロトコルのみ表示する	*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 山本	  :03/05/19:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV6	: 清水		  :04/03/17:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV66: 中田		  :06/02/14:ﾊﾟﾗﾒｰﾀ追加							*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV67: 中田		  :06/08/24:YASKAWA Memobus RTU対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV67: 佐藤		  :06/12/05:YASKAWA Memobus RTU対応				*/
/*		 :		:			  :		   :(MP9xxシリーズ)						*/	
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: 佐藤		  :07/06/20:XtraDrive対応						*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: 佐藤		  :07/08/07:三菱Qシリーズ（MCプロトコル）対応	*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV80: 佐藤		  :07/09/27:Rockwell DF1 対応					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV80: 佐藤		  :08/01/09:Modbus RTU 対応						*/	
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: TCS若森	  :08/04/22:横河FA-M3対応						*/
/****************************************************************************/
short CheckVenderProtocol(void *pvPnlHndl, unsigned char ucCFlag, int nKeyBtn )
{
	short	nProtocolA = 0;					// シリアルポートAのプロトコル
	short	nProtocolB = 0;					// シリアルポートBのプロトコル
	HOST	hostData = {0};					// ホスト情報
	short	nPage = 0;						// ページ番号
	short	nError = 0;						// エラー情報

	BOOL	bRet = FALSE;
	SHORT	nRet = 0;
	ULONG	ulRet = 0;
	
	short	nHostID=3;

	// 2003.07.16 ﾌﾚｰﾑ部ｸﾘｱｰする
	// $TRにページ番号=0を設定する
	/* NSV5:QVGA画面ではﾌﾚｰﾑ切り替え不要 */
	if( wincmn->getcResolution() != 'Q' ){
		nPage = 0;
		ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nPage);
	}

	// シリアルポートAの設定読み出し
	nRet = VLA_EvntRead(SMEM_OM_SYS, AD_PORTA, 1, &nProtocolA);
	if (nRet <= 0) {					// Readエラー
		nProtocolA = PRT_NONE;			// 「使用しない」を設定
	}

	// シリアルポートBの設定読み出し
	nRet = VLA_EvntRead(SMEM_OM_SYS, AD_PORTB, 1, &nProtocolB);
	if (nRet <= 0) {					// Readエラー
		nProtocolB = PRT_NONE;			// 「使用しない」を設定
	}

	// シリアルポートAのチェック
	if(ucCFlag == CP_A) {
		// [NSV660]キーボタンによりプロトコルを加減算する
		SYS_DBG_TRACE("CheckVenderProtocol ucCFlag=%d,nProtocolA=%d->",ucCFlag,nProtocolA);
		/* NSV6:バージョンによるプロトコル終端をチェック */
		CheckPrVersion( pvPnlHndl, &nProtocolA, nKeyBtn, NS_PORT_A_NUM );
		SYS_DBG_TRACE("%d\n",nProtocolA);
		/// [NSV660]プロトコルと設定内容を検査する
		switch ( nProtocolA ) {
		case PRT_MPRO :	//	三菱の場合、ホスト情報をチェックする
			// ホスト情報取得
			bRet = ExtGetHostName(NS_PORT_A_NUM, &hostData);
			if (bRet == FALSE) {			// ホスト情報取得失敗
				hostData.wTarget = PLC_TYPE_SERIAL;
			}
			if ( hostData.wTarget != PLC_TYPE_MIA && hostData.wTarget != PLC_TYPE_MIQ ) {
				// 三菱に設定して、画面データプロトコルが三菱でない場合、プロトコルを変更する
				// [NSV660]キーボタンによりプロトコルを加減算する
				if( nKeyBtn == KEY_BTN_DWN ) {
					nProtocolA++;
				} else {
					nProtocolA--;
					if( nProtocolA == PRT_SENSOR ) {	/* センサー設定は未サポート */
						nProtocolA--;
					}
				}
			}
			break;
		case PRT_MVEN_SI :					// シーメンス
		case PRT_MVEN_FX :					// 三菱FX
		case PRT_CWAYF :					// 2006.05.31	[NSV660]新温調対応
		case PRT_MVEN_RTU :					// 2006.08.24	[NSV670]MemobusRTU対応
		case PRT_MVEN_CWAY_XD :				// 2007.06.20	[NSV700]XtraDrive対応
		case PRT_MVEN_DF1_SLC:				// 2007.09.27	[NSV800]Rockwell DF1
		case PRT_MVEN_DF1_PLC5:				// 2007.09.27	[NSV800]Rockwell DF1
		case PRT_MVEN_DF1_CTRL_COMPACT:		// 2007.09.27	[NSV800]Rockwell DF1
		case PRT_MVEN_MIQ_QNA :				// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）対応
		case PRT_MVEN_FA_M3:				// 2008.04.22	[NSV700]横河FA-M3対応
			
			// [NSV670] Memobus RTU設定の場合、HostID=3以降でHOST情報有無を調べる
			for ( nHostID = NS_PORT_A_NUM; nHostID < MAX_HOST; nHostID++ ) {
				// ホスト情報取得
				bRet = ExtGetHostName(nHostID, &hostData);
				if (bRet && hostData.wNetwork == 111) {		// ホスト情報取得成功
					break;
				}
			}
			if( nHostID >= MAX_HOST ) {				// ホスト情報取得失敗
				hostData.wTarget = PLC_TYPE_SERIAL;
			}
			SYS_DBG_TRACE("CheckVenderProtocol bRet=%d,net=%d,nProtocolA=%d,wTarget=%d\n",bRet,hostData.wNetwork,nProtocolA,hostData.wTarget);
			if( nKeyBtn == KEY_BTN_DWN ) {
				// キーボタンによりプロトコルを加減算する
				// 2006.05.31	[NSV660]新温調対応
				/// [NSV670] Memobus RTU設定まで検索する（PRT_CWAYF->PRT_MVEN_RTU)
				/// [NSV700] XtraDrive設定まで検索する（PRT_CWAYF->PRT_MVEN_CWAY_XD)
				/// [NSV700] 三菱Qシリーズ設定まで検索する（PRT_MVEN_CWAY_XD->PRT_MVEN_MIQ_QNA)
				/// [NSV700] 横河FA-M3設定まで検索する（PRT_MVEN_MIQ_QNA->PRT_MVEN_FA_M3)
				for ( nProtocolA; nProtocolA <= PRT_MVEN_FA_M3; nProtocolA++ ) {
					SYS_DBG_TRACE("CheckVenderProtocol nProtocolA=%d,wTarget=%d\n",nProtocolA,hostData.wTarget);
					if ( nProtocolA == PRT_MVEN_SI ) {
						if( hostData.wTarget == PLC_TYPE_SS7 ) {
							break;
						}
					} else if ( nProtocolA == PRT_MVEN_FX ) {
						if( hostData.wTarget == PLC_TYPE_MIFX ) {
							break;
						}
					} else if ( nProtocolA == PRT_MI_C24 ) {
						if( hostData.wTarget == PLC_TYPE_MIC24) {
							break;
						}
					} else if ( nProtocolA == PRT_CWAYF  ) {
						if ( hostData.wTarget >= PLC_TYPE_EJ1 && hostData.wTarget <= PLC_TYPE_E5xR_New) {
							break;
						}
					} else if ( nProtocolA == PRT_MVEN_RTU  ) {
						// 2006.12.05 安川のインバータおよびMP9xxシリーズ対応
						// 2007.01.09 Modbus RTU対応
						if( hostData.wTarget == PLC_TYPE_RTU || hostData.wTarget == PLC_TYPE_RTU_MP 
							|| ISMODBUS( hostData.wTarget ) ) {
							break;
						}
					// 2007.06.20 [NSV700] XtraDrive対応
					}else if( nProtocolA == PRT_MVEN_CWAY_XD ){
						if( hostData.wTarget == PLC_TYPE_XTRADRIVE ){
							break;
						}
					// 2007.08.07 [NSV700]三菱Qシリーズ対応
					}else if( nProtocolA == PRT_MVEN_MIQ_QNA ){
						if( hostData.wTarget == PLC_TYPE_MIQ_MC ){
							break;
						}
					// 2007.09.27	[NSV800]Rockwell DF1対応
					}else if( nProtocolA == PRT_MVEN_DF1_SLC ){
						if( ISDF1( hostData.wTarget ) ){
							break;
						}
					// 2008.04.22	[NSV700]横河FA-M3対応
					}else if( nProtocolA == PRT_MVEN_FA_M3 ){
						if( ISFA_M3( hostData.wTarget ) ){
							break;
						}
					}

				}
				// 2006.05.31	[NSV660]新温調対応
				/// [NSV670] Memobus RTU設定まで検索する（PRT_CWAYF->PRT_MVEN_RTU)
				/// [NSV700] XtraDrive設定まで検索する（PRT_CWAYF->PRT_MVEN_CWAY_XD)
				/// [NSV700] 三菱Qシリーズ設定まで検索する（PRT_MVEN_CWAY_XD->PRT_MVEN_MIQ_QNA)
				/// [NSV700] 横河FA-M3設定まで検索する（PRT_MVEN_MIQ_QNA->PRT_MVEN_FA_M3)
				if( nProtocolA > PRT_MVEN_FA_M3 ) {
					nProtocolA = PRT_NONE;			// 「使用しない」に戻す
				}
			} else {
				// キーボタンによりプロトコルを加減算する
				for ( nProtocolA; nProtocolA >= PRT_MVEN_SI; nProtocolA-- ) {
					SYS_DBG_TRACE("CheckVenderProtocol nProtocolA=%d,wTarget=%d\n",nProtocolA,hostData.wTarget);
					if ( nProtocolA == PRT_MVEN_SI ) {
						if( hostData.wTarget == PLC_TYPE_SS7 ) {
							break;
						}
					} else if ( nProtocolA == PRT_MVEN_FX ) {
						if( hostData.wTarget == PLC_TYPE_MIFX ) {
							break;
						}
					} else if ( nProtocolA <= PRT_MI_C24 ) {
						if( hostData.wTarget == PLC_TYPE_MIC24) {
							break;
						}
					} else if ( nProtocolA == PRT_CWAYF  ) {
						if ( hostData.wTarget >= PLC_TYPE_EJ1 && hostData.wTarget <= PLC_TYPE_E5xR_New) {
							break;
						}
					} else if ( nProtocolA == PRT_MVEN_RTU  ) {
						// 2006.12.05 安川のインバータおよびMP9xxシリーズ対応
						// 2007.01.09 Modbus RTU対応
						if( hostData.wTarget == PLC_TYPE_RTU || hostData.wTarget == PLC_TYPE_RTU_MP 
							|| ISMODBUS( hostData.wTarget ) ) {
							break;
						}
					// 2007.06.20 [NSV700] XtraDrive対応
					}else if( nProtocolA == PRT_MVEN_CWAY_XD ){
						if( hostData.wTarget == PLC_TYPE_XTRADRIVE ){
							break;
						}
					// 2007.08.07 [NSV700]三菱Qシリーズ対応
					}else if( nProtocolA == PRT_MVEN_MIQ_QNA ){
						if( hostData.wTarget == PLC_TYPE_MIQ_MC ){
							break;
						}
					// 2007.09.27	[NSV800]Rockwell DF1対応
					}else if( nProtocolA == PRT_MVEN_DF1_SLC ){
						if( ISDF1( hostData.wTarget ) ){
							break;
						}
					// 2008.04.22	[NSV700]横河FA-M3対応
					}else if( nProtocolA == PRT_MVEN_FA_M3 ){
						if( ISFA_M3( hostData.wTarget ) ){
							break;
						}
					}
				}
				if( nProtocolA < PRT_MVEN_SI ) {
//=========================================================================
//[NSV3 Porting] to remove Modem as per System Menu specification for NSV3
//=========================================================================
#ifndef _LINUX
					nProtocolA --;					// センサー設定は未サポート
#else
					nProtocolA-=2;					// センサー設定は未サポート
#endif
				}
			}
			break;

		// 2006.05.31	[NSV660]新温調対応
		case PRT_THERMO :
			// ホスト情報取得
			bRet = ExtGetHostName(NS_PORT_A_NUM, &hostData);
			if (bRet == FALSE) {			// ホスト情報取得失敗
				hostData.wTarget = PLC_TYPE_SERIAL;
			}
			if ( hostData.wTarget >= PLC_TYPE_EJ1 && hostData.wTarget <= PLC_TYPE_E5xR_New ) {
				if( nKeyBtn == KEY_BTN_DWN ) {
					nProtocolA++;
				}else{
					nProtocolA--;
				}
			}
			break;

		default :
			break;
		}
		SYS_DBG_TRACE("VLA_EvntWrite nProtocolA=%d\n",nProtocolA);
		VLA_EvntWrite(SMEM_OM_SYS, AD_PORTA, 1, (PSHORT)&nProtocolA); //プロトコル設定更新
		return (0);
	}

	// シリアルポートBのチェック
	if( ucCFlag == CP_B ) {
		// [NSV660]キーボタンによりプロトコルを加減算する
		SYS_DBG_TRACE("CheckVenderProtocol ucCFlag=%d,nProtocolB=%d->",ucCFlag,nProtocolB);
		/* NSV6:バージョンによるプロトコル終端をチェック */
		CheckPrVersion( pvPnlHndl, &nProtocolB , nKeyBtn, NS_PORT_B_NUM );
		SYS_DBG_TRACE("%d\n",nProtocolB);
		/// [NSV660]プロトコルと設定内容を検査する
		switch ( nProtocolB ) {
		case PRT_MPRO :	//	三菱の場合、ホスト情報をチェックする
			// ホスト情報取得
			bRet = ExtGetHostName(NS_PORT_B_NUM, &hostData);
			if (bRet == FALSE) {			// ホスト情報取得失敗
				hostData.wTarget = PLC_TYPE_SERIAL;
			}
			if ( hostData.wTarget != PLC_TYPE_MIA && hostData.wTarget != PLC_TYPE_MIQ ) {
				// 三菱に設定して、画面データプロトコルが三菱でない場合、プロトコルを変更する
				// [NSV660]キーボタンによりプロトコルを加減算する
				if( nKeyBtn == KEY_BTN_DWN ) {
					nProtocolB++;
					if( nProtocolB == PRT_SENSOR ) {	/* センサー設定は未サポート */
						nProtocolB++;
					}
				} else {
					nProtocolB--;
					if( nProtocolB == PRT_SENSOR ) {	/* センサー設定は未サポート */
						nProtocolB--;
					}
				}
			}
			break;
			
		case PRT_MVEN_SI :					// シーメンス
		case PRT_MVEN_FX :					// 三菱FX
		case PRT_CWAYF :					// 2006.05.31	[NSV660]新温調対応
		case PRT_MVEN_RTU :					// 2006.08.24	[NSV670]MemobusRTU対応
		case PRT_MVEN_CWAY_XD :				// 2007.06.20	[NSV700]XtraDrive対応
		case PRT_MVEN_DF1_SLC:				// 2007.09.27	[NSV800]Rockwell DF1
		case PRT_MVEN_DF1_PLC5:				// 2007.09.27	[NSV800]Rockwell DF1
		case PRT_MVEN_DF1_CTRL_COMPACT:		// 2007.09.27	[NSV800]Rockwell DF1
		case PRT_MVEN_MIQ_QNA :				// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）対応
		case PRT_MVEN_FA_M3:				// 2008.04.22	[NSV700]横河FA-M3対応
			
			// [NSV670] Memobus RTU設定の場合、HostID=3以降でHOST情報有無を調べる
			for ( nHostID = NS_PORT_B_NUM; nHostID < MAX_HOST; nHostID++ ) {
				// ホスト情報取得
				bRet = ExtGetHostName( nHostID, &hostData );
				if (bRet && hostData.wNetwork == 112) {		// ホスト情報取得成功
					break;
				}
			}
			if( nHostID >= MAX_HOST ) {				// ホスト情報取得失敗
				hostData.wTarget = PLC_TYPE_SERIAL;
			}
			SYS_DBG_TRACE("CheckVenderProtocol bRet=%d,net=%d,nProtocolB=%d,wTarget=%d\n",bRet,hostData.wNetwork,nProtocolB,hostData.wTarget);
			if( nKeyBtn == KEY_BTN_DWN ) {
				// キーボタンによりプロトコルを加減算する
				/// [NSV670] Memobus RTU設定まで検索する（PRT_MVEN_FX->PRT_MVEN_RTU)
				/// [NSV700] XtraDrive設定まで検索する（PRT_CWAYF->PRT_MVEN_CWAY_XD)
				/// [NSV700] 三菱Qシリーズ設定まで検索する（PRT_MVEN_CWAY_XD->PRT_MVEN_MIQ_QNA)
				/// [NSV700] 横河FA-M3設定まで検索する（PRT_MVEN_MIQ_QNA->PRT_MVEN_FA_M3)
				for ( nProtocolB; nProtocolB <= PRT_MVEN_FA_M3; nProtocolB++ ) {
					SYS_DBG_TRACE("CheckVenderProtocol nProtocolB=%d,wTarget=%d\n",nProtocolB,hostData.wTarget);
					if ( nProtocolB == PRT_MVEN_SI ) {
						if( hostData.wTarget == PLC_TYPE_SS7 ) {
							break;
						}
					} else if ( nProtocolB == PRT_MVEN_FX ) {
						if( hostData.wTarget == PLC_TYPE_MIFX ) {
							break;
						}
					} else if ( nProtocolB <= PRT_MI_C24 ) {
						if( hostData.wTarget == PLC_TYPE_MIC24) {
							break;
						}
					} else if ( nProtocolB == PRT_CWAYF  ) {
						if ( hostData.wTarget >= PLC_TYPE_EJ1 && hostData.wTarget <= PLC_TYPE_E5xR_New) {
							break;
						}
					} else if ( nProtocolB == PRT_MVEN_RTU  ) {
						// 2006.12.05 安川のインバータおよびMP9xxシリーズ対応
						// 2007.01.09 Modbus RTU対応
						if( hostData.wTarget == PLC_TYPE_RTU || hostData.wTarget == PLC_TYPE_RTU_MP 
							|| ISMODBUS( hostData.wTarget ) ) {
							break;
						}
					// 2007.06.20 [NSV700] XtraDrive対応
					}else if( nProtocolB == PRT_MVEN_CWAY_XD ){
						if( hostData.wTarget == PLC_TYPE_XTRADRIVE ){
							break;
						}
					// 2007.08.07 [NSV700]三菱Qシリーズ対応
					}else if( nProtocolB == PRT_MVEN_MIQ_QNA ){
						if( hostData.wTarget == PLC_TYPE_MIQ_MC ){
							break;
						}
					// 2007.09.27	[NSV800]Rockwell DF1対応
					}else if( nProtocolB == PRT_MVEN_DF1_SLC ){
						if( ISDF1( hostData.wTarget ) ){
							break;
						}
					// 2008.04.22	[NSV700]横河FA-M3対応
					}else if( nProtocolB == PRT_MVEN_FA_M3 ){
						if( ISFA_M3( hostData.wTarget ) ){
							break;
						}
					}
				}
				// [NSV670] Memobus RTU設定まで検索する（PRT_MVEN_FX->PRT_MVEN_RTU)
				// [NSV700] XtraDrive設定まで検索する（PRT_MVEN_RTU->PRT_MVEN_CWAY_XD)
				// [NSV700] 三菱Qシリーズ設定まで検索する（PRT_MVEN_CWAY_XD->PRT_MVEN_MIQ_QNA)
				// [NSV700] 横河FA-M3設定まで検索する（PRT_MVEN_MIQ_QNA->PRT_MVEN_FA_M3)
				if( nProtocolB > PRT_MVEN_FA_M3 ){
					nProtocolB = PRT_NONE;			// 「使用しない」に戻す
				}
			} else {
				// キーボタンによりプロトコルを加減算する
				for ( nProtocolB; nProtocolB >= PRT_MVEN_SI; nProtocolB-- ) {
					SYS_DBG_TRACE("CheckVenderProtocol nProtocolB=%d,wTarget=%d\n",nProtocolB,hostData.wTarget);
					if ( nProtocolB == PRT_MVEN_SI ) {
						if( hostData.wTarget == PLC_TYPE_SS7 ) {
							break;
						}
					} else if ( nProtocolB == PRT_MVEN_FX ) {
						if( hostData.wTarget == PLC_TYPE_MIFX ) {
							break;
						}
					} else if ( nProtocolB <= PRT_MI_C24 ) {
						if( hostData.wTarget == PLC_TYPE_MIC24) {
							break;
						}
					} else if ( nProtocolB == PRT_CWAYF  ) {
						if ( hostData.wTarget >= PLC_TYPE_EJ1 && hostData.wTarget <= PLC_TYPE_E5xR_New) {
							break;
						}
					} else if ( nProtocolB == PRT_MVEN_RTU  ) {
						// 2006.12.05 安川のインバータおよびMP9xxシリーズ対応
						// 2007.01.09 Modbus RTU対応
						if( hostData.wTarget == PLC_TYPE_RTU || hostData.wTarget == PLC_TYPE_RTU_MP 
							|| ISMODBUS( hostData.wTarget ) ) {
							break;
						}
					// 2007.06.20 [NSV700] XtraDrive対応
					}else if( nProtocolB == PRT_MVEN_CWAY_XD ){
						if( hostData.wTarget == PLC_TYPE_XTRADRIVE ){
							break;
						}
					// 2007.08.07 [NSV700]三菱Qシリーズ対応
					}else if( nProtocolB == PRT_MVEN_MIQ_QNA ){
						if( hostData.wTarget == PLC_TYPE_MIQ_MC ){
							break;
						}
					// 2007.09.27	[NSV800]Rockwell DF1対応
					}else if( nProtocolB == PRT_MVEN_DF1_SLC ){
						if( ISDF1( hostData.wTarget ) ){
							break;
						}
					// 2008.04.22	[NSV700]横河FA-M3対応
					}else if( nProtocolB == PRT_MVEN_FA_M3 ){
						if( ISFA_M3( hostData.wTarget ) ){
							break;
						}
					}
				}
				
				if( nProtocolB < PRT_MVEN_SI ) {
//=========================================================================
//[NSV3 Porting] to remove Modem as per System Menu specification for NSV3
//=========================================================================
#ifndef _LINUX
					nProtocolB --;					// センサー設定は未サポート
#else
					nProtocolB-=2;
#endif
				}
			}
			break;

		// 2006.05.31	[NSV660]新温調対応
		case PRT_THERMO :
			// ホスト情報取得
			bRet = ExtGetHostName( NS_PORT_B_NUM, &hostData );
			if (bRet == FALSE) {			// ホスト情報取得失敗
				hostData.wTarget = PLC_TYPE_SERIAL;
			}
			if ( hostData.wTarget >= PLC_TYPE_EJ1 && hostData.wTarget <= PLC_TYPE_E5xR_New ) {
				if( nKeyBtn == KEY_BTN_DWN ) {
					nProtocolB++;
				}else{
					nProtocolB--;
				}
			}
			break;
			
		default :
			break;
		}

		SYS_DBG_TRACE("%d\n",nProtocolB);
		VLA_EvntWrite( SMEM_OM_SYS, AD_PORTB, 1, ( PSHORT )&nProtocolB );
		return (0);
		}

	return (1);
}

