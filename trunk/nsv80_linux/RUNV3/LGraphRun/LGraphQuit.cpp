// @(h) LGraphQuit.cpp 
/*
//
//	折れ線グラフグループ情報終了処理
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
 * LGraphQuit \n
 * 折れ線グラフ情報終了処理 \n
 * 折れ線グラフ情報を破棄する \n
 *
 * @param	void*		pHandle \n
 *							I : ハンドル \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
BOOL LGraphQuit( void* pHandle )
{
	PPANEL_USER_DLL				pudData					= NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal				= NULL;
	PPANEL_LGRAPH_GROUP			plGraphGroup			= NULL;
	int							i						= 0;

	///parameter check
	if( !pHandle ){ return FALSE; }

	pudData		= ( PPANEL_USER_DLL )pHandle;
#ifdef _LINUX
	pprgGlobal	= pudData->getprgGlobal();
#else
	pprgGlobal	= pudData->pprgGlobal;
#endif
	if( !pprgGlobal ){ return FALSE; }

	for( i = 0; i < MAX_LGRAPH_GROUP; i++ ){
#ifdef _LINUX
		plGraphGroup = pprgGlobal->getlgraphinfo( i );
#else
		plGraphGroup = pprgGlobal->pLGraphLine[i];
#endif		
		if( plGraphGroup ){
			///ｸﾞﾙｰﾌﾟ情報格納領域解放
			LGRAPH_MEM_FREE( plGraphGroup->pGroup );
			///線情報格納領域解放
			LGRAPH_MEM_FREE( plGraphGroup->pLgline );
			///線拡張情報格納領域解放
			LGRAPH_MEM_FREE( plGraphGroup->pLglineOption );
			///ｸﾞﾙｰﾌﾟ管理情報格納領域解放
			LGRAPH_MEM_FREE( plGraphGroup );
		}
	}

	return TRUE;
}

