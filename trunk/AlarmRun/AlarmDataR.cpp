// ============================================================================
// @(h) DatMod.CPP 	2004.01.26 S.Nakata

// @(s)
//    	データモジュールアクセス処理API関数群

// 修正履歴: 2004/01/26 新規


#if 0
#include "nsbs.h"
#ifdef	_OS9000
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <memory.h>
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
#include <PnlTrend.h>
#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */
#endif //0
#include "TrendCommonInclude.h"
#include "WinToOs9.h"
#include "DatMod.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <errno.h>
/****************************************************************************/
/*	ｺﾝﾊﾟｲﾙｽｲｯﾁ																*/
/****************************************************************************/
#define DATA_MOD_ALARM

/****************************************************************************/
/*	以降、処理部															*/
/****************************************************************************/
static void* seek_mem(void *pmem, long l)
{
	char *pc = (char*)pmem;
	return((pc+l));
}

#ifdef DATA_MOD_ALARM
/**
 * アラーム共有メモリ情報をデータモジュールに持つ用に作成する関数 \n
 * @param PPANEL_SHARE_DATApShareData \n
 *			I : 共有メモリヘッダ部 \n
 * @param  u_int32 size \n
 *			I : 作成するサイズ \n
 * @param  char*	pmname \n
 *			I : 作成するデータモジュール名 \n
 * @note 2007.03.05 [NSV651] 共有ﾒﾓﾘをVRAMからﾃﾞｰﾀﾓｼﾞｭｰﾙに変更（CF定期保存時ﾃﾞｯﾄﾞﾛｯｸ一次対策）
 */
static int DMMakeDatModAlm( PPANEL_SHARE_DATA pShareData, u_int32 size,	char*	pmname )
{
	FILE*				file			= NULL;							// ﾌｧｲﾙﾎﾟｲﾝﾀ
	char				txtbuf[256]		= { 0 };						// ﾌｧｲﾙﾊﾟｽ
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16				attr_rev		= mkattrevs( MA_REENT, 1 );		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang( MT_DATA, ML_ANY );// ﾀｲﾌﾟ/言語を指定及び格納用
    
	PANEL_DLOG			Dlog			= { 0 };
	PPANEL_SHARE_DATA	pData			= NULL;

	if( ( ec = _os_datmod( pmname,
						   size,
						   &attr_rev, 
						   &type_lang, 
						   ( MP_OWNER_READ | MP_OWNER_WRITE ), 
						   ( void** )&pmod_exec, 
						   ( Mh_data* )&pmod_head ) ) != SUCCESS ){
		return -2;
	}
	/* 作成されたデータモジュールを初期化しておく */
	memset( pmod_exec, 0, size );
	pShareData->pmod_head_alarm = pmod_head;
	return 1;
}
#endif
/**
 * アラームアイテム情報を破棄する \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param PPANEL_ALARM_LOAD pAlarmData \n
 *			O : アラームアイテム情報 \n
 * @todo 1. 2007.12.20 [NSV710]日本電産ｷｮｰﾘ対応
 */
int FreeAlarmData( void* pHandle, PPANEL_ALARM_LOAD pAlarmData )
{
	pAlarmData->uAlarmSize	= 0;	/* アラーム情報サイズ */
	pAlarmData->uItemSize	= 0;	/* アイテム情報のサイズ */
	pAlarmData->uItemV5Size	= 0;	/* アイテム情報(V5追加情報)サイズ */
	pAlarmData->uItemV660Size	= 0;	/* アイテム情報(V660追加情報)サイズ */
	pAlarmData->uItemV700Size	= 0;	/* アイテム情報(V700追加情報)サイズ */
	/*todo 1. 2007.12.20 [NSV710]*/
	pAlarmData->uItemV710Size	= 0;	/* アイテム情報(V710追加情報)サイズ */
	pAlarmData->uDataSize[0]= 0;	/* データサイズ(alarm) */
	pAlarmData->uDataSize[1]= 0;	/* データサイズ(event) */
	pAlarmData->uIconSize	= 0;	/* アイコンファイル情報サイズ */

	/* アイコンファイル情報 */
	if( pAlarmData->pIconInfo ){
		free( pAlarmData->pIconInfo );
		pAlarmData->pIconInfo = NULL;
	}

	/* アイテム情報(V5追加情報) */
	if( pAlarmData->pItemV5 ){		
		free( pAlarmData->pItemV5 );
		pAlarmData->pItemV5 = NULL;
	}

	/* アイテム情報(V660追加情報) */
	if( pAlarmData->pItemV660 ){		
		free( pAlarmData->pItemV660 );
		pAlarmData->pItemV660 = NULL;
	}
	/* アイテム情報(V700追加情報) */
	if( pAlarmData->pItemV700 ){		
		free( pAlarmData->pItemV700 );
		pAlarmData->pItemV700 = NULL;
	}
	/*todo 1. 2007.12.20 [NSV710]*/
	if (pAlarmData->pItemV710) {
		free(pAlarmData->pItemV710);
		pAlarmData->pItemV710 = NULL;
	}

	/* アイテム情報 */
	if( pAlarmData->pItem ){
		free( pAlarmData->pItem );
		pAlarmData->pItem = NULL;
	}

	/* アラーム情報 */
	if( pAlarmData->pAlarm ){
		free( pAlarmData->pAlarm );
		pAlarmData->pAlarm = NULL;
	}

	return 1;
}

/**
 * Ver710のアラームアイテム情報をロードする \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE* file \n
 *			I : ファイルポインタ \n
 * @param PPANEL_ALARM_LOAD pAlarmData \n
 *			O : アラームアイテム情報 \n
 * @return int \n
 *			結果 \n
 *				1 : 読み込み正常終了 \n
 *				0 : 登録無し \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @note 2007.12.20 [NSV710]日本電産ｷｮｰﾘ対応
 *							ﾌｧｲﾙのV710追加項目は1WORDだが、ﾒﾓﾘ上は2WORDとするため注意
 *							PANEL_ALARM_ITEM_FILE_V710(ﾌｧｲﾙ)とPANEL_ALARM_ITEM_RUN_V710(ﾒﾓﾘ上)ではｻｲｽﾞが違う!!!
 */
int LoadAlarmItemV710( void* pHandle, FILE* file, PPANEL_ALARM_LOAD pAlarmData )
{
	u_int32						uItemSize	= 0;		/* アイテム情報のサイズ */
 	u_int32						uItemV5Size	= 0;		/* アイテム情報(V5追加情報)のサイズ */
	int							nRet		= 1;	
	PANEL_ALARM_ITEM_FILE_V5	FileData	= { 0 };
	PANEL_ALARM_ITEM_RUN_V660	FileDataV660	= { 0 };	/* アイテム情報V660追加情報　*/
	PANEL_ALARM_ITEM_RUN_V700	FileDataV700	= { 0 };	/* アイテム情報V700追加情報　*/
	/****************************************************************************************/
	/*ﾌｧｲﾙのV710追加項目は1WORDだが、ﾒﾓﾘ上は2WORDとするため注意								*/
	/*PANEL_ALARM_ITEM_FILE_V710(ﾌｧｲﾙ)とPANEL_ALARM_ITEM_RUN_V710(ﾒﾓﾘ上)ではｻｲｽﾞが違う!!!	*/
	/****************************************************************************************/
	PANEL_ALARM_ITEM_FILE_V710	FileDataV710	= { 0 };	/* アイテム情報V710追加情報　*/
	int							i = 0, j = 0;
 	u_int32						uItemV660Size	= 0;		/* アイテム情報(V660追加情報)のサイズ */
 	u_int32						uItemV700Size	= 0;		/* アイテム情報(V700追加情報)のサイズ */
 	u_int32						uItemV710Size	= 0;		/* アイテム情報(V710追加情報)のサイズ */

	/* 引数確認 */
	if (!pHandle || !file || !pAlarmData) {
		nRet = -1;
		goto EXIT;
	}
	/* ファイルポインタを先頭にする */
	if( fseek( file, 0, SEEK_SET ) != 0 ){
		nRet = -4;
		goto EXIT;
	}	
#ifdef SH_4
	/* ヘッダ部を読み出す(言語数のところまで)V5と同じ */
	if( get_PANEL_ALARM_V5_1( ( void* )pAlarmData->pAlarm, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_V5_1( ( void* )pAlarmData->pAlarm );
#endif /* CPU_BIGEND */

	if( fseek( file, sizeof(long), SEEK_CUR ) != 0  ){
		nRet = -4;
		goto EXIT;
	}

	/* ヘッダ部を読み出す(言語数以降)V5と同じ */
	if( get_PANEL_ALARM_V5_2( ( void* )pAlarmData->pAlarm, file, pAlarmData->pAlarm->lItemNum, pAlarmData->pAlarm->lang ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_V5_2( ( void* )pAlarmData->pAlarm );
#endif /* CPU_BIGEND */

#else /* SH_4 */
	/* ヘッダ部を読み出す(言語数のところまで) */
	if( fread( &pAlarmData->pAlarm->wVersion, sizeof( pAlarmData->pAlarm->wVersion ) + 8, 1, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}

	/// todo 1. lIconFileOffset分読飛ばす（RUNでは未使用）
	if( fseek( file, sizeof( long ), SEEK_CUR ) != 0  ){
		nRet = -4;
		goto EXIT;
	}

	/* フォント情報読出し(可変長) */
	if( fread( &pAlarmData->pAlarm->pFont, sizeof( PANEL_FONT ), pAlarmData->pAlarm->lang, file ) != ( unsigned int )pAlarmData->pAlarm->lang ){
		nRet = -4;
		goto EXIT;
	}	
	
	/* アラーム毎INDEX情報(可変長) */
	if( fread( &pAlarmData->pAlarm->lIndex, sizeof( long ), pAlarmData->pAlarm->lItemNum, file ) != ( unsigned int )pAlarmData->pAlarm->lItemNum ){
		nRet = -4;
		goto EXIT;
	}
#endif

#ifndef _UNICODE
	TCHAR szBuffer2[256+1];
	for( i = 0; i < pAlarmData->pAlarm->lang; i++ ){
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, ( WCHAR* )pAlarmData->pAlarm->pFont[i].szFontName, -1, szBuffer2, sizeof( szBuffer2 ), NULL, NULL );
		_tcscpy( pAlarmData->pAlarm->pFont[i].szFontName, szBuffer2 );
	}
#endif

	/* アラーム設定データが設定されていれば、それを読み出す */
	if( pAlarmData->pAlarm->lItemNum > 0 ){
		/* 既存設定部アロケート */
		uItemSize = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN );
		pAlarmData->pItem = ( PPANEL_ALARM_ITEM_RUN )calloc( 1, uItemSize );
		if( pAlarmData->pItem == NULL ){
			nRet = -3;
			goto EXIT;
		}
		
		/* Ｖ５で追加された設定部アロケート */
		uItemV5Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V5 );
		pAlarmData->pItemV5 = ( PPANEL_ALARM_ITEM_RUN_V5 )calloc( 1, uItemV5Size );
		if( pAlarmData->pItemV5 == NULL ){
			nRet = -3;
			goto EXIT;
		}				
		/* V660で追加された設定部アロケート */
		uItemV660Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V660 );
		pAlarmData->pItemV660 = ( PPANEL_ALARM_ITEM_RUN_V660 )calloc( 1, uItemV660Size );
		if( pAlarmData->pItemV660 == NULL ){
			nRet = -3;
			goto EXIT;
		}				
		/* V700で追加された設定部アロケート */
		uItemV700Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V700 );
		pAlarmData->pItemV700 = ( PPANEL_ALARM_ITEM_RUN_V700 )calloc( 1, uItemV700Size );
		if( pAlarmData->pItemV700 == NULL ){
			nRet = -3;
			goto EXIT;
		}				
		/* V710で追加された設定部アロケート */
		uItemV710Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V710 );
		pAlarmData->pItemV710 = ( PPANEL_ALARM_ITEM_RUN_V710 )calloc( 1, uItemV710Size );
		if( pAlarmData->pItemV710 == NULL ){
			nRet = -3;
			goto EXIT;
		}

		/* アラーム設定データ数分をデータ取り出す */
		for( i = 0; i < pAlarmData->pAlarm->lItemNum; i++ ){
#ifdef SH_4
			if( get_PANEL_ALARM_ITEM_V5( ( void* )&FileData, file ) != 1 ){
#else
			if( fread( &FileData, sizeof( PANEL_ALARM_ITEM_FILE_V5 ), 1, file ) != 1 ){
#endif
				nRet = -4;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V5( ( void* )&FileData );
#endif /* CPU_BIGEND */

			//V660追加分読み込み
			memset(&FileDataV660, '\0', sizeof(PANEL_ALARM_ITEM_RUN_V660));
#ifdef _LINUX
			/*NS本体ﾗﾝではV660のﾃﾞｰﾀは不要のため、ReadせずにSeekのみとする*/
			if (fseek(file, sizeof(PANEL_ALARM_ITEM_RUN_V660), SEEK_CUR) != 0) {
				nRet = -5;
				goto EXIT;
			}
#else	/*#ifdef _LINUX*/
#ifdef SH_4
			if (get_PANEL_ALARM_ITEM_V660((void*)&FileDataV660, file) != 1) {
#else
			if (fread(&FileDataV660, sizeof(PANEL_ALARM_ITEM_RUN_V660 ), 1, file) != 1) {
#endif
				nRet = -5;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V660((void*)&FileDataV660);
#endif /* CPU_BIGEND */
#endif	/*#ifdef _LINUX*/

			//V700追加分読み込み
			memset(&FileDataV700, '\0', sizeof(PANEL_ALARM_ITEM_RUN_V700));
#ifdef SH_4
			if (get_PANEL_ALARM_ITEM_V700((void*)&FileDataV700, file) != 1) {
#else
			if (fread(&FileDataV700, sizeof(PANEL_ALARM_ITEM_RUN_V700 ), 1, file) != 1) {
#endif
				nRet = -6;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V700((void*)&FileDataV700);
#endif /* CPU_BIGEND */

			//V710追加分読み込み
			memset(&FileDataV710, '\0', sizeof(PANEL_ALARM_ITEM_FILE_V710));
#ifdef SH_4
			if (get_PANEL_ALARM_ITEM_V710((void*)&FileDataV710, file) != 1) {
#else
			if (fread(&FileDataV710, sizeof(PANEL_ALARM_ITEM_FILE_V710 ), 1, file) != 1) {
#endif
				nRet = -7;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V710((void*)&FileDataV710);
#endif /* CPU_BIGEND */


			/* アラーム文字列は不要 */
			for( j = 0; j < 16; j++ ){
				if( FileData.nStringCnt[j] > 0 ){
					if( fseek( file, FileData.nStringCnt[j], SEEK_CUR ) != 0  ){
						nRet = -4;
						goto EXIT;
					}
				}
			}

			/* V5データ項目以外の箇所を既存構造体にコピーしておく */
			memcpy( &pAlarmData->pItem[i], &FileData, ( sizeof( PANEL_ALARM_ITEM_FILE_V5 ) - sizeof( PANEL_ALARM_ITEM_RUN_V5 ) ) );
			/* V5データ項目を新規構造体にコピーする */
			memcpy( &pAlarmData->pItemV5[i], &FileData.nMode, sizeof( PANEL_ALARM_ITEM_RUN_V5 ) );
			/* V660データ項目を新規構造体にコピーする */
			memcpy(&pAlarmData->pItemV660[i], &FileDataV660, sizeof(PANEL_ALARM_ITEM_RUN_V660));
			/* V700データ項目を新規構造体にコピーする */
			memcpy(&pAlarmData->pItemV700[i], &FileDataV700, sizeof(PANEL_ALARM_ITEM_RUN_V700));
			/* V710データ項目を新規構造体にコピーする */
			//memcpy((PPANEL_ALARM_ITEM_FILE_V710)&pAlarmData->pItemV710[i], &FileDataV710, sizeof(PANEL_ALARM_ITEM_FILE_V710));
			pAlarmData->pItemV710[i].wTxtIndex	= FileDataV710.wTxtIndex;
			pAlarmData->pItemV710[i].wDummy		= 0;
			/* todo 1. APT04-032不具合修正：モニタ保持領域を初期化する */
			memset( &pAlarmData->pItem[i].numrAlarm, 0, sizeof( NUM_NUM_RUN ) );

			/* アラーム設定データ初期化 */
			pAlarmData->pItem[i].ulOnCnt	= 0;
			pAlarmData->pItem[i].nConfirmed	= 0;
			pAlarmData->pItem[i].nDeleted	= 0;

#ifdef FILETIME_VERSTION
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( FILETIME ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( FILETIME ) );
#else
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( time_t ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( time_t ) );
#endif
			pAlarmData->pItem[i].nFirst = 1;

			/* 2003.06.02 NSV5 検知ﾊﾟﾀｰﾝで確認するため、最後のﾌﾗｸﾞをそれぞれ逆にｾｯﾄしておく */
			if (pAlarmData->pItemV5[i].nMode == 0) {
				pAlarmData->pItem[i].nLast = 0;
			}
			else {
				pAlarmData->pItem[i].nLast = 1;
			}
		}
	}

EXIT:

	if( nRet < 0 ){
		/// 異常が発生したので、アロケートした領域を開放しておくファイルCLOSEは、呼び出し元で行う
		if( pAlarmData->pItem ){
			free( pAlarmData->pItem );
			pAlarmData->pItem = NULL;
		}
		if( pAlarmData->pItemV5 ){
			free( pAlarmData->pItemV5 );
			pAlarmData->pItemV5 = NULL;
		}
		if (pAlarmData->pItemV660) {
			free(pAlarmData->pItemV660);
			pAlarmData->pItemV660 = NULL;
		}
		if (pAlarmData->pItemV700) {
			free(pAlarmData->pItemV700);
			pAlarmData->pItemV700 = NULL;
		}
		if (pAlarmData->pItemV710) {
			free(pAlarmData->pItemV710);
			pAlarmData->pItemV710 = NULL;
		}
		uItemSize	= 0;
		uItemV5Size = 0;
		uItemV660Size = 0;
		uItemV700Size = 0;
		uItemV710Size = 0;
	}

	pAlarmData->uItemSize		= uItemSize;
	pAlarmData->uItemV5Size		= uItemV5Size;
	pAlarmData->uItemV660Size	= uItemV660Size;
	pAlarmData->uItemV700Size	= uItemV700Size;
	pAlarmData->uItemV710Size	= uItemV710Size;

	return nRet;
}

/**
 * Ver700のアラームアイテム情報をロードする \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE* file \n
 *			I : ファイルポインタ \n
 * @param PPANEL_ALARM_LOAD pAlarmData \n
 *			O : アラームアイテム情報 \n
 * @return int \n
 *			結果 \n
 *				1 : 読み込み正常終了 \n
 *				0 : 登録無し \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @note 2007.04.11 [NSV700] ﾌﾟﾛｼﾞｪｸﾄ0x700以降の読出し時使用する。(ﾏﾙﾁｺﾝﾃﾝﾂ読出し含む)
 */
int LoadAlarmItemV700( void* pHandle, FILE* file, PPANEL_ALARM_LOAD pAlarmData )
{
	u_int32						uItemSize	= 0;		/* アイテム情報のサイズ */
 	u_int32						uItemV5Size	= 0;		/* アイテム情報(V5追加情報)のサイズ */
	int							nRet		= 1;	
	PANEL_ALARM_ITEM_FILE_V5	FileData	= { 0 };
	PANEL_ALARM_ITEM_RUN_V660	FileDataV660	= { 0 };	/* アイテム情報V660追加情報　*/
	PANEL_ALARM_ITEM_RUN_V700	FileDataV700	= { 0 };	/* アイテム情報V700追加情報　*/
	int							i,j;
 	u_int32						uItemV660Size	= 0;		/* アイテム情報(V660追加情報)のサイズ */
 	u_int32						uItemV700Size	= 0;		/* アイテム情報(V700追加情報)のサイズ */

	/* 引数確認 */
	if( !pHandle || !file || !pAlarmData ){
		nRet = -1;
		goto EXIT;
	}
	/* ファイルポインタを先頭にする */
	if( fseek( file, 0, SEEK_SET ) != 0 ){
		nRet = -4;
		goto EXIT;
	}	
#ifdef SH_4
	/* ヘッダ部を読み出す(言語数のところまで)V5と同じ */
	if( get_PANEL_ALARM_V5_1( ( void* )pAlarmData->pAlarm, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_V5_1( ( void* )pAlarmData->pAlarm );
#endif /* CPU_BIGEND */

	if( fseek( file, sizeof(long), SEEK_CUR ) != 0  ){
		nRet = -4;
		goto EXIT;
	}

	/* ヘッダ部を読み出す(言語数以降)V5と同じ */
	if( get_PANEL_ALARM_V5_2( ( void* )pAlarmData->pAlarm, file, pAlarmData->pAlarm->lItemNum, pAlarmData->pAlarm->lang ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_V5_2( ( void* )pAlarmData->pAlarm );
#endif /* CPU_BIGEND */

#else /* SH_4 */
	/* ヘッダ部を読み出す(言語数のところまで) */
	if( fread( &pAlarmData->pAlarm->wVersion, sizeof( pAlarmData->pAlarm->wVersion ) + 8, 1, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}

	/// todo 1. lIconFileOffset分読飛ばす（RUNでは未使用）
	if( fseek( file, sizeof( long ), SEEK_CUR ) != 0  ){
		nRet = -4;
		goto EXIT;
	}

	/* フォント情報読出し(可変長) */
	if( fread( &pAlarmData->pAlarm->pFont, sizeof( PANEL_FONT ), pAlarmData->pAlarm->lang, file ) != ( unsigned int )pAlarmData->pAlarm->lang ){
		nRet = -4;
		goto EXIT;
	}	
	
	/* アラーム毎INDEX情報(可変長) */
	if( fread( &pAlarmData->pAlarm->lIndex, sizeof( long ), pAlarmData->pAlarm->lItemNum, file ) != ( unsigned int )pAlarmData->pAlarm->lItemNum ){
		nRet = -4;
		goto EXIT;
	}
#endif

#ifndef _UNICODE
	TCHAR szBuffer2[256+1];
	for( i = 0; i < pAlarmData->pAlarm->lang; i++ ){
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, ( WCHAR* )pAlarmData->pAlarm->pFont[i].szFontName, -1, szBuffer2, sizeof( szBuffer2 ), NULL, NULL );
		_tcscpy( pAlarmData->pAlarm->pFont[i].szFontName, szBuffer2 );
	}
#endif

	/* アラーム設定データが設定されていれば、それを読み出す */
	if( pAlarmData->pAlarm->lItemNum > 0 ){
		/* 既存設定部アロケート */
		uItemSize = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN );
		pAlarmData->pItem = ( PPANEL_ALARM_ITEM_RUN )calloc( 1, uItemSize );
		if( pAlarmData->pItem == NULL ){
			nRet = -3;
			goto EXIT;
		}
		
		/* Ｖ５で追加された設定部アロケート */
		uItemV5Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V5 );
		pAlarmData->pItemV5 = ( PPANEL_ALARM_ITEM_RUN_V5 )calloc( 1, uItemV5Size );
		if( pAlarmData->pItemV5 == NULL ){
			nRet = -3;
			goto EXIT;
		}				

		/* V660で追加された設定部アロケート */
		uItemV660Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V660 );
		pAlarmData->pItemV660 = ( PPANEL_ALARM_ITEM_RUN_V660 )calloc( 1, uItemV660Size );
		if( pAlarmData->pItemV660 == NULL ){
			nRet = -3;
			goto EXIT;
		}				
		/* V700で追加された設定部アロケート */
		uItemV700Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V700 );
		pAlarmData->pItemV700 = ( PPANEL_ALARM_ITEM_RUN_V700 )calloc( 1, uItemV700Size );
		if( pAlarmData->pItemV700 == NULL ){
			nRet = -3;
			goto EXIT;
		}				

		/* アラーム設定データ数分をデータ取り出す */
		for( i = 0; i < pAlarmData->pAlarm->lItemNum; i++ ){
#ifdef SH_4
			if( get_PANEL_ALARM_ITEM_V5( ( void* )&FileData, file ) != 1 ){
#else
			if( fread( &FileData, sizeof( PANEL_ALARM_ITEM_FILE_V5 ), 1, file ) != 1 ){
#endif
				nRet = -4;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V5( ( void* )&FileData );
#endif /* CPU_BIGEND */

			//V660追加分読み込み
			memset(&FileDataV660, '\0', sizeof(PANEL_ALARM_ITEM_RUN_V660));
#ifdef SH_4
			if (get_PANEL_ALARM_ITEM_V660((void*)&FileDataV660, file) != 1)
			{
#else
			if (fread(&FileDataV660, sizeof(PANEL_ALARM_ITEM_RUN_V660 ), 1, file) != 1)
			{
#endif
				nRet = -5;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V660((void*)&FileDataV660);
#endif /* CPU_BIGEND */
			//V700追加分読み込み
			memset(&FileDataV700, '\0', sizeof(PANEL_ALARM_ITEM_RUN_V700));
#ifdef SH_4
			if (get_PANEL_ALARM_ITEM_V700((void*)&FileDataV700, file) != 1)
			{
#else
			if (fread(&FileDataV700, sizeof(PANEL_ALARM_ITEM_RUN_V700 ), 1, file) != 1)
			{
#endif
				nRet = -6;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V700((void*)&FileDataV700);
#endif /* CPU_BIGEND */

			/* アラーム文字列は不要 */
			for( j = 0; j < 16; j++ ){
				if( FileData.nStringCnt[j] > 0 ){
					if( fseek( file, FileData.nStringCnt[j], SEEK_CUR ) != 0  ){
						nRet = -4;
						goto EXIT;
					}
				}
			}

			/* V5データ項目以外の箇所を既存構造体にコピーしておく */
			memcpy( &pAlarmData->pItem[i], &FileData, ( sizeof( PANEL_ALARM_ITEM_FILE_V5 ) - sizeof( PANEL_ALARM_ITEM_RUN_V5 ) ) );
			/* V5データ項目を新規構造体にコピーする */
			memcpy( &pAlarmData->pItemV5[i], &FileData.nMode, sizeof( PANEL_ALARM_ITEM_RUN_V5 ) );
			/* V660データ項目を新規構造体にコピーする */
			memcpy(&pAlarmData->pItemV660[i], &FileDataV660, sizeof(PANEL_ALARM_ITEM_RUN_V660));
			/* V700データ項目を新規構造体にコピーする */
			memcpy(&pAlarmData->pItemV700[i], &FileDataV700, sizeof(PANEL_ALARM_ITEM_RUN_V700));
			/* todo 1. APT04-032不具合修正：モニタ保持領域を初期化する */
			memset( &pAlarmData->pItem[i].numrAlarm, 0, sizeof( NUM_NUM_RUN ) );

			/* アラーム設定データ初期化 */
			pAlarmData->pItem[i].ulOnCnt	= 0;
			pAlarmData->pItem[i].nConfirmed	= 0;
			pAlarmData->pItem[i].nDeleted	= 0;

#ifdef FILETIME_VERSTION
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( FILETIME ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( FILETIME ) );
#else
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( time_t ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( time_t ) );
#endif
			pAlarmData->pItem[i].nFirst = 1;

			/* 2003.06.02 NSV5 検知ﾊﾟﾀｰﾝで確認するため、最後のﾌﾗｸﾞをそれぞれ逆にｾｯﾄしておく */
			if( pAlarmData->pItemV5[i].nMode ==0 ){ pAlarmData->pItem[i].nLast = 0; }
			else								  { pAlarmData->pItem[i].nLast = 1; }
		}
	}

EXIT:

	if( nRet < 0 ){
		/// 異常が発生したので、アロケートした領域を開放しておくファイルCLOSEは、呼び出し元で行う
		if( pAlarmData->pItem ){
			free( pAlarmData->pItem );
			pAlarmData->pItem = NULL;
		}
		if( pAlarmData->pItemV5 ){
			free( pAlarmData->pItemV5 );
			pAlarmData->pItemV5 = NULL;
		}
		if (pAlarmData->pItemV660) {
			free(pAlarmData->pItemV660);
			pAlarmData->pItemV660 = NULL;
		}
		if (pAlarmData->pItemV700) {
			free(pAlarmData->pItemV700);
			pAlarmData->pItemV700 = NULL;
		}

		uItemSize	= 0;
		uItemV5Size = 0;
		uItemV660Size = 0;
		uItemV700Size = 0;
	}

	pAlarmData->uItemSize		= uItemSize;
	pAlarmData->uItemV5Size		= uItemV5Size;
	pAlarmData->uItemV660Size	= uItemV660Size;
	pAlarmData->uItemV700Size	= uItemV700Size;

	return nRet;
}

/**
 * アラームアイテム情報をロードする \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE* file \n
 *			I : ファイルポインタ \n
 * @param PPANEL_ALARM_LOAD pAlarmData \n
 *			O : アラームアイテム情報 \n
 * @param WORD wRingFiles \n
 *			I : リング有無 \n
 * @param int* nRecordSize \n
 *			I : アラーム履歴格納エリアの最大サイズ
 * @todo 1. [NSV7] 2007.04.11 : Ver7以降ヘッダ部にlIconFileOffset変数追加されたため、SEEKして飛ばす処理追加。
 * 
 */
int LoadAlarmItemV5( void* pHandle, FILE* file, PPANEL_ALARM_LOAD pAlarmData )
{
	u_int32						uItemSize	= 0;		/* アイテム情報のサイズ */
 	u_int32						uItemV5Size	= 0;		/* アイテム情報(V5追加情報)のサイズ */
	int							nRet		= 1;	
	PANEL_ALARM_ITEM_FILE_V5	FileData	= { 0 };
	int							i,j;

	/* 引数確認 */
	if( !pHandle || !file || !pAlarmData ){
		nRet = -1;
		goto EXIT;
	}
	/* ファイルポインタを先頭にする */
	if( fseek( file, 0, SEEK_SET ) != 0 ){
		nRet = -4;
		goto EXIT;
	}	
#ifdef SH_4
	/* ヘッダ部を読み出す(言語数のところまで) */
	if( get_PANEL_ALARM_V5_1( ( void* )pAlarmData->pAlarm, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_V5_1( ( void* )pAlarmData->pAlarm );
#endif /* CPU_BIGEND */

	/* ヘッダ部を読み出す(言語数以降) */
	if( get_PANEL_ALARM_V5_2( ( void* )pAlarmData->pAlarm, file, pAlarmData->pAlarm->lItemNum, pAlarmData->pAlarm->lang ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM_V5_2( ( void* )pAlarmData->pAlarm );
#endif /* CPU_BIGEND */

#else /* SH_4 */
	/* ヘッダ部を読み出す(言語数のところまで) */
	if( fread( &pAlarmData->pAlarm->wVersion, sizeof( pAlarmData->pAlarm->wVersion ) + 8, 1, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}

	/* フォント情報読出し(可変長) */
	if( fread( &pAlarmData->pAlarm->pFont, sizeof( PANEL_FONT ), pAlarmData->pAlarm->lang, file ) != ( unsigned int )pAlarmData->pAlarm->lang ){
		nRet = -4;
		goto EXIT;
	}	
	
	/* アラーム毎INDEX情報(可変長) */
	if( fread( &pAlarmData->pAlarm->lIndex, sizeof( long ), pAlarmData->pAlarm->lItemNum, file ) != ( unsigned int )pAlarmData->pAlarm->lItemNum ){
		nRet = -4;
		goto EXIT;
	}
#endif

#ifndef _UNICODE
	TCHAR szBuffer2[256+1];
	for( i = 0; i < pAlarmData->pAlarm->lang; i++ ){
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, ( WCHAR* )pAlarmData->pAlarm->pFont[i].szFontName, -1, szBuffer2, sizeof( szBuffer2 ), NULL, NULL );
		_tcscpy( pAlarmData->pAlarm->pFont[i].szFontName, szBuffer2 );
	}
#endif

	/* アラーム設定データが設定されていれば、それを読み出す */
	if( pAlarmData->pAlarm->lItemNum > 0 ){
		/* 既存設定部アロケート */
		uItemSize = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN );
		pAlarmData->pItem = ( PPANEL_ALARM_ITEM_RUN )calloc( 1, uItemSize );
		if( pAlarmData->pItem == NULL ){
			nRet = -3;
			goto EXIT;
		}
		
		/* Ｖ５で追加された設定部アロケート */
		uItemV5Size = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN_V5 );
		pAlarmData->pItemV5 = ( PPANEL_ALARM_ITEM_RUN_V5 )calloc( 1, uItemV5Size );
		if( pAlarmData->pItemV5 == NULL ){
			nRet = -3;
			goto EXIT;
		}				

		/* アラーム設定データ数分をデータ取り出す */
		for( i = 0; i < pAlarmData->pAlarm->lItemNum; i++ ){
#ifdef SH_4
			if( get_PANEL_ALARM_ITEM_V5( ( void* )&FileData, file ) != 1 ){
#else
			if( fread( &FileData, sizeof( PANEL_ALARM_ITEM_FILE_V5 ), 1, file ) != 1 ){
#endif
				nRet = -4;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM_V5( ( void* )&FileData );
#endif /* CPU_BIGEND */

			/* アラーム文字列は不要 */
			for( j = 0; j < 16; j++ ){
				if( FileData.nStringCnt[j] > 0 ){
					if( fseek( file, FileData.nStringCnt[j], SEEK_CUR ) != 0  ){
						nRet = -4;
						goto EXIT;
					}
				}
			}
			/* V5データ項目以外の箇所を既存構造体にコピーしておく */
			memcpy( &pAlarmData->pItem[i], &FileData, ( sizeof( PANEL_ALARM_ITEM_FILE_V5 ) - sizeof( PANEL_ALARM_ITEM_RUN_V5 ) ) );
			/* V5データ項目を新規構造体にコピーする */
			memcpy( &pAlarmData->pItemV5[i], &FileData.nMode, sizeof( PANEL_ALARM_ITEM_RUN_V5 ) );
			/* todo 1. APT04-032不具合修正：モニタ保持領域を初期化する */
			memset( &pAlarmData->pItem[i].numrAlarm, 0, sizeof( NUM_NUM_RUN ) );
			
			/* アラーム設定データ初期化 */
			pAlarmData->pItem[i].ulOnCnt	= 0;
			pAlarmData->pItem[i].nConfirmed	= 0;
			pAlarmData->pItem[i].nDeleted	= 0;

#ifdef FILETIME_VERSTION
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( FILETIME ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( FILETIME ) );
#else
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( time_t ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( time_t ) );
#endif
			pAlarmData->pItem[i].nFirst = 1;

			/* 2003.06.02 NSV5 検知ﾊﾟﾀｰﾝで確認するため、最後のﾌﾗｸﾞをそれぞれ逆にｾｯﾄしておく */
			if( pAlarmData->pItemV5[i].nMode ==0 ){ pAlarmData->pItem[i].nLast = 0; }
			else								  { pAlarmData->pItem[i].nLast = 1; }
		}
	}

EXIT:

	if( nRet < 0 ){
		/// 異常が発生したので、アロケートした領域を開放しておくファイルCLOSEは、呼び出し元で行う
		if( pAlarmData->pItem ){
			free( pAlarmData->pItem );
			pAlarmData->pItem = NULL;
		}
		if( pAlarmData->pItemV5 ){
			free( pAlarmData->pItemV5 );
			pAlarmData->pItemV5 = NULL;
		}

		uItemSize	= 0;
		uItemV5Size = 0;
	}

	pAlarmData->uItemSize	= uItemSize;
	pAlarmData->uItemV5Size = uItemV5Size;

	return nRet;

}

/**
 * アラームアイテム情報をロードする \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE* file \n
 *			I : ファイルポインタ \n
 * @param PPANEL_ALARM_LOAD pAlarmData \n
 *			O : アラームアイテム情報 \n
 * @param WORD wRingFiles \n
 *			I : リング有無 \n
 * @param int* nRecordSize \n
 *			I : アラーム履歴格納エリアの最大サイズ
 * 
 */
int LoadAlarmItem( void* pHandle, FILE* file, PPANEL_ALARM_LOAD pAlarmData )
{
	u_int32						uItemSize	= 0;		/* アイテム情報のサイズ */
 	u_int32						uItemV5Size	= 0;		/* アイテム情報(V5追加情報)のサイズ */
	int							nRet	= 1;
	PANEL_ALARM_ITEM			aBuf	= { 0 };
	int							i,j;

	/* 引数確認 */
	if( !pHandle || !file || !pAlarmData ){
		nRet = -1;
		goto EXIT;
	}
	/* ファイルポインタを先頭にする */
	if( fseek( file, 0, SEEK_SET ) != 0 ){
		nRet = -4;
		goto EXIT;
	}	
#ifdef SH_4
	/* ヘッダ部を読み出す(言語数のところまで) */
	if( get_PANEL_ALARM( ( void* )pAlarmData->pAlarm, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_ALARM( ( void* )pAlarmData->pAlarm );
#endif /* CPU_BIGEND */	

#else /* SH_4 */
	/* ヘッダ部を読み出す(言語数のところまで) */
	if( fread( &pAlarmData->pAlarm->wVersion, sizeof( PANEL_ALARM ), 1, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}	
#endif

#ifndef _UNICODE
	TCHAR szBuffer2[256+1];
	for( i = 0; i < pAlarmData->pAlarm->lang; i++ ){
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, ( WCHAR* )pAlarmData->pAlarm->pFont[i].szFontName, -1, szBuffer2, sizeof( szBuffer2 ), NULL, NULL );
		_tcscpy( pAlarmData->pAlarm->pFont[i].szFontName, szBuffer2 );
	}
#endif

	/// アラーム設定データが設定されていれば、それを読み出す
	if( pAlarmData->pAlarm->lItemNum > 0 ){
		/// 既存設定部アロケート
		uItemSize = pAlarmData->pAlarm->lItemNum * sizeof( PANEL_ALARM_ITEM_RUN );			
		pAlarmData->pItem = ( PPANEL_ALARM_ITEM_RUN )calloc( 1, uItemSize );
		if( pAlarmData->pItem == NULL ){
			nRet = -3;
			goto EXIT;
		}					

		/// アラーム設定データ数分をデータ取り出す
		for( i = 0; i < pAlarmData->pAlarm->lItemNum; i++ ){
#ifdef SH_4
			if( get_PANEL_ALARM_ITEM( ( void* )&aBuf, file ) != 1 ){
#else
			if( fread( &FileData, sizeof( PANEL_ALARM_ITEM ), 1, file ) != 1 ){
#endif
				nRet = -4;
				goto EXIT;
			}
#ifdef CPU_BIGEND
			chg_PANEL_ALARM_ITEM( ( void* )&aBuf );
#endif /* CPU_BIGEND */			
			/// アラーム設定データ初期化
#ifdef FILETIME_VERSTION
			memcpy( &pAlarmData->pItem[i], &aBuf, sizeof( PANEL_ALARM_ITEM_RUN ) - sizeof( NUM_NUM_RUN ) - ( sizeof( NUM_NUM ) * 3 ) - sizeof( short ) * 2 - sizeof( FILETIME ) * 3 );
#else
			memcpy( &pAlarmData->pItem[i], &aBuf, sizeof( PANEL_ALARM_ITEM_RUN ) - sizeof( NUM_NUM_RUN ) - ( sizeof( NUM_NUM ) * 3 ) - sizeof( short ) * 2 - sizeof( time_t ) * 3 );
#endif
// 2001-05-29	End
			pAlarmData->pItem[i].ulOnCnt		= 0;
			pAlarmData->pItem[i].nConfirmed		= 0;
			pAlarmData->pItem[i].nDeleted		= 0;
#ifdef FILETIME_VERSTION
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( FILETIME ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( FILETIME ) );
#else
			memset( &pAlarmData->pItem[i].fTimeOn,  0, sizeof( time_t ) );
			memset( &pAlarmData->pItem[i].fTimeOff, 0, sizeof( time_t ) );
#endif		
			pAlarmData->pItem[i].nFirst	= 1;
			pAlarmData->pItem[i].nLast	= 0;
		}
	}

EXIT:

	if( nRet < 0 ){
		/// 異常が発生したので、アロケートした領域を開放しておくファイルCLOSEは、呼び出し元で行う
		if( pAlarmData->pItem ){
			free( pAlarmData->pItem );
			pAlarmData->pItem = NULL;
		}
		
		uItemSize	= 0;
	}

	pAlarmData->uItemSize	= uItemSize;

	return nRet;

}

/**
 * アラーム設定ファイルをロードする \n
 * アラーム情報、アイテム情報を読み出し、アラームで使用するデータサイズを計算する \n
 * ※アイコン情報はロードしない \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param PPANEL_ALARM_DATA \n
 *			O : アラーム情報 \n
 * @return int \n
 *			結果 \n
 *				1 : 読み込み正常終了 \n
 *				0 : 登録無し \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 新規作成
 * @todo 2. 2007.04.11 [NSV700]Ver7読出し用処理追加
 * @todo 3. 2007.12.20 [NSV710]日本電産ｷｮｰﾘ対応
 *
 */
int LoadAlarmData( void* pHandle, FILE* file, PPANEL_ALARM_LOAD pAlarmData, WORD wRingFiles, int* nRecordSize )
{
	WORD 				wVersion 	= 0;		/* バージョン */
	u_int32				uAlarmSize	= 0;		/* アラーム情報サイズ */
	u_int32				uItemSize	= 0;		/* アイテム情報のサイズ */
	u_int32				uItemV5Size	= 0;		/* アイテム情報(V5追加情報)サイズ */
	u_int32				uDataSize[2]= { 0 };	/* データサイズ(0:alarm, 1:event) */
	u_int32				uIconSize	= 0;		/* アイコン情報サイズ */
	WCHAR 				szFileName[FILE_NAME_MAX+1];
	WORD 				wCheck 		= 0x0001;
	int					nRet		= 1;		/* 戻り値 */
	int					i,j,k;
	
	/* 引数チェック */
	if( !pHandle || !file || !pAlarmData ){
		nRet = -4;
		goto EXIT;
	}

	/* アラーム情報確保 */
	uAlarmSize = sizeof( PANEL_ALARM_RUN );
	pAlarmData->pAlarm = ( PPANEL_ALARM_RUN )calloc( 1, uAlarmSize );
	if( !pAlarmData->pAlarm ){
		nRet = -3;
		goto EXIT;
	}

	/* バージョン確認 */
	if( fread( &wVersion, sizeof( WORD ), 1, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}

#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wVersion );
#endif /* CPU_BIGEND */

	/* バージョン毎に読み出し処理を分岐 */
	// todo 2. 2007.4.11 Ver7以降の読出し処理追加
	// todo 3. 2007.12.20 [NSV710]
	if( wVersion >= ALARM_VERSION_710 ){			// 0x710 以降
		nRet = LoadAlarmItemV710(pHandle, file, pAlarmData);
	}
	else if( wVersion >= ALARM_VERSION_700 && wVersion < ALARM_VERSION_710 ){	// 0x700 以降
		nRet = LoadAlarmItemV700(pHandle, file, pAlarmData);
	}
	else if( wVersion >= ALARM_VERSION_5 && wVersion < ALARM_VERSION_700){	// 0x500 - 0x660 
		nRet = LoadAlarmItemV5( pHandle, file, pAlarmData );
	}
	else {
		nRet = LoadAlarmItem( pHandle, file, pAlarmData );
	}

	if( nRet <= 0 ){
		goto EXIT;
	}

	/* データ数、位置初期化 */
	pAlarmData->pAlarm->nHeadAlarm[0]	= -1;
	pAlarmData->pAlarm->nMaxAlarm[0]	= 0;
	pAlarmData->pAlarm->nHeadAlarm[1]	= -1;
	pAlarmData->pAlarm->nMaxAlarm[1]	= 0;

	/* リング有無セット */
	if( wRingFiles ){
		pAlarmData->pAlarm->wFlag |= ALARM_RING;
	}

	/* アラームデータ保持サイズ設定 */
	pAlarmData->pAlarm->nMaxAlarm[0]	= nRecordSize[0];
	if( pAlarmData->pAlarm->nMaxAlarm[0] > 0 ){
		uDataSize[0] = pAlarmData->pAlarm->nMaxAlarm[0] * sizeof( PANEL_ALARM_DATA );
	}

	/* イベントデータ保持サイズ設定 */
	pAlarmData->pAlarm->nMaxAlarm[1]	= nRecordSize[1];
	if( pAlarmData->pAlarm->nMaxAlarm[1] > 0 ){
		uDataSize[1] = pAlarmData->pAlarm->nMaxAlarm[1] * sizeof( PANEL_ALARM_DATA );
	}

	/* グループ情報 */
	int nGroup,nOption;
	if( fread( &nGroup, sizeof( int ), 1, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( ( long* )&nGroup );
#endif /* CPU_BIGEND */
	fseek( file, ALARM_GROUP_NAMELEN * sizeof( WCHAR ) * nGroup, SEEK_CUR );

	/* 拡張情報 */
	if( fread( &nOption, sizeof( int ), 1, file ) != 1 ){
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( ( long* )&nOption );
#endif /* CPU_BIGEND */

	if( nOption > 0 ){
		if( nOption > 3 ){
			nOption = 3;
		}
#ifdef SH_4
		char *pData_dmy;
		pData_dmy = ( char* )malloc( SZ_ADDRESS_NUM * nOption );
		if( fread( pData_dmy, SZ_ADDRESS_NUM * nOption, 1, file ) != 1 ){
			nRet = -4;
			goto EXIT;
		}
		for( short i = 0 ; i < nOption; i++ ){
			cpy_ADDRESS_NUM( &pAlarmData->pAlarm->addrOpt[i], ( void* )&pData_dmy[ ( i * SZ_ADDRESS_NUM ) ] );
			IPSSChgEndianAdr( ( ADDRESS_NUM* )&pAlarmData->pAlarm->addrOpt[i] );
		}
		free( pData_dmy );
#else
		if( fread( pAlarmData->pAlarm->addrOpt, sizeof( ADDRESS_NUM ) * nOption,1,file ) != 1 ){
			nRet = -4;
			goto EXIT;
		}
#endif /* SH_4 */
	}
#ifdef SH_4
	fread( &pAlarmData->pAlarm->addressSaveCtrl, SZ_ADDRESS_NUM, 1, file );
#else
	fread( &pAlarmData->pAlarm->addressSaveCtrl, sizeof( ADDRESS_NUM ), 1, file );
#endif
#ifdef CPU_BIGEND
	IPSSChgEndianAdr( ( ADDRESS_NUM* )&pAlarmData->pAlarm->addressSaveCtrl );
#endif /* CPU_BIGEND */

	/* Ver6 形状指定改善編(アラーム・イベントサマリ/履歴部品のアイコンのユーザ編集) 2004.05.11 Start */
	if( IPSSGetVersionInfo( pHandle ) >= 0x600 ){
		uIconSize = sizeof( ALM_ICON_INFO );
		pAlarmData->pIconInfo = ( PALM_ICON_INFO )malloc( uIconSize );
		if( pAlarmData->pIconInfo == NULL ){
			nRet = -3;
			goto EXIT;
		}
		memset( pAlarmData->pIconInfo, 0, sizeof( ALM_ICON_INFO ) );

		if( ( fread( &pAlarmData->pIconInfo->wIconStatus, sizeof( WORD ), 1, file ) ) != 1 ){
			nRet = -4;
			goto EXIT;
		}
#ifdef CPU_BIGEND
	IPSSChgEndian16( ( short* )&pAlarmData->pIconInfo->wIconStatus );
#endif /* CPU_BIGEND */		
		for( i = 0; i < ALARM_ICON_NUM; i++ ){
			memset( pAlarmData->pIconInfo->szIconFileName[i], 0, ( FILE_NAME_MAX + 1 ) * ( sizeof( TCHAR ) ) );
			if( pAlarmData->pIconInfo->wIconStatus & wCheck ){
				memset( szFileName, 0, sizeof( WCHAR ) * ( FILE_NAME_MAX + 1 ) );
				if( fread( szFileName, sizeof( WCHAR ) * FILE_NAME_MAX, 1, file ) != 1 ){
					nRet = -4;
					goto EXIT;
				}
#ifdef CPU_BIGEND
				for( j = 0 ; j < FILE_NAME_MAX ; j++ ){
					IPSSChgEndian16( ( short* )&szFileName[j] );
				}
#endif /* CPU_BIGEND */
#ifdef _UNICODE
				_tcscpy( pAlarmData->pIconInfo->szIconFileName[i],szFileName);
#else
				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szFileName, -1, szBuf, sizeof( szBuf ), NULL, NULL );
				_tcscpy( pAlarmData->pIconInfo->szIconFileName[i],szBuf);
#endif
			}
			wCheck = wCheck << 1;
		}		
	}
	/* Ver6 形状指定改善編(アラーム・イベントサマリ/履歴部品のアイコンのユーザ編集) 2004.05.11 End */
	
	pAlarmData->uAlarmSize		= uAlarmSize;
	pAlarmData->uDataSize[0]	= uDataSize[0];
	pAlarmData->uDataSize[1]	= uDataSize[1];
	pAlarmData->uIconSize		= uIconSize;
	
	return nRet;

EXIT:

	/* エラー発生時は本関数内で確保した領域を解放する */
	FreeAlarmData( pHandle, pAlarmData );
	
	return nRet;

}

/**
 * データログ設定ファイルをロードし、データログ情報をデータモジュールに格納する \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param int*	nRetCode \n
 *			O : レスポンスコード \n
 *				0 : データモジュール正常に作成 \n
 *				1 : データモジュールと正常にリンク \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @return PPANEL_DLOG_RUN \n
 *				NULL：作成失敗 \n
 *				!NULL：作成成功 \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 呼び出し元により処理を分岐させる\n
 * @todo 2. 2007.03.05 [NSV651] 共有ﾒﾓﾘをVRAMからﾃﾞｰﾀﾓｼﾞｭｰﾙに変更（CF定期保存時ﾃﾞｯﾄﾞﾛｯｸ一次対策）
 * @todo 3. 2007.12.20 [NSV710]日本電産ｷｮｰﾘ対応
 *
 */
PPANEL_ALARM_RUN LoadData2Alarm( void* pHandle, FILE* file, int* nRetCode, WORD wRingFiles, int* nRecordSize )
{
	error_code					ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*						pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com						pmod_dloghead	= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16						attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16						type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char*						pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	process_id					id;
	u_int16						prior,age,group,user;
	int32						sched;

	PPANEL_SHARE_DATA 			pShareData 		= NULL;							// ﾃﾞｰﾀﾓｼﾞｭｰﾙ
	PPANEL_RUN_GLOBAL			pprgGlobal		= NULL;							// ｸﾞﾛｰﾊﾞﾙ情報
	PANEL_ALARM_LOAD			alarmdata		= { 0 };						// ｱﾗｰﾑﾌｧｲﾙ情報
	PPANEL_ALARM_RUN			pAlarm			= NULL;							// ｱﾗｰﾑ情報
	PPANEL_ALARM_ITEM_RUN		pItem			= NULL;							// ｱﾗｰﾑｱｲﾃﾑ情報
	PPANEL_ALARM_ITEM_RUN_V5	pItemV5			= NULL;							// ｱﾗｰﾑｱｲﾃﾑ情報(V5以降専用)
	PPANEL_ALARM_ITEM_RUN_V660	pItemV660		= NULL;							// ｱﾗｰﾑｱｲﾃﾑ情報(V660以降専用)
	PPANEL_ALARM_ITEM_RUN_V700	pItemV700		= NULL;							// ｱﾗｰﾑｱｲﾃﾑ情報(V700以降専用)
	/*todo 3. 2007.12.20 [NSV710]*/
	PPANEL_ALARM_ITEM_RUN_V710	pItemV710		= NULL;							// ｱﾗｰﾑｱｲﾃﾑ情報(V710以降専用)
	PPANEL_ALARM_DATA 			pData[2] 		= { 0 };						// ｱﾗｰﾑﾃﾞｰﾀ
	PALM_ICON_INFO 				pIconInfo 		= NULL;							// ｱｲｺﾝ情報
	int							nRet			= 0;							// 処理結果
	u_int32						uTotalSize		= 0;							// VRAM使用ｻｲｽﾞ
	int 						i 				= 0;							// ｶｳﾝﾀ
#ifdef NB_V1
	char*						pmname2		= "";		// ｱﾗｰﾑ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	int 						*ptr			= NULL;
#endif

	/* パラメータチェック */
	if (!nRetCode){
		goto EXIT_END;
	}
	if (!pHandle || !file || !nRecordSize) {
		*nRetCode = -4;
		goto EXIT;
	}

	/* ファイルから情報読み出し */
	nRet = LoadAlarmData( pHandle, file, &alarmdata, wRingFiles, nRecordSize );
	if( nRet != 1 ){
		*nRetCode = nRet;
		goto EXIT;
	}

	/* グローバル情報取得 */
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();

	/* データモジュール取得 */
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	/* データモジュールとリンク済み */
	if( pShareData ){
		;
	/* データモジュールとリンクしてない場合、リンクする */
	}else{
		ec = _os_link( &pmname, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}
		pShareData = ( PPANEL_SHARE_DATA )pmod_exec;
		/* データモジュールのポインタをセット */
		pprgGlobal->setShareData( pShareData );
	}

	pShareData->pAlarm = NULL;

	/// VRAM使用状況
	///											--- ＶＲＡＭ部（共有）
	/// PANEL_ALARM_RUN			pAlarm			 ↑ ヘッダ情報(実領域)
	/// PANEL_ALARM_ITEM_RUN	Item			 ↑	ITEM情報(実領域)
	/// PANEL_ALARM_ITEM_RUN_V5 ItemR			 	ITEM情報V5以降専用(実領域)
	/// PANEL_ALARM_DATA		pData[0]			アラームデータ(実領域)
	/// PANEL_ALARM_DATA		pData[1]		 ↓	イベントデータ(実領域)
	/// ALM_ICON_INFO			pIconInfo		 ↓ アイコン情報(実領域)
	///											---

	/* 必要VRAMサイズ計算 */
	uTotalSize = alarmdata.uAlarmSize		+	/* アラーム情報サイズ */
				alarmdata.uItemSize			+	/* アイテム情報のサイズ */
		 		alarmdata.uItemV5Size		+	/* アイテム情報(V5追加情報)サイズ */
		 		alarmdata.uItemV660Size		+	/* アイテム情報(V660追加情報)サイズ */
		 		alarmdata.uItemV700Size		+	/* アイテム情報(V700追加情報)サイズ */
				/*todo 3. 2007.12.20 [NSV710]*/
		 		alarmdata.uItemV710Size		+	/* アイテム情報(V710追加情報)サイズ */
				alarmdata.uDataSize[0]		+	/* データサイズ(alarm) */
				alarmdata.uDataSize[1]		+	/* データサイズ(event) */
				alarmdata.uIconSize			+	/* アイコンサイズ */
				8 * sizeof(int);				//[NSV3 Porting]: increased size to store address

#ifdef DATA_MOD_ALARM
 	/// todo 2.  2007.03.05 [NSV651] 共有ﾒﾓﾘをVRAMからﾃﾞｰﾀﾓｼﾞｭｰﾙに変更（CF定期保存時ﾃﾞｯﾄﾞﾛｯｸ一次対策）
#ifdef NB_V1
	pmname2			= "AlarmDataMod";		// ｱﾗｰﾑ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
#else
	char*						pmname2			= "AlarmDataMod";		// ｱﾗｰﾑ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
#endif

	DMMakeDatModAlm( pShareData, uTotalSize, pmname2 );
	ec = _os_link( &pmname2, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}
	pAlarm = ( PPANEL_ALARM_RUN )pmod_exec;
	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}
#else
	/* VRAM領域確保 */
	ec = _os_srqmem( &uTotalSize, ( void** )&pAlarm, LOG_MEM_COLOR );
	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}

	/* VRAM部のアクセス権限を与える */
	ec = _os_id( &id, &prior, &age, &sched, &group, &user );
	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}
	ec = _os_permit( ( void* )pAlarm, uTotalSize, ( u_int32 )( MP_OWNER_READ | MP_OWNER_WRITE ), id );
	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}
#endif /// DATA_MOD_ALARM

	/* 初期化 */
	memset( pAlarm, 0, uTotalSize );

	/* VRAM領域サイズをセットしておく */
	pShareData->lVramSize[SHARE_TYPE_ALARM] = uTotalSize;

	/* 読み出したデータログ情報をコピー */
	memcpy( pAlarm, alarmdata.pAlarm, alarmdata.uAlarmSize );

	/* アイテム情報＆アイテム情報(V5以降追加情報)の格納位置をセット */
	pItem		= ( PPANEL_ALARM_ITEM_RUN )		seek_mem(pAlarm, alarmdata.uAlarmSize);
	pItemV5		= ( PPANEL_ALARM_ITEM_RUN_V5 )	seek_mem(pAlarm, (alarmdata.uAlarmSize + alarmdata.uItemSize));
	pItemV660	= ( PPANEL_ALARM_ITEM_RUN_V660 )seek_mem(pAlarm, (alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size));
	pItemV700	= ( PPANEL_ALARM_ITEM_RUN_V700 )seek_mem(pAlarm, (alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size));
	/*todo 3. 2007.12.20 [NSV710]*/
	pItemV710	= ( PPANEL_ALARM_ITEM_RUN_V710 )seek_mem(pAlarm, (alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size));
	pData[0]	= ( PPANEL_ALARM_DATA )			seek_mem(pAlarm, (alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size + alarmdata.uItemV710Size));
	pData[1]	= ( PPANEL_ALARM_DATA )			seek_mem(pAlarm, (alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size + alarmdata.uItemV710Size + alarmdata.uDataSize[0]));
	pIconInfo	= ( PALM_ICON_INFO )			seek_mem(pAlarm, (alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size + alarmdata.uItemV710Size + alarmdata.uDataSize[0] + alarmdata.uDataSize[1]));

	///[NSV3 Porting]: to store size in shared memory
#ifdef NB_V1
	ptr	= ( int* ) seek_mem(pAlarm, uTotalSize - sizeof(int));
#else
	int *ptr	= ( int* ) seek_mem(pAlarm, uTotalSize - sizeof(int));
#endif
	*ptr		= alarmdata.uAlarmSize;

	ptr			= ( int* ) seek_mem(pAlarm, uTotalSize - (2 * sizeof(int)));
	*ptr		= alarmdata.uAlarmSize + alarmdata.uItemSize;

	ptr			= ( int* ) seek_mem(pAlarm, uTotalSize - (3 * sizeof(int)));
	*ptr		= alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size;

	ptr			= ( int* ) seek_mem(pAlarm, uTotalSize - (4 * sizeof(int)));
	*ptr		= alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size;

	ptr			= ( int* ) seek_mem(pAlarm, uTotalSize - (5 * sizeof(int)));
	*ptr		= alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size;

	ptr			= ( int* ) seek_mem(pAlarm, uTotalSize - (6 * sizeof(int)));
	*ptr		= alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size + alarmdata.uItemV710Size;

	ptr			= ( int* ) seek_mem(pAlarm, uTotalSize - (7 * sizeof(int)));
	*ptr		= alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size + alarmdata.uItemV710Size + alarmdata.uDataSize[0];

	ptr			= ( int* ) seek_mem(pAlarm, uTotalSize - (8 * sizeof(int)));
	*ptr		= alarmdata.uAlarmSize + alarmdata.uItemSize + alarmdata.uItemV5Size + alarmdata.uItemV660Size + alarmdata.uItemV700Size + alarmdata.uItemV710Size + alarmdata.uDataSize[0] + alarmdata.uDataSize[1];




	/* アイテム情報をコピー */
	for( i = 0; i < pAlarm->lItemNum; i++ ){	
		if( alarmdata.pItem ){
			memcpy( &pItem[i], &alarmdata.pItem[i], sizeof( PANEL_ALARM_ITEM_RUN ) );
		}
		if( alarmdata.pItemV5 ){
			memcpy( &pItemV5[i], &alarmdata.pItemV5[i], sizeof( PANEL_ALARM_ITEM_RUN_V5 ) );
		}
		if( alarmdata.pItemV660 ){
			memcpy( &pItemV660[i], &alarmdata.pItemV660[i], sizeof( PANEL_ALARM_ITEM_RUN_V660 ) );
		}
		if( alarmdata.pItemV700 ){
			memcpy( &pItemV700[i], &alarmdata.pItemV700[i], sizeof( PANEL_ALARM_ITEM_RUN_V700 ) );
		}
		/*todo 3. 2007.12.20 [NSV710]*/
		if( alarmdata.pItemV710 ){
			memcpy( &pItemV710[i], &alarmdata.pItemV710[i], sizeof( PANEL_ALARM_ITEM_RUN_V710 ) );
		}
	}
	/* アイコン情報をコピー */
	if( alarmdata.pIconInfo ){
		memcpy( pIconInfo, alarmdata.pIconInfo, alarmdata.uIconSize );
	}

	/* アドレス位置更新 */
	pShareData->pAlarm	= pAlarm;	
	pAlarm->pItem		= pItem;
	pAlarm->pItemV5		= pItemV5;
	pAlarm->pItemV660	= pItemV660;
	pAlarm->pItemV700	= pItemV700;
	/*todo 3. 2007.12.20 [NSV710]*/
	pAlarm->pItemV710	= pItemV710;
	pAlarm->pData[0]	= pData[0];
	pAlarm->pData[1]	= pData[1];
	pAlarm->pIconInfo	= pIconInfo;

	/* データモジュールを新規に作成した */
	*nRetCode = 0;
	FreeAlarmData( pHandle, &alarmdata );

	return pAlarm;

EXIT:
	
	FreeAlarmData( pHandle, &alarmdata );
	/* アラーム設定ファイル無しの場合(*nRetCode=0)は、データモジュールは削除しない */
	if( *nRetCode < 0 ){
		DMTermDatMod( pHandle );
	}
EXIT_END:
	return NULL;

}

/**
 * データモジュール内のデータログ情報を取得する \n
 * この関数はTrendの起動と同期を取るので、起動時以外は呼ばないようにしてください。
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param int*	nRetCode \n
 *			O : レスポンスコード \n
 *				0 : データモジュール正常に作成 \n
 *				1 : データモジュールと正常にリンク \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @return PPANEL_DLOG_RUN \n
 *				NULL：作成失敗 \n
 *				!NULL：作成成功 \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 呼び出し元により処理を分岐させる\n
 * @todo 2. 2007.03.05 [NSV651] 共有ﾒﾓﾘをVRAMからﾃﾞｰﾀﾓｼﾞｭｰﾙに変更（CF定期保存時ﾃﾞｯﾄﾞﾛｯｸ一次対策）
 * @todo 3. 2012.02.14 [APT11-043] 画面切換高速化フラグがTrendProcにて設定されたことを確認してから処理を抜ける
 *
 */
PPANEL_ALARM_RUN LinkData2Alarm( void* pHandle, FILE* file, int* nRetCode, WORD wRingFiles, int* nRecordSize )
{
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_dloghead	= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
//	process_id			id;												//[NSV3 Porting]
	u_int16				prior,age,group,user;
	int32				sched;

	PPANEL_SHARE_DATA 	pShareData 		= NULL;							// ﾃﾞｰﾀﾓｼﾞｭｰﾙ
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;							// ｸﾞﾛｰﾊﾞﾙ情報
	PPANEL_ALARM_RUN 	pAlarm 			= NULL;							// ｱﾗｰﾑ情報
	char 				memname[PATH_MAX+1];							//[NSV3 Porting]
	void 				*addr			= NULL;							//[NSV3 Porting]
	struct stat stat;
#ifdef NB_V1
	char*				pmname2			= "";		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	int 				*ptr				= NULL;
#endif

	/* パラメータチェック */
	if( !pHandle || !file || !nRetCode || !nRecordSize ){
		*nRetCode = -4;
		goto EXIT;
	}

	/* グローバル情報取得 */
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();

	/* データモジュール取得 */
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	/* データモジュールとリンク済み */
	if( pShareData ){
		;
	/* データモジュールとリンクしてない場合、リンクする */
	}else{
		ec = _os_link( &pmname, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}
		pShareData = ( PPANEL_SHARE_DATA )pmod_exec;
		/* データモジュールのポインタをセット */
		pprgGlobal->setShareData( pShareData );
	}

	/* タスク側が未初期化の場合、ここで同期をとる */
	for( int count = 0;; count++ )
	{
		// todo 3. TrendProcが高速化モードをSystem.iniから読み出す前にRUNが設定を見に行くことがあるので、
		// 画面切換の高速化モードが設定されていることを条件に追加
		if( ( pShareData->nInActive ) && ( pShareData->nScreenMode != SCREEN_CHANGE_NONE ) )
		{	/* 少なくとも終了状態ではない */
			if(	pShareData->nInActive == (int)DLOG_ACTIVE_WAIT_RUN )
			{	/* RUNの同期処理を待っている場合 */
				/* 待ち状態を解除しTrendProcを初期化 */
				pShareData->nInActive=(int)DLOG_ACTIVE_INIT;
			}
			break;
		}
		
		if( count >= TRENDPROC_INITIAL_TIMEOUT_COUNT )
		{
			*nRetCode = -3;				/* タイムアウト時間経過しても読めてないので何らかの異常が発生 */
			goto EXIT;
		}
		
		Sleep( TRENDPROC_INITIAL_WAIT_INTERVAL );
	}

#ifdef DATA_MOD_ALARM
 	/// todo 2.  2007.03.05 [NSV651] 共有ﾒﾓﾘをVRAMからﾃﾞｰﾀﾓｼﾞｭｰﾙに変更（CF定期保存時ﾃﾞｯﾄﾞﾛｯｸ一次対策）
#ifdef NB_V1
	pmname2			= "AlarmDataMod";		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
#else
	char*						pmname2			= "AlarmDataMod";		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
#endif
	///[NSV3 Porting]: to retrieve correct data from shared memory
	int id,fd,length,error;
	id = getuid();
	snprintf(memname, sizeof(memname), "%s-%d", pmname2,id );
	fd = shm_open(memname, O_RDWR, 0666);
	if (-1 == fd) {
		perror("shm_open failed");
		return NULL;
		//exit(EXIT_FAILURE);
	}
	error = fstat(fd, &stat);
	length = stat.st_size;
	addr = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (MAP_FAILED == addr) {
		perror("mmap failed");
		exit(EXIT_FAILURE);
	}
	pAlarm	 = (PPANEL_ALARM_RUN)addr;

#ifdef	NB_V1
	ptr			= ( int* ) seek_mem(pAlarm, length - (8 * sizeof(int)));
#else
	int *ptr			= ( int* ) seek_mem(pAlarm, length - (8 * sizeof(int)));
#endif
	pAlarm->pIconInfo	= seek_mem(pAlarm, *ptr);

	ptr					= ( int* ) seek_mem(pAlarm, length - (7 * sizeof(int)));
	pAlarm->pData[1]	= seek_mem(pAlarm, *ptr);

	ptr					= ( int* ) seek_mem(pAlarm, length - (6 * sizeof(int)));
	pAlarm->pData[0]	= seek_mem(pAlarm, *ptr);

	ptr					= ( int* ) seek_mem(pAlarm, length - (5 * sizeof(int)));
	pAlarm->pItemV710	= seek_mem(pAlarm, *ptr);

	ptr					= ( int* ) seek_mem(pAlarm, length - (4 * sizeof(int)));
	pAlarm->pItemV700	= seek_mem(pAlarm, *ptr);

	ptr					= ( int* ) seek_mem(pAlarm, length - (3 * sizeof(int)));
	pAlarm->pItemV660	= seek_mem(pAlarm, *ptr);

	ptr					= ( int* ) seek_mem(pAlarm, length - (2 * sizeof(int)));
	pAlarm->pItemV5		= seek_mem(pAlarm, *ptr);

	ptr					= ( int* ) seek_mem(pAlarm, length - sizeof(int));
	pAlarm->pItem		= seek_mem(pAlarm, *ptr);

#else
	pAlarm = pShareData->pAlarm;
	/* アラーム情報が無い場合ロードに失敗している */
	if( !pAlarm ){
		*nRetCode = -4;
		goto EXIT;
	}

	if( pShareData->lVramSize[SHARE_TYPE_ALARM] > 0 ){
		/* VRAM部のアクセス権限を与える */
		ec = _os_id( &id, &prior, &age, &sched, &group, &user );
		if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}
		ec = _os_permit( ( void* )pAlarm, pShareData->lVramSize[SHARE_TYPE_ALARM], ( u_int32 )( MP_OWNER_READ | MP_OWNER_WRITE ), id );
		if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}
	}else{
		pAlarm->pItem	= NULL;
		pAlarm->pItemV5	= NULL;
	}
#endif

	*nRetCode = 1;						// 作成されたﾃﾞｰﾀﾓｼﾞｭｰﾙにﾘﾝｸした
	return pAlarm;

EXIT:
	
	/* アラーム設定ファイル無しの場合(*nRetCode=0)は、データモジュールは削除しない */
	if( *nRetCode ){
		DMTermDatMod( pHandle );
	}

	return NULL;

}

/**
 * データモジュールを作成またはリンクする関数 \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param int*	nRetCode \n
 *			O : レスポンスコード \n
 *				0 : データモジュール正常に作成 \n
 *				1 : データモジュールと正常にリンク \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @param int	nMode \n
 *			I : 呼び出し元 \n
 *				0 : タスク \n
 *				1 : ラン \n
 * @return PPANEL_DLOG_RUN \n
 *				NULL：作成失敗 \n
 *				!NULL：作成成功 \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 呼び出し元により処理を分岐させる\n
 *
 */
PPANEL_ALARM_RUN DMLinkData2Alarm( void* pHandle, FILE* file, int* nRetCode, WORD wRingFiles, int* nRecordSize, int nMode )
{

	/* データログ／アラームタスク側からのアクセス  */
	if( !nMode ){
		/* アラーム設定ファイルをロードし、データモジュールに格納 */
		return LoadData2Alarm( pHandle, file, nRetCode, wRingFiles, nRecordSize );
		
	/* ラン側からのアクセス */
	}else{
		/* データモジュールにリンクし、データログ情報を取得 */
		return LinkData2Alarm( pHandle, file, nRetCode, wRingFiles, nRecordSize );

	}
}

