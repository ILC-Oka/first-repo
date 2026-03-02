// @(h) IPSSCSVInfo.cpp

/*
	データログCSVデータの管理
*/

#ifdef _LINUX //機能制限[植田]

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"

//#include "dir.h"
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>
//#include <srvcb.h>
//#include <ctype.h>
//#include "unix\stat.h"

#include <pnltrend.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifndef _LINUX
/**
 * ロードしたCSV情報をラン外部共通構造体に設定する. \n
 * @param	PPANEL_RUN_GLOBAL		pprgGlobal \n
 *						O : ラン外部共通構造体 \n
 * @param	short					nNum \n
 *						I : CSV情報数\n
 * @param	PPANEL_CSVPARTS_INFO	pInfo \n
 *						I : CSV情報 \n
 * @return	NONE \n
 * @see		IPSSSetCSVInfo \n
 */
void PNLSetCSVInfo( PPANEL_RUN_GLOBAL pprgGlobal, short nNum, PPANEL_CSVPARTS_INFO pInfo ) {
	pprgGlobal->nCSVnum = nNum;
	memcpy( pprgGlobal->panelCSVinfo, pInfo, pprgGlobal->nCSVnum * sizeof( PANEL_CSVPARTS_INFO ) );
}

/**
 * ロードしたCSV情報をラン外部共通構造体から取得する. \n
 * @param	PPANEL_RUN_GLOBAL		pprgGlobal \n
 *						I : ラン外部共通構造体 \n
 * @param	short*					pNum \n
 *						O : CSV情報数\n
 * @param	PPANEL_CSVPARTS_INFO	pInfo \n
 *						O : CSV情報 \n
 * @return	NONE \n
 * @see		IPSSSetCSVInfo,  IPSSGetCSVInfo \n
 */
void PNLGetCSVInfo( PPANEL_RUN_GLOBAL pprgGlobal, short* pNum, PPANEL_CSVPARTS_INFO pInfo ) {
	*pNum = pprgGlobal->nCSVnum;
	memcpy( pInfo, pprgGlobal->panelCSVinfo, pprgGlobal->nCSVnum * sizeof( PANEL_CSVPARTS_INFO ) );		
}
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * 画面番号と部品IDとCSVファイルのパスをラン外部共通構造体にセットする.
 * 画面切換などで部品が削除されてしまい、同時に読み出したCSVデータも破棄される.
 * その対策として部品とCSVファイルとが関連付いた情報を保持し,
 * 画面切換後に最度CSVファイルを読み込みようにする.
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @param	WORD	wID \n
 *						I : 部品ID \n
 * @param	WCHAR	*pCSVpath \n
 *						I : CSVファイルのパス(/at0/log/trend/より下) \n
 *							NULL:指定の部品のCSV情報を削除する \n
 * @return	short \n
 *					1 : always \n
 * @see		EventParts( DataLogR ) \n
 */
short IPSSSetCSVInfo( void* pHandle, WORD wID, WCHAR* pCSVpath )
{
	PPANEL_USER_DLL			pudData;					/* ﾊﾝﾄﾞﾙの情報		*/
	PPANEL_RUN_GLOBAL		pprgGlobal;					/* ﾗﾝ共通外部変数	*/
	PPANEL_RUN_WINDOW		pprwGlobal;					/* ｳｨﾝﾄﾞｳ状態		*/
	PANEL_CSVPARTS_INFO		csvInfo[MAX_CSV_NUM] = {0};	/* ﾛｰﾄﾞしたCSV情報	*/
	PANEL_CSVPARTS_INFO		info = {0};					/* CSV情報			*/
	short					nNum;						/* ﾛｰﾄﾞしたCSV数	*/
	WORD					wPage;						/* 画面番号			*/
	int						i,j;

	///check parameter
	if( !pHandle ){ return 0; }

	pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	pprwGlobal = pudData->getprwGlobal();
	///ﾛｰﾄﾞしたCSV情報取得
	pprgGlobal->getCSVinfo( &nNum, csvInfo );
#else
	pprgGlobal = pudData->pprgGlobal;
	pprwGlobal = pudData->pprwGlobal;
	///ﾛｰﾄﾞしたCSV情報取得
	PNLGetCSVInfo( pprgGlobal, &nNum, csvInfo );
#endif	

	///画面番号取得
#ifdef _LINUX
	wPage = pprwGlobal->getcrntpage();
#else
	wPage = pprwGlobal->wCrntPage;
#endif
	if( wPage > PAGE_USER_MAX ){ return 0; }

	///既に指定の部品がﾃｰﾌﾞﾙに存在するか確認
	for( i = 0; i < nNum; i++ ){
		if( ( wPage == csvInfo[i].wPage ) && ( wID == csvInfo[i].wID ) ){
			///情報削除
			if( !pCSVpath ){
				memset( &csvInfo[i], 0, sizeof( PANEL_CSVPARTS_INFO ) );
				for( j = i; j < nNum - 1 ; j++ ){
					memcpy( &csvInfo[j], &csvInfo[j + 1], sizeof( PANEL_CSVPARTS_INFO ) );
				}
				memset( &csvInfo[nNum - 1], 0, sizeof( PANEL_CSVPARTS_INFO ) );
				nNum--;
#ifdef _LINUX
				pprgGlobal->setCSVinfo( nNum, csvInfo );
#else
				PNLSetCSVInfo( pprgGlobal, nNum, csvInfo );
#endif
				return 1;
			///ﾌｧｲﾙﾊﾟｽ更新(ﾃﾞｰﾀをﾃｰﾌﾞﾙの最後に移動)
			}else{
				wcscpy( csvInfo[i].szFilePath, pCSVpath );
				memcpy( &info, &csvInfo[i], sizeof( PANEL_CSVPARTS_INFO ) );
				for( j = i; j < nNum - 1 ; j++ ){
					memcpy( &csvInfo[j], &csvInfo[j + 1], sizeof( PANEL_CSVPARTS_INFO ) );
				}
				memcpy( &csvInfo[nNum - 1], &info, sizeof( PANEL_CSVPARTS_INFO ) );
#ifdef _LINUX
				pprgGlobal->setCSVinfo( nNum, csvInfo );
#else
				PNLSetCSVInfo( pprgGlobal, nNum, csvInfo );
#endif
				return 1;
			}
		}
	}

	/* 削除対象がなかった場合抜ける */
	if( !pCSVpath ){ return 1; }

	///最大保持数を超えた場合,最も古いﾌｧｲﾙ情報を削除
	if( nNum >= MAX_CSV_NUM ){
		for( i = 0; i < nNum - 1 ; i++ ){
			memcpy( &csvInfo[i], &csvInfo[i + 1], sizeof( PANEL_CSVPARTS_INFO ) );			
		}
		memset( &csvInfo[nNum - 1], 0, sizeof( PANEL_CSVPARTS_INFO ) );
		nNum--;
	}
	///ﾃｰﾌﾞﾙの最後に追加
	info.wPage = wPage;
	info.wID = wID;
	wcscpy( info.szFilePath, pCSVpath );
	memcpy( &csvInfo[nNum], &info, sizeof( PANEL_CSVPARTS_INFO ) );
	nNum++;

	///ﾛｰﾄﾞしたCSV情報設定
#ifdef _LINUX
	pprgGlobal->setCSVinfo( nNum, csvInfo );
#else
	PNLSetCSVInfo( pprgGlobal, nNum, csvInfo );
#endif

	return 1;

}

/**
 * 指定の部品に関連付けられているCSVファイルがあるかの確認を行う.
 * 画面切換などで部品が削除されてしまい、同時に読み出したCSVデータも破棄される.
 * その対策として部品とCSVファイルとが関連付いた情報を保持し,
 * 画面切換後に最度CSVファイルを読み込みようにする.
 * @param	void	*pHandle \n
 *						I : ハンドル \n
 * @param	WORD	wID \n
 *						I : 部品ID \n
 * @param	WCHAR	*pCSVpath \n
 *						I/O : CSVファイルのパス(/at0/log/trendより下) \n
 *							  NULL : 確認のみ(情報をテーブルの最後に移動しない) \n
 *							  !NULL: パス取得(情報をテーブルの最後に移動する) \n
 * @return	short \n
 *					0 : CSV無し \n
 *					1 : CSV有り \n
 * @see		SetDeviceData( DataLogR ) \n
 */
short IPSSGetCSVInfo( void* pHandle, WORD wID, WCHAR* pCSVpath )
{
	PPANEL_USER_DLL			pudData;					/* ﾊﾝﾄﾞﾙの情報		*/
	PPANEL_RUN_GLOBAL		pprgGlobal;					/* ﾗﾝ共通外部変数	*/
	PPANEL_RUN_WINDOW		pprwGlobal;					/* ｳｨﾝﾄﾞｳ状態		*/
	PANEL_CSVPARTS_INFO		csvInfo[MAX_CSV_NUM] = {0};	/* ﾛｰﾄﾞしたCSV情報	*/
	PANEL_CSVPARTS_INFO		info = {0};					/* CSV情報			*/
	short					nNum;						/* ﾛｰﾄﾞしたCSV数	*/
	WORD					wPage;						/* 画面番号			*/
	int						i,j;

	///check parameter
	if( !pHandle ){ return 0; }

	pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	pprwGlobal = pudData->getprwGlobal();
	///ﾛｰﾄﾞしたCSV情報取得
	pprgGlobal->getCSVinfo( &nNum, csvInfo );
#else
	pprgGlobal = pudData->pprgGlobal;
	pprwGlobal = pudData->pprwGlobal;
	///ﾛｰﾄﾞしたCSV情報取得
	PNLGetCSVInfo( pprgGlobal, &nNum, csvInfo );
#endif	

	///画面番号取得
#ifdef _LINUX
	wPage = pprwGlobal->getcrntpage();
#else
	wPage = pprwGlobal->wCrntPage;
#endif
	if( wPage > PAGE_USER_MAX ){ return 0; }

	///指定の部品がﾃｰﾌﾞﾙに存在するか確認
	for( i = 0; i < nNum; i++ ){
		if( ( wPage == csvInfo[i].wPage ) && ( wID == csvInfo[i].wID ) ){
			if( pCSVpath ){ 
				wcscpy( pCSVpath, csvInfo[i].szFilePath );
				///ﾃﾞｰﾀをﾃｰﾌﾞﾙの最後に移動
				memcpy( &info, &csvInfo[i], sizeof( PANEL_CSVPARTS_INFO ) );
				for( j = i; j < nNum - 1 ; j++ ){
					memcpy( &csvInfo[j], &csvInfo[j + 1], sizeof( PANEL_CSVPARTS_INFO ) );
				}
				memcpy( &csvInfo[nNum - 1], &info, sizeof( PANEL_CSVPARTS_INFO ) );
			}
			return 1;
		}
	}

	return 0;

}

#endif
