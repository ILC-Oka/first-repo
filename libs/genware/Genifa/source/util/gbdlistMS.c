#include <stdlib.h>
#include "gbdlistms.h"
#include <genifa.h>

#ifdef GMULTITASK

/* リストの初期化 */
void InitList_MS( List_MS *plSelf, short nLogicalTaskIDID, unsigned char ucType, unsigned char ucPlane )
{
#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	plSelf->list.liBegin.pliNext = &plSelf->list.liBegin;
	plSelf->list.liBegin.pliPrev = &plSelf->list.liBegin;
	plSelf->list.liBegin.pvItem = NULL;
	plSelf->nLogicalTaskID = nLogicalTaskIDID;
	plSelf->ucType = ucType;
	plSelf->ucPlane = ucPlane;
}

/* リストのクリア */
void ClearList_MS( List_MS *plSelf )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	for( pliItem = plSelf->list.liBegin.pliNext; pliItem != &plSelf->list.liBegin; ){
		pliItem = pliItem->pliNext;
		GMMTMemoryFree( plSelf->nLogicalTaskID, plSelf->ucType, plSelf->ucPlane, pliItem->pliPrev );
	}
	InitList_MS( plSelf, plSelf->nLogicalTaskID, plSelf->ucType, plSelf->ucPlane );
}

/* リストのコピー */
void CopyList_MS( List_MS *plSelf, List_MS *plSource )
{
	ListItem *pliSrc;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
#ifdef CHECK_PARAMETER
	if (plSource == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	ClearList_MS( plSelf );
	for( pliSrc = plSource->list.liBegin.pliNext; pliSrc != &plSource->list.liBegin; 
												pliSrc = pliSrc->pliNext ){
		AddList_MS( plSelf, pliSrc->pvItem );
	}
}

/* リストの追加 */
short AddList_MS( List_MS *plSelf, void *pvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	pliItem = (ListItem*)GMMTMemoryAlloc( plSelf->nLogicalTaskID, plSelf->ucType, plSelf->ucPlane, sizeof(ListItem) );
	if( pliItem == NULL ) return FALSE;

	pliItem->pliNext = &plSelf->list.liBegin;
	pliItem->pliPrev = plSelf->list.liBegin.pliPrev;

	pliItem->pliPrev->pliNext = pliItem;
	plSelf->list.liBegin.pliPrev = pliItem;

	pliItem->pvItem = pvItem;

	return TRUE;
}

/* リストの挿入 */
short InsertList_MS( List_MS *plSelf, long lIndex, void *pvItem )
{
	ListItem *pliNew;
	ListItem *pliItem;
	long l;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	pliNew = (ListItem*)GMMTMemoryAlloc( plSelf->nLogicalTaskID, plSelf->ucType, plSelf->ucPlane, sizeof(ListItem) );
	if( pliNew == NULL ) return FALSE;
	pliNew->pvItem = pvItem;

	for( l = 0, pliItem = plSelf->list.liBegin.pliNext; pliItem != &plSelf->list.liBegin; 
												++l, pliItem = pliItem->pliNext ){
		if( l == lIndex ){
			pliNew->pliNext = pliItem;
			pliNew->pliPrev = pliItem->pliPrev;

			pliItem->pliPrev->pliNext = pliNew;
			pliItem->pliPrev = pliNew;
			return TRUE;
		}
	}
	return FALSE;
}

/* リストの削除 */
short RemoveList_MS( List_MS *plSelf, void *pvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	for( pliItem = plSelf->list.liBegin.pliNext; pliItem != &plSelf->list.liBegin; 
											pliItem = pliItem->pliNext ){
		if( pliItem->pvItem == pvItem ){
			pliItem->pliNext->pliPrev = pliItem->pliPrev;
			pliItem->pliPrev->pliNext = pliItem->pliNext;
			GMMTMemoryFree( plSelf->nLogicalTaskID, plSelf->ucType, plSelf->ucPlane, pliItem );
			return TRUE;
		}
	}
	return FALSE;
}

/* リストの削除 */
short RemoveAtList_MS( List_MS *plSelf, long lIndex )
{
	ListItem *pliItem;
	short l;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	for( l = 0, pliItem = plSelf->list.liBegin.pliNext; pliItem != &plSelf->list.liBegin; 
												++l, pliItem = pliItem->pliNext ){
		if( l == lIndex ){
			pliItem->pliNext->pliPrev = pliItem->pliPrev;
			pliItem->pliPrev->pliNext = pliItem->pliNext;
			GMMTMemoryFree( plSelf->nLogicalTaskID, plSelf->ucType, plSelf->ucPlane, pliItem );
			return TRUE;
		}
	}
	return FALSE;
}


#endif /* GMULTITASK */
