#ifndef _GBASEWINDOWLIST_H_
#define _GBASEWINDOWLIST_H_
#include "gbdlist.h"
#include "gbasewindow.h"

#ifdef __cplusplus
extern "C" {
#endif

/* GBaseWindow*を要素とするコンテナ */
InterfaceList( GBWList,GBaseWindow )

typedef struct {
	GBWList gbwlObjects;
}GBaseWindowList;

void InitGBaseWindowList( GBaseWindowList* pSelf );
short AddGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow );
void ClearGBaseWindowList( GBaseWindowList* pSelf );
short RemoveGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow );
short MoveFirstGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow );
short MoveLastGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow );
GBaseWindow* GetFirstGBaseWindowList( GBaseWindowList* pSelf );
GBaseWindow* GetLastGBaseWindowList( GBaseWindowList* pSelf );
short FindListItemGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow );
void* FindFirstItemGBaseWindowList( GBaseWindowList* pSelf );
void* FindNextItemGBaseWindowList( GBaseWindowList* pSelf, void* pvListItem, GBaseWindow **pBaseWindow );
void* FindLastItemGBaseWindowList( GBaseWindowList* pSelf );
void* FindPrevItemGBaseWindowList(  GBaseWindowList* pSelf, void* pvListItem, GBaseWindow **pBaseWindow );
long CountGBaseWindowList( GBaseWindowList *pSelf );
short InsertGBaseWindowList( GBaseWindowList* pSelf,long lIndex,GBaseWindow *pBaseWindow );

#ifdef __cplusplus
};
#endif

#endif /* _GBASEWINDOWLIST_H_ */
