// ============================================================================
// @(h) TrendDatMod.CPP 	2004.07.13 S.Nakata

// @(s)
//    	データログ専用データモジュール作成関数

// 修正履歴: 2004/07/13 新規



#include <stdio.h>
#include <stdlib.h>

#include <pthread.h>

#include "CprocCommonInclude.h"
#include "runv3commoninclude.h"
//#include "IPSSCommonInclude.h"

#include "ConfigData.h"
#include "CommQueue.h"
#include "SharedMemory.h"
#include "CNSPortPermit.h"
#include "SbSwExclusion.h"
#include "ErrMemory.h"
#include "sema.h"
#include "brighter.h"
#include "TagListRead.h"








#define DATA_MOD_ALARM

/**
 * 指定ファイルにが/fr1,/fr2にあるか検査し、存在するパスを付加して返す関数です。\n
 *
 * @return char* (FROMパスを付加したファイル名 ）
 * @see
 * @note
*/
static char *FromPathCheck(const char *fname)
{
	char	szFullPath[256];

	sprintf(szFullPath,"/fr1/%s",fname);

	if (access(szFullPath, 00) != 0) {
		sprintf(szFullPath,"/fr2/%s",fname);
	}
	return (szFullPath);
}

/**
 * データモジュールを作成する関数です。\n
 * @param	NONE \n
 * @return	int ( =1:作成成功／=0：設定なし／=-1：読出失敗／=-2：ﾃﾞｰﾀﾓｼﾞｭｰﾙ作成失敗 ）
 * @note 2006.09.11 [NSV670]画面切換高速化対応 データモジュールでデータログとアラームの情報を保持する
 * @note 2010.10.16 [NSV850]NEXトラブルシュータ対応
 */
int DMMakeDatMod( void )
{
	FILE*				file			= NULL;							// ﾌｧｲﾙﾎﾟｲﾝﾀ
	char				txtbuf[256]		= { 0 };						// ﾌｧｲﾙﾊﾟｽ
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16				attr_rev		= mkattrevs( MA_REENT, 1 );		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang( MT_DATA, ML_ANY );// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	BOOL				bUseDlog		= FALSE;						// ﾃﾞｰﾀﾛｸﾞ使用有無
	BOOL				bUseAlarm		= FALSE;						// ｱﾗｰﾑ使用有無
	BOOL				bUseOpelog		= FALSE;						// 操作ﾛｸﾞ使用有無
	BOOL				bUseNexTS		= FALSE;						// NEXﾄﾗﾌﾞﾙｼｭｰﾀ使用有無

	PANEL_DLOG			Dlog			= { 0 };
	PPANEL_SHARE_DATA	pData			= NULL;
	/* データログ設定ファイルの有無を調べる */
	sprintf( txtbuf, "%s", FromPathCheck( MAKE_TREND_PATH_FNAME ) );
	file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseDlog = TRUE;

		fclose( file );
		file = NULL;
	}

	/* アラーム設定ファイルの有無を調べる */
	sprintf( txtbuf, "%s", FromPathCheck( MAKE_ALARM_PATH_FNAME ) );

	file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseAlarm = TRUE;

		fclose( file );
		file = NULL;
	}
	/* [NSV720]ﾕｰｻﾞ操作ログ設定ファイルの有無を調べる */
	sprintf( txtbuf, "%s", FromPathCheck( MAKE_USEROPELOG_PATH_FNAME ) );

	file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseOpelog = TRUE;

		fclose( file );
		file = NULL;
	}

	/* todo 2. TbShoot.cfgの有無を調べる */
	strcpy( txtbuf, TBSHOOT_CFG_FILE );

	file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseNexTS = TRUE;

		fclose( file );
		file = NULL;
	}

	/* データログ／アラームの設定があればデータモジュール作成 */
	if( bUseDlog || bUseAlarm || bUseOpelog || bUseNexTS ){
		if( ( ec = _os_datmod( pmname,
								sizeof( PANEL_SHARE_DATA ),
								&attr_rev,
    							&type_lang,
         						( MP_OWNER_READ | MP_OWNER_WRITE ),
         						( void** )&pmod_exec,
         						( Mh_data* )&pmod_head ) ) != SUCCESS ){

			return -2;
		}
		/* 作成されたデータモジュールを初期化しておく */
		pData = ( PPANEL_SHARE_DATA )pmod_exec;
		memset( pData, 0, sizeof( PANEL_SHARE_DATA ) );
		pData->pmod_head = pmod_head;
	}
	return 1;
}

/**
 * データログ用データモジュールを削除する関数です。\n
 * @param	NONE\n
 * @return	NONE \n
 * @note 2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 */
void DMTermDatMod( void* pHandle )
{
	PPANEL_SHARE_DATA		pShareData	= NULL;
	PPANEL_RUN_GLOBAL		pprgGlobal	= NULL;
	PPANEL_DLOG_SPU_DATA	pSpuData	= NULL;

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();
	if( !pShareData ){
		return;
	}

#ifdef DATA_MOD_ALARM
	/// [NSV6651] ｱﾗｰﾑ共有ﾒﾓﾘをVRAM⇒ﾃﾞｰﾀﾓｼﾞｭｰﾙに変更
	if( pShareData->pmod_head_alarm ){
		_os_unlink( pShareData->pmod_head_alarm );
		pShareData->pmod_head_alarm = NULL;
	}
#endif

	if( pShareData->pmod_head ){
		if( pShareData->pDlog ){
			/// [NSV626B] SPU対応：SPU収集情報を開放
			if( pShareData->pDlog->bSpuFlag ){
				pSpuData = ( PPANEL_DLOG_SPU_DATA )&pShareData->pDlog->stSpuData;
				if( pSpuData && pSpuData->pData ){
					free( pSpuData->pData );
					pSpuData->pData = NULL;
				}
			}

			if( pShareData->lVramSize[SHARE_TYPE_DLOG] > 0 ){
				_os_srtmem( pShareData->lVramSize[SHARE_TYPE_DLOG], pShareData->pDlog );
				pShareData->pDlog						= NULL;
				pShareData->lVramSize[SHARE_TYPE_DLOG]	= 0;
			}
		}

#ifndef DATA_MOD_ALARM
		if( pShareData->pAlarm ){
			if( pShareData->lVramSize[SHARE_TYPE_ALARM] > 0 ){
				_os_srtmem( pShareData->lVramSize[SHARE_TYPE_ALARM], pShareData->pAlarm );
				pShareData->pAlarm						= NULL;
				pShareData->lVramSize[SHARE_TYPE_ALARM]	= 0;
			}
		}
#endif

		pShareData->nInActive = 0;	// 終了要求

		_os_unlink( pShareData->pmod_head );
#ifndef DATA_MOD_ALARM
		/// アラーム情報をデータモジュール化したことにより、まだリンク中の場合があり削除してはいけない。
		pShareData->pmod_head = NULL;		/// NSJは、ここで停止してしまう！！！
#endif
		pprgGlobal->setShareData( NULL );
	}
}

