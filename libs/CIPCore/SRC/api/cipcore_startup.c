/****************************************************************************
** (C)	Copyright OMRON  Corporation 2001,2002-2007 : All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** CIP Interface Services Module.
*****************************************************************************
*/
#include <CiComm.h>

#ifdef CD_EN_OBJECTS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "eusvc.h"
#endif

#include <ab.h> 		/* basic services API public interfaces 		   */
#include <gs.h> 		/* General Services 							   */

#ifdef	SY_USE_SERVICE
#include "sy.h" 			/* Assembly Object public interfaces			   */
#endif

#ifdef	TN_USE_SERVICE
#include "tn.h" 			/* Tag name server Object public interfaces 	   */
#endif

#ifdef CD_SM_OBJECTS
#include "cn.h" 			/* ControlNet object public interfaces			   */
#include "sm.h" 			/* Smac driver internal definitions 			   */
#endif

#ifdef CD_EN_OBJECTS
#include "en.h" 			/* Ethernet CD public interfaces				   */
#ifndef EN_USE_CLASS_1
#include "er.h"				/* Ethernet real-time driver public interfaces	   */
#endif
#endif

#include "na_inf.h" 		/* CIP application private interface			   */

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini.h"
#include "FgwProfile.h"

int  InitialDataSet( void );
int  CallocMake( void );
void CallocFree( void );
void ConstTblSet( void );
int	 HeapDataEdit( char *, unsigned long * );

#define MAX_ITEM		30
#define DATA_MAX_LEN	33

/* for debug */
#define PRINT_EXECUTE	444	

/* --------------- CIPCore.ini-file Setting End ------------------- */


extern na_DataType na_s;
UINT16 na_RespCodeIndexMax;
extern na_RegAppServiceType na_RegAppServiceTbl[];
extern AppCallbackFunction gAppCallbacks[];
extern const ID	AppSrvRespEid[];

GS_MsgQueueType	gSrvObjectTaskQueue;
CIPAppHandle 	gNaAppHandle;

/* --------------- CIPCore.ini-file Setting ----------------------- */
GS_TaskSeedType 	na_TaskSeed[] =
{
	{ CIP_TID_NA_SRV,	(GS_TaskFuncType)NA_SrvObjectTask,	0,				CIP_STK_NA_SRV, "CIP_NA_SRV_TASK"	},
	{ CIP_TID_NA,		(GS_TaskFuncType)NA_Task,			0,				CIP_STK_NA, 	"CIP_NA_TASK"		},
/*	{ CIP_TID_NA_API,	(GS_TaskFuncType)NA_ApiTask,		0,				CIP_STK_NA_API, "CIP_NA_API_TASK"	},*/
	{ GS_TID_NULL,		NULL, 								0, 				0, 				""	}
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_EventSeedType	na_EventSeed[] =
{
	{ CIP_EID_CR_NA_START,				"CIP_CR_NA_START_Event" 				},
#if 0
	{ CIP_EID_CR_NAM_OPEN,				"CIP_CR_NAM_OPEN_Event" 				},
	{ CIP_EID_CR_NAM_CLOSE, 			"CIP_CR_NAM_CLOSE_Event"				},
	{ CIP_EID_CR_NAM_CHANGE_MAC,		"CIP_CR_NAM_CHANGE_MAC_Event"			},
	{ CIP_EID_CR_NAM_ADD_OBJECT,		"CIP_CR_NAM_ADD_OBJECT_Event"			},
	{ CIP_EID_CR_NAM_ADD_OBJECT2,		"CIP_CR_NAM_ADD_OBJECT2_Event"			},
	{ CIP_EID_CR_NAM_DEL_OBJECT,		"CIP_CR_NAM_DEL_OBJECT_Event"			},
	{ CIP_EID_CR_NAM_CLEAR_PARAM,		"CIP_CR_NAM_CLEAR_PARAM_Event"			},
	{ CIP_EID_CR_NAU_MESSAGE_SEND,		"CIP_CR_NAU_MESSAGE_SEND_Event" 		},
	{ CIP_EID_CR_NA1_START_SCAN,		"CIP_CR_NA1_START_SCAN_Event"			},
	{ CIP_EID_CR_NA1_STOP_SCAN, 		"CIP_CR_NA1_STOP_SCAN_Event"			},
	{ CIP_EID_CR_NA1_CLOSE_CONNECT, 	"CIP_CR_NA1_CLOSE_CONNECT_Event"		},
	{ CIP_EID_CR_NAC_GET_MODERATOR, 	"CIP_CR_NAC_GET_MODERATOR_Event"		},
	{ CIP_EID_CR_NAA_GET_ASSEMBLY_TABLE,"CIP_CR_NAA_GET_ASSEMBLY_TABLE_Event"	},
#endif
	{ CIP_EID_NA_QUEUE, 				"CIP_NA_QUEUE_Event"					},
	{ GS_EID_NULL,	""	}
};
const	GS_SemaphoreSeedType	na_SemaphoreSeed[] =
{
#if 0
	{ CIP_SID_CR_NAM_OPEN,				"CIP_CR_NAM_OPEN_Sem"						},
	{ CIP_SID_CR_NAM_CLOSE, 			"CIP_CR_NAM_CLOSE_Sem"						},
	{ CIP_SID_CR_NAM_CHANGE_MAC,		"CIP_CR_NAM_CHANGE_MAC_Sem" 				},
	{ CIP_SID_CR_NAM_ADD_OBJECT,		"CIP_CR_NAM_ADD_OBJECT_Sem" 				},
	{ CIP_SID_CR_NAM_ADD_OBJECT2,		"CIP_CR_NAM_ADD_OBJECT2_Sem"				},
	{ CIP_SID_CR_NAM_DEL_OBJECT,		"CIP_CR_NAM_DEL_OBJECT_Sem" 				},
	{ CIP_SID_CR_NAM_CLEAR_PARAM,		"CIP_CR_NAM_CLEAR_PARAM_Sem"				},
	{ CIP_SID_CR_NAU_MESSAGE_SEND,		"CIP_CR_NAU_MESSAGE_SEND_Sem"			},
	{ CIP_SID_CR_NA1_START_SCAN,		"CIP_CR_NA1_START_SCAN_Sem" 				},
	{ CIP_SID_CR_NA1_STOP_SCAN, 		"CIP_CR_NA1_STOP_SCAN_Sem"					},
	{ CIP_SID_CR_NA1_CLOSE_CONNECT, 	"CIP_CR_NA1_CLOSE_CONNECT_Sem"			},
	{ CIP_SID_CR_NAC_GET_MODERATOR, 	"CIP_CR_NAC_GET_MODERATOR_Sem"			},
	{ CIP_SID_CR_NAA_GET_ASSEMBLY_TABLE,"CIP_CR_NAA_GET_ASSEMBLY_TABLE_Sem"	},
#endif

#ifdef	ID_USE_GET_IDENTITY
	{ CIP_SID_IR_ST_DEVICE_STS_GET, 	"CIP_IR_ST_DEVICE_STS_GET_Sem"			},
#endif

	{ CIP_SID_IR_DV_CONFIG_CHECK,		"CIP_IR_DV_CONFIG_CHECK_Sem"				},
	{ GS_SID_NULL,	""	}
};

const GS_MsgBoxSeedType na_MsgBoxSeed[] =
{
	{ CIP_MID_NA,		"CIP_NA_Mbox"		},
	{ CIP_MID_NA_API,	"CIP_NA_API_Mbox"	},
	{ GS_MID_NULL,	""	}
};

const	BOOL8 AppSrvRespUse[ ASID_LAST_NUMBER ] =
{
	FALSE,							/* Reserved 								*/
	FALSE,							/* ASID_DV_RESET							*/
	TRUE,							/* ASID_DV_RESET_CHECK					*/
	FALSE,							/* ASID_DV_REVISION_1					*/
	FALSE,							/* ASID_DV_REVISION_2					*/
	FALSE,							/* ASID_DV_REVISION_3					*/
	FALSE,							/* ASID_DV_REVISION_4					*/
	FALSE,							/* ASID_DV_REVISION_5					*/
	TRUE,							/* ASID_DV_CONFIG_CHECK 				*/
	TRUE,							/* ASID_ME_OPEN 							*/
	TRUE,							/* ASID_ME_OPEN_COMPLETE				*/
	TRUE,							/* ASID_ME_CLOSE							*/
	TRUE,							/* ASID_ME_DATA_ACCESS					*/
	TRUE,							/* ASID_ME_SYNC_NUT 					*/
	TRUE,							/* ASID_MS_WRITE_DATA_ADDRESS			*/
	TRUE,							/* ASID_MS_READ_DATA_ADDRESS			*/
	TRUE,							/* ASID_MS_CLEAR_PARAMETER				*/
	TRUE,							/* ASID_MS_SUM_CHECK					*/
	TRUE,							/* ASID_MS_EXIST_CHECK					*/
	TRUE,							/* ASID_MS_START_PARAMETER				*/
	TRUE,							/* ASID_MS_START_WITH_RANGE 			*/
	TRUE,							/* ASID_MS_END_PARAMETER				*/
	TRUE,							/* ASID_MS_WRITE_DATA_BLOCK 			*/
	TRUE,							/* ASID_MS_READ_DATA_BLOCK				*/
	TRUE,							/* ASID_MS_ABORT							*/
	TRUE,							/* ASID_ST_DEVICE_STS_GET				*/
	FALSE,							/* ASID_ST_NV_PARAM_EXIST_STATUS		*/
	FALSE,							/* ASID_ST_NV_STORAGE_STATUS			*/
	FALSE,							/* ASID_ST_NV_UPDATE_STATUS 			*/
	FALSE,							/* ASID_ST_NV_ACCESS_STATUS 			*/
	FALSE,							/* ASID_ST_NV_PARAM_ERROR				*/
	FALSE,							/* ASID_ST_CM_START_SCAN				*/
	FALSE,							/* ASID_ST_CM_STOP_SCAN 				*/
	FALSE,							/* ASID_ST_CM_ORG_ERR_OPEN				*/
	FALSE,							/* ASID_ST_CM_ORG_TMO_OPEN				*/
	FALSE,							/* ASID_ST_CM_ORG_REGIST_TBL			*/
	FALSE,							/* ASID_ST_CM_ORG_OPEN					*/
	FALSE,							/* ASID_ST_CM_ORG_CLOSE 				*/
	FALSE,							/* ASID_ST_CM_ORG_TIMEOUT				*/
	FALSE,							/* ASID_ST_CM_TRG_OPEN					*/
	FALSE,							/* ASID_ST_CM_TRG_CLOSE 				*/
	FALSE,							/* ASID_ST_CM_TRG_TIMEOUT				*/
	FALSE,							/* ASID_ST_CM_GEN_OPEN					*/
	FALSE,							/* ASID_ST_CM_GEN_CLOSE 				*/
	FALSE,							/* ASID_ST_CM_GEN_TIMEOUT				*/
	FALSE,							/* ASID_ST_CM_GEN_REGIST_TBL			*/
	FALSE,							/* ASID_ST_PT_ONLINE_STATUS 			*/
	FALSE,							/* ASID_ST_PT_OFFLINE_STATUS			*/
	FALSE,							/* ASID_ST_PT_DUPLICATE_MACID_STATUS	*/
	FALSE,							/* ASID_ST_PT_CONFIG_ERR_STATUS 		*/
	FALSE,							/* ASID_ST_PT_CONTROLLER_FAULT_STATUS	*/
	FALSE,							/* ASID_ST_PT_KEEPER_STATUS 			*/
	TRUE,							/* ASID_UM_HANDLE_CHECK 				*/
	FALSE,							/* ASID_UM_ID_INDICATE					*/
	TRUE,							/* ASID_UM_ACCESS_CHECK 				*/
	FALSE,							/* ASID_UM_ACCESS_LOCK					*/
	FALSE,							/* ASID_UM_ACCESS_RELEASE				*/
	FALSE,							/* ASID_UM_NV_LOCK						*/
	FALSE							/* ASID_UM_NV_RELEASE					*/
};

na_RespCodeIndexType na_RespCodeIndexTbl[ ASID_LAST_NUMBER ];

/* --------------- CIPCore.ini-file Setting ----------------------- */
typedef struct GetStrType
{
	char	*prevSection;		/* Section		*/
	char	*entry;				/* Entry 		*/
	char	*defaultStr;		/* Default 		*/
	char	*Filename;			/* File Name 	*/
} GetStrType;

const GetStrType GetStr[ ] =
{
	{ "CIPResources" ,	   "CIPClass1Connections" , 	"0" ,		 "CIPCore.ini" },
	{ "CIPResources" ,	   "CIPClass3Connections" , 	"12",		 "CIPCore.ini" },
	{ "CIPResources" ,	   "CIPUCMMServerResources" ,	"4" ,		 "CIPCore.ini" },
	{ "CIPResources" ,	   "CIPUCMMClientResources" ,	"16" ,		 "CIPCore.ini" },

	{ "Identity"  , 	   "VendorID" , 					"47",		 "CIPCore.ini" },
   	{ "Identity"  , 	   "DeviceType" ,				"0" ,		 "CIPCore.ini" },
	{ "Identity"  , 	   "ProductCode" ,				"0" ,		 "CIPCore.ini" },
	{ "Identity"  , 	   "MajorRevision" ,			"0" ,		 "CIPCore.ini" },
	{ "Identity"  , 	   "MinorRevision" ,			"0" ,		 "CIPCore.ini" },
	{ "Identity"  , 	   "SerialNumber",				"0" ,		 "CIPCore.ini" },
	{ "Identity"  , 	   "ProductName" ,				"" ,		 "CIPCore.ini" },
	{ "Identity"  , 	   "ResetEnable" ,				"0" ,		 "CIPCore.ini" },


	{ "MessageRouter" ,    "CIPUserObjects" ,			"20" ,		 "CIPCore.ini" },
	{ "Ethernet" ,		   "TCPServerConnections" , 	"4",		 "CIPCore.ini" },
	{ "Ethernet" ,		   "TCPClientConnections" , 	"16",		 "CIPCore.ini" },

	{ "Priority"  , 	   "CriticalSectionLevel" ,    "128",		 "CIPCore.ini" },
	{ "Priority"  , 	   "TimerLevel" ,			   "128",		 "CIPCore.ini" },
	{ "Priority"  , 	   "DriverLevel" ,			   "128",		 "CIPCore.ini" },
	{ "Priority"  , 	   "ApplicationLevel" , 	   "128",		 "CIPCore.ini" },
	{ "Priority"  , 	   "CIPObjectLevel" ,		   "128",		 "CIPCore.ini" },

	{ "HeapSize"  , 	   "GsTotalHeapSize" ,		   "139264",	 "CIPCore.ini" },
	{ "HeapSize"  , 	   "GsHeapMinBlkSize" , 	   "16",		 "CIPCore.ini" },
	{ "HeapSize"  , 	   "GsHeapMaxBlkSize" , 	   "2032",		 "CIPCore.ini" },
	{ "HeapSize"  , 	   "GsHeapMaxCapacities" ,	   "256",		 "CIPCore.ini" },
	{ "HeapSize"  , 	   "GsHeapNumPartitions" ,	   "5", 		 "CIPCore.ini" },

	{ "HeapSize"  , 	   "GsPartitionSize" ,		   "32,64,128,576,2032",  "CIPCore.ini" },
	{ "HeapSize"  , 	   "GsPartitionCapacities" ,   "256,128,128,128,16",  "CIPCore.ini" },
	{ "HeapSize"  , 	   "GsPartitionThrottles" ,    "1,1,1,1,1", 		  "CIPCore.ini" },

	{ "END"  , "" ,   ""   ,  ""  }
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

/***************************************************************************************************/
/***************************************************************************************************/
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
void NA_Panic( UINT32 lModuleCode, UINT32 lErrCode )
{
	GS_TaskType Tid = 0;

	if( na_s.pFuncPanic != NULL )
	{
		/* get_tid( (ID *)&Tid ); */
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
		*( (UINT32 *)GS_EM_WRITE_ADDRESS ) = 0xffffffff;
#endif
#endif
		( na_s.pFuncPanic )( (UINT32)Tid, NA_CIPCORE_PANIC_CODE, lModuleCode, lErrCode, 0 );
	}

#ifdef BUILD_DEB
	printf("Tid = %d, Code = %x, lModuleCode = %x, lErrCode = %x\n", (UINT32)Tid, NA_CIPCORE_PANIC_CODE, lModuleCode, lErrCode );
	exit(0);
#endif
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
void NA_Init( AB_ParamType nParam )
{
	UINT16	i;
	static	char name[ ASID_LAST_NUMBER ][ 32 ];

	CIPApp_cipcoreVersion  requestVersion = { CIPCORE_MAJOR_REVISION, CIPCORE_MINOR_REVISION };

	switch( nParam )
	{
	case AB_CREATE_RESOURCE:
		/*-----Create the task.------*/
		for( i = 0 ; na_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
		{
			GS_CreateTask( &na_TaskSeed[ i ] );
			AB_Wdt();
		}

		/*-----Create the event.-----*/
		for( i = 0 ; na_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
		{
			GS_CreateEvent( na_EventSeed[ i ].xEid, na_EventSeed[ i ].pName );
			AB_Wdt();
		}
		for( i = 0 ; i < ( UINT16 )ASID_LAST_NUMBER ; i++ )
		{
			if( AppSrvRespEid[ i ] != 0 )
			{
				sprintf(name[ i ], "CIP_NA_RESP_Event_%d", i);
				GS_CreateEvent( AppSrvRespEid[ i ], name[ i ] );
				AB_Wdt();
			}
		}

		/*-----Create the semaphore.-----*/
		for( i = 0 ; na_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
		{
			GS_CreateSemaphore( na_SemaphoreSeed[ i ].xSid, na_SemaphoreSeed[ i ].pName );
			AB_Wdt();
		}

		/*-----Create the message box.-----*/
		for( i = 0 ; na_MsgBoxSeed[ i ].xMid != GS_MID_NULL ; i++ )
		{
			GS_CreateMsgBox( na_MsgBoxSeed[ i ].xMid, na_MsgBoxSeed[ i ].pName );
			AB_Wdt();
		}
		break;

	case AB_INIT_RESOURCE:
		for( i = 0 ; i < ( UINT16 )ASID_LAST_NUMBER ; i++ )
		{
			na_RegAppServiceTbl[ i ].iDtskid	= 0;
			na_RegAppServiceTbl[ i ].pFunc		= NULL;
			gAppCallbacks[ i ] = NULL;
		}
		na_RespCodeIndexMax = 0;

		GS_ClearEvent( CIP_EID_CR_NA_START );

		gSrvObjectTaskQueue = GS_NewTskMsg( CIP_TID_NA_SRV, CIP_EID_NA_QUEUE );

		gNaAppHandle = CIPApp_new_impl( "NA_TASK", &requestVersion, FALSE );
		if( ( gNaAppHandle < 0 ) || ( gNaAppHandle >= CIPAPP_MAX_APP_HANDLE_NUM ) )
		{
			mFgwError_pushPoint();
			CHECKPOINT;
			printf("!! CIPApp_new() error !!\n");
		}else{
			printf("!! CIPApp_new(): %d !!\n", gNaAppHandle );
		}
		break;

	case AB_START_TASK:
		for( i = 0 ; na_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
		{
			GS_StartTask( &na_TaskSeed[ i ], NULL );
			AB_Wdt();
		}
		break;
	}	/*switch*/
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
NaStatusType	NAS_CreateResource( WDTFunction pFuncWdt )
{

	/* --------------- CIPCore.ini-file Setting ----------------------- */
	if( InitialDataSet() == -1 )	/* ini file read  & data setting */
   		return( FAILURE );				/* File read Error -> return */

   	if( CallocMake() == -1 )
   		return( FAILURE );				/* Alloc Error -> return */

	ConstTblSet();					/* const Table initial value set */
	/* --------------- CIPCore.ini-file Setting End ------------------- */

	NA_pFuncWdt = pFuncWdt;

	AB_Init( AB_CREATE_RESOURCE, pFuncWdt );
	AB_Start( AB_CREATE_RESOURCE, pFuncWdt );

	return( NA_SUCCESS );
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
NaStatusType	NAS_Init( FuncPanicType pFuncPanic )
{
/*#ifdef CD_PC_OBJECTS*/
	CD_OnlineTrrblType		*pOnlineTrrbl;
/*#endif*/
	NA_StartCompTrrblType	*pNaStartCompTrrbl;

	na_s.pFuncPanic = pFuncPanic;

	AB_Init( AB_INIT_RESOURCE, NULL );
	AB_Init( AB_START_TASK, NULL );
	na_s.iStartComp 		= 0;
	na_s.iStartCompWaitBit	= 0;
	na_s.pClearParamMsg 		= NULL;
	na_s.pClearParamTrrbl	= NULL;

#ifdef CD_PC_OBJECTS
	na_s.iStartCompWaitBit	|= NA_IWAIT_BIT_PC;

	pOnlineTrrbl = GS_NewTrrbl( CD_OnlineTrrblType );
	pOnlineTrrbl->eRequest		= TREQ_GO_ONLINE;
	pOnlineTrrbl->bPort 		= CD_PC21BUS_PORT;
	pOnlineTrrbl->xUserHandle	= (void *)NULL;
	pOnlineTrrbl->xReturnQueue	= GS_NO_QUEUE;
	GS_PutMsgQueue( CD_p[ CD_PC21BUS_PORT ].xConfigQid, pOnlineTrrbl );
#endif

	/*-----Ethernet go online at Core initialize(debug)-----*/
	/*na_s.iStartCompWaitBit	|= NA_IWAIT_BIT_PC;*/

	pOnlineTrrbl = GS_NewTrrbl( CD_OnlineTrrblType );
	pOnlineTrrbl->eRequest		= TREQ_GO_ONLINE;
	pOnlineTrrbl->bPort 		= CD_ETHERNET_PORT;
	pOnlineTrrbl->xUserHandle	= (void *)NULL;
	pOnlineTrrbl->xReturnQueue	= GS_NO_QUEUE;
	GS_PutMsgQueue( CD_p[ CD_ETHERNET_PORT ].xConfigQid, pOnlineTrrbl );


	if( !na_s.iStartCompWaitBit )
	{
		pNaStartCompTrrbl = GS_NewTrrbl( NA_StartCompTrrblType );
		pNaStartCompTrrbl->eRequest = TREQ_NA_START_COMPLETE;
		pNaStartCompTrrbl->iFlag	= 0;
		GS_PutMsgQueue( gSrvObjectTaskQueue, pNaStartCompTrrbl );
	}
	GS_WaitEvent( CIP_EID_CR_NA_START );

	return( NA_SUCCESS );
}
/*---------------------------------------------------------------------------*/
NaStatusType NAS_RegAppService(
	AppSidType nSid,
	UINT16 iDtskid,
	UINT16 iDmbxid,
	UINT16 iSrvcode,
	pFuncNaClientType pFunc
	)
{
	na_RegAppServiceType* pReg;

	if( nSid >= ASID_LAST_NUMBER )
	{
		return NA_INVALID_SID;
	}
	if( na_RespCodeIndexMax > ASID_LAST_NUMBER )
	{
		return NA_APP_SERVER_OVERFLOW;
	}
	pReg = &na_RegAppServiceTbl[ nSid ];
	pReg->iDtskid	= iDtskid;
	pReg->iDmbxid	= iDmbxid;
	pReg->iSrvcode	= iSrvcode;
	pReg->pFunc 	= pFunc;

	if( AppSrvRespUse[ nSid ] )
	{
		na_RespCodeIndexTbl[ na_RespCodeIndexMax ].iSrvcode = iSrvcode;
		na_RespCodeIndexTbl[ na_RespCodeIndexMax ].nSid 	= nSid;
		na_RespCodeIndexMax++;
		if( AppSrvRespEid[ nSid ] != 0 )
		{
			GS_ClearEvent( AppSrvRespEid[ nSid ] );
		}
	}
#ifdef CD_PC_OBJECTS
	if( nSid == ASID_ST_PT_ONLINE_STATUS )
	{
		NA_PtOnlineIndiNonWait( CD_PC21BUS_PORT );
	}
#endif
	return NA_SUCCESS;
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
NaStatusType	NAS_Start( void )
{
#ifdef	TN_USE_SERVICE
#ifdef	TN_USE_CF
	GS_TrrblType	*pTrrbl;
#endif
#endif

	na_s.iStartCompWaitBit	= NA_IWAIT_BIT_ID;

#ifdef	TN_USE_SERVICE
	na_s.iStartCompWaitBit	|= NA_IWAIT_BIT_TN;
#endif

#ifdef	SY_USE_SERVICE
	na_s.iStartCompWaitBit	|= NA_IWAIT_BIT_SY;
#endif

#ifdef	CC_USE_SERVICE
	na_s.iStartCompWaitBit	|= NA_IWAIT_BIT_CC;
#endif

#ifdef CD_SM_OBJECTS
	na_s.iStartCompWaitBit	|= NA_IWAIT_BIT_KP;
#endif

	AB_Start( AB_INIT_RESOURCE, NULL );
	AB_Start( AB_START_TASK, NULL );
	GS_WaitEvent( CIP_EID_CR_NA_START );

#ifdef	TN_USE_SERVICE
#ifdef	TN_USE_CF
	pTrrbl = GS_NewTrrbl( GS_TrrblType );
	pTrrbl->eRequest		= TREQ_TN_PARAM_BACKUP;
	pTrrbl->xReturnQueue	= GS_NO_QUEUE;
	GS_PutMsgQueue( TN_xQid, pTrrbl );
#endif
#endif

	return NA_SUCCESS;
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
NaStatusType NAS_Stop( void )
{
	return NA_SUCCESS;
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
NaStatusType NAS_TimerTick( void )
{
#ifdef	GS_USE_APP_TIMER_TRIGGER
	GS_SetEvent( CIP_EID_GS_TIMER );
#endif
	return( NA_SUCCESS );
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
NaStatusType	NAS_TimerTickISR( void )
{
#ifdef	GS_USE_APP_TIMER_TRIGGER
	GS_SetEventIsr( CIP_EID_GS_TIMER );
#endif
	return( NA_SUCCESS );
}
/*---------------------------------------------------------------------------
**---------------------------------------------------------------------------
*/
NaStatusType NAS_GetNumConnections( UINT16 *piConnect, UINT16 *piUnconnect )
{
	*piConnect		= CD_NUM_CONNECTIONS;
	*piUnconnect	= UM_UCMM_MAX_CLIENT_TRANS_RECS + UM_UCMM_MAX_SERVER_TRANS_RECS;
	return( NA_SUCCESS );
}

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*---------------------------------------------------------------------------
**			ini-profile Read & initial Data setting
**-------------------------------------------------------------------------*/
int InitialDataSet( void )
{
	char	stringValue[MAX_PATH];
	char	read_data[ MAX_ITEM ][ DATA_MAX_LEN ];
	char	tPrintWork[ 24 ];
	int		i;

#if PRINT_EXECUTE
	   printf( "  Profile (CIPCore.ini) Read Data\n" );
#endif

 	for( i = 0; i < MAX_ITEM; i++ )
	{
		if( strcmp( GetStr[ i ].prevSection, "END" ) == 0 )
			break;

		/* ----- Profile read ---------------------- */
		FgwProfile_getString(
						GetStr[ i ].prevSection,
						GetStr[ i ].entry,
						GetStr[ i ].defaultStr,
						stringValue,
						sizeof(stringValue),
						GetStr[ i ].Filename
						);

		strcpy( read_data[ i ], stringValue );

#if PRINT_EXECUTE
	   memset( tPrintWork, 0x20, sizeof( tPrintWork ));
	   tPrintWork[ sizeof( tPrintWork ) - 1 ] = 0x00;
	   strncpy( tPrintWork, GetStr[ i ].entry, strlen( GetStr[ i ].entry ));
	   printf( "    %s = %s\n", tPrintWork, read_data[ i ] );
#endif
	}

	/* --------- read data setting ------------------ */
	CIP_CLASS_1_CONNECTIONS =	   atoi( read_data[ 0 ] );
	CIP_CLASS_3_CONNECTIONS =	   atoi( read_data[ 1 ] );
	CIP_UCMM_SERVER_RESOURCES =    atoi( read_data[ 2 ] );
	CIP_UCMM_CLIENT_RESOURCES =    atoi( read_data[ 3 ] );
	ID_DEF_VENDOR = 			   atoi( read_data[ 4 ] );
	ID_DEF_PRODUCT_TYPE =		   atoi( read_data[ 5 ] );
	ID_DEF_PRODUCT_CODE =		   atoi( read_data[ 6 ] );
	ID_DEF_MAJOR_REVISION = 	   atoi( read_data[ 7 ] );
	ID_DEF_MINOR_REVISION = 	   atoi( read_data[ 8 ] );
	ID_DEF_SERIAL_NUMBER =		   atoi( read_data[ 9 ] );
	strncpy( ID_DEF_PRODUCT_NAME,		 read_data[ 10 ], ( sizeof( ID_DEF_PRODUCT_NAME ) - 1 ) );
	RESET_ENABLE =				   atoi( read_data[ 11 ] );
	MR_USER_OBJECTS =			   atoi( read_data[ 12 ] );
	EN_MAX_INCOMING_CONNECTIONS =  atoi( read_data[ 13 ] );
	EN_MAX_OUTGOING_CONNECTIONS =  atoi( read_data[ 14 ] );

	PRI_BASE_C0 =				   atoi( read_data[ 15 ] );
	PRI_BASE_C1 =				   atoi( read_data[ 16 ] );
	PRI_BASE_C2 =				   atoi( read_data[ 17 ] );
	PRI_BASE_C3 =				   atoi( read_data[ 18 ] );
	PRI_BASE_C4 =				   atoi( read_data[ 19 ] );

	GS_TOTAL_HEAP_SIZE =		   atoi( read_data[ 20 ] );
	GS_HEAP_MIN_BLK_SIZE =		   atoi( read_data[ 21 ] );
	GS_HEAP_MAX_BLK_SIZE =		   atoi( read_data[ 22 ] );
	GS_HEAP_MAX_CAPACITIES =	   atoi( read_data[ 23 ] );
	GS_HEAP_NUM_PARTITIONS =	   atoi( read_data[ 24 ] );

	if( HeapDataEdit( read_data[ 25 ], GS_PARTITION_SIZES ) == -1 )
		return( -1 );
	if( HeapDataEdit( read_data[ 26 ], GS_PARTITION_CAPACITIES ) == -1 )
		return( -1 );
	if( HeapDataEdit( read_data[ 27 ], GS_PARTITION_THROTTLES ) == -1 )
		return( -1 );

 	/* --------- define Parameter setting ------------------------- */
	CIP_TOTAL_CONNECTIONS =    CIP_CLASS_1_CONNECTIONS	 + CIP_CLASS_3_CONNECTIONS;
	CIP_UCMM_TOTAL_RESOURCES = CIP_UCMM_SERVER_RESOURCES +	CIP_UCMM_CLIENT_RESOURCES;

	ID_DEF_PRODUCT_NAME_LEN = strlen( ID_DEF_PRODUCT_NAME );

	CM_CLASS_1_CONNECTIONS =	   CIP_CLASS_1_CONNECTIONS;
	CM_CLASS_3_CONNECTIONS =	   CIP_CLASS_3_CONNECTIONS;
	CM_MAX_CONNECTIONS =		   CM_CLASS_1_CONNECTIONS + CM_CLASS_3_CONNECTIONS;
	CM_MAX_UCMM_SERVER_RESOURCES = CIP_UCMM_SERVER_RESOURCES;
	CM_MAX_UCMM_CLIENT_RESOURCES = CIP_UCMM_CLIENT_RESOURCES;

	CD_NUM_CLASS_1 =	  CIP_CLASS_1_CONNECTIONS;
	CD_NUM_CLASS_3 =	  CIP_CLASS_3_CONNECTIONS;
  	CD_NUM_CONNECTIONS =  (( CD_NUM_CLASS_1 << 1 ) + CD_NUM_CLASS_3 );
 	CD_EN_GEN_TAG_MAX =   CD_NUM_CONNECTIONS;

 	EN_MAX_TCP_SOCKETS =  EN_MAX_INCOMING_CONNECTIONS + EN_MAX_OUTGOING_CONNECTIONS;
	UM_UCMM_MAX_CLIENT_TRANS_RECS = CIP_UCMM_CLIENT_RESOURCES;
	UM_UCMM_MAX_SERVER_TRANS_RECS = CIP_UCMM_SERVER_RESOURCES;
	UM_UCMM_MAX_TRANS_RECS =		CIP_UCMM_CLIENT_RESOURCES + CIP_UCMM_SERVER_RESOURCES;

	UM_LC_TRANS_REC_MASK = UM_UCMM_MAX_CLIENT_TRANS_RECS - 1;		/* UCMM transaction rec num mask   */
	UM_LC_SEQ_NO_INCR	 = UM_UCMM_MAX_CLIENT_TRANS_RECS;			/* UCMM sequence num incr value    */

#ifdef CD_EN_OBJECTS
	CIP_TID_EN_CD_ENCAP_SEND =		CIP_TID_EN_CD_ENCAP_RECV + EN_MAX_TCP_SOCKETS;
	CIP_NUM_OF_TID =				CIP_TID_EN_CD_ENCAP_SEND + EN_MAX_TCP_SOCKETS + 1;
#else
	CIP_NUM_OF_TID = 255;
#endif

	CD_LAST_C1C_TRANSPORT = 	CD_NUM_CLASS_1;
	CD_FIRST_C1P_TRANSPORT =	CD_LAST_C1C_TRANSPORT  + 1;
	CD_LAST_C1P_TRANSPORT =		CD_FIRST_C1P_TRANSPORT + CD_NUM_CLASS_1 - 1;
	CD_FIRST_C3_TRANSPORT =		CD_LAST_C1P_TRANSPORT  + 1;
	CD_LAST_C3_TRANSPORT =		CD_FIRST_C3_TRANSPORT  + CD_NUM_CLASS_3 - 1;
	CD_LAST_TRANSPORTS =		CD_LAST_C3_TRANSPORT;

	PKTBUF_TBL_MAX =  ( EN_MAX_TCP_SOCKETS << 2 );

	MG_EXPSERVER_MSG_RESOURCES = ( EN_MAX_INCOMING_CONNECTIONS << 2 );

	MR_MAX_OBJECTS = MR_USER_OBJECTS + MR_CORE_OBJECTS;

#ifdef CD_EN_OBJECTS
	CIP_MID_EN_CD_ENCAP_SEND = 	CIP_MID_EN_CD_ENCAP_RECV	+ EN_MAX_TCP_SOCKETS;
	CIP_MID_EN_CD_ENCAP_TEMP = 	CIP_MID_EN_CD_ENCAP_SEND	+ EN_MAX_TCP_SOCKETS;
	CIP_MID_EN_CD_ENCAP_START = CIP_MID_EN_CD_ENCAP_TEMP	+ EN_MAX_TCP_SOCKETS;
	CIP_NUM_OF_MID =			CIP_MID_EN_CD_ENCAP_START	+ EN_MAX_TCP_SOCKETS + 1;
	CIP_NUM_OF_EID = 			CIP_EID_EN_CD_ENCAP_RELEASE + EN_MAX_TCP_SOCKETS + 1;
#else
	CIP_NUM_OF_MID = 255;
	CIP_NUM_OF_EID = 255;
#endif

 	CIP_PRI_GS_TIMER			=	PRI_BASE_C1; 		/* Timer service						*/
 	CIP_PRI_NA_SRV				=	PRI_BASE_C3; 		/* Core server interface service		*/
 	CIP_PRI_NA					=	PRI_BASE_C3; 		/* Core application interface service	*/
 	CIP_PRI_NA_API				=	PRI_BASE_C3; 		/* Core API service 					*/
 	CIP_PRI_EN_CD_CONFIG		=	PRI_BASE_C2; 		/* Ethernet CD Configuration			*/
 	CIP_PRI_EN_CD_TX_UNSCH		=	PRI_BASE_C2; 		/* Ethernet CD TX Unscheduled			*/
 	CIP_PRI_EN_CD_PASSIVE_WAIT	=	PRI_BASE_C2; 		/* Ethernet CD Encap Msg Passive Wait	*/
 	CIP_PRI_EN_CD_OUTGOING		=	PRI_BASE_C2; 		/* Ethernet CD Encap Msg Outgoing		*/
 	CIP_PRI_EN_CD_ENCAP_RECV	=	PRI_BASE_C2; 		/* Ethernet CD Encap Msg Receive		*/
 	CIP_PRI_EN_CD_ENCAP_SEND	=	PRI_BASE_C2; 		/* Ethernet CD Encap Msg Send			*/
 	CIP_PRI_EN_CD_UDP_RECV		=	PRI_BASE_C2; 		/* Ethernet CD Encap UDP Receive		*/
 	CIP_PRI_EN_CD_UDP_SEND		=	PRI_BASE_C2; 		/* Ethernet CD Encap UDP Send			*/
 	CIP_PRI_EN_CD_CLASS1_RECV	=	PRI_BASE_C0; 		/* Ethernet CD Class1 UDP Receive		*/
 	CIP_PRI_EN_CD_CLASS1_SEND	=	PRI_BASE_C0; 		/* Ethernet CD Class1 RPI Send			*/
 	CIP_PRI_MR					=	PRI_BASE_C3; 		/* Message Router						*/
 	CIP_PRI_NV					=	PRI_BASE_C3; 		/* Non-Volatile Object					*/
 	CIP_PRI_UM					=	PRI_BASE_C4; 		/* UCMM processing						*/
 	CIP_PRI_ID					=	PRI_BASE_C4; 		/* Identity Object						*/
 	CIP_PRI_CM					=	PRI_BASE_C4; 		/* Connection Manager					*/
 	CIP_PRI_PT					=	PRI_BASE_C4; 		/* Port Object							*/
 	CIP_PRI_EL					=	PRI_BASE_C4; 		/* Ethernet link						*/
	CIP_PRI_EI					=	PRI_BASE_C2; 		/* Ethernet list identity				*/
	CIP_PRI_TP					=	PRI_BASE_C4; 		/* TCP/IP Interface 					*/

	GS_HEAP_NUM_BUCKETS = GS_HEAP_MAX_BLK_SIZE / GS_HEAP_MIN_BLK_SIZE;

	return( 0 );
}

/*---------------------------------------------------------------- */

int	HeapDataEdit( char *InData, unsigned long *OutData )
{
	int		i;
	int		j;
	int		cnt;
	char 	cData[ 10 ];

	for( i = 0, j = 0, cnt = 0; i < ( strlen(InData) + 1 ); i++ )
	{
		if(( InData[ i ] == ',' ) || ( InData[ i ] == 0x00 ))
		{
			cData[ j ] = 0;
			OutData[ cnt++ ] = atoi( cData );
			j = 0;
		}
		else
			cData[ j++ ] = InData[ i ];
	}
	if( cnt != GS_HEAP_NUM_PARTITIONS )
	{
		printf( "CIPCore.ini [GsHeapNumPartitions] Value Error \n" );
		CHECKPOINT;
		return( -1 );
	}
	return( 0 );
}

/*---------------------------------------------------------------------------
**		Memmory Allocate
**
**		Attention:
**		CALLOC/CALLOC_W : When calloc fails, return is done in the macro.
**
**-------------------------------------------------------------------------*/
int CallocMake( void )
{
/*	----------------  CM.TARGT.c  ---------------------------- */
  	CALLOC( cm_ConnectionRec, CM_ConnectionRecordType, CM_MAX_CONNECTIONS );
  	CALLOC( cm_CloseReqRec, cm_CloseReqRecType, CM_MAX_CONNECTIONS );
#ifdef	CD_GN_OBJECTS
  	CALLOC( cm_ForwardReqRec, cm_ForwardReqRecType, ( CM_MAX_CONNECTIONS + CM_MAX_UCMM_SRVER_RESOURCES ) );
  	CALLOC( cm_BridgeTidRec, CM_BridgeTidRecType, CM_MAX_UCMM_CLIENT_RESOURCES );
  	CALLOC_W( cm_FoPacketRec, UINT16, CM_MAX_CONNECTIONS, ( CD_MAX_UNSCHEDULED_DATA_SIZE >> 1) );
  	CALLOC_W( cm_FcPacketRec, UINT16, CM_MAX_CONNECTIONS, ( CD_MAX_UNSCHEDULED_DATA_SIZE >> 1) );
  	CALLOC_W( cm_FoReplyPacketRec, UINT16, CM_MAX_CONNECTIONS, ( CD_MAX_UNSCHEDULED_DATA_SIZE >> 1) );
#endif

#ifdef	CM_USE_IO_BRIDGE
  	CALLOC( cm_AppIfRecord, cm_AppIfRecordType, CM_Class_1_Connections );
#endif

 /*  ----------------  en_cd.c	------------------------------- */
 	CALLOC( en_s.asGenTags, en_TagEntryType, (CD_EN_GEN_TAG_MAX + 1) );
	CALLOC( en_TCPRecvTask, GS_TaskSeedType, EN_MAX_TCP_SOCKETS );
	CALLOC( en_TCPSendTask, GS_TaskSeedType, EN_MAX_TCP_SOCKETS );
	CALLOC( en_EncapTaskInfo, en_EncapTaskInfoType, EN_MAX_TCP_SOCKETS );
#ifdef EN_USE_CLASS_1
 	CALLOC( en_SchTxListRecs, en_SchTxListEntryType, CD_NUM_CLASS_1 );
#endif
 	CALLOC_W( recv_task_name,  char, EN_MAX_TCP_SOCKETS, 32 );
 	CALLOC_W( send_task_name,  char, EN_MAX_TCP_SOCKETS, 32 );
 	CALLOC_W( event_name,	   char, EN_MAX_TCP_SOCKETS, 32 );
 	CALLOC_W( recv_mbox_name,  char, EN_MAX_TCP_SOCKETS, 32 );
 	CALLOC_W( send_mbox_name,  char, EN_MAX_TCP_SOCKETS, 32 );
 	CALLOC_W( tmp_mbox_name,   char, EN_MAX_TCP_SOCKETS, 32 );
 	CALLOC_W( start_mbox_name, char, EN_MAX_TCP_SOCKETS, 32 );

 /*  ----------------  en_encap.c  ----------------------------- */
	CALLOC( sIncHostList, ECE, EN_MAX_INCOMING_CONNECTIONS );
	CALLOC( sOutHostList, ECE, EN_MAX_OUTGOING_CONNECTIONS );
	CALLOC( sPktbufTable,  PKTBUF, PKTBUF_TBL_MAX );
	CALLOC_W( SendFrameBuffer, UINT8, EN_MAX_TCP_SOCKETS, TX_MAXFRAMELEN );

 /*  ----------------  CD_UTIL.c  ------------------------------ */
	CALLOC( CD_s.sTransRecInfo, CD_TransRecInfoType, CD_LAST_TRANSPORTS );
	CALLOC( TransportRecBuff, CD_TransRecBuffType, CD_NUM_CONNECTIONS );
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
	CALLOC( cd_RecIdsQueueHead, LQ_QueueHeadNodeType, CD_NUM_CONNECTIONS );
	CALLOC( CD_RecordIds, CD_RecordIdsType, CD_NUM_CLASS_1 );
#endif

 /*  ----------------  UM_SERVR.c  ------------------------------ */
	CALLOC( um_ServerTransRecBuffer, um_ServerTransRecType, UM_UCMM_MAX_SERVER_TRANS_RECS );
	CALLOC( um_ClientTransRecBuffer, um_ClientTransRecType, UM_UCMM_MAX_CLIENT_TRANS_RECS );

 /*  ----------------  UM_CLIEN.c  ------------------------------ */

	CALLOC( um_ClientDiscardSockRec, um_ClientDiscardSockRecType, UM_UCMM_MAX_CLIENT_TRANS_RECS );
	if(( um_apsClientTransRecPtrs = ( um_TransRecType** )calloc( UM_UCMM_MAX_CLIENT_TRANS_RECS, sizeof( um_TransRecType* ))) == NULL )
	{
	 	printf( "Memmory Alloc Error (um_apsClientTransRecPtrs)\n" );
	 	CHECKPOINT;
	 	return( -1 );
	}

 /*  ----------------  MG_UTIL.c  ------------------------------- */
	CALLOC( mg_RegObjRecs, mg_RegObjRecType, MR_USER_OBJECTS );
	CALLOC(	mg_C3ExpMsgRecordList, MG_C3ExpMsgRecordListType, CIP_CLASS_3_CONNECTIONS );
	CALLOC( mg_ExpMsgServerTbl, mg_ExpMsgServerTblType, MG_EXPSERVER_MSG_RESOURCES );

 /*  ----------------  MR_ROUTR.c  ------------------------------ */
	CALLOC( mr_s.asRoutingTable, mr_RoutingTableEntryType, MR_MAX_OBJECTS );

 /*  ----------------  os_os9.c  -------------------------------- */

	CALLOC(  _ThreadSeed, 	_OS_ThreadSeedType,  CIP_NUM_OF_TID );
	CALLOC(  _EventSeed,  	_OS_EventSeedType,	 CIP_NUM_OF_EID );
	CALLOC(  _MsgBoxSeed,	_OS_MsgBoxSeedType,  CIP_NUM_OF_MID );

 /*  ----------------  GS_HEAP.c  -------------------------------- */

	CALLOC( abGsHeapArea, UINT8, GS_TOTAL_HEAP_SIZE );

 /*  ----------------  GS_UTIL.c  -------------------------------- */
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	CALLOC_W( gs_HeapMallocLog, gs_HeapMallocLogType, GS_HEAP_NUM_PARTITIONS, GS_HEAP_MAX_CAPACITIES );
#endif
#endif

#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
	if(( gs_paiHeapPopulation = ( UINT16** )calloc( GS_HEAP_NUM_PARTITIONS, sizeof( UINT16* ))) == NULL )
	{
	 	printf( "Memmory Alloc Error (gs_paiHeapPopulation)\n" );
	 	CHECKPOINT;
	 	return( -1 );
	}
#endif
#endif

	CALLOC( gs_sHeap.aiHeapPartitionSize,	  UINT16, GS_HEAP_NUM_PARTITIONS );
	CALLOC( gs_sHeap.aiHeapPartitionCapacity, UINT16, GS_HEAP_NUM_PARTITIONS );
	CALLOC( gs_sHeap.aiHeapPartitionThrottle, UINT16, GS_HEAP_NUM_PARTITIONS );
	CALLOC( gs_sHeap.aiHeapPopulation,		  UINT16, GS_HEAP_NUM_PARTITIONS );
	CALLOC( gs_sHeap.apHeapPartitionHeadPtr,  void*,  GS_HEAP_NUM_PARTITIONS );
	CALLOC( gs_sHeap.apHeapPartitionInitPtr,  void*, (GS_HEAP_NUM_PARTITIONS + 1) );
	CALLOC( gs_sHeap.aiHeapPartitionLookup,   UINT16, GS_HEAP_NUM_BUCKETS );

	return ( 0 );
}
/*---------------------------------------------------------------------------
**				Memmory Free
**-------------------------------------------------------------------------*/
void CallocFree( void )
{
/*	----------------  CM.TARGT.c  ---------------------------- */
	free( cm_ConnectionRec );
	free( cm_CloseReqRec );
#ifdef	CD_GN_OBJECTS
	free( cm_ForwardReqRec );
	free( cm_BridgeTidRec );
	FREE_W( cm_FoPacketRec, CM_Max_Connections );
	FREE_W( cm_FcPacketRec, CM_Max_Connections );
	FREE_W( cm_FoReplyPacketRec, CM_Max_Connections );
#endif

#ifdef	CM_USE_IO_BRIDGE
	free( cm_AppIfRecord );
#endif

 /*  ----------------  en_cd.c	------------------------------ */
 	free( en_s.asGenTags );
	free( en_TCPRecvTask );
	free( en_TCPSendTask );
	free( en_EncapTaskInfo );
#ifdef EN_USE_CLASS_1
  	free( en_SchTxListRecs );
#endif
	FREE_W( recv_task_name,  EN_MAX_TCP_SOCKETS );
  	FREE_W( send_task_name,  EN_MAX_TCP_SOCKETS );
  	FREE_W( event_name, 	 EN_MAX_TCP_SOCKETS );
  	FREE_W( recv_mbox_name,  EN_MAX_TCP_SOCKETS );
  	FREE_W( send_mbox_name,  EN_MAX_TCP_SOCKETS );
  	FREE_W( tmp_mbox_name,	 EN_MAX_TCP_SOCKETS );
  	FREE_W( start_mbox_name, EN_MAX_TCP_SOCKETS );

 /*  ----------------  en_encap.c  ---------------------------- */
	free( sIncHostList );
	free( sOutHostList );
	free( sPktbufTable );
	FREE_W( SendFrameBuffer, EN_MAX_TCP_SOCKETS );

 /*  ----------------  CD_UTIL.c  ----------------------------- */
 	free( CD_s.sTransRecInfo );
	free( TransportRecBuff );
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
	free( cd_RecIdsQueueHead );
	free( CD_RecordIds )
#endif

 /*  ----------------  UM_SERVR.c  ---------------------------- */
 	free( um_ServerTransRecBuffer );
	free( um_ClientTransRecBuffer );

 /*  ----------------  UM_CLIEN.c  ---------------------------- */

	free( um_ClientDiscardSockRec );
	free( um_apsClientTransRecPtrs );

 /*  ----------------  MG_UTIL.c  ----------------------------- */
	free( mg_RegObjRecs );
	free( mg_C3ExpMsgRecordList );

 /*  ----------------  MR_ROUTR.c  ---------------------------- */
	free( mr_s.asRoutingTable );

 /*  ----------------  os_os9.c  ------------------------------ */
	free(  _ThreadSeed );
	free(  _EventSeed );
	free(  _MsgBoxSeed );

 /*  ----------------  GS_HEAP.c  -------------------------------- */

	free( abGsHeapArea );

 /*  ----------------  GS_UTIL.c  -------------------------------- */
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	FREE_W( gs_HeapMallocLog, GS_HEAP_NUM_PARTITIONS );
#endif
#endif

#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
	free( gs_paiHeapPopulation );
#endif
#endif

	free( gs_sHeap.aiHeapPartitionSize );
	free( gs_sHeap.aiHeapPartitionCapacity );
	free( gs_sHeap.aiHeapPartitionThrottle );
	free( gs_sHeap.aiHeapPopulation );
	free( gs_sHeap.aiHeapPartitionLookup );
	free( gs_sHeap.apHeapPartitionHeadPtr );
	free( gs_sHeap.apHeapPartitionInitPtr );

}

/*---------------------------------------------------------------------------
**			GS_TaskSeed & Heap Memmory const Table Data set
**--------------------------------------------------------------------------*/
void ConstTblSet( void )
{
	int		i;

 /*  ----------------  GS_UTIL.c  ---------------------------- */
	gs_TaskSeed[0].nPrio = CIP_PRI_GS_TIMER;

 /*  ----------------  CIPCore_startup.c --------------------- */
	na_TaskSeed[0].nPrio = CIP_PRI_NA_SRV;
	na_TaskSeed[1].nPrio = CIP_PRI_NA;
	na_TaskSeed[2].nPrio = CIP_PRI_NA_API;

 /*  ----------------  en_cd.c	------------------------------ */
	en_TaskSeed[0].nPrio = 	CIP_PRI_EN_CD_CONFIG;
	en_TaskSeed[1].nPrio = 	CIP_PRI_EN_CD_TX_UNSCH;
	en_TaskSeed[2].nPrio = 	CIP_PRI_EN_CD_PASSIVE_WAIT;
	en_TaskSeed[3].nPrio = 	CIP_PRI_EN_CD_OUTGOING;
	en_TaskSeed[4].nPrio = 	CIP_PRI_EN_CD_UDP_RECV;
	en_TaskSeed[5].nPrio = 	CIP_PRI_EN_CD_UDP_SEND;
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
	en_TaskSeed[6].nPrio = 	CIP_PRI_EN_CD_CLASS1_SEND;
#else
	en_TaskSeed[6].nPrio = 	CIP_PRI_EN_CD_CLASS1_RECV;
	en_TaskSeed[7].nPrio = 	CIP_PRI_EN_CD_CLASS1_SEND;
#endif
#endif
 /*  ----------------  MR_ROUTR.c  --------------------------- */
	mr_TaskSeed[0].nPrio = CIP_PRI_MR;

 /*  ----------------  Nv_obj.c  ----------------------------- */
	nv_TaskSeed[0].nPrio = CIP_PRI_NV;

  /*  ----------------	UM_SERVR.c	-------------------------- */
	um_TaskSeed[0].nPrio = CIP_PRI_UM;

 /*  ----------------  ID_obj.c  ----------------------------- */
	id_TaskSeed[0].nPrio = CIP_PRI_ID;

 /*  ----------------  CM_TARGT.c  --------------------------- */
	cm_TaskSeed[0].nPrio = CIP_PRI_CM;

 /*  ----------------  PT_obj.c  ----------------------------- */
	pt_TaskSeed[0].nPrio = CIP_PRI_PT;

 /*  ----------------  el_obj.c  ----------------------------- */
	el_TaskSeed[0].nPrio = CIP_PRI_EL;

 /*  ----------------  tp_obj.c  ----------------------------- */
	tp_TaskSeed[0].nPrio = CIP_PRI_TP;

 /*  ----------------  ei_obj.c  ----------------------------- */
	ei_TaskSeed[0].nPrio = CIP_PRI_EI;

 /*  ----------------  GS_UTIL.c  -------------------------------- */
	for( i = 0; i < GS_HEAP_NUM_PARTITIONS; i++ )
	{
		gs_sHeap.aiHeapPartitionSize[ i ] = 	(UINT16)GS_PARTITION_SIZES[ i ];
		gs_sHeap.aiHeapPartitionCapacity[ i ] = (UINT16)GS_PARTITION_CAPACITIES[ i ];
		gs_sHeap.aiHeapPartitionThrottle[ i ] = (UINT16)GS_PARTITION_THROTTLES[ i ];

#if PRINT_EXECUTE
		printf( "gs_sHeap.aiHeapPartitionSize[ %d ] = %d\n",	 i, gs_sHeap.aiHeapPartitionSize[ i ] );
		printf( "gs_sHeap.aiHeapPartitionCapacity[ %d ] = %d\n", i, gs_sHeap.aiHeapPartitionCapacity[ i ] );
		printf( "gs_sHeap.aiHeapPartitionThrottle[ %d ] = %d\n", i, gs_sHeap.aiHeapPartitionThrottle[ i ] );

#endif
	}

}
/* --------------- CIPCore.ini-file Setting End ------------------- */

