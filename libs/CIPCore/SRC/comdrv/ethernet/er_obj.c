/****************************************************************************
**
** File Name
** ---------
**
** ER_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the Ethernet real-time driver Object.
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
#include "er.h" 		/* Ethernet real-time driver public interfaces	*/
#include "na.h" 		/* CIP application public interface 			*/

#ifdef	EN_USE_EV_SERVICE
#include "ev_util.h" */
#endif

#include "er_obj.h"

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType 	ER_xQid;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
ER_DataType 					Er_s;

const	GS_TaskSeedType 		er_TaskSeed[] =
{
#ifdef OS9000		//TODO:	temporary comment out to avoid compiler err
	{ CIP_TID_ER,	(GS_TaskFuncType)ER_ObjectTask, CIP_PRI_ER, CIP_STK_ER, "CIP_ER_TASK"	},
#endif
	{ GS_TID_NULL,	NULL, 0, 0, ""													}
};

const	GS_EventSeedType		er_EventSeed[] =
{
#ifdef OS9000		//TODO:	temporary comment out to avoid compiler err
	{ CIP_EID_ER_QUEUE, "CIP_ER_QUEUE_Event"		},
#endif
	{ GS_EID_NULL,	""	}
};

const	GS_SemaphoreSeedType	er_SemaphoreSeed[] =
{
#ifdef OS9000		//TODO:	temporary comment out to avoid compiler err
#ifdef EN_USE_CLASS_1
	{ CIP_SID_ER_CURRENT_PPS,	"CIP_ER_CURRENT_PPS_Sem"	},
#endif
#endif
	{ GS_SID_NULL,	""	}
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** er_GetAttrAllClass()
**---------------------------------------------------------------------------
*/
UINT16	er_GetAttrAllClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	er_LeClassAttributeType *pLeCAttrib;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( er_LeClassAttributeType ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, sizeof( er_LeClassAttributeType ) );
	pLeCAttrib = (er_LeClassAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
	pLeCAttrib->iLeRevision 	   = UC_iTOiLe( ER_REVISION );
	pLeCAttrib->iLeMaxInstance	   = UC_iTOiLe( 1 );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** er_GetAttrSingleClass()
**---------------------------------------------------------------------------
*/
UINT16	er_GetAttrSingleClass( CD_PacketTrrblType *psTrrbl )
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
		case ER_CA_REVISION:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( ER_REVISION ) );
			break;

		case ER_CA_MAX_INSTANCE:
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
** er_GetAttrAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	er_GetAttrAllInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	CI_IoiType					*pIOI;
	er_LeInsAllAttributeType	*pLeIAttrib;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( er_LeInsAllAttributeType ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, sizeof( er_LeInsAllAttributeType ) );
	pLeIAttrib = (er_LeInsAllAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
	UC_lTObSwap( &pLeIAttrib->lLeTotalPps[ 0 ], Er_s.sEtnEthExtConfig.lTotalPps );
#ifdef EN_USE_CLASS_1
	GS_GetSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif
	{
		UC_lTObSwap( &pLeIAttrib->lLeCurrentUdpPps[ 0 ], (UINT32)( Er_s.lCurrentUdpPps / ER_RATE_BASE_PRECISION ) );
	}
#ifdef EN_USE_CLASS_1
	GS_PutSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif

	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** er_ProcessRequest()
**---------------------------------------------------------------------------
*/
void	er_ProcessRequest( CD_PacketTrrblType *psTrrbl )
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
				iGrc = er_GetAttrAllClass( psTrrbl );
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = er_GetAttrSingleClass( psTrrbl );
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
			case CI_SC_GET_ATTR_ALL:
				iGrc = er_GetAttrAllInstance( psTrrbl );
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
	pComBuf  = psTrrbl->pComBuf;
	CI_PrependReplyHeader( pComBuf, bService, iGrc );
	GS_ReturnTrrblCombuf( psTrrbl );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** ER_TxApiExchange()
**---------------------------------------------------------------------------
*/
StatusType	ER_TxApiExchange( UINT32 lRpi, UINT32 *plApi, UINT32 *plTickCount )
{
	if( lRpi < ER_TX_RATE_TICK_TIME )
	{
		return( ER_SMALLER_RPI );
	}
	else if( lRpi > ER_TX_MAX_RATE_TIME )
	{
		return( ER_BIGGER_RPI );
	}
	*plTickCount	= lRpi / ER_TX_RATE_TICK_TIME;
	*plApi			= *plTickCount * ER_TX_RATE_TICK_TIME;
	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** ER_AddSchedule()
**---------------------------------------------------------------------------
*/
BOOL8	ER_AddSchedule( UINT32 lRate )
{
	UINT32	lCount;

	lRate /= ER_RATE_BASE_TICK;
	lCount = ( lRate > ER_RATE_BASE_TIME ) ? 0 : ER_RATE_BASE_TIME / lRate;
	if( ( Er_s.sEtnEthExtConfig.lTotalPps * ER_RATE_BASE_PRECISION ) >= ( Er_s.lCurrentUdpPps + lCount ) )
	{
#ifdef EN_USE_CLASS_1
		GS_GetSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif
		{
			Er_s.lCurrentUdpPps += lCount;
		}
#ifdef EN_USE_CLASS_1
		GS_PutSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif
		return( TRUE );
	}
	return( FALSE );
}

/*---------------------------------------------------------------------------
** ER_DelSchedule()
**---------------------------------------------------------------------------
*/
void	ER_DelSchedule( UINT32 lRate )
{
	UINT32	lCount;

	lRate /= ER_RATE_BASE_TICK;
	lCount = ( lRate > ER_RATE_BASE_TIME ) ? 0 : ER_RATE_BASE_TIME / lRate;
#ifdef EN_USE_CLASS_1
	GS_GetSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif
	{
		Er_s.lCurrentUdpPps = ( Er_s.lCurrentUdpPps < lCount ) ? 0 : Er_s.lCurrentUdpPps - lCount;
	}
#ifdef EN_USE_CLASS_1
	GS_PutSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif
}

/*---------------------------------------------------------------------------
** ER_GetCurrentUdpPps()
**---------------------------------------------------------------------------
*/
UINT32	ER_GetCurrentUdpPps( void )
{
	UINT32	lCount;

#ifdef EN_USE_CLASS_1
	GS_GetSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif
	{
		lCount = Er_s.lCurrentUdpPps / ER_RATE_BASE_PRECISION;
	}
#ifdef EN_USE_CLASS_1
	GS_PutSemaphore( CIP_SID_ER_CURRENT_PPS );
#endif
	return( lCount );
}

/*---------------------------------------------------------------------------
** ER_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	ER_ObjectTask( TASKPARAM )
{
	er_upsTrrblType upsTrrbl;

	/*
	** Register ourselves with the message router.
	*/
	upsTrrbl.Register				= GS_NewTrrbl( MR_RegistrationTrrblType );
	upsTrrbl.Register->eRequest 	= TREQ_REGISTER_OBJECT;
	upsTrrbl.Register->iClass		= ER_CLASS_NUMBER;
	upsTrrbl.Register->pParam		= (void *)ER_xQid;
	upsTrrbl.Register->pFunc		= NULL;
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
#ifdef EN_USE_CLASS_1
		GS_MeasurePoint( CIP_TID_ER, 0xFF );
#endif

		upsTrrbl.Generic = GS_TakeMsgQueue( ER_xQid );

#ifdef EN_USE_CLASS_1
		GS_MeasurePoint( CIP_TID_ER, 0x00 );
#endif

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
				er_ProcessRequest( upsTrrbl.Packet );
				break;
		}
	}
}

/*---------------------------------------------------------------------------
** ER_Init()
**---------------------------------------------------------------------------
*/
void	ER_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; er_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &er_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the event.
			*/
			for( i = 0 ; er_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( er_EventSeed[ i ].xEid, er_EventSeed[ i ].pName );
				AB_Wdt();
			}
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; er_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( er_SemaphoreSeed[ i ].xSid, er_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			ETN_ETHGetExtConfig( &Er_s.sEtnEthExtConfig );
			Er_s.lCurrentUdpPps = 0L;
			/*
			** Start out by setting the status to idle and allowing resets.
			*/
#ifdef EN_USE_CLASS_1
			ER_xQid = GS_NewTskMsg( CIP_TID_ER, CIP_EID_ER_QUEUE );
#endif
			break;

		case AB_START_TASK:
			for( i = 0 ; er_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &er_TaskSeed[ i ], NULL );
				AB_Wdt();
			}
			break;
	}
}

