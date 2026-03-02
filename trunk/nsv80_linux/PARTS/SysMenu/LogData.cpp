// @(h) LogData.cpp 		ver 01.01 ( 2000.10.02 清水　剛 )
// @(h) LogData.cpp 		ver 01.00 ( 2000.02.21 清水　剛 )

// 2000.10.02	操作、エラーログデータ初期化時にバージョン情報を設定するよう変更
// ============================================================================

/*
	INTACORE for OS-9
		ログデータ領域（＄Ｌ）のアクセス処理
*/
#include "runv3commoninclude.h"
//#include "nsbs.h"
//#define BOOL C_BOOL
//#define BOOLEAN C_BOOLEAN
//#include "FinsGW.h"
//#include "FgwGenlib.h"
//#undef BOOLEAN
//#undef BOOL

//Finsgateway
#include "finsgateway_dummy.h"
#include <Fgw/finsgw.h>
#include <Fgw/FgwGenlib.h>
#undef MAX_PATH
#undef MAKELONG

#define FGW_H
//#include <windows.h>
//#include <tchar.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
#define _OPT_PROTOS
//#include <modes.h>
//#include "run.h"
//#include "ipssrun.h"
#include "pnlalarm.h"
#include "PnlDlog.h"
#include "pnltrend.h"

#define LOG_ALARM			0
#define LOG_OPERATE			1
#define LOG_MACRO			2
#define LOG_DATA			3

#define NAM_SYSINI			"/fr0/etc/System.ini"

#define SEC_LOG				"LOG_INFO"

#define FLD_ALMHED			"ALARM_HED"
#define DEF_ALMHED			"0"
#define FLD_OPEHED			"OPERATE_HED"
#define DEF_OPEHED			"3200"
#define FLD_MCRHED			"MACRO_HED"
#define DEF_MCRHED			"6400"
#define FLD_DLGHED			"DATALOG_HED"
#define DEF_DLGHED			"9600"

extern PPANEL_RUN_GLOBAL pprgGlobal;	/* [NSV720]アプリケーション共通外部変数 */

/**********************************/
/* ログデータのヘッダー情報取得   */
/**********************************/
short GetLogHead( long lType, void *pHead ){
	long	lTopAdd;
	ULONG	ulMax;
	char	cIniBuf[128];

	switch( lType ){
		case LOG_ALARM :
			/* アラームの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LALARM_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);
			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_ALARM_LOGHEADER)/2),(PSHORT)pHead);
			break;

		case LOG_OPERATE :
			/* 画面／操作ログの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);
			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_OPELOG_LOGHEADER)/2),(PSHORT)&pHead);
			break;

		case LOG_MACRO :
			/* マクロエラーログの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LERROR_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);
			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_MERROR_LOGHEADER)/2),(PSHORT)&pHead);
			break;

		case LOG_DATA :
			/* データログの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LDATA_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);
			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_DLOG)/2),(PSHORT)&pHead);
			break;

		default :
			break;
	}

	return( 0 );
}

/**********************************/
/* ログデータのヘッダー情報クリア */
/**********************************/
short ClrLogHead( long lType ){
	long	lTopAdd;
	char	cIniBuf[128];
	PANEL_ALARM_LOGHEADER	ALM_head;
	PANEL_OPELOG_LOGHEADER	OPE_head;
	PANEL_MERROR_LOGHEADER	MCR_head;
	PANEL_DLOG				DLG_head;

	/* $L書込み情報更新 */
	ULONG ulMax;

	PANEL_USER_DLL	pudData;/*[NSV720]2008.2.8*/
	WORD			wVersion;/*[NSV720]2008.2.8*/

	//[NSV720]プロジェクトバージョン取得 2008.2.8
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

//	wVersion = IPSSGetVersionInfo( &pudData );
	wVersion = IPSSGetProjectVersion( &pudData );/*2008.5.19*/

	/* ログ種別による先頭アドレスを取得 */
	switch( lType ){
		case LOG_ALARM :
			/* アラームの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LALARM_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);

			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_ALARM_LOGHEADER)/2),(PSHORT)&ALM_head);
			TRACE1(("ALM_LOG Data (Size1=%ld, Size2=%ld, flg=%d)\n",
					ALM_head.lSize[0], ALM_head.lSize[1], ALM_head.wFlag));
			ALM_head.lSize[0] = 0;
			ALM_head.lSize[1] = 0;
			ALM_head.wFlag = 0;
			TRACE1(("ALM_LOG Data (Size1=%ld, Size2=%ld, flg=%d)\n",
					ALM_head.lSize[0], ALM_head.lSize[1], ALM_head.wFlag));
			VLA_EvntWrite(SMEM_OM_L,lTopAdd, sizeof(PANEL_ALARM_LOGHEADER),(PSHORT)&ALM_head);
			break;

		case LOG_OPERATE :
			/* 画面／操作ログの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);
			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_OPELOG_LOGHEADER)/2),(PSHORT)&OPE_head);
			TRACE1(("LOG_OPERATE Clear (DatCnt=%ld)\n", OPE_head.lSize[0]));
			if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.3.13*/
				OPE_head.wVersion = OPELOG_VERSION_V72;
			}else{
				OPE_head.wVersion = OPELOG_VERSION;
			}
			OPE_head.lSize[0] = 0;
			OPE_head.lSize[1] = -1;
			OPE_head.wFlag = 0;
			VLA_EvntWrite(SMEM_OM_L,lTopAdd, sizeof(PANEL_OPELOG_LOGHEADER),(PSHORT)&OPE_head);
			break;

		case LOG_MACRO :
			/* マクロエラーログの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LERROR_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);
			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_MERROR_LOGHEADER)/2),(PSHORT)&MCR_head);
			MCR_head.wVersion = MERRORLOG_VERSION;
			MCR_head.lSize[0] = 0;
			MCR_head.lSize[1] = -1;
			MCR_head.wFlag = 0;
			VLA_EvntWrite(SMEM_OM_L,lTopAdd, sizeof(PANEL_MERROR_LOGHEADER),(PSHORT)&MCR_head);
			break;

		case LOG_DATA :
			/* データログの保管位置及びサイズ取得 */
			PNLInfoSRAM_L(NULL,LDATA_LOG_NO, (ULONG *)&lTopAdd, &ulMax, 0);
			VLA_EvntRead (SMEM_OM_L,lTopAdd, (sizeof(PANEL_DLOG)/2),(PSHORT)&DLG_head);
			DLG_head.lItemNum = 0;
			VLA_EvntWrite(SMEM_OM_L,lTopAdd, (sizeof(PANEL_DLOG)/2),(PSHORT)&DLG_head);
			break;

		default :
			break;
	}

	return( 0 );
}

/**********************************/
/* ログデータの削除               */
/**********************************/
void DelTempLogFile(){
	unlink( OPELOG_WKFILE0 );
	unlink( OPELOG_WKFILE1 );
	unlink( MERRLOG_WKFILE0 );
	unlink( MERRLOG_WKFILE1 );
}
