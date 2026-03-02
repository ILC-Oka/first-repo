/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2006								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mltComuConf.cpp												*/
/* 処 理 概 要: マルチベンダ通信用プロファイル関連処理						*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/
#include "runv3commoninclude.h"
//#include "nsbs.h"
//
//#include <windows.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include "Run.h"
#include "ProtUserFuncRun.h"
#include "nsconst.h"
#include "ComuConf.h"

/****************************************/
/*	デファイン定義						*/
/****************************************/
#define SYS_DBG_PRINT   0  ///< エラー情報出力用
#if SYS_DBG_PRINT
//#include <LIB/appdbg.h>
//#define SCREENSAVER_TRACE appdbg_printf
#define SYS_DBG_TRACE printf
#else
#define SYS_DBG_TRACE noFunc
#endif

/****************************************/
/*	関数プロトタイプ宣言				*/
/****************************************/

/****************************************/
/*	外	部	宣	言						*/
/****************************************/

/* ========================================================================= */
/**
* システムメニュー通信設定処理 \n
* マルチベンダ用プロファイル（FgwHlk.ini）からの[MVEN0/MEVN1]セクションに定義\n
* されている通信設定情報を読み込み該当の$TRへ情報を書き込む
* 
* @param	 void *pvPnlHndl	:ユーザ部品インターフェース構造体
*
* @return	 NONE
* @see	GetProfieComuInf()
* @note 	2006.02.13 [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ対応
* @todo 1.	2006.06.19 [NSV660] 計算機リンク対応
* @todo 2.	2006.08.24 [NSV670] YASUKAWA Memobus RTU対応
* @todo 3.	2007.06.20 [NSV700] XtraDrive
* @todo 4.	2007.08.07 [NSV700] 三菱Qシリーズ（MCプロトコル）対応
* @todo 5.	2007.09.27 [NSV800] Rockwell DF1対応
* @todo 6.	2008.04.21 [NSV700] 横河FA-M3対応
*
*/
void mltGetProfieComuInf( void *pvPnlHndl )
{
	char	pBuf[256]		 = {0};
	char	cData[128]		 = {0};
	long	lSp				 = 0;
	int 	baud			 = 0;
	short	nBackCol		 = 0;
	short	nCtrl			 = 0;
	long	lRet			 = 0;
	ULONG	ulRet			 = 0;

	memset(&sFgwInf.stMven0,0,sizeof(MVEN_INF));
	memset(&sFgwInf.stMven1,0,sizeof(MVEN_INF));

	////////////////////////////////////////////////////////////////
	// シリアルポートAの設定を取得
	GetIniData( CmuIni[40], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	baud = atoi( cData );
	sFgwInf.stMven0.nSp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.stMven0.nSp = i;
			break;
		}
	}
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.stMven0.nDat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.stMven0.nStop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.stMven0.nPrty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.stMven0.nPrty = 1;
	else                        sFgwInf.stMven0.nPrty = 0;

	GetIniData( CmuIni[41], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	
	if( cData[0] == 'S' ){
		sFgwInf.stMven0.nCpuType = configdata::SIEMENS_S7;
	}
	// 2006.06.19	todo 1.
	else if( cData[2] == 'F' ){
		sFgwInf.stMven0.nCpuType = configdata::MELSEC_FX;
	}
	// 2006.08.24	todo 2. [NSV670] Memobus RTU対応
	else if( strcmp( cData, CPU_TYPE_GEN_MEMOBUS ) == 0 ){
		sFgwInf.stMven0.nCpuType = configdata::MEMOBUS_RTU;

	// todo 3. 2007.06.20 [NSV700]XtraDrive( GEN_CWAYF_XD )
	}else if( strcmp( cData, CPU_TYPE_GEN_CWAYF_XD ) == 0  ){
		sFgwInf.stMven0.nCpuType = configdata::XTRADRIVE;
	}
	// todo 4.	2007.08.07 [NSV700] 三菱Qシリーズ（MCプロトコル）対応
	else if( strcmp( cData, CPU_TYPE_GEN_MIQ_QNA ) == 0 ){
		sFgwInf.stMven0.nCpuType = configdata::MELSEC_Q_MC;
	}
	// todo 5.	2007.09.27 [NSV800] Rockwell DF1対応
	else if( strcmp( cData, CPU_TYPE_GEN_DF1_SLC ) == 0 ){
		sFgwInf.stMven0.nCpuType = configdata::DF1_SLC;
	}
	else if( strcmp( cData, CPU_TYPE_GEN_DF1_PLC5 ) == 0 ){
		sFgwInf.stMven0.nCpuType = configdata::DF1_PLC5;
	}
	else if( strcmp( cData, CPU_TYPE_GEN_DF1_CTRL_COMPACT ) == 0 ){
		sFgwInf.stMven0.nCpuType = configdata::DF1_CTRL_COMPACT;
	}
	// todo 6.	2008.04.21 [NSV700] 横河FA-M3対応
	else if( strcmp( cData, CPU_TYPE_GEN_YOKOGAWA_CLINK ) == 0 ){
		sFgwInf.stMven0.nCpuType = configdata::YOKOGAWA_FA_M3;
	}
	else{
		sFgwInf.stMven0.nCpuType = configdata::MELSEC_A_C24;
	}

	if( cData[2] == 'F' ){
		nBackCol = 7; nCtrl=0;	// FXは表示のみ

	// 2006.06.19	todo 1.
	}else if ( cData[2] == 'A' ){
		nBackCol = 7; nCtrl=0;		// 三菱計算機リンクは表示のみ
	}else{ 
		nBackCol = 15;nCtrl=1;		// その他入力可能
	}	

SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] Barcode(%d,%d,%d,%d) Cpu(%D)\n",sFgwInf.stMven0.nSp,sFgwInf.stMven0.nDat,
sFgwInf.stMven0.nStop,sFgwInf.stMven0.nPrty,sFgwInf.stMven0.nCpuType);

	// 2006.06.19	todo 1.
	if( sFgwInf.stMven0.nCpuType==configdata::MELSEC_FX || sFgwInf.stMven0.nCpuType==configdata::MELSEC_A_C24 ) {
		// 三菱FX/計算機リンク情報取得
		GetIniData( CmuIni[44], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_FX.nMcalNo = (int)strtol( cData, NULL, 16 );
		GetIniData( CmuIni[45], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_FX.nMcpuNo = (int)strtol( cData, NULL, 16 );
		GetIniData( CmuIni[60], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_FX.nMessageWait = (int)strtol( cData, NULL, 16 );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] McalNo(%d) McpuNo(%d)\n",sFgwInf.stMven0.data.stCpu_FX.nMcalNo,
sFgwInf.stMven0.data.stCpu_FX.nMcpuNo);
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MCPUNO_CLR, 1, (PSHORT)&nBackCol );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MCPUNO_INP, 1, (PSHORT)&nCtrl );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_MCPUNO_CLR, 1, (PSHORT)&nBackCol );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] nBackCol(%d:%d) nCtrl(%d:%d)\n",AD_AMVEN_MCPUNO_CLR,nBackCol,AD_AMVEN_MCPUNO_INP,nCtrl);
	// 2006.06.19	todo 1.
	} else if(sFgwInf.stMven0.nCpuType==configdata::SIEMENS_S7) {	// Siemens専用情報取得
		GetIniData( CmuIni[48], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PT = atoi( cData );
		GetIniData( CmuIni[49], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PLC = atoi( cData );
		GetIniData( CmuIni[50], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_MAX = atoi( cData );
		GetIniData( CmuIni[51], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_SI.nSlotNo_CPU = atoi( cData );
		GetIniData( CmuIni[52], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven0.data.stCpu_SI.nRackNo_PLC = atoi( cData );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] MPIAddr_PT(%d) MPIAddr_PLC(%d) MPIAddr_MAX(%d) SlotNo_CPU(%d) RackNo_PLC(%d)\n",
sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PT,sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PLC,
sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_MAX,sFgwInf.stMven0.data.stCpu_SI.nSlotNo_CPU,sFgwInf.stMven0.data.stCpu_SI.nRackNo_PLC);
		
	// todo 5. RockWell DF1 シリアルポートA エラーチェック情報を取得
	}else if( ISDF1( sFgwInf.stMven0.nCpuType ) ){
		// DF1用通信設定読み出し関数
		mltGetProfieComuInfForDF1( pvPnlHndl, SERIAL_PORTA );
	// 2008.04.21	todo 6. 横河FA-M3専用情報取得
	} else if(sFgwInf.stMven0.nCpuType==configdata::YOKOGAWA_FA_M3) {
		GetIniData( CmuIni[68], pBuf );
		if( strcmp( pBuf, SUM_CHK_NONE ) == 0 ){
			// NONEの場合0を書き込み
			sFgwInf.stMven0.data.stCpu_FA_M3.nErrCheck = 0;		// なし(NONE)
		}
		else{	// NONE以外はエラーでもBCCとしておく
			sFgwInf.stMven0.data.stCpu_FA_M3.nErrCheck = 1;		// あり(BCC)
		}
		GetIniData( CmuIni[69], pBuf );
		if( strcmp( pBuf, TERMINATOR_NONE ) == 0 ){
			// NONEの場合0を書き込み
			sFgwInf.stMven0.data.stCpu_FA_M3.nTerminator = 0;	// なし(NONE)
		}
		else{	// NONE以外はエラーでもCRとしておく
			sFgwInf.stMven0.data.stCpu_FA_M3.nTerminator = 1;	// あり(CR)
		}
	}
	
	////////////////////////////////////////////////////////////////
	// シリアルポートBの設定を取得
	GetIniData( CmuIni[42], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	baud = atoi( cData );
	sFgwInf.stMven1.nSp = 3;	/* default 9600 bps */
	for(int i=1;baud_table[i] != 0;i++){
		if(baud == baud_table[i]){
			sFgwInf.stMven1.nSp = i;
			break;
		}
	}
	GetCsvDat( pBuf, cData, 2, 0 );
	sFgwInf.stMven1.nDat = atoi( cData );
	GetCsvDat( pBuf, cData, 3, 0 );
	sFgwInf.stMven1.nStop = atoi( cData );
	GetCsvDat( pBuf, cData, 4, 0 );
	if      ( cData[0] == 'O' ) sFgwInf.stMven1.nPrty = 2;
	else if ( cData[0] == 'E' ) sFgwInf.stMven1.nPrty = 1;
	else                        sFgwInf.stMven1.nPrty = 0;

	// Siemens:SI / 三菱FX:MIFX / 三菱A:MIA...
	GetIniData( CmuIni[43], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	if( cData[0] == 'S' ){
		sFgwInf.stMven1.nCpuType = configdata::SIEMENS_S7;
	}
	// 2006.06.19	todo 1.
	else if( cData[2] == 'F' ){
		sFgwInf.stMven1.nCpuType = configdata::MELSEC_FX;
	}
	// 2006.08.24	todo 2. [NSV670] Memobus RTU対応
	else if( strcmp( cData, CPU_TYPE_GEN_MEMOBUS ) == 0 ){
		sFgwInf.stMven1.nCpuType = configdata::MEMOBUS_RTU;

	// todo 3. 2007.06.20	[NSV700]XtraDrive( GEN_CWAYF_XD )
	}else if( strcmp( cData, CPU_TYPE_GEN_CWAYF_XD ) == 0  ){
		sFgwInf.stMven1.nCpuType = configdata::XTRADRIVE;
	}
	// todo 4.	2007.08.07 [NSV700] 三菱Qシリーズ（MCプロトコル）対応
	else if( strcmp( cData, CPU_TYPE_GEN_MIQ_QNA ) == 0  ){
		sFgwInf.stMven1.nCpuType = configdata::MELSEC_Q_MC;
	}
	// todo 5.	2007.09.27 [NSV800] Rockwell DF1対応
	else if( strcmp( cData, CPU_TYPE_GEN_DF1_SLC ) == 0 ){
		sFgwInf.stMven1.nCpuType = configdata::DF1_SLC;
	}
	else if( strcmp( cData, CPU_TYPE_GEN_DF1_PLC5 ) == 0 ){
		sFgwInf.stMven1.nCpuType = configdata::DF1_PLC5;
	}
	else if( strcmp( cData, CPU_TYPE_GEN_DF1_CTRL_COMPACT ) == 0 ){
		sFgwInf.stMven1.nCpuType = configdata::DF1_CTRL_COMPACT;
	}
	// todo 6.	2008.04.21 [NSV700] 横河FA-M3対応
	else if( strcmp( cData, CPU_TYPE_GEN_YOKOGAWA_CLINK ) == 0 ){
		sFgwInf.stMven1.nCpuType = configdata::YOKOGAWA_FA_M3;
	}
	else{
		sFgwInf.stMven1.nCpuType = configdata::MELSEC_A_C24;
	}

	if( cData[2] == 'F' ){
		nBackCol = 7; nCtrl=0;	// FXは表示のみ

	// 2006.06.19	todo 1.
	}else if ( cData[2] == 'A' ){
		nBackCol = 7; nCtrl=0;		// 三菱計算機リンクは表示のみ
	}else{ 
		nBackCol = 15;nCtrl=1;		// その他入力可能
	}	

SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] Barcode(%d,%d,%d,%d) Cpu(%D)\n",sFgwInf.stMven1.nSp,sFgwInf.stMven1.nDat,
sFgwInf.stMven1.nStop,sFgwInf.stMven1.nPrty,sFgwInf.stMven1.nCpuType);

	// 2006.06.19	todo 1.
	if( sFgwInf.stMven1.nCpuType==configdata::MELSEC_FX || sFgwInf.stMven1.nCpuType==configdata::MELSEC_A_C24 ) {
		// 三菱FX専用情報取得
		GetIniData( CmuIni[46], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_FX.nMcalNo = (int)strtol( cData, NULL, 16 );
		GetIniData( CmuIni[47], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_FX.nMcpuNo = (int)strtol( cData, NULL, 16 );
		GetIniData( CmuIni[61], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_FX.nMessageWait = (int)strtol( cData, NULL, 16 );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] McalNo(%d) McpuNo(%d)\n",sFgwInf.stMven1.data.stCpu_FX.nMcalNo,
sFgwInf.stMven1.data.stCpu_FX.nMcpuNo);
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MCPUNO_CLR, 1, (PSHORT)&nBackCol );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MCPUNO_INP, 1, (PSHORT)&nCtrl );
	// Siemens専用情報取得
	} else if(sFgwInf.stMven1.nCpuType==configdata::SIEMENS_S7) {
		GetIniData( CmuIni[53], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PT = atoi( cData );
		GetIniData( CmuIni[54], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PLC = atoi( cData );
		GetIniData( CmuIni[55], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_MAX = atoi( cData );
		GetIniData( CmuIni[56], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_SI.nSlotNo_CPU = atoi( cData );
		GetIniData( CmuIni[57], pBuf );
		GetCsvDat( pBuf, cData, 1, 0 );
		sFgwInf.stMven1.data.stCpu_SI.nRackNo_PLC = atoi( cData );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] MPIAddr_PT(%d) MPIAddr_PLC(%d) MPIAddr_MAX(%d) SlotNo_CPU(%d) RackNo_PLC(%d)\n",
sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PT,sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PLC,
sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_MAX,sFgwInf.stMven1.data.stCpu_SI.nSlotNo_CPU,sFgwInf.stMven1.data.stCpu_SI.nRackNo_PLC);
		
	// todo 5. RockWell DF1 シリアルポートB エラーチェック情報を取得
	}else if( ISDF1( sFgwInf.stMven1.nCpuType ) ){
		// DF1用通信設定読み出し関数
		mltGetProfieComuInfForDF1( pvPnlHndl, SERIAL_PORTB );
	// 2008.04.21	todo 6. 横河FA-M3専用情報取得
	} else if(sFgwInf.stMven1.nCpuType==configdata::YOKOGAWA_FA_M3) {
		GetIniData( CmuIni[70], pBuf );
		if( strcmp( pBuf, SUM_CHK_NONE ) == 0 ){
			// NONEの場合0を書き込み
			sFgwInf.stMven1.data.stCpu_FA_M3.nErrCheck = 0;		// なし(NONE)
		}
		else{	// NONE以外はエラーでもBCCとしておく
			sFgwInf.stMven1.data.stCpu_FA_M3.nErrCheck = 1;		// あり(BCC)
		}
		GetIniData( CmuIni[71], pBuf );
		if( strcmp( pBuf, TERMINATOR_NONE ) == 0 ){
			// NONEの場合0を書き込み
			sFgwInf.stMven1.data.stCpu_FA_M3.nTerminator = 0;	// なし(NONE)
		}
		else{	// NONE以外はエラーでもCRとしておく
			sFgwInf.stMven1.data.stCpu_FA_M3.nTerminator = 1;	// あり(CR)
		}
	}
	
	/* イベントメモリへ書き出し */
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_SP, 	1, (PSHORT)&sFgwInf.stMven0.nSp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_DAT, 	1, (PSHORT)&sFgwInf.stMven0.nDat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_STOP, 	1, (PSHORT)&sFgwInf.stMven0.nStop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_PARITY, 1, (PSHORT)&sFgwInf.stMven0.nPrty );
	VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_CPU, 	1, (PSHORT)&sFgwInf.stMven0.nCpuType );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] Barcode ($TR%d,$TR%d,$TR%d,$TR%d) Cpu($TR%d)\n",AD_AMVEN_SP,AD_AMVEN_DAT,AD_AMVEN_STOP,
AD_AMVEN_PARITY,AD_AMVEN_CPU);
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] Barcode(%d,%d,%d,%d) Cpu(%D)\n",sFgwInf.stMven0.nSp,sFgwInf.stMven0.nDat,
sFgwInf.stMven0.nStop,sFgwInf.stMven0.nPrty,sFgwInf.stMven0.nCpuType);

	
	////////////////////////////////////////////////////////////////////////
	// マルチベンダ関連 特殊処理
	
	// 2006.06.19	todo 1.
	if( sFgwInf.stMven0.nCpuType==configdata::MELSEC_FX || sFgwInf.stMven0.nCpuType==configdata::MELSEC_A_C24 ) {
		// 三菱FX専用情報取得
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MCALNO, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FX.nMcalNo );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MCPUNO, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FX.nMcpuNo );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MESSAGEWAIT, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FX.nMessageWait );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] McalNo($TR%d) McpuNo($TR%d)\n",AD_AMVEN_MCALNO,AD_AMVEN_MCPUNO);
	// Siemens専用情報取得
	} else if(sFgwInf.stMven0.nCpuType==configdata::SIEMENS_S7) {
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MPIADDRPT, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PT );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MPIADDRPLC, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PLC );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_MPIADDRMAX, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_MAX );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_SLOTNO, 		1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nSlotNo_CPU );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_RACKNO, 		1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nRackNo_PLC );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] MPIAddr_PT($TR%d) MPIAddr_PLC($TR%d) MPIAddr_MAX($TR%d) SlotNo_CPU($TR%d) RackNo_PLC($TR%d)\n",
AD_AMVEN_MPIADDRPT,AD_AMVEN_MPIADDRPLC,AD_AMVEN_MPIADDRMAX,AD_AMVEN_SLOTNO,AD_AMVEN_RACKNO);
	// 2008.04.21	todo 6. 横河FA-M3専用情報取得
	} else if(sFgwInf.stMven0.nCpuType==configdata::YOKOGAWA_FA_M3) {
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_ERRCHECK, 		1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FA_M3.nErrCheck );
		VLA_EvntWrite( SMEM_OM_SYS, AD_AMVEN_TERMINATOR, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FA_M3.nTerminator );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN0] nErrCheck($TR%d) nTerminator($TR%d)\n",AD_AMVEN_ERRCHECK,AD_AMVEN_TERMINATOR);
	}

	VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_SP, 	1, (PSHORT)&sFgwInf.stMven1.nSp );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_DAT, 	1, (PSHORT)&sFgwInf.stMven1.nDat );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_STOP, 	1, (PSHORT)&sFgwInf.stMven1.nStop );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_PARITY, 1, (PSHORT)&sFgwInf.stMven1.nPrty );
	VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_CPU, 	1, (PSHORT)&sFgwInf.stMven1.nCpuType );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] Barcode ($TR%d,$TR%d,$TR%d,$TR%d) Cpu($TR%d)\n",AD_BMVEN_SP,AD_BMVEN_DAT,AD_BMVEN_STOP,
AD_BMVEN_PARITY,AD_BMVEN_CPU);
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] Barcode(%d,%d,%d,%d) Cpu(%D)\n",sFgwInf.stMven1.nSp,sFgwInf.stMven1.nDat,
sFgwInf.stMven1.nStop,sFgwInf.stMven1.nPrty,sFgwInf.stMven1.nCpuType);
	
	// 2006.06.19	todo 1.
	if( sFgwInf.stMven1.nCpuType==configdata::MELSEC_FX || sFgwInf.stMven1.nCpuType==configdata::MELSEC_A_C24 ) {
			// 三菱FX専用情報取得
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MCALNO, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FX.nMcalNo );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MCPUNO, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FX.nMcpuNo );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MESSAGEWAIT, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FX.nMessageWait );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] McalNo($TR%d) McpuNo($TR%d)\n",AD_BMVEN_MCALNO,AD_BMVEN_MCPUNO);
	// Siemens専用情報取得
	} else if(sFgwInf.stMven1.nCpuType==configdata::SIEMENS_S7) {
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MPIADDRPT, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PT );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MPIADDRPLC, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PLC );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_MPIADDRMAX, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_MAX );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_SLOTNO, 		1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nSlotNo_CPU );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_RACKNO, 		1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nRackNo_PLC );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] MPIAddr_PT($TR%d) MPIAddr_PLC($TR%d) MPIAddr_MAX($TR%d) SlotNo_CPU($TR%d) RackNo_PLC($TR%d)\n",
AD_BMVEN_MPIADDRPT,AD_BMVEN_MPIADDRPLC,AD_BMVEN_MPIADDRMAX,AD_BMVEN_SLOTNO,AD_BMVEN_RACKNO);
	// 2008.04.21	todo 6. 横河FA-M3専用情報取得
	} else if(sFgwInf.stMven1.nCpuType==configdata::YOKOGAWA_FA_M3) {
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_ERRCHECK, 		1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FA_M3.nErrCheck );
		VLA_EvntWrite( SMEM_OM_SYS, AD_BMVEN_TERMINATOR, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FA_M3.nTerminator );
SYS_DBG_TRACE("mltGetProfieComuInf[MVEN1] nErrCheck($TR%d) nTerminator($TR%d)\n",AD_BMVEN_ERRCHECK,AD_BMVEN_TERMINATOR);
	}
}


/* ========================================================================= */
/**
* システムメニュー通信設定処理 \n
* マルチベンダ用の各$TRの値を読出し、プロファイル（FgwHlk.ini）の[MVEN0/MEVN1]
* セクションに通信設定情報を書き込む
* 
* @param	 void *pvPnlHndl	: ユーザ部品インターフェース構造体
* @param	 short nPort		: 0:シリアルポートA / 1:シリアルポートB
*
* @return	 NONE
* @see	GetProfieComuInf()
* @note 	2006.02.13 [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ対応
* @todo 1.	2006.06.19 [NSV660] 計算機リンク対応
* @todo 2.	2007.10.13 [NSV700E] RockWell DF1対応
* @todo 3.	2008.04.21 [NSV700] 横河FA-M3対応
*
*/
void mltSetProfieComuInf(void *pvPnlHndl, short nPort)
{
	char	pBuf[256]	 = {0};
	char	cParity		 = 0;
	char	cData[128]	 = {0};

	if (!nPort) {		// シリアルポートA
		
		VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_SP, 	1, (PSHORT)&sFgwInf.stMven0.nSp );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_DAT, 	1, (PSHORT)&sFgwInf.stMven0.nDat );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_STOP, 	1, (PSHORT)&sFgwInf.stMven0.nStop );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_PARITY, 1, (PSHORT)&sFgwInf.stMven0.nPrty );
		VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_CPU, 	1, (PSHORT)&sFgwInf.stMven0.nCpuType );
	
		/* 通信条件 */
		if( sFgwInf.stMven0.nPrty == 1 ){
			cParity = 'E';
		}else if ( sFgwInf.stMven0.nPrty == 2 ) {
			cParity = 'O';
		}else{
			cParity = 'N';
		}
		sprintf( pBuf, "%d,%d,%d,%c",
				baud_table[sFgwInf.stMven0.nSp], sFgwInf.stMven0.nDat, sFgwInf.stMven0.nStop , cParity );
		SetIniData( CmuIni[40], pBuf );

		// 2006.06.19	todo 1.
		if( sFgwInf.stMven0.nCpuType==configdata::MELSEC_FX || sFgwInf.stMven0.nCpuType==configdata::MELSEC_A_C24 ) {
				// 三菱FX専用情報取得
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_MCALNO, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FX.nMcalNo );
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_MCPUNO, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FX.nMcpuNo );
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_MESSAGEWAIT, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FX.nMessageWait );
			// ※変更しない			SetIniData(CmuIni[41], "MIFX");
			sprintf( cData, "%X", sFgwInf.stMven0.data.stCpu_FX.nMcalNo );
			SetIniData(CmuIni[44], cData);
			sprintf( cData, "%X", sFgwInf.stMven0.data.stCpu_FX.nMcpuNo );
			SetIniData(CmuIni[45], cData);
			sprintf( cData, "%X", sFgwInf.stMven0.data.stCpu_FX.nMessageWait );
			SetIniData(CmuIni[60], cData);
		// 2006.06.19	todo 1.
		} else if(sFgwInf.stMven0.nCpuType==configdata::SIEMENS_S7) {	// Siemens専用情報取得
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_MPIADDRPT, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PT );
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_MPIADDRPLC, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PLC );
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_MPIADDRMAX, 	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_MAX );
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_SLOTNO, 		1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nSlotNo_CPU );
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_RACKNO, 		1, (PSHORT)&sFgwInf.stMven0.data.stCpu_SI.nRackNo_PLC );
			//	※変更しない		SetIniData(CmuIni[41], "SI");
			sprintf( cData, "%d", sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PT );
			SetIniData(CmuIni[48], cData);
			sprintf( cData, "%d", sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_PLC );
			SetIniData(CmuIni[49], cData);
			sprintf( cData, "%d", sFgwInf.stMven0.data.stCpu_SI.nMPIAddr_MAX );
			SetIniData(CmuIni[50], cData);
			sprintf( cData, "%d", sFgwInf.stMven0.data.stCpu_SI.nSlotNo_CPU );
			SetIniData(CmuIni[51], cData);
			sprintf( cData, "%d", sFgwInf.stMven0.data.stCpu_SI.nRackNo_PLC );
			SetIniData(CmuIni[52], cData);
			
		// todo 2. RockWell DF1 エラーチェック情報を書き込み
		}else if( ISDF1( sFgwInf.stMven0.nCpuType ) ){
			// DF1用通信設定書き込み関数
			mltSetProfieComuInfForDF1( pvPnlHndl, nPort );
		// 2008.04.21	todo 3. 横河FA-M3専用情報取得
		} else if(sFgwInf.stMven0.nCpuType==configdata::YOKOGAWA_FA_M3) {
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_ERRCHECK,	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FA_M3.nErrCheck );
			VLA_EvntRead( SMEM_OM_SYS, AD_AMVEN_TERMINATOR,	1, (PSHORT)&sFgwInf.stMven0.data.stCpu_FA_M3.nTerminator );
			// 読み出した値が1(=BCC)の場合
			if( sFgwInf.stMven0.data.stCpu_FA_M3.nErrCheck == 1 ){
				SetIniData( CmuIni[68], (char*)SUM_CHK_BCC );
			}else{
				SetIniData( CmuIni[68], (char*)SUM_CHK_NONE );
			}
			// 読み出した値が1(=CR)の場合
			if( sFgwInf.stMven0.data.stCpu_FA_M3.nTerminator == 1 ){
				SetIniData( CmuIni[69], (char*)TERMINATOR_CR );
			}else{
				SetIniData( CmuIni[69], (char*)TERMINATOR_NONE );
			}
		}
	}
	else if (nPort == 1) {		// シリアルポートB
		
		VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_SP, 	1, (PSHORT)&sFgwInf.stMven1.nSp );
		VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_DAT, 	1, (PSHORT)&sFgwInf.stMven1.nDat );
		VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_STOP, 	1, (PSHORT)&sFgwInf.stMven1.nStop );
		VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_PARITY, 1, (PSHORT)&sFgwInf.stMven1.nPrty );
		VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_CPU, 	1, (PSHORT)&sFgwInf.stMven1.nCpuType );
	
		/* 通信条件 */
		if( sFgwInf.stMven1.nPrty == 1 ){
			cParity = 'E';
		}else if ( sFgwInf.stMven1.nPrty == 2 ) {
			cParity = 'O';
		}else{
			cParity = 'N';
		}
		sprintf( pBuf, "%d,%d,%d,%c",
				baud_table[sFgwInf.stMven1.nSp], sFgwInf.stMven1.nDat, sFgwInf.stMven1.nStop , cParity );
		SetIniData( CmuIni[42], pBuf );
		
		// 2006.06.19	todo 1. 三菱FX専用情報取得
		if( sFgwInf.stMven1.nCpuType==configdata::MELSEC_FX || sFgwInf.stMven1.nCpuType==configdata::MELSEC_A_C24 ) {
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_MCALNO, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FX.nMcalNo );
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_MCPUNO, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FX.nMcpuNo );
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_MESSAGEWAIT, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FX.nMessageWait );
			// ※変更しない			SetIniData(CmuIni[43], "MIFX");
			sprintf( cData, "%X", sFgwInf.stMven1.data.stCpu_FX.nMcalNo );
			SetIniData(CmuIni[46], cData);
			sprintf( cData, "%X", sFgwInf.stMven1.data.stCpu_FX.nMcpuNo );
			SetIniData(CmuIni[47], cData);
			sprintf( cData, "%X", sFgwInf.stMven1.data.stCpu_FX.nMessageWait );
			SetIniData(CmuIni[61], cData);
		
		// Siemens専用情報取得
		}else if( sFgwInf.stMven1.nCpuType == configdata::SIEMENS_S7 ){
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_MPIADDRPT, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PT );
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_MPIADDRPLC, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PLC );
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_MPIADDRMAX, 	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_MAX );
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_SLOTNO, 		1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nSlotNo_CPU );
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_RACKNO, 		1, (PSHORT)&sFgwInf.stMven1.data.stCpu_SI.nRackNo_PLC );
			// ※変更しない			SetIniData(CmuIni[43], "SI");
			sprintf( cData, "%d", sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PT );
			SetIniData(CmuIni[53], cData);
			sprintf( cData, "%d", sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_PLC );
			SetIniData(CmuIni[54], cData);
			sprintf( cData, "%d", sFgwInf.stMven1.data.stCpu_SI.nMPIAddr_MAX );
			SetIniData(CmuIni[55], cData);
			sprintf( cData, "%d", sFgwInf.stMven1.data.stCpu_SI.nSlotNo_CPU );
			SetIniData(CmuIni[56], cData);
			sprintf( cData, "%d", sFgwInf.stMven1.data.stCpu_SI.nRackNo_PLC );
			SetIniData(CmuIni[57], cData);

		// todo 2. RockWell DF1 エラーチェック情報を書き込み
		}else if( ISDF1( sFgwInf.stMven1.nCpuType ) ){
			// DF1用通信設定書き込み関数
			mltSetProfieComuInfForDF1( pvPnlHndl, nPort );
		// 2008.04.21	todo 3. 横河FA-M3専用情報取得
		} else if(sFgwInf.stMven1.nCpuType==configdata::YOKOGAWA_FA_M3) {
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_ERRCHECK,	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FA_M3.nErrCheck );
			VLA_EvntRead( SMEM_OM_SYS, AD_BMVEN_TERMINATOR,	1, (PSHORT)&sFgwInf.stMven1.data.stCpu_FA_M3.nTerminator );
			// 読み出した値が1(=BCC)の場合
			if( sFgwInf.stMven1.data.stCpu_FA_M3.nErrCheck == 1 ){
				SetIniData( CmuIni[70], (char*)SUM_CHK_BCC );
			}else{
				SetIniData( CmuIni[70], (char*)SUM_CHK_NONE );
			}
			// 読み出した値が1(=CR)の場合
			if( sFgwInf.stMven1.data.stCpu_FA_M3.nTerminator == 1 ){
				SetIniData( CmuIni[71], (char*)TERMINATOR_CR );
			}else{
				SetIniData( CmuIni[71], (char*)TERMINATOR_NONE );
			}
		}


	}
}


///////////////////////////////////////////////////////////////////////////////
/**
* DF1用通信設定処理 \n
* DF1のみの通信設定を読み出す。
* 
* @param	 void *pvPnlHndl
*					I:ユーザ部品インターフェース構造体
* @param	 short nPortNo
*					I:ポート種別（0:ポートA １:ポートB）
*
* @return	NONE
* @see		mltGetProfieComuInf()
* @note 	2007.11.30 [NSV700E] Rockwell DF1対応
*
*/
void mltGetProfieComuInfForDF1( void* pvPnlHndl, short nPortNo )
{
	if( !pvPnlHndl || ( nPortNo < 0 || nPortNo > 2 ) ){
		return;
	}

	char	pBuf[256]		 = {0};
	char	cData[128]		 = {0};
	int		nErrorCheckNo = ( nPortNo == SERIAL_PORTA ) ? AD_AMVEN_ERRORCHECK : AD_BMVEN_ERRORCHECK;
	int		nDuplexModeNo = ( nPortNo == SERIAL_PORTA ) ? AD_AMVEN_DUPLEXMODE : AD_BMVEN_DUPLEXMODE;
	int		nNodeAddressNo = ( nPortNo == SERIAL_PORTA ) ? AD_AMVEN_MESSAGEWAIT : AD_BMVEN_MESSAGEWAIT;
	int		nErrorCheckIniNo = ( nPortNo == SERIAL_PORTA ) ? DF1_ERRCHK_PORTA : DF1_ERRCHK_PORTB;
	int		nDuplexModeIniNo = ( nPortNo == SERIAL_PORTA ) ? DF1_DUPLEX_PORTA : DF1_DUPLEX_PORTB;
	int		nNodeAddressIniNo = ( nPortNo == SERIAL_PORTA ) ? DF1_NODENO_PORTA : DF1_NODENO_PORTB;
	
	// エラーチェック設定の読込み
	short nErrCheck = 0;
	GetIniData( CmuIni[nErrorCheckIniNo], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	
	// BCCの場合1を書き込み
	if( strcmp( cData, ERR_CHK_BCC ) == 0 ){
		nErrCheck = 1;
		VLA_EvntWrite( SMEM_OM_SYS, nErrorCheckNo, 1, ( PSHORT )&nErrCheck );
	// BCC以外はエラーでもCRC-16としておく
	}else{
		nErrCheck = 0;
		VLA_EvntWrite( SMEM_OM_SYS, nErrorCheckNo, 1, ( PSHORT )&nErrCheck );
	}
	
	// 二重通信モード設定の読込み
	short nDuplexMode = 0;
	memset( pBuf, 0, sizeof( pBuf) );
	memset( cData, 0, sizeof( cData) );
	GetIniData( CmuIni[nDuplexModeIniNo], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	
	// HALFの場合1を書き込む
	if( strcmp( cData, DUPLEX_HALF ) == 0 ){
		nDuplexMode = 1;
		VLA_EvntWrite( SMEM_OM_SYS, nDuplexModeNo, 1, ( PSHORT )&nDuplexMode );
	}else{
		nDuplexMode = 0;
		VLA_EvntWrite( SMEM_OM_SYS, nDuplexModeNo, 1, ( PSHORT )&nDuplexMode );
	}

	// 自ノードアドレスの読み出し
	short nNodeAdd = 0;
	memset( pBuf, 0, sizeof( pBuf) );
	memset( cData, 0, sizeof( cData) );
	GetIniData( CmuIni[nNodeAddressIniNo], pBuf );
	GetCsvDat( pBuf, cData, 1, 0 );
	
	nNodeAdd = atoi( cData );
	
	VLA_EvntWrite( SMEM_OM_SYS, nNodeAddressNo, 1, ( PSHORT )&nNodeAdd );
	
}


///////////////////////////////////////////////////////////////////////////////
/**
* DF1用通信設定処理 \n
* DF1のみの通信設定を$TRから読み出しiniファイルに書き込む。
* 
* @param	 void *pvPnlHndl
*					I:ユーザ部品インターフェース構造体
* @param	 short nPortNo
*					I:ポート種別（0:ポートA １:ポートB）
*
* @return	NONE
* @see		mltGetProfieComuInf()
* @note 	2007.11.30 [NSV700E] Rockwell DF1対応
*
*/
void mltSetProfieComuInfForDF1( void* pvPnlHndl, short nPortNo )
{
	if( !pvPnlHndl || ( nPortNo < 0 || nPortNo > 2 ) ){
		return;
	}

	int	nErrorCheckNo = ( nPortNo == SERIAL_PORTA ) ? AD_AMVEN_ERRORCHECK : AD_BMVEN_ERRORCHECK;
	int	nDuplexModeNo = ( nPortNo == SERIAL_PORTA ) ? AD_AMVEN_DUPLEXMODE : AD_BMVEN_DUPLEXMODE;
	int	nErrorCheckIniNo = ( nPortNo == SERIAL_PORTA ) ? DF1_ERRCHK_PORTA : DF1_ERRCHK_PORTB;
	int	nDuplexModeIniNo = ( nPortNo == SERIAL_PORTA ) ? DF1_DUPLEX_PORTA : DF1_DUPLEX_PORTB;

	// エラーチェックの書き込み
	short nErrCheck = 0;
	VLA_EvntRead( SMEM_OM_SYS, nErrorCheckNo, 1, ( PSHORT )&nErrCheck );
	
	// 読み出した値が0(=CRC-16)の場合
	if( nErrCheck == 0 ){
		SetIniData( CmuIni[nErrorCheckIniNo], ( char* )ERR_CHK_CRC );
	}else{
		SetIniData( CmuIni[nErrorCheckIniNo], ( char* )ERR_CHK_BCC );
	}

	// 二重通信モードの書き込み
	short nDuplexMode = 0;
	VLA_EvntRead( SMEM_OM_SYS, nDuplexModeNo, 1, ( PSHORT )&nDuplexMode );
	
	// 読み出した値が0(=全二重)の場合
	if( nDuplexMode == 0 ){
		SetIniData( CmuIni[nDuplexModeIniNo], ( char* )DUPLEX_FULL );
	}else{
		SetIniData( CmuIni[nDuplexModeIniNo], ( char* )DUPLEX_HALF );
	}

}