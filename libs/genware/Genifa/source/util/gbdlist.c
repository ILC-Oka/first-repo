#include <stdlib.h>
#include "gbdlist.h"
#include <genifa.h>

/* リストの初期化 */
void InitList( List *plSelf )
{
#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	plSelf->liBegin.pliNext = &plSelf->liBegin;
	plSelf->liBegin.pliPrev = &plSelf->liBegin;
	plSelf->liBegin.pvItem = NULL;
}

/* リストのクリア */
void ClearList( List *plSelf )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; ){
		pliItem = pliItem->pliNext;
/* 		free( pliItem->pliPrev ); */
		GMMemoryFree( GMEM_SPACE_GWIN, 0, pliItem->pliPrev );
	}
	InitList( plSelf );
}

/* リストのコピー */
void CopyList( List *plSelf, List *plSource )
{
	ListItem *pliSrc;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (plSource == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	ClearList( plSelf );
	for( pliSrc = plSource->liBegin.pliNext; pliSrc != &plSource->liBegin; 
												pliSrc = pliSrc->pliNext ){
		AddList( plSelf, pliSrc->pvItem );
	}
}

/* リストの追加 */
short AddList( List *plSelf, void *pvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* 	pliItem = (ListItem*)malloc( sizeof(ListItem) ); */
	pliItem = (ListItem*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(ListItem) );
	if( pliItem == NULL ) return FALSE;

	pliItem->pliNext = &plSelf->liBegin;
	pliItem->pliPrev = plSelf->liBegin.pliPrev;

	pliItem->pliPrev->pliNext = pliItem;
	plSelf->liBegin.pliPrev = pliItem;

	pliItem->pvItem = pvItem;

	return TRUE;
}

/* リストの挿入 */
short InsertList( List *plSelf, long lIndex, void *pvItem )
{
	ListItem *pliNew;
	ListItem *pliItem;
	long l;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* 	pliNew = (ListItem*)malloc( sizeof(ListItem) ); */
	pliNew = (ListItem*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(ListItem) );
	if( pliNew == NULL ) return FALSE;
	pliNew->pvItem = pvItem;

	for( l = 0, pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; 
												++l, pliItem = pliItem->pliNext ){
		if( l == lIndex ){
			pliNew->pliNext = pliItem;
			pliNew->pliPrev = pliItem->pliPrev;

			pliItem->pliPrev->pliNext = pliNew;
			pliItem->pliPrev = pliNew;
			return TRUE;
		}
	}
	if( l <= lIndex ){
		pliItem = &plSelf->liBegin;
		pliNew->pliNext = pliItem;
		pliNew->pliPrev = pliItem->pliPrev;

		pliItem->pliPrev->pliNext = pliNew;
		pliItem->pliPrev = pliNew;
		return TRUE;
	}
	return FALSE;
}

/* リストの削除 */
short RemoveList( List *plSelf, void *pvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; 
											pliItem = pliItem->pliNext ){
		if( pliItem->pvItem == pvItem ){
			pliItem->pliNext->pliPrev = pliItem->pliPrev;
			pliItem->pliPrev->pliNext = pliItem->pliNext;
/* 			free(pliItem); */
			GMMemoryFree( GMEM_SPACE_GWIN, 0, pliItem );
			return TRUE;
		}
	}
	return FALSE;
}

/* リストの削除 */
short RemoveAtList( List *plSelf, long lIndex )
{
	ListItem *pliItem;
	short l;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( l = 0, pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; 
												++l, pliItem = pliItem->pliNext ){
		if( l == lIndex ){
			pliItem->pliNext->pliPrev = pliItem->pliPrev;
			pliItem->pliPrev->pliNext = pliItem->pliNext;
/* 			free(pliItem); */
			GMMemoryFree( GMEM_SPACE_GWIN, 0, pliItem );
			return TRUE;
		}
	}
	return FALSE;
}

/* リストの削除 */
short GetAtList( List *plSelf, long lIndex, void **ppvItem )
{
	ListItem *pliItem;
	long l;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ppvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( l = 0, pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; 
												++l, pliItem = pliItem->pliNext ){
		if( l== lIndex ){
			*ppvItem = pliItem->pvItem;
			return TRUE;
		}
	}
	return FALSE;
}

/* リストの挿入 */
short CountList( List *plSelf )
{
	ListItem *pliItem;
	short n;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( n = 0, pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; 
												++n, pliItem = pliItem->pliNext );
	return n;
}

/* リストの先頭へ移動 */
short MoveListFirst( List *plSelf, void *pvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; 
											pliItem = pliItem->pliNext ){
		if( pliItem->pvItem == pvItem ){
			/* 現在位置から削除 */
			pliItem->pliNext->pliPrev = pliItem->pliPrev;
			pliItem->pliPrev->pliNext = pliItem->pliNext;

			/* 先頭へ移動 */
			pliItem->pliNext = plSelf->liBegin.pliPrev;
			pliItem->pliPrev = &plSelf->liBegin;
			plSelf->liBegin.pliNext = pliItem;
			pliItem->pliNext->pliPrev = pliItem;
			return TRUE;
		}
	}
	return FALSE;
}

/* リストの最終へ移動 */
short MoveListLast( List *plSelf, void *pvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( pliItem = plSelf->liBegin.pliNext; pliItem != &plSelf->liBegin; 
											pliItem = pliItem->pliNext ){
		if( pliItem->pvItem == pvItem ){
			/* 現在位置から削除 */
			pliItem->pliNext->pliPrev = pliItem->pliPrev;
			pliItem->pliPrev->pliNext = pliItem->pliNext;

			/* 最終へ移動 */
			pliItem->pliNext = &plSelf->liBegin;
			pliItem->pliPrev = plSelf->liBegin.pliPrev;
			pliItem->pliPrev->pliNext = pliItem;
			plSelf->liBegin.pliPrev = pliItem;
			return TRUE;
		}
	}
	return FALSE;
}

/* リストの先頭の取得 */
void* GetListFirst( List *plSelf )
{
#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return plSelf->liBegin.pliNext->pvItem;
}

/* リストの終端の取得 */
void* GetListLast( List *plSelf )
{
#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return plSelf->liBegin.pliPrev->pvItem;
}

/* リストの検索 */
short FindListItem( List *plSelf, void *pvSearchItem )
{
	void *pListItem; 
	void* pvItem = NULL;
	
#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvSearchItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pListItem = FindFirstListItem( plSelf );
	while( pListItem != NULL ){
		pListItem = FindNextListItem( plSelf, pListItem, &pvItem );
		if( pvSearchItem == pvItem )
			return TRUE;
	}
	if( pListItem == NULL ) return FALSE;
	return TRUE;
}

/* リストの先頭を検索 */
void *FindFirstListItem( List *plSelf )
{
#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return (void*)plSelf->liBegin.pliNext;
}

/* リストの終端を検索 */
void *FindLastListItem( List *plSelf )
{
#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return (void*)plSelf->liBegin.pliPrev;
}

/* リストの前のアイテムを検索 */
void *FindPrevListItem( List *plSelf, void *pListItem, void** ppvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pListItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ppvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pliItem = (ListItem*)pListItem;
	if( pliItem == &plSelf->liBegin )
		return NULL;
	*ppvItem = pliItem->pvItem;
	return pliItem->pliPrev;
}

/* リストの次のアイテムを検索 */
void *FindNextListItem( List *plSelf, void *pListItem, void** ppvItem )
{
	ListItem *pliItem;

#ifdef CHECK_PARAMETER
	if (plSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pListItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ppvItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pliItem = (ListItem*)pListItem;
	if( pliItem == &plSelf->liBegin )
		return NULL;
	*ppvItem = pliItem->pvItem;
	return pliItem->pliNext;
}
