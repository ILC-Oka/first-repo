/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2002								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvComuConf.cpp												*/
/* 処 理 概 要: 通信ユニット別プロファイル関連処理							*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/
#include "runv3commoninclude.h"
//#include "nsbs.h"

//#include <windows.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include "Run.h"
#include "ProtUserFuncRun.h"
#include "ComuConf.h"

/****************************************/
/*	デファイン定義						*/
/****************************************/

/****************************************/
/*	関数プロトタイプ宣言				*/
/****************************************/

/****************************************/
/*	外	部	宣	言						*/
/****************************************/
extern	FGW_INF sFgwInf;		// FinsGateway設定情報

/****************************************************************************/
/*モジュール名称: miGetProfieComuInf										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: プロファイル読み込み処理（三菱プロコンポート接続）		*/
/*呼 出 し 形 式: void miGetProfieComuInf(pvPnlHndl)						*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl	: ユーザ部品インターフェース構造体		*/
/*リ タ ー ン 値: なし														*/
/*機		  能: FgwHlk.iniから三菱用の設定を読み込んで$TRに設定する.		*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: FgwHlk.iniより、[MPRO]セクションに定義されている、通信	*/
/*				: 速度・FX-2PIFの使用有無を読み込んで、該当の$TRへ書き込む.	*/
/*				: シリアルポートA/Bそれぞれに対して実行する.				*/
/*				: ※2PIFの設定には、$TRは割り付いていない					*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: FGW_INF sFgwInf			: FinsGateway設定情報			*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/16:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void miGetProfieComuInf(void *pvPnlHndl)
{
	char	pBuf[256];
	char	cData[128];
	int		baud;

	long	lRet;
	ULONG	ulRet;


	// シリアルポートAの設定を取得
	GetIniData(CmuIni[22], pBuf);
	lRet = GetCsvDat(pBuf, cData, 1, 0);	// 通信速度取得

	baud = atoi( cData );
	sFgwInf.nMpro0_Sp = 4;	/* default 19200 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nMpro0_Sp = i;
			break;
		}
	}

	GetIniData(CmuIni[23], pBuf);			// 2PIFの設定取得
	if (*pBuf == 'E') {
		sFgwInf.nMpro0_2pif = 1;			// Enable
	}
	else {
		sFgwInf.nMpro0_2pif = 0;			// Disable
	}

	// シリアルポートBの設定を取得
	GetIniData(CmuIni[24], pBuf);
	lRet = GetCsvDat(pBuf, cData, 1, 0);	// 通信速度取得

	baud = atoi( cData );
	sFgwInf.nMpro1_Sp = 4;	/* default 19200 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nMpro1_Sp = i;
			break;
		}
	}

	GetIniData(CmuIni[25], pBuf);			// 2PIFの設定取得
	if (*pBuf == 'E') {
		sFgwInf.nMpro1_2pif = 1;			// Enable
	}
	else {
		sFgwInf.nMpro1_2pif = 0;			// Disable
	}

	/* イベントメモリへ書き出し */
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_AMPRO_SP, 1, (PSHORT)&sFgwInf.nMpro0_Sp);
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_AMPRO_2PIF, 1, (PSHORT)&sFgwInf.nMpro0_2pif);
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_BMPRO_SP, 1, (PSHORT)&sFgwInf.nMpro1_Sp);
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_BMPRO_2PIF, 1, (PSHORT)&sFgwInf.nMpro1_2pif);
}


/****************************************************************************/
/*モジュール名称: miSetProfieComuInf										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: プロファイル書き込み処理									*/
/*呼 出 し 形 式: void miSetProfieComuInf(pvPnlHndl, nPort)					*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl	: ユーザ部品インターフェース構造体		*/
/*				: short nPort		: 0:シリアルポートA / 1:シリアルポートB	*/
/*リ タ ー ン 値: なし														*/
/*機		  能: 三菱用の設定を$TRから読み込んでFgwHlk.iniに書き込み.		*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 三菱プロコンポート用の各$TRの値を読み出して、FgwHlk.ini	*/
/*				: へ保存する.												*/
/*				: 引数で指定されたポートのみ処理する.						*/
/*				: ※2PIFの設定には、$TRは割り付いていない					*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: FGW_INF sFgwInf			: FinsGateway設定情報			*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/16:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void miSetProfieComuInf(void *pvPnlHndl, short nPort)
{
	char	pBuf[256];

	SHORT	nRet;


	if (!nPort) {		// シリアルポートA
		// 通信速度
		nRet = VLA_EvntRead(SMEM_OM_SYS, AD_AMPRO_SP, 1, (PSHORT)&sFgwInf.nMpro0_Sp);
		sprintf(pBuf, "%d,8,1,O", baud_table[sFgwInf.nMpro0_Sp]);
		SetIniData(CmuIni[22], pBuf);

		// FX-2PIF
		nRet = VLA_EvntRead(SMEM_OM_SYS, AD_AMPRO_2PIF, 1, (PSHORT)&sFgwInf.nMpro0_2pif);
		if (nRet <= 0) {				// Readエラー
			sFgwInf.nMpro0_2pif = 0;	// 使用しないを設定
		}

		if (sFgwInf.nMpro0_2pif == 1) {
			SetIniData(CmuIni[23], "Enable");
		}
		else {
			SetIniData(CmuIni[23], "Disable");
		}
	}
	else if (nPort == 1) {		// シリアルポートB
		// 通信速度
		nRet = VLA_EvntRead(SMEM_OM_SYS, AD_BMPRO_SP, 1, (PSHORT)&sFgwInf.nMpro1_Sp);
		sprintf(pBuf, "%d,8,1,O", baud_table[sFgwInf.nMpro1_Sp]);
		SetIniData(CmuIni[24], pBuf);

		// FX-2PIF
		// FX-2PIF
		nRet = VLA_EvntRead(SMEM_OM_SYS, AD_BMPRO_2PIF, 1, (PSHORT)&sFgwInf.nMpro1_2pif);
		if (nRet <= 0) {				// Readエラー
			sFgwInf.nMpro1_2pif = 0;	// 使用しないを設定
		}

		if (sFgwInf.nMpro1_2pif == 1) {
			SetIniData(CmuIni[25], "Enable");
		}
		else {
			SetIniData(CmuIni[25], "Disable");
		}
	}
}

/****************************************************************************/
/*モジュール名称: thGetProfieComuInf										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: プロファイル読み込み処理（温度調節器接続）				*/
/*呼 出 し 形 式: void thGetProfieComuInf(pvPnlHndl)						*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl	: ユーザ部品インターフェース構造体		*/
/*リ タ ー ン 値: なし														*/
/*機		  能: FgwHlk.iniから温調の設定を読み込んで$TRに設定する.		*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: FgwHlk.iniより、[THERMO]セクションに定義されている、通信	*/
/*				: 速度読み込んで、該当の$TRへ書き込む.						*/
/*				: シリアルポートA/Bそれぞれに対して実行する.				*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: FGW_INF sFgwInf			: FinsGateway設定情報			*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 山本	  :03/03/05:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void thGetProfieComuInf(void *pvPnlHndl)
{
	char	pBuf[256];
	char	cData[128];
	long	lSp;
	int		baud;

	long	lRet;
	ULONG	ulRet;


	// シリアルポートAの設定を取得
	GetIniData(CmuIni[26], pBuf);
	lRet = GetCsvDat(pBuf, cData, 1, 0);	// 通信速度取得

	baud = atoi( cData );
	sFgwInf.nThermo0_Sp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nThermo0_Sp = i;
			break;
		}
	}

	// シリアルポートBの設定を取得
	GetIniData(CmuIni[27], pBuf);
	lRet = GetCsvDat(pBuf, cData, 1, 0);	// 通信速度取得

	baud = atoi( cData );
	sFgwInf.nThermo1_Sp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nThermo1_Sp = i;
			break;
		}
	}

	/* イベントメモリへ書き出し */
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_ATHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo0_Sp);
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_BTHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo1_Sp);
}


/****************************************************************************/
/*モジュール名称: thSetProfieComuInf										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: プロファイル書き込み処理									*/
/*呼 出 し 形 式: void thSetProfieComuInf(pvPnlHndl, nPort)					*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl	: ユーザ部品インターフェース構造体		*/
/*				: short nPort		: 0:シリアルポートA / 1:シリアルポートB	*/
/*リ タ ー ン 値: なし														*/
/*機		  能: 温調用の設定を$TRから読み込んでFgwHlk.iniに書き込み.		*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 温調用の各$TRの値を読み出して、FgwHlk.ini					*/
/*				: へ保存する.												*/
/*				: 引数で指定されたポートのみ処理する.						*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: FGW_INF sFgwInf			: FinsGateway設定情報			*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 山本	  :03/03/05:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void thSetProfieComuInf(void *pvPnlHndl, short nPort)
{
	char	pBuf[256];

	if (!nPort) {				// シリアルポートA
		// 通信速度
		VLA_EvntRead(SMEM_OM_SYS, AD_ATHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo0_Sp);
		sprintf(pBuf, "%d,7,2,E", baud_table[sFgwInf.nThermo0_Sp]);
		SetIniData(CmuIni[26], pBuf);
	}
	else if (nPort == 1) {		// シリアルポートB
		// 通信速度
		VLA_EvntRead(SMEM_OM_SYS, AD_BTHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo1_Sp);
		sprintf(pBuf, "%d,7,2,E", baud_table[sFgwInf.nThermo1_Sp]);
		SetIniData(CmuIni[27], pBuf);
	}
}

/****************************************************************************/
/*モジュール名称: memGetProfieComuInf										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: プロファイル読み込み処理（メモリリンク）					*/
/*呼 出 し 形 式: void memGetProfieComuInf(pvPnlHndl)						*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl	: ユーザ部品インターフェース構造体		*/
/*リ タ ー ン 値: なし														*/
/*機		  能: FgwHlk.iniからメモリリンクの設定を読み込んで$TRに設定する.*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: FgwHlk.iniより、[MEMLINK]セクションに定義されている、通信	*/
/*				: 速度読み込んで、該当の$TRへ書き込む.						*/
/*				: シリアルポートA/Bそれぞれに対して実行する.				*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: FGW_INF sFgwInf			: FinsGateway設定情報			*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 山本	  :03/04/16:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void memGetProfieComuInf(void *pvPnlHndl)
{
	char	pBuf[256];
	char	cData[128];
	long	lSp;
	int 	baud;

	long	lRet;
	ULONG	ulRet;

	// シリアルポートAの設定を取得
	GetIniData( CmuIni[28], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	baud = atoi( cData );
	sFgwInf.nMem0_Sp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nMem0_Sp = i;
			break;
		}
	}
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.nMem0_Dat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.nMem0_Stop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.nMem0_Prty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.nMem0_Prty = 1;
	else                        sFgwInf.nMem0_Prty = 0;

	GetIniData( CmuIni[29], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	if      ( cData[0] == 'H' ) sFgwInf.nMem0_Flow = 2;		/*Hard*/
	else if ( cData[0] == 'S' ) sFgwInf.nMem0_Flow = 1;		/*Soft*/
	else                        sFgwInf.nMem0_Flow = 0;		/*None*/

	GetIniData( CmuIni[30], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	if      ( cData[0] == 'Y' ) sFgwInf.nMem0_Res = 1;		/*Yes*/
	else                        sFgwInf.nMem0_Res = 0;		/*No*/

	// シリアルポートBの設定を取得
	GetIniData( CmuIni[31], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	baud = atoi( cData );
	sFgwInf.nMem1_Sp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nMem1_Sp = i;
			break;
		}
	}
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.nMem1_Dat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.nMem1_Stop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.nMem1_Prty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.nMem1_Prty = 1;
	else                        sFgwInf.nMem1_Prty = 0;

	GetIniData( CmuIni[32], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	if      ( cData[0] == 'H' ) sFgwInf.nMem1_Flow = 2;		/*Hard*/
	else if ( cData[0] == 'S' ) sFgwInf.nMem1_Flow = 1;		/*Soft*/
	else                        sFgwInf.nMem1_Flow = 0;		/*None*/

	GetIniData( CmuIni[33], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	if      ( cData[0] == 'Y' ) sFgwInf.nMem1_Res = 1;		/*Yes*/
	else                        sFgwInf.nMem1_Res = 0;		/*No*/

	/* イベントメモリへ書き出し */
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMEM_SP, 	1, (PSHORT)&sFgwInf.nMem0_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMEM_DAT, 	1, (PSHORT)&sFgwInf.nMem0_Dat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMEM_STOP, 	1, (PSHORT)&sFgwInf.nMem0_Stop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMEM_PARITY, 1, (PSHORT)&sFgwInf.nMem0_Prty );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMEM_FLOW, 	1, (PSHORT)&sFgwInf.nMem0_Flow );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMEM_RES, 	1, (PSHORT)&sFgwInf.nMem0_Res );

	VLA_EvntWrite( SMEM_OM_SYS, AD_BMEM_SP, 	1, (PSHORT)&sFgwInf.nMem1_Sp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMEM_DAT, 	1, (PSHORT)&sFgwInf.nMem1_Dat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMEM_STOP, 	1, (PSHORT)&sFgwInf.nMem1_Stop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMEM_PARITY, 1, (PSHORT)&sFgwInf.nMem1_Prty );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMEM_FLOW, 	1, (PSHORT)&sFgwInf.nMem1_Flow );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMEM_RES, 	1, (PSHORT)&sFgwInf.nMem1_Res );

}


/****************************************************************************/
/*モジュール名称: memSetProfieComuInf										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: プロファイル書き込み処理									*/
/*呼 出 し 形 式: void mmeSetProfieComuInf(pvPnlHndl, nPort)				*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl	: ユーザ部品インターフェース構造体		*/
/*				: short nPort		: 0:シリアルポートA / 1:シリアルポートB	*/
/*リ タ ー ン 値: なし														*/
/*機		  能: メモリリンク用の設定を$TRから読み込んでFgwHlk.iniに書込み.*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: メモリリンク用の各$TRの値を読み出して、FgwHlk.ini			*/
/*				: へ保存する.												*/
/*				: 引数で指定されたポートのみ処理する.						*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: FGW_INF sFgwInf			: FinsGateway設定情報			*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 山本	  :03/04/16:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void memSetProfieComuInf(void *pvPnlHndl, short nPort)
{
	char	pBuf[256];
	char			cParity;
	SHORT	nTimeOut;

	VLA_EvntRead( SMEM_OM_SYS, CmuCnf[1].lAddr, 1, &nTimeOut );
	nTimeOut *= 1000;

	if (!nPort) {		// シリアルポートA
		VLA_EvntRead( SMEM_OM_SYS, AD_AMEM_SP, 		1, (PSHORT)&sFgwInf.nMem0_Sp );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMEM_DAT, 	1, (PSHORT)&sFgwInf.nMem0_Dat );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMEM_STOP, 	1, (PSHORT)&sFgwInf.nMem0_Stop );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMEM_PARITY, 	1, (PSHORT)&sFgwInf.nMem0_Prty );

		/* 通信条件 */
		if( sFgwInf.nMem0_Prty == 1 ){
			cParity = 'E';
		}else if ( sFgwInf.nMem0_Prty == 2 ) {
			cParity = 'O';
		}else{
			cParity = 'N';
		}
		sprintf( pBuf, "%d,%d,%d,%C",
				baud_table[sFgwInf.nMem0_Sp], sFgwInf.nMem0_Dat, sFgwInf.nMem0_Stop, cParity );
		SetIniData( CmuIni[28], pBuf );
		
		/* フロー制御 */
		VLA_EvntRead(SMEM_OM_SYS, AD_AMEM_FLOW, 	1, (PSHORT)&sFgwInf.nMem0_Flow);
		if (sFgwInf.nMem0_Flow == 2) {
			SetIniData(CmuIni[29], "Hard");
		}else if (sFgwInf.nMem0_Flow == 1){
			SetIniData(CmuIni[29], "Soft");
		}else{
			SetIniData(CmuIni[29], "None");
		}
		
		/* レスポンス要／不要 */
		VLA_EvntRead(SMEM_OM_SYS, AD_AMEM_RES, 	1, (PSHORT)&sFgwInf.nMem0_Res);
		if (sFgwInf.nMem0_Res == 1) {
			SetIniData(CmuIni[30], "Yes");
		}else{
			SetIniData(CmuIni[30], "No");
		}

		/* [NSV871] タイムウアウト時間 */
		sprintf( pBuf, "%d", nTimeOut );
		SetIniData(CmuIni[72], pBuf);
	}
	else if (nPort == 1) {		// シリアルポートB
		VLA_EvntRead( SMEM_OM_SYS, AD_BMEM_SP, 		1, (PSHORT)&sFgwInf.nMem1_Sp );
		VLA_EvntRead( SMEM_OM_SYS, AD_BMEM_DAT, 	1, (PSHORT)&sFgwInf.nMem1_Dat );
		VLA_EvntRead( SMEM_OM_SYS, AD_BMEM_STOP, 	1, (PSHORT)&sFgwInf.nMem1_Stop );
		VLA_EvntRead( SMEM_OM_SYS, AD_BMEM_PARITY, 	1, (PSHORT)&sFgwInf.nMem1_Prty );

		/* 通信条件 */
		if( sFgwInf.nMem1_Prty == 1 ){
			cParity = 'E';
		}else if ( sFgwInf.nMem1_Prty == 2 ){
			cParity = 'O';
		}else{
			cParity = 'N';
		}
		sprintf( pBuf, "%d,%d,%d,%C",
				baud_table[sFgwInf.nMem1_Sp], sFgwInf.nMem1_Dat, sFgwInf.nMem1_Stop, cParity );
		SetIniData( CmuIni[31], pBuf );
		
		/* フロー制御 */
		VLA_EvntRead(SMEM_OM_SYS, AD_BMEM_FLOW, 	1, (PSHORT)&sFgwInf.nMem1_Flow);
		if (sFgwInf.nMem1_Flow == 2) {
			SetIniData(CmuIni[32], "Hard");
		}else if (sFgwInf.nMem1_Flow == 1){
			SetIniData(CmuIni[32], "Soft");
		}else{
			SetIniData(CmuIni[32], "None");
		}
		
		/* レスポンス要／不要 */
		VLA_EvntRead(SMEM_OM_SYS, AD_BMEM_RES, 	1, (PSHORT)&sFgwInf.nMem1_Res);
		if (sFgwInf.nMem1_Res == 1) {
			SetIniData(CmuIni[33], "Yes");
		}else{
			SetIniData(CmuIni[33], "No");
		}

		/* [NSV871] タイムウアウト時間 */
		sprintf( pBuf, "%d", nTimeOut );
		SetIniData(CmuIni[73], pBuf);
	}
}

/**
 * 新温調ユニットの設定を読み出す関数である。 \
 * FgwHlk.iniの[CWAYF]セクションの[ComSet]キーの値を読み出し \n
 * そこから通信速度を取り出して$TRに書き込む処理を行う。 \n
 * @param	void *pvPnlHndl \n
 * 			I: 部品ハンドルのポインタ \n
 * @return	NONE \n
 * @see		GetProfieComuInf() \n
 * @note	2006.05.11	[NSV660]新温調ユニット対応新規作成 \n
*/
void cwGetProfieComuInf(void *pvPnlHndl)
{
	char	pBuf[256];
	char	cData[128];
	long	lSp;
	int		baud;

	long	lRet;
	ULONG	ulRet;


	// シリアルポートAの設定を取得
	GetIniData(CmuIni[58], pBuf);
	lRet = GetCsvDat(pBuf, cData, 1, 0);	// 通信速度取得

	baud = atoi( cData );
	sFgwInf.nThermo0_Sp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nThermo0_Sp = i;
			break;
		}
	}

	// シリアルポートBの設定を取得
	GetIniData(CmuIni[59], pBuf);
	lRet = GetCsvDat(pBuf, cData, 1, 0);	// 通信速度取得

	baud = atoi( cData );
	sFgwInf.nThermo1_Sp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.nThermo1_Sp = i;
			break;
		}
	}

	/* イベントメモリへ書き出し */
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_ATHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo0_Sp);
	ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_BTHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo1_Sp);
}


/**
 * 新温調ユニットの設定を読み出す関数である。 \
 * FgwHlk.iniの[CWAYF]セクションの[ComSet]キーの値を読み出し \n
 * そこから通信速度を取り出して$TRに書き込む処理を行う。 \n
 * @param	void *pvPnlHndl \n
 * 			I:部品ハンドルのポインタ \n
 * @param	short nPort \n
 * 			I:ポート \n
 *			0:シリアルA \n
 *			1:シリアルB \n
 * @return	NONE \n
 * @see		SetProfieComuInf() \n
 * @note	2006.05.11	[NSV660]新温調ユニット対応新規作成 \n
*/
void cwSetProfieComuInf(void *pvPnlHndl, short nPort)
{
	char	pBuf[256];

	if (!nPort) {				// シリアルポートA
		// 通信速度
		VLA_EvntRead(SMEM_OM_SYS, AD_ATHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo0_Sp);
		sprintf(pBuf, "%d,7,2,E", baud_table[sFgwInf.nThermo0_Sp]);
		SetIniData(CmuIni[58], pBuf);
	}
	else if (nPort == 1) {		// シリアルポートB
		// 通信速度
		VLA_EvntRead(SMEM_OM_SYS, AD_BTHERMO_SP, 1, (PSHORT)&sFgwInf.nThermo1_Sp);
		sprintf(pBuf, "%d,7,2,E", baud_table[sFgwInf.nThermo1_Sp]);
		SetIniData(CmuIni[59], pBuf);
	}
}
