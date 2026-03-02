// @(h) LGraphGetLineInfo.cpp 
/*
//
//	折れ線グラフグループ線情報取得処理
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

///////////////////////////////////////////////////////////////////////////////
/**
 * LGraphGetLineInfo \n
 * 折れ線グラフグループ線情報取得処理 \n
 *
 * @param	void*						pHandle \n
 *											I : ハンドル \n
 * @param	WORD						wGroup \n
 *											I : グループ番号 \n
 * @param	WORD						wLine \n
 *											I : 線番号 \n
 * @param	PPARTS_LGLINE_RUN			pLgline \n
 *											O : 線情報 \n
 *												PPARTS_LGLINE_RUN構造体分のバッファが必要 \n
 * @param	PPARTS_LGLINE_OPTION_RUN	pLglineOption \n
 *											O : 線拡張情報 \n
 *												PPARTS_LGLINE_OPTION_RUN構造体分のバッファが必要 \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
BOOL LGraphGetLineInfo( void* pHandle, WORD wGroup, WORD wLine, PPARTS_LGLINE_RUN pLgline, PPARTS_LGLINE_OPTION_RUN pLglineOption )
{
	PPANEL_USER_DLL				pudData					= NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal				= NULL;
	PPANEL_LGRAPH_GROUP			plGraphGroup			= NULL;
	
	///parameter check
	if( !pHandle || !pLgline || !pLglineOption ){ return FALSE; }

	pudData		= ( PPANEL_USER_DLL )pHandle;
#ifdef _LINUX
	pprgGlobal	= pudData->getprgGlobal();
#else
	pprgGlobal	= pudData->pprgGlobal;
#endif
	if( !pprgGlobal ){ return FALSE; }

	///不正なｸﾞﾙｰﾌﾟを指定した場合ｴﾗｰ
	if( wGroup >= MAX_LGRAPH_GROUP ){ return FALSE; }

	///折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ情報取得
#ifdef _LINUX
	plGraphGroup = pprgGlobal->getlgraphinfo( wGroup );
#else
	plGraphGroup = pprgGlobal->pLGraphLine[wGroup];	
#endif
	if( !plGraphGroup ){ return FALSE; }

	///不正な線番号を指定した場合ｴﾗｰ
	if( wLine >= plGraphGroup->pGroup->wLineCnt ){ return FALSE; }	

	///線情報,線拡張情報取得
	memcpy( pLgline, &plGraphGroup->pLgline[wLine], sizeof( PARTS_LGLINE_RUN ) );
	memcpy( pLglineOption, &plGraphGroup->pLglineOption[wLine], sizeof( PARTS_LGLINE_OPTION_RUN ) );
	
	return TRUE;

}

