/*! @file TbshootFile.c
 @brief tbshootファイルの読出し、書込みを行う。
*/


//#undef BOOLEAN
//#undef BOOL
#undef MAX_PATH
#undef MAKELONG
#include "IPSSCommonInclude.h"
#include "nsbs.h"
//#define BOOL C_BOOL
//#define BOOLEAN C_BOOLEAN
#include "Fgw/finsgw.h"
#include "Fgw/FgwGenlib.h"
#include "Fgw/FgwProfile.h"

#define FGW_H
//#include <windows.h>
//#include <winuser.h>
#define _OPT_PROTOS
//#include <tchar.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <events.h>
//#include <types.h>
//#include <modes.h>
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>			/* APT01-030 2001.06.07 */
//#include <srvcb.h>				/* APT01-030 2001.06.07 */
//#include "unix\stat.h"
//#include "winemu.h"
//#include "Run.h"
//#include "IPSSRun.h"
#include "AptComDef.h"

#include "apt2api.h"
#include "ns_launch.h"
#include "LancRst.h"	/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */

#include "pnlalarm.h"
#include "Apt_CommRun.h"
#include "TbshootFile.h"

/*!
 @brief トラブルシュータ設定ファイルの読み込みを行う。
 ファイル読み出し時間をなるべく短くするため、実データ読出し部分を関数に
 していない。
 @param[out] tsConfigData トラブルシュータ設定ファイルのデータを格納するバッファ
 @param[in] buffSize バッファのサイズ
 @return 設定ファイルの読み込みに成功した場合は0を返す。
 設定ファイルの読み込みに失敗した場合は0以外を返す。
*/
int loadTbshootCfg( TBSHOOT_CONFIG *tsConfigData, int buffSize )
{
	FILE *tbshootCfgFile = NULL; /* ファイルへのポインタ */
	int retSize = 0;         /* 読出したサイズ */
	int readSize = 0;        /* 読み出すサイズ */
#ifdef _LINUX
	char cfgFile[256];
	unsigned long cnt = 0;
#else/*_LINUX*/
	TCHAR cfgFile[MAX_PATH];
	TCHAR drive[MAX_PATH];
	TCHAR dir[MAX_PATH];
#endif/*_LINUX*/

	/* 読み込み前に変数の初期化を行う。 */
	memset( tsConfigData, 0, buffSize );

#ifdef _LINUX
	strcpy( cfgFile, TBSHOOT_CFG_FILE );
#else/*_LINUX*/
	GetModuleFileName( NULL, cfgFile, sizeof( cfgFile ) );
	_tsplitpath( cfgFile, drive, dir, NULL, NULL );
	_tcscpy( cfgFile, drive );
	_tcscat( cfgFile, dir );
	_tcscat( cfgFile, TBSHOOT_CFG_FILE );
#endif/*_LINUX*/

	/* トラブルシュータの設定ファイルをバイナリモードで開く。 */
#ifdef _LINUX
	tbshootCfgFile = fopen( cfgFile, "rb" );
#else/*_LINUX*/
	tbshootCfgFile = _tfopen( cfgFile, _T( "rb" ) );
#endif/*_LINUX*/
	if( tbshootCfgFile == NULL ){
		return -1;
	}

	/* 実体は可変サイズのため、まずはヘッダ情報を読み出す。 */
	readSize = sizeof( tsConfigData->tbshootHeader );
	retSize = fread(
		&tsConfigData->tbshootHeader,
		1,
		readSize,
		tbshootCfgFile
	);
	if( retSize != readSize ){
		/* 必要なサイズ読出しが行えない場合はエラーとする。 */
		fclose( tbshootCfgFile );
		return -1;
	}
#ifdef _LINUX
	/* ファイルに格納されているデータはリトルエンディアンになっている。
	 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
	 */
	IPSSChgEndian16( ( short* )&tsConfigData->tbshootHeader.tbshootVer );
	/* 予約領域は値がないのでエンディアン変換は不要。 */
	IPSSChgEndian32( ( long* )&tsConfigData->tbshootHeader.tbshootConfigSize );
	IPSSChgEndian32( ( long* )&tsConfigData->tbshootHeader.observeFaultSize );
	IPSSChgEndian32( ( long* )&tsConfigData->tbshootHeader.limitOperationSize );
	IPSSChgEndian32( ( long* )&tsConfigData->tbshootHeader.multiLanguageSize );
	IPSSChgEndian32( ( long* )&tsConfigData->tbshootHeader.themeConfigSize );
	IPSSChgEndian32( ( long* )&tsConfigData->tbshootHeader.panelRelationSize );
#endif/*_LINUX*/

	/*****************************************************************
	 異常監視設定データの実体を読み出す。
	 *****************************************************************/
	/* 自動監視設定があるか確認します。（基本的にはあるはず。） */
	if( tsConfigData->tbshootHeader.observeFaultSize != 0 ){
		/* ホスト個数部分は必ず存在するので、まずは登録ホスト個数を読み出す。 */
		readSize = sizeof( tsConfigData->observeFault.numOfHosts );
		retSize = fread(
			&tsConfigData->observeFault.numOfHosts,
			1,
			readSize,
			tbshootCfgFile
		);
		if( retSize != readSize ){
			/* 必要なサイズ読出しが行えない場合はエラーとする。 */
			fclose( tbshootCfgFile );
			return -1;
		}
#ifdef _LINUX
		/* ファイルに格納されているデータはリトルエンディアンになっている。
		 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
		 */
		IPSSChgEndian32( ( long* )&tsConfigData->observeFault.numOfHosts );
#endif/*_LINUX*/
		/* 設定データサイズチェックを行う。 */
		readSize = sizeof( TS_HOST_INFO ) * tsConfigData->observeFault.numOfHosts;
		if(tsConfigData->tbshootHeader.observeFaultSize != (sizeof(tsConfigData->observeFault.numOfHosts)+readSize))
		{	/* サイズが一致しない場合 */
			/* データが壊れているのでエラーを返す。 */
			fclose( tbshootCfgFile );
			return -1;
		}
		/* サイズが一致した場合 */
		/* 設定がされているか確認する。 */
		if(0 != tsConfigData->observeFault.numOfHosts)
		{	/* 設定がされている場合 */
			/* ホスト情報を格納するのに必要なメモリを取得する。 */
			tsConfigData->observeFault.hostInfo = ( PTS_HOST_INFO )calloc( 1, readSize );
			if( tsConfigData->observeFault.hostInfo == NULL ){
				/* メモリが確保できない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
	
			/* ホスト情報を読み出す。 */
			retSize = fread(
				tsConfigData->observeFault.hostInfo,
				1,
				readSize,
				tbshootCfgFile
			);
			if( retSize != readSize ){
				/* 必要なサイズ読出しが行えない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
#ifdef _LINUX
			/* ファイルに格納されているデータはリトルエンディアンになっている。
			 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
			 */
			for( cnt = 0; cnt < tsConfigData->observeFault.numOfHosts; cnt++ ){
				IPSSChgEndian16( ( short* )&tsConfigData->observeFault.hostInfo[cnt].observerFlag );
				IPSSChgEndian16( ( short* )&tsConfigData->observeFault.hostInfo[cnt].hostId );
			}
#endif/*_LINUX*/
		}
		else
		{	/* 設定がされていない場合 */
			/* データが付いてないので、それ以上何もせず、次のデータを読み出す。 */
		}
	}
	else
	{
		/* データがない場合は次のデータを読み出す。 */
		/* データがない場合は通常ありえませんが、なくてもエラーとはせず、設定無しとして扱います。 */
		tsConfigData->observeFault.numOfHosts=0;
	}

	/*****************************************************************
	 操作制限設定データの実体を読み出す。
 	 *****************************************************************/
	/* 操作制限設定があるか確認します。（基本的にはあるはず。） */
	if( tsConfigData->tbshootHeader.limitOperationSize != 0 ){
		/* まずは操作制限を行う機能数を読み出す。 */
		readSize = sizeof( tsConfigData->limitOperation.numOfOperation );
		retSize = fread(
			&tsConfigData->limitOperation.numOfOperation,
			1,
			readSize,
			tbshootCfgFile
		);
		if( retSize != readSize ){
			/* 必要なサイズ読出しが行えない場合はエラーとする。 */
			fclose( tbshootCfgFile );
			return -1;
		}
#ifdef _LINUX
		/* ファイルに格納されているデータはリトルエンディアンになっている。
		 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
		 */
		IPSSChgEndian32( ( long* )&tsConfigData->limitOperation.numOfOperation );
#endif/*_LINUX*/

		/* 設定データサイズチェックを行う。 */
		readSize = sizeof( TS_LIMITOPE_TABLE ) * tsConfigData->limitOperation.numOfOperation;
		if(tsConfigData->tbshootHeader.limitOperationSize != (sizeof(tsConfigData->limitOperation.numOfOperation)+readSize))
		{	/* サイズが一致しない場合 */
			/* データが壊れているのでエラーを返す。 */
			fclose( tbshootCfgFile );
			return -1;
		}
		/* サイズが一致した場合 */
		/* 設定がされているか確認する。 */
		if(0 != tsConfigData->limitOperation.numOfOperation)
		{	/* 設定がされている場合 */
			/* 操作制限機能テーブルを格納するのに必要なメモリを取得する。 */
			tsConfigData->limitOperation.operationTable = ( PTS_LIMITOPE_TABLE )calloc( 1, readSize );
			if( tsConfigData->limitOperation.operationTable == NULL ){
				/* メモリが確保できない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
	
			/* 操作制限機能テーブルを読み出す。 */
			retSize = fread(
				tsConfigData->limitOperation.operationTable,
				1,
				readSize,
				tbshootCfgFile
			);
			if( retSize != readSize ){
				/* 必要なサイズ読出しが行えない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
#ifdef _LINUX
			/* ファイルに格納されているデータはリトルエンディアンになっている。
			 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
			 */
			for( cnt = 0; cnt < tsConfigData->limitOperation.numOfOperation; cnt++ ){
				IPSSChgEndian16( ( short* )&tsConfigData->limitOperation.operationTable[cnt].operationFlag );
				IPSSChgEndian16( ( short* )&tsConfigData->limitOperation.operationTable[cnt].operationLevel );
			}
#endif/*_LINUX*/
		}
		else
		{	/* 設定がされていない場合 */
			/* データが付いてないので、それ以上何もせず、次のデータを読み出す。 */
		}
	}
	else{
		/* データがない場合は次のデータを読み出す。 */
		/* データがない場合は通常ありえませんが、なくてもエラーとはせず、設定無しとして扱います。 */
		tsConfigData->limitOperation.numOfOperation=0;
	}

	/*****************************************************************
	 言語設定データの実体を読み出す。
 	 *****************************************************************/
	/* 言語設定があるか確認します。（基本的にはあるはず。） */
	if( tsConfigData->tbshootHeader.multiLanguageSize != 0 ){
		/* まずは登録言語テーブル数を読み出す。 */
		readSize = sizeof( tsConfigData->multiLanguage.numOfTables );
		retSize = fread(
			&tsConfigData->multiLanguage.numOfTables,
			1,
			readSize,
			tbshootCfgFile
		);
		if( retSize != readSize ){
			/* 必要なサイズ読出しが行えない場合はエラーとする。 */
			fclose( tbshootCfgFile );
			return -1;
		}
#ifdef _LINUX
		/* ファイルに格納されているデータはリトルエンディアンになっている。
		 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
		 */
		IPSSChgEndian32( ( long* )&tsConfigData->multiLanguage.numOfTables );
#endif/*_LINUX*/

		/* 連動設定を読み出す */
		readSize = sizeof( tsConfigData->multiLanguage.relatedLangFlag );
		retSize = fread(
			&tsConfigData->multiLanguage.relatedLangFlag,
			1,
			readSize,
			tbshootCfgFile
		);
		if( retSize != readSize ){
			/* 必要なサイズ読出しが行えない場合はエラーとする。 */
			fclose( tbshootCfgFile );
			return -1;
		}
#ifdef _LINUX
		/* ファイルに格納されているデータはリトルエンディアンになっている。
		 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
		 */
		IPSSChgEndian16( ( short* )&tsConfigData->multiLanguage.relatedLangFlag );
#endif/*_LINUX*/

		/* 予約を読み出す */
		readSize = sizeof( tsConfigData->multiLanguage.reserved );
		retSize = fread(
			&tsConfigData->multiLanguage.reserved,
			1,
			readSize,
			tbshootCfgFile
		);
		if( retSize != readSize ){
			/* 必要なサイズ読出しが行えない場合はエラーとする。 */
			fclose( tbshootCfgFile );
			return -1;
		}
		/* 予約領域は値がないのでエンディアン変換は不要。 */

		/* 設定データサイズチェックを行う。 */
		readSize = sizeof( TS_LANG_TABLE ) * tsConfigData->multiLanguage.numOfTables;
		if(tsConfigData->tbshootHeader.multiLanguageSize != 
			(sizeof(tsConfigData->multiLanguage.numOfTables)+sizeof( tsConfigData->multiLanguage.relatedLangFlag )+sizeof( tsConfigData->multiLanguage.reserved )+readSize))
		{	/* サイズが一致しない場合 */
			/* データが壊れているのでエラーを返す。 */
			fclose( tbshootCfgFile );
			return -1;
		}
		/* サイズが一致した場合 */
		/* 設定がされているか確認する。 */
		if(0 != tsConfigData->multiLanguage.numOfTables)
		{	/* 設定がされている場合 */
			/* 言語テーブル情報を格納するのに必要なメモリを取得する。 */
			tsConfigData->multiLanguage.langTable = ( PTS_LANG_TABLE )calloc( 1, readSize );
			if( tsConfigData->multiLanguage.langTable == NULL ){
				/* メモリが確保できない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
	
			/* 言語テーブル情報を読み出す */
			retSize = fread(
				tsConfigData->multiLanguage.langTable,
				1,
				readSize,
				tbshootCfgFile
			);
			if( retSize != readSize ){
				/* 必要なサイズ読出しが行えない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
#ifdef _LINUX
			/* ファイルに格納されているデータはリトルエンディアンになっている。
			 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
			 */
			for( cnt = 0; cnt < tsConfigData->multiLanguage.numOfTables; cnt++ ){
				IPSSChgEndian16( ( short* )&tsConfigData->multiLanguage.langTable[cnt].userLangId );
				/* ユーザ異常言語ID、コントローラ異常IDは1byteサイズのためエンディアン変換不要。 */
			}
#endif/*_LINUX*/
		}
		else
		{	/* 設定がされていない場合 */
			/* データが付いてないので、それ以上何もせず、次のデータを読み出す。 */
		}
	}
	else{
		/* データがない場合は次のデータを読み出す。 */
		/* データがない場合は通常ありえませんが、なくてもエラーとはせず、設定無しとして扱います。 */
		tsConfigData->multiLanguage.numOfTables=0;
		tsConfigData->multiLanguage.relatedLangFlag=1;
	}

	/*****************************************************************
	 テーマ設定の有無エリアは必ず存在するので、読み出す。
	 *****************************************************************/
	/* テーマ設定があるか確認します。（基本的にはあるはず。） */
	if( tsConfigData->tbshootHeader.themeConfigSize != 0 ){
		/* まずは操作制限を行う機能数を読み出す。 */
		readSize = sizeof( tsConfigData->themeConfig.numOfThemes );
		retSize = fread(
			&tsConfigData->themeConfig.numOfThemes,
			1,
			readSize,
			tbshootCfgFile
		);
		if( retSize != readSize ){
			/* 必要なサイズ読出しが行えない場合はエラーとする。 */
			fclose( tbshootCfgFile );
			return -1;
		}
#ifdef _LINUX
		/* ファイルに格納されているデータはリトルエンディアンになっている。
		 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
		 */
		IPSSChgEndian32( ( long* )&tsConfigData->themeConfig.numOfThemes );
#endif/*_LINUX*/

		/* 設定データサイズチェックを行う。 */
		readSize = sizeof( TS_THEME_CONFIG ) * tsConfigData->themeConfig.numOfThemes;
		if(tsConfigData->tbshootHeader.themeConfigSize != (sizeof(tsConfigData->themeConfig.numOfThemes)+readSize))
		{	/* サイズが一致しない場合 */
			/* データが壊れているのでエラーを返す。 */
			fclose( tbshootCfgFile );
			return -1;
		}
		/* サイズが一致した場合 */
		/* 設定がされているか確認する。 */
		if(0 != tsConfigData->themeConfig.numOfThemes)
		{	/* 設定がされている場合 */
			/* テーマ設定を格納するのに必要なメモリを取得する。 */
			tsConfigData->themeConfig.themeAttribute = ( PTS_THEME_CONFIG )calloc( 1, readSize );
			if( tsConfigData->themeConfig.themeAttribute == NULL ){
				/* メモリが確保できない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
	
			/* テーマ設定を読み出す。 */
			retSize = fread(
				tsConfigData->themeConfig.themeAttribute,
				1,
				readSize,
				tbshootCfgFile
			);
			if( retSize != readSize ){
				/* 必要なサイズ読出しが行えない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
			/* ファイルに格納されているデータは今のところチェックサム1バイトだけなのでエンディアン変換は不要。 */
		}
		else
		{	/* 設定がされていない場合 */
			/* データが付いてないので、それ以上何もせず、次のデータを読み出す。 */
		}
	}
	else{
		/* データがない場合は次のデータを読み出す。 */
		/* データがない場合は通常ありえませんが、なくてもエラーとはせず、設定無しとして扱います。 */
		tsConfigData->themeConfig.numOfThemes=0;
	}

	/*****************************************************************
	 画面割付設定データの実体を読み出す。
	 *****************************************************************/
	/* 詳細表示設定があるか確認します。（基本的にはあるはず。） */
	if( tsConfigData->tbshootHeader.panelRelationSize != 0 ){
		/* まずは詳細表示を行う画面テーブル数を読み出す。 */
		readSize = sizeof( tsConfigData->panelRelation.numOfTables );
		retSize = fread(
			&tsConfigData->panelRelation.numOfTables,
			1,
			readSize,
			tbshootCfgFile
		);
		if( retSize != readSize ){
			/* 必要なサイズ読出しが行えない場合はエラーとする。 */
			fclose( tbshootCfgFile );
			return -1;
		}
#ifdef _LINUX
		/* ファイルに格納されているデータはリトルエンディアンになっている。
		 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
		 */
		IPSSChgEndian32( ( long* )&tsConfigData->panelRelation.numOfTables );
#endif/*_LINUX*/

		/* 設定データサイズチェックを行う。 */
		readSize = sizeof( TS_PANELRELATE_TABLE ) * tsConfigData->panelRelation.numOfTables;
		if(tsConfigData->tbshootHeader.panelRelationSize != (sizeof(tsConfigData->panelRelation.numOfTables)+readSize))
		{	/* サイズが一致しない場合 */
			/* データが壊れているのでエラーを返す。 */
			fclose( tbshootCfgFile );
			return -1;
		}
		/* サイズが一致した場合 */
		/* 設定がされているか確認する。 */
		if(0 != tsConfigData->panelRelation.numOfTables)
		{	/* 設定がされている場合 */
			/* ユーザ異常と画面番号の紐付けテーブルを格納するのに必要なメモリを取得する。 */
			tsConfigData->panelRelation.rerationTable = ( PTS_PANELRELATE_TABLE )calloc( 1, readSize );
			if( tsConfigData->panelRelation.rerationTable == NULL ){
				/* メモリが確保できない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
	
			/* 操作制限機能テーブルを読み出す。 */
			retSize = fread(
				tsConfigData->panelRelation.rerationTable,
				1,
				readSize,
				tbshootCfgFile
			);
			if( retSize != readSize ){
				/* 必要なサイズ読出しが行えない場合はエラーとする。 */
				fclose( tbshootCfgFile );
				return -1;
			}
#ifdef _LINUX
			/* ファイルに格納されているデータはリトルエンディアンになっている。
			 * NSはビッグエンディアンのため、読み出しデータをビッグエンディアンに変換する。
			 */
			for( cnt = 0; cnt < tsConfigData->panelRelation.numOfTables; cnt++ ){
				IPSSChgEndian32( ( long* )&tsConfigData->panelRelation.rerationTable[cnt].appFaultId );
				IPSSChgEndian32( ( long* )&tsConfigData->panelRelation.rerationTable[cnt].panelId );
			}
#endif/*_LINUX*/
		}
		else
		{	/* 設定がされていない場合 */
			/* データが付いてないので、それ以上何もせず、次のデータを読み出す。 */
		}
	}
	else{
		/* データがない場合は次のデータを読み出す。 */
		/* データがない場合は通常ありえませんが、なくてもエラーとはせず、設定無しとして扱います。 */
		tsConfigData->panelRelation.numOfTables=0;
	}

	/* すべての情報を読み出したのでファイルをクローズする。 */
	fclose( tbshootCfgFile );

	return 0;
}


/*!
 @brief トラブルシュータiniファイルの読み込みを行う。
 @param[out] tsConfigData トラブルシュータiniファイルのデータを格納するバッファ
 @param[in] buffSize バッファのサイズ
 @return iniファイルの読み込みに成功した場合は0を返す。
 設定ファイルの読み込みに失敗した場合は0以外を返す。
*/
int loadTbshootIni( TBSHOOT_INI *tsIniData, int buffSize )
{
#ifdef _LINUX
	char data[INIFILE_READ_NUM];
	char iniFile[256];
#else/*_LINUX*/
	TCHAR data[INIFILE_READ_NUM];
	TCHAR iniFile[MAX_PATH];
	TCHAR drive[MAX_PATH];
	TCHAR dir[MAX_PATH];
#endif/*_LINUX*/
	int ret = 0;

	/* 読出し前に変数の初期化を行う。 */
	memset( tsIniData, 0, buffSize );

#ifdef _LINUX
	strcpy( iniFile, TBSHOOT_INI_FILE );
#else/*_LINUX*/
	GetModuleFileName( NULL, iniFile, sizeof( iniFile ) );
	_tsplitpath( iniFile, drive, dir, NULL, NULL );
	_tcscpy( iniFile, drive );
	_tcscat( iniFile, dir );
	_tcscat( iniFile, TBSHOOT_INI_FILE );
#endif/*_LINUX*/


	/* 起動共通データを読み出す。 */
	/* システム言語を読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_SYSLANG,
		"",
		data,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_SYSLANG,
		_T( "" ),
		data,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/
	if( ret != 0 ){
#ifdef _LINUX
		tsIniData->tbshootCommon.systemLang = atoi( data );
#else/*_LINUX*/
		tsIniData->tbshootCommon.systemLang = _ttoi( data );
#endif/*_LINUX*/
	}

	/* ユーザ言語を読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_APPLANG,
		"",
		data,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_APPLANG,
		_T( "" ),
		data,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/
	if( ret != 0 ){
#ifdef _LINUX
		tsIniData->tbshootCommon.userLang = atoi( data );
#else/*_LINUX*/
		tsIniData->tbshootCommon.userLang = _ttoi( data );
#endif/*_LINUX*/
	}

	/* 言語連動フラグを読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_BINDLANGFLG,
		"",
		data,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_BINDLANGFLG,
		_T( "" ),
		data,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/
	if( ret != 0 ){
#ifdef _LINUX
		tsIniData->tbshootCommon.bindLangFlag = atoi( data );
#else/*_LINUX*/
		tsIniData->tbshootCommon.bindLangFlag = _ttoi( data );
#endif/*_LINUX*/
	}

	/* 機能制限を読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_LIMITOPE,
		"",
		data,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_COMMON,
		INI_KEY_LIMITOPE,
		_T( "" ),
		data,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/
	if( ret != 0 ){
#ifdef _LINUX
		tsIniData->tbshootCommon.limitOpe = atoi( data );
#else/*_LINUX*/
		tsIniData->tbshootCommon.limitOpe = _ttoi( data );
#endif/*_LINUX*/
	}


	/* ユーザ画面からの起動データを読み出す。 */
	/* 初期起動画面を読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_USERPANEL,
		INI_KEY_PANELID,
		"",
		data,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_USERPANEL,
		INI_KEY_PANELID,
		_T( "" ),
		data,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/
	if( ret != 0 ){
#ifdef _LINUX
		tsIniData->userPanel.panelId = atoi( data );
#else/*_LINUX*/
		tsIniData->userPanel.panelId = _ttoi( data );
#endif/*_LINUX*/
	}
	else{
		tsIniData->userPanel.panelId = 0xffff;
	}

	/* IPアドレスを読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_USERPANEL,
		INI_KEY_IPADDRESS,
		"",
		tsIniData->userPanel.ipAddress,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_USERPANEL,
		INI_KEY_IPADDRESS,
		_T( "" ),
		tsIniData->userPanel.ipAddress,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/


	/* システムメニューからの起動データを読み出す。 */
	/* 初期起動画面を読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_SYSMENU,
		INI_KEY_PANELID,
		"",
		data,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_SYSMENU,
		INI_KEY_PANELID,
		_T( "" ),
		data,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/
	if( ret != 0 ){
#ifdef _LINUX
		tsIniData->systemMenu.panelId = atoi( data );
#else/*_LINUX*/
		tsIniData->systemMenu.panelId = _ttoi( data );
#endif/*_LINUX*/
	}
	else{
		tsIniData->systemMenu.panelId = 0xffff;
	}

	/* IPアドレスを読み出す。 */
#ifdef _LINUX
	ret = GetPrivateProfileString(
		INI_SECTION_SYSMENU,
		INI_KEY_IPADDRESS,
		"",
		tsIniData->systemMenu.ipAddress,
		sizeof( data ),
		iniFile
	);
#else/*_LINUX*/
	ret = GetPrivateProfileString(
		INI_SECTION_SYSMENU,
		INI_KEY_IPADDRESS,
		_T( "" ),
		tsIniData->systemMenu.ipAddress,
		sizeof( data ),
		iniFile
	);
#endif/*_LINUX*/

	return 0;
}


/*!
 @brief tbshoot.iniの画面IDを-1に書き換える。
 @return None
*/
void deleteTbshootIniPageId( void )
{
#ifdef _LINUX
	char data[INIFILE_READ_NUM];
	char iniFile[MAX_PATH];
#else/*_LINUX*/
	TCHAR data[INIFILE_READ_NUM];
	TCHAR iniFile[MAX_PATH];
	TCHAR drive[MAX_PATH];
	TCHAR dir[MAX_PATH];
#endif/*_LINUX*/
	int ret = 0;

#ifdef _LINUX
#else/*_LINUX*/
	GetModuleFileName( NULL, iniFile, sizeof( iniFile ) );
	_tsplitpath( iniFile, drive, dir, NULL, NULL );
	_tcscpy( iniFile, drive );
	_tcscat( iniFile, dir );
	_tcscat( iniFile, TBSHOOT_INI_FILE );
#endif/*_LINUX*/

	/* -1を10進文字列に変換する。 */
#ifdef _LINUX
	sprintf( data, "-1" );
#else/*_LINUX*/
	_itot( -1, data, 10 );
#endif/*_LINUX*/

	/* ユーザ画面情報の画面IDを書き換える。 */
	WritePrivateProfileString(
		INI_SECTION_USERPANEL,
		( char* )INI_KEY_PANELID,
		data, 
		iniFile
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	WritePrivateProfileString(
		INI_SECTION_USERPANEL,
		( char* )INI_KEY_RUNID,
		data, 
		iniFile
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/

	/* システムメニュー情報の画面IDを書き換える。 */
	WritePrivateProfileString(
		INI_SECTION_SYSMENU,
		( char* )INI_KEY_PANELID,
		data, 
		iniFile
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	WritePrivateProfileString(
		INI_SECTION_SYSMENU,
		( char* )INI_KEY_RUNID,
		data, 
		iniFile
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
}


/*!
 @brief トラベルシュータ終了時の処理を行う。
 @return None
*/
void UnloadTbshootCfg( TBSHOOT_CONFIG *tsConfigData )
{
	/* 起動時に確保したメモリを開放する。 */
	if( tsConfigData->observeFault.hostInfo != NULL ){
		free( tsConfigData->observeFault.hostInfo );
		tsConfigData->observeFault.hostInfo = NULL;
	}
	if( tsConfigData->limitOperation.operationTable != NULL ){
		free( tsConfigData->limitOperation.operationTable );
		tsConfigData->limitOperation.operationTable = NULL;
	}
	if( tsConfigData->multiLanguage.langTable != NULL ){
		free( tsConfigData->multiLanguage.langTable );
		tsConfigData->multiLanguage.langTable = NULL;
	}
	if( tsConfigData->themeConfig.themeAttribute != NULL ){
		free( tsConfigData->themeConfig.themeAttribute );
		tsConfigData->themeConfig.themeAttribute = NULL;
	}
	if( tsConfigData->panelRelation.rerationTable != NULL ){
		free( tsConfigData->panelRelation.rerationTable );
		tsConfigData->panelRelation.rerationTable = NULL;
	}

	/* 設定データの初期化を行う。 */
	memset( tsConfigData, 0, sizeof( TBSHOOT_CONFIG ) );
}
