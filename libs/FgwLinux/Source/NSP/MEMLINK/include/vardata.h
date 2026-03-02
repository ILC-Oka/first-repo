/*
 *	(c) Copyright OMRON Corporation 1995-1999
 *		All Rights Reserved.
 */

/*
 *	VarData.h
 *		(c) Copyright nisi 1993, 1995, 1999
 *
 *		
 */
#ifndef _VarData_h_
#define _VarData_h_
#include	<stdio.h>
#include	<string.h>
#include	<stdlib.h>
#include	<errno.h>
/*#include	<rmx_c.h>*/
/*#include	<rmx_err.h>*/
#include <FgwGenericType.h>

#ifdef __cplusplus
extern "C" {
#endif

/*--------------------------------------------------
 *
 *--------------------------------------------------*/
#define cFgwData_MaxSizeofByte	2048
typedef struct
{
	DWORD sizeofByte;
	BYTE data[cFgwData_MaxSizeofByte];
} tFgwData, *pFgwData;
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT BOOL WINAPI FgwData_new(
	pFgwData data
	);
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT void WINAPI FgwData_delete(
	pFgwData data
	);
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT BOOL WINAPI FgwData_append(
	pFgwData data,
	BYTE* appendData,
	DWORD appendDataSizeofByte
	);
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT BOOL WINAPI FgwData_appendOneDataAsAscii(
	pFgwData data,
	BYTE appendData
	);
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT BOOL WINAPI FgwData_appendOneData(
	pFgwData data,
	BYTE appendData
	);
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT int WINAPI FgwData_findFirstFgwData(
	pFgwData data,
	BYTE findData
	);
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT BOOL WINAPI FgwData_cutHeadByIndex(
	pFgwData data,
	int index
	);
/*--------------------------------------------------
 *
 *--------------------------------------------------*/
EXPORT BOOL WINAPI FgwData_cutHeadByData(
	pFgwData data,
	BYTE findData
	);

/*--------------------------------------------------
 *
 *--------------------------------------------------*/
#ifndef _otypes_h_
#define _otypes_h_

typedef unsigned char uchar_t;
/*typedef unsigned int  uint_t;*/
/*typedef uchar_t* caddr_t;*/
typedef unsigned short ushort_t;

typedef void *	tOpaque;
typedef tOpaque (*tMethodPointer)();
typedef int   	(*tMethodInt)();

#define cBoolFalse	((BOOLEAN)0)
#define cBoolTrue	((BOOLEAN)1)

/*
 * Data_t 型 : 
 */
typedef struct {
	int  len;
	void* data;
} Data_t, *Data_p;

#endif /*_otypes_h_*/


/*
 */
typedef uchar_t *nstring_t;

#define DEFAULT_VD_BIAS		20

/*
 */
typedef struct {
	int max_len;
	int bias;
	Data_t data;
} Ot_VarData, *Op_VarData;
typedef Ot_VarData VarData_t;
typedef Op_VarData VarData_p;

BOOLEAN VarData_changebias( 
	VarData_p,			/* */
	int 				/*  */
);

/*
 */
VarData_p VarData_new( 			/* return: NULL - error */
	int 				/**/
);

/*
 */
void VarData_delete(
	VarData_p 
);

/*
 * 
 */
VarData_p VarData_clear(
	VarData_p 	/*vd_p;*/
);

/*
 * 
 */
VarData_p VarData_grow(	 	/* return: NULL - error */
	VarData_p 			/*source_vd_p*/
);

/*
 * 
 */
VarData_p VarData_add( 			/* return: NULL - error */
	VarData_p, 			/* vd_p;*/
	void *,				/* data; */
	int 				/* size; */
);

/*
 * 
 */
VarData_p VarData_add_char(
	VarData_p,			/* vd_p;*/
	char 				/*c*/
);

/*
 * 
 */
VarData_p VarData_add_nstring(
	VarData_p,			/* vd_p;*/
	nstring_t			/*string;*/
);

/*
 * 
 */
#define VarData_cat( vd1, vd2 )\
		( VarData_add( (vd1), (vd2)->data.data, (vd2)->data.len) )
 
/*
 *  String_t 
 */
#define VarData_to_String( vd )	((String_t)(vd->data))

extern char DumpData_delimiter;			/* default: '\n'*/
extern char *DumpData_spacer;			/* default: " | "*/
extern int  DumpData_columns;			/* default: 10*/
extern BOOLEAN  DumpData_enable_lineindex; 	/* default: OtTrue;*/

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

#ifdef __cplusplus
};
#endif

#endif  /*_VarData_h_*/
