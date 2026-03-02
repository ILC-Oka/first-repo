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

#include "nsconst.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#else
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
#endif /* LINUX */

/**
 * MBLAllocResourceの説明 \n
 * コンテンツ制御機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocResource( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_CONTENTSCTRL_RUN ) );
}

/**
 * MBLLoadResourceの説明 \n
 * コンテンツ制御機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : コンテンツ制御機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadResource( void* pHandle, void* pResCtrl, FILE* fp )			
{
	ASSERT(pResCtrl);

	// ファイルからリソース制御機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_CONTENTSCTRL(pResCtrl, fp) != 1) {
#else /* SH_4 */
	if( MBLLoadStruct( pResCtrl, sizeof( PANEL_MULTIFUNC_CONTENTSCTRL_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// リソース制御機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_CONTENTSCTRL(pResCtrl);
#endif /* CPU_BIGEND */

	return 0;
}

/**
 * MBLSetAddressResourceの説明 \n
 * コンテンツ制御機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : コンテンツ制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期（未使用） \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 * @note コンテンツ切換が直接指定か間接指定の機能が選択されている場合のみモニタ登録を行う。
 */
void MBLSetAddressResource( void* pHandle, void* pData, short nSynchronized, short nType )
{
	PPANEL_MULTIFUNC_CONTENTSCTRL_RUN	pFunc	= NULL;
	pFunc	= ( PPANEL_MULTIFUNC_CONTENTSCTRL_RUN )pData;
	/* モニタ情報作成 */
	if( nType == 0 ){
		if( pFunc->wAction == MBL_CONTENTS_INDIRECT || pFunc->wAction == MBL_CONTENTS_DIRECT){
			IPSSDeviceAdrCopy2NumDefault( pHandle, &pFunc->numrContentsNum, &pFunc->addrContentsNum );
		}		
	/* モニタ登録 */
	}else{
		if( pFunc->wAction == MBL_CONTENTS_INDIRECT || pFunc->wAction == MBL_CONTENTS_DIRECT ){
			IPSSDeviceAdr2Local( pHandle, &pFunc->numrContentsNum, &pFunc->addrContentsNum, CHECK_CHANNEL );
		}		
	}
}

/**
 * MBLFuncResourceの説明 \n
 * コンテンツ制御を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : コンテンツ制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 * @todo 1.	2009.01.20 [NSV820] APT08-060:コンテンツ番号BCD/BIN設定を考慮する
 */
MBLRESULT MBLFuncResource( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_CONTENTSCTRL_RUN	pFunc	= NULL;
	PANEL_CONTENTS_IF 	pnlContentsInfo = {0};
	WORD 				wChangeContents = 0;
	SHORT				nRet 			= 0;
	NUM_NUM_RUN 		numrValue 		= { 0 };

	pFunc	= ( PPANEL_MULTIFUNC_CONTENTSCTRL_RUN )pData;
	IPSSGetContentsInfo(pHandle, IPSSGetMyPageNo(pHandle), &pnlContentsInfo);

	switch( pFunc->wAction ){
	case MBL_CONTENTS_DIRECT:					// 直接指定
		wChangeContents=pFunc->numrContentsNum.data.wData;
		if( wChangeContents >= pnlContentsInfo.wContentsNum ) {
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_RESCTRL, pFunc->wAction, 0 );
		}
		break;
	case MBL_CONTENTS_INDIRECT:					// 間接指定
		if( MBLGetMemData( pHandle, &pFunc->addrContentsNum, &pFunc->numrContentsNum, nSynchronized, CHECK_CHANNEL ) < 0 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_RESCTRL, pFunc->wAction, PANEL_ERROR_READ );			
		}
		wChangeContents = pFunc->numrContentsNum.data.wData;
		// todo 1. APT08-060 間接指定データ値に対して BCD／バイナリ設定を考慮する(BINデータに変換する)
		if( IPSSCnvIndirectBcdBin( pHandle, TYPE_CONTENTS, CNVTYPE_BCD2BIN, &wChangeContents ) == 0 ){
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_RESCTRL, pFunc->wAction, PANEL_ERROR_READ );
		}
		break;
	case MBL_CONTENTS_NEXT:						// 次へ
		if (pnlContentsInfo.addrContents.nType > TYPE_WORD) {	// コンテンツ切換アドレスあり
#ifdef _LINUX
			PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif
			nRet=IPSSGetMemData( pHandle, &pnlContentsInfo.addrContents, &wChangeContents, 1, 0, CHECK_CHANNEL, false );
#ifdef _LINUX
			PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif
			if( nRet < 1 ) {
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_RESCTRL, pFunc->wAction, PANEL_ERROR_READ );
			}
			// todo 1. APT08-060 間接指定データ値に対して BCD／バイナリ設定を考慮する(BINデータに変換する)
			if( IPSSCnvIndirectBcdBin( pHandle, TYPE_CONTENTS, CNVTYPE_BCD2BIN, &wChangeContents ) == 0 ){
				return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_RESCTRL, pFunc->wAction, PANEL_ERROR_READ );
			}
			if( (wChangeContents+1) < pnlContentsInfo.wContentsNum ) {
				wChangeContents++;
			}
		}
		break;
	case MBL_CONTENTS_PREV:						// 前へ
		if (pnlContentsInfo.addrContents.nType > TYPE_WORD) {	// コンテンツ切換アドレスあり
#ifdef _LINUX
			PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif
			nRet = IPSSGetMemData( pHandle, &pnlContentsInfo.addrContents,&wChangeContents, 1, 0, CHECK_CHANNEL, false );
#ifdef _LINUX
			PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif
			if( nRet < 1 ) {
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_RESCTRL, pFunc->wAction, PANEL_ERROR_READ );
			}
			// todo 1. APT08-060 間接指定データ値に対して BCD／バイナリ設定を考慮する(BINデータに変換する)
			if( IPSSCnvIndirectBcdBin( pHandle, TYPE_CONTENTS, CNVTYPE_BCD2BIN, &wChangeContents ) == 0 ){
				return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_RESCTRL, pFunc->wAction, PANEL_ERROR_READ );
			}
			if( (wChangeContents-1) >= 0 ) {
				wChangeContents--;
			}
		}
		break;
	default:
		printf("MBLFuncResource 未サポート(wAction=%d)\n",pFunc->wAction);
		break;
	}

	/// コンテンツ切替アドレスに対して、値をセットする
	if (pnlContentsInfo.addrContents.nType > TYPE_WORD) {	// コンテンツ切換アドレスあり
		// todo 1. APT08-060 書込み時 BINデータをBCD／BIN変換を考慮する
		IPSSCnvIndirectBcdBin( pHandle, TYPE_CONTENTS, CNVTYPE_BIN2BCD, &wChangeContents );
#ifdef _LINUX
		PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif
		if( IPSSSetMemData( pHandle, &pnlContentsInfo.addrContents, &wChangeContents, 1, 0, CHECK_CHANNEL, false ) < 0 ) {
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_RESCTRL, pFunc->wAction, PANEL_ERROR_WRITE );
		}
#ifdef _LINUX
		PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif		
	}
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_RESCTRL, pFunc->wAction, 0 );
}

/**
 * MBLFreeResourceの説明 \n
 * コンテンツ制御機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : コンテンツ制御機能情報 \n
 * @return	NONE \n
 */
void MBLFreeResource( void* pHandle, void* pData )
{
	;
}

/**
 * MBLCommandResourceの説明 \n
 * コンテンツ制御機能に対する要求処理 \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビットセット機能情報 \n
 * @param	WORD	wCommand \n
 *				I : 要求種別（MBL_COMMAND_GETACTION：ﾓﾆﾀ値取得／MBL_COMMAND_SETACTION:ﾓﾆﾀ値ｾｯﾄ） \n
 * @param	void*	pParam \n
 *				I : 付加情報（未使用） \n
 * @param	void*	pResult \n
 *				O : 結果 \n
 * @param	short		nSynchronized \n
 *				I : １：同期／０：非同期 \n
 * @return	MBLRESULT \n
 *				実施結果
 */
MBLRESULT MBLCommandResource( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized)
{
	PPANEL_MULTIFUNC_CONTENTSCTRL_RUN	pFunc	= NULL;

	pFunc = ( PPANEL_MULTIFUNC_CONTENTSCTRL_RUN )pData;

	/* 引数チェック */
	if( !pHandle || !pFunc ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_RESCTRL, 0, PANEL_ERROR_BUG );
	}

	switch( wCommand ){
	case MBL_COMMAND_GETACTION:
		/// 非同期の場合のみモニタ値を取得しておく
		if ( nSynchronized==0 ) {
			switch( pFunc->wAction ){
			case MBL_CONTENTS_INDIRECT:					// 間接指定
				MBLGetMemData( pHandle, &pFunc->addrContentsNum, &pFunc->numrContentsNum, nSynchronized, CHECK_CHANNEL ) ;
				break;
			default:
				break;
			}
		}
		break;
	case MBL_COMMAND_SETACTION:
		break;
	default:
		break;
	}
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_RESCTRL, pFunc->wAction, 0 );
}
