//-----------------------------------------------------------
// (c) Copyright OMRON Corporation 2001 All Rights Reserved
//-----------------------------------------------------------
#ifndef _FgwCollection_h_
#define _FgwCollection_h_
#pragma message(__FILE__)
//-----------------------------------------------------------
#include <Fgw/vardata.h>
//-----------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/
//-----------------------------------------------------------
struct _tagFgwMapRec;
typedef struct _tagFgwMap
{
	struct 
	{
		int (*compareKey)(pFgwData, pFgwData);
		void (*deleteRec)(struct _tagFgwMap* map, struct _tagFgwMapRec* rec);
	} procs;
	struct _tagFgwMapRec* first;
} tFgwMap, *pFgwMap;

typedef struct _tagFgwMapRec 
{
	struct _tagFgwMapRec* next;
	pFgwData key;
	pFgwData content;
} tFgwMapRec, *pFgwMapRec;
//-----------------------------------------------------------
pFgwMap FgwMap_new(
	);
void FgwMap_delete(
	pFgwMap map
	);
pFgwMapRec FgwMap_fetch(
	pFgwMap map,
	pFgwData key
	);
pFgwMapRec FgwMap_add(
	pFgwMap map,
	pFgwData key,
	pFgwData content
	);
pFgwMapRec FgwMap_removeRec(
	pFgwMap map,
	pFgwData key
	);
void FgwMap_reset(
	pFgwMap map
	);
pFgwMapRec FgwMap_firstRec(
	pFgwMap map
	);
pFgwMapRec FgwMap_nextRec(
	pFgwMap map,
	pFgwMapRec rec
	);

//-----------------------------------------------------------
#ifdef __cplusplus
}
#endif /*__cplusplus*/
#endif //_FgwCollection_h_
