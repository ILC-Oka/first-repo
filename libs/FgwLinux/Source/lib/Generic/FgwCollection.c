//-----------------------------------------------------------
// (c) Copyright OMRON Corporation 2001 All Rights Reserved
//-----------------------------------------------------------
#include <Fgw/vardata.h>
#include <Fgw/FgwCollection.h>
#include <Fgw/FgwError.h>
//-----------------------------------------------------------
static void FgwMap_deleteRec(
	pFgwMap map,
	pFgwMapRec rec
	)
{
	//printf("FgwMap_deleteRec\n");
	if ( map->procs.deleteRec != NULL )
		map->procs.deleteRec(map, rec);
	FgwData_delete(rec->key);
	FgwData_delete(rec->content);
	free(rec);
}
//-----------------------------------------------------------
pFgwMap FgwMap_new(
	)
{
	pFgwMap map;

	//-------------------------------------
	// alloc a new manage struct
	//-------------------------------------
	map = (pFgwMap)calloc(1, sizeof(tFgwMap));
	if(map == NULL )
	{
		mFgwError_pushOsError();
		return NULL;
	}

	//-------------------------------------
	// initialize the manage struct
	//-------------------------------------
	map->first = NULL;
	map->procs.compareKey = FgwData_compare;

	return map;
}
//-----------------------------------------------------------
void FgwMap_delete(
	pFgwMap map
	)
{
	FgwMap_reset(map);

	if ( map != NULL )
		free(map);
}
//-----------------------------------------------------------
pFgwMapRec FgwMap_nextRec(
	pFgwMap map,
	pFgwMapRec rec
	)
{
	if ( map == NULL )
		return NULL;

	return rec->next;
}
//-----------------------------------------------------------
pFgwMapRec FgwMap_firstRec(
	pFgwMap map
	)
{
	if ( map == NULL )
		return NULL;

	return map->first;
}
//-----------------------------------------------------------
pFgwMapRec FgwMap_fetch(
	pFgwMap map,
	pFgwData key
	)
{
	pFgwMapRec rec;

	if ( map == NULL )
		return NULL;

	for ( rec = map->first; rec != NULL; rec = rec->next)
	{
		if ( map->procs.compareKey(rec->key, key) == 0 )
		{
			return rec;
		}
	}

	return NULL;
}
//-----------------------------------------------------------
pFgwMapRec FgwMap_add(
	pFgwMap map,
	pFgwData key,
	pFgwData content
	)
{
	pFgwMapRec rec;

	//---------------------------------------
	// invalid map instance
	//---------------------------------------
	if ( map == NULL )
		return NULL;

	//---------------------------------------
	// data already exists
	//---------------------------------------
	if ( (rec = FgwMap_fetch(map, key)) != NULL )
		return rec;

	if ( (rec = (pFgwMapRec)calloc(1, sizeof(tFgwMapRec))) == NULL )
	{
		return NULL;
	}
	rec->key = FgwData_duplicate(key);
	rec->content = FgwData_duplicate(content);
	rec->next = map->first;
	map->first = rec;

	return rec;
}
//-----------------------------------------------------------
pFgwMapRec FgwMap_removeRec(
	pFgwMap map,
	pFgwData key
	)
{
	pFgwMapRec* rec;
	pFgwMapRec deleteRec;

	if ( map == NULL )
		return NULL;

	for ( rec = &map->first; *rec != NULL; rec = &((*rec)->next) )
	{
		if ( map->procs.compareKey((*rec)->key, key) == 0 )
		{
			deleteRec = *rec;
			*rec = (*rec)->next;
			FgwMap_deleteRec(map, deleteRec);
			if ( *rec == NULL )
				return deleteRec;
		}
	}

	return NULL;
}
//-----------------------------------------------------------
void FgwMap_reset(
	pFgwMap map
	)
{
	pFgwMapRec rec;
	pFgwMapRec deleteRec;

	if ( map == NULL )
		return;

	for ( rec = map->first; rec != NULL;)
	{
		deleteRec = rec;
		rec = rec->next;
		FgwMap_deleteRec(map, deleteRec);
	}

	map->first = NULL;
}
//-----------------------------------------------------------
#if 0
#include <stdio.h>
main()
{
	pFgwMap map;
	pFgwData key;
	pFgwData content;

	if ( (map = FgwMap_new() ) == NULL )
	{
		printf("map new failed\n");
		exit(0);
	}

Loop:
	//---ADD--------------------------------------
	key = FgwData_new(strlen("nisi")+1, "nisi");
	content = FgwData_new(strlen("Yoshihide")+1, "Yoshihide");
	if ( FgwMap_add( map, key, content ) == NULL )
	{
		printf("add failed\n");
	}
	FgwData_delete(key);
	FgwData_delete(content);

	key = FgwData_new(strlen("mama")+1, "mama");
	content = FgwData_new(strlen("Kayoko")+1, "Kayoko");
	if ( FgwMap_add( map, key, content ) == NULL )
	{
		printf("add failed\n");
	}
	FgwData_delete(key);
	FgwData_delete(content);

	key = FgwData_new(strlen("child1")+1, "child1");
	content = FgwData_new(strlen("Satomi")+1, "Satomi");
	if ( FgwMap_add( map, key, content ) == NULL )
	{
		printf("add failed\n");
	}
	FgwData_delete(key);
	FgwData_delete(content);

	key = FgwData_new(strlen("ruriruri")+1, "ruriruri");
	content = FgwData_new(strlen("Shouki")+1, "Shouki");
	if ( FgwMap_add( map, key, content ) == NULL )
	{
		printf("add failed\n");
	}
	FgwData_delete(key);
	FgwData_delete(content);

	//---FETCH-------------------------------------
	{
		pFgwMapRec rec;
		key = FgwData_new(strlen("mama")+1, "mama");
		rec = FgwMap_fetch(map, key);
		printf("key %s - content %s\n", rec->key->data, rec->content->data);
		FgwData_delete(key);
	}
	{
		pFgwMapRec rec;
		key = FgwData_new(strlen("nisi")+1, "nisi");
		rec = FgwMap_fetch(map, key);
		printf("key %s - content %s\n", rec->key->data, rec->content->data);
		FgwData_delete(key);
	}

	//---DELETE------------------------------------
	key = FgwData_new(strlen("nisi")+1, "nisi");
	FgwMap_removeRec( map, key );
	FgwData_delete(key);

	goto Loop;

	FgwMap_delete(map);

}
#endif //0
//-----------------------------------------------------------
