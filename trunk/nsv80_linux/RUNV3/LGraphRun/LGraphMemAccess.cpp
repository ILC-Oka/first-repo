// @(h) LGraphMemAccess.cpp 
/*
//
//	折れ線グラフグループ情報$L読出処理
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

///***** 仮想$L(折れ線ｸﾞﾗﾌ) *****///
#ifndef _LINUX
#define SMEM_OM_L			4					///$L識別番号
#define SRAM_LGRAPH_SIZE	309468				///仮想$Lのｻｲｽﾞ
static BYTE SRAM_LGraph[SRAM_LGRAPH_SIZE];		///仮想$L

/////////////////////////////////////////////////////////////////////////////
/**
 * VLA_EvntRead \n
 * $Lからの読出し処理 \n
 * テストランには$Lが存在しないため,仮想$L(SRAM_LGraph)からの読出しを行う \n
 *
 * @param	ULONG	ulMtype		I:イベ ントメモリ種別（$B=0,$W=1,$SB=2,$SW=3,$L=4,$TR=5,MON_$B=6,MON_$W=7）\n
 *								(未使用) \n
 * @param	ULONG	ulTop		I:先頭アドレス位置(CH指定) \n
 * @param	ULONG	ulNum		I:読み出しＣＨ数 \n
 * @param	PSHORT	psValue		O:読み出し結果を保存する領域のポインタ \n
 *
 * @return	SHORT	-1 : 読出し異常（エラーメッセージ表示有り）\n
 *					0 : 読出し異常（エラーメッセージ表示無し）\n
 *					他 : 正常終了（読出しバイト数）\n
 *
 */
SHORT VLA_EvntRead( ULONG ulMtype, ULONG ulTop, ULONG ulNum, PSHORT psValue )
{
	///parameter check
	if( !psValue ){ return 0; }
	if( ulTop * sizeof( short ) +  ulNum * sizeof( short ) > SRAM_LGRAPH_SIZE ){ return 0; }
	
	memcpy( psValue, &SRAM_LGraph[ulTop * sizeof( short )], ulNum * sizeof( short ) );
	return ( signed )( ulNum * sizeof( short ) );
}

/////////////////////////////////////////////////////////////////////////////
/**
 * VLA_EvntWrite \n
 * $Lへの書出し処理 \n
 * テストランには$Lが存在しないため,仮想$L(SRAM_LGraph)への書出しを行う \n
 *
 * @param	ULONG	ulMtype		I:イベ ントメモリ種別（$B=0,$W=1,$SB=2,$SW=3,$L=4,$TR=5,MON_$B=6,MON_$W=7）\n
 *								(未使用) \n
 * @param	ULONG	ulTop		I:先頭アドレス位置(CH指定) \n
 * @param	ULONG	ulNum		I:書き出しＣＨ数 \n
 * @param	PSHORT	psValue		O:書き込み内容を格納する領域のポインタ \n
 *
 * @return	SHORT	-1 : 書込み異常（エラーメッセージ表示有り）\n
 *					0 : 書込み異常（エラーメッセージ表示無し）\n
 *					他 : 正常終了（書込みバイト数）\n
 *
 */
SHORT VLA_EvntWrite( ULONG ulType, ULONG ulTop, ULONG ulNum, PSHORT psSend )
{
	///parameter check
	if( !psSend ){ return 0; }
	if( ulTop * sizeof( short ) +  ulNum * sizeof( short ) > SRAM_LGRAPH_SIZE ){ return 0; }
	
	memcpy( &SRAM_LGraph[ulTop * sizeof( short )], psSend, ulNum * sizeof( short ) );
	return ( signed )( ulNum * sizeof( short ) );
}

#endif


///////////////////////////////////////////////////////////////////////////////
/**
 * LGraphMemAccess \n
 * 折れ線グラフグループ情報$L書出/読出処理 (NSV62で新規作成)\n
 *
 * @param	void*		pHandle \n
 *							I : ハンドル \n
 * @param	WORD		wGroup \n
 *							I : グループ番号 \n
 *								LGRAPH_MEM_GROUP指定時に使用 \n
 *								LGRAPH_MEM_DATA指定時に使用 \n
 * @param	WORD			wLine \n
 *								I : 線番号 \n
 *								LGRAPH_MEM_DATA指定時に使用 \n
 * @param	long		lIndex \n
 *							I : グラフデータ番号 \n
 *								LGRAPH_MEM_DATA指定時に使用 \n
 * @param	short		nAccess \n
 *							I : アクセスモード \n
 *								I : LGRAPH_ACCESS_LOAD	: ロード \n
 *								I : LGRAPH_ACCESS_SAVE	: セーブ \n
 * @param	short		nMode \n
 *								I : モード \n
 *									LGRAPH_MEM_HEAD		: ヘッダ情報書出/読出	\n
 *									LGRAPH_MEM_GROUP	: グループ情報書出/読出	\n
 *									LGRAPH_MEM_DATA		: グラフデータ書出/読出	\n
 * @param	void*			pData \n
 *								O : 書出/読出情報 \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
BOOL LGraphMemAccess( void* pHandle, WORD wGroup, WORD wLine, long lIndex, short nAccess, short nMode, void* pData )
{
	PPANEL_USER_DLL				pudData					= NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal				= NULL;
	PPANEL_LGRAPH_GROUP			pLGraphGroup			= NULL;
	PANEL_SAVEGRAPH_GROUP_RUN	LGraphGroup				= { 0 };
	ULONG						ulLGraphTop				= 0;
	ULONG						ulTop					= 0;	
	ULONG						ulMax					= 0;
	ULONG						ulNum					= 0;
	short						nDataSize				= 0;
	long						lAddress				= 0;
	
	///parameter check
	if( !pHandle ){ return FALSE; }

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
	if( nMode == LGRAPH_MEM_GROUP || nMode == LGRAPH_MEM_DATA ){
		if( wGroup >= MAX_LGRAPH_GROUP ){ return FALSE; }
#ifdef _LINUX
		pLGraphGroup = pprgGlobal->getlgraphinfo( wGroup );
		if( !pLGraphGroup ){ return FALSE; }		
#else
		pLGraphGroup = pprgGlobal->pLGraphLine[wGroup];
		if( !pLGraphGroup ){ return FALSE; }		
#endif
		if( !pLGraphGroup->pGroup->lHistory ){ return FALSE; }
	}

#ifdef _LINUX
	///$L内の折れ線ｸﾞﾗﾌ情報保持ｱﾄﾞﾚｽ取得
	PNLInfoSRAM_L( pHandle, LLGRAPH_LOG_NO, &ulTop, &ulMax, 0 );
	if( ulTop == 0 ){ return FALSE; }
#endif

	///ﾍｯﾀﾞ情報ｱｸｾｽ
	if( nMode == LGRAPH_MEM_HEAD ){
		ulNum = ( LGRAH_HEADCHAR_SIZE + sizeof( PANEL_SAVEGRAPH_HEAD_RUN ) ) / sizeof( short );

	///ｸﾞﾙｰﾌﾟ情報ｱｸｾｽ
	}else if( nMode == LGRAPH_MEM_GROUP ){
#ifdef _LINUX
		lAddress = pprgGlobal->getlgraphgroupaddress( wGroup );
#else
		lAddress = pprgGlobal->lLGraphAddress[wGroup];
#endif
		ulTop += lAddress / sizeof( short );
		ulNum = sizeof( PANEL_SAVEGRAPH_GROUP_RUN ) / sizeof( short );
		
	///ｸﾞﾗﾌﾃﾞｰﾀｱｸｾｽ
	}else if( nMode == LGRAPH_MEM_DATA ){
#ifdef _LINUX
		lAddress = pprgGlobal->getlgraphgroupaddress( wGroup );
#else
		lAddress = pprgGlobal->lLGraphAddress[wGroup];
#endif
		if( !LGraphGetGroupInfo( pHandle, wGroup, &LGraphGroup ) ){ return FALSE; }
		if( wLine >= LGraphGroup.wLineCnt ){ return FALSE; }

		if( LGRAPH_NUMTYPE_1WORD( LGraphGroup.wNumType ) ){		///格納形式1ﾜｰﾄﾞ
			nDataSize = sizeof( WORD );
		}else{													///格納形式2ﾜｰﾄﾞ
			nDataSize = sizeof( DWORD );
		}
#ifdef _LINUX
		lAddress = pprgGlobal->getlgraphgroupaddress( wGroup );
#else
		lAddress = pprgGlobal->lLGraphAddress[wGroup];
#endif
		lAddress += sizeof( PANEL_SAVEGRAPH_GROUP_RUN );
		lAddress += wLine * LGraphGroup.wMonitor * nDataSize * LGraphGroup.lHistory;
		lAddress += lIndex * LGraphGroup.wMonitor * nDataSize;

		ulTop += lAddress / sizeof( short );
		ulNum = LGraphGroup.wMonitor * nDataSize / sizeof( short );

	///不正な要求
	}else{
		return FALSE;
	}

	if( nAccess == LGRAPH_ACCESS_LOAD ){
		VLA_EvntRead( SMEM_OM_L, ulTop, ulNum, ( short* )pData );
	}else{ ///nAccess == LGRAPH_ACCESS_SAVE
		VLA_EvntWrite( SMEM_OM_L, ulTop, ulNum, ( short* )pData );
	}	

	return TRUE;

}
