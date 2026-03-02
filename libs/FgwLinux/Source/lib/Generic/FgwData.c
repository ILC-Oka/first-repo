/*
 * 	VarData.c
 *	(c) Copyright nisi 1993,1994-2002
 */
#include <Fgw/FgwError.h>
#include "vardata.h"
//--------------------------------------------------------
pFgwData FgwData_new(
	int len,
	void* data
	)
{
	pFgwData newData;

	if ( len < 0 )
		return NULL;

	newData =  calloc(1, sizeof(tFgwData) );
	if ( newData == NULL )
	{
		mFgwError_pushOsError();
		return NULL;
	}

	newData->len = len;

	if ( newData->len > 0 )
	{
		newData->data = malloc(newData->len);
		if ( newData->data == NULL )
		{
			mFgwError_pushOsError();
			FgwData_delete(newData);
			return NULL;
		}
		if ( data == NULL )
		{
			FgwData_delete(newData);
			return NULL;
		}
		memcpy(newData->data, data, newData->len);
	}
	return newData;
}
//--------------------------------------------------------
pFgwData FgwData_duplicate(
	pFgwData data
	)
{
	if ( data == NULL )
		return NULL;

	return FgwData_new(data->len, data->data);
}
//--------------------------------------------------------
void FgwData_delete(
	pFgwData data
	)
{
	if ( data == NULL )
		return;
	if ( data->data != NULL )
		free(data->data);
	free(data);
}
//--------------------------------------------------------
int FgwData_compare(
	pFgwData data1,
	pFgwData data2
	)
{
	if ( (data1 == NULL) || (data2 == NULL ))
	{
		if ( data1 == data2 )
			return 0;
		if ( data1 == NULL )
			return -1;
		return 1;
	}

	if ( (data1->len == 0) || (data2->len == 0) )
	{
		if ( data1->len == data2->len )
			return 0;
		if ( data1->len == 0 )
			return -1;
		return 1;
	}

	if ( (data1->data == NULL) || (data2->data == NULL) )
	{
		if ( data1->data == data2->data )
			return 0;
		if ( data1->data == NULL )
			return -1;
		return 1;
	}

	return memcmp(data1->data, data2->data, min(data1->len, data2->len));
}

