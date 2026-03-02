// @(h) LGraphInit.cpp 
/*
//
//	折れ線グラフグループ情報初期化処理
//
*/

// 修正履歴
// 2005.03.08 新規作成

#ifdef	_LINUX
#include "runv3commoninclude.h"
//#include "nsbs.h"
#define	_OPT_PROTOS
//#include <modes.h>
//#include <windows.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>
//#include <winemu.h>
#else //_LINUX
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#define _TCHAR TCHAR
#endif //_LINUX

//#include <run.h>
//#include <ipssrun.h>
#define LGRAPH_RUN
#include <LGraph.h>
#include <pnltrend.h>

#ifndef _WIN32_WCE
//#include <io.h>
#endif

#ifdef	_LINUX
#include "WinToOs9.h"
#ifndef	 UNICODE
#define	_OPT_PROTOS
#include <modes.h>
#define	_waccess(n,p)	access(n,p)
#define	_wfopen(n,m)	fopen(n,m)
#endif//!UNICODE
#endif//_LINUX


///////////////////////////////////////////////////////////////////////////////
/**
 * LGraphInit \n
 * 折れ線グラフ情報初期化処理 \n
 * LGraph.cfgをロードし,$Lの折れ線グラフ情報との比較を行う \n
 * 一致していなければロードした折れ線グラフ情報を$Lに保存する \n
 * 本関数で確保した領域はLGraphQuit()で解放する \n
 *
 * @param	void*		pHandle \n
 *							I : ハンドル \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
BOOL LGraphInit( void* pHandle )
{
	PPANEL_USER_DLL				pudData					= NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal				= NULL;
	FILE*						fp						= NULL;	
	BOOL						bHistory				= FALSE;
	TCHAR						szFilePath[_MAX_PATH]	= { 0 };
	TCHAR						szMode[2 + 1]			= { 0 };
	long						lAddress				= 0;
	short						nDataSize				= 0;	
	int							i,j						= 0;
	ULONG						ulTop					= 0;
	ULONG						ulMax					= 0;
	
	///LGraph.cfg関連
	char						LGraphHead[LGRAH_HEADCHAR_SIZE + sizeof( PANEL_SAVEGRAPH_HEAD_RUN )] = { 0 };	
	PPANEL_SAVEGRAPH_HEAD_RUN	pLGraphSaveHead			= NULL;	
	PPANEL_LGRAPH_GROUP			pLGraphGroup			= NULL;
	
	///$L関連
	char						LGraphHead_SRAM[LGRAH_HEADCHAR_SIZE + sizeof( PANEL_SAVEGRAPH_HEAD_RUN )] = { 0 };	
	PPANEL_SAVEGRAPH_HEAD_RUN	pLGraphSaveHead_SRAM	= NULL;	

	///parameter check
	if( !pHandle ){ goto INIT_ERR; }

	pudData		= ( PPANEL_USER_DLL )pHandle;
#ifdef _LINUX
	pprgGlobal	= pudData->getprgGlobal();
#else
	pprgGlobal	= pudData->pprgGlobal;
#endif
	if( !pprgGlobal ){ goto INIT_ERR; }

	///ｸﾞﾛｰﾊﾞﾙ情報内の折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ情報を初期化
	for( i = 0; i < MAX_LGRAPH_GROUP; i++ ){
#ifdef _LINUX
		pprgGlobal->setlgraphinfo( i, 0 );
		pprgGlobal->setlgraphgroupaddress( i, 0 );
#else
		pprgGlobal->pLGraphLine[i] = 0;
		pprgGlobal->lLGraphAddress[i] = 0;
#endif
	}

#ifdef _LINUX
	_stprintf( szFilePath, _T("%s/%s"), LGRAPH_PATH, LGRAPH_PATH_FNAME );
#else  /* _LINUX */
	_stprintf( szFilePath, _T("%s\\%s"), IPSSGetProjectPath( pHandle ), LGRAPH_PATH_FNAME );
#endif /* _LINUX */
	
	//========================================================================================
	//  [NSV3 Porting] : File path for data access
	//========================================================================================
	///LGraph.cfgが無ければ無処理.ｴﾗｰとしない
	if( access( (char*)szFilePath, 0 ) != 0 ){ return TRUE; }			//[NSV3 Porting]

	_stprintf( szMode, _T("rb") );
	fp = IPSSfopen( szFilePath, szMode );
	if( !fp ){ goto INIT_ERR; }

	///折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ識別情報をﾍｯﾀﾞにｾｯﾄ
	LGraphHead[0] = 'L';
	LGraphHead[1] = 'G';
	LGraphHead[2] = 'R';
	LGraphHead[3] = 'A';
	LGraphHead[4] = 'P';
	LGraphHead[5] = 'H';

	///ﾍｯﾀﾞ読出し
	pLGraphSaveHead = ( PPANEL_SAVEGRAPH_HEAD_RUN )&LGraphHead[LGRAH_HEADCHAR_SIZE];
#ifdef SH_4
	if( get_PANEL_SAVEGRAPH_HEAD( pLGraphSaveHead, fp ) != 1 )
#else  /* SH_4 */
	if( IPSSfread( pLGraphSaveHead, sizeof( PANEL_SAVEGRAPH_HEAD ), 1, fp ) != 1 )
#endif /* SH_4 */
	{
		fclose( fp );
		fp = NULL;
		goto INIT_ERR;
	}
#ifdef CPU_BIGEND
	chg_PANEL_SAVEGRAPH_HEAD( pLGraphSaveHead );	
#endif /* CPU_BIGEND */

	for( i = 0; i < pLGraphSaveHead->wNum; i++ ){		
		///ｸﾞﾙｰﾌﾟ管理情報格納領域確保
		pLGraphGroup = ( PPANEL_LGRAPH_GROUP )LGRAPH_MEM_ALLOC( 1, sizeof( PANEL_LGRAPH_GROUP ) );		
		if( !pLGraphGroup ){
			fclose( fp );
			fp = NULL;
			goto INIT_ERR;
		}

		///ｸﾞﾙｰﾌﾟ情報格納領域確保
		pLGraphGroup->pGroup = ( PPANEL_SAVEGRAPH_GROUP_RUN )LGRAPH_MEM_ALLOC( 1, sizeof( PANEL_SAVEGRAPH_GROUP_RUN ) );		
		if( !pLGraphGroup->pGroup ){
			fclose( fp );
			fp = NULL;
			goto INIT_ERR;
		}

		///ｸﾞﾙｰﾌﾟ情報取得
#ifdef SH_4
		if( get_PANEL_SAVEGRAPH_GROUP( pLGraphGroup->pGroup, fp ) != 1 )			
#else  /* SH_4 */
		if( IPSSfread( pLGraphGroup->pGroup, sizeof( PANEL_SAVEGRAPH_GROUP ), 1, fp ) != 1 )
#endif /* SH_4 */
		{
			fclose( fp );
			fp = NULL;
			goto INIT_ERR;
		}
#ifdef CPU_BIGEND
		chg_PANEL_SAVEGRAPH_GROUP( pLGraphGroup->pGroup );
#endif /* CPU_BIGEND */

		///履歴を残すｸﾞﾙｰﾌﾟかﾁｪｯｸ
		if( !bHistory ){
			if( pLGraphGroup->pGroup->lHistory ){ bHistory = TRUE; }
		}

		///線情報,線拡張情報格納領域確保
		if( pLGraphGroup->pGroup->wLineCnt ){
			pLGraphGroup->pLgline = ( PPARTS_LGLINE_RUN )LGRAPH_MEM_ALLOC( pLGraphGroup->pGroup->wLineCnt, sizeof( PARTS_LGLINE_RUN ) );
			pLGraphGroup->pLglineOption = ( PPARTS_LGLINE_OPTION_RUN )LGRAPH_MEM_ALLOC( pLGraphGroup->pGroup->wLineCnt, sizeof( PARTS_LGLINE_OPTION_RUN ) );
			if( !pLGraphGroup->pLgline || !pLGraphGroup->pLglineOption ){
				fclose( fp );
				fp = NULL;
				goto INIT_ERR;
			}
			///線情報,線拡張情報取得
			for( j = 0; j < pLGraphGroup->pGroup->wLineCnt; j++ ){
				///線情報取得
#ifdef SH_4
				if( get_PARTS_LGLINE( &pLGraphGroup->pLgline[j], fp ) != 1 )
#else	/* SH_4 */
				if( IPSSfread( &pLGraphGroup->pLgline[j], sizeof( PARTS_LGLINE ), 1, fp ) != 1 )
#endif	/* SH_4 */
				{
					fclose( fp );
					fp = NULL;				
					goto INIT_ERR;
				}
#ifdef CPU_BIGEND
				chg_PARTS_LGLINE( &pLGraphGroup->pLgline[j] );
#endif /* CPU_BIGEND */

				///拡張情報取得
#ifdef SH_4
				if( get_PARTS_LGLINE_OPTION( &pLGraphGroup->pLglineOption[j], fp ) != 1 )
#else  /* SH_4 */
				if( IPSSfread( &pLGraphGroup->pLglineOption[j], sizeof( PARTS_LGLINE_OPTION ), 1, fp ) != 1 )
#endif
				{
					fclose( fp );
					fp = NULL;
					goto INIT_ERR;
				}
#ifdef CPU_BIGEND
				chg_PARTS_LGLINE_OPTION( &pLGraphGroup->pLglineOption[j] );
#endif /* CPU_BIGEND */
			}
		}

		///ｸﾞﾛｰﾊﾞﾙ情報にｸﾞﾙｰﾌﾟ管理情報をｾｯﾄ
#ifdef _LINUX
		pprgGlobal->setlgraphinfo( pLGraphGroup->pGroup->wNum, pLGraphGroup );
#else
		pprgGlobal->pLGraphLine[pLGraphGroup->pGroup->wNum] = pLGraphGroup;
#endif
	}

	IPSSfclose( fp );
	fp = NULL;

	///$Lに履歴を残すｸﾞﾙｰﾌﾟがなければ,$Lを操作しない
	if( !bHistory ){ return TRUE; }

	///$Lに保持するﾃﾞｰﾀが折れ線ｸﾞﾗﾌでない場合は,$Lを操作しない
	if( IPSSGetUseSRAM( pHandle ) != SAVEDATATYPE_LGRAPH ){ return TRUE; }

	///$L内のｸﾞﾙｰﾌﾟ情報を保持する位置を求める
	lAddress = LGRAH_HEADCHAR_SIZE + sizeof( PANEL_SAVEGRAPH_HEAD_RUN );
	for( i = 0; i < MAX_LGRAPH_GROUP; i++ ){
#ifdef _LINUX
		pLGraphGroup = pprgGlobal->getlgraphinfo( i );
		if( !pLGraphGroup ){ continue; }
		if( pLGraphGroup->pGroup->lHistory == 0 ){ continue; }
		pprgGlobal->setlgraphgroupaddress( i, lAddress );
#else
		pLGraphGroup = pprgGlobal->pLGraphLine[i];
		if( !pLGraphGroup ){ continue; }
		if( pLGraphGroup->pGroup->lHistory == 0 ){ continue; }
		pprgGlobal->lLGraphAddress[i] = lAddress;
#endif		
		if( LGRAPH_NUMTYPE_1WORD( pLGraphGroup->pGroup->wNumType ) ){		///格納形式1ﾜｰﾄﾞ
			nDataSize = sizeof( WORD );
		}else{																///格納形式2ﾜｰﾄﾞ
			nDataSize = sizeof( DWORD );
		}
		///ｱﾄﾞﾚｽ = ｸﾞﾙｰﾌﾟ情報＋線数×履歴数×ﾃﾞｰﾀｻｲｽﾞ×ﾓﾆﾀ点数
		lAddress += sizeof( PANEL_SAVEGRAPH_GROUP_RUN ) +
					pLGraphGroup->pGroup->wLineCnt * pLGraphGroup->pGroup->lHistory * nDataSize * pLGraphGroup->pGroup->wMonitor;
		
		///$Lに保持する折れ線ｸﾞﾗﾌﾃﾞｰﾀの容量を計算する
		ulMax = lAddress;
	}

	///$L使用領域の設定,$Lに保持している情報との比較は本体RUNのみ行う
#ifdef _LINUX
	///折れ線ｸﾞﾗﾌが使用する$Lの領域を設定
	ulTop = 0;	///先頭位置はPNLInfoSRAM_L()内で決定するため指定不要
	PNLInfoSRAM_L( pHandle, LLGRAPH_LOG_NO, &ulTop, &ulMax, 1 );
#endif

#ifdef _LINUX
	///$Lに保持されているﾍｯﾀﾞ情報を取得
	LGraphMemAccess( pHandle, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_ACCESS_LOAD, LGRAPH_MEM_HEAD, LGraphHead_SRAM );	
	pLGraphSaveHead_SRAM = ( PPANEL_SAVEGRAPH_HEAD_RUN )&LGraphHead_SRAM[LGRAH_HEADCHAR_SIZE];

	///$Lに保持している情報と一致するかﾁｪｯｸ
	if( ( memcmp( LGraphHead, LGraphHead_SRAM, LGRAH_HEADCHAR_SIZE ) )		||	///識別情報
		( pLGraphSaveHead->wVersion	!= pLGraphSaveHead_SRAM->wVersion )		||	///ﾊﾞｰｼﾞｮﾝ
		( pLGraphSaveHead->wNum		!= pLGraphSaveHead_SRAM->wNum )			){	///ｸﾞﾙｰﾌﾟ数
#endif
		///LGraph.cfgからﾛｰﾄﾞした情報を$Lに書き出す
		LGraphMemAccess( pHandle, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_ACCESS_SAVE, LGRAPH_MEM_HEAD, LGraphHead );
		for( i = 0; i < MAX_LGRAPH_GROUP; i++ ){
#ifdef _LINUX
			pLGraphGroup = pprgGlobal->getlgraphinfo( i );
#else
			pLGraphGroup = pprgGlobal->pLGraphLine[i];
#endif
			///履歴保存するｸﾞﾙｰﾌﾟのみ$Lに書き出す
			if( pLGraphGroup && pLGraphGroup->pGroup->lHistory ){
				pLGraphGroup->pGroup->lPos	= -1;
				pLGraphGroup->pGroup->nRing = 0;
				LGraphMemAccess( pHandle, i, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_ACCESS_SAVE, LGRAPH_MEM_GROUP, pLGraphGroup->pGroup );
			}
		}
#ifdef _LINUX
	}
#endif

	return TRUE;


INIT_ERR:

	if( pLGraphGroup ){
		LGRAPH_MEM_FREE( pLGraphGroup->pGroup );
		LGRAPH_MEM_FREE( pLGraphGroup->pLgline );
		LGRAPH_MEM_FREE( pLGraphGroup->pLglineOption );
		LGRAPH_MEM_FREE( pLGraphGroup );
	}

	for( i = 0; i < MAX_LGRAPH_GROUP; i++ ){
#ifdef _LINUX
		pLGraphGroup = pprgGlobal->getlgraphinfo( i );
#else
		pLGraphGroup = pprgGlobal->pLGraphLine[i];
#endif
		if( pLGraphGroup ){
			LGRAPH_MEM_FREE( pLGraphGroup->pGroup );
			LGRAPH_MEM_FREE( pLGraphGroup->pLgline );
			LGRAPH_MEM_FREE( pLGraphGroup->pLglineOption );
			LGRAPH_MEM_FREE( pLGraphGroup );
		}
	}

	return FALSE;
}

