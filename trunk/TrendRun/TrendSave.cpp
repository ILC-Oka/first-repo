//
//	Trend data CSV保存処理
//
//
#include "TrendCommonInclude.h"
#include "CFfuncs.h"

#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/mount.h>

#if 0
#ifdef	_OS9000
#include "nsbs.h"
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
#endif

#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>

#include <io.h>
#include <time.h>
#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */

#ifdef	_OS9000
#include "host.h"
#include "CFfuncs.h"	// CFアクセス関数用 2002.04.03 T.Shimizu
#endif //_OS9000

#endif // #if 0
// NSでは、未使用
long CompareTime( SYSTEMTIME *st1, SYSTEMTIME *st2 )
{
	short nComp = 0;
	long lDiff;

#ifdef _LINUX
	ASSERT((st1 != NULL) && (st2 != NULL));
#endif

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

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * OFFSET出力時、先頭行にOFFSET開始時間をCSVに出力する関数です。\n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param int nType \n
 * 			I:出力形式(1:時刻のみ/3:Tick付き/8:OFFSET時間)
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 * @param time_t tmStartTime \n
 * 			I:開始時刻(オフセット時間でないときは参照しない)
 * @param WORD nStartTick \n
 * 			I:開始時刻のチック(オフセット時間でないときは参照しない)
 * @return int 0>：正常完了 0≦：ファイル書込み失敗 \n
 */
static int OffsetLineOutputStartTime(FILE *fp,int nType,int nCode,time_t tmStartTime,WORD nStartTick)
{			
	int nRet=0;
#ifdef FILETIME_VERSION
	FILETIME ftLocal;
#endif
	SYSTEMTIME stTime;
	char szBuf[100];
	WCHAR szBufW[100];
#ifdef FILETIME_VERSION
	FileTimeToLocalFileTime( &tmStartTime, &ftLocal );
	FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
	IPSSTimeToSystemTime( &tmStartTime, &stTime ); 
#endif
	if(nType == 5) {				// 秒まで出力
		sprintf(szBuf, "OFFSET,%d/%02d/%02d %02d:%02d:%02d",
					stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
	}else {							// ﾐﾘ秒出力
		stTime.wMilliseconds = nStartTick;
		sprintf(szBuf, "OFFSET,%d/%02d/%02d %02d:%02d:%02d.%03d",
					stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,stTime.wMilliseconds);
	}
//	printf("[%d]OffsetLineOutputStartTime no Ring OFFSET START TIME [%s]\n",__LINE__,szBuf);
	if(nCode){
		MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED, szBuf, -1, szBufW, sizeof(szBufW)/sizeof(WCHAR));
		nRet = fputws((const wchar_t*)szBufW,fp);
	}else{
		fputs(szBuf, fp);
	}
	return nRet;
	
}
///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * データログの時間データを生成・保存する関数です。\n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param time_t fTime \n
 * 			I:時刻データ(OFFSET時刻指定時経過時間) \n
 * @param WORD wTick \n
 * 			I:Tickデータ(OFFSET時刻指定時経過Tick) \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 * @param int nType \n
 * 			I:出力形式(1:時刻のみ/3:Tick付き/8:OFFSET時間)
 * @param time_t tmStartTime \n
 * 			I:開始時刻(オフセット時間でないときは参照しない)
 * @param WORD nStartTick \n
 * 			I:開始時刻のチック(オフセット時間でないときは参照しない)
 * @param BOOL bSPU \n
 * 			I:SPUﾌﾗｸﾞ
 *
 * @return int 0>：正常完了 0≦：ファイル書込み失敗 \n
 * @todo 1. 2004.03.03 [NSV6]$Lのﾃﾞｰﾀで出力するためﾊﾟﾗﾒｰﾀ変更
 * @see TrendCSVOutInVAddressToHTime(), TrendCSVOutInVTimeToHAddress()
 * @note 2003.08.11 [NSV5]機能改善ﾃﾞｰﾀﾛｸﾞCSV保存形式変更時、新規作成
 *			2004-04-12 [NSV6]オフセット形式保存に対応
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 */
static void sub_offset (const __TIMESTMP__ * tsNow, const __TIMESTMP__ * tsLst, time_t *tm, WORD *offtick)
{
	int32	tickNow = (int32)tsNow->tick;
	int32	tickLst = (int32)tsLst->tick;
	*tm 	= tsNow->time - tsLst->time;
	if( (tickNow-tickLst) < 0 ) 	{
		*tm = (*tm) -1;
		*offtick = (1000+tickNow-tickLst);
	} else {
		*offtick = tickNow - tickLst;
	}
}

int LogTimeGeneration( FILE *fp, time_t fTime, WORD wTick, int nCode, int nType, time_t tmStartTime = 0, WORD nStartTick = 0  );
static int LogTimeGeneration( FILE *fp, time_t fTime, WORD wTick, int nCode, int nType, 
								time_t tmStartTime, WORD nStartTick ,BOOL bSPU)
{
#ifdef FILETIME_VERSION
	FILETIME ftLocal;
#endif
	SYSTEMTIME stTime;
	WCHAR 	wBuffer[256];
	char 	cBuffer[256];
	int		nRet=0;
	
// 2004-04-12	オフセット保存
	time_t tmOffsetTime;
	WORD nOffsetTick = 0;
	long lHours, lRecent;
	WORD wMinutes, wSeconds;
	if(nType == 5 || nType == 7){
		if(nType == 7){
			if( bSPU ) {
				__TIMESTMP__ tsNow,tsStart;
				tsNow.time 	 = fTime; tsNow.tick = wTick;
				tsStart.time = tmStartTime; tsStart.tick = nStartTick;
				sub_offset(&tsNow,&tsStart,&tmOffsetTime,&nOffsetTick);
			} else { 
				if(wTick < nStartTick){
					tmOffsetTime = fTime - tmStartTime - 1;
					nOffsetTick = 500;
				}else{
					tmOffsetTime = fTime - tmStartTime;
					nOffsetTick = wTick - nStartTick;
				}
			}
		}else{
			tmOffsetTime = fTime - tmStartTime;
		}
		lHours = tmOffsetTime / (60 * 60);	// 時間数を計算
		lRecent = tmOffsetTime % (60 * 60);	// 残り時間
		wMinutes = lRecent / 60;
		wSeconds = lRecent % 60;
	}else{
		IPSSTimeToSystemTime( &fTime, &stTime ); 
		if( nType&1 ) {
			if( wTick ) {		// Tickが保存されている場合、wMilliseconds考慮
				stTime.wMilliseconds = wTick;
			}
		}
	}

//printf("CSV Time(%d.%d)\n",fTime,wTick);

	//Ver4 多言語対応 2002.12.12 >>
	if(nCode){	// ユニコード
		// todo 1. NSV6:Tick対応
		if( nType==1 ) {
			sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,",
				stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
		} else if ( nType==3 ){
			sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d.%03d,",
				stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,stTime.wMilliseconds);
		} else if(nType == 5){			// OFFSET時刻出力	2004-04-12
			sprintf(cBuffer,"%02d:%02d:%02d,", lHours, wMinutes, wSeconds);
		} else if(nType == 7){			// OFFSET時刻出力(Tickあり)	2004-04-12
			sprintf(cBuffer,"%02d:%02d:%02d.%03d,", lHours, wMinutes, wSeconds, nOffsetTick);
		}
		MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
		nRet = fputws((const wchar_t*)wBuffer,fp);
	}else{		// マルチバイトコード
		if( nType==1 ) {
			nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,",
				stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
		} else if ( nType == 3 ) {
			nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d.%03d,",
				stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,stTime.wMilliseconds);
		} else if(nType == 5){			// OFFSET時刻出力	2004-04-12
			nRet = fprintf(fp,"%02d:%02d:%02d,", lHours, wMinutes, wSeconds);
		} else if(nType == 7){			// OFFSET時刻出力(Tickあり)	2004-04-12
			nRet = fprintf(fp,"%02d:%02d:%02d.%03d,", lHours, wMinutes, wSeconds, nOffsetTick);
		}
	}
	return nRet;
}


/**
 * データログのアドレスデータを生成・保存する関数です。\n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param PPANEL_DLOG_ITEM pItem \n
 * 			I:データログ設定情報(NSD専用設定) \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 * @param int nPos \n
 * 			I:生成保存するホストアドレスの入っているアイテムの配列番号 \n
 *
 * @return int 0>：正常完了 0≦：ファイル書込み失敗 \n
 *              
 * @todo 1. 2004.02.03 NSV6:PNLHostNoToNameOM()->IPSSHostNoToNameOM()に変更
 * @todo 2. 2005.03.03 NSV7:IPSSHostNoToNameOM()削除(IPSSChangeDeviceString関数で対応)
 * kajikawa 2008.01.28 アドレス文字列のサイズ情報引数を追加
 * @see TrendCSVOutInVAddressToHTime(), TrendCSVOutInVTimeToHAddress()
 * @note 2003.08.11 [NSV5]機能改善ﾃﾞｰﾀﾛｸﾞCSV保存形式変更時、新規作成
 *
 */
static int LogAddressGeneration(void *pHandle, FILE *fp, PPANEL_DLOG_ITEM pItem, int nCode, int nPos )
{
	WCHAR 	wBuffer[256];
	char 	cBuffer[256];
	_TCHAR 	szDev[100];
	char 	szDevw[100];
	int		nRet=0;
	
	// ホスト文字列に変換
	IPSSChangeDeviceString(pHandle,&pItem->data[nPos].addressLog,szDev,sizeof(szDevw));
#ifdef _UNICODE
	//Ver4 多言語対応 2002.12.12 >>
	if(nCode){	// ユニコード
		if((nRet=fputws((const wchar_t*)szDev,fp)) >= 0){
			sprintf(cBuffer,",");
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
			nRet = fputws((const wchar_t*)wBuffer,fp);
		}				
	}else{		// マルチバイトコード
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szDev, -1, szDevw, 100, NULL, NULL);
		nRet = fprintf(fp,"%s,",szDevw);
	}
#else
	//Ver4 多言語対応 2002.12.12 >>
	if(nCode){	// ユニコード
		MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,szDev,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
		if((nRet = fputws(wBuffer,fp)) >= 0){
			sprintf(cBuffer,",");
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
			nRet = fputws(wBuffer,fp);
		}			
	}else{		// マルチバイトコード
		nRet = fprintf(fp,"%s,",szDev);
	}
#endif
	return nRet;
}

/**
 * データログの値を生成・保存する関数です。\n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param NUM_NUM *numrLogData \n
 * 			I:データロギングデータ \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 * @param int nPos \n
 * 			I:生成保存するログ値の入っているアイテムの配列番号 \n
 *
 * @return int 0>：正常完了 0≦：ファイル書込み失敗 \n
 *              
 * @see TrendCSVOutInVAddressToHTime(), TrendCSVOutInVTimeToHAddress()
 * @todo 1. 2004.03.03 [NSV6]$Lのﾃﾞｰﾀで出力するためﾊﾟﾗﾒｰﾀ変更
 * @note 2003.08.11 [NSV5]機能改善ﾃﾞｰﾀﾛｸﾞCSV保存形式変更時、新規作成
 */
static int LogValue( FILE *fp, NUM_NUM *numrLogData, int nCode, int nPos )
{
	WCHAR 	wBuffer[256];
	char 	cBuffer[256];
	int		nRet=0;
	
	// モニタした値が有効かどうか検査する
	if(!numrLogData[nPos].nValid){
		// 値が無効なため、?を書き込む
		//Ver4 多言語対応 2002.12.12 >>
		if(nCode){	// ユニコード
			sprintf(cBuffer,"?,");
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
			nRet = fputws((const wchar_t*)wBuffer,fp);

		}else{		// マルチバイトコード
			nRet = fprintf(fp,"?,");
		}
	} else {
		// 値が有効なため、指定された格納形式に変換し書き込む
		switch(numrLogData[nPos].nType){
		case DLOG_TYPE_SHORT:
			// todo 1. 種別追加
//printf("CSV Log short (%d)\n",numrLogData[nPos].data.sData);
			if(nCode){
				sprintf(cBuffer,"%d,",numrLogData[nPos].data.sData);
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"%d,",numrLogData[nPos].data.sData);
			}
			break;
		case DLOG_TYPE_WORD:
			// todo 1. 種別追加
//printf("CSV Log word (%d)\n",numrLogData[nPos].data.wData);
			if(nCode){
				sprintf(cBuffer,"%d,",numrLogData[nPos].data.wData);
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"%d,",numrLogData[nPos].data.wData);
			}
			break;
		case DLOG_TYPE_LONG:
			//Ver4 多言語対応 2002.12.12 >>
//printf("CSV Log long (%d)\n",numrLogData[nPos].data.lData);
			if(nCode){
				sprintf(cBuffer,"%d,",numrLogData[nPos].data.lData);
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"%d,",numrLogData[nPos].data.lData);
			}
			break;
		case DLOG_TYPE_ULONG:
			//Ver4 多言語対応 2002.12.12 >>
//printf("CSV Log ulong (%d)\n",numrLogData[nPos].data.ulData);
			if(nCode){
				sprintf(cBuffer,"%u,",numrLogData[nPos].data.ulData);
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"%u,",numrLogData[nPos].data.ulData);
			}
			break;
		case DLOG_TYPE_FLOAT:
			// todo 1. 種別追加
//printf("CSV Log long (%f)\n",numrLogData[nPos].data.fData);
			if(nCode){
				sprintf(cBuffer,"%f,",numrLogData[nPos].data.fData);
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"%f,",numrLogData[nPos].data.fData);
			}
			break;
		case DLOG_TYPE_DOUBLE:
			//Ver4 多言語対応 2002.12.12 >>
//printf("CSV Log double (%f)\n",numrLogData[nPos].data.dData);
			if(nCode){
				sprintf(cBuffer,"%g,",numrLogData[nPos].data.dData);
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"%g,",numrLogData[nPos].data.dData);
			}
			break;
		case DLOG_STOP_MARK:
			//Ver4 多言語対応 2002.12.12 >>
//printf("CSV Log stop \n");
			if(nCode){
				sprintf(cBuffer,",");
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,",");								
			}
			break;
		case DLOG_START_MARK:
			// todo 1. 種別追加
//printf("CSV Log(START)\n");
			if(nCode){
				sprintf(cBuffer,"(START),");
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"(START),");								
			}
			break;
		case DLOG_END_MARK:
			// todo 1. 種別追加
//printf("CSV Log(END)\n");
			if(nCode){
				sprintf(cBuffer,"(END),");
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"(END),");								
			}
			break;
		default:
			nRet = -1;
			break;
		}
	}
	
	return nRet;
}


/**
 * データログのＣＳＶデータに改行コードを書き込む関数です。\n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 *
 * @return int 0>：正常完了 0≦：ファイル書込み失敗 \n
 *              
 * @see TrendCSVOutInVAddressToHTime(), TrendCSVOutInVTimeToHAddress()
 * @note 2003.08.11 [NSV5]機能改善ﾃﾞｰﾀﾛｸﾞCSV保存形式変更時、新規作成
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
		nRet = fputws((const wchar_t*)wBuffer,fp);
	}else{		// マルチバイトコード
		nRet = fprintf(fp,"\n");
	}
#endif
	return nRet;
}


/**
 * データログのＣＳＶ保存時、縦軸：アドレス／横軸：時間でデータ保存する関数です。\n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param PPANEL_DLOG_ITEM pItem \n
 * 			I:データログ設定情報(NSD設定) \n
 * @param PPANEL_DLOG pHead \n
 * 			I:データログヘッダ情報 \n
 * @param PPANEL_DLOG_SUB_HEAD4L psHead \n
 * 			I:データロググループ毎サブヘッダ情報 \n
 * @param ULONG ulAddr \n
 * 			I:データロギングデータ読み出しアドレス \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 * @param int nTimeForm \n
 * 			I:時刻出力形式(0=時刻/1=経過時刻)
 *
 * @return int 0以上：正常完了 0未満：ファイル書込み失敗 \n
 *              
 * @see TrendSave() 
 * @todo 1. 2004.03.03 [NSV6]$Lから読み出したデータをCSV出力する
 * @note 2003.08.11 [NSV5]機能改善ﾃﾞｰﾀﾛｸﾞCSV保存形式変更時、新規作成
 *	　　2004-04-12 [NSV6]オフセット形式保存に対応
 *	　　2006.03.16 [NSV626B] SPUの時はTick付きOFFSET表示
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 */
static int TrendCSVOutInVAddressToHTime(void *pHandle,FILE *fp, PPANEL_DLOG_ITEM pItem,PPANEL_DLOG_ITEM_RUN pItemR,
										PPANEL_DLOG pHead, PPANEL_DLOG_SUB_HEAD4L psHead, ULONG ulTop, 
										int nCode,int nTimeForm)
{
	int nRet=0;
	int k;
	int nRinged;
	long l, lHead, lSize;
	int nType;
	time_t fTime;
	WORD wTick;
	NUM_NUM  numrLogData[DLOG_ADDRESS_MAX];
	
	if(pHandle==NULL || fp==NULL || pItem==NULL || pHead==NULL || psHead==NULL ){
		// ﾊﾟﾗﾒｰﾀ異常
		return -1;
	}

	/// [NSV626B] SPU設定かどうか判別する
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);

	// todo 1. NSV6:ﾍｯﾀﾞから読出し位置とﾘﾝｸﾞしているかどうか調べる
	if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
		lHead = psHead->lHead;
		nRinged = (psHead->lHead == psHead->lLogCnt-1)? 0:1;
	} else {
		lHead = pItemR->lHead;
		nRinged = pItemR->nRinged;
	}

	if( (pHead->wVersion >= PANEL_DLOG_RUN_VERSION_6) ) {
		/// [NSV626B] SPU設定の場合はTick付きにする
		if( (pItem->nType==0) && ((pItem->lInterval%10) || pData->bSpuFlag) ) {		// 0.5秒周期時Tick保存
			nType = 3;				// 時刻＋Tickﾃﾞｰﾀ取得
		} else {
			nType = 1;				// 時刻ﾃﾞｰﾀのみ
		}
	} else {
		nType = 1;					// 時刻ﾃﾞｰﾀのみ
	}

	// 2004-04-12	オフセット形式保存対応
	time_t tmStartTime = 0;
	WORD nStartTick = 0;
	int nWork;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
	int nCsvTimeForm = pprgGlobal->getprojectdata()->pnlSystem.nCsvTimeForm;
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	int nCsvTimeForm = pprgGlobal->pprjfileData->pnlSystem.nCsvTimeForm;
#endif
	// 保存形式がオフセット形式の場合、先頭データの時刻を開始時刻とする
	if(nCsvTimeForm == 1){
		if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
			if(nRinged){
				if(lHead + 1 == pItem->lDispCnt){
					nWork = 0;				// ちょうど最後に位置なので、0位置
				}else{
					nWork = lHead + 1;		// 途中からなので,最新位置＋１が開始位置
				}
			}else{
				nWork = 0;
			}
			TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, nWork, nType,
									&tmStartTime, &nStartTick, &numrLogData[0] );
		}else{
			if(pItemR->nRinged){
				if(pItemR->lHead + 1 == pItem->lDispCnt){		// ちょうどバッファの最後が最新だったとき
					tmStartTime = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];	//[NSV3 Porting]
					if(nType == 3){
						nStartTick = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0];	//[NSV3 Porting]
					}
				}else{
					tmStartTime = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead + 1];	//[NSV3 Porting]
					if(nType == 3){
						nStartTick = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[pItemR->lHead + 1];	//[NSV3 Porting]
					}
				}
			}else{
				tmStartTime = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];	//[NSV3 Porting]
				if(nType == 3){
					nStartTick = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0];	//[NSV3 Porting]
				}
			}
		}
		if(nType == 1){
			nType = 5;	// オフセット形式でチックなし
		}else{
			nType = 7;	// オフセット形式でチックあり
		}
	}

	// タイトル行を生成
	// Group0,2003/08/11 12:00:00,2003/08/11 12:00:01,2003/08/11 12:00:02,....
	if(nRinged){
		// ﾘﾝｸﾞ指定のため、最大ﾛｸﾞ登録数分CSVを生成する
		// 横軸にﾛｸﾞ時間を最大ﾛｸﾞ登録数分CSVに書込む
		for(l=lHead+1;l<pItem->lDispCnt;l++){
			// todo 1. $Lからﾛｷﾞﾝｸﾞ時刻取得
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
				TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, nType,
										&fTime, &wTick, &numrLogData[0] );
			} else {
				fTime=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[l];	//[NSV3 Porting]

				if( ((pItemR->offsetwTick)) ) {		//[NSV3 Porting] changes related to DataLog
					wTick=((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[l];	//[NSV3 Porting]
				}
			}
			// ログ時間を生成・書込みを行う
			nRet =LogTimeGeneration( fp, fTime, wTick, nCode, nType, tmStartTime, nStartTick,pData->bSpuFlag);		// 開始時刻、チックを追加　2004-04-12　オフセット保存
			if(nRet < 0){
				return nRet;
			}
		}
		
	}
	if(lHead+1 > 0){
		// 最新ﾛｸﾞ登録数分CSVを生成する
		for(l=0;l<=lHead;l++){
			// todo 1. $Lからﾛｷﾞﾝｸﾞ時刻取得
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
				TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, nType,
										&fTime, &wTick, &numrLogData[0] );
			} else {
				fTime=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[l];	//[NSV3 Porting]

				if( ((pItemR->offsetwTick)) ) {		//[NSV3 Porting] changes related to DataLog
					wTick=((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[l];	//[NSV3 Porting]
				}
			}
			// ログ時間を生成・書込みを行う
			nRet =LogTimeGeneration( fp, fTime, wTick, nCode, nType, tmStartTime, nStartTick,pData->bSpuFlag);		// 開始時刻、チックを追加　2004-04-12　オフセット保存
			if(nRet < 0){
				return nRet;
			}
		}
	}
	// タイトル行を改行する
	nRet=LogNewline(fp, nCode);
	if(nRet < 0){
		return nRet;
	}
	
	// 新規か新規作成モード時のみ開始時間の処理をする
// 2004-04-12	オフセット形式保存対応
	// オフセット行を書き込む
	if(nType == 5 || nType == 7){
#ifdef FILETIME_VERSION
		FILETIME ftLocal;
#endif
		SYSTEMTIME stTime;
		char szBuf[100];
		WCHAR szBufW[100];
#ifdef FILETIME_VERSION
		FileTimeToLocalFileTime( &tmStartTime, &ftLocal );
		FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
		IPSSTimeToSystemTime( &tmStartTime, &stTime ); 
#endif
		if(nType == 5) {				// 秒まで出力
			sprintf(szBuf, "OFFSET,%d/%02d/%02d %02d:%02d:%02d",
				stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond);
		}else if(nType == 7){			// ﾐﾘ秒出力
			stTime.wMilliseconds = nStartTick;
			sprintf(szBuf, "OFFSET,%d/%02d/%02d %02d:%02d:%02d.%03d",
				stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,stTime.wMilliseconds);
		}
		if(nCode){
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED, szBuf, -1, szBufW, sizeof(szBufW)/sizeof(WCHAR));
			nRet = fputws((const wchar_t*)szBufW,fp);
		}else{
			fputs(szBuf, fp);
		}
		// 改行する
		nRet=LogNewline(fp, nCode);
		if(nRet < 0){
			return nRet;
		}
	}

	// ログデータを生成する
	// $W100,0,10,20,30....
	for(k=0;k<pItem->nNum;k++){
		// ｱﾄﾞﾚｽ文字列を行の1列目に書き出す
		nRet = LogAddressGeneration(pHandle, fp, pItem, nCode, k );
		if(nRet < 0){
			return nRet;
		}
		if(nRinged){
			// ﾘﾝｸﾞ指定のため、最大ﾛｸﾞ登録数分のログ値をCSVに書き出す
			for(l=lHead+1;l<pItem->lDispCnt;l++){
				// todo 1. $Lからﾛｷﾞﾝｸﾞﾃﾞｰﾀ取得
				if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
					TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, 4,
											&fTime, &wTick, &numrLogData[0] );
				} else {
					memcpy(numrLogData,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(pItem->nNum*l)],(sizeof(NUM_NUM)*pItem->nNum));	//[NSV3 Porting]
				}
				nRet = LogValue( fp, &numrLogData[0], nCode, k );
				if(nRet < 0){
					return nRet;
				}
			}
		}
		if(lHead+1 > 0){
			// 最新ﾛｸﾞ登録数分のログ値をCSVに書き出す
			for(l=0;l<=lHead;l++){
				// todo 1. $Lからﾛｷﾞﾝｸﾞﾃﾞｰﾀ取得
				if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
					TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, 4,
											&fTime, &wTick, &numrLogData[0] );
				} else {
					memcpy(numrLogData,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(pItem->nNum*l)],(sizeof(NUM_NUM)*pItem->nNum));	//[NSV3 Porting]
				}
				nRet = LogValue( fp, &numrLogData[0], nCode, k );
				if(nRet < 0){
					return nRet;
				}
			}
		}
		// 改行する
		nRet=LogNewline(fp, nCode);
		if(nRet < 0){
			return nRet;
		}
	}
	return nRet;
}

/**
 * データログのＣＳＶ保存時、縦軸：時間／横軸：アドレスでデータ保存する関数です。\n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param PPANEL_DLOG_ITEM pItem \n
 * 			I:データログ設定情報(NSD設定) \n
 * @param PPANEL_DLOG pHead \n
 * 			I:データログヘッダ情報 \n
 * @param PPANEL_DLOG_SUB_HEAD4L psHead \n
 * 			I:データロググループ毎サブヘッダ情報 \n
 * @param ULONG ulAddr \n
 * 			I:データロギングデータ読み出しアドレス \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 * @param int nTimeForm \n
 * 			I:時刻出力形式(0=時刻/1=経過時刻)
 * @param int nAddMode \n
 *			I:ＣＳＶファイル追加モード(0:新規完結/1:新規作成/2:追加)\n
 *
 * @return int 0以上：正常完了 0未満：ファイル書込み失敗 \n
 *              
 * @see TrendSave() 
 * @todo 1. 2004.03.03 [NSV6]$Lから読み出したデータをCSV出力する
 * @todo 2. 2004.04.20 [NSV6]定期保存機能追加
 * @todo 3. 2009.01.19 [APT08-079]定期保存不具合修正
 * @todo 4. 2009.03.03 [APT08-089]OFFSET形式での定期保存不具合修正
 * @note 2003.08.11 [NSV5]機能改善ﾃﾞｰﾀﾛｸﾞCSV保存形式変更時、新規作成
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 */
static int TrendCSVOutInVTimeToHAddress(void *pHandle,FILE *fp, PPANEL_DLOG_ITEM pItem,PPANEL_DLOG_ITEM_RUN pItemR,
										PPANEL_DLOG pHead, PPANEL_DLOG_SUB_HEAD4L psHead, ULONG ulTop,
										int nCode,int nTimeForm,int nAddMode)
{
	int nRet=0;
	int k;
	int nRinged;
	long l, lHead, lSize, lStart;
	int nType;
	time_t fTime;
	WORD wTick;
	NUM_NUM  numrLogData[DLOG_ADDRESS_MAX];

// 2004-06-02	CFを抜いた状態でリングしたとき対応
	short nForceCsvWriteSave = pItemR->nForceCsvWrite;
	pItemR->nForceCsvWrite = 0;
	pItemR->nCsvNoWrite = 0;
	pItemR->nCsvRinged = 0;

	/////////////////////////////////////////////////////////////////////////////////////////////////////
	if(pHandle==NULL || fp==NULL || pItem==NULL || pHead==NULL || psHead==NULL ){
		// ﾊﾟﾗﾒｰﾀ異常
		return -1;
	}
	
	// todo 4. [APT08-089] それぞれの出力最大値をセットしておく
	long lMax = 0;							/// リングしない場合のデフォルトのログ出力最大値をセットしておく
	long lRingMax = pItem->lDispCnt;		/// リングした場合ののデフォルトのログ出力最大値をセットしておく
	
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	/// [NSV626B] SPU設定かどうか判別する
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);

	// todo 1. NSV6:ﾍｯﾀﾞから読出し位置とﾘﾝｸﾞしているかどうか調べる
	// todo 2. NSV6:新規/追加ﾓｰﾄﾞの場合、CSV保存開始から現在まで出力する
	if( nAddMode ){								// 定期保存追加ﾓｰﾄﾞ？[1:新規作成/2:追加]

		// 2004-06-02	CFを抜いた状態でリングしたとき対応
		if(nForceCsvWriteSave != 0){	// 強制書き込みモードがONである
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){	// 常時のみ$Lから
				lHead = psHead->lHead;
			} else {
				lHead = pItemR->lHead;
			}
			if(pItemR->nForceCsvWrite == 2 || pItemR->lCsvHead <= lHead){	// 上書きが始まった
				pItemR->lCsvHead = lHead + 1;	// 先頭位置を調整
			}
			lHead = pItem->lDispCnt - 1;
		}else{

			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){	// 常時のみ$Lから
				lHead = psHead->lHead;
			} else {
				lHead = pItemR->lHead;
			}
		}	// 2004-06-02	

		/// CSV保存時の先頭ポインタ取得
		lStart=pItemR->lCsvHead;
		
		/// todo 3. [APT08-079]不具合修正:リングフラグを確認するように修正[再修正]
		/// todo 4. [APT08-089] 定期保存時、最後の保存でリングしてしまった場合発生しないように
		/// STAR/STOP監視をしているところで、リングする前に保存するように変更
		lMax = lHead;						// リングしない場合のデフォルトのログ出力最大値をセットしておく
		nRinged = 0;						// 定期保存は、ﾘﾝｸﾞなしの方でCSV出力を行う
//		printf("[%d]TrendCSVOutInVTimeToHAddress nAddMode[%d],lHead[%d],lStart[%d],lMax[%d],nRinged[%d]\n",__LINE__,nAddMode,lHead,lStart,lMax,nRinged);
	} else {
		if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
			lHead = psHead->lHead;
			nRinged = (psHead->lHead == psHead->lLogCnt-1)? 0:1;
			lStart=0;
		} else {
			lHead = pItemR->lHead;
			nRinged = pItemR->nRinged;
			lStart=0;
		}
		// todo 4. [APT08-089] 定期保存時、最後の保存でリングしてしまった場合、保存開始位置をCSV保存開始位置に変えておく
		lMax = lHead;						/// リングしない場合のデフォルトのログ出力最大値をセットしておく
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////
	// todo 2. NSV6:新規か新規作成ﾓｰﾄﾞのときのみ追加[初回作成時]
	if( !nAddMode || nAddMode==1 ) {
		// タイトル行を生成
		// Group0,$W100,$W200,$W300,...
		for(k=0;k<pItem->nNum;k++){
			// ｱﾄﾞﾚｽ文字列をCSVに書き出す
			nRet = LogAddressGeneration(pHandle, fp, pItem, nCode, k );
			if(nRet < 0){
				return nRet;
			}
		}
		// タイトル行を改行する
		nRet=LogNewline(fp, nCode);
		if(nRet < 0){
			return nRet;
		}
	}
	
	if( (pHead->wVersion >= PANEL_DLOG_RUN_VERSION_6) ) {
		if( (pItem->nType==0) && ((pItem->lInterval%10)|| pData->bSpuFlag) ) {		// 0.5秒周期時Tick保存
			nType = 3;				// 時刻＋Tickﾃﾞｰﾀ取得
		} else {
			nType = 1;				// 時刻ﾃﾞｰﾀのみ
		}
	} else {
		nType = 1;					// 時刻ﾃﾞｰﾀのみ
	}
	
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	// 2004-04-12	オフセット形式保存対応
	time_t 			tmStartTime = 0;
	WORD 			nStartTick 	= 0;
	int 			nWork		= 0;
	PPANEL_USER_DLL pudData 	= (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
	int nCsvTimeForm = pprgGlobal->getprojectdata()->pnlSystem.nCsvTimeForm;
	/// [NSV626B] SPU設定の場合は、強制的にOFFSET出力にする
	if( pData->bSpuFlag ) {
		nCsvTimeForm = 1;
	}
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	int nCsvTimeForm = pprgGlobal->pprjfileData->pnlSystem.nCsvTimeForm;
#endif
	
	// 保存形式がオフセット形式の場合、先頭データの時刻を開始時刻とし、OFFSET開始時間行を出力する
	if(nCsvTimeForm == 1){
		if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
			
			/// todo 4. [APT08-089] オフセット保存のときにリングしている場合、値がおかしくなる件再修正
			/// OFFSET開始時刻を求める
			if( !nAddMode || nAddMode==1 ) {	// 初回保存時に開始時間覚えておく
//		printf("[%d]TrendCSVOutInVTimeToHAddress[1] OFFSET lCsvHead[%d]",__LINE__,pItemR->lCsvHead);
				/// 初回出力時データがリングした場合は、OFFSET開始時刻を事前に監視の方で覚えさせている。
				if(nRinged){
					nWork = lHead + 1;			// リングした場合は、最古の位置が先頭
				}else{
					nWork = lStart;				// 通常は、出力開始レコードと同じ
				}
			} else {							// 継続保存時
//		printf("[%d]TrendCSVOutInVTimeToHAddress[2] OFFSET lCsvHead[%d]",__LINE__,pItemR->lCsvHead);
				nWork = 0;					// 通常は、先頭からなので０レコード目
				if( nType == 3 ) {			// 0.5秒周期時Tick保存
					if( pItemR->lCsvHead < CSV_PERIODICAL_SAVE_COUNT ) {	// 最大1000点で定期保存
						nWork = pItemR->lCsvHead;
					}
				} else {
					if( pItemR->lCsvHead < CSV_PERIODICAL_SAVE_LCOUNT ) {	// 最大3000点で定期保存
						nWork = pItemR->lCsvHead;
					}
				}
			}
			TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, nWork, nType,
									&tmStartTime, &nStartTick, &numrLogData[0] );
//		printf("...fTime[%d]=%d\n",nWork,tmStartTime);

		}else{
			if(pItemR->nRinged){
				if(pItemR->lHead + 1 == pItem->lDispCnt){		// ちょうどバッファの最後が最新だったとき
					tmStartTime = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];	//[NSV3 Porting]
					if(nType == 3){
						nStartTick = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0];	//[NSV3 Porting]
					}
				}else{
					tmStartTime = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead + 1];	//[NSV3 Porting]
					if(nType == 3){
						nStartTick = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[pItemR->lHead + 1];	//[NSV3 Porting]
					}
				}
			}else{
				tmStartTime = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0];	//[NSV3 Porting]
				if(nType == 3){
					nStartTick = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[0];	//[NSV3 Porting]
				}
			}
		}
		if(nType == 1){
			nType = 5;		// オフセット形式でTick無
		}else{
			nType = 7;		// オフセット形式でTick付
		}

		// 新規か新規作成モード時の初回のみ、OFFSET開始時間行を出力する
		if( !nAddMode || nAddMode==1 ) {
			
			nRet = OffsetLineOutputStartTime(fp,nType,nCode,tmStartTime,nStartTick);
			if(nRet < 0){
				return nRet;
			}
			// 改行する
			nRet=LogNewline(fp, nCode);
			if(nRet < 0){
				return nRet;
			}
		}
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////
	// ログデータを生成する
	// 2003/08/11 12:00:00,0,100,200,....
	if(nRinged){
//		printf("[%d]TrendCSVOutInVTimeToHAddress Ring Data[%d]-Max[%d]\n",__LINE__,lHead+1,lRingMax);
///		nRet = OutputLogDataRing(fp, nCode, nType, tmStartTime, nStartTick,lHead, lRingMax, pData->bSpuFlag);
		// ﾘﾝｸﾞ指定のため、最大ﾛｸﾞ登録数分のログ値をCSVに書き出す
		for(l=lHead+1;l<lRingMax;l++){
			// todo 1. $Lからﾛｷﾞﾝｸﾞ時刻取得
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
				TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, nType,
										&fTime, &wTick, &numrLogData[0] );
			} else {
				fTime=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[l];	//[NSV3 Porting]

				if( ((pItemR->offsetwTick)) ) {		//[NSV3 Porting] changes related to DataLog
					wTick=((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[l];	//[NSV3 Porting]
				}
			}
			// ログ時間を生成・書込みを行う
			nRet =LogTimeGeneration( fp, fTime, wTick, nCode, nType, tmStartTime, nStartTick,pData->bSpuFlag);		// 開始時刻、チックを追加　2004-04-12　オフセット保存
			if(nRet < 0){
				return nRet;
			}
			// todo 1. $Lからﾛｷﾞﾝｸﾞﾃﾞｰﾀ取得
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
				TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, 4,
										&fTime, &wTick, &numrLogData[0] );
			} else {
				memcpy(numrLogData,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(pItem->nNum*l)],(sizeof(NUM_NUM)*pItem->nNum));	//[NSV3 Porting]
			}
			// 設定ｱﾄﾞﾚｽ分のログ値をCSVに書き出す
			for(k=0;k<pItem->nNum;k++){
				nRet = LogValue( fp, &numrLogData[0], nCode, k );
				if(nRet < 0){
					return nRet;
				}
			}
			// 改行する
			nRet=LogNewline(fp, nCode);
			if(nRet < 0){
				return nRet;
			}
		}
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	if(lHead+1 > 0){
		// 最新ﾛｸﾞ登録数分のログ値をCSVに書き出す
//		printf("[%d]TrendCSVOutInVTimeToHAddress no Ring Data[%d]-Max[%d]\n",__LINE__,lStart,lMax);
///		nRet = OutputLogData(fp, nCode, nType, tmStartTime, nStartTick,lStart,lMax,pData->bSpuFlag);
		for(l=lStart;l<=lMax;l++){
			// todo 1. $Lからﾛｷﾞﾝｸﾞ時刻取得
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
				TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, nType,
										&fTime, &wTick, &numrLogData[0] );
			} else {
				fTime=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[l];	//[NSV3 Porting]

				if( ((pItemR->offsetwTick)) ) {		//[NSV3 Porting] changes related to DataLog
					wTick=((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[l];	//[NSV3 Porting]
				}
			}
			// ログ時間を生成・書込みを行う
			nRet =LogTimeGeneration( fp, fTime, wTick, nCode, nType, tmStartTime, nStartTick,pData->bSpuFlag);		// 開始時刻、チックを追加　2004-04-12　オフセット保存
			if(nRet < 0){
				return nRet;
			}
			// todo 1. $Lからﾛｷﾞﾝｸﾞﾃﾞｰﾀ取得
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
				TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, 4,
										&fTime, &wTick, &numrLogData[0] );
			} else {
				memcpy(numrLogData,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(pItem->nNum*l)],(sizeof(NUM_NUM)*pItem->nNum));	//[NSV3 Porting]
			}
			// 設定ｱﾄﾞﾚｽ分のログ値をCSVに書き出す
			for(k=0;k<pItem->nNum;k++){
				nRet = LogValue( fp, &numrLogData[0], nCode, k );
				if(nRet < 0){
					return nRet;
				}
			}
			// 改行する
			nRet=LogNewline(fp, nCode);
			if(nRet < 0){
				return nRet;
			}
		}
	}
	
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	/// 定期保存時、次回のCSV保存位置をセットしておく
	if( nAddMode ){
		//printf("lStart=%d,lHead=%d,lDispCnt=%d\n",lStart,lHead,pItem->lDispCnt);
		// 2004-06-02	CFを抜いた状態でリングしたとき対応
//printf("TrendCSVOutInVTimeToHAddress(END) nRet=%d,Head=%d,lDispCnt=%d,lStart=%d,nRinged=%d\n",nRet,(lHead+1),pItem->lDispCnt,lStart,nRinged);
		if(nForceCsvWriteSave != 0){
			pItemR->nCsvNo=0;
			pItemR->lCsvHead=0;
			pItemR->nCsvAdd=0;

			// 2004-06-02	CFを抜いた状態でリングしたとき対応
			pItemR->nForceCsvWrite = 0;
			pItemR->nCsvNoWrite = 0;
			pItemR->nCsvRinged = 0;

		}else{

			if( ((lHead+1) >= pItem->lDispCnt) ){
				pItemR->nCsvNo=0;				// 点数に達したので次回新規
				pItemR->lCsvHead=0;
				pItemR->nCsvAdd=0;

				// 2004-06-02	CFを抜いた状態でリングしたとき対応
				pItemR->nForceCsvWrite = 0;
				pItemR->nCsvNoWrite = 0;
				pItemR->nCsvRinged = 0;

			} else {
				pItemR->lCsvHead=lHead+1;		// 点数に達していないので次回追加
				pItemR->nCsvAdd=1;
			}

		}
		//printf("nCsvNo=%d,lCsvHead=%d\n",pItemR->nCsvNo,pItemR->lCsvHead);
		if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lへ情報格納
			psHead->nCsvNo = pItemR->nCsvNo;
			psHead->lCsvHead = pItemR->lCsvHead;
			ulTop -= sizeof(PANEL_DLOG_SUB_HEAD4L)/sizeof(short); 		// ｻﾌﾞﾍｯﾀﾞ保存位置へ
			//printf("TrendCSVOutInVTimeToHAddress ulTop=%d,nCsvNo=%d,lCsvHead=%d\n",ulTop,psHead->nCsvNo,psHead->lCsvHead);
			if( !PNLSetSRAM_L(pHandle,ulTop, sizeof(PANEL_DLOG_SUB_HEAD4L)/sizeof(short),(PSHORT)psHead) ) {
				return -1;
			}
		}
	}
	return nRet;
}

/**
 * データログのＣＳＶ保存 for 個別対応開発 \n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param FILE *fp \n
 * 			I:ＣＳＶ保存用ファイルポインタ \n
 * @param PPANEL_DLOG_ITEM pItem \n
 * 			I:データログ設定情報(NSD設定) \n
 * @param PPANEL_DLOG pHead \n
 * 			I:データログヘッダ情報 \n
 * @param PPANEL_DLOG_SUB_HEAD4L psHead \n
 * 			I:データロググループ毎サブヘッダ情報 \n
 * @param ULONG ulAddr \n
 * 			I:データロギングデータ読み出しアドレス \n
 * @param int nCode \n
 * 			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
 * @return int 0以上：正常完了 0未満：ファイル書込み失敗 \n
 *              
 * @see TrendSave() 
 */
static int DataLoggerFileDLSave(void *pHandle,FILE *fp, PPANEL_DLOG_ITEM pItem,PPANEL_DLOG_ITEM_RUN pItemR,
										PPANEL_DLOG pHead, PPANEL_DLOG_SUB_HEAD4L psHead, ULONG ulTop, 
										int nCode)
{
	int nRet=0;
	int k;
	int nRinged;
	long l, lHead, lSize;
	WCHAR szComma[] = {',', '\0'};
	time_t fTime; 
	WORD wTick;
	NUM_NUM  numrLogData[DLOG_ADDRESS_MAX];
	
	// NSV6:ﾍｯﾀﾞから読出し位置とﾘﾝｸﾞしているかどうか調べる
	if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
		lHead = psHead->lHead;
		nRinged = (psHead->lHead == psHead->lLogCnt-1)? 0:1;
	} else {
		lHead = pItemR->lHead;
		nRinged = pItemR->nRinged;
	}
	// ログデータを生成する
	for(k=0;k<pItem->nNum;k++){
		// 空白を出力する
		if (nCode) {
			fputws((const wchar_t*)szComma, fp);
		}
		else {
			fputs(",", fp);
		}

		if(nRinged){
			// ﾘﾝｸﾞ指定のため、最大ﾛｸﾞ登録数分のログ値をCSVに書き出す
			for(l=lHead+1;l<pItem->lDispCnt;l++){
				// todo 1. $Lからﾛｷﾞﾝｸﾞﾃﾞｰﾀ取得
				if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
					TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, 4,
											&fTime, &wTick, &numrLogData[0] );
				} else {
					memcpy(numrLogData,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(pItem->nNum*l)],(sizeof(NUM_NUM)*pItem->nNum));	//[NSV3 Porting]
				}
				nRet = LogValue( fp, &numrLogData[0], nCode, k );
				if(nRet < 0){
					return nRet;
				}
			}
		}
		if(lHead+1 > 0){
			// 最新ﾛｸﾞ登録数分のログ値をCSVに書き出す
			for(l=0;l<=lHead;l++){
				// $Lからﾛｷﾞﾝｸﾞﾃﾞｰﾀ取得
				if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
					TrendMemoryPosLoad(pHandle, pHead, psHead->nGroup, ulTop, l, 4,
											&fTime, &wTick, &numrLogData[0] );
				} else {
					memcpy(numrLogData,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(pItem->nNum*l)],(sizeof(NUM_NUM)*pItem->nNum));	//[NSV3 Porting]
				}
				nRet = LogValue( fp, &numrLogData[0], nCode, k );
				if(nRet < 0){
					return nRet;
				}
			}
		}

#if 0
//不要と考えるが別途調整して決める	
		// remove the last ","
		fseek(fp, nCode?-2:-1, SEEK_CUR);
#endif		
		// 改行する
		nRet=LogNewline(fp, nCode);
		if(nRet < 0){
			return nRet;
		}
	}
	return nRet;
}

/**
 * データログをＣＳＶに保存するメイン処理関数です。\n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param TCHAR *pszFname \n
 * 			I:ＣＳＶ保存ファイル名 \n
 * @param short nGroup \n
 *			I:グループ番号(≧0:指定されたｸﾞﾙｰﾌﾟのみ保存)\n
 * @param PPANEL_DLOG_RUN pData \n
 *			I:データログ設定データのポインタ\n
 * @param int nAddMode \n
 *			I:ＣＳＶ追加フラグ(0:新規完結/1:新規作成ﾓｰﾄﾞ/2:追加ﾓｰﾄﾞ)\n
 *
 * @return int 0：正常完了 -1：ファイルCLOSEエラー -2:ﾌｧｲﾙｱｸｾｽｴﾗｰ/文字列変換エラー \n
 *              
 * @see TrendSave() 
 * @todo 1. 2004.03.03 [NSV6]$Lのﾃﾞｰﾀを取り出しCSV出力するように修正
 * @todo 2. 2004.04.20 [NSV6]定期保存時のﾌｧｲﾙOPEN属性変更
 * @todo 3. 2004.09.08 [NSV6]常時＋表示中＋常時ログ混在した場合、全保存で不正な値を出力する
 * @todo 4. 2008.11.03 [NSV820]日圧向け個別対応(アラム/	イベント履歴、データログ)
 * @note 2003.08.11 [NSV5]機能改善ﾃﾞｰﾀﾛｸﾞCSV保存形式変更時、新規作成
 */
#ifdef _LINUX
int TrendSaveCsvForm(void *pHandle,CHAR *pszFname, short nGroup, PPANEL_DLOG_RUN pData, int nAddMode)
#else
int TrendSaveCsvForm(void *pHandle,TCHAR *pszFname, short nGroup, PPANEL_DLOG_RUN pData, int nAddMode)
#endif
{

	if(pHandle==NULL || pszFname==NULL || pData==NULL ){
	// ﾊﾟﾗﾒｰﾀ異常
		return -1;
	}

	short					nResult = 0;
	int						nRet=0;
	PPANEL_DLOG_ITEM		pItem;	
	PPANEL_DLOG_ITEM_RUN 	pItemR;	
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
	int nCode = pprgGlobal->getprojectdata()->pnlSystem.bCCode;		//文字コード
	int nCsvForm = pprgGlobal->getprojectdata()->pnlSystem.nCsvForm;//CSV保存形式
	int nCsvTime = pprgGlobal->getprojectdata()->pnlSystem.nCsvTimeForm;//CSV時刻ﾌｫｰﾏｯﾄ形式
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	int nCode = pprgGlobal->pprjfileData->pnlSystem.bCCode;			//文字コード
	int nCsvForm = pprgGlobal->pprjfileData->pnlSystem.nCsvForm;	//CSV保存形式
	int nCsvTime = pprgGlobal->pprjfileData->pnlSystem.nCsvTimeForm;//CSV時刻ﾌｫｰﾏｯﾄ形式
#endif
	long 	lAdrCB,lAdrCW;
	int 	nPC = 0;
	FILE 	*fp;
	int		i;
	WCHAR 	wBuffer[256];
	char 	cBuffer[256];

//=================================================================
// [NSV3 Porting] Check condition for CF memory remain without sync
//=================================================================
#ifdef _LINUX
	struct statvfs	freestat;
#endif
#ifdef NB_V1//暫定対応
	unsigned long long nRemain = 0;
	unsigned long long nWarnSize = 0;
#endif//NB_V1:暫定対応
	
	ULONG	ulTop, ulMax;	
	PANEL_DLOG dHead;
	PANEL_DLOG_SUB_HEAD4L sHead;

	// システムメモリアクセス準備
	IPSSGetSystemAddress(pHandle,&lAdrCB,&lAdrCW);
	
	// データログ用の$L先頭位置取り出し
	PNLInfoSRAM_L(pHandle,LDATA_LOG_NO, &ulTop, &ulMax, 0);

	// データログヘッダ取り出し
	if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(PANEL_DLOG)/sizeof(short),(PSHORT)&dHead) ) {
		nResult = -1;
		goto FILE_ERR;
	}
	ulTop += (sizeof(PANEL_DLOG)/sizeof(short));

#ifdef _LINUX
	// todo 2. [NSV6]定期保存時、追加ﾓｰﾄﾞでOPENする
	if( !nAddMode || nAddMode==1 ) {			// 新規作成ﾓｰﾄﾞ？
		if(nCode){	//ユニコード
			fp = CF_open(pszFname, _T("wb"));
		}else{		//マルチバイト
			fp = CF_open(pszFname, _T("w"));
		}
	} else {
		if(nCode){	//ユニコード
			fp = CF_open(pszFname, _T("a+b"));
		}else{		//マルチバイト
			fp = CF_open(pszFname, _T("a+"));
		}
	}
#else
	if(nCode){	//ユニコード
		fp = _tfopen(pszFname, _T("wb"));
	}else{		//マルチバイト
		fp = _tfopen(pszFname, _T("w"));
	}
#endif
//printf("TrendSaveCsvForm nAddMode=%d,CF_open(%S)\n",nAddMode,pszFname,fp);
	if (fp == NULL) {
#ifdef _LINUX
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
#else
		if (IPSSRcDllGetMode(pHandle) == 7) {
			IPSSVsmSetCB(pHandle, lAdrCB + PANEL_SYSCB_SAVELOG_ERR_FLAG, 1, nPC);
		}
#endif
		nResult = -2;
		goto FILE_ERR;
	}

	// todo 2. [NSV6]定期保存時、新規作成ﾓｰﾄﾞの時だけﾍｯﾀﾞ追加
	if( !nAddMode || nAddMode==1 ) {			// 新規作成ﾓｰﾄﾞ？
		//ユニコードヘッダの書き込み(追加ﾓｰﾄﾞでない場合、ここでﾕﾆｺｰﾄﾞﾍｯﾀﾞ追加しておく)
		if(nCode){	//ユニコード
			WORD wHeader = UNICODE_HEADER;
#ifdef CPU_BIGEND
			IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
			if(fwrite(&wHeader,sizeof(WORD),1,fp) !=1){
			nResult = -2;
				goto FILE_ERR;
			}
		}
	}
	
	for(i=0;i<pData->head.lItemNum;i++){

		//pItem = &pData->pItem[i];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i ;//[NSV3 Porting]

/* V200-53,138 データ表示中のみロギングが保存されない 2002.01.22 T.Shimizu↓ */
#ifdef _LINUX
		if(pItem->nNum == 0) continue;
#else
		if(pItem->nNum == 0 || pItem->nSave != 0) continue;
#endif
		//pItemR = &pData->pItemR[i];
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+i ;//[NSV3 Porting]
		
		// todo 1. NSV6:ｻﾌﾞﾍｯﾀﾞを読み出す
		if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
			if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(sHead)/sizeof(short),(PSHORT)&sHead) ) {
				nResult = -1;
				goto FILE_ERR;
			}
//printf("TrendSaveCsvForm Group=%d,ulTop=%d,lSize=%d\n",sHead.nGroup,ulTop,sHead.lSize);
			ulTop += sizeof(sHead)/sizeof(short); 		// ﾃﾞｰﾀ読出位置へ
			// 保存されているデータと今のデータがずれていたら読み込まない
			if(nGroup>=0 && nGroup != i) {
				ulTop += (sHead.lSize/sizeof(short)); 	// 次のｸﾞﾙｰﾌﾟﾃﾞｰﾀ読出位置へ
				continue;
			}
		} else {
/* V200-53,138 データ表示中のみロギングが保存されない 2002.01.22 T.Shimizu↑ */
			if(nGroup>=0 && nGroup != i) {
				continue;
			}
		}

		// todo 4. 2008.11.03 [NSV820]日圧向け個別対応
		if (pprgGlobal->getDataLoggerFileSaveMode()) {
			if (DataLoggerFileDLSave(pHandle, fp, pItem, pItemR, &dHead, &sHead, ulTop, nCode) < 0){
				/// 履歴操作中エラーを通知
				PNLSetCB(pprgGlobal, (PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_LOG_ERR_OM), 1, nPC);
				/// ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
//=================================================================
// [NSV3 Porting] Check condition for CF memory remain without sync
//=================================================================
#ifdef _LINUX
				if (access("/at0",0)){
					PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC );
				}else{
					statvfs("/at0",&freestat);
					//TODO(NB_V1):オーバーフロー対策が必要
					if( (freestat.f_bavail * freestat.f_bsize) > (pprgGlobal->GetCFRemainSize() * 1000) ){
						PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC );
					}else{
						PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 1, nPC );
					}
				}
#else
				PNLCheckCFRemain( pprgGlobal );	//NSV6 ��ض��ގc�e������
#endif
				return -2;
			}
			if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
				ulTop += (sHead.lSize/sizeof(short)); 	// 次のｸﾞﾙｰﾌﾟﾃﾞｰﾀ読出位置へ
			}
			continue;
		}

		// todo 2. [NSV6]定期保存時、新規作成ﾓｰﾄﾞの時だけﾍｯﾀﾞ追加
		if( !nAddMode || nAddMode==1 ) {		// 新規作成のときのみﾍｯﾀﾞ追加
			//Ver4 多言語対応 2002.12.12 >>
			if(nCode){	//ユニコード
				sprintf(cBuffer,"Group%d,",i + 1);
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				nRet = fputws((const wchar_t*)wBuffer,fp);
			}else{
				nRet = fprintf(fp,"Group%d,",i + 1);
			}
			if(nRet < 0){
			nResult = -2;
				goto FILE_ERR;
			}
		}
		
		// 指定されたフォーマットでデータを書き込む
		if(nCsvForm) {
			// 縦軸時間/横軸ｱﾄﾞﾚｽ(新保存形式)
			if( TrendCSVOutInVTimeToHAddress(pHandle,fp,pItem,pItemR,&dHead,&sHead,ulTop,nCode,nCsvTime,nAddMode) < 0 ) {
				nResult = -2;
				goto FILE_ERR;
			}
		} else {
			// 縦軸ｱﾄﾞﾚｽ/横軸時間(これまで通り)
			if( TrendCSVOutInVAddressToHTime(pHandle,fp,pItem,pItemR,&dHead,&sHead,ulTop,nCode,nCsvTime) < 0 ) {
				nResult = -2;
				goto FILE_ERR;
			}
		}
		// todo 3. 2004.09.08 APT04-082不具合修正
		if( (pItem->nSave==0) || (pItemR->nCsvOut==CSV_WRITE_REQ) ){// 常時のみ$Lから
			ulTop += (sHead.lSize/sizeof(short)); 	// 次のｸﾞﾙｰﾌﾟﾃﾞｰﾀ読出位置へ
		}
		
	}
	
// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
#ifdef _LINUX
	//Ver4 多言語対応 2002.12.12 >>
	// todo 2. [NSV6]定期保存時、追加ﾓｰﾄﾞでCLOSEする
	if( !nAddMode || nAddMode==1 ) {		// 新規作成のときのみﾍｯﾀﾞ追加
		if(nCode){	//ユニコード
			nRet = CF_close(fp,pszFname,"wb");
		}else{		//マルチバイト
			nRet = CF_close(fp,pszFname,"w");
		}
	} else {
		if(nCode){	//ユニコード
			nRet = CF_close(fp,pszFname,"a+b");
		}else{		//マルチバイト
			nRet = CF_close(fp,pszFname,"a+");
		}
	}
//printf("nAddMode=%d,CF_close(%s) nRet=%d\n",nAddMode,pszFname,nRet);
	//Ver4 多言語対応 2002.12.12 <<
#else
	nRet = fclose(fp);
#endif
	if (nRet == EOF) {
// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
#ifdef _LINUX
		CF_delete(pszFname,S_IWRITE);
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
#else
		_tremove(pszFname);
		if (IPSSRcDllGetMode(pHandle) == 7) {
			IPSSVsmSetCB(pHandle, lAdrCB + PANEL_SYSCB_SAVELOG_ERR_FLAG, 1, nPC);
		}
#endif
		nResult = -2;
	}
	//=================================================================
	// [NSV3 Porting] Check condition for CF memory remain without sync
	//=================================================================
#ifdef _LINUX
			if (access("/at0",0)){
			{ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC ); }
			
			}else{
				statvfs("/at0",&freestat);
#ifdef NB_V1//暫定対応:オーバーフロー対策
			nRemain = (unsigned long long)freestat.f_bavail * (unsigned long long)freestat.f_bsize;
			nWarnSize = (unsigned long long)(pprgGlobal->GetCFRemainSize()) * 1000;
			if( nRemain > nWarnSize ){
#else
			if( (freestat.f_bavail * freestat.f_bsize) > (pprgGlobal->GetCFRemainSize() * 1000) ){
#endif//NB_V1:暫定対応
			    { PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC ); }
			}else{
					{ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 1, nPC ); }
			}
		}
#else
			PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
#endif
	return nResult;

	//---異常処理------------------------------------------------------------------------------------------
FILE_ERR:
#ifdef _LINUX
	// Ver4 多言語対応 2002.12.12 >>
	if(fp){
		// todo 2. [NSV6]定期保存時、追加ﾓｰﾄﾞでCLOSEする
		if( !nAddMode || nAddMode==1 ) {		// 新規作成のときのみﾍｯﾀﾞ追加
			if(nCode){	//ユニコード
				nRet = CF_close(fp,pszFname,"wb");
			}else{		//マルチバイト
				nRet = CF_close(fp,pszFname,"w");
			}
		} else {
			if(nCode){	//ユニコード
				nRet = CF_close(fp,pszFname,"a+b");
			}else{		//マルチバイト
				nRet = CF_close(fp,pszFname,"a+");
			}
		}
	}
	CF_delete(pszFname,S_IWRITE);
	if( nResult == -2 ){
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
	}
#else
	fclose(fp);
	_tremove(pszFname);
	if (IPSSRcDllGetMode(pHandle) == 7) {
		IPSSVsmSetCB(pHandle, lAdrCB + PANEL_SYSCB_SAVELOG_ERR_FLAG, 1, nPC);
	}
#endif
	// Ver4 多言語対応 2002.12.12 <<
	//=================================================================
	// [NSV3 Porting] Check condition for CF memory remain without sync
	//=================================================================
#ifdef _LINUX
				if (access("/at0",0)){
			    	{ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC ); }
				}else{
					statvfs("/at0",&freestat);
#ifdef NB_V1//暫定対応:オーバーフロー対策
				nRemain = (unsigned long long)freestat.f_bavail * (unsigned long long)freestat.f_bsize;
				nWarnSize = (unsigned long long)(pprgGlobal->GetCFRemainSize()) * 1000;
				if( nRemain > nWarnSize ){
#else
				if( (freestat.f_bavail * freestat.f_bsize) > (pprgGlobal->GetCFRemainSize() * 1000) ){
#endif//NB_V1:暫定対応
						{ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC ); }
					}else{
						{ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 1, nPC ); }
					}
				}
#else
				PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
#endif
	return nResult;
	
}
