// @(h) TempInEvent.cpp

// @(s) 
//		テンポラリ入力部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		テンポラリ入力部品に関するイベント関数群を集めたものである。
//

// 修正履歴
// 2004.04.06 T.Shimizu	新規作成

#include "partscommoninclude.h"
#include "StructTempIn.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* テンポラリ入力部品ボタンのイベント処理（この部品のイベント処理は無し）
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIイベント種別
* @param	void	*lParam		I : IPPIイベントパラメータ
* @param	void	*pResult	O : 結果格納エリア
* @return	BOOL \n
*			TRUE  : イベント処理実施 又は イベント処理不要 \n
*			FALSE : イベント処理異常
*/
#ifdef _LINUX
BOOL TMP_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = FALSE;
	long *lRet = (long *)pResult;

	if( pResult == NULL ){
		return( TRUE );
	}

	*lRet = 0;		// イベントは受け付けないことを返す。
					// 従って自分の下に部品があればそちらにイベントは渡される
	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		default:
			bFlag = TRUE;
			break;
	}

	return( bFlag );
}
