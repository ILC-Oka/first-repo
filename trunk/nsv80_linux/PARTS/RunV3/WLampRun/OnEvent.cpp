//	@(h) OnEvent.cpp
//	@(s) 
//		ビットランプ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ビットランプ部品に関するOnEvent関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "_WordLamp.h"
#include "WordLampRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	return TRUE;
}

#ifdef _LINUX
BOOL PLW_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;
	long *lRet = (long *)pResult;

	ASSERT(pResult != NULL);

	*lRet = 0;		// イベントは受け付けないことを返す。従ってランプの下に部品があればそちらにイベントは渡される

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
			bFlag = TRUE;
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
