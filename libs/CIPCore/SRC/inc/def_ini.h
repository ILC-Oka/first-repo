/****************************************************************************/
/*					(C) Copyright OMRON Corporation 2007					*/
/*							 All rights reserved.				 			*/
/****************************************************************************/

/****************************************************************************
**
** File name
** ---------
**
** DEF_INI.H
**
*****************************************************************************
***
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* communications device public interfaces		   */
#include "mr.h" 		/* Message Router public interfaces 			   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "um.h" 		/* UCMM public interfaces						   */
#include "cm.h" 		/* Connection Manager public interfaces 		   */
#include "mg.h" 		/* Message utility public interface 			   */

#include "en.h" 		/* Ethernet backplane CD public interfaces		   */

#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif

#include "en_sock.h"
#include <netdb.h>
#include "mr_routr.h"	/* Message Router private interfaces			   */

#include "um_servr.h"
#include "um_clien.h"

#include "cm_targt.h"	/* Connection Manager Target private interfaces 		*/
#include "cm_orig.h"	/* Connection Manager Origination private interfaces	*/
#include "cm_bridge.h"	/* Connection Manager Bridge private interfaces 		*/

#include "en_encap.h"
#include "en_cd.h"

#ifdef OS9
#include "os_os9.h"
#endif
#ifdef LINUX
#include "os_linux.h"
#endif

#include "gs_util.h"	/* this module's own private interfaces 		   */

// <stdlib.h> or <mallloc.h>
extern void *calloc (size_t __nmemb, size_t __size);

/*
*****************************************************************************
***
*****************************************************************************
*/

	char ID_DEF_PRODUCT_NAME[33] = { 0 };

	unsigned long CIP_CLASS_1_CONNECTIONS;
	unsigned long CIP_CLASS_3_CONNECTIONS;
	unsigned long CIP_TOTAL_CONNECTIONS;
	unsigned long CIP_UCMM_SERVER_RESOURCES;
	unsigned long CIP_UCMM_CLIENT_RESOURCES;
	unsigned long CIP_UCMM_TOTAL_RESOURCES;

	unsigned long ID_DEF_VENDOR;
	unsigned long ID_DEF_PRODUCT_TYPE;
	unsigned long ID_DEF_PRODUCT_CODE;
	unsigned long ID_DEF_MAJOR_REVISION;
	unsigned long ID_DEF_MINOR_REVISION;
	unsigned long ID_DEF_SERIAL_NUMBER;
	unsigned long ID_DEF_PRODUCT_NAME_LEN;
	unsigned long RESET_ENABLE;

	unsigned long CM_CLASS_1_CONNECTIONS;
	unsigned long CM_CLASS_3_CONNECTIONS;
	unsigned long CM_MAX_CONNECTIONS;
	unsigned long CM_MAX_UCMM_SERVER_RESOURCES;
	unsigned long CM_MAX_UCMM_CLIENT_RESOURCES;

	unsigned long MR_USER_OBJECTS;
	unsigned long MG_EXPSERVER_MSG_RESOURCES;

	unsigned long CD_NUM_CLASS_1;
	unsigned long CD_NUM_CLASS_3;
	unsigned long CD_NUM_CONNECTIONS;
	unsigned long CD_EN_GEN_TAG_MAX;

	unsigned long EN_MAX_TCP_SOCKETS;
	unsigned long EN_MAX_INCOMING_CONNECTIONS;
	unsigned long EN_MAX_OUTGOING_CONNECTIONS;

	unsigned long UM_UCMM_MAX_CLIENT_TRANS_RECS;
	unsigned long UM_UCMM_MAX_SERVER_TRANS_RECS;
	unsigned long UM_UCMM_MAX_TRANS_RECS;
	unsigned long UM_LC_TRANS_REC_MASK;
	unsigned long UM_LC_SEQ_NO_INCR;

	unsigned long CIP_TID_EN_CD_ENCAP_SEND;
	unsigned long CIP_NUM_OF_TID;

	unsigned long PRI_BASE_C0;
	unsigned long PRI_BASE_C1;
	unsigned long PRI_BASE_C2;
	unsigned long PRI_BASE_C3;
	unsigned long PRI_BASE_C4;

	unsigned long CD_LAST_C1C_TRANSPORT;
	unsigned long CD_FIRST_C1P_TRANSPORT;
	unsigned long CD_LAST_C1P_TRANSPORT;
	unsigned long CD_FIRST_C3_TRANSPORT;
	unsigned long CD_LAST_C3_TRANSPORT;
	unsigned long CD_LAST_TRANSPORTS;

	unsigned long PKTBUF_TBL_MAX;

	unsigned long MR_MAX_OBJECTS;
	unsigned long CIP_MID_EN_CD_ENCAP_SEND;
	unsigned long CIP_MID_EN_CD_ENCAP_TEMP;
	unsigned long CIP_MID_EN_CD_ENCAP_START;
	unsigned long CIP_NUM_OF_MID;
	unsigned long CIP_NUM_OF_EID;

 	unsigned long CIP_PRI_GS_TIMER;						/* Timer service						*/
 	unsigned long CIP_PRI_NA_SRV;						/* Core server interface service		*/
 	unsigned long CIP_PRI_NA;							/* Core application interface service	*/
 	unsigned long CIP_PRI_NA_API;				 		/* Core API service 					*/
 	unsigned long CIP_PRI_EN_CD_CONFIG;			 		/* Ethernet CD Configuration			*/
 	unsigned long CIP_PRI_EN_CD_TX_UNSCH;				/* Ethernet CD TX Unscheduled			*/
 	unsigned long CIP_PRI_EN_CD_PASSIVE_WAIT;			/* Ethernet CD Encap Msg Passive Wait	*/
 	unsigned long CIP_PRI_EN_CD_OUTGOING;				/* Ethernet CD Encap Msg Outgoing		*/
 	unsigned long CIP_PRI_EN_CD_ENCAP_RECV;				/* Ethernet CD Encap Msg Receive		*/
 	unsigned long CIP_PRI_EN_CD_ENCAP_SEND;				/* Ethernet CD Encap Msg Send			*/
 	unsigned long CIP_PRI_EN_CD_UDP_RECV;				/* Ethernet CD Encap UDP Receive		*/
 	unsigned long CIP_PRI_EN_CD_UDP_SEND;				/* Ethernet CD Encap UDP Send			*/
 	unsigned long CIP_PRI_EN_CD_CLASS1_RECV;			/* Ethernet CD Class1 UDP Receive		*/
 	unsigned long CIP_PRI_EN_CD_CLASS1_SEND;		 	/* Ethernet CD Class1 RPI Send			*/
 	unsigned long CIP_PRI_MR;						 	/* Message Router						*/
 	unsigned long CIP_PRI_NV;							/* Non-Volatile Object					*/
 	unsigned long CIP_PRI_UM;						 	/* UCMM processing						*/
 	unsigned long CIP_PRI_ID;						 	/* Identity Object						*/
 	unsigned long CIP_PRI_CM;							/* Connection Manager					*/
 	unsigned long CIP_PRI_PT;						 	/* Port Object							*/
 	unsigned long CIP_PRI_EL;					 		/* Ethernet link						*/
	unsigned long CIP_PRI_TP;							/* TCP/IP Interface 					*/
	unsigned long CIP_PRI_EI;							/* Ethernet list identity				*/

	unsigned long GS_TOTAL_HEAP_SIZE;
	unsigned long GS_HEAP_MIN_BLK_SIZE;
	unsigned long GS_HEAP_MAX_BLK_SIZE;
	unsigned long GS_HEAP_MAX_CAPACITIES;
	unsigned long GS_HEAP_NUM_PARTITIONS;
	unsigned long GS_HEAP_NUM_BUCKETS;

	unsigned long GS_PARTITION_SIZES[ 10 ];
	unsigned long GS_PARTITION_CAPACITIES[ 10 ];
	unsigned long GS_PARTITION_THROTTLES[ 10 ];
/*
*****************************************************************************
***			Macro Define
*****************************************************************************
*/
#define CALLOC( point, type, num )									\
{																	\
	if(( point = ( type* )calloc( num, sizeof( type ))) == NULL )	\
	{																\
	 	printf( "Memmory Alloc Error!! \n" );						\
	 	CHECKPOINT;													\
	 	return( -1 );												\
	}																\
}

#define CALLOC_W( point, type, num1, num2 )											\
{																					\
	int		i;																		\
	if(( point = ( type** )calloc( num1, sizeof( *point ))) == NULL )				\
	{																				\
	 	printf( "Memmory Alloc Error!! \n" );										\
	 	CHECKPOINT;																	\
	 	return( -1 );																\
	}																				\
	else																			\
	{	for( i = 0; i < num1; i++ )													\
		{																			\
			if(( point[ i ] = ( type* )calloc( num2, sizeof( type ))) == NULL )		\
			{																		\
	 			printf( "Memmory Alloc Error!!  \n" );								\
	 			CHECKPOINT;															\
	 			return( -1 );														\
			}																		\
		}																			\
	}																				\
}

#define FREE_W( point, num )	\
{								\
	int		i;					\
	for( i = 0; i < num; i++ )	\
	{							\
		free( point[ i ] );		\
	}							\
	free( point );				\
}

/****************************************************************************
** Globals
*****************************************************************************
*/

/*	----------------  CM.TARGT.c  -------------------------------- */
extern CM_ConnectionRecordType 		*cm_ConnectionRec;
extern cm_CloseReqRecType			*cm_CloseReqRec;
#ifdef	CD_GN_OBJECTS
	extern cm_ForwardReqRecType		*cm_ForwardReqRec;
	extern CM_BridgeTidRecType 		*cm_BridgeTidRec;
	extern UINT16					**cm_FoPacketRec;
	extern UINT16					**cm_FcPacketRec;
	extern UINT16					**cm_FoReplyPacketRec;
#endif
#ifdef	CM_USE_IO_BRIDGE
	extern cm_AppIfRecordType		*cm_AppIfRecord;
#endif

/*	----------------  en_cd.c  ---------------------------------- */
extern en_DataType					en_s;
extern	GS_TaskSeedType				*en_TCPRecvTask;
extern	GS_TaskSeedType				*en_TCPSendTask;
extern	en_EncapTaskInfoType		*en_EncapTaskInfo;
#ifdef EN_USE_CLASS_1
	extern	en_SchTxListEntryType	*en_SchTxListRecs;
#endif
extern	char				**recv_task_name;
extern	char				**send_task_name;
extern	char				**event_name;
extern	char				**recv_mbox_name;
extern	char				**send_mbox_name;
extern	char				**tmp_mbox_name;
extern	char				**start_mbox_name;

/*	----------------  en_encap.c  ------------------------------- */
extern	ECE 					*sIncHostList;
extern	ECE 					*sOutHostList;
extern	PKTBUF					*sPktbufTable;
extern	UINT8					**SendFrameBuffer;

/*	----------------  CD_UTIL.c  -------------------------------- */
extern CD_DataType 					CD_s;
extern	CD_TransRecBuffType 		*TransportRecBuff;
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
	extern	LQ_QueueHeadNodeType	*cd_RecIdsQueueHead;
	extern	CD_RecordIdsType		*CD_RecordIds;
#endif

/*	----------------  UM_SERVR.c  ------------------------------- */
extern	um_ServerTransRecType		*um_ServerTransRecBuffer;
extern	um_ClientTransRecType		*um_ClientTransRecBuffer;

/*	----------------  UM_CLIEN.c  ------------------------------ */
extern	um_ClientDiscardSockRecType	*um_ClientDiscardSockRec;
extern	um_TransRecType 			**um_apsClientTransRecPtrs;

/*	----------------  MG_UTIL.c  -------------------------------- */
extern	mg_RegObjRecType			*mg_RegObjRecs;
extern	MG_C3ExpMsgRecordListType  	*mg_C3ExpMsgRecordList;
extern	mg_ExpMsgServerTblType		*mg_ExpMsgServerTbl;
/*	----------------- MR_ROUTR.c  ------------------------------- */
extern mr_DataType				mr_s;

/*	----------------  os_os9.c	--------------------------------- */
extern	_OS_ThreadSeedType		*_ThreadSeed;
extern	_OS_EventSeedType		*_EventSeed;
extern	_OS_MsgBoxSeedType		*_MsgBoxSeed;

/*	----------------  GS_HEAP.c  -------------------------------- */
extern UINT8				*abGsHeapArea;

/*	----------------  GS_UTIL.c  -------------------------------- */
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	extern gs_HeapMallocLogType		**gs_HeapMallocLog;
#endif
#endif

#ifdef BUILD_DEB
#ifndef GS_DEB_EM_WRITE_LOG
	;
#else
	extern UINT16					*gs_paiHeapPopulation;
#endif
#endif

extern	gs_HeapSubSystemType 	gs_sHeap;

/*	---------------- GS_TaskSeed const Table  ------------------- */
extern GS_TaskSeedType 		gs_TaskSeed[];
extern GS_TaskSeedType 		na_TaskSeed[];
extern GS_TaskSeedType 		en_TaskSeed[];
extern GS_TaskSeedType 		mr_TaskSeed[];
extern GS_TaskSeedType 		nv_TaskSeed[];
extern GS_TaskSeedType 		um_TaskSeed[];
extern GS_TaskSeedType 		id_TaskSeed[];
extern GS_TaskSeedType 		cm_TaskSeed[];
extern GS_TaskSeedType 		pt_TaskSeed[];
extern GS_TaskSeedType 		el_TaskSeed[];
extern GS_TaskSeedType 		tp_TaskSeed[];
extern GS_TaskSeedType 		ei_TaskSeed[];

