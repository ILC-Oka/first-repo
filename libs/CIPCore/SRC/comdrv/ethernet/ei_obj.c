/****************************************************************************
**
** File Name
** ---------
**
** EI_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the Ethernet list identity Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"
#include "eusvc.h"

#include "ab.h" 		/* basic services API public interfaces 		*/
#include "gs.h" 		/* General Services 							*/
#include "cb.h" 		/* ComBuf support								*/
#include "ci.h" 		/* General ControlNet definitions				*/
#include "cd.h" 		/* Communications Device public interfaces		*/
#include "mr.h" 		/* Message Router public interfaces 			*/
#include "en.h" 		/* Ethernet CD public interfaces				*/
#include "ei.h" 		/* Ethernet list indentity public interfaces	*/

#include "ei_obj.h"

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType 	EI_xQid;
ei_DataType 		Ei_s;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const	GS_TaskSeedType 		ei_TaskSeed[] =
{
	{ CIP_TID_EI,	(GS_TaskFuncType)EI_ObjectTask, CIP_PRI_EI, CIP_STK_EI, "CIP_EI_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""													}
};
*/
GS_TaskSeedType 		ei_TaskSeed[] =
{
	{ CIP_TID_EI,	(GS_TaskFuncType)EI_ObjectTask, 0, 			CIP_STK_EI, "CIP_EI_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""													}
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_EventSeedType		ei_EventSeed[] =
{
	{ CIP_EID_EI_QUEUE, 		"CIP_EI_QUEUE_Event"		},
	{ GS_EID_NULL,	""	}
};

const UINT8		EI_ClassName[] = "Ethernet_List_Identity";

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** ei_GetDeviceListRequest()
**---------------------------------------------------------------------------
*/
UINT16	ei_GetDeviceListRequest( void )
{
	CD_DeviceLstTrrblType	*pDevList;

	if( ( pDevList = GS_NewTrrbl( CD_DeviceLstTrrblType ) ) == NULL )
	{
		return( CI_GRC_NO_RESOURCE );
	}
	pDevList->eRequest		= TREQ_GET_DEVICE_LIST;
	pDevList->iMaxList		= EI_MAX_IP_LIST;
	pDevList->plList		= &Ei_s.iIpListWork[ 0 ];
	pDevList->xReturnQueue	= EI_xQid;
	GS_PutMsgQueue( CD_p[ CD_ETHERNET_PORT ].xConfigQid, pDevList );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** ei_GetSummaryResponse()
**---------------------------------------------------------------------------
*/
void	ei_GetSummaryResponse( CD_DeviceLstTrrblType *pTrrbl )
{
	CB_ComBufType		*pComBuf;
	CB_ComBufType		*pComBufNew;
	CD_PacketTrrblType	*psSaveTrrbl;
	UINT16				iGrc;

	if( ( psSaveTrrbl = (CD_PacketTrrblType*)Ei_s.xReqSave.psTrrbl ) == NULL )
	{
		GS_DeleteTrrbl( pTrrbl );
		return;
	}
	pComBuf = psSaveTrrbl->pComBuf;

	if( pTrrbl->eStatus != NA_SUCCESS )
	{
		switch( pTrrbl->eStatus )
		{
			case CD_DEVICE_FAULTED:
				iGrc = CI_GRC_DEV_IN_WRONG_STATE;
				break;

			case CD_RESOURCE_UNAVAILABLE:
				iGrc = CI_GRC_NO_RESOURCE;
				break;

			default:
				iGrc = CI_GRC_BAD_OBJ_MODE;
				break;
		}
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, Ei_s.xReqSave.bService, iGrc );
		GS_ReturnTrrblCombuf( psSaveTrrbl );
		GS_DeleteTrrbl( pTrrbl );
		Ei_s.xReqSave.psTrrbl = NULL;
		return;
	}

	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, Ei_s.xReqSave.bService, CI_GRC_NO_RESOURCE );
		GS_ReturnTrrblCombuf( psSaveTrrbl );
		GS_DeleteTrrbl( pTrrbl );
		Ei_s.xReqSave.psTrrbl = NULL;
		return;
	}
	Ei_s.iIpListCount = pTrrbl->iSetList;
	UC_CopyMemDWords( &Ei_s.iIpList[ 0 ], &Ei_s.iIpListWork[ 0 ], pTrrbl->iSetList );

	psSaveTrrbl->pComBuf = pComBufNew;
	CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( Ei_s.iIpListCount << 1 ) );
	CI_PrependReplyHeader( pComBufNew, Ei_s.xReqSave.bService, CI_GRC_SUCCESS );
	GS_ReturnTrrblCombuf( psSaveTrrbl );
	GS_DeleteTrrbl( pTrrbl );
	Ei_s.xReqSave.psTrrbl = NULL;
	return;
}

/*---------------------------------------------------------------------------
** ei_GetAttrAllClass()
**---------------------------------------------------------------------------
*/
UINT16	ei_GetAttrAllClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	ei_LeClassAttributeType *pLeCAttrib;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( ei_LeClassAttributeType ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, sizeof( ei_LeClassAttributeType ) );
	pLeCAttrib = (ei_LeClassAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
	pLeCAttrib->iLeRevision 	   = UC_iTOiLe( EI_REVISION );
	pLeCAttrib->iLeMaxInstance	   = UC_iTOiLe( 1 );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** ei_GetAttrSingleClass()
**---------------------------------------------------------------------------
*/
UINT16	ei_GetAttrSingleClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;
	CI_IoiType		*pIOI;
	UINT16			iAttribute;
	UINT16			iGrc;

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	switch( iAttribute )
	{
		case EI_CA_REVISION:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( EI_REVISION ) );
			break;

		case EI_CA_MAX_INSTANCE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( 1 ) );
			break;

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** ei_GetAttrSingleInstance()
**---------------------------------------------------------------------------
*/
UINT16	ei_GetAttrSingleInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iAttribute;
	UINT16			iGrc;

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	switch( iAttribute )
	{
		case EI_IA_IP_LIST_SUMMARY:
			if( Ei_s.xReqSave.psTrrbl != NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}
			if( ( iGrc = ei_GetDeviceListRequest() ) != CI_GRC_SUCCESS )
			{
				CB_ClearComBuf( pComBuf );
				return( iGrc );
			}
			Ei_s.xReqSave.psTrrbl	= (void*)psTrrbl;
			Ei_s.xReqSave.bService	= CI_SC_GET_ATTR_SINGLE;
			return( CI_GRC_STILL_PROCESSING );

		case EI_IA_IP_LIST:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_BAD_SERVICE );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** ei_GetAttrFragmentInstance()
**---------------------------------------------------------------------------
*/
UINT16	ei_GetAttrFragmentInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType			*pComBuf;
	CI_IoiType				*pIOI;
	UINT16					iAttribute;
	CB_ComBufType			*pComBufNew;
	ei_GetFragmentReqType	*pReq;
	UINT16					iReqSizeWord;
	UINT16					iReqOffsetWord;
	UINT16					iSizeLeft;
	UINT16					*pi;
	UINT16					iGrc;

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	switch( iAttribute )
	{
		case EI_IA_IP_LIST_SUMMARY:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_BAD_SERVICE );

		case EI_IA_IP_LIST:
			if( Ei_s.xReqSave.psTrrbl != NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}
			CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
			if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( ei_GetFragmentReqType ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			if( CB_GetDataSizeComBuf( pComBuf ) > sizeof( ei_GetFragmentReqType ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
			pReq = (ei_GetFragmentReqType *)CB_GetDataPtrComBuf( pComBuf );
			if( ( iReqOffsetWord = UC_iTOiLe( pReq->iLeOffsetWord ) ) >= ( EI_MAX_IP_LIST << 1 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_DATA );
			}
			iReqSizeWord = UC_iTOiLe( pReq->iLeSizeWord );
			iSizeLeft = ( EI_MAX_IP_LIST << 1 ) - iReqOffsetWord;
			iReqSizeWord = ( iSizeLeft < iReqSizeWord ) ? iSizeLeft : iReqSizeWord;
			if( ( ( CD_MAX_UNSCHEDULED_DATA_SIZE - sizeof( CI_GoodReplyHeaderType ) ) >> 1 ) < iReqSizeWord )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_RESPONSE_TOO_LARGE );
			}
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + ( iReqSizeWord << 1 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_ExpandComBuf( pComBufNew, iReqSizeWord << 1 );
			pi = (UINT16 *)CB_GetDataPtrComBuf( pComBufNew );
			UC_CopyMemWords( pi, ( (UINT16 *)&Ei_s.iIpList[ 0 ] ) + iReqOffsetWord, iReqSizeWord );
			break;

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** ei_ProcessRequest()
**---------------------------------------------------------------------------
*/
void	ei_ProcessRequest( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT8			bService;
	UINT16			iGrc;

	/*
	** A received packet with a class or instance service or attribute request.
	** Pull out the combuf pointer and service code if we need to return the packet later.
	*/
	pComBuf  = psTrrbl->pComBuf;
	pIOI	 = CB_GetDataPtrComBuf( pComBuf );
	bService = pIOI->bService;
	/*
	** Class attributes
	*/
	if( psTrrbl->iInstance == 0 )
	{
		switch( bService )
		{
			case CI_SC_GET_ATTR_ALL:
				iGrc = ei_GetAttrAllClass( psTrrbl );
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = ei_GetAttrSingleClass( psTrrbl );
				break;

			default:
				CB_ClearComBuf( pComBuf );
				iGrc = CI_GRC_BAD_SERVICE;
				break;
		}
	}
	/*
	** Instance attributes
	*/
	else if( psTrrbl->iInstance == 1 )
	{
		switch( bService )
		{
			case CI_SC_GET_ATTR_SINGLE:
				iGrc = ei_GetAttrSingleInstance( psTrrbl );
				break;

			case EI_SC_GET_ATTR_FRAGMENT_SERVICE:
				iGrc = ei_GetAttrFragmentInstance( psTrrbl );
				break;

			default:
				CB_ClearComBuf( pComBuf );
				iGrc = CI_GRC_BAD_SERVICE;
				break;
		}
	}
	else
	{
		CB_ClearComBuf( pComBuf );
		iGrc = CI_GRC_BAD_CLASS_INSTANCE;
	}
	if( iGrc != CI_GRC_STILL_PROCESSING )
	{
		pComBuf  = psTrrbl->pComBuf;
		CI_PrependReplyHeader( pComBuf, bService, iGrc );
		GS_ReturnTrrblCombuf( psTrrbl );
	}
}

/*---------------------------------------------------------------------------
** ei_GetEIPNodeListRequest()
**---------------------------------------------------------------------------
*/
void ei_GetEIPNodeListRequest( CD_GetNodeListReqTrrblType *pNodeListReqTrrbl )
{
	StatusType				iStatus;
	CD_DeviceLstTrrblType	*pDevListReqTrrbl;

	/*----- EthernetListIdentity Object Mode Check -----*/
	if( Ei_s.xReqSave.psTrrbl == NULL )
	{
		/*----- Build CommunicationDriver DeviceListTribble -----*/
		pDevListReqTrrbl = GS_NewTrrbl( CD_DeviceLstTrrblType );
		if( pDevListReqTrrbl != NULL )
		{
			pDevListReqTrrbl->eRequest 		= TREQ_NETWORK_WHO_RESPONSE;
			pDevListReqTrrbl->iMaxList 		= EI_MAX_IP_LIST;
			pDevListReqTrrbl->plList		= &Ei_s.iIpListWork[ 0 ];
			pDevListReqTrrbl->xReturnQueue	= EI_xQid;
			GS_PutMsgQueue( CD_p[ CD_ETHERNET_PORT ].xConfigQid, pDevListReqTrrbl );
			
			/*----- Save Requested Tribble -----*/
			Ei_s.xReqSave.psTrrbl	= (void*)pNodeListReqTrrbl;
			
			iStatus = NA_SUCCESS;
		}
		else
		{
			iStatus = EI_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		iStatus = EI_BAD_OBJ_MODE;
	}
	
	/*----- Error occurred -----*/
	if( iStatus != NA_SUCCESS)
	{
		pNodeListReqTrrbl->eStatus = iStatus;
		/*----- Return Requested Tribble -----*/
		GS_ReturnTrrbl( pNodeListReqTrrbl );
	}
	
	return;
}

/*---------------------------------------------------------------------------
** ei_GetEIPNodeListResponse()
**---------------------------------------------------------------------------
*/
void ei_GetEIPNodeListResponse( CD_DeviceLstTrrblType *pDevListTrrbl )
{
	UINT32							lDeviceNodeNum = 0;
	CB_ComBufType					*pComBuf;
	CD_GetNodeListReqTrrblType		*pGetNodeListReqTrrbl;
	
	if( Ei_s.xReqSave.psTrrbl != NULL )
	{
		pGetNodeListReqTrrbl = (CD_GetNodeListReqTrrblType*)Ei_s.xReqSave.psTrrbl;
		
		if( pDevListTrrbl->eStatus == NA_SUCCESS )
		{
			pComBuf = CB_NewComBuf( (pDevListTrrbl->iSetList << 2) + sizeof(UINT32) );
			if( pComBuf != NULL )
			{
				CB_PrependComBufWord( pComBuf, &Ei_s.iIpListWork[ 0 ], ( pDevListTrrbl->iSetList << 1 ) );
				lDeviceNodeNum = (UINT32)pDevListTrrbl->iSetList;
				CB_PrependComBufWord( pComBuf, &lDeviceNodeNum, 2 );
				
				pGetNodeListReqTrrbl->pComBuf 		= pComBuf;
				pGetNodeListReqTrrbl->eStatus 		= NA_SUCCESS;
				GS_ReturnTrrblCombuf( pGetNodeListReqTrrbl );
			}
			else
			{
				pGetNodeListReqTrrbl->eStatus = EI_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			pGetNodeListReqTrrbl->eStatus = pDevListTrrbl->eStatus;
		}
		
		if( pGetNodeListReqTrrbl->eStatus != NA_SUCCESS )
		{
			pGetNodeListReqTrrbl->pComBuf = NULL;
			
			GS_ReturnTrrbl( pGetNodeListReqTrrbl );
		}
		
		GS_DeleteTrrbl( pDevListTrrbl );
		
		Ei_s.xReqSave.psTrrbl = NULL;
	}
	return;
}


/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** EI_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	EI_ObjectTask( TASKPARAM )
{
	ei_upsTrrblType upsTrrbl;
	FILE *fp;
	/*
	** Register ourselves with the message router.
	*/
	upsTrrbl.Register				= GS_NewTrrbl( MR_RegistrationTrrblType );
	upsTrrbl.Register->eRequest 	= TREQ_REGISTER_OBJECT;
	upsTrrbl.Register->iClass		= EI_CLASS_NUMBER;
	upsTrrbl.Register->pParam		= (void *)EI_xQid;
	upsTrrbl.Register->pFunc		= NULL;
	upsTrrbl.Register->iClassNameLength	= EI_CLASSNAME_LENGTH;
	upsTrrbl.Register->pClassName		= &EI_ClassName[0];
	GS_PutMsgQueue( MR_xQid, upsTrrbl.Register );
	/*
	** Process request tribbles one at a time (in an endless task loop).
	*/
	while( 1 )
	{
		/*
		** Process tribbles one at a time.
		** Make sure we've gotten an expected tribble.
		*/
		GS_MeasurePoint( CIP_TID_EI, 0xFF );
		upsTrrbl.Generic = GS_TakeMsgQueue( EI_xQid );
		GS_MeasurePoint( CIP_TID_EI, 0x00 );

		switch( upsTrrbl.Generic->eRequest )
		{
			case TREQ_APP_OPEN:
				/*
				** Somebody's trying to connect to us. Just say NO!
				*/
				upsTrrbl.Generic->eStatus = CM_UNCONNECTABLE_OBJECT;
				GS_ReturnTrrbl( upsTrrbl.Generic );
				break;

			case TREQ_RX_UNSCHEDULED_PACKET:
			case TREQ_MR_UNSCHEDULED_PACKET:
				ei_ProcessRequest( upsTrrbl.Packet );
				break;

			case TREQ_GET_DEVICE_LIST:
				ei_GetSummaryResponse( upsTrrbl.DevLst );
				break;
			
			case TREQ_NETWORK_WHO_REQUEST:
				ei_GetEIPNodeListRequest( upsTrrbl.GetEIPNodeList );
				break;
			
			case TREQ_NETWORK_WHO_RESPONSE:
				ei_GetEIPNodeListResponse( upsTrrbl.DevLst );
				break;
			default:
				break;
			
		}
	}
}

/*---------------------------------------------------------------------------
** EI_Init()
**---------------------------------------------------------------------------
*/
void	EI_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; ei_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &ei_TaskSeed[ i ] );
				AB_Wdt();
			}

			/*
			** Create the event.
			*/
			for( i = 0 ; ei_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( ei_EventSeed[ i ].xEid, ei_EventSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			Ei_s.iIpListCount = 0;
			UC_SetMemDWords( &Ei_s.iIpList[ 0 ], 0xFFFFFFFF, EI_MAX_IP_LIST );
			Ei_s.xReqSave.psTrrbl = NULL;

			EI_xQid = GS_NewTskMsg( CIP_TID_EI, CIP_EID_EI_QUEUE );
			break;

		case AB_START_TASK:
			for( i = 0 ; ei_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &ei_TaskSeed[ i ], NULL );
			}
			break;
	}
}

