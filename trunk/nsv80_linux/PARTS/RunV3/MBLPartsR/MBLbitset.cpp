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
 * MBLAllocBitsetの説明 \n
 * ビットセット機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocBitset( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_BITSET_RUN ) );
}

/**
 * MBLLoadBitsetの説明 \n
 * ビットセット機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : ビットセット機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadBitset( void* pHandle, void* pData, FILE* fp )			
{
	/* ビットセット機能情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_BITSET( pData, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( pData, sizeof( PANEL_MULTIFUNC_BITSET_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_BITSET( pData );
#endif /* CPU_BIGEND*/

	return 0;
}

/**
 * MBLSetAddressBitsetの説明 \n
 * ビットセット能情報のモニタ処理を行う \n
 * モーメンタリ、グループ指定の処理で非同期書込みを行う必要があるため、 \n
 * ビットセット機能に登録されたアドレスは常にモニタ登録する \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : ビットセット機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressBitset( void* pHandle, void* pData, short nSynchronized, short nType )
{
	PPANEL_MULTIFUNC_BITSET_RUN	pBitData	= NULL;
	
	pBitData	= ( PPANEL_MULTIFUNC_BITSET_RUN )pData;

	/* モニタ情報作成 */
	if( nType == 0 ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pBitData->numrWrite, &pBitData->addrWrite );
	/* モニタ登録 */
	}else{
		IPSSDeviceAdr2Local( pHandle, &pBitData->numrWrite, &pBitData->addrWrite, CHECK_BOOL );
	}
}

/**
 * MBLFuncBitsetの説明 \n
 * ビットセットを行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : ビットセット機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncBitset( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_BITSET_RUN	pBitData	= NULL;
	
	pBitData	= ( PPANEL_MULTIFUNC_BITSET_RUN )pData;

	switch( pBitData->nAction ){
	/* モーメンタリ */
	case MBL_ACTION_MOMENTARY: 
		pBitData->numrWrite.data.wData = 1;
		break;
	/* オルタネート */
	case MBL_ACTION_ALTERNATE:
		if( MBLGetMemData( pHandle, &pBitData->addrWrite, &pBitData->numrWrite, nSynchronized, CHECK_BOOL ) < 0 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_BITSET, pBitData->nAction, PANEL_ERROR_READ );
		}
		pBitData->numrWrite.data.wData = ( pBitData->numrWrite.data.wData == 0 ) ? 1 : 0 ;
		break;
	/* セット */
	case MBL_ACTION_SET:
		pBitData->numrWrite.data.wData = 1;
		break;
	/* リセット */
	case MBL_ACTION_RESET:
		pBitData->numrWrite.data.wData = 0;
		break;
	default:
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_BITSET, pBitData->nAction, PANEL_ERROR_BUG );
	}

	if( MBLSetMemData( pHandle, &pBitData->addrWrite, &pBitData->numrWrite, nSynchronized, CHECK_BOOL ) < 0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_BITSET, pBitData->nAction, PANEL_ERROR_WRITE );
	}
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_BITSET, pBitData->nAction, pBitData->numrWrite.data.wData );
}

/**
 * MBLFreeBitsetの説明 \n
 * ビットセット機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビットセット機能情報 \n
 * @return	NONE \n
 */
void MBLFreeBitset( void* pHandle, void* pData )
{
	;
}

/**
 * MBLCommandBitsetの説明 \n
 * ビットセット機能に対する要求処理 \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビットセット機能情報 \n
 * @param	WORD	wCommand \n
 *				I : 要求種別 \n
 * @param	void*	pParam \n
 *				I : 付加情報 \n
 * @param	void*	pResult \n
 *				O : 結果 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果
 */
MBLRESULT MBLCommandBitset( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized)
{
	PPANEL_MULTIFUNC_BITSET_RUN	pBitData	= NULL;	
	WORD						*pwAction	= NULL;
	pBitData	= ( PPANEL_MULTIFUNC_BITSET_RUN )pData;

	/* 引数チェック */
	if( !pHandle || !pBitData ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_BITSET, 0, PANEL_ERROR_BUG );
	}

	switch( wCommand ){
	case MBL_COMMAND_GETACTION:
		/// 非同期の場合のみモニタ値を取得しておく
		if ( nSynchronized==0 ) {
			switch( pBitData->nAction ){
			/* オルタネート */
			case MBL_ACTION_ALTERNATE:
				MBLGetMemData( pHandle, &pBitData->addrWrite, &pBitData->numrWrite, nSynchronized, CHECK_BOOL );
				break;
			default:
				break;
			}
		}
		break;
	case MBL_COMMAND_SETACTION:
		pwAction = ( WORD* )pParam;
		pBitData->nAction = *pwAction;		
		break;
	default:
		break;
	}
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_BITSET, pBitData->nAction, 0 );
}
