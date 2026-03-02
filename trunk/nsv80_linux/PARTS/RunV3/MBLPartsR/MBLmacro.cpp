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
 * MBLAllocMacroの説明 \n
 * マクロ機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocMacro( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_MACRO_RUN ) );
}

/**
 * MBLLoadMacroの説明 \n
 * マクロ機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : マクロ機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadMacro( void* pHandle, void* pData, FILE* fp )			
{
	PPANEL_MULTIFUNC_MACRO_RUN pMacro;
	int i;

	pMacro = ( PPANEL_MULTIFUNC_MACRO_RUN )pData;

#ifdef SH_4
	if( get_PANEL_MULTIFUNC_MACRO( pMacro, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( pMacro, sizeof( PANEL_MULTIFUNC_MACRO_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	chg_PANEL_MULTIFUNC_MACRO( pMacro );
#endif /* CPU_BIGEND */

	for( i = 0; i < 2; i++ ){
		if( pMacro->dMacro[i].ulByteSize != 0 ){
			pMacro->dMacro[i].pBuf = ( void* )calloc( 1, pMacro->dMacro[i].ulByteSize );
			if( pMacro->dMacro[i].pBuf == NULL ){
				return 1;
			}
			/* バイナリデータ領域確保 */
			if( IPSSfread( pMacro->dMacro[i].pBuf, pMacro->dMacro[i].ulByteSize, 1, fp ) != 1 ){
				MBL_MEM_FREE( pMacro->dMacro[i].pBuf );
				return 1;
			}
			if( i == 0 ){
				/* テキストは不要 */
				MBL_MEM_FREE( pMacro->dMacro[i].pBuf );
			} else {
#ifdef CPU_BIGEND
				// バイナリデータエンディアン変換
				chg_MACRO_OBJ( pMacro->dMacro[i].ulByteSize, pMacro->dMacro[i].pBuf );
#endif /* CPU_BIGEND */
			}
			
		}else{
			pMacro->dMacro[i].pBuf = NULL;
		}
	}

	return 0;
}


/**
 * MBLSetAddressMacroの説明 \n
 * マクロ能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : マクロ機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressMacro( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncMacroの説明 \n
 * マクロを行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : マクロ機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncMacro( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_MACRO pFunc		= NULL;
	short					nType		= 0;
	int						iRet		= 0;

	pFunc = ( PPANEL_MULTIFUNC_MACRO )pData;

	/* 実行タイミング設定 */
	if( wType == MULTIFUNC_CATEGORY_TOUCHON ){
		nType = IPSS_MACRO_CLICK_ON;
	}else if( wType == MULTIFUNC_CATEGORY_TOUCHOFF ){
		nType = IPSS_MACRO_CLICK_OFF;
	}else{
		nType = IPSS_MACRO_VALUE_CHANGE;
	}

	/* マクロ実行 */
	iRet = IPSSCallMacroProgram( pHandle, &pFunc->dMacro[1], 0, 0, nType, NULL );

	/* エラー */	
	if( iRet == -1 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_MACRO, 0, PANEL_ERROR_MACRO );
	/* 中断 */
	}else if( iRet != 0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_MACRO, 0, PANEL_ERROR_CANCEL );
	/* 正常 */
	}else{
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_MACRO, 0, 1 );
	}
}

/**
 * MBLFreeMacroの説明 \n
 * マクロ機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビットセット機能情報 \n
 * @return	NONE \n
 */
void MBLFreeMacro( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_MACRO pFunc		= NULL;
	int						i			= 0;

	pFunc = ( PPANEL_MULTIFUNC_MACRO )pData;
	for( i = 1; i < 2; i++ ){
		MBL_MEM_FREE( pFunc->dMacro[i].pBuf );
	}
}

