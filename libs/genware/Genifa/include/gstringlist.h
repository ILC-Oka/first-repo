#ifndef _GSTRINGLIST_H_
#define _GSTRINGLIST_H_
#include "gbdlist.h"
#include <genifa.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GStringList*を要素とするコンテナ */
/* InterfaceList( GStrList,char ) */
InterfaceList( GStrList,GTCHAR )

typedef struct {
	GStrList slObjects;
}GStringList;

void InitGStringList( GStringList *pSelf);
/* short AddGStringList( GStringList *pSelf, char *pszString ); */
short AddGStringList( GStringList *pSelf, GTCHAR *pszString );
/* short InsertGStringList( GStringList *pSelf, long lIndex, char *pszString ); */
short InsertGStringList( GStringList *pSelf, long lIndex, GTCHAR *pszString );
void ClearGStringList(GStringList *pSelf );
short RemoveAtGStringList( GStringList *pSelf, long lIndex );
/* short GetAtGStringList( GStringList *pSelf, long lIndex, char** ppszString ); */
short GetAtGStringList( GStringList *pSelf, long lIndex, GTCHAR** ppszString );
long CountGStringList( GStringList *pSelf );

#ifdef __cplusplus
};
#endif

#endif /* _GSTRINGLIST_H_ */
