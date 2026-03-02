/*
 *@file AlarmRunV5.cpp
 *V5データ構造専用ファイルＩ／Ｏ用共通関数群を集めたもの
 *2002.04.10 RUN Ver 5.00  S.Nakata
*/
#if 0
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
 //0
#include "TrendCommonInclude.h"
#include "WinToOs9.h"
#ifdef	_LINUX
#define DllExport
#else //_OS9000
#define DllExport    __declspec( dllexport )
#endif //_OS9000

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
 * @todo 1.	2007.04.20	[NSV700] V7のデータ読出し時はドキュメント表示用の領域とコンテンツ部をSEEKする
 */
DllExport int AlmGetMessageV5(void *pHandle,FILE *file,WORD wID,WORD wLang,TCHAR *pszMessage)
{
	PANEL_ALARM_ITEM_FILE_V5 ItemData;
	int	i,j;

	///パラメータ検査
	if( (pHandle == NULL) || (file == NULL) || (pszMessage == NULL) ) {return 0;}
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
	/*if( pAlarm->wVersion >= ALARM_VERSION_8 ){
		fseek( file, sizeof( PANEL_ALARM_ITEM_RUN_V7 ), SEEK_CUR );
		fseek( file, sizeof( PANEL_ALARM_ITEM_RUN_V8 ), SEEK_CUR );//TBD cannot find PANEL_ALARM_ITEM_RUN_V7,v8
	}*/

	// 該当する言語番号のメッセージ文字列を取り出す
	pszMessage[0]=0;
	for(i=0;i<16;i++) {
		if( (ItemData.nStringCnt[i]>0) && (wLang==i) ) {
			/// 該当アラーム文字列を設定分読出し返す（UNICODE/MULTIBYTE考慮する）
#ifdef _UNICODE
			if( fread(pszMessage,ItemData.nStringCnt[i],1,file) != 1 ){
				return 0;
			}
			pszMessage[(ItemData.nStringCnt[i]/2)]=0;
#ifdef CPU_BIGEND
			for( j=0 ; j<(ItemData.nStringCnt[i]/2) ; j++ ){
				IPSSChgEndian16( (short *)&pszMessage[j] );
			}
#endif /* CPU_BIGEND */
#else
			WCHAR szwMsg[ALARM_LEN+1];
			if( fread(szwMsg,ItemData.nStringCnt[i],1,file) != 1 ){
				return 0;
			}
			szwMsg[(ItemData.nStringCnt[i]/2)]=0;
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szwMsg, -1, pszMessage, (ItemData.nStringCnt[i]+1), NULL, NULL);
#endif
			break;
		} else if (ItemData.nStringCnt[i]>0 ) {
			/// 次の文字列格納位置までSEEK
			if( fseek(file,ItemData.nStringCnt[i],SEEK_CUR) != 0 ) {
				return 0;
			}
		}
	}

	return 1;	
}

#endif
