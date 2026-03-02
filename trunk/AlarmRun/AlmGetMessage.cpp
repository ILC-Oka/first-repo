/*
 *@file AlmGetMessage.cpp
 *V5データ構造専用ファイルＩ／Ｏ用共通関数群を集めたもの
 *2002.04.10 RUN Ver 5.00  S.Nakata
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
#else //_OS9000
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif //_OS9000

#include <run.h>
#include <ipssrun.h>
#include <PnlAlarm.h>
#include <PnlTable.h>

// add by K.Onishi '99/8/25
#ifndef _WIN32_WCE
#include <io.h>
#endif
// end by K.Onishi '99/8/25

#ifdef	_OS9000
#include "CFfuncs.h"	// CFアクセス関数用 2002.04.03 T.Shimizu
#ifndef	 UNICODE
#define	_OPT_PROTOS
#include <modes.h>
#define	_waccess(n,p)	access(n,p)
#define	_wfopen(n,m)	fopen(n,m)
#endif//!UNICODE
#endif//_OS9000

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */
#endif //0
#include "TrendCommonInclude.h"
#include "WinToOs9.h"
#include "pnltable.h"
#ifdef	_LINUX
#define DllExport
#else //_OS9000
#define DllExport    __declspec( dllexport )
#endif //_OS9000

#define MAX_STRING_TABLE_COUNT		80		/*[NSV710]最大文字数は80文字*/
#define	ALM_MEM_FREE(p)				if (p) {free( p ); p = NULL;}

/*[NSV710] 2007.12.27	*/
/*関数宣言				*/
int AlmGetMessageV5(void *pHandle,FILE *file,WORD wID,WORD wLang,TCHAR *pszMessage);
static BOOL IsRefersStringTable(PPANEL_ALARM_RUN pAlarm, WORD wID);
int AlmGetMessageV710(void *pHandle,FILE *file,WORD wID,WORD wLang,TCHAR *pszMessage);

/////////////////////////////////////////////////////////////////////////////
/**
 * データバージョン710の設定から文字列ﾃｰﾌﾞﾙを参照するか判断します \n
 *
 * @param PPANEL_ALARM_RUN	pAlarm \n
 *         I: ｱﾗｰﾑ/ｲﾍﾞﾝﾄ設定ﾃﾞｰﾀへのﾎﾟｲﾝﾀ\n
 * @param WORD				wID \n
 *         I: ｱﾗｰﾑ/ｲﾍﾞﾝﾄID\n
 *
 * @return BOOL	TRUE	:文字列ﾃｰﾌﾞﾙを参照する\n
 *				FALSE	:文字列ﾃｰﾌﾞﾙを参照しない\n
 * 
 * @see AlmGetMessageV710()\n
 * @note	NSV710用に新規作成
 */
static BOOL IsRefersStringTable(PPANEL_ALARM_RUN pAlarm, WORD wID)
{
	/*引数ﾁｪｯｸ*/
	if (
		(NULL == pAlarm)			||
		(NULL == pAlarm->pItemV700)
	) {
		return(FALSE);
	}
	/*設定ﾁｪｯｸ*/
	if (pAlarm->pItemV700[wID].nTxtTable) {			/*文字列ﾃｰﾌﾞﾙ参照ﾌﾗｸﾞ*/
		if (pAlarm->pItemV700[wID].nSetTxtTable) {		/*文字列番号指定ﾌﾗｸﾞ*/
			return(TRUE);
		}
	}
	return(FALSE);
}

/////////////////////////////////////////////////////////////////////////////
/**
 * データバージョン710以上のアラームメッセージを読出す関数です。\n
 *
 * @param void  *pHandle \n
 *         I: 部品ハンドルのポインタ\n
 * @param FILE *file \n
 *         I: ファイルポインタ（アラーム設定データファイル）\n
 * @param WORD wID\n
 *         I: アラームメッセージを取り出すアラームＩＤ番号\n
 * @param WORD wLang\n
 *         I: アラームメッセージから取り出す言語番号\n
 * @param TCHAR *pszMessage\n
 *         O: 読み出されたアラームメッセージを返すバッファのポインタ\n
 *
 * @return int 1:取り出せた/0:取り出せない\n
 * 
 * @see AlmGetMessage()\n
 * @note	NSV710用に新規作成
 *			ファイルは、呼び出し前にオープンしておく。また、バージョン0x500以上のデータ読出時呼び出すこと。
 */
DllExport int AlmGetMessageV710(void *pHandle, FILE *file, WORD wID, WORD wLang, TCHAR *pszMessage)
{
	PANEL_ALARM_ITEM_FILE_V5 ItemData;
	int	i,j;

	///パラメータ検査
	if ((pHandle == NULL) || (file == NULL) || (pszMessage == NULL)) {
		return 0;
	}
	if ((wID < 0) || (wID >= MAX_ALARM_ITEM)) {
		return 0;
	}
	if ((wLang < 0) || (wLang >= 16)) {
		return 0;
	}

	PPANEL_ALARM_RUN pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
	if( pAlarm == NULL ) {
		return 0;
	}
	/*文字列ﾃｰﾌﾞﾙ参照かﾁｪｯｸ*/
	if (IsRefersStringTable(pAlarm, wID)) {
		TCHAR*						ptCont = NULL;
		PANEL_ALARM_ITEM_RUN_V710	stV710;
		WORD						wContID = 0,
									wType = 0, wPage = 0;	/*ﾀﾞﾐｰ(ﾌﾟﾛｼﾞｪｸﾄのｺﾝﾃﾝﾂ情報取得時には未使用)*/
		/*文字列番号取得*/
		memcpy(&stV710, &pAlarm->pItemV710[wID], sizeof(PANEL_ALARM_ITEM_RUN_V710));
		wContID = stV710.wTxtIndex;
		/*文字列ﾃｰﾌﾞﾙから文字列取得*/
		ptCont = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT, wContID, wType, wLang, wPage);
		if (ptCont) {
			/******************************************************/
			/*最大80文字まで、かつ改行が入っていた時点で終了させる*/
			/******************************************************/
			TCHAR		szSymbol[10] = {0};
			TCHAR*		pEnterCode = NULL;
			/*文字列の終端取得*/
			LONG	lStrLen = 0;
			if (MAX_STRING_TABLE_COUNT <= _tcslen(ptCont)) {
				lStrLen = MAX_STRING_TABLE_COUNT;
			}
			else {
				lStrLen = _tcslen(ptCont);
			}
			/*取得した文字列を最大で80文字までｺﾋﾟｰ*/
			_tcsncpy(pszMessage, ptCont, MAX_STRING_TABLE_COUNT);
			/*最大文字数以上の場合、文字列の終端にNULLをｾｯﾄ*/
			pszMessage[lStrLen] = NULL;
			/*取得した文字列ﾃｰﾌﾞﾙのﾃﾞｰﾀを解放する*/
			ALM_MEM_FREE(ptCont);
			/*改行ｺｰﾄﾞ検索*/
#ifdef _LINUX
		    //_stprintf(szSymbol, _T("\r\n"));		/*0x0d、0x0aの2つで検索*/
			szSymbol[0] = 0x0d;
			szSymbol[1] = 0x0a;
#else	/*#ifdef _OS9000*/
		    _stprintf(szSymbol, _T("\n"));			/*0x0aの2つで検索(ﾃｽﾄﾗﾝ)*/
#endif	/*#ifdef _OS9000*/
			/// todo 2007/01/16 CB86不具合修正。先頭行に改行ｺｰﾄﾞがあれば、その後無視するように対策
			/// 本来であれば、_tcstok関数を修正する必要があるが、影響大きく修正しなかった。
			if( !memcmp(pszMessage,szSymbol,sizeof(TCHAR)) ) {
				/*先頭に改行ｺｰﾄﾞがあった場合は、改行ｺｰﾄﾞをNULLに変換*/
				*pszMessage = NULL;
			} else {
				//pEnterCode = _tcstok((wchar_t *)pszMessage, (const wchar_t *)szSymbol);
				pEnterCode = (TCHAR *)wcstok((wchar_t *)pszMessage,(const wchar_t *)szSymbol,NULL); //TBD
				/*改行ｺｰﾄﾞがあるかどうかﾁｪｯｸ*/
				if (NULL != pEnterCode) {
					/*改行ｺｰﾄﾞがあった場合は、改行ｺｰﾄﾞをNULLに変換*/
					*pEnterCode = NULL;
				}
			}
		}
		else {
			*pszMessage = '\0';
		}
	}
	else {
		return(AlmGetMessageV5(pHandle, file, wID, wLang, pszMessage));
	}

	return 1;	
}

/////////////////////////////////////////////////////////////////////////////
/**
 * データバージョン５以上のアラームメッセージを読出す関数です。\n
 *
 * @param void  *pHandle \n
 *         I: 部品ハンドルのポインタ\n
 * @param FILE *file \n
 *         I: ファイルポインタ（アラーム設定データファイル）\n
 * @param WORD wID\n
 *         I: アラームメッセージを取り出すアラームＩＤ番号\n
 * @param WORD wLang\n
 *         I: アラームメッセージから取り出す言語番号\n
 * @param TCHAR *pszMessage\n
 *         O: 読み出されたアラームメッセージを返すバッファのポインタ\n
 *
 * @return int 1:取り出せた/0:取り出せない\n
 * 
 * @see AlmGetMessage()\n
 * @note ファイルは、呼び出し前にオープンしておく。また、バージョン0x500以上のデータ読出時呼び出すこと。
 * @todo 1.	2007.04.20	[NSV700]V7のデータ読出し時はドキュメント表示用の領域とコンテンツ部をSEEKする
 * @todo 2.	2007.12.27	[NSV710]日本電産ｷｮｰﾘ対応　V710のﾃﾞｰﾀはV710分もSEEKさせる
 */
DllExport int AlmGetMessageV5(void *pHandle,FILE *file,WORD wID,WORD wLang,TCHAR *pszMessage)
{
	PANEL_ALARM_ITEM_FILE_V5 ItemData;
	int	i,j;

	///パラメータ検査
	if( (pHandle == NULL) || (file == NULL) || (pszMessage == NULL) ) {
		return 0;
	}
	if( (wID < 0) || (wID >= MAX_ALARM_ITEM) ) {
		return 0;
	}
	if( (wLang < 0) || (wLang >= 16) ) {
		return 0;
	}

	PPANEL_ALARM_RUN pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
	if( pAlarm == NULL ) {
		return 0;
	}

	/// 一旦先頭ファイルポインタにする
	if( fseek(file,0,SEEK_SET) != 0 ) {
		return 0;
	}

	/// 取り出すwIDのOFFSET位置までファイルポインタを進ます	
	/// 指定位置のアラーム設定データを読み出す（アラーム文字列データ除く）
	if( fseek(file,pAlarm->lIndex[wID],SEEK_SET) != 0 ) {
		return 0;
	}

#ifdef SH_4
	if( get_PANEL_ALARM_ITEM_V5( (void *)&ItemData, file ) != 1 ) {
#else
	if( fread(&ItemData,sizeof(PANEL_ALARM_ITEM_FILE_V5),1,file) != 1 ){
#endif
		return 0;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_ITEM_V5( (void *)&ItemData );
#endif /* CPU_BIGEND */

	// todo 1.	[NSV700] ﾄﾞｷｭﾒﾝﾄ表示とﾏﾙﾁｺﾝﾃﾝﾂ部分読み飛ばし
	if (pAlarm->wVersion >= ALARM_VERSION_700) {
		fseek(file, sizeof( PANEL_ALARM_ITEM_RUN_V660), SEEK_CUR);
		fseek(file, sizeof( PANEL_ALARM_ITEM_RUN_V700), SEEK_CUR);
		/*todo 2. 2007.12.27 [NSV710]	V710のﾃﾞｰﾀ(文字列ﾃｰﾌﾞﾙ番号)分もSEEKさせる				*/
		/*								ただし、ﾒﾓﾘ上とﾌｧｲﾙ上では構造体のﾌｫｰﾏｯﾄが違うので注意	*/
		if (pAlarm->wVersion >= ALARM_VERSION_710) {
			fseek(file, sizeof(PANEL_ALARM_ITEM_FILE_V710), SEEK_CUR);
		}
	}

	// 該当する言語番号のメッセージ文字列を取り出す
	pszMessage[0] = 0;
	for (i = 0; i < 16; i++) {
		if ((ItemData.nStringCnt[i]>0) && (wLang==i)) {
			/// 該当アラーム文字列を設定分読出し返す（UNICODE/MULTIBYTE考慮する）
#ifdef _UNICODE
			if (fread(pszMessage,ItemData.nStringCnt[i],1,file) != 1) {
				return 0;
			}
			pszMessage[(ItemData.nStringCnt[i]/2)]=0;
#ifdef CPU_BIGEND
			for (j = 0; j < (ItemData.nStringCnt[i]/2) ; j++) {
				IPSSChgEndian16((short *)&pszMessage[j]);
			}
#endif /* CPU_BIGEND */
#else
			WCHAR szwMsg[ALARM_LEN+1];
			if (fread(szwMsg,ItemData.nStringCnt[i],1,file) != 1) {
				return 0;
			}
			szwMsg[(ItemData.nStringCnt[i]/2)]=0;
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szwMsg, -1, pszMessage, (ItemData.nStringCnt[i]+1), NULL, NULL);
#endif
			break;
		}
		else if (ItemData.nStringCnt[i] > 0) {
			/// 次の文字列格納位置までSEEK
			if (fseek(file,ItemData.nStringCnt[i],SEEK_CUR) != 0) {
				return 0;
			}
		}
	}

	return 1;	
}


/////////////////////////////////////////////////////////////////////////////
/**
 * AlmGetMessageの説明
 * アラーム設定ファイルからアラームメッセージを読出す関数です。\n
 *
 * @param void  *pHandle \n
 *         I: 部品ハンドルのポインタ\n
 * @param WORD wID\n
 *         I: アラームメッセージを取り出すアラームＩＤ番号\n
 * @param WORD wLang\n
 *         I: アラームメッセージから取り出す言語番号\n
 * @param TCHAR *pszMessage\n
 *         O: 読み出されたアラームメッセージを返すバッファのポインタ\n
 *
 * @return int 1:取り出せた/0:取り出せない\n
 * 
 * @see \n
 * @note バージョン0x500以上のデータ読出時は、AlmGetMessageV5関数を呼び出す。\n
 * @todo 1. 2007.12.20 [NSV710]日本電産ｷｮｰﾘ対応\n
 */
DllExport int AlmGetMessage(void *pHandle,WORD wID,WORD wLang,TCHAR *pszMessage)
{
	PANEL_ALARM_ITEM paiData;
/* XXX */
#ifdef _LINUX
	CHAR szPath[_MAX_PATH+1];
#else /* _OS9000*/
	TCHAR szPath[_MAX_PATH+1];
#endif /* _OS9000*/
	FILE *fp;

#ifdef _LINUX
	/* アラームファイルのオープン ("%s\\PnlAlarm.alm":	アラームファイルフルパス生成用 */
	sprintf(szPath, "%s",FromPathCheck(MAKE_ALARM_PATH_FNAME,0));
	fp = fopen(szPath, "rb");
#else /* _OS9000 */
	_stprintf( szPath, MAKE_ALARM_PATH_FNAME, IPSSGetProjectPath(pHandle) );

#ifdef _WIN32_WCE
	fp = wfopen(szPath,TEXT("rb"));
#else
	fp = _tfopen(szPath,TEXT("rb"));
#endif
#endif /* _OS9000 */
	if( fp == NULL )
		return 0;

	/// 2003.04.14 add by Ver5.00 (S)
	int  ret=0;
	WORD wVersion=0;
	if(fread(&wVersion,sizeof(WORD),1,fp) != 1){
		return 0;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wVersion );
#endif /* CPU_BIGEND */
	/*todo 1. 2007.12.20 [NSV710]*/
	if (wVersion >= ALARM_VERSION_710) {
		//文字列ﾃｰﾌﾞﾙ参照のため、専用処理を実行
		ret = AlmGetMessageV710(pHandle,fp,wID,wLang,pszMessage);
		fclose(fp);
		return ret;
	}
	else if (wVersion >= ALARM_VERSION_5 && wVersion < ALARM_VERSION_710) {
		/// NS-D Ver5以降のデータフォーマットに体操するため専用読出しを行う
		ret = AlmGetMessageV5(pHandle,fp,wID,wLang,pszMessage);
		fclose(fp);
		return ret;
	} else {
		/// NS-D Ver5以前のデータフォーマットなので既存処理で読み出すためファイル先頭に戻しておく
		if( fseek(fp,0,SEEK_SET) != 0 ) {
			fclose(fp);
			return 0;
		}
	}
	/// 2003.04.14 add by Ver5.00 (E)
#ifdef SH_4
	if( fseek(fp,SZ_PANEL_ALARM,SEEK_CUR) != 0 )
		return 0;
	if( fseek(fp,SZ_PANEL_ALARM_ITEM*wID,SEEK_CUR) != 0 )
		return 0;
	if( get_PANEL_ALARM_ITEM( (void *)&paiData, fp ) != 1 )
		return 0;
#else
	if( fseek(fp,sizeof(PANEL_ALARM),SEEK_CUR) != 0 )
		return 0;
	if( fseek(fp,sizeof(PANEL_ALARM_ITEM)*wID,SEEK_CUR) != 0 )
		return 0;
	if( fread(&paiData,sizeof(PANEL_ALARM_ITEM),1,fp) != 1 )
		return 0;
#endif
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_ITEM( (void *)&paiData );
#endif /* CPU_BIGEND */

	ASSERT(wLang >= 0);
	ASSERT(pszMessage != NULL);
#ifdef _UNICODE
	memcpy( pszMessage, paiData.szAlarm[wLang],sizeof(TCHAR)*ALARM_LEN);	
	pszMessage[ALARM_LEN]=0;
#else
	WCHAR szwMsg[ALARM_LEN+1];
	memcpy( szwMsg, paiData.szAlarm[wLang],sizeof(WCHAR)*ALARM_LEN);	
	szwMsg[ALARM_LEN]=0;
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szwMsg, -1, pszMessage, ALARM_LEN+1, NULL, NULL);
#endif
	fclose(fp);

	return 1;	
}
