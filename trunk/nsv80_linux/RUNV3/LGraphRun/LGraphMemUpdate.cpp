// @(h) LGraphMemUpdate.cpp 
/*
//
//	折れ線グラフグループ情報$L保存処理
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
 * LGraphMemUpdate \n
 * 折れ線グラフグループ情報$L更新処理 \n
 * 最新履歴データ位置(lPos),リングフラグ(nRing)についても更新する \n
 *
 * @param	void*			pHandle \n
 *								I : ハンドル \n
 * @param	WORD			wGroup \n
 *								I : グループ番号 \n
 * @param	WORD			wLine \n
 *								I : 線番号 \n
 * @param	void**			ppData \n
 *								I : 保存するグラフデータ \n
 *									ppData[0]:線1のグラフデータ, ppData[1]:線2のグラフデータ, ... \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
BOOL LGraphMemUpdate( void* pHandle, WORD wGroup, WORD wLine, void** pData )
{
	PPANEL_USER_DLL				pudData					= NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal				= NULL;
	PPANEL_LGRAPH_GROUP			pLGraphGroup			= NULL;
	PANEL_SAVEGRAPH_GROUP_RUN	LGraphGroup				= { 0 };
	char**						pcData					= NULL;	
	int							i						= 0;
	BOOL						bResult					= FALSE;

	///parameter check
	if( !pHandle ){ return FALSE; }

	///不正なｸﾞﾙｰﾌﾟを指定した場合ｴﾗｰ
	if( wGroup >= MAX_LGRAPH_GROUP ){ return FALSE; }

	pudData		= ( PPANEL_USER_DLL )pHandle;
#ifdef _LINUX
	pprgGlobal	= pudData->getprgGlobal();
#else
	pprgGlobal	= pudData->pprgGlobal;
#endif
	if( !pprgGlobal ){ return FALSE; }

	///$Lに保持するﾃﾞｰﾀが折れ線ｸﾞﾗﾌでない場合は無処理
	if( IPSSGetUseSRAM( pHandle ) != SAVEDATATYPE_LGRAPH ){ return FALSE; }

	///ｸﾞﾙｰﾌﾟ有無判断
	if( wGroup >= MAX_LGRAPH_GROUP ){ return FALSE; }
#ifdef _LINUX
	pLGraphGroup = pprgGlobal->getlgraphinfo( wGroup );
	if( !pLGraphGroup ){ return FALSE; }	
#else
	pLGraphGroup = pprgGlobal->pLGraphLine[wGroup];
	if( !pLGraphGroup ){ return FALSE; }	
#endif

	///履歴を行うｸﾞﾙｰﾌﾟか判断
	if( !pLGraphGroup->pGroup->lHistory ){ return FALSE; }

	///$Lからｸﾞﾙｰﾌﾟ情報読出し
	bResult = LGraphMemAccess( pHandle, wGroup, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_ACCESS_LOAD, LGRAPH_MEM_GROUP, &LGraphGroup );
	if( !bResult ){ return FALSE; }

	///最新ﾃﾞｰﾀ位置更新
	LGraphGroup.lPos++;
	if( LGraphGroup.lPos >= LGraphGroup.lHistory ){
		LGraphGroup.nRing	= 1;
		LGraphGroup.lPos	= 0;
	}
	
	///$Lにｸﾞﾙｰﾌﾟ情報書出し
	bResult = LGraphMemAccess( pHandle, wGroup, LGRAPH_NOT_USE, LGRAPH_NOT_USE, LGRAPH_ACCESS_SAVE, LGRAPH_MEM_GROUP, &LGraphGroup );
	if( !bResult ){ return FALSE; }

	///$Lにｸﾞﾗﾌﾃﾞｰﾀ書出し
	pcData = ( char** )pData;
	for( i = 0; i < LGraphGroup.wLineCnt; i++ ){
		bResult = LGraphMemAccess( pHandle, wGroup, i, LGraphGroup.lPos, LGRAPH_ACCESS_SAVE, LGRAPH_MEM_DATA, pcData[i] );
		if( !bResult ){ return FALSE; }
	}

	return TRUE;	

}

