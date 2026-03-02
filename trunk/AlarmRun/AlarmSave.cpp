// @(h) AlarmSave.cpp 2008.11.17 [NSV820] 日圧対応

//
//	アラーム保存処理
//
//

////////////////////////////////////////////////////////////
// インクルードファイル
////////////////////////////////////////////////////////////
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
#else //_OS9000
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#include <clib.h>
#define _TCHAR TCHAR
#endif //_OS9000

#include <run.h>
#include <ipssrun.h>
#include <PnlAlarm.h>

#include <io.h>

#ifdef	_OS9000
#include "CFfuncs.h"	// CFアクセス関数用 2002.04.03 T.Shimizu
#ifndef	 UNICODE
#define	_OPT_PROTOS
#include <modes.h>
#endif//!UNICODE
#endif//_OS9000

#include "TagUtl.h"
#endif //0
#include "TrendCommonInclude.h"
#include "CFfuncs.h"
////////////////////////////////////////////////////////////
//	関数宣言
////////////////////////////////////////////////////////////
#ifdef	_LINUX
int AlmMemorySave(void *pHandle,int nIndex,int nOffset,int bHeaderSave);
#define DllExport
#else //_LINUX
#define DllExport    __declspec( dllexport )
#endif //_LINUX

static int DataLoggerFileAlmAnlSave(void *pHandle, PPANEL_ALARM_RUN pAlarm, int nCode);
static int DataLoggerFileAlmSave(void *pHandle, PPANEL_ALARM_RUN pAlarm, int nCode);

// [NSV3 Porting]: USB support
extern int IsUSBDestination(char* str);

////////////////////////////////////////////////////////////
// グローバル変数定義
////////////////////////////////////////////////////////////

/****************************************************************************/
/*	ﾃﾞﾊﾞｯｸﾞ用ｽｲｯﾁ															*/
/****************************************************************************/

///#define	TIMER_DEBUG_PRINT			1	///< エラー情報出力用

#ifdef TIMER_DEBUG_PRINT
#include <time.h>
static	time_t		timeOnTimer[8] = {0};
static	u_int32		tickOnTimer[8] = {0};
#endif	/*#ifdef TIMER_DEBUG_PRINT*/

/****************************************************************************/
/*	以下、処理部															*/
/****************************************************************************/

static long CompareTime( SYSTEMTIME *st1, SYSTEMTIME *st2 )
{
	short nComp = 0;
	long lDiff;
	
	ASSERT((st1 != NULL) && (st2 != NULL));
	
	if( st1->wYear > st2->wYear ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wYear < st2->wYear ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wMonth > st2->wMonth ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wMonth < st2->wMonth ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wDay > st2->wDay ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wDay < st2->wDay ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wHour > st2->wHour ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wHour < st2->wHour ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wMinute > st2->wMinute ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wMinute < st2->wMinute ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wSecond > st2->wSecond ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wSecond < st2->wSecond ){
		nComp = 1;
		goto DIFF;
	}
	
DIFF:
	if( nComp == 0 ) return 0;
	
	lDiff = (st1->wSecond - st2->wSecond);
	lDiff += (st1->wMinute - st2->wMinute)*60;
	lDiff += (st1->wHour - st2->wHour)*3600;
	lDiff += (st1->wDay - st2->wDay)*21600;
	lDiff += (st1->wMonth - st2->wMonth)*21600;
	lDiff += (st1->wMonth - st2->wMonth)*12960000;
	lDiff += ( st1->wYear - st2->wYear )*777600000;
	return lDiff;
}


/////////////////////////////////////////////////////////////////////////////
/**
* AlmSaveの説明
* アラームデータをファイルへセーブします。 \n
* @param void *pHandle \n
*      	I:ハンドル
* @param short nType \n
* 			I:タイプ 0:alarm data 1:event data 2:データ指定 -1:both \n
*					 1000=ｱﾗｰﾑ履歴を$Lに保存(Head除く), 1001=ｲﾍﾞﾝﾄ履歴を$Lに保存(Head除く) \n
*					 1002=ｱﾗｰﾑ履歴を$Lに保存(Head含む), 1003=ｲﾍﾞﾝﾄ履歴を$Lに保存(Head含む) \n
*
* @return int 0：正常完了 -1：異常完了 \n
*              
* @see AlmQuit() \n
*		AlmCheck() \n
*		IPSSSaveDataLog() \n
*
* @note		2004-04-26 NSV60 BCD／BIN対応 \n
* @note		2004-10-27 NSV62 $L保存でHeadを含めて全て保存するｵﾌﾟｼｮﾝを追加 \n
*
* @todo 1.		2006.10.13	[NSV660C]イビデン対応 \n
* @todo 2.		2006.11.08	[NSV660C]内臓CFに対するアクセスはCF_open()を使用しない \n
* @todo 3.		2008.01.17	[NSV710]80文字以上の場合に、80文字以降が文字化けする \n
* @todo 4.		2008.11.04	[NSV820]日圧向け個別対応 \n
*/
DllExport int AlmSave(void *pHandle,short nType)
{
	short nTypeOrg;
#ifdef _LINUX
	CHAR szFname[MAX_PATH+1] = {0};
#else /* _LINUX*/
	TCHAR szFname[MAX_PATH+1] = {0};
#endif /* _LINUX*/
	PANEL_ALARM_LOGHEADER head = {0};
	FILE *fp = NULL;
	int i = 0,nIndex = 0,j = 0;
	WORD wCheckFlag = 0;
	PPANEL_ALARM_RUN pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
	WORD wSaveData[18];
	WORD wWrite;
	nTypeOrg = nType;
	long lAdrCB,lAdrCW;
	
	ASSERT(pHandle != NULL);
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	/* 部品情報ポインタ		*/
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
	int nPC = 0;
	int nRet = 0;
	
	//Ver4 多言語対応 2002.12.12 >>
	int nCode = pprgGlobal->getprojectdata()->pnlSystem.bCCode;	//文字コード
	WCHAR wBuffer[256] = {0};							//ユニコード変換用バッファ
	char cBuffer[256] = {0};									//ユニコード変換用バッファ
	char cRetCode[3] = { 0x0D, 0x0A, 0x00 };			//改行コード
	WCHAR wRetCode[3] = { 0x000D, 0x000A, 0x0000 };		//改行コード
	
	
#ifdef CPU_BIGEND
	int nChgCnt = 0;									//エンディアン変換用のカウンタ
#endif /*CPU_BIGEND*/
	
	/* 2000.10.13 s.nakamura システムメモリアクセス準備	*/
	IPSSGetSystemAddress(pHandle,&lAdrCB,&lAdrCW);
	
#ifdef _LINUX
	if(nType == SAVE_ALL_ALARM_FUNC){	// 00.9.28 K.Konomi alarm 確認時間SRAM 保存
		return AlmMemorySave(pHandle,0,-2,FALSE);
	}
	if(nType == SAVE_ALL_EVENT_FUNC){	// 00.9.28 K.Konomi event 確認時間SRAM 保存
		return AlmMemorySave(pHandle,1,-2,FALSE);
	}
	if(nType == SAVE_ALL_ALARM_INFO){	// NSV62:ｱﾗｰﾑのﾍｯﾀﾞと全ﾃﾞｰﾀの SRAM保存
		return AlmMemorySave(pHandle,0,-2,TRUE);
	}
	if(nType == SAVE_ALL_EVENT_INFO){	// NSV62:ｲﾍﾞﾝﾄのﾍｯﾀﾞと全ﾃﾞｰﾀの SRAM保存
		return AlmMemorySave(pHandle,1,-2,TRUE);
	}
#endif

	// todo 4. 2008.11.04	[NSV820]日圧向け個別対応
	if ((pprgGlobal->getDataLoggerFileSaveMode()) && pAlarm != NULL) {
#ifdef TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[0], &tickOnTimer[0]);
#endif	/*#ifdef TIMER_DEBUG_PRINT*/
		if (DataLoggerFileAlmSave(pHandle, pAlarm, nCode) < 0 ) {
			/// 異常発生時、$SB47をONする
			PNLSetCB(pprgGlobal, (PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_LOG_ERR_OM), 1, nPC);
			/// ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
			PNLCheckCFRemain( pprgGlobal );
			return -1;
		}
#ifdef TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[1], &tickOnTimer[1]);
#endif	/*#ifdef TIMER_DEBUG_PRINT*/
		if (DataLoggerFileAlmAnlSave(pHandle, pAlarm, nCode) < 0) {
			/// 異常発生時、$SB47をONする
			PNLSetCB(pprgGlobal, (PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_LOG_ERR_OM), 1, nPC);
			/// ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
			PNLCheckCFRemain( pprgGlobal );
			return -1;
		}
#ifdef TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[2], &tickOnTimer[2]);
printf("DataLoggerFileAlmSave    Start   ---> (%ld.%03ld)\n", timeOnTimer[0]%100000, ((tickOnTimer[0] & 0x0000ffff) * CLOCKS_PER_SEC / 1000));
printf("DataLoggerFileAlmSave    End     ---> (%ld.%03ld)\n", timeOnTimer[1]%100000, ((tickOnTimer[1] & 0x0000ffff) * CLOCKS_PER_SEC / 1000));
printf("DataLoggerFileAlmAnlSave Start   ---> (%ld.%03ld)\n", timeOnTimer[1]%100000, ((tickOnTimer[0] & 0x0000ffff) * CLOCKS_PER_SEC / 1000));
printf("DataLoggerFileAlmAnlSave End     ---> (%ld.%03ld)\n", timeOnTimer[2]%100000, ((tickOnTimer[1] & 0x0000ffff) * CLOCKS_PER_SEC / 1000));
#endif	/*#ifdef TIMER_DEBUG_PRINT*/
		/// ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
		PNLCheckCFRemain( pprgGlobal );
		return 0;
	}

	if( nTypeOrg == 2 ){
		//共有メモリからデータ取得
		if(IPSSGetMemData( pHandle, &pAlarm->addressSaveCtrl, wSaveData, 18, 0, CHECK_CHANNEL, false ) == -1){
			return -2;
		}
		
		if( wSaveData[7] >= 2 ){
			wWrite = 2;
			IPSSSetMemData( pHandle, &pAlarm->addressSaveCtrl, &wWrite, 1, 7, CHECK_CHANNEL, false );
			return -2;
		}
		nType = wSaveData[7];
	}
	
	if( nTypeOrg != 2 ){
#ifndef _LINUX
		for(nIndex=0;nIndex<2;nIndex++){
			if(pAlarm==NULL || pAlarm->nMaxAlarm[nIndex] == 0 || pAlarm->nHeadAlarm[nIndex] < 0) continue;		// no alarm
			if(nType>=0 && nIndex != nType) continue;
			_stprintf(szFname, _T("%s\\%s"), IPSSGetProjectPath(pHandle),ALARM_FDIR);
#ifdef _WIN32_WCE
			if(waccess(szFname,0)){		// no directory
#else
				/*if(_taccess(szFname,0)){*/		// no directory
				if(access(szFname,0)){
#endif
					CreateDirectory(szFname,NULL);	
				}
				// アラームファイルのオープン
				_stprintf(szFname, (nIndex==0)? MAKE_ALOG_PATH_FNAME:MAKE_ELOG_PATH_FNAME, IPSSGetProjectPath(pHandle),ALARM_FDIR);
#ifdef _WIN32_WCE
				fp = wfopen(szFname, _T("wb"));
#else
				fp = _tfopen(szFname, _T("wb"));
#endif
				if (fp == NULL) {
					
					return -1;
				}
				head.wVersion = pAlarm->wVersion;
				wCheckFlag = (nIndex==0)? ALARM_DATA_RINGED:EVENT_DATA_RINGED;
				if(pAlarm->wFlag & wCheckFlag){
					head.lSize = pAlarm->nMaxAlarm[nIndex];
				} else {
					head.lSize = pAlarm->nHeadAlarm[nIndex]+1;
				}
				head.lOneRecordSize = sizeof(PANEL_ALARM_DATA);
				for(j=2;j>=0;j--){		/* 付属情報が設定されてないときはｾｰﾌﾞしない */
					if(pAlarm->addrOpt[j].nType != 0) break;
					head.lOneRecordSize -= sizeof(NUM_NUM);
				}
				if(fwrite(&head,sizeof(head),1,fp) != 1) return -1;
				/* 古い順番にセーブ */
				if(pAlarm->wFlag & wCheckFlag){
					for(i=pAlarm->nHeadAlarm[nIndex]+1;i<pAlarm->nMaxAlarm[nIndex];i++){
						if(fwrite(&pAlarm->pData[nIndex][i],head.lOneRecordSize,1,fp) != 1) return -1;
					}
				}
				if(pAlarm->nHeadAlarm[nIndex]+1 > 0){
					for(i=0;i<pAlarm->nHeadAlarm[nIndex]+1;i++){
						if(fwrite(&pAlarm->pData[nIndex][i],head.lOneRecordSize,1,fp) != 1) return -1;
					}
				}
				fclose(fp);
			}
#endif /* !_LINUX */
			long lAdrCB,lAdrCW;
			IPSSGetSystemAddress(pHandle,&lAdrCB,&lAdrCW);
		}
		
		fp = NULL;	/* accessでCFが無い場合にﾌｧｲﾙﾎﾟｲﾝﾀに不定値が入ったままになるのでｸﾘｱする */
		for(nIndex=0;nIndex < 2;nIndex++){
			if(pAlarm==NULL || pAlarm->nMaxAlarm[nIndex] == 0 || pAlarm->nHeadAlarm[nIndex] < 0){
				if( nTypeOrg == 2 && nType == nIndex ){
					wWrite = 4;
					IPSSSetMemData( pHandle, &pAlarm->addressSaveCtrl, &wWrite, 1, 7, CHECK_CHANNEL, false );
					return -4;
				}
			}
			if(nType>=0 && nIndex != nType) continue;
			// アラームファイル(CSV)のオープン
#ifdef _LINUX
			
			if(pprgGlobal->getalarmlogsave() == 0){
				// [NSV3 Porting]: USB support
				if(IsUSBDestination("AlarmHist")){
					//TODO(NB_V1):SDカード対応する
					if(access("/uat0/",F_OK))
						goto FILE_ERR;
				}
				else if(access("/at0",F_OK)!=0) {					//[NSV3 Porting]: to access directory
					// 2003.08.22 CFãŒãªã‘ã‚Œã°ä½•ã‚‚ã—ãªã„
					goto FILE_ERR;
				}

			}
			
			// 2006.10.13	todo 1.
			if(pprgGlobal->getalarmlogsave() == 0){
				// [NSV3 Porting]: USB support
				if(IsUSBDestination("AlarmHist")){
					//TODO(NB_V1):SDカード対応する
					sprintf(szFname, TEXT("%s/%s"), MAKE_ALARM_PATH_SH4W_USB,ALARM_FDIR);
//====================================================
// [NSV3 Porting] Check condition for USB memory remain  // to be removed : TBD
//====================================================
#ifndef _LINUX
					long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
					int		nPC = 0;
					PNLCheckUSBRemain( pprgGlobal );
					WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
					if(USB_Full_flag==1)
						return 2;
#endif/*_LINUX*/
				}
				else{
					//====================================================
					// [NSV3 Porting] Check condition for CF memory remain  // to be removed : TBD
					//====================================================
#ifndef _LINUX
					long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
					int		nPC = 0;
					PNLCheckCFRemain( pprgGlobal );
					WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
					if(CF_Full_flag==1)
						return 2;
#endif/*_LINUX*/
					sprintf(szFname, TEXT("%s/%s"), MAKE_ALARM_PATH_SH4W,ALARM_FDIR);
				}
			}else{
				sprintf(szFname, TEXT("%s/%s"), MAKE_ALARM_PATH_SH4W_FR1,ALARM_FDIR);
			}
//======================================
// [NSV3 Porting] : to check directory
//======================================
#ifndef _LINUX
			if(access(szFname,S_IFDIR)){		// no directory
#else
			if(access(szFname,0)){		// NSv3 porting : to check directory
#endif
				
				// 2006.10.13	todo 1.
				if(pprgGlobal->getalarmlogsave() == 0){
					// [NSV3 Porting]: USB support
					if(IsUSBDestination("AlarmHist")){
						//TODO(NB_V1):SDカード対応する
						struct stat st = {0};
						if (stat(szFname, &st) == -1)
						{
							mkdir(szFname,0700);
						}
					}
					else if ( CF_makdir(szFname,0,0) != 0 ) {

						// 2003.08.22 ãƒ•ã‚©ãƒ«ãƒ€ä½œæˆã§å¤±æ•—ã—ãŸã‚‰ã“ã“ã§æŠœã‘ã‚‹(CFãŒç„¡ã„å ´åˆCF_openã§ï¾’ï¾“ï¾˜ï¾˜ï½°ï½¸?)
						goto FILE_ERR;
					}
				}else{
					if ( _os_makdir(szFname,0,0x777) != 0 ) {
						// 2003.08.22 フォルダ作成で失敗したらここで抜ける(CFが無い場合CF_openでﾒﾓﾘﾘｰｸ?)
						goto FILE_ERR;
					}

				}
				
			}
			if( nTypeOrg != 2 )
				
				// 2006.10.13	todo 1.
				if(pprgGlobal->getalarmlogsave() == 0){
					// [NSV3 Porting]: USB support
					if(IsUSBDestination("AlarmHist")){
						//TODO(NB_V1):SDカード対応する
//====================================================
// [NSV3 Porting] Check condition for USB memory remain  // to be removed : TBD
//====================================================
#ifndef _LINUX
						long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
						int		nPC = 0;
						PNLCheckUSBRemain( pprgGlobal );
						WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
						if(USB_Full_flag==1)
							return 2;
#endif/*_LINUX*/
						sprintf(szFname, (nIndex==0)? MAKE_ALOGCSV_PATH_FNAME:MAKE_ELOGCSV_PATH_FNAME, MAKE_ALARM_PATH_SH4W_USB,ALARM_FDIR);
					}
					else
					{
						//====================================================
						// [NSV3 Porting] Check condition for CF memory remain  // to be removed : TBD
						//====================================================
#ifndef _LINUX
						long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
						int		nPC = 0;
						PNLCheckCFRemain( pprgGlobal );
						WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
						if(CF_Full_flag==1)
							return 2;
#endif/*_LINUX*/
						sprintf(szFname, (nIndex==0)? MAKE_ALOGCSV_PATH_FNAME:MAKE_ELOGCSV_PATH_FNAME, MAKE_ALARM_PATH_SH4W,ALARM_FDIR);
					}
				}else{
					sprintf(szFname, (nIndex==0)? MAKE_ALOGCSV_PATH_FNAME:MAKE_ELOGCSV_PATH_FNAME, MAKE_ALARM_PATH_SH4W_FR1,ALARM_FDIR);
				}
				
				else{
					CHAR szBuffer[18];
					strcpy( szBuffer, (char *)&wSaveData[2] );
					// 2006.10.13	todo 1.
					if(pprgGlobal->getalarmlogsave() == 0){
						// [NSV3 Porting]: USB support
						if(IsUSBDestination("AlarmHist")){
							//TODO(NB_V1):SDカード対応する
//====================================================
// [NSV3 Porting] Check condition for USB memory remain  // to be removed : TBD
//====================================================
#ifndef _LINUX
							long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
							int		nPC = 0;
							PNLCheckUSBRemain( pprgGlobal );
							WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
							if(USB_Full_flag==1)
								return 2;
#endif/*_LINUX*/
							sprintf(szFname, MAKE_ALOGCSV_PATH_FNAME2, MAKE_ALARM_PATH_SH4W_USB,ALARM_FDIR,szBuffer); 
						}
						else
						{
//====================================================
// [NSV3 Porting] Check condition for CF memory remain  // to be removed : TBD
//====================================================
#ifndef _LINUX
							long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
							int		nPC = 0;
							PNLCheckCFRemain( pprgGlobal );
							WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
							if(CF_Full_flag==1)
								return 2;
#endif/*_LINUX*/
							sprintf(szFname, MAKE_ALOGCSV_PATH_FNAME2, MAKE_ALARM_PATH_SH4W,ALARM_FDIR,szBuffer);
						}
					}else{
						sprintf(szFname, MAKE_ALOGCSV_PATH_FNAME2, MAKE_ALARM_PATH_SH4W_FR1,ALARM_FDIR,szBuffer);
					}
				}
				
				// 2006.11.08	todo 2.
				if(pprgGlobal->getalarmlogsave() == 0){
					//Ver4 多言語対応 2002.12.12 >>
					if(nCode){	//ユニコード
						fp = CF_open(szFname, "wb");
					}else{		//マルチバイト
						fp = CF_open(szFname, "w");
					}
					//Ver4 多言語対応 2002.12.12 <<
				}else{
					//Ver4 多言語対応 2002.12.12 >>
					if(nCode){	//ユニコード
						fp = fopen(szFname, "wb");
					}else{		//マルチバイト
						fp = fopen(szFname, "w");
					}
					//Ver4 多言語対応 2002.12.12 <<
				}
				
#else /* _LINUX */
				if( nTypeOrg != 2 )
					_stprintf(szFname, (nIndex==0)? MAKE_ALOGCSV_PATH_FNAME:MAKE_ELOGCSV_PATH_FNAME, IPSSGetProjectPath(pHandle),ALARM_FDIR);
				else{
					TCHAR szBuffer[18];
#ifdef _UNICODE
					mbstowcs( szBuffer, (char*)&wSaveData[2], 8 );
#else
					_tcscpy( szBuffer, (char *)&wSaveData[2] );
#endif
					_stprintf(szFname, MAKE_ALOGCSV_PATH_FNAME2, IPSSGetProjectPath(pHandle),ALARM_FDIR,szBuffer);
				}
#ifdef _WIN32_WCE
				fp = wfopen(szFname, _T("w"));
#else
				fp = _tfopen(szFname, _T("w"));
#endif
#endif /* _LINUX */
				if (fp == NULL) {
					goto FILE_ERR;
				}
				//Ver4 多言語対応 2002.12.12 >>
				//ユニコードヘッダ書き込み
				if(nCode){	//ユニコード
					WORD wHeader = 0xfeff;
#ifdef CPU_BIGEND
					IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
					if(fwrite(&wHeader,sizeof(WORD),1,fp) !=1){
						goto FILE_ERR;
					}
				}
				//Ver4 多言語対応 2002.12.12 <<
				
#ifdef FILETIME_VERSTION
				FILETIME ftLocal;
#endif
				SYSTEMTIME stTime;
				SYSTEMTIME stComp;
				long lDiff;
				PANEL_ALARM_DATA *pData;
				WORD wLangNum = IPSSGetCurrentLanguage( pHandle );
				_TCHAR 	szMessage[128]	= {0};		// todo 3. 2008/01/16 [NSV710] CB85不具合修正：80文字設定時ｺﾞﾐが出力されるためﾒｯｾｰｼﾞ取得用ﾊﾞｯﾌｧ初期化する
				char 	szMsg[256+1]	= "";		// todo 3. 2008/01/16 [NSV710] CB85不具合修正：80文字設定時ｺﾞﾐが出力されるためﾏﾙﾁﾊﾞｲﾄ変換用ﾜｰｸﾊﾞｯﾌｧも初期化する+ﾊﾞｯﾌｧｻｲｽﾞ変更
				wCheckFlag = (nIndex==0)? ALARM_DATA_RINGED:EVENT_DATA_RINGED;
				
				// 古い順番にセーブ
				//Ver4 多言語対応 2002.12.12 >>
				if(nCode){	//ユニコード
					sprintf(cBuffer,"\"ID\",\"On-date&time\",\"Off-date&time\",\"Confirm-date&time\",\"On-count\",\"Val1\",\"Val2\",\"Val3\",\"Message\"");
					MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
					if((nRet = fputws((wchar_t *)wBuffer,fp)) >= 0){
						nRet = fputws((wchar_t *)wRetCode,fp);
					}			
				}else{
					nRet = fprintf(fp,"\"ID\",\"On-date&time\",\"Off-date&time\",\"Confirm-date&time\",\"On-count\",\"Val1\",\"Val2\",\"Val3\",\"Message\"");
					if(nRet >= 0){
						nRet = fputs(cRetCode,fp);
					}
				}
				if(nRet < 0){
					goto FILE_ERR;
				}
				//Ver4 多言語対応 2002.12.12 <<
				
				/* APT20-317 ログが無くてもファイルは作成する 2002.02.12 T.Shimizu */
				if(pAlarm==NULL || pAlarm->nMaxAlarm[nIndex] == 0 || pAlarm->nHeadAlarm[nIndex] < 0){
					// 2006.11.08	todo 2.
					if(pprgGlobal->getalarmlogsave() == 0){
						// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
						//			fclose(fp);
						//Ver4 多言語対応 2002.12.12 >>
						if(nCode){
							CF_close(fp,szFname,"wb");
						}else{
							CF_close(fp,szFname,"w");
						}
					}else{
						fclose( fp );
						
					}
					continue;		// no alarm
				}
				
				if(pAlarm->wFlag & wCheckFlag){
					for(i=pAlarm->nHeadAlarm[nIndex]+1;i<pAlarm->nMaxAlarm[nIndex];i++){
						pData = &pAlarm->pData[nIndex][i];
						if(pData->nDeleted) continue;
						if( wSaveData[8] == 1 ){
#ifdef FILETIME_VERSTION
							FileTimeToLocalFileTime( &pData->fTimeOn, &ftLocal );
							FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
							IPSSTimeToSystemTime(&pData->fTimeOn,&stTime);
#endif
							stComp.wYear = wSaveData[9];
							stComp.wMonth = wSaveData[10];
							stComp.wDay = wSaveData[11];
							stComp.wHour = wSaveData[12];
							stComp.wMinute = wSaveData[13];
							stComp.wSecond = wSaveData[14];
							lDiff = CompareTime( &stTime, &stComp );
							if( wSaveData[16] == 0 ) lDiff /= 3600;
							if( wSaveData[17] == 0 ){
								if( lDiff >= 0 || wSaveData[15] < lDiff ) continue;
							}else if( wSaveData[17] == 1 ){
								if( lDiff <= -1*wSaveData[15]/2 || lDiff >= wSaveData[15]/2 ) continue;
							}else if( wSaveData[17] == 2 ){
								if( lDiff <= 0 || wSaveData[15] > lDiff ) continue;
							}
						}
						//Ver4 多言語対応 2002.12.12 >>
						if(nCode){	//ユニコード
							sprintf(cBuffer,"%d,",pData->wID+1);
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							nRet = fputws((wchar_t *)wBuffer,fp);
						}else{		//マルチバイト
							fprintf(fp,"%d,",pData->wID+1);
						}
						if(nRet < 0){
							goto FILE_ERR;
						}
#ifdef FILETIME_VERSTION
						FileTimeToLocalFileTime( &pData->fTimeOn, &ftLocal );
						FileTimeToSystemTime( &ftLocal, &stTime ); 
#elif defined(_WIN32_WCE)	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						memcpy(&tmTemp,&pData->fTimeOn,sizeof(time_t));
						IPSSTimeToSystemTime(&tmTemp,&stTime);
#else
						IPSSTimeToSystemTime(&pData->fTimeOn,&stTime);
#endif
						//Ver4 多言語対応 2002.12.12 >>
						if(nCode){	//ユニコード
							sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,",
								stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							nRet = fputws((wchar_t *)wBuffer,fp);
							
						}else{		//マルチバイト
							nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,",
								stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
						}
						if(nRet < 0){				
							goto FILE_ERR;
						}
#ifdef FILETIME_VERSTION
						if(pData->fTimeOff.dwLowDateTime == 0){
#else
							if(pData->fTimeOff == 0){
#endif
								//Ver4 多言語対応 2002.12.12 >>
								if(nCode){	//ユニコード
									sprintf(cBuffer,",");
									MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
									nRet = fputws((wchar_t *)wBuffer,fp);
								}else{		//マルチバイト
									nRet = fprintf(fp,",");
								}
								if(nRet < 0){
									goto FILE_ERR;
								}
								//Ver4 多言語対応 2002.12.12 <<
							} else {
#ifdef FILETIME_VERSTION
								FileTimeToLocalFileTime( &pData->fTimeOff, &ftLocal );
								FileTimeToSystemTime( &ftLocal, &stTime ); 
#elif defined(_WIN32_WCE)	// SAKAUE_2000_07_29 Ver.3
								time_t tmTemp;
								memcpy(&tmTemp,&pData->fTimeOff,sizeof(time_t));
								IPSSTimeToSystemTime(&tmTemp,&stTime);
#else
								IPSSTimeToSystemTime(&pData->fTimeOff,&stTime);
#endif
								//Ver4 多言語対応 2002.12.12 >>
								if(nCode){	//ユニコード
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,",
										stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
									MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
									nRet = fputws((wchar_t *)wBuffer,fp);
								}else{		//マルチバイト
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,",
										stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
								}
								if(nRet < 0){
									goto FILE_ERR;
								}
								//Ver4 多言語対応 2002.12.12 <<
							}
#ifdef FILETIME_VERSTION
							if(pData->fTimeConfirm.dwLowDateTime == 0){
#else
								if(pData->fTimeConfirm == 0){
#endif
									//Ver4 多言語対応 2002.12.12 >>
									if(nCode){	//ユニコード
										sprintf(cBuffer,",");
										MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
										nRet = fputws((wchar_t *)wBuffer,fp);
									}else{			//マルチバイト
										nRet = fprintf(fp,",");
									}
									if(nRet < 0){
										goto FILE_ERR;
									}
								} else {
#ifdef FILETIME_VERSTION
									FileTimeToLocalFileTime( &pData->fTimeConfirm, &ftLocal );
									FileTimeToSystemTime( &ftLocal, &stTime ); 
#elif defined(_WIN32_WCE)	// SAKAUE_2000_07_29 Ver.3
									time_t tmTemp;
									memcpy(&tmTemp,&pData->fTimeConfirm,sizeof(time_t));
									IPSSTimeToSystemTime(&tmTemp,&stTime);
#else
									IPSSTimeToSystemTime(&pData->fTimeConfirm,&stTime);
#endif
									//Ver4 多言語対応 2002.12.12 >>
									if(nCode){	//ユニコード
										sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
										MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
										nRet = fputws((wchar_t *)wBuffer,fp);
									}else{		//マルチバイト
										nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
									}
									if(nRet < 0){
										goto FILE_ERR;
									}
								}
								//Ver4 多言語対応 2002.12.12 >>
								IPSSGetAlarmString( pHandle, pData->wID, wLangNum, szMessage );
#ifdef _UNICODE
								if(nCode){
									sprintf(cBuffer,"%d,%d,%d,%d,\"",pData->ulOnCnt,pData->dOpt[0].data.sData,
										pData->dOpt[1].data.sData,pData->dOpt[2].data.sData);
									MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
									if((nRet = fputws((wchar_t *)wBuffer,fp)) >= 0){
										wcscpy(wBuffer,szMessage);
										if((nRet = fputws((wchar_t *)wBuffer,fp)) >= 0){
											sprintf(cBuffer,"\"\r\n");
											MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
											nRet = fputws((wchar_t *)wBuffer,fp);
										}
									}
								}else{
									// todo 3. 2008/01/17 [NSV710]CB85対応
									WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMessage, -1, szMsg, sizeof(szMsg) - 1, NULL, NULL);
									nRet = fprintf(fp,"%d,%d,%d,%d,\"%s\"\n",pData->ulOnCnt,pData->dOpt[0].data.sData,
										pData->dOpt[1].data.sData,pData->dOpt[2].data.sData,szMsg);
								}
#else
								if(nCode){
									sprintf(cBuffer,"%d,%d,%d,%d,",pData->ulOnCnt,pData->dOpt[0].data.sData,
										pData->dOpt[1].data.sData,pData->dOpt[2].data.sData);
									MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
									if((nRet = fputws(wBuffer,fp)) >= 0){
										MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,szMessage,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
										if((nRet = fputws(wBuffer,fp)) >= 0){
											sprintf(cBuffer,"\"\r\n");
											MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
											nRet = fputws(wBuffer,fp);
										}
									}
								}else{
									nRet = fprintf(fp,"%d,%d,%d,%d,\"%s\"\n",pData->ulOnCnt,pData->dOpt[0].data.sData,
										pData->dOpt[1].data.sData,pData->dOpt[2].data.sData,szMessage);
								}
#endif
								if(nRet < 0){
									goto FILE_ERR;
									
								}
							}
		}
		
		if(pAlarm->nHeadAlarm[nIndex]+1 > 0){
			for(i=0;i<=pAlarm->nHeadAlarm[nIndex];i++){
				pData = &pAlarm->pData[nIndex][i];
				if(pData->nDeleted) continue;
				if( wSaveData[8] == 1 ){
#ifdef FILETIME_VERSTION
					FileTimeToLocalFileTime( &pData->fTimeOn, &ftLocal );
					FileTimeToSystemTime( &ftLocal, &stTime ); 
#elif defined(_WIN32_WCE)	// SAKAUE_2000_07_29 Ver.3
					time_t tmTemp;
					memcpy(&tmTemp,&pData->fTimeOn,sizeof(time_t));
					IPSSTimeToSystemTime(&tmTemp,&stTime);
#else
					IPSSTimeToSystemTime(&pData->fTimeOn,&stTime);
#endif
					stComp.wYear = wSaveData[9];
					stComp.wMonth = wSaveData[10];
					stComp.wDay = wSaveData[11];
					stComp.wHour = wSaveData[12];
					stComp.wMinute = wSaveData[13];
					stComp.wSecond = wSaveData[14];
					lDiff = CompareTime( &stTime, &stComp );
					if( wSaveData[16] == 0 ) lDiff /= 3600;
					if( wSaveData[17] == 0 ){
						if( lDiff >= 0 || wSaveData[15] < lDiff ) continue;
					}else if( wSaveData[17] == 1 ){
						if( lDiff <= -1*wSaveData[15]/2 || lDiff >= wSaveData[15]/2 ) continue;
					}else if( wSaveData[17] == 2 ){
						if( lDiff <= 0 || wSaveData[15] > lDiff ) continue;
					}
				}
				//Ver4 多言語対応 2002.12.12 >>
				if(nCode){	//ユニコード
					sprintf(cBuffer,"%d,",pData->wID+1);
					MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
					nRet = fputws((wchar_t *)wBuffer,fp);
					
				}else{		//マルチバイト
					nRet = fprintf(fp,"%d,",pData->wID+1);
				}
				if(nRet < 0){
					goto FILE_ERR;
				}
#ifdef FILETIME_VERSTION
				FileTimeToLocalFileTime( &pData->fTimeOn, &ftLocal );
				FileTimeToSystemTime( &ftLocal, &stTime ); 
#elif defined(_WIN32_WCE)	// SAKAUE_2000_07_29 Ver.3
				time_t tmTemp;
				memcpy(&tmTemp,&pData->fTimeOn,sizeof(time_t));
				IPSSTimeToSystemTime(&tmTemp,&stTime);
#else
				IPSSTimeToSystemTime(&pData->fTimeOn,&stTime);
#endif
				//Ver4 多言語対応 2002.12.12 >>
				if(nCode){	//ユニコード
					sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,",
						stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
					MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
					nRet = fputws((wchar_t *)wBuffer,fp);
				}else{
					nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,",
						stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
				}
				if(nRet < 0){
					goto FILE_ERR;
				}
#ifdef FILETIME_VERSTION
				if(pData->fTimeOff.dwLowDateTime == 0){
#else
					if(pData->fTimeOff == 0){
#endif
						//Ver4 多言語対応 2002.12.12 >>
						if(nCode){
							sprintf(cBuffer,",");
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							nRet = fputws((wchar_t *)wBuffer,fp);
						}else{
							nRet = fprintf(fp,",");
						}
						if(nRet < 0){
							goto FILE_ERR;
						}
					} else {
#ifdef FILETIME_VERSTION
						FileTimeToLocalFileTime( &pData->fTimeOff, &ftLocal );
						FileTimeToSystemTime( &ftLocal, &stTime ); 
#elif defined(_WIN32_WCE)	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						memcpy(&tmTemp,&pData->fTimeOff,sizeof(time_t));
						IPSSTimeToSystemTime(&tmTemp,&stTime);
#else
						IPSSTimeToSystemTime(&pData->fTimeOff,&stTime);
#endif
						//Ver4 多言語対応 2002.12.12 >>
						if(nCode){	//ユニコード
							sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,",
								stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							nRet = fputws((wchar_t *)wBuffer,fp);
						}else{		//マルチバイト
							nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,",
								stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
						}
						if(nRet < 0){
							goto FILE_ERR;
						}
					}
#ifdef FILETIME_VERSTION
					if(pData->fTimeConfirm.dwLowDateTime == 0){
#else
						if(pData->fTimeConfirm == 0){
#endif
							//Ver4 多言語対応 2002.12.12 >>
							if(nCode){	//ユニコード
								sprintf(cBuffer,",");
								MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
								nRet = fputws((wchar_t *)wBuffer,fp);
							}else{		//マルチバイト
								nRet = fprintf(fp,",");
							}
							if(nRet < 0){	
								goto FILE_ERR;
							}
						} else {
#ifdef FILETIME_VERSTION
							FileTimeToLocalFileTime( &pData->fTimeConfirm, &ftLocal );
							FileTimeToSystemTime( &ftLocal, &stTime ); 
#elif defined(_WIN32_WCE)	// SAKAUE_2000_07_29 Ver.3
							time_t tmTemp;
							memcpy(&tmTemp,&pData->fTimeConfirm,sizeof(time_t));
							IPSSTimeToSystemTime(&tmTemp,&stTime);
#else
							IPSSTimeToSystemTime(&pData->fTimeConfirm,&stTime);
#endif
							//Ver4 多言語対応 2002.12.12 >>
							if(nCode){	//ユニコード
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,",
									stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
								MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
								nRet = fputws((wchar_t *)wBuffer,fp);
								
							}else{		//マルチバイト
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,",
									stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
							}
							if(nRet < 0){
								goto FILE_ERR;
							}
						}
						//Ver4 多言語対応 2002.12.12 >>
						IPSSGetAlarmString( pHandle, pData->wID, wLangNum, szMessage );
#ifdef _UNICODE
						if(nCode){
							sprintf(cBuffer,"%d,%d,%d,%d,\"",pData->ulOnCnt,pData->dOpt[0].data.sData,
								pData->dOpt[1].data.sData,pData->dOpt[2].data.sData);
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							if((nRet = fputws((wchar_t *)wBuffer,fp)) >= 0){
								wcscpy(wBuffer,szMessage);
								if((nRet = fputws((wchar_t *)wBuffer,fp)) >= 0){
									sprintf(cBuffer,"\"");
									MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
									if((nRet = fputws((wchar_t *)wBuffer,fp)) >= 0){
										nRet = fputws((wchar_t *)wRetCode,fp);
									}
								}					
							}
						}else{
							// todo 3. 2008/01/17 [NSV710]CB85対応
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMessage, -1, szMsg, sizeof(szMsg) - 1, NULL, NULL);
							nRet = fprintf(fp,"%d,%d,%d,%d,\"%s\"",pData->ulOnCnt,pData->dOpt[0].data.sData,
								pData->dOpt[1].data.sData,pData->dOpt[2].data.sData,szMsg);
							if(nRet >= 0){
								nRet = fputs(cRetCode,fp);
							}
						}
#else
						if(nCode){
							sprintf(cBuffer,"%d,%d,%d,%d,\"",pData->ulOnCnt,pData->dOpt[0].data.sData,
								pData->dOpt[1].data.sData,pData->dOpt[2].data.sData);
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							if((nRet = fputws(wBuffer,fp)) >= 0){
								MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,szMessage,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));	
								if((nRet = fputws(wBuffer,fp)) >= 0){
									sprintf(cBuffer,"\"");
									MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
									if((nRet = fputws(wBuffer,fp)) >= 0){
										nRet = fputws(wRetCode,fp);
									}
								}
							}
						}else{
							nRet = fprintf(fp,"%d,%d,%d,%d,\"%s\"",pData->ulOnCnt,pData->dOpt[0].data.sData,
								pData->dOpt[1].data.sData,pData->dOpt[2].data.sData,szMessage);
							if(nRet >= 0){
								nRet = fputs(cRetCode,fp);
							}
						}
#endif
						if(nRet < 0){
							goto FILE_ERR;
						}
					}
		}
		// 2006.11.08	todo 2.
		if(pprgGlobal->getalarmlogsave() == 0){
			if(nCode){
				nRet = CF_close(fp,szFname,"wb");
			}else{
				nRet = CF_close(fp,szFname,"w");
			}
		}else{
			fclose( fp );
		}
		if (nRet == EOF) {
			// 2006.11.08	todo 2.
			if(pprgGlobal->getalarmlogsave() == 0){
				CF_delete(szFname,S_IWRITE);
			}else{
				unlink( szFname );
			}
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
			return -2;
		}
	}
	
	if( nTypeOrg == 2 ){
		wSaveData[0] = 0;
		wSaveData[1] = 1;
		IPSSSetMemData( pHandle, &pAlarm->addressSaveCtrl, &wSaveData, 2, 0, CHECK_CHANNEL, false );
	}
	
	PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
	return 0;
	
FILE_ERR:
	if(fp){
		// 2006.11.08	todo 2.
		if(pprgGlobal->getalarmlogsave() == 0){
			if(nCode){
				CF_close(fp,szFname,"wb");
			}else{
				CF_close(fp,szFname,"w");
			}
		}else{
			fclose( fp );
		}
	}
	
	// 2006.11.08	todo 2.
	if(pprgGlobal->getalarmlogsave() == 0){
		CF_delete(szFname,S_IWRITE);
	}else{
		unlink( szFname );
	}
	PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);
	PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
	return -2;
	//Ver4 多言語対応 2002.12.12 <<
}

////////////////////////////////////////////////////////////////////////////////
// [NSV820] 日圧向け専用処理
						
/////////////////////////////////////////////////////////////////////////////
/**
 * ＣＳＶデータに改行コードを書き込む関数です。\n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 *
 * @return int 0>：正常完了 0≦：ファイル書込み失敗 \n
 *              
 * @see WriteAlarmMsg()
 * @note 
 */
static int LogNewline(FILE *fp, int nCode)
{
#ifdef _LINUX
	char	cRetCode[3] = { 0x0D, 0x0A, 0x00 };				//改行コード
	WCHAR	wRetCode[3] = { 0x000D, 0x000A, 0x0000 };		//改行コード
#else
	WCHAR 	wBuffer[256];
	char 	cBuffer[256];
#endif
	int		nRet=0;
#ifdef _LINUX
		if(nCode){
			nRet = fputws((wchar_t *)wRetCode,fp);
		}else{
			nRet = fputs(cRetCode,fp);
		}
#else
	if(nCode){	// ユニコード
		sprintf(cBuffer,"\r\n");
		MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
		nRet = fputws(wBuffer,fp);
	}else{		// マルチバイトコード
		nRet = fprintf(fp,"\n");
	}
#endif
	return nRet;
}

/**
* OpenCFFileの説明
* CFカードのファイルをオープンする関数。\n
* @param char* szPath \n
*         I: ファイルパス\n
* @param int nCode \n
*         I: 文字コード\n
* @return オープン成功：ファイルポインター\n
*		  オープン失敗：NULL \n
* @see DataLoggerFileAlmSave()\n
* @note 008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
FILE* OpenCFFile(char* szPath, int nCode)
{
	// CFカード有無チェック
//================================
//NSv3 porting : to check directory
//================================
#ifndef _LINUX
	if (access(CF_ROOT, S_IFDIR)!=0){
#else
	if (access(CF_ROOT, 0)!=0){		//NSv3 porting : to check directory
#endif
		return NULL;
	}

	// 有無チェック→無ければ作成する
//=================================
//[NSV3 Porting] : to check directory
//=================================
#ifndef _LINUX
	if (access(CF_DIR_FOR_ALARM, S_IFDIR)!=0) {
#else
	if (access(CF_DIR_FOR_ALARM, 0)!=0) {		//NSv3 porting : to check directory
#endif
		if (CF_makdir(CF_DIR_FOR_ALARM, 0, 0) != 0) {
			return NULL;
		}
	}

	// CFカードのファイルをオープンする
	return 	CF_open(szPath, nCode ? "wb": "w");
}

/////////////////////////////////////////////////////////////////////////////
/**
* WriteAlarmMsgの説明
* アラーム/イベントメッセージを書き込む関数。\n
* @param void *pHandle \n
*         I: ハンドル\n
* @param FILE* fp \n
*         I: ファイルポインター\n
* @param WORD wAlarmID \n
*         I: アラームID\n
* @param WORD wLangNum \n
*         I: 銘版\n
* @param int nCode \n
*         I: 文字コード\n
* @return >0 :書き込む文字数 \n
*		  <0 :書き込む失敗 \n
*
* @see WriteAlarmData()\n
* @note 008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
static int WriteAlarmMsg(void *pHandle, FILE* fp, WORD wAlarmID, WORD wLangNum, int nCode)
{
	TCHAR szMessage[128];
	char Buffer[128];
	int nRet;

	// CX-Dにて登録されているアラームメッセージを出力する
	if (!IPSSGetAlarmString(pHandle, wAlarmID, wLangNum, szMessage)) {
		return 0;
	}
					
	if (nCode) {
		nRet = fputws((wchar_t *)szMessage, fp);
	}
	else {
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMessage, -1, Buffer, sizeof(Buffer)-1, NULL, NULL);
		nRet =fputs(Buffer, fp);
	}

	return nRet;
}

/////////////////////////////////////////////////////////////////////////////
/**
* WriteAlarmDataの説明
* 指定したアラーム/イベント履歴を出力する関数。\n
* @param void *pHandle \n
*         I: ハンドル\n
* @param FILE* fp \n
*         I: ファイルポインター\n
* @param PANEL_ALARM_DATA* pFirstAlarm \n
*         I: 指定した最初のアラームデータポインター(出力する時含む)\n
* @param PANEL_ALARM_DATA* pLastAlarm \n
*         I: 指定した最後のアラームデータポインター(出力する時含まない)\n
* @param WORD wLangNum \n
*         I: 銘版\n
* @param int nCode \n
*         I: 文字コード\n
* @return int 0：正常完了 -1：異常完了\n
*
* @see DataLoggerFileAlmSave()\n
* @note 008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
static int WriteAlarmData(void *pHandle, FILE* fp, PANEL_ALARM_DATA* pFirstAlarm, PANEL_ALARM_DATA* pLastAlarm, WORD wLangNum, int nCode)
{
	char cBuffer[256];
	WCHAR wBuffer[256];
	TCHAR szMessage[128]={0};
	int nRet;

#ifdef FILETIME_VERSTION
	FILETIME ftLocal;
#endif
	SYSTEMTIME Time;

	for (; pFirstAlarm < pLastAlarm; pFirstAlarm++) {

		if(pFirstAlarm->nDeleted) {
			continue;
		}

		// 発生時刻（time_tデータ）をシステム時間へ変換する
#ifdef FILETIME_VERSTION
		FileTimeToLocalFileTime( &pFirstAlarm->fTimeOn, &ftLocal );
		FileTimeToSystemTime( &ftLocal, &Time ); 
#else
		IPSSTimeToSystemTime(&pFirstAlarm->fTimeOn, &Time);
#endif		
		sprintf(cBuffer, "%04d/%d/%d,%02d:%02d:%02d,\"", Time.wYear, Time.wMonth, Time.wDay, Time.wHour, Time.wMinute, Time.wSecond);
		if (nCode) {
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED, cBuffer, -1, wBuffer, sizeof(wBuffer)/sizeof(WCHAR));
			nRet = fputws((wchar_t *)wBuffer,fp);
		}
		else {
			nRet = fputs(cBuffer, fp);
		}

		if (nRet < 0) {
			return -1;
		}
		
		// アラームメッセージを書き込む
		if (WriteAlarmMsg(pHandle, fp, pFirstAlarm->wID, wLangNum, nCode) < 0) {
			return -1;
		}
		// メッセージの後に""でくくる
		sprintf(cBuffer, "\"");
		if (nCode) {
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED, cBuffer, -1, wBuffer, sizeof(wBuffer)/sizeof(WCHAR));
			nRet = fputws((wchar_t *)wBuffer,fp);
		}
		else {
			nRet = fputs(cBuffer, fp);
		}
		// LFを書き込む
		if (LogNewline(fp, nCode) < 0) {
			return -1;
		}		
	}

	return 0;
}

/////////////////////////////////////////////////////////////////////////////
/**
* DataLoggerFileAlmSaveの説明
* アラーム/イベント履歴フォーマットに対応したCSVファイルを出力する関数。\n
* @param void *pHandle \n
*         I: ハンドル\n
* @param PANEL_ALARM_DATA pAlarm \n
*         I: アラームデータ\n
* @param int nCode \n
*         I: 文字コード\n
* @return int 0：正常完了 -1：異常完了\n
*
* @see AlmSave()\n
* @note 008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
static int DataLoggerFileAlmSave(void *pHandle, PPANEL_ALARM_RUN pAlarm, int nCode)
{
	// ファイルの全パス名を作成する
	FILE* fp;	
	SYSTEMTIME Time;
	time_t TempTime = time(NULL);
	IPSSTimeToSystemTime(&TempTime, &Time);
	char szPath[MAX_PATH+1];
	//TODO(NB_V1):SDカード対応する
	strcpy(szPath, CF_DIR_FOR_ALARM);
	sprintf(szPath + strlen(szPath), ALARM_FILE_NAME, Time.wYear, Time.wMonth, Time.wDay, Time.wHour);
	//TODO(NB_V1):SDカード対応する
	if ((fp = OpenCFFile(szPath, nCode)) == NULL) {
		return -1;
	}
	
	// ファイルヘッダーでユニコードフラグを書き込む
	if (nCode) {
		WORD wHeader = 0xFEFF;
#ifdef CPU_BIGEND
		IPSSChgEndian16((short*)&wHeader);
#endif //#ifdef CPU_BIGEND
		if (fwrite(&wHeader, sizeof(WORD), 1, fp) != 1) {
			CF_close(fp,szPath,"wb");
			return -1;
		}
	}

	WORD wLangNum = IPSSGetCurrentLanguage(pHandle);
	int nHead;
	int nLast;	
	WORD wRingFlag[] = {ALARM_DATA_RINGED, EVENT_DATA_RINGED};

	for (int nType=0; nType<2; nType++) { // 0: アラーム, 1: イベント
		if (pAlarm->nHeadAlarm[nType] < 0 || pAlarm->nMaxAlarm[nType] == 0) {
			continue;
		}
		
		nHead = pAlarm->nHeadAlarm[nType]+1;
		nLast = pAlarm->nMaxAlarm[nType];
		
		// 履歴データがリングしている場合は、一番古いレコードから最後のレコードまでの履歴データを出力する
		if (pAlarm->wFlag & wRingFlag[nType]) { 
			if (WriteAlarmData(pHandle, fp, pAlarm->pData[nType]+nHead, pAlarm->pData[nType]+nLast, wLangNum, nCode) < 0) {
				if(nCode){
					CF_close(fp,szPath,"wb");
				}else{
					CF_close(fp,szPath,"w");
				}
				return -1;
			}
		}

		// 履歴の先頭から最新データを出力する
		if (nHead > 0) {
			if (WriteAlarmData(pHandle, fp, pAlarm->pData[nType], pAlarm->pData[nType]+nHead, wLangNum, nCode) < 0) {
				if(nCode){
					CF_close(fp,szPath,"wb");
				}else{
					CF_close(fp,szPath,"w");
				}
				return -1;
			}
		}
	}

	if(nCode){
		CF_close(fp,szPath,"wb");
	}else{
		CF_close(fp,szPath,"w");
	}
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
/**
* GetAlarmTimeSpanの説明
* 間隔時間を計算する関数。\n
* @param PANEL_ALARM_DATA* pData \n
*         I: アラームデータポインター\n
* @return 間隔時間\n
*
* @see SumAlarmTime()\n
* @note 008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
static DWORD GetAlarmTimeSpan(PANEL_ALARM_DATA* pData)
{
#ifdef FILETIME_VERSTION
	// 開始時間
	__int64 nTimeOn = pData->fTimeOn.dwHighDateTime;
	nTimeOn <<= 32;
	nTimeOn |= pData->fTimeOn.dwLowDateTime;

	if (nTimeOn == 0) {
		return 0;
	}

	nTimeOn /= 10000000; // 100ナノ秒から秒にコンバートする

	// 終了時間
	__int64 nTimeOff = pData->nTimeOff.dwHighDateTime;
	nTimeOff <<= 32;
	nTimeOff |= pData->nTimeOff.dwLowDateTime;
	
	if (nTimeOff == 0) {
		SYSTEMTIME SysTime;
		FILETIME FileTime;
		GetSystemTime(&SysTime);
		SystemTimeToFileTime(&SysTime, &FileTime);
		
		nTimeOff = FileTime.dwHighDateTime;
		nTimeOff <<= 32;
		nTimeOff |= FileTime.dwLowDateTime;
	}

	nTimeOff /= 10000000; // 100ナノ秒から秒にコンバートする

	// 間隔時間を計算する
	nTimeOff -= nTimeOn;

	if (nTimeOff > MAX_TIME_SPAN) {
		return MAX_TIME_SPAN;
	}
	else  {
		return nTimeOff;
	}
#else // #ifdef FILETIME_VERSTION
	if (pData->fTimeOn == 0) {
		return 0;
	}
	time_t TimeOff = pData->fTimeOff;
	if (TimeOff == 0) {
		TimeOff = time(NULL);
	}

	DWORD dwSpan = (DWORD)TimeOff - (DWORD)pData->fTimeOn;

	if (dwSpan > MAX_TIME_SPAN) {
		return MAX_TIME_SPAN;
	}
	else {
		return dwSpan;
	}
#endif // #ifdef FILETIME_VERSTION
}

/////////////////////////////////////////////////////////////////////////////
/**
* SumAlarmTimeの説明
* アラーム累積時間を計算して、ID、メッセージ、発生回数と累積時間を書き込む\n
* @param void *pHandle \n
*         I: ハンドル\n
* @param FILE* fp \n
*         I: ファイルポインター\n
* @param PANEL_ALARM_DATA* pFirst \n
*         I: 指定した最初のアラームデータポインター(書き込む時含む)\n
* @param PANEL_ALARM_DATA* pLast \n
*         I: 指定した最後のアラームデータポインター(書き込む時含まない)\n
* @param WORD wLangNum \n
*         I: 銘版\n
* @param int nCode \n
*         I: 文字コード\n
* @return int 0：正常完了 -1：異常完了\n
*
* @see DataLoggerFileAlmAnlSave()\n
* @note 08.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
static int SumAlarmTime(void * pHandle, FILE* fp, PANEL_ALARM_DATA* pFirst, PANEL_ALARM_DATA* pLast, WORD wLangNum, int nMaxAlram, int nCode)
{
	int nRet;
	TCHAR szMessage[128];
	char cBuffer[256+1];
	WCHAR wBuffer[20];
	

	for (WORD wID=0; wID<nMaxAlram; wID++) 
	{
		DWORD dwTotal = 0;
		unsigned long ulCount;
		
		if (pFirst<pLast && wID == pFirst->wID) { // アラーム履歴がある
			for (;pFirst<pLast && wID == pFirst->wID; pFirst++) {
				if (!pFirst->nDeleted) { // 削除したアラームを無視
					dwTotal += GetAlarmTimeSpan(pFirst);
					if (dwTotal > MAX_TIME_SPAN) {
						dwTotal = MAX_TIME_SPAN;
					}				
				}
			}
			ulCount = (pFirst-1)->ulOnCnt;
		}
		else { // アラーム履歴がない
			ulCount = 0;
		}
		// アラームIDを書き込む
		sprintf(cBuffer, "%d,\"", wID+1);
		if (nCode) {
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED, cBuffer, -1, wBuffer, sizeof(wBuffer)/sizeof(wBuffer[0]));
			nRet = fputws((wchar_t *)wBuffer, fp);
		}
		else {
			nRet = fputs(cBuffer, fp);
		}

		if (nRet < 0) {
			return -1;
		}

		// アラームメッセージを書き込む
		if (WriteAlarmMsg(pHandle, fp, wID, wLangNum,nCode) < 0) {
			return -1;
		}

		// 発生回数と累積時間を書き込む
		sprintf(cBuffer, "\",%d, %d", ulCount, dwTotal);
		if (nCode) {
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED, cBuffer, -1, wBuffer, sizeof(wBuffer)/sizeof(wBuffer[0]));
			if ((nRet = fputws((wchar_t *)wBuffer, fp)) >= 0) {
				nRet=LogNewline(fp, nCode);
			}
			
		}
		else {
			if ((nRet = fputs(cBuffer, fp)) >= 0) {
				nRet=LogNewline(fp, nCode);
			}
		}
		
		if (nRet < 0) {
			return -1;
		}
	}

	return 0;
}

/////////////////////////////////////////////////////////////////////////////
/**
* AlarmComparerの説明
* アラームソートの比較関数。\n
* @param void* left \n
*         I: 要素1のポインター\n
* @param void* right \n
*         I: 要素2のポインター\n
* @return \n
*
* @see DataLoggerFileAlmAnlSave()\n
* @note 008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */

static  int AlarmComparer(const void* left, const void* right)
{
	PANEL_ALARM_DATA* pLeft, *pRight;

	pLeft = (PANEL_ALARM_DATA*)left;
	pRight = (PANEL_ALARM_DATA*)right;
	
	if (pLeft->wID != pRight->wID) {
		return pLeft->wID - pRight->wID;
	}
	else {
#ifdef FILETIME_VERSTION
		return CompareFileTime(pLeft->fTimeOn, pRight->fTimeOn);
#else
		return (unsigned long)pLeft->fTimeOn - (unsigned long)pRight->fTimeOn;
#endif
	}
}
#if defined(__cplusplus)
}
#endif /* __cplusplus */
/////////////////////////////////////////////////////////////////////////////
/**
* DataLoggerFileAlmAnlSaveの説明
* アラーム解析データCSVファイルを出力する。\n
* @param void *pHandle \n
*         I: ハンドル\n
* @param PPANEL_ALARM_RUN pAlarm \n
*         I: アラームデータ\n
* @param int nCode \n
*         I: 文字コード\n
* @return int 0：正常完了 -1：異常完了 \n
*
* @see AlmSave()\n
* @note 008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログのCSVファイル保存)\n
*/
static int DataLoggerFileAlmAnlSave(void *pHandle, PPANEL_ALARM_RUN pAlarm, int nCode)
{
	FILE* fp;
	SYSTEMTIME Time;
	time_t TempTime = time(NULL);
	IPSSTimeToSystemTime(&TempTime, &Time);
	// ファイルの全パス名を作成する
	char szPath[MAX_PATH+1];
	//TODO(NB_V1):SDカード対応する
	strcpy(szPath, CF_DIR_FOR_ALARM);
	sprintf(szPath + strlen(szPath), ALARM_NL_FILE_NAME, Time.wYear, Time.wMonth, Time.wDay, Time.wHour);
	//TODO(NB_V1):SDカード対応する
	if ((fp = OpenCFFile(szPath, nCode)) == NULL) {
		return -1;
	}
	
	// ファイルヘッダーでユニコードフラグを書き込む
	if (nCode) {
		WORD wHeader = 0xFEFF;
#ifdef CPU_BIGEND
		IPSSChgEndian16((short*)&wHeader);
#endif //#ifdef CPU_BIGEND
		if (fwrite(&wHeader, sizeof(WORD), 1, fp) != 1) {
			CF_close(fp,szPath,"wb");
			return -1;
		}
	}
	
	int nHead;
	int nLast;	
	PANEL_ALARM_DATA* pData, *pFirst= 
		(PANEL_ALARM_DATA*)malloc((pAlarm->nMaxAlarm[0]+pAlarm->nMaxAlarm[1] )*sizeof(PANEL_ALARM_DATA));
	
	if (pFirst == NULL) {
		return -1;
	}

	WORD wRingFlag[] = {ALARM_DATA_RINGED, EVENT_DATA_RINGED};

	pData = pFirst;
	// アラームログをバッファにコピーする
	for (int nType=0; nType<2; nType++) { // 0:アラーム, 1:イベント
		if (pAlarm->nHeadAlarm[nType] < 0 || pAlarm->nMaxAlarm[nType] == 0) {
			continue;
		}

		nHead = pAlarm->nHeadAlarm[nType]+1;
		nLast = pAlarm->nMaxAlarm[nType];
		// リングしている場合は、古いデータをバッファにコピーする
		if (pAlarm->wFlag & wRingFlag[nType]) {
			memcpy(pData, pAlarm->pData[nType]+nHead, sizeof(PANEL_ALARM_DATA)*(nLast-nHead));
			pData += nLast-nHead;
		}
		
		// 履歴の先頭から最新データをバッファにコピーする
		memcpy(pData, pAlarm->pData[nType], sizeof(PANEL_ALARM_DATA)*nHead);
		pData += nHead;
	}

	// 昇順でソートする
	qsort(pFirst, pData-pFirst, sizeof(PANEL_ALARM_DATA), AlarmComparer);
	WORD wLangNum = IPSSGetCurrentLanguage(pHandle);

	// アラーム累積時間を計算して、情報を出力する
	if (SumAlarmTime(pHandle, fp, pFirst, pData, wLangNum, pAlarm->lItemNum, nCode) < 0) {
		if(nCode){
			CF_close(fp,szPath,"wb");
		}else{
			CF_close(fp,szPath,"w");
		}
		free(pFirst);
		return -1;
	}
	
	free(pFirst);
	if(nCode){
		CF_close(fp,szPath,"wb");
	}else{
		CF_close(fp,szPath,"w");
	}
	return 0;
}

