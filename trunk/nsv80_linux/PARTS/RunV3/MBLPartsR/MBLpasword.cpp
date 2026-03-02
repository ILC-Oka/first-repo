// @(h) MBLpassword.cpp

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
 * MBLAllocPasswordの説明 \n
 * パスワード機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocPassword( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_PASSWORD_RUN ) );
}

/**
 * MBLLoadPasswordの説明 \n
 * パスワード機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : パスワード機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadPassword( void* pHandle, void* pData, FILE* fp )			
{
	/* パスワード機能情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_PASSWORD( pData, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( pData, sizeof( PANEL_MULTIFUNC_PASSWORD_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_PASSWORD( pData );
#endif /* CPU_BIGEND*/

	return 0;
}

/**
 * MBLSetAddressPasswordの説明 \n
 * パスワード機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : パスワード機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressPassword( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncPasswordの説明 \n
 * パスワードダイアログを表示する \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : パスワード機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncPassword( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_PASSWORD_RUN	pPassword	= NULL;
	RECT rBounds = { 0 };
	RECT rectFrame = { 0 };	
	PPANEL_MULTIFUNC_PARTS_RUN partsData = NULL;
	partsData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	pPassword	= ( PPANEL_MULTIFUNC_PASSWORD_RUN )pData;

	if( IPSSPasswordStringCheck( pHandle, pPassword->wPassword ) == 1 ){		
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
#ifdef _LINUX
		void *pOrgHandle;
		pOrgHandle	= pHandle;
#endif
		// パスワード入力中はタッチOFFとしておく。
		partsData->nTouchOn = 0;

		if( IPSSInputPassword( pHandle,	pPassword->wPassword, &rBounds, &rectFrame ) != 1 ){
#ifdef	 _LINUX
			pHandle = pOrgHandle;
#endif
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_PASSWORD, 0, PANEL_ERROR_CANCEL );
		}

#ifdef _LINUX
		pHandle = pOrgHandle;
#endif
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_PASSWORD, pPassword->wPassword, 0 );

}

/**
 * MBLFreePasswordの説明 \n
 * パスワード機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : パスワード機能情報 \n
 * @return	NONE \n
 */
void MBLFreePassword( void* pHandle, void* pData )
{
	;
}
