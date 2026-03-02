// @(h) LGraphGetGroupInfo.cpp 
/*
//
//	折れ線グラフグループ情報取得処理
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
 * LGraphGetGroupInfo \n
 * 折れ線グラフグループ情報取得処理 \n
 * 履歴数が｢1｣以上	:$Lから取得する \n
 * 履歴数が｢0｣		:メインメモリから取得する \n
 *
 * @param	void*						pHandle \n
 *											I : ハンドル \n
 * @param	WORD						wGroup \n
 *											I : グループ番号 \n
 * @param	PPANEL_SAVEGRAPH_GROUP_RUN	pGroup \n
 *											O : グループ情報 \n
 *												PANEL_SAVEGRAPH_GROUP_RUN構造体分のバッファが必要 \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
BOOL LGraphGetGroupInfo( void* pHandle, WORD wGroup, PPANEL_SAVEGRAPH_GROUP_RUN	pGroup )
{
	PPANEL_USER_DLL				pudData					= NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal				= NULL;
	PPANEL_LGRAPH_GROUP			plGraphGroup			= NULL;
	
	///parameter check
	if( !pHandle || !pGroup ){ return FALSE; }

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

	///ﾒﾓﾘ上に展開されているｸﾞﾙｰﾌﾟ情報をｺﾋﾟｰ
	memcpy( pGroup, plGraphGroup->pGroup, sizeof( PANEL_SAVEGRAPH_GROUP_RUN ) );
	///$Lにｸﾞﾙｰﾌﾟ情報がある場合(履歴を行うｸﾞﾙｰﾌﾟ)は,$Lから取得
	if( plGraphGroup->pGroup->lHistory ){
		LGraphMemAccess( pHandle, wGroup, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_ACCESS_LOAD, LGRAPH_MEM_GROUP, pGroup );
	}

	return TRUE;

}

