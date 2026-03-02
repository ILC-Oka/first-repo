/****************************************************************************
**
** File Name
** ---------
**
** EL_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the Ethernet link Object.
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
#include "el.h" 		/* Ethernet link public interfaces				*/
#ifdef	EN_USE_EV_SERVICE
#include "ev_util.h"
#endif

#include "na.h"
#include "id.h"
#include "el_obj.h"

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType 	EL_xQid;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
el_DataType 				el_s;
el_NvWorkDataType			el_NvWorkData;
T_ETN_SETETHLINK			el_EvReqWork;

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const	GS_TaskSeedType 	el_TaskSeed[] =
{
	{ CIP_TID_EL,	(GS_TaskFuncType)EL_ObjectTask, CIP_PRI_EL, CIP_STK_EL, "CIP_EL_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""													}
};
*/
GS_TaskSeedType 	el_TaskSeed[] =
{
	{ CIP_TID_EL,	(GS_TaskFuncType)EL_ObjectTask, 0,			 CIP_STK_EL, "CIP_EL_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""													}
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_EventSeedType	el_EventSeed[] =
{
	{ CIP_EID_EL_QUEUE, 	"CIP_EL_QUEUE_Event"		},
	{ GS_EID_NULL,	""	}
};

const UINT8		EL_ClassName[] = "Ethernet_Link";

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** el_GetAttrAllClass()
**---------------------------------------------------------------------------
*/
UINT16	el_GetAttrAllClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	el_LeClassAttributeType *pLeCAttrib;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( el_LeClassAttributeType ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, sizeof( el_LeClassAttributeType ) );
	pLeCAttrib = (el_LeClassAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
	pLeCAttrib->iLeRevision 	   = UC_iTOiLe( EL_REVISION );
	pLeCAttrib->iLeMaxInstance	   = UC_iTOiLe( 1 );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** el_GetAttrSingleClass()
**---------------------------------------------------------------------------
*/
UINT16	el_GetAttrSingleClass( CD_PacketTrrblType *psTrrbl )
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
		case EL_CA_REVISION:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( EL_REVISION ) );
			break;

		case EL_CA_MAX_INSTANCE:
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
** el_GetAttrSingleInstance()
**---------------------------------------------------------------------------
*/
UINT16	el_GetAttrSingleInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	CI_IoiType				*pIOI;
	UINT16						iAttribute;
	UINT16						iGrc;

	T_ETN_ETHIFCAPA *pIfCapaAttribute;
	
#ifndef	NS
	UINT8						*pb;
	UINT32						*pl;
	UINT16						i;
#endif
	UINT8						bService;
	el_LeInsIfContAttributeType *pLeInsIfContAttribute;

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

	bService = pIOI->bService;
	switch( iAttribute )
	{
		case EL_IA_IFSPEED:
			if( bService == EL_SC_GET_AND_CLEAR )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_ATTR_NOT_SETTABLE );
			}
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT32 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_ETHGetConfigStatus( &el_s.sEtnEtherConfig );
			CB_ExpandComBuf( pComBufNew, sizeof( UINT32 ) );
			UC_lTObSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ), ( UINT32 )el_s.sEtnEtherConfig.lInterfaceSpeed );
			break;

		case EL_IA_IFFLAGS:
			if( bService == EL_SC_GET_AND_CLEAR )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_ATTR_NOT_SETTABLE );
			}
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT32 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_ETHGetConfigStatus( &el_s.sEtnEtherConfig );
			CB_ExpandComBuf( pComBufNew, sizeof( UINT32 ) );
			UC_lTObSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ), ( UINT32 )el_s.sEtnEtherConfig.lInterfaceFlag );
			break;

		case EL_IA_PHYADDR:
			if( bService == EL_SC_GET_AND_CLEAR )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_ATTR_NOT_SETTABLE );
			}
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + 6 ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_ETHGetConfigStatus( &el_s.sEtnEtherConfig );
			CB_PrependComBuf( pComBufNew, (UINT8 *)&el_s.sEtnEtherConfig.abEnetAddr[ 0 ], 6 );
			break;

#ifndef	NS
		case EL_IA_IFCOUNT:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( T_ETN_IFCOUNTER ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_ETHGetInterfaceCount( &el_s.sEtnIfCounter, ( bService == EL_SC_GET_AND_CLEAR ) ? ETN_TRUE : ETN_FALSE );
			CB_ExpandComBuf( pComBufNew, sizeof( T_ETN_IFCOUNTER ) );
			pb = (UINT8 *) CB_GetDataPtrComBuf( pComBufNew );
			pl = (UINT32 *)&el_s.sEtnIfCounter;
			for( i = 0 ; i < ( sizeof( T_ETN_IFCOUNTER ) >> 2 ) ; i++ )
			{
				UC_lTObSwap( pb, *pl );
				pb += 4;
				pl++;
			}
			break;

		case EL_IA_MDCOUNT:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( T_ETN_MEDIACOUNTER ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_ETHGetMediaCount( &el_s.sEtnMediaCounter, ( bService == EL_SC_GET_AND_CLEAR ) ? ETN_TRUE : ETN_FALSE );
			CB_ExpandComBuf( pComBufNew, sizeof( T_ETN_MEDIACOUNTER ) );
			pb = (UINT8 *) CB_GetDataPtrComBuf( pComBufNew );
			pl = (UINT32 *)&el_s.sEtnMediaCounter;
			for( i = 0 ; i < ( sizeof( T_ETN_MEDIACOUNTER ) >> 2 ) ; i++ )
			{
				UC_lTObSwap( pb, *pl );
				pb += 4;
				pl++;
			}
			break;
#endif

		case EL_IA_IFCONTROL:
			if( bService == EL_SC_GET_AND_CLEAR )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_ATTR_NOT_SETTABLE );
			}

			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( el_LeInsIfContAttributeType ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_ELGetInterfaceControl( &el_s.sEtnEthIfControl );
			CB_ExpandComBuf( pComBufNew, sizeof( el_LeInsIfContAttributeType ) );
			pLeInsIfContAttribute = (el_LeInsIfContAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
			pLeInsIfContAttribute->iLeControlBits	= UC_iTOiLe( el_s.sEtnEthIfControl.control.WORD );
			pLeInsIfContAttribute->iLeSpeed 		= UC_iTOiLe( el_s.sEtnEthIfControl.forcedSpeed );
			break;

	case EL_IA_IFCAPA:// [NSV3 Porting] :: attribute 11 , interface capabilities
		if( bService == EL_SC_GET_AND_CLEAR )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_ATTR_NOT_SETTABLE );
		}
		if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof(T_ETN_ETHIFCAPA) ) ) == NULL )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_NO_RESOURCE );
		}
		psTrrbl->pComBuf = pComBufNew;
		CB_ExpandComBuf( pComBufNew, sizeof(T_ETN_ETHIFCAPA) );
		pIfCapaAttribute = (T_ETN_ETHIFCAPA *)CB_GetDataPtrComBuf( pComBufNew );
		pIfCapaAttribute->capability.BIT.reset=1;           //Manual setting Requires Reset : Enabled
		pIfCapaAttribute->capability.BIT.autoNegotiate=1;  //Auto-Negotiate : Enabled
		pIfCapaAttribute->capability.BIT.mdix=0;           //Auto-Mdix : Disabled
		pIfCapaAttribute->capability.BIT.speed=0;         // Manual Speed/Duplex : Disabled
		pIfCapaAttribute->capability.BIT.reserve=0;
		pIfCapaAttribute->ETH_CAPA_OPTIONS.speed_duplex[0].dup_mode = 1;     //full duplex
		pIfCapaAttribute->ETH_CAPA_OPTIONS.speed_duplex[0].speed = 100;     //100 Mbps
		pIfCapaAttribute->ETH_CAPA_OPTIONS.count = 1;                      //speed/duplex pairs

		break;

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** el_SetAttrSingleInstance()
**---------------------------------------------------------------------------
*/
UINT16	el_SetAttrSingleInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iAttribute;
	UINT16			iGrc;
	UINT16			iReqSize;
	UINT16			*pi;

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
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	switch( iAttribute )
	{
		case EL_IA_IFCONTROL:
			if( iReqSize < sizeof( el_LeInsIfContAttributeType ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			if( iReqSize > sizeof( el_LeInsIfContAttributeType ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
#ifdef EN_USE_EV_SERVICE
			if( ( el_s.xEvReqSave.psTrrbl != NULL ) || ( el_s.pSaveParamClear != NULL ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}
#endif
			if( !NA_DvConfigCheckWait( 0 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			if( ID_CheckResetState() )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			pi = (UINT16 *)CB_GetDataPtrComBuf( pComBuf );

			el_NvWorkData.sEtnEthIfControl.control.WORD = ( unsigned short )UC_iTOiLe( *pi );
			pi++;
			el_NvWorkData.sEtnEthIfControl.forcedSpeed	= ( unsigned short )UC_iTOiLe( *pi );
#ifdef	EN_USE_EV_SERVICE
			el_s.xEvReqSave.psTrrbl 	= psTrrbl;
			el_s.xEvReqSave.bService	= CI_SC_SET_ATTR_SINGLE;
#endif
			el_EvReqWork.pElInterfaceControl = &el_NvWorkData.sEtnEthIfControl;

#ifdef EN_USE_EV_SERVICE
			if( GS_GetSemaphorePoll( CIP_SID_EV_RESOURCE ) != GS_OK )
			{
				el_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}

			if( !EV_WriteRequest( EV_SRVI_SETETHER, (void *)&el_EvReqWork, EL_xQid ) )
			{
				GS_PutSemaphore( CIP_SID_EV_RESOURCE );
				el_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			return( CI_GRC_STILL_PROCESSING );
#else
			iGrc = ETN_ETHSetEtherLink( &el_EvReqWork );
			CB_ClearComBuf( pComBuf );

			switch( iGrc )
			{
				case ETN_ELSUCCESS:
					iGrc = CI_GRC_SUCCESS;
					break;

				case ETN_INVALID_ATTR_VALUE:
					iGrc = CI_GRC_BAD_ATTR_DATA;
					break;

				case ETN_OBJECT_STATE_CONFLICT:
					iGrc = CI_GRC_BAD_OBJ_MODE;
					break;

				default:
					iGrc = CI_GRC_BAD_DATA;
					break;
			}
			return( iGrc );
#endif
		case EL_IA_IFSPEED:
		case EL_IA_IFFLAGS:
		case EL_IA_PHYADDR:
//=============================================================================
//[NSV3 Porting] : setting interface capability(attr 11) to non-settable as per mannual and doc shared by Omron
//=============================================================================
		case EL_IA_IFCAPA:
#ifndef	NS
		case EL_IA_IFCOUNT:
		case EL_IA_MDCOUNT:
#endif
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_ATTR_NOT_SETTABLE );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** el_ProcessRequest()
**---------------------------------------------------------------------------
*/
void	el_ProcessRequest( CD_PacketTrrblType *psTrrbl )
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
				iGrc = el_GetAttrAllClass( psTrrbl );
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = el_GetAttrSingleClass( psTrrbl );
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
#ifndef	NS
			case EL_SC_GET_AND_CLEAR:
#endif
				iGrc = el_GetAttrSingleInstance( psTrrbl );
				break;

			case CI_SC_SET_ATTR_SINGLE:
				iGrc = el_SetAttrSingleInstance( psTrrbl );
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

#ifdef EN_USE_EV_SERVICE
/*---------------------------------------------------------------------------
** el_ProcessEvWriteResponse()
**---------------------------------------------------------------------------
*/
void	el_ProcessEvWriteResponse( EV_ResTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CD_PacketTrrblType	*pSaveTrrbl;
	UINT16				iGrc;

	GS_PutSemaphore( CIP_SID_EV_RESOURCE );

	if( el_s.xEvReqSave.psTrrbl == NULL )
	{
		GS_DeleteTrrbl( psTrrbl );
		return;
	}
	pSaveTrrbl	= el_s.xEvReqSave.psTrrbl;
	pComBuf 	= pSaveTrrbl->pComBuf;
	CB_ClearComBuf( pComBuf );
	if( psTrrbl->iRespsts == ( UINT16 )ETN_ELSUCCESS )
	{
		iGrc = CI_GRC_SUCCESS;
	}
	else
	{
		if( psTrrbl->iRespsts == ( UINT16 )ETN_INVALID_ATTR_VALUE )
		{
			iGrc = CI_GRC_BAD_ATTR_DATA;
		}
		else if( psTrrbl->iRespsts == ( UINT16 )ETN_OBJECT_STATE_CONFLICT )
		{
			iGrc = CI_GRC_BAD_OBJ_MODE;
		}
		else
		{
		 	iGrc = CI_GRC_BAD_DATA;
		}
	}
	CI_PrependReplyHeader( pComBuf, el_s.xEvReqSave.bService, iGrc );
	GS_ReturnTrrblCombuf( pSaveTrrbl );

	el_s.xEvReqSave.psTrrbl = NULL;
	GS_DeleteTrrbl( psTrrbl );
}
#endif


/*---------------------------------------------------------------------------
** el_ProcessParamClear()
**---------------------------------------------------------------------------
*/
void	el_ProcessParamClear( EN_ClearTrrblType *psTrrbl )
{
#ifdef EN_USE_EV_SERVICE
	el_s.pSaveParamClear = psTrrbl;
	if( !EV_WriteRequest( EV_SRVI_CLRETHER, NULL, EL_xQid ) )
	{
		el_s.pSaveParamClear = NULL;
		psTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
		GS_ReturnTrrbl( psTrrbl );
	}
#else
	UINT32	iResponse;

	iResponse = ETN_ETHClearEtherLink();

	if( iResponse == ( UINT16 )ETN_ELSUCCESS )
	{
		psTrrbl->eStatus = NA_SUCCESS;
	}
	else
	{
		psTrrbl->eStatus = FAILURE;
	}
	GS_ReturnTrrbl( psTrrbl );
#endif
}

#ifdef	EN_USE_EV_SERVICE
/*---------------------------------------------------------------------------
** el_ProcessEvClearResponse()
**---------------------------------------------------------------------------
*/
void	el_ProcessEvClearResponse( EV_ResTrrblType *psTrrbl )
{
	if( el_s.pSaveParamClear == NULL )
	{
		GS_DeleteTrrbl( psTrrbl );
		return;
	}
	if( psTrrbl->iRespsts == ( UINT16 )ETN_ELSUCCESS )
	{
		el_s.pSaveParamClear->eStatus = NA_SUCCESS;
	}
	else
	{
		el_s.pSaveParamClear->eStatus = FAILURE;
	}
	GS_ReturnTrrbl( el_s.pSaveParamClear );
	el_s.pSaveParamClear = NULL;
	GS_DeleteTrrbl( psTrrbl );
}
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** EL_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	EL_ObjectTask( TASKPARAM )
{
	el_upsTrrblType upsTrrbl;
	FILE *fp;
	/*
	** Register ourselves with the message router.
	*/
	upsTrrbl.Register				= GS_NewTrrbl( MR_RegistrationTrrblType );
	upsTrrbl.Register->eRequest 	= TREQ_REGISTER_OBJECT;
	upsTrrbl.Register->iClass		= EL_CLASS_NUMBER;
	upsTrrbl.Register->pParam		= (void *)EL_xQid;
	upsTrrbl.Register->pFunc		= NULL;
	upsTrrbl.Register->iClassNameLength	= EL_CLASSNAME_LENGTH;
	upsTrrbl.Register->pClassName		= &EL_ClassName[0];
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
		GS_MeasurePoint( CIP_TID_EL, 0xFF );
		upsTrrbl.Generic = GS_TakeMsgQueue( EL_xQid );
		GS_MeasurePoint( CIP_TID_EL, 0x00 );

		switch( upsTrrbl.Generic->eRequest )
		{
			case TREQ_RX_UNSCHEDULED_PACKET:
			case TREQ_MR_UNSCHEDULED_PACKET:
				el_ProcessRequest( upsTrrbl.Packet );
				break;
#ifdef EN_USE_EV_SERVICE
			case TREQ_EV_RESPONSE:
				if( upsTrrbl.EvRes->eServiceIndex == EV_SRVI_SETETHER )
				{
					el_ProcessEvWriteResponse( upsTrrbl.EvRes );
				}
				else
				{
					el_ProcessEvClearResponse( upsTrrbl.EvRes );
				}
				break;

			case TREQ_EN_PARAM_CLEAR:
				el_ProcessParamClear( upsTrrbl.ParamClear );
				break;
#endif
		}
	}
}

/*---------------------------------------------------------------------------
** EL_Init()
**---------------------------------------------------------------------------
*/
void	EL_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; el_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &el_TaskSeed[ i ] );
				AB_Wdt();
			}

			/*
			** Create the event.
			*/
			for( i = 0 ; el_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( el_EventSeed[ i ].xEid, el_EventSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			ETN_ETHGetConfigStatus( &el_s.sEtnEtherConfig );
#ifdef EN_USE_EV_SERVICE
			el_s.xEvReqSave.psTrrbl = NULL;
			el_s.pSaveParamClear	= NULL;
#endif
			/*
			** Start out by setting the status to idle and allowing resets.
			*/
			EL_xQid = GS_NewTskMsg( CIP_TID_EL, CIP_EID_EL_QUEUE );
			break;

		case AB_START_TASK:
			for( i = 0 ; el_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &el_TaskSeed[ i ], NULL );
			}
			break;
	}
}

