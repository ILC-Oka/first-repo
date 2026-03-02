#ifndef _LIST_MS_H_
#define _LIST_MS_H_
#include "gutility.h"
#include "gbdlist.h"

#ifdef GMULTITASK

#ifdef __cplusplus
extern "C" {
#endif

/* 双方向リスト(マルチタスク用) */
typedef struct {
	List list;
	short nLogicalTaskID;
	unsigned char ucType;
	unsigned char ucPlane;
}List_MS;


/* リストの初期化 */
void InitList_MS( List_MS *plSelf, short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane ); 
/* リストのクリア */
void ClearList_MS( List_MS *plSelf );
/* リストのコピー */
void CopyList_MS( List_MS *plSelf, List_MS *plSource );
/* リストの追加 */
short AddList_MS( List_MS *plSelf, void *pvItem );
/* リストの挿入 */
short InsertList_MS( List_MS *plSelf, long lIndex, void *pvItem );
/* リストの削除 */
short RemoveList_MS( List_MS *plSelf, void *pvItem );
short RemoveAtList_MS( List_MS *plSelf, long lIndex );

/* インタフェースの定義のマクロ */
#define InterfaceList_MS( NAME,ITEMTYPE )\
	typedef struct {\
		List_MS lBase;\
	} NAME;\
	void Init##NAME( NAME* pSelf, short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane );\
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
#define ImplementList_MS( NAME,ITEMTYPE )\
	void Init##NAME( NAME* pSelf, short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane ){\
		InitList_MS( &pSelf->lBase, nLogicalTaskID, ucType, ucPlane );\
	}\
	\
	void Clear##NAME( NAME* pSelf ){\
		ClearList_MS( &pSelf->lBase );\
	}\
	\
	void Copy##NAME( NAME* pSelf, NAME* pSource ){\
		CopyList_MS( &pSelf->lBase, &pSource->lBase );\
	}\
	\
	short Add##NAME( NAME* pSelf,ITEMTYPE *pItem  ){\
		return AddList_MS(  &pSelf->lBase, (void*)pItem);\
	}\
	\
	short Insert##NAME( NAME* pSelf,long lIndex,ITEMTYPE *pItem  ){\
		return InsertList_MS(  &pSelf->lBase, lIndex, (void*)pItem);\
	}\
	\
	short Remove##NAME( NAME* pSelf, ITEMTYPE *pItem ){\
		return RemoveList_MS( &pSelf->lBase, (void*)pItem );\
	}\
	\
	short RemoveAt##NAME( NAME* pSelf, long lIndex ){\
		return RemoveAtList_MS( &pSelf->lBase, lIndex );\
	}\
	\
	short GetAt##NAME( NAME* pSelf, long lIndex, ITEMTYPE **pItem ){\
		return GetAtList( &pSelf->lBase.list, lIndex, (void**)pItem  );\
	}\
	\
	long Count##NAME( NAME* pSelf ){\
		return CountList( &pSelf->lBase.list );\
	}\
	\
	short MoveListFirst##NAME( NAME* pSelf, ITEMTYPE *pItem ){\
		return MoveListFirst( &pSelf->lBase.list, (void*)pItem );\
	}\
	\
	short MoveListLast##NAME( NAME* pSelf, ITEMTYPE *pItem ){\
		return MoveListLast( &pSelf->lBase.list, (void*)pItem );\
	}\
	\
	void* GetListFirst##NAME( NAME* pSelf ){\
		return GetListFirst( &pSelf->lBase.list );\
	}\
	\
	void* GetListLast##NAME( NAME* pSelf ){\
		return GetListLast( &pSelf->lBase.list );\
	}\
	\
	short FindListItem##NAME( NAME *pSelf, ITEMTYPE *pItem ){\
		return FindListItem( &pSelf->lBase.list,pItem );\
	}\
	\
	void* FindFirst##NAME( NAME *pSelf ){\
		return FindFirstListItem( &pSelf->lBase.list );\
	}\
	\
	void* FindLast##NAME( NAME *pSelf ){\
		return FindLastListItem( &pSelf->lBase.list );\
	}\
	\
	void* FindPrev##NAME( NAME *pSelf, void *pliItem, ITEMTYPE** ppvItem ){\
		return FindPrevListItem( &pSelf->lBase.list, pliItem, (void**)ppvItem );\
	}\
	\
	void* FindNext##NAME( NAME *pSelf, void *pliItem, ITEMTYPE** ppvItem ){\
		return FindNextListItem( &pSelf->lBase.list, pliItem, (void**)ppvItem );\
	}\
	\

#ifdef __cplusplus
};
#endif

#endif	/* GMULTITASK */


#endif /* _LIST_MS_H_ */

