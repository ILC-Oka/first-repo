// @(h) MBLfunc.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

/**
 * MBLAllocNoneの説明 \n
 * 無処理機能情報の格納領域を確保する関数 \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 * @return	void* : 確保した領域のポインタ \n
 *
 * @see	GetInfo \n
 */
void* MBLAllocNone( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_NONE_RUN ) );
}

/**
 * MBLLoadNonの説明 \n
 * 無処理機能情報の読出しを行なうために呼ばれる関数 \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 * @param PPANEL_MULTI_FUNC_NONE_RUN pNone I:無処理機能情報(ラン)のポインタ \n
 * @param file*					fp		I:ファイルポインタ \n
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLGetMultiFuncInfo \n
 */
long MBLLoadNone( void* pHandle, void* pNone, FILE* fp )			
{
	ASSERT(pNone != NULL);

	// ファイルから無処理機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_NONE(pNone, fp) != 1) {
#else /* SH_4 */
	if( MBLLoadStruct( pNone, sizeof( PANEL_MULTIFUNC_NONE_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// 無処理機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_NONE(pNone);
#endif /* CPU_BIGEND */

	return 0;
}

void MBLSetAddressNone( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncNoneの説明 \n
 * 無処理機能処理 \n
 *
 * @param void*					pHandle			I:部品ハンドル \n
 * @param void*					pData			I:部品情報 \n
 * @param short					nSynchronized	I:書込方法 \n
 *
 * @return	正常終了		0x08000000 \n
 *
 * @see	MBL_IPPIOnRefresh \n
 */
MBLRESULT MBLFuncNone( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	return 0x08000000;
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_NONE, 0, 0 );
}

void MBLFreeNone( void* pHandle, void* pData )
{
	;
}
