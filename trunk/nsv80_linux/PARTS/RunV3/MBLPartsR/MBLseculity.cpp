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
 * MBLAllocSeculityの説明 \n
 * セキュリティ機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocSeculity( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_SECULITY_RUN ) );
}

/**
 * MBLLoadSeculityの説明 \n
 * セキュリティ機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : セキュリティ機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadSeculity( void* pHandle, void* pSeculity, FILE* fp )			
{
	ASSERT(pSeculity != NULL);

	// ファイルからセキュリティ制御機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_SECULITY(pSeculity, fp) != 1) {
#else /* SH_4 */
	if( MBLLoadStruct( pSeculity, sizeof( PANEL_MULTIFUNC_SECULITY_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// セキュリティ制御機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_SECULITY(pSeculity);
#endif  /* CPU_BIGEND */

	return 0;
}

/**
 * MBLSetAddressSeculityの説明 \n
 * セキュリティ機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : セキュリティ機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressSeculity( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncSeculityの説明 \n
 * セキュリティ制御を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : セキュリティ機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncSeculity( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	IPSSLogout(pHandle);
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_LOGOUT, 0, 0 );	
}

/**
 * MBLFreeSeculityの説明 \n
 * セキュリティ機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : セキュリティ機能情報 \n
 * @return	NONE \n
 */
void MBLFreeSeculity( void* pHandle, void* pData )
{
	;
}
