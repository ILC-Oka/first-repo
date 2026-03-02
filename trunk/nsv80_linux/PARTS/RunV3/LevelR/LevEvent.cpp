// @(h) LevEvent.cpp

// @(s) 
//		レベル表示部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		レベル表示部品に関するイベント関数群を集めたものである。
//

// 作成     1999.02.23 (清水剛)

#include "partscommoninclude.h"
#include "StructLev.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン全般
//
// 機能		:	ランからのイベント要求処理
//
// 返り値	:	処理   : FALSE
//				未処理 : TRUE
//
// 機能説明	:	ランから送られた各種イベント要求の処理を行う。
//
#ifdef _LINUX
BOOL LEV_IPPIOnEvent(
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

	ASSERT(pResult != NULL);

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

