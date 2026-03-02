/*
 *	Copyright (c) 1995-98 OMRON Corporation.
 *	All rights reserved.
 */

/*	NOTICE : THIS FILE INCLUDES JAPANESE CODE */

#ifndef _RF_H
#define _RF_H

#include <time.h>
#include <stdio.h>

#define	C_RING_FILE_VERSION	100

/*  */
typedef struct _RingHead {
	unsigned int rh_version;		/*  */
	unsigned int rh_recordsize;		/*  */
	unsigned int rh_nrecords;		/*  */
	time_t rh_createtime;			/*  */
	unsigned int rh_countoverride;		/*  */
	int rh_firstrecord;		/*  */
	int			rh_lastrecord;		/*  */
} tRingHead, *pRingHead;

/*  */
typedef struct _RingFile {
	unsigned int rf_status;
	FILE	*rf_file;
	tRingHead rf_head;
} tRingFile, *pRingFile;

/* */
typedef int rf_data_length;
typedef struct {
	rf_data_length length;
	char *opaque_data;
} rf_record;

/* */

/*----------------------------------------------------
 * RingFile_create():
 *----------------------------------------------------*/
int RingFile_create(
		register pRingFile rf_p,
		char *name,
		unsigned int record_size,
		unsigned int nrecords);
/*-----------------------------------------------
 * RingFile_open(): 
 *-----------------------------------------------*/
int RingFile_open(
		register pRingFile rf_p, 
		char *name);
/*-----------------------------------------------
 * RingFile_close(): 
 *-----------------------------------------------*/
int RingFile_close(
		register pRingFile rf_p);
/*--------------------------------------------------
 * RingFile_get(): 
 *--------------------------------------------------*/
int RingFile_get(
		register pRingFile rf_p,
		unsigned int index,
		char *record_p,
		unsigned int *record_size);
/*--------------------------------------------
 * RingFile_put(): 
 *--------------------------------------------*/
int RingFile_put(
		pRingFile rf_p,
		char *record_p,
		unsigned int *record_size);
/*-----------------------------------------------
 * RingFile_clear(): 
 *-----------------------------------------------*/
int RingFile_clear(register pRingFile rf_p);

#define C_FOPEN_MODE	"w+b"		/* fopen()  */

#define	RF_RecordToOffset( record, record_size) \
	((record) *((record_size)+sizeof(rf_data_length))+sizeof(tRingHead))

#define RF_NextRecordNo( record, rh_p )	\
	( ( ((record)+1)==((pRingHead)(rh_p))->rh_nrecords ) ?  \
		0 : ((record) + 1) )


#endif /* _RF_H */
