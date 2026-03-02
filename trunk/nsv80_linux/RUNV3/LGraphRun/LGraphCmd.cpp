// @(h) LGraphCmd.cpp 
/*
//
//	折れ線グラフグループ情報に対する要求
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

#ifdef	_LINUX
#define DllExport
#else /*_LINUX */
#define DllExport    __declspec( dllexport )
#endif /*_LINUX */

///////////////////////////////////////////////////////////////////////////////
/**
 * LGraphCmd \n
 * 折れ線グラフグループ情報に対する要求 \n
 * 各要求を解析し要求に合った処理を行う \n
 *
 * @param	void*				pHandle \n
 *									I : ハンドル \n
 * @param	short				message \n
 *									I : 要求 \n
 *									LGRAPH_COMMAND_INIT				: 折れ線グラフ情報初期化要求			\n
 *									LGRAPH_COMMAND_QUIT				: 折れ線グラフ情報終了要求				\n
 *									LGRAPH_COMMAND_SAVE				: 折れ線グラフ情報$L保存要求			\n
 *									LGRAPH_COMMAND_LOAD				: 折れ線グラフ情報$L読出要求			\n
 *									LGRAPH_COMMAND_UPDATE			: 折れ線グラフ情報$L更新要求			\n
 *									LGRAPH_COMMAND_CLEAR			: 折れ線グラフ情報$Lクリア要求			\n
 *									LGRAPH_COMMAND_GET_GROUPINFO	: 折れ線グラフグループ情報取得要求		\n
 *									LGRAPH_COMMAND_GET_LINEINFO		: 折れ線グラフ線情報取得要求			\n
 * @param	void*				 pParam \n
 *							I : 要求付加情報(PPANEL_LGRAPH_PARAMにキャストして使用) \n
 * @param	void*				 pResult \n
 *							O : 結果(PPANEL_LGRAPH_PARAMにキャストして使用) \n
 * @return	BOOL \n
 *				TRUE : 要求を処理した \n
 *				FALSE: 要求を処理できない \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
DllExport BOOL LGraphCmd( void* pHandle, short message, void* pParam, void* pResult )
{
	BOOL						bResult					= FALSE;
	PPANEL_USER_DLL				pudData					= NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal				= NULL;	
	PPANEL_LGRAPH_PARAM			pLGraphParam			= NULL;
	PPANEL_LGRAPH_PARAM			pLGraphResult			= NULL;

	///parameter check
	if( !pHandle ){ return FALSE; }

	pudData		= ( PPANEL_USER_DLL )pHandle;
#ifdef _LINUX
	pprgGlobal	= pudData->getprgGlobal();
#else
	pprgGlobal	= pudData->pprgGlobal;
#endif
	if( !pprgGlobal ){ return FALSE; }

	pLGraphParam	= ( PPANEL_LGRAPH_PARAM )pParam;
	pLGraphResult	= ( PPANEL_LGRAPH_PARAM )pResult;

	switch( message ){
	case LGRAPH_COMMAND_INIT :				///初期化
		bResult = LGraphInit( pHandle );
		break;
	case LGRAPH_COMMAND_QUIT :				///終了
		bResult = LGraphQuit( pHandle );
		break;
	case LGRAPH_COMMAND_SAVE :				///$L書出
		if( !pLGraphParam ){ return FALSE; }
		bResult = LGraphMemAccess( pHandle, pLGraphParam->wGroup, pLGraphParam->wLine, pLGraphParam->lIndex,
										LGRAPH_ACCESS_SAVE, pLGraphParam->nMode, pLGraphParam->pData );
		break;
	case LGRAPH_COMMAND_LOAD :				///$L読出
		if( !pLGraphParam || !pLGraphResult ){ return FALSE; }
		bResult = LGraphMemAccess( pHandle, pLGraphParam->wGroup, pLGraphParam->wLine, pLGraphParam->lIndex,
										LGRAPH_ACCESS_LOAD, pLGraphParam->nMode, pLGraphResult->pData );
		break;
	case LGRAPH_COMMAND_CLEAR :				///$Lｸﾘｱ
		if( !pLGraphParam ){ return FALSE; }
		bResult = LGraphMemClear( pHandle, pLGraphParam->wGroup );
		break;
	case LGRAPH_COMMAND_UPDATE :			///$L更新
		if( !pLGraphParam ){ return FALSE; }		 
		bResult = LGraphMemUpdate( pHandle, pLGraphParam->wGroup, pLGraphParam->wLine, ( void** )pLGraphParam->pData );
		break;
	case LGRAPH_COMMAND_GET_GROUPINFO :		///ｸﾞﾙｰﾌﾟ情報取得
		if( !pLGraphParam || !pLGraphResult ){ return FALSE; }
		bResult = LGraphGetGroupInfo( pHandle, pLGraphParam->wGroup, ( PPANEL_SAVEGRAPH_GROUP_RUN )pLGraphResult->pData );
		break;
	case LGRAPH_COMMAND_GET_LINEINFO :		///線情報取得
		if( !pLGraphParam || !pLGraphResult ){ return FALSE; }
		bResult = LGraphGetLineInfo( pHandle, pLGraphParam->wGroup, pLGraphParam->wLine,
										( PPARTS_LGLINE_RUN )pLGraphParam->pData, ( PPARTS_LGLINE_OPTION_RUN )pLGraphResult->pData );
		break;		

	}

	return bResult;
}


