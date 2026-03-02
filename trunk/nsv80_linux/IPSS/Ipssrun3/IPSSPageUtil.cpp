// ============================================================================
// @(h) IPSSPageUtil.cpp		NS_Ver8.0	( 2007.10.22 K.Mukaiyama )

// ============================================================================
// @(s) 画面データ操作用の汎用的な関数を記述する
//  

// ============================================================================
#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetActivePage関数の説明 \n
 * 最前面のウィンドウ毎Global構造体を取得する
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *						I : 共通管理情報
 * @return	void*	NULL	- 引数エラー
 *					0		- 成功 \n
 */
PPANEL_RUN_WINDOW PNLGetActivePage(PPANEL_RUN_GLOBAL pprgGlobal)
{
	int					i = 0;
	PPANEL_RUN_WINDOW	pprwGlobal = NULL;
	PPANEL_RUN_WINDOW	pprwReturn = NULL;
	//引数チェック
	if (!pprgGlobal) {
		return NULL;
	}
	//最前面のウィンドウ毎Global構造体を取得
	for (i = pprgGlobal->getmaxopen(); i > 0; i--) {
		pprwGlobal = pprgGlobal->getchildrunwindow(i - 1);
		if (pprwGlobal) {
			pprwReturn = pprwGlobal;
			break;
		}
	}

	return pprwReturn;
}

/*
 * IPSSSetOverDrawType関数の説明 \n
 * 重なり描画の処理方法を設定する
 * @param	void*	pHandle \n
 *						I : 部品ハンドル
 *			BYTE	bOverDrawType \n
 *						I : 重なり描画処理方法(0:CXDに設定により処理を行う/1:既存処理で行う)
 * @return	void	なし \n
 */
void IPSSSetOverDrawType( void* pHandle, int nOverDrawType )
{
	PPANEL_USER_DLL pudData = NULL;
	PAGE_FILE_HEAD* pPageHead = NULL;
	PPAGE_FILE_HEAD_OPTION_RUN pOptionR = NULL;
	if ( NULL == pHandle ) {
		return;
	}

	// 重なり描画処理方法を設定するためPPAGE_FILE_HEAD_OPTION_RUN構造体を取得する
	pudData = ( PPANEL_USER_DLL )pHandle;
	pPageHead = pudData->getprwGlobal()->getpfgpage();
	if ( NULL == pPageHead ) {
		return;
	}
	pOptionR = pPageHead->pOptionRun;
	if ( NULL == pOptionR ) {
		return;
	}

	pOptionR->nOverDrawType = nOverDrawType;

	return;
}

