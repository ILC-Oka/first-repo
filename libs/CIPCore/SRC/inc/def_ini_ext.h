/****************************************************************************/
/*					(C) Copyright OMRON Corporation 2007					*/
/*							 All rights reserved.				 			*/
/****************************************************************************/

/****************************************************************************
**
** File name
** ---------
**
** Def_Ini_Ext.H
**
*****************************************************************************
***    Globals
*****************************************************************************
*/
	extern char ID_DEF_PRODUCT_NAME[33];

	extern unsigned long CIP_CLASS_1_CONNECTIONS;
	extern unsigned long CIP_CLASS_3_CONNECTIONS;
	extern unsigned long CIP_TOTAL_CONNECTIONS;
	extern unsigned long CIP_UCMM_SERVER_RESOURCES;
	extern unsigned long CIP_UCMM_CLIENT_RESOURCES;
	extern unsigned long CIP_UCMM_TOTAL_RESOURCES;

	extern unsigned long ID_DEF_VENDOR;
	extern unsigned long ID_DEF_PRODUCT_TYPE;
	extern unsigned long ID_DEF_PRODUCT_CODE;
	extern unsigned long ID_DEF_MAJOR_REVISION;
	extern unsigned long ID_DEF_MINOR_REVISION;
	extern unsigned long ID_DEF_SERIAL_NUMBER;
	extern unsigned long ID_DEF_PRODUCT_NAME_LEN;
	extern unsigned long RESET_ENABLE;

	extern unsigned long CM_CLASS_1_CONNECTIONS;
	extern unsigned long CM_CLASS_3_CONNECTIONS;
	extern unsigned long CM_MAX_CONNECTIONS;
	extern unsigned long CM_MAX_UCMM_SERVER_RESOURCES;
	extern unsigned long CM_MAX_UCMM_CLIENT_RESOURCES;

	extern unsigned long MR_USER_OBJECTS;

	extern unsigned long CD_NUM_CLASS_1;
	extern unsigned long CD_NUM_CLASS_3;
	extern unsigned long CD_NUM_CONNECTIONS;
	extern unsigned long CD_EN_GEN_TAG_MAX;

	extern unsigned long EN_MAX_TCP_SOCKETS;
	extern unsigned long EN_MAX_INCOMING_CONNECTIONS;
	extern unsigned long EN_MAX_OUTGOING_CONNECTIONS;

	extern unsigned long UM_UCMM_MAX_CLIENT_TRANS_RECS;
	extern unsigned long UM_UCMM_MAX_SERVER_TRANS_RECS;
	extern unsigned long UM_UCMM_MAX_TRANS_RECS;
	extern unsigned long UM_LC_TRANS_REC_MASK;
	extern unsigned long UM_LC_SEQ_NO_INCR;

	extern unsigned long CIP_TID_EN_CD_ENCAP_SEND;
	extern unsigned long CIP_NUM_OF_TID;

	extern unsigned long PRI_BASE_C0;
	extern unsigned long PRI_BASE_C1;
	extern unsigned long PRI_BASE_C2;
	extern unsigned long PRI_BASE_C3;
	extern unsigned long PRI_BASE_C4;

	extern unsigned long CD_LAST_C1C_TRANSPORT;
	extern unsigned long CD_FIRST_C1P_TRANSPORT;
	extern unsigned long CD_LAST_C1P_TRANSPORT;
	extern unsigned long CD_FIRST_C3_TRANSPORT;
	extern unsigned long CD_LAST_C3_TRANSPORT;
	extern unsigned long CD_LAST_TRANSPORTS;

	extern unsigned long PKTBUF_TBL_MAX;

	extern unsigned long MR_MAX_OBJECTS;
	extern unsigned long MG_EXPSERVER_MSG_RESOURCES;

	extern unsigned long MR_MAX_OBJECTS;
	extern unsigned long CIP_MID_EN_CD_ENCAP_SEND;
	extern unsigned long CIP_MID_EN_CD_ENCAP_TEMP;
	extern unsigned long CIP_MID_EN_CD_ENCAP_START;
	extern unsigned long CIP_NUM_OF_MID;
	extern unsigned long CIP_NUM_OF_EID;

 	extern unsigned long CIP_PRI_GS_TIMER;						/* Timer service						*/
 	extern unsigned long CIP_PRI_NA_SRV;						/* Core server interface service		*/
 	extern unsigned long CIP_PRI_NA;							/* Core application interface service	*/
 	extern unsigned long CIP_PRI_NA_API;				 		/* Core API service 					*/
 	extern unsigned long CIP_PRI_EN_CD_CONFIG;			 		/* Ethernet CD Configuration			*/
 	extern unsigned long CIP_PRI_EN_CD_TX_UNSCH;				/* Ethernet CD TX Unscheduled			*/
 	extern unsigned long CIP_PRI_EN_CD_PASSIVE_WAIT;			/* Ethernet CD Encap Msg Passive Wait	*/
 	extern unsigned long CIP_PRI_EN_CD_OUTGOING;				/* Ethernet CD Encap Msg Outgoing		*/
 	extern unsigned long CIP_PRI_EN_CD_ENCAP_RECV;				/* Ethernet CD Encap Msg Receive		*/
 	extern unsigned long CIP_PRI_EN_CD_ENCAP_SEND;				/* Ethernet CD Encap Msg Send			*/
 	extern unsigned long CIP_PRI_EN_CD_UDP_RECV;				/* Ethernet CD Encap UDP Receive		*/
 	extern unsigned long CIP_PRI_EN_CD_UDP_SEND;				/* Ethernet CD Encap UDP Send			*/
 	extern unsigned long CIP_PRI_EN_CD_CLASS1_RECV;				/* Ethernet CD Class1 UDP Receive		*/
 	extern unsigned long CIP_PRI_EN_CD_CLASS1_SEND;		 		/* Ethernet CD Class1 RPI Send			*/
 	extern unsigned long CIP_PRI_MR;						 	/* Message Router						*/
 	extern unsigned long CIP_PRI_NV;							/* Non-Volatile Object					*/
 	extern unsigned long CIP_PRI_UM;						 	/* UCMM processing						*/
 	extern unsigned long CIP_PRI_ID;						 	/* Identity Object						*/
 	extern unsigned long CIP_PRI_CM;							/* Connection Manager					*/
 	extern unsigned long CIP_PRI_PT;						 	/* Port Object							*/
 	extern unsigned long CIP_PRI_EL;					 		/* Ethernet link						*/
	extern unsigned long CIP_PRI_TP;							/* TCP/IP Interface 					*/
	extern unsigned long CIP_PRI_EI;							/* Ethernet list identity				*/

	extern unsigned long GS_TOTAL_HEAP_SIZE;
	extern unsigned long GS_HEAP_MIN_BLK_SIZE;
	extern unsigned long GS_HEAP_MAX_BLK_SIZE;
	extern unsigned long GS_HEAP_MAX_CAPACITIES;
	extern unsigned long GS_HEAP_NUM_PARTITIONS;
	extern unsigned long GS_HEAP_NUM_BUCKETS;

	extern unsigned long GS_PARTITION_SIZES[ 10 ];
	extern unsigned long GS_PARTITION_CAPACITIES[ 10 ];
	extern unsigned long GS_PARTITION_THROTTLES[ 10 ];

