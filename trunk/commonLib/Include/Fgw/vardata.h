/*
 *	VarData.h
 *		(c) Copyright nisi 1993, 1995-2002
 */
#ifndef _VarData_h_
#define _VarData_h_
//--------------------------------------------------------
#include 	<sys/types.h>
#include	<stdio.h>
#include	<string.h>
#include	<stdlib.h>
#include	<errno.h>
//#include	<rmx_c.h>
//#include	<rmx_err.h>
#include <Fgw/FgwGenericType.h>
//--------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif
//--------------------------------------------------------
typedef unsigned char uchar_t;
//typedef unsigned int  uint_t;
//typedef unsigned short ushort_t;

//typedef void *	tOpaque;
//typedef tOpaque (*tMethodPointer)();
//typedef int   	(*tMethodInt)();

//#define cBoolFalse	FALSE	//for compatibility
//#define cBoolTrue	TRUE	//for compatibility

/*
 * Data_t type : 
 */
typedef struct 
{
	int  len;
	void* data;
} Data_t, *Data_p, tFgwData, *pFgwData;
typedef uchar_t *nstring_t;
#define DEFAULT_VD_BIAS		20
typedef struct
{
	int max_len;
	int bias;
	Data_t data;
} VarData_t, *VarData_p;
//typedef VarData_t Ot_VarData;
//typedef VarData_p Op_VarData;
//--------------------------------------------------------
extern char DumpData_delimiter;			/* default: '\n'*/
extern char *DumpData_spacer;			/* default: " | "*/
extern int  DumpData_columns;			/* default: 10*/
extern BOOL  DumpData_enable_lineindex; 	/* default: OtTrue;*/
//--------------------------------------------------------
pFgwData FgwData_new(
	int len,
	void* data
	);
pFgwData FgwData_duplicate(
	pFgwData data
	);
void FgwData_delete(
	pFgwData data
	);
int FgwData_compare(
	pFgwData data1,
	pFgwData data2
	);
BOOL VarData_changebias( 
	VarData_p,			/* */
	int 				/*  */
	);
VarData_p VarData_new( 			/* return: NULL - error */
	int 				/**/
	);
void VarData_delete(
	VarData_p 
	);
VarData_p VarData_clear(
	VarData_p 	/*vd_p;*/
	);
VarData_p VarData_grow(	 	/* return: NULL - error */
	VarData_p 			/*source_vd_p*/
	);
VarData_p VarData_add( 			/* return: NULL - error */
	VarData_p, 			/* vd_p;*/
	void *,				/* data; */
	int 				/* size; */
	);
VarData_p VarData_add_char(
	VarData_p,			/* vd_p;*/
	char 				/*c*/
	);
VarData_p VarData_add_nstring(
	VarData_p,			/* vd_p;*/
	nstring_t			/*string;*/
	);

#define VarData_cat( vd1, vd2 )\
		( VarData_add( (vd1), (vd2)->data.data, (vd2)->data.len) )
 
#define VarData_to_String( vd )	((String_t)(vd->data))

VarData_p DumpData(
	VarData_p ,
	Data_p 
	);
void DumpDataPrint1(
	 FILE* ,
	 Data_p 
	);
void DumpDataPrint2( 
	 FILE* ,
	 void *,
	 int 
	);
void DumpDataCompactPrint(
	FILE* out,
	void* data,
	int size
	);
//--------------------------------------------------------
#ifdef __cplusplus
};
#endif

#endif  /*_VarData_h_*/
