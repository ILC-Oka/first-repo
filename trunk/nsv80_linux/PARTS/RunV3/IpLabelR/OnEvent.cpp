// @(h) OnEvent.cpp

#include "partscommoninclude.h"
#include "StructContents.h" // todo1. 2007.02.27 [NSV700]コンテンツ機能
#include "LblStruct.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static BOOL EventParts(void*,int,void*,void*);

BOOL LBL_IPPIOnEvent(
	void* pHandle,	//(i)•”•iƒnƒ“ƒhƒ‹
	int wParam,		//(i)ƒƒbƒZ[ƒW”Ô†
	void* lParam,	//(i)ƒƒbƒZ[ƒW‚Ìƒpƒ‰ƒ[ƒ^Ši”[ƒGƒŠƒA
	void* pResult)	//(o)Œ‹‰ÊŠi”[ƒGƒŠƒA
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = 1;
			break;
	}

	return bFlag;
}

static BOOL EventParts( 
	void* pHandle,	//(i)•”•iƒnƒ“ƒhƒ‹
	int wParam,		//(i)ƒƒbƒZ[ƒW”Ô†
	void* lParam,	//(i)ƒƒbƒZ[ƒW‚Ìƒpƒ‰ƒ[ƒ^Ši”[ƒGƒŠƒA
	void* pResult)	//(o)Œ‹‰ÊŠi”[ƒGƒŠƒA
{
	long *lRet;

	ASSERT(pResult != NULL);

	lRet = (long *)pResult;
	*lRet = 0;

	return TRUE;
}
