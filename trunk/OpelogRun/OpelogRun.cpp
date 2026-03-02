/*
 *@file OpelogRun.cpp
 *ユーザ操作ログに関する制御を行う関数群
*/
// @(h) OpelogRun.cpp 
/*
//
//
//
*/
//#include "nsbs.h"
#include "TrendCommonInclude.h"
#include "PnlDlog.h"
#include "StructOpeLog.h"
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
/*
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
*/
#ifdef _WIN32_WCE
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif /* _OS9000 */
/*
#include "dlogrun.h"
#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>
#include <PnlOpelog.h>
*/
#ifndef _WIN32_WCE
/*
#include <io.h>
#include <time.h>
*/
#endif

//#include "TagUtl.h"

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */

/*
#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>
*/

/*[NSV720]操作ログ強化 2008.2.19 >>*/
//#include <PnlDlog.h>
//#include <StructOpelog.h>
//#include <VLA_WIN.h>
/*[NSV720]操作ログ強化 2008.2.19 <<*/

#ifdef	_LINUX
#include "host.h"
#include "CFfuncs.h"	// CFアクセス関数用
#define DllExport

#else //_OS9000
#define DllExport    __declspec( dllexport )
#endif //_OS9000

// MODULE   : OpeLogMemInit
// ABSTRACT : データログ環境の初期化
// FUNCTION : none
// NOTE     : 
// RETURN   : 0:成功
//	          <>0:失敗
// CREATE   : 08-03-13
// UPDATE   : none
int WINAPI OpelogMemInit(PPANEL_RUN_GLOBAL pprgGlobal)
{
	PPANEL_OPELOG_DATA pOpelog;
#ifdef _LINUX /* ＄Ｌからデータを取得する 2000.09.10 */
	/* $L書込み情報更新 */
	ULONG					ulTop;
	ULONG					ulMax;
	PANEL_OPELOG_DATA		Opelog;
	PANEL_MERROR_DATA		Merror;
	PANEL_OPELOG_LOGHEADER	Lhead;
	PANEL_MERROR_LOGHEADER	Mhead;

#endif
	PANEL_USER_DLL	pudData;/*2008.2.8*/
	WORD			wVersion;/*2008.2.8*/

	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16				attr_rev		= mkattrevs( MA_REENT, 1 );		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang( MT_DATA, ML_ANY );// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_OPELOG_COMMON_DATA_NAME;// ﾕｰｻﾞ操作ﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	PPANEL_OPELOG_DATA	pData			= NULL;
	short nMax;

	ASSERT(pprgGlobal != NULL);

	/*[NSV720]データモジュール作成・取得*/
	nMax = pprgGlobal->getprojectdata()->pnlSystem.wOpeLogRecord;

	if( ( ec = _os_datmod( pmname,
							sizeof( PANEL_OPELOG_DATA ) + sizeof(PANEL_OPELOG_ITEM)*nMax,
							&attr_rev, 
							&type_lang, 
     						( MP_OWNER_READ | MP_OWNER_WRITE ), 
     						( void** )&pmod_exec, 
     						( Mh_data* )&pmod_head ) ) != SUCCESS ){

		/// ｴﾗｰの時は、既にﾃﾞｰﾀ･ﾓｼﾞｭｰﾙがあるので、リンクを行なう
		ec = _os_link(&pmname, &pmod_head, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return 1;		/* error */
		}
		pData = ( PPANEL_OPELOG_DATA )pmod_exec;
		pprgGlobal->setOpeLogHead((void*)pmod_head);
	}else{
		/* 作成されたデータモジュールを初期化しておく */		
		pData = ( PPANEL_OPELOG_DATA )pmod_exec;
		memset( pData, 0, sizeof( PANEL_OPELOG_DATA ) + sizeof(PANEL_OPELOG_ITEM)*nMax );
		pprgGlobal->setOpeLogHead((void*)pmod_head);
//		pData->head = pmod_head;
	}

	//プロジェクトバージョン取得 2008.2.8
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

//	wVersion = IPSSGetVersionInfo( &pudData );
	wVersion = IPSSGetProjectVersion( &pudData );/*2008.5.19*/

	pprgGlobal->setoperationlog(NULL);
	if(nMax > 0){
		pOpelog = (PPANEL_OPELOG_DATA)pData;
		if(pOpelog){
			pOpelog->nHead = -1;
			pOpelog->nMax = nMax;
			pOpelog->wFlag = (pprgGlobal->getprojectdata()->pnlSystem.wOpeLogFiles)? LOG_RING:0;
			pOpelog->nLock = 0;
			pOpelog->nLog = 0;
			pOpelog->wVersion = wVersion;
			pOpelog->pItem = (PPANEL_OPELOG_ITEM)((char*)pData + sizeof( PANEL_OPELOG_DATA ));
			if(pOpelog->pItem == NULL){
				free(pOpelog);
				return 1;		/* error */
			}
		} else {
			return 1;		/* error */
		}
		pprgGlobal->setoperationlog(pOpelog);
	}

#ifdef _LINUX	// 00.9.28 K.Konomi trend init の前にセットしておく
	/* 画面／操作の位置及びサイズ保管 */
	/* 書き込み時のサイズ計算はバイト単位にて行う */
	ASSERT(0);
	PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, &ulTop, &ulMax, 0);

	ASSERT(0);
//	if( VLA_EvntRead (SMEM_OM_L,ulTop, (sizeof(PANEL_OPELOG_LOGHEADER)/2),(PSHORT)&Lhead)){
	if( PTMemRead(pprgGlobal->gethMem(PT_MEM_L),ulTop, (sizeof(PANEL_OPELOG_LOGHEADER)/2), (PSHORT)&Lhead)){
		TRACE0(("OPERATION  LOG : ulTop=%ldch, ulMax=%ldByte, Ver=%d\n",
				ulTop, ulMax, Lhead.wVersion));
		if ( Lhead.wVersion == 0 ){	/* 何も保存されていないので初期化する */
			if( wVersion >= OPELOG_VERSION_V72 ){/*2008.2.8*/
				Lhead.wVersion = OPELOG_VERSION_V72;
			}else{
				Lhead.wVersion = OPELOG_VERSION;
			}
			Lhead.lSize[0] = (pOpelog->wFlag & LOG_DATA_RINGED)? pOpelog->nMax:(pOpelog->nHead+1);
			Lhead.lSize[1] = pOpelog->nHead;
			Lhead.wFlag    = pOpelog->wFlag;
			Lhead.lOneRecordSize = sizeof(PANEL_OPELOG_ITEM);
		} else {					/* ＄Ｌの情報を取得する */
			pOpelog->nHead = Lhead.lSize[1];
			pOpelog->wFlag = Lhead.wFlag;
			ASSERT(0);
			PTMemRead(pprgGlobal->gethMem(PT_MEM_L),ulTop+(sizeof(PANEL_OPELOG_LOGHEADER)/2),
					  (sizeof(PANEL_OPELOG_ITEM)/2*pOpelog->nMax), (PSHORT)pOpelog->pItem);
//			VLA_EvntRead (SMEM_OM_L,ulTop+(sizeof(PANEL_OPELOG_LOGHEADER)/2),
//					    (sizeof(PANEL_OPELOG_ITEM)/2*pOpelog->nMax), (PSHORT)pOpelog->pItem);
		}
	}

#endif /* _OS9000 */
	return 0;
}
// MODULE   : OpeLogMemQuit
// ABSTRACT : データログの終了
// FUNCTION : none
// NOTE     : 
// RETURN   : 0:成功
//	          <>0:失敗
// CREATE   : 99-09-25    K.Konomi
// UPDATE   : none
/**
 * データログ終了処理を行う関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNGLOBAL領域のポインタ\n
 *
 * @return void \n
 * 
 * @see PNLCloseProjConfirm()\n
 * @note 2003.10.27 NSV6:終了時ﾛｸﾞ情報は、保存しない
 */
void WINAPI OpelogMemQuit(PPANEL_RUN_GLOBAL pprgGlobal)
{
#if 0
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
    u_int16				attr_rev		= mkattrevs( MA_REENT, 1 );		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang( MT_DATA, ML_ANY );// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_OPELOG_COMMON_DATA_NAME;// ﾕｰｻﾞ操作ﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
#endif
	Mh_com 				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	PPANEL_OPELOG_DATA	pOpelog			= NULL;

	ASSERT(pprgGlobal != NULL);

	pOpelog = ( PPANEL_OPELOG_DATA )pprgGlobal->getoperationlog();

	if( pOpelog ){
		pmod_head = (Mh_com)pprgGlobal->getOpeLogHead();
		if( pmod_head != NULL ){
			_os_unlink( pmod_head );
			pprgGlobal->setoperationlog( NULL );
			pprgGlobal->setOpeLogHead((void*)NULL);
		}
	}
}

// MODULE   : OpeLogMemSave
// ABSTRACT : データログへの追加
// FUNCTION : none
// NOTE     : 
// RETURN   : 0:成功
//	          <>0:失敗
// CREATE   : 08-03-13
// UPDATE   : none
void WINAPI OpelogMemSave(PPANEL_RUN_GLOBAL pprgGlobal,short nType,short nPara0,short nPara1,short nPara2,short nPara3)
{
	PPANEL_OPELOG_DATA pOpelog;
	BOOL bAddHistory;
#ifdef FILETIME_VERSION
	SYSTEMTIME stNow;
	FILETIME fTime;
#else
	time_t fTime;
#endif

#ifdef _LINUX /* ＄Ｌ直接書き込み用*/
	PANEL_OPELOG_LOGHEADER	Lhead;
	PANEL_OPELOG_ITEM		LItem;
	ULONG					ulTop;
	ULONG					ulMax;
	ULONG					ulHead;
#endif /*OS9000*/

	PANEL_USER_DLL	pudData;
	WORD			wVersion;
	int				nPC = 0;
	SHORT			sTemp;
	WORD * p;

	ASSERT(pprgGlobal != NULL);
	ASSERT(pprgGlobalData != NULL);

	pOpelog = (PPANEL_OPELOG_DATA)pprgGlobal->getoperationlog();
	if(!pOpelog) return;

	if( pOpelog->nLog == 0 ){
		return;
	}
#ifdef _LINUX	//System 画面の操作はログしない
	if(nType == OPERATION_LOG_TYPE || nType == MACROEXEC_LOG_TYPE){
		if(nPara0 >= IDOL_PANEL_NO){
			return;
		}
	}
#endif
	// Operation log history buffer へデータを登録する
	pOpelog->nHead++;
	bAddHistory = TRUE;
	if(pOpelog->nHead >= pOpelog->nMax){	// データ折り返し
		if(pOpelog->wFlag & LOG_RING){
			pOpelog->nHead = 0;
			pOpelog->wFlag |= LOG_DATA_RINGED;
		} else {
			bAddHistory = FALSE;
			pOpelog->nHead--;
		}
	}
#ifdef _LINUX /* ＄Ｌに直接書き込みを実施 */
	/* 操作ログの$Lアドレス情報取得 */
	ASSERT(0);
	PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, &ulTop, &ulMax, 0);
	ulHead = ulTop;
	/* ヘッダー情報を取得する */
	ASSERT(0);
//	if( !VLA_EvntWrite(SMEM_OM_L,ulTop, sizeof(Lhead)/sizeof(short),(PSHORT)&Lhead) ) {
//		return;
//	}
	if( !PTMemRead(pprgGlobal->gethMem(PT_MEM_L),ulTop, (sizeof(Lhead)/2), (PSHORT)&Lhead)){
		return;
	}
#if 0
	/*[NSV720]プロジェクトバージョン取得 2008.2.8*/
	/*ここで取得するとTrendProcが異常終了するので別の場所で取得するように対策*/
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

	wVersion = IPSSGetVersionInfo( &pudData );
#endif
	/* ヘッダー情報を更新する */
	if( pOpelog->wVersion >= OPELOG_VERSION_V72 ){
		Lhead.wVersion = OPELOG_VERSION_V72;
	}else{
		Lhead.wVersion = OPELOG_VERSION;
	}
	Lhead.lSize[0] = (pOpelog->wFlag & LOG_DATA_RINGED)? pOpelog->nMax:(pOpelog->nHead+1);
	Lhead.lSize[1] = pOpelog->nHead;
	Lhead.wFlag    = pOpelog->wFlag;
	Lhead.lOneRecordSize = sizeof(PANEL_OPELOG_DATA)/2;
#endif /*OS9000*/
	if(bAddHistory){
		PPANEL_OPELOG_ITEM pItem;
#ifdef FILETIME_VERSION
		GetSystemTime(&stNow);
		SystemTimeToFileTime(&stNow, &fTime);
#else
		time(&fTime);
#endif
//=================================================================================================
// [NSV3 Porting] Porting required to get valid address of pItem for OperationLog
//=================================================================================================
#ifdef _LINUX
		pOpelog->offSetItem=sizeof( PANEL_OPELOG_DATA )-sizeof(pOpelog->offSetItem);
		pItem =(PPANEL_OPELOG_ITEM)GETPTR_ADDR(pOpelog,offSetItem)+pOpelog->nHead;
#else
		pItem = &pOpelog->pItem[pOpelog->nHead];
	
#endif
		memset(pItem,0,sizeof(PANEL_OPELOG_ITEM));
#ifdef FILETIME_VERSION
		memcpy(&pItem->fTime,&fTime,sizeof(FILETIME));
#else
		memcpy(&pItem->fTime,&fTime,sizeof(time_t));
#endif
		pItem->nType = nType;
		switch(nType){
		case OPERATION_LOG_TYPE:
			pItem->data.operation.nPage = nPara0;
			pItem->data.operation.nID = nPara1;
			pItem->data.operation.nEventNo = nPara2;
			break;
		case PAGECHANGE_LOG_TYPE:
			pItem->data.page.nOldPage = nPara0;
			pItem->data.page.nNewPage = nPara1;
			break;
		case MACROEXEC_LOG_TYPE:
			pItem->data.macro.nPage = nPara0;
			pItem->data.macro.nID = nPara1;
			pItem->data.macro.nEventNo = nPara2;
			break;
		case ADDRESS_LOG_TYPE:/*2008.2.8*/
			pItem->data.address.nID = nPara0;
			pItem->data.address.nEventNo = nPara1;
			break;
		}
#ifdef _LINUX /* ＄Ｌに直接書き込みを実施*/
		/* データセット */
		memset(&LItem,0,sizeof(PANEL_OPELOG_ITEM));
		memcpy(&LItem.fTime,&fTime,sizeof(time_t));
		LItem.nType = nType;
		switch(nType){
		case OPERATION_LOG_TYPE:
			LItem.data.operation.nPage = nPara0;
			LItem.data.operation.nID = nPara1;
			LItem.data.operation.nEventNo = nPara2;
			break;
		case PAGECHANGE_LOG_TYPE:
			LItem.data.page.nOldPage = nPara0;
			LItem.data.page.nNewPage = nPara1;
			break;
		case MACROEXEC_LOG_TYPE:
			LItem.data.macro.nPage = nPara0;
			LItem.data.macro.nID = nPara1;
			LItem.data.macro.nEventNo = nPara2;
			break;
		case ADDRESS_LOG_TYPE:/*2008.2.8*/
			LItem.data.address.nID = nPara0;
			LItem.data.address.nEventNo = nPara1;
			break;
		}
		/* データ書き出し */
		ulTop = ulTop + (sizeof(PANEL_OPELOG_LOGHEADER)/2) + (sizeof(PANEL_OPELOG_ITEM)/2*Lhead.lSize[1]);
		ASSERT(0);
		if( !PTMemWrite(pprgGlobal->gethMem(PT_MEM_L),ulTop, (sizeof(PANEL_OPELOG_ITEM)/2), (PSHORT)&LItem)){
			return;
		}
//		if( !VLA_EvntWrite(SMEM_OM_L,ulTop, sizeof(PANEL_OPELOG_ITEM)/sizeof(short),(PSHORT)&LItem) ) {
//			return;
//		}

		/* ヘッダー書き出し */
		ASSERT(0);
		if( !PTMemWrite(pprgGlobal->gethMem(PT_MEM_L),ulHead, (sizeof(PANEL_OPELOG_LOGHEADER)/2), (PSHORT)&Lhead)){
			return;
		}
//		if( !VLA_EvntWrite(SMEM_OM_L,ulTop, sizeof(PANEL_OPELOG_LOGHEADER)/sizeof(short),(PSHORT)&Lhead) ) {
//			return;
//		}
#endif /*OS9000*/
	}
#ifdef _LINUX
	/* $Lに履歴をとる */
	TRACE0(("OpeLogMemSave --- 履歴保存 [%d] ---\n", nType));
#endif  /* _OS9000 */
}

// MODULE   : OpelogInit
// ABSTRACT : ユーザ操作ログ初期化処理
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
//          : O : *nRetCode	リターンコード
//          : I : nMode		モード
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
DllExport void *OpelogInit(void *pHandle,int *nRetCode, int nMode)
{
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_dloghead	= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	PPANEL_SHARE_DATA 	pShareData 		= NULL;
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	void * pOpelogProject = NULL;
	void * pOpelognumnumrun = NULL;
	FILE * fp = NULL;
	int nSize = 0;
	unsigned char	addr[12];
#ifdef _LINUX
	PANEL_OPELOG_HEAD *		pOpelogHead;
	PANEL_OPELOG_MESSAGE *	pOpelogMessage;
	int		i;
	WORD	nMax;
	WORD	nSwitch;
#endif /*_OS9000*/

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();

	fp = fopen(OPELOGCFG_PROJECT_PATH, "rb");

	if( fp != NULL ){
		fseek( fp, 0, SEEK_END);
		nSize = (int)ftell( fp );

		/*サイズチェック 最低サイズ以下ならエラー 2008.3.17*/
		if( nSize < OPELOG_HEAD_STRUCT_LEN + OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN ){
			*nRetCode = -3;
			return NULL;
		}

		pOpelogProject = (void*)malloc(nSize);
		
		if( pOpelogProject != NULL ){
			fseek( fp, 0, SEEK_SET);
			 
			fread( pOpelogProject, nSize, 1, fp);

			fclose(fp);
		}else{
			*nRetCode = -3;
			return NULL;
		}
	}

	pprgGlobal->setOpeLogPointer(NULL);
	pprgGlobal->setOpeLogRegistNum(0);

#ifdef _LINUX
	pOpelogHead = (PANEL_OPELOG_HEAD *)pOpelogProject;

	if( pOpelogProject != NULL ){
		chg_PANEL_OPELOG_HEAD(pOpelogHead);

		nMax = pOpelogHead->wRegistNum;
		nSwitch = pOpelogHead->wSwitchCount;

		/*0件チェック 2008.3.17*/
		if( nMax != 0 ){
			/*個数とファイルサイズが一致していなければエラー 2008.3.17*/
			if( nSize != OPELOG_HEAD_STRUCT_LEN + 
						(OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch ) * nMax ){
				*nRetCode = -3;
				return NULL;
			}

			for( i = 0; i < nMax; i++ ){
				pOpelogMessage = 	(PANEL_OPELOG_MESSAGE*)((char*)pOpelogProject + 
									OPELOG_HEAD_STRUCT_LEN + 
									(OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * pOpelogHead->wSwitchCount ) * i);

				memcpy(addr, (char*)pOpelogMessage + 6, sizeof(addr));
				if( pOpelogMessage != NULL ){
					chg_PANEL_OPELOG_MESSAGE(pOpelogMessage);
				}
				memcpy(addr, (char*)pOpelogMessage + 6, sizeof(addr));
			}
			pOpelognumnumrun = malloc( nMax * sizeof(NUM_NUM_RUN));
			if( pOpelognumnumrun == NULL ){
				*nRetCode = -3;
				return NULL;
			}
			memset( pOpelognumnumrun, 0x00, nMax * sizeof(NUM_NUM_RUN) );
			pprgGlobal->setOpeLogPointer(pOpelognumnumrun);
			pprgGlobal->setOpeLogRegistNum(nMax);
		}
	}
#endif /*_OS9000*/
	pprgGlobal->setOpeLogMemory(pOpelogProject);

	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	/* データモジュールとリンク済み */
	if( pShareData ){
		;
	/* データモジュールとリンクしてない場合、リンクする */
	}else{
		ec = _os_link( &pmname, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			*nRetCode = -3;
			return NULL;
		}
		pShareData = ( PPANEL_SHARE_DATA )pmod_exec;
		/* データモジュールのポインタをセット */
		pprgGlobal->setShareData( pShareData );
	}

	/*[NSV720]2008.3.14*/
	OpelogMemInit(pprgGlobal);

	*nRetCode = 0;
	return NULL;
}

// MODULE   : OpelogCheck
// ABSTRACT : ユーザ操作ログモニタ処理
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
DllExport void OpelogCheck(void *pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	void * pOpelogProject = NULL;
	PNUM_NUM_RUN	pnumrOpelog = NULL;
	PANEL_OPELOG_HEAD *		pOpelogHead;
	PANEL_OPELOG_MESSAGE *	pOpelogMessage;
	int		i;
	WORD	nMax;
	WORD	nSwitch;
	short	sRet;
	WORD	wBefore;
	WORD	wAfter;

	static	int nFlag = 0;
	ADDRESS_NUM	anWork;

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();

	pOpelogProject = pprgGlobal->getOpeLogMemory();
	pnumrOpelog = (PNUM_NUM_RUN)pprgGlobal->getOpeLogPointer();

	pOpelogHead = (PANEL_OPELOG_HEAD *)pOpelogProject;

	if( pOpelogProject != NULL ){
		nMax = pOpelogHead->wRegistNum;
		nSwitch = pOpelogHead->wSwitchCount;

		/* モニタ処理 */
		for( i = 0; i < nMax; i++ ){
			pOpelogMessage = 	(PANEL_OPELOG_MESSAGE*)((char*)pOpelogProject + 
								OPELOG_HEAD_STRUCT_LEN + 
								(OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch ) * i);

			memset(&anWork, 0x00, sizeof(anWork));
			cpy_ADDRESS_NUM(&anWork, (char*)pOpelogMessage + 6);
			IPSSChgEndianAdr( (ADDRESS_NUM*)&anWork );

			if( pOpelogMessage != NULL ){
				wBefore = 0;
				wAfter = 0;
				/* モニタ更新前の値を取得 */
				IPSSIsNumrData(&pnumrOpelog[i], &wBefore);

				/* モニタ更新 */
				sRet = IPSSSetNumrData(pHandle,(ADDRESS_NUM*)&anWork,&pnumrOpelog[i], 0);

				/* モニタ更新後の値を取得 */				
				IPSSIsNumrData(&pnumrOpelog[i], &wAfter);

				/* 値の更新有り＆0→1への立ち上がり変化ならアドレス操作ログ登録を行なう */
				if( ( sRet == 1 ) && ( wBefore == 0 ) && ( wAfter == 1 ) ){
					/*User Log Write*/
					OpelogMemSave(pprgGlobal,ADDRESS_LOG_TYPE,pOpelogMessage->wMessageId,IPSS_EVENT_ADDRESS_ON,0,0);
				}
				/* 値の更新有り＆1→0への立ち下がり変化ならアドレス操作ログ登録を行なう */
				else if( ( sRet == 1 ) && ( wBefore == 1 ) && ( wAfter == 0 ) ){
					/*User Log Write*/
					OpelogMemSave(pprgGlobal,ADDRESS_LOG_TYPE,pOpelogMessage->wMessageId,IPSS_EVENT_ADDRESS_OFF,0,0);
				}
			}
		}
	}
	return;
}

// MODULE   : OpelogSetAddress
// ABSTRACT : ユーザ操作ログモニタ処理
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
//          : I : nType	    処理タイプ（0：モニタ登録　1:モニタ初期化)
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
DllExport void OpelogSetAddress(void *pHandle,short nType)
{
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	void * pOpelogProject = NULL;
	PNUM_NUM_RUN	pnumrOpelog = NULL;
	PANEL_OPELOG_HEAD *		pOpelogHead;
	PANEL_OPELOG_MESSAGE *	pOpelogMessage;
	int	   i;
	WORD	nMax;
	WORD	nSwitch;
	ADDRESS_NUM	anWork;
	
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pprwGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprwGlobal();

	pOpelogProject = pprgGlobal->getOpeLogMemory();
	pnumrOpelog = (PNUM_NUM_RUN)pprgGlobal->getOpeLogPointer();

	pOpelogHead = (PANEL_OPELOG_HEAD *)pOpelogProject;

	if( pOpelogProject != NULL ){
		nMax = pOpelogHead->wRegistNum;
		nSwitch = pOpelogHead->wSwitchCount;
		//モニタ登録
		if( nType == 0 ){
			for( i = 0; i < nMax; i++ ){
				pOpelogMessage = 	(PANEL_OPELOG_MESSAGE*)((char*)pOpelogProject + 
									OPELOG_HEAD_STRUCT_LEN + 
									(OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch ) * i);

				memset(&anWork, 0x00, sizeof(anWork));
				cpy_ADDRESS_NUM(&anWork, (char*)pOpelogMessage + 6);

				IPSSChgEndianAdr( (ADDRESS_NUM*)&anWork );
				IPSSDeviceAdr2Local(pHandle,&pnumrOpelog[i],(ADDRESS_NUM*)&anWork, CHECK_BOOL );
			}
		}
		//初期化
		else if( nType == 1 ){
			for( i = 0; i < nMax; i++ ){
				pOpelogMessage = 	(PANEL_OPELOG_MESSAGE*)((char*)pOpelogProject + 
									OPELOG_HEAD_STRUCT_LEN + 
									(OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch ) * i);

				memset(&anWork, 0x00, sizeof(anWork));
				cpy_ADDRESS_NUM(&anWork, (char*)pOpelogMessage + 6);
				IPSSChgEndianAdr( (ADDRESS_NUM*)&anWork );

				IPSSDeviceAdrCopy2NumDefault(pHandle,&pnumrOpelog[i],(ADDRESS_NUM*)&anWork);
			}
		}
	}
	return;
}

// MODULE   : OpelogCheck
// ABSTRACT : ユーザ操作ログ開放処理
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-11
// UPDATE   : none
DllExport void OpelogQuit(void *pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	void * pOpelogProject = NULL;
	PNUM_NUM_RUN	pnumrOpelog = NULL;

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pOpelogProject = pprgGlobal->getOpeLogMemory();
	pnumrOpelog = (PNUM_NUM_RUN)pprgGlobal->getOpeLogPointer();

	if( pOpelogProject != NULL ){
		free(pOpelogProject);
		pprgGlobal->setOpeLogMemory(NULL);
	}

	if( pnumrOpelog != NULL ){
		free(pnumrOpelog);
		pprgGlobal->setOpeLogPointer(NULL);
	}
	/*[NSV720]2008.3.14*/
	OpelogMemQuit(pprgGlobal);
	return;
}
