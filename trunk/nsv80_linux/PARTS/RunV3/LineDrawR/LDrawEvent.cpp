// @(h) LDrawEvent.cpp

// @(s) 
//		連続線描画部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		連続線描画部品に関するマウスイベント関数群を集めたものである。
//		※連続線描画部品はマウスイベントを処理しない
//

// 作成     2005.01.18 (清水剛)

// 修正履歴
// 2005.01.18 T.Shimizu	新規作成

#include "partscommoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* IPPIOnEventの説明\n
*   ランからのタッチイベント要求処理\n
*   ランがタッチイベントを受け取り、部品で処理が必要な場合に呼び出す関数\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(タッチON/OFF、フリッカON/OFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	FALSE : 処理実施\n
* @return	TRUE  : 処理未実施\n
*
* @see	PNLEvent(Mouse.cpp)
*/
#ifdef _LINUX
BOOL LDR_IPPIOnEvent(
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

	*lRet = 0;		// イベントは受け付けないことを返す。従って自分の下に部品があればそちらにイベントは渡される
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

