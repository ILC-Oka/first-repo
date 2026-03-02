/*
 * 	VarData.c
 *	(c) Copyright nisi 1993,1994-2002
 */
//--------------------------------------------------------
#include <stdio.h>
#include <ctype.h>
#include <Fgw/FgwError.h>
#include <Fgw/vardata.h>
//--------------------------------------------------------
char DumpData_delimiter = '\n';
char *DumpData_spacer = (char*)" | ";
int  DumpData_columns = 10;
BOOL DumpData_enable_lineindex = TRUE;
//--------------------------------------------------------
//------------------------------------------
VarData_p VarData_new(
	int max_len
	)
{
	VarData_p vd_p;
	if ( max_len <= 0 )
		return NULL;
	if ( (vd_p = (VarData_p)malloc( sizeof(VarData_t))) == NULL )
	{
		return NULL;
	}
	if ( (vd_p->data.data = (void*)malloc( max_len )) == NULL )
	{
		free( vd_p );
		return NULL;
	}
	vd_p->data.len = 0;
	vd_p->max_len = max_len;
	vd_p->bias = DEFAULT_VD_BIAS;
	return vd_p;
}
//------------------------------------------
void VarData_delete(
	VarData_p vd_p
	)
{
	free( vd_p->data.data );
	free( vd_p );
}
//------------------------------------------
VarData_p VarData_grow(
	VarData_p src_vd_p
	)
{
	VarData_p dest_vd_p;
	if ( (dest_vd_p = VarData_new(src_vd_p->max_len+src_vd_p->bias))==NULL)
	{
		return NULL;
	}
	/*bcopy( src_vd_p->data.data, dest_vd_p->data.data, src_vd_p->data.len);*/
	memmove( (void*)(dest_vd_p->data.data), (void*)(src_vd_p->data.data), (size_t)(src_vd_p->data.len));
	dest_vd_p->data.len = src_vd_p->data.len;
	VarData_delete( src_vd_p );
	return dest_vd_p;
}
//------------------------------------------
VarData_p VarData_add(
	VarData_p vd_p,
	void *data,
	int size
	)
{
	if ( size < 0 )
		return NULL;
	while ( (vd_p->data.len + size) > vd_p->max_len )
	{
		if ( (vd_p = VarData_grow(vd_p)) == NULL )
		{
			return NULL;
		}
	}
	/*bcopy( data, (vd_p->data.data+vd_p->data.len), size );*/
	memmove( (void*)(((char*)vd_p->data.data)+vd_p->data.len), (void*)data, (size_t)size );
	vd_p->data.len += size;
	return vd_p;
}
//------------------------------------------
VarData_p VarData_clear(
	VarData_p vd_p
	)
{
	vd_p->data.len = 0;
	return vd_p;
}
//------------------------------------------
BOOL VarData_changebias(
	VarData_p vd_p,
	int bias
	)
{
	if ( bias <= 0 )
		return FALSE;
	vd_p->bias = bias;
	return TRUE;
}
//------------------------------------------
VarData_p VarData_add_char(
	VarData_p vd_p,
	char c
	)
{
	return VarData_add( vd_p, &c, sizeof(c) );
}
//------------------------------------------
VarData_p VarData_add_nstring(
	VarData_p vd_p,
	nstring_t string
	)
{
	return VarData_add( vd_p, (void *)string, strlen((char*)string) );
}
#if 0
{
	int len = 0 ;
	int columns=1;
	uchar_t *c = (uchar_t*)data->data;
	char buf[10];
	VarData_p vd_char = VarData_new(DumpData_columns);

	do
	{
		//----- print index -----
		if ( DumpData_enable_lineindex)
		{
			sprintf(buf, "%.5d ",len);
			vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
			vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
		}

		len++;
	}
	while (len < data->len);
	
	if ( DumpData_enable_lineindex)
	{
		sprintf(buf, "%.5d ",len);
		vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
		vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
	}
	
	for ( ;len < data->len; len++ )
	{
		sprintf(buf, "%.2x ",*c);
		vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
		vd_char = VarData_add_char( vd_char, isprint(*c)?(*c):'.');

		if ( columns == DumpData_columns )
		{
			vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
			vd_p = VarData_cat( vd_p, vd_char );
			VarData_clear(vd_char);
			vd_p = VarData_add_char( vd_p, DumpData_delimiter);
			columns = 0;

			if ( DumpData_enable_lineindex && (len+1 < data->len) )
			{
				sprintf(buf, "%.5d ",len+1);
				vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
				vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
			}
		}
		c++;
		columns++;
	}
	for ( ;columns <= DumpData_columns;columns++ )
	{
		sprintf(buf, "   ");
		vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
	}
	vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
	vd_p = VarData_cat( vd_p, vd_char );
	vd_p = VarData_add_char( vd_p, DumpData_delimiter);
	VarData_delete( vd_char);
	return vd_p;
}
#endif
//------------------------------------------
VarData_p DumpData(
	VarData_p vd_p,
	Data_p data
	)
{
	int len = 0 ;
	int columns = 0;
	uchar_t *c = (uchar_t*)data->data;
	char buf[10];
	VarData_p vd_char;

	//-----if no data, do nothing-----
	if ( data->len == 0 )
	{
		VarData_clear(vd_p);
		return vd_p;
	}

	vd_char = VarData_new(DumpData_columns);

	do
	{
		//----- print index -----
		if ( DumpData_enable_lineindex && (columns == 0) )
		{
			sprintf(buf, "%.5d ",len);
			vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
			vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
		}

		//-----add one byte-----
		sprintf(buf, "%.2x ",*c);
		vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
		vd_char = VarData_add_char( vd_char, isprint(*c)?(*c):'.');
		columns++;
		c++;

		if ( columns == DumpData_columns )
		{
			vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
			vd_p = VarData_cat( vd_p, vd_char );
			VarData_clear(vd_char);
			vd_p = VarData_add_char( vd_p, DumpData_delimiter);
			columns = 0;
		}

		len++;
	}
	while (len < data->len);
	
	//-----remain column-----
	if ( columns != 0)
	{
		for ( ;columns < DumpData_columns;columns++ )
		{
			sprintf(buf, "   ");
			vd_p = VarData_add_nstring( vd_p, (nstring_t)buf);
		}
		vd_p = VarData_add_nstring( vd_p, (nstring_t)DumpData_spacer);
		vd_p = VarData_cat( vd_p, vd_char );
		vd_p = VarData_add_char( vd_p, DumpData_delimiter);
	}

	VarData_delete( vd_char);
	return vd_p;
}
//------------------------------------------
void DumpDataPrint1(
	FILE* stream,
	Data_p data
	)
{
	VarData_p vp = VarData_new(20);
	vp = DumpData( vp, data );
	fwrite( vp->data.data, vp->data.len, 1, stream);
	VarData_delete(vp);
}
//------------------------------------------
void DumpDataPrint2(
	FILE* stream,
	void *buf,
	int len
	)
{
	VarData_p vp = VarData_new(20);
	Data_t data;

	data.data = buf;
	data.len = len;
	vp = DumpData( vp, &data );
	fwrite( vp->data.data, vp->data.len, 1, stream);
	VarData_delete(vp);
}
//--------------------------------------------------------
static void _printIndex(
	FILE* out,
	DWORD index
	)
{
	if ( DumpData_columns == 16 )
		fprintf(out, "0x%.04lx%s",index,DumpData_spacer);
	else
		fprintf(out, "%.05lu%s",index,DumpData_spacer);
}
//--------------------------------------------------------
void DumpDataCompactPrint(
	FILE* out,
	void* data,
	int size
	)
{
	int index;
	BYTE* dataPtr = data;
	BOOL storeData;
	extern BOOL DumpData_enable_lineindex;

	storeData = DumpData_enable_lineindex;
	DumpData_enable_lineindex = FALSE;

	for ( index = 0; index < (size/DumpData_columns); index++ )
	{
		//----- print index -----
		_printIndex(out, index*DumpData_columns);

		DumpDataPrint2( out, dataPtr, DumpData_columns);
		dataPtr += DumpData_columns;
	}

	if ( (size%DumpData_columns) != 0 )
	{
		//----- print index -----
		_printIndex(out, index*DumpData_columns);
		DumpDataPrint2(out, dataPtr,size%DumpData_columns);
	}

	DumpData_enable_lineindex = storeData;
}
//--------------------------------------------------------
