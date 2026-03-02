#ifndef _LIST_H_
#define _LIST_H_
#include "gutility.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ListItem ListItem;

/* 双方向リストのアイテム */
struct ListItem {
	ListItem *pliNext;
	ListItem *pliPrev;
	void *pvItem;
};

/* 双方向リスト */
typedef struct {
	ListItem liBegin;
}List;


/* リストの初期化 */
void InitList( List *plSelf ); 
/* リストのクリア */
void ClearList( List *plSelf );
/* リストのコピー */
void CopyList( List *plSelf, List *plSource );
/* リストの追加 */
short AddList( List *plSelf, void *pvItem );
/* リストの挿入 */
short InsertList( List *plSelf, long lIndex, void *pvItem );
/* リストの削除 */
short RemoveList( List *plSelf, void *pvItem );
short RemoveAtList( List *plSelf, long lIndex );
/* リストの参照 */
short GetAtList( List *plSelf, long lIndex, void **pvItem );
/* リストの参照 */
short CountList( List *plSelf );
/* リストの先頭へ移動 */
short MoveListFirst( List *plSelf, void *pvItem );
/* リストの最終へ移動 */
short MoveListLast( List *plSelf, void *pvItem );
/* リストの先頭を取得 */
void* GetListFirst( List *plSelf );
/* リストの終端の取得 */
void* GetListLast( List *plSelf );
/* リストアイテムの検索 */
short FindListItem( List *plSelf, void *pvItem );
/* リストの先頭を検索 */
void *FindFirstListItem( List *plSelf );
/* リストの終端を検索 */
void *FindLastListItem( List *plSelf );
/* リストの前のアイテムを検索 */
void *FindPrevListItem( List *plSelf, void *pliItem, void** ppvItem );
/* リストの次のアイテムを検索 */
void *FindNextListItem( List *plSelf, void *pliItem, void** ppvItem );

/* インタフェースの定義のマクロ */
#define InterfaceList( NAME,ITEMTYPE )\
	typedef struct {\
		List lBase;\
	} NAME;\
	void Init##NAME( NAME* pSelf );\
	void Clear##NAME( NAME* pSelf );\
	void Copy##NAME( NAME* pSelf, NAME* pSource );\
	short Add##NAME( NAME* pSelf,ITEMTYPE *pItem  );\
	short Insert##NAME( NAME* pSelf,long lIndex,ITEMTYPE *pItem  );\
	short Remove##NAME( NAME* pSelf, ITEMTYPE *pItem );\
	short RemoveAt##NAME( NAME* pSelf, long lIndex );\
	short GetAt##NAME( NAME* pSelf, long lIndex, ITEMTYPE** pItem );\
	long Count##NAME( NAME* pSelf );\
	short MoveListFrist##NAME( NAME* pSelf, ITEMTYPE *pItem );\
	short MoveListLast##NAME( NAME* pSelf, ITEMTYPE *pItem );\
	void* GetListFrist##NAME( NAME* pSelf );\
	void* GetListLast##NAME( NAME* pSelf );\
	short FindListItem##NAME( NAME *plSelf,ITEMTYPE* pvItem );\
	void* FindFirst##NAME( NAME *plSelf );\
	void* FindLast##NAME( NAME *plSelf );\
	void* FindPrev##NAME( NAME *plSelf, void *pliItem, ITEMTYPE** ppvItem );\
	void* FindNext##NAME( NAME *plSelf, void *pliItem, ITEMTYPE** ppvItem );\

/* 実装のマクロ */
#define ImplementList( NAME,ITEMTYPE )\
	void Init##NAME( NAME* pSelf ){\
		InitList( &pSelf->lBase );\
	}\
	\
	void Clear##NAME( NAME* pSelf ){\
		ClearList( &pSelf->lBase );\
	}\
	\
	void Copy##NAME( NAME* pSelf, NAME* pSource ){\
		CopyList( &pSelf->lBase, &pSource->lBase );\
	}\
	\
	short Add##NAME( NAME* pSelf,ITEMTYPE *pItem  ){\
		return AddList(  &pSelf->lBase, (void*)pItem);\
	}\
	\
	short Insert##NAME( NAME* pSelf,long lIndex,ITEMTYPE *pItem  ){\
		return InsertList(  &pSelf->lBase, lIndex, (void*)pItem);\
	}\
	\
	short Remove##NAME( NAME* pSelf, ITEMTYPE *pItem ){\
		return RemoveList( &pSelf->lBase, (void*)pItem );\
	}\
	\
	short RemoveAt##NAME( NAME* pSelf, long lIndex ){\
		return RemoveAtList( &pSelf->lBase, lIndex );\
	}\
	\
	short GetAt##NAME( NAME* pSelf, long lIndex, ITEMTYPE **pItem ){\
		return GetAtList( &pSelf->lBase, lIndex, (void**)pItem  );\
	}\
	\
	long Count##NAME( NAME* pSelf ){\
		return CountList( &pSelf->lBase );\
	}\
	\
	short MoveListFirst##NAME( NAME* pSelf, ITEMTYPE *pItem ){\
		return MoveListFirst( &pSelf->lBase, (void*)pItem );\
	}\
	\
	short MoveListLast##NAME( NAME* pSelf, ITEMTYPE *pItem ){\
		return MoveListLast( &pSelf->lBase, (void*)pItem );\
	}\
	\
	void* GetListFirst##NAME( NAME* pSelf ){\
		return GetListFirst( &pSelf->lBase );\
	}\
	\
	void* GetListLast##NAME( NAME* pSelf ){\
		return GetListLast( &pSelf->lBase );\
	}\
	\
	short FindListItem##NAME( NAME *plSelf, ITEMTYPE *pItem ){\
		return FindListItem( &plSelf->lBase,pItem );\
	}\
	\
	void* FindFirst##NAME( NAME *plSelf ){\
		return FindFirstListItem( &plSelf->lBase );\
	}\
	\
	void* FindLast##NAME( NAME *plSelf ){\
		return FindLastListItem( &plSelf->lBase );\
	}\
	\
	void* FindPrev##NAME( NAME *plSelf, void *pliItem, ITEMTYPE** ppvItem ){\
		return FindPrevListItem( &plSelf->lBase, pliItem, (void**)ppvItem );\
	}\
	\
	void* FindNext##NAME( NAME *plSelf, void *pliItem, ITEMTYPE** ppvItem ){\
		return FindNextListItem( &plSelf->lBase, pliItem, (void**)ppvItem );\
	}\
	\

#ifdef __cplusplus
};
#endif

#endif /* _LIST_H_ */

