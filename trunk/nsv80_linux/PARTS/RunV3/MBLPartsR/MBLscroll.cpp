// @(h) MBLscroll.cpp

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
 * MBLAllocScrollの説明 \n
 * スクロール機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocScroll( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_SCROLL_RUN ) );
}

/**
 * MBLLoadScrollの説明 \n
 * スクロール機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : スクロール機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadScroll( void* pHandle, void* pData, FILE* fp )			
{
	/* スクロール機能情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_SCROLL( pData, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( pData, sizeof( PANEL_MULTIFUNC_SCROLL_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_SCROLL( pData );
#endif /* CPU_BIGEND*/

	return 0;
}

/**
 * MBLSetAddressScrollの説明 \n
 * スクロール機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : スクロール機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressScroll( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncScrollの説明 \n
 * スクロールを行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : スクロール機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncScroll( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_SCROLL_RUN	pScroll	= NULL;
	
	pScroll	= ( PPANEL_MULTIFUNC_SCROLL_RUN )pData;

	BYTE bScrollData[sizeof( short ) * 2 + sizeof( IPPI_SCROLL_INFO )] = { 0 };
	short*					pnTbl		= NULL;
	PIPPI_SCROLL_INFO		pInfo		= NULL;	
	RECT					rBounds		= { 0 };
	RECT					rectFrame	= { 0 };
	long					lRet		= { 0 };

	/* 引数チェック */
	if( !pHandle ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_SCROLL, 0, PANEL_ERROR_BUG );
	}

	/* 制御情報構築 */
	pnTbl			= ( short* )bScrollData;
	pInfo			= ( PIPPI_SCROLL_INFO )&bScrollData[sizeof( short ) * 2];

	pnTbl[0]		= 100;				/* マルチファンクションからの制御設定 */	
	pnTbl[1]		= pScroll->wPartsID;	/* 操作対象部品ID設定 */
	
	switch( pScroll->wAction ){
	case MBL_SCROLL_LEFT:
		pInfo->nCtrl = IPPI_EVENT_SENDCMD_SCROLL_LEFT;
		break;
	case MBL_SCROLL_RIGHT:
		pInfo->nCtrl = IPPI_EVENT_SENDCMD_SCROLL_RIGHT;
		break;
	case MBL_SCROLL_UP:
		pInfo->nCtrl = IPPI_EVENT_SENDCMD_SCROLL_UP;
		break;
	case MBL_SCROLL_DOWN:
		pInfo->nCtrl = IPPI_EVENT_SENDCMD_SCROLL_DOWN;
		break;
	default:
		printf("MBLFuncScroll 未サポート(pScroll=%d)\n",pScroll->wAction);
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_SCROLL, pScroll->wAction, PANEL_ERROR_BUG );
	}
	
	pInfo->wType	= pScroll->nScrollType;
	pInfo->wValue	= pScroll->wScrollValue;

	// CB/256:nPageパラメータは、アクティブなウィンドウを対象に変更
	lRet = IPSSSendData2Parts( pHandle,
							   -3,				/* アクティブなウィンドウ */
							   2,				/* 制御コード送信 */
							   bScrollData );	/* 制御情報 */

	/* 正常終了 */
	if( lRet == 0 ){
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCROLL, pScroll->wAction, 0 );		
	/* 異常発生  */
	}else{
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_SCROLL, pScroll->wAction, PANEL_ERROR_SCROLL );
	}	
}

/**
 * MBLFreeScrollの説明 \n
 * スクロール機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : セキュリティ機能情報 \n
 * @return	NONE \n
 */
void MBLFreeScroll( void* pHandle, void* pData )
{
	;
}
