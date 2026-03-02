/****************************************************************************
 **
 ** File Name
 ** ---------
 **
 ** PT_OBJ.C
 **
 *****************************************************************************
 **
 ** Description
 ** -----------
 **
 ** This source module implements the Port Object.
 **
 *****************************************************************************
 */
/****************************************************************************
 **
 ** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
 **
 *****************************************************************************
 */
#include "CiComm.h"

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* communications device public interfaces		   */
#include "id.h" 		/* Identity Object public interfaces			   */
#include "mr.h" 		/* Message Router public interfaces 			   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   */
#include "um.h" 		/* UCMM interfaces (for rx packet pre-routing)	   */
#include "nv.h" 		/* Non-Volatile object public interfaces		   */

#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif

#include "pt.h" 		/* Port Object public interfaces				   */

#ifdef CD_SM_OBJECTS
#include "cn.h" 		/* ControlNet object specific					   */
#include "sm.h" 		/* SMAC ASIC public interfaces					   */
#endif

#ifdef CD_PC_OBJECTS
#include "pc.h" 		/* PC21Bus Backplane public interfaces			   */
#endif

#include "pt_obj.h" 	/* Port Object private interfaces				   */

/****************************************************************************
 **
 ** Public Globals
 **
 *****************************************************************************
 */
GS_MsgQueueType PT_xQid;
PT_PortDefType	PtPortDef[ CD_LAST_PORT ];

/****************************************************************************
 **
 ** Private Globals
 **
 *****************************************************************************
 */
UINT16							pt_iMaxInstance;
UINT8							pt_aPortSeg[ 20 ];

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const	GS_TaskSeedType 		pt_TaskSeed[] =
{
	{ CIP_TID_PT,	(GS_TaskFuncType)PT_ObjectTask, CIP_PRI_PT, CIP_STK_PT, "CIP_PT_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};
 */
GS_TaskSeedType 		pt_TaskSeed[] =
{
		{ CIP_TID_PT,	(GS_TaskFuncType)PT_ObjectTask, 0,		 	CIP_STK_PT, "CIP_PT_TASK"	},
		{ GS_TID_NULL,	NULL, 0, 0, ""	}
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_EventSeedType		pt_EventSeed[] =
{
		{ CIP_EID_PT_QUEUE, 		"CIP_PT_QUEUE_Event"		},
		{ GS_EID_NULL,	""	}
};

const UINT8		PT_ClassName[] = "Port";

/****************************************************************************
 **
 ** Private Services
 **
 *****************************************************************************
 */
/*---------------------------------------------------------------------------
 ** pt_PortToInstanceNum()
 **---------------------------------------------------------------------------
 */
UINT16	pt_PortToInstanceNum( UINT16 iPortNum )
{
	UINT16	i;

	for( i = 0 ; i < pt_iMaxInstance ; i++ )
	{
		if( PtPortDef[ i ].iPortNum == iPortNum )
		{
			return( i + 1 );
		}
	}
	return( 0 );
}

/*---------------------------------------------------------------------------
 ** pt_RxUnscheduledPacket()
 **---------------------------------------------------------------------------
 */
void	pt_RxUnscheduledPacket( CD_PacketTrrblType *Packet )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT8			bService;

	/*
	 ** We've received a request packet.
	 ** Is this a class or instance request, or something invalid.
	 */
	switch ( Packet->iInstance )
	{
	case 0:
		pt_ProcessClassRequest( Packet );
		GS_ReturnTrrblCombuf( Packet );
		break;

	default:
		if( Packet->iInstance <= pt_iMaxInstance )
		{
			pt_ProcessInstanceRequest( Packet );
			GS_ReturnTrrblCombuf( Packet );
		}
		else
		{
			pComBuf  = Packet->pComBuf;
			pIOI	 = CB_GetDataPtrComBuf( pComBuf );
			bService = pIOI->bService;
			CB_ClearComBuf( pComBuf );
			CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_CLASS_INSTANCE );
			GS_ReturnTrrblCombuf( Packet );
		}
		break;
	}
}

/*---------------------------------------------------------------------------
 ** pt_ProcessClassRequest()
 **---------------------------------------------------------------------------
 */
void	pt_ProcessClassRequest( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT8			bService;
	UINT16			iStatus;

	/*
	 ** Valid tribble/combuf. Pull out the essential information.
	 */
	pComBuf   = pTrrbl->pComBuf;
	pIOI	  = CB_GetDataPtrComBuf( pComBuf );
	bService  = pIOI->bService;

	/*
	 ** Class request. Get attribute all is the only thing supported.
	 */
	switch ( bService )
	{
	case CI_SC_GET_ATTR_SINGLE:
		if( ( iStatus = pt_ProcessGetAttrSingleClass( pTrrbl ) ) != CI_GRC_SUCCESS )
		{
			CB_ClearComBuf( pTrrbl->pComBuf );
		}
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, (UINT8)iStatus );
		break;

	case CI_SC_GET_ATTR_ALL://NSV3 Porting :: get attribute all
		if( (iStatus = pt_ProcessGetAttrAllClass( pTrrbl )) != CI_GRC_SUCCESS )
		{
			CB_ClearComBuf( pTrrbl->pComBuf );
		}
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, (UINT8)iStatus );
		break;

	default:
		/*
		 ** Unsupported request code. Return a bad reply header only.
		 */
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_SERVICE );
		break;
	}
}

/*---------------------------------------------------------------------------
 ** pt_ProcessGetAttrSingleClass()
 **---------------------------------------------------------------------------
 */
UINT16	pt_ProcessGetAttrSingleClass( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType				*pComBuf;
	UINT16						iAttribute;
	UINT16						iStatus;
	UINT16						*piLeAttribute;
	PT_LeAllPortsAttributeType	*pLeAllPorts;
	UINT16						i;

	/*
	 ** Find which attribute to get.
	 */
	if( ( iStatus = CI_ParseIoi( pTrrbl->pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		return( iStatus );
	}
	/*
	 ** Copy the attribute into the combuf.
	 */
	switch( iAttribute )
	{
	case PT_CA_REVISION:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_ExpandComBuf( pComBuf, sizeof( UINT16 ) );
		piLeAttribute = CB_GetDataPtrComBuf( pComBuf );
		*piLeAttribute = UC_iTOiLe( PT_REVISION );
		break;

	case PT_CA_MAX_INSTANCE:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_ExpandComBuf( pComBuf, sizeof( UINT16 ) );
		piLeAttribute = CB_GetDataPtrComBuf( pComBuf );
		*piLeAttribute = UC_iTOiLe( pt_iMaxInstance );
		break;

	case PT_CA_NUM_INSTANCE:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_ExpandComBuf( pComBuf, sizeof( UINT16 ) );
		piLeAttribute = CB_GetDataPtrComBuf( pComBuf );
		*piLeAttribute = UC_iTOiLe( pt_iMaxInstance );
		break;

	case PT_CA_ENTRY_PORT:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_ExpandComBuf( pComBuf, sizeof( UINT16 ) );
		piLeAttribute = CB_GetDataPtrComBuf( pComBuf );
		*piLeAttribute = UC_iTOiLe( pt_PortToInstanceNum( pTrrbl->iPort ) );
		break;

	case PT_CA_ALL_PORTS:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + ( sizeof( PT_LeAllPortsAttributeType ) * ( pt_iMaxInstance + 1 ) ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_ExpandComBuf( pComBuf, (sizeof( PT_LeAllPortsAttributeType ) * (pt_iMaxInstance + 1)) );
		pLeAllPorts = (PT_LeAllPortsAttributeType *)(CB_GetDataPtrComBuf( pComBuf ));
		pLeAllPorts->iLePortType	= UC_iTOiLe( 0 );
		pLeAllPorts->iLePortNum 	= UC_iTOiLe( 0 );
		pLeAllPorts++;
		for( i = 0 ; i < pt_iMaxInstance ; i++ )
		{
			pLeAllPorts->iLePortType	= UC_iTOiLe( PtPortDef[ i ].iPortType );
			pLeAllPorts->iLePortNum 	= UC_iTOiLe( PtPortDef[ i ].iPortNum );
			pLeAllPorts++;
		}
		break;

	default:
		iStatus = CI_GRC_UNDEFINED_ATTR;
		break;
	}
	return( iStatus );
}

/*---------------------------------------------------------------------------
 ** pt_ProcessInstanceRequest()
 **---------------------------------------------------------------------------
 */
void	pt_ProcessInstanceRequest( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT8			bService;
	UINT16			iStatus;

	/*
	 ** Valid tribble/combuf. Pull out the essential information.
	 */
	pComBuf   = pTrrbl->pComBuf;
	pIOI	  = CB_GetDataPtrComBuf( pComBuf );
	bService  = pIOI->bService;

	/*
	 ** Class request. Get attribute all is the only thing supported.
	 */
	switch ( bService )
	{
	case CI_SC_GET_ATTR_ALL:
		if( (iStatus = pt_ProcessGetAttrAllInstance( pTrrbl )) != CI_GRC_SUCCESS )
		{
			CB_ClearComBuf( pTrrbl->pComBuf );
		}
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, (UINT8)iStatus );
		break;

	case CI_SC_GET_ATTR_SINGLE:
		if( (iStatus = pt_ProcessGetAttrSingleInstance( pTrrbl )) != CI_GRC_SUCCESS )
		{
			CB_ClearComBuf( pTrrbl->pComBuf );
		}
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, (UINT8)iStatus );
		break;

	case CI_SC_SET_ATTR_SINGLE:// NSV3 Porting : support for CI_GRC_ATTR_NOT_SETTABLE(0x0e) and CI_GRC_UNDEFINED_ATTR(0x14) error codes
		if( (iStatus = pt_ProcessSetAttrSingleInstance( pTrrbl )) != CI_GRC_SUCCESS )
		{
			CB_ClearComBuf( pTrrbl->pComBuf );
		}
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, (UINT8)iStatus );
		break;

	default:
		/*
		 ** Unsupported request code. Return a bad reply header only.
		 */
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_SERVICE );
		break;
	}
}

/*---------------------------------------------------------------------------
 ** NSV3 Porting :: pt_ProcessGetAttrAllClass()
 **---------------------------------------------------------------------------
 */
UINT16 pt_ProcessGetAttrAllClass(CD_PacketTrrblType *pTrrbl)
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	UINT16						piLeAttribute;
	PT_LeAllPortsAttributeType	*pLeAllPorts;
	UINT16						i;

	pComBuf   = pTrrbl->pComBuf;

	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + (4*sizeof(UINT16)) + (sizeof( PT_LeInstanceAttributeType )* (pt_iMaxInstance + 1))  ) ) == NULL )
	{
		return( CI_GRC_NO_RESOURCE );
	}

	pTrrbl->pComBuf = pComBufNew;


	CB_ExpandComBuf( pComBufNew, (sizeof( PT_LeAllPortsAttributeType ) * (pt_iMaxInstance + 1)) );

	pLeAllPorts = (PT_LeAllPortsAttributeType *)(CB_GetDataPtrComBuf( pComBufNew ));
	pLeAllPorts->iLePortType	= UC_iTOiLe( 0 );
	pLeAllPorts->iLePortNum 	= UC_iTOiLe( 0 );
	pLeAllPorts++;
	for( i = 0 ; i < pt_iMaxInstance ; i++ )
	{
		pLeAllPorts->iLePortType	= UC_iTOiLe( PtPortDef[ i ].iPortType );
		pLeAllPorts->iLePortNum 	= UC_iTOiLe( PtPortDef[ i ].iPortNum );
		pLeAllPorts++;
	}

	piLeAttribute = UC_iTOiLe( pt_PortToInstanceNum( pTrrbl->iPort ) );
	CB_PrependComBuf( pComBufNew, &piLeAttribute, sizeof( UINT16 ) );

	piLeAttribute = UC_iTOiLe( pt_iMaxInstance );
	CB_PrependComBuf( pComBufNew, &piLeAttribute, sizeof( UINT16 ) );

	piLeAttribute = UC_iTOiLe( pt_iMaxInstance );
	CB_PrependComBuf( pComBufNew, &piLeAttribute, sizeof( UINT16 ) );

	piLeAttribute = UC_iTOiLe( PT_REVISION );
	CB_PrependComBuf( pComBufNew, &piLeAttribute, sizeof( UINT16 ) );


	return( CI_GRC_SUCCESS );

}


/*---------------------------------------------------------------------------
 ** pt_ProcessGetAttrAllInstance()
 **---------------------------------------------------------------------------
 */
UINT16	pt_ProcessGetAttrAllInstance( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	CI_IoiType					*pIOI;
	UINT8						bIOIsize;
	PT_LeInstanceAttributeType	sLeCAttrib;
	UINT16						iIndex;
	UINT16						iPathSize;

	iIndex = pTrrbl->iInstance - 1;

	/*
	 ** Valid tribble/combuf. Pull out the essential information.
	 */
	pComBuf   = pTrrbl->pComBuf;
	pIOI	  = CB_GetDataPtrComBuf( pComBuf );
	bIOIsize  = pIOI->bIoiSize;
	/*
	 ** If there is anything remaining in the IOI, we have a problem.
	 */
	if( bIOIsize != 0 )
	{
		return( CI_GRC_BAD_PATH );
	}
	iPathSize = CI_PhyMacToNetworkId( PtPortDef[ iIndex ].iPortNum, CD_p[ PtPortDef[ iIndex ].iPortNum ].lMacId, &pt_aPortSeg[ 0 ] );
	/*
	 ** Attempt to get a combuf big enough for the attribute data.
	 ** Reply with an error if we fail.
	 ** Connect the new combuf to the request tribble if we succeed.
	 */
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( PT_LeInstanceAttributeType ) + ( PtPortDef[ iIndex ].bNameSize + 1 ) + iPathSize ) ) == NULL )
	{
		return( CI_GRC_NO_RESOURCE );
	}
	pTrrbl->pComBuf = pComBufNew;


	CB_PrependComBuf( pComBufNew, &pt_aPortSeg[0], iPathSize );
	CB_PrependComBuf( pComBufNew, PtPortDef[ iIndex ].pbName, PtPortDef[ iIndex ].bNameSize );
	CB_PreSetComBuf( pComBufNew, PtPortDef[ iIndex ].bNameSize );
	/*
	 ** Fill in the class attribute data and prepend a reply header.
	 */
	sLeCAttrib.iLePortType = UC_iTOiLe( PtPortDef[ iIndex ].iPortType );
	sLeCAttrib.iLePortNum  = UC_iTOiLe( PtPortDef[ iIndex ].iPortNum );
	sLeCAttrib.iLePathSize = UC_iTOiLe( CD_PORT_OBJ_PATH_SIZE >> 1 );

	CB_PrependComBuf( pComBufNew, &PtPortDef[ iIndex ].iPath[ 0 ], CD_PORT_OBJ_PATH_SIZE );
	CB_PrependComBuf( pComBufNew, &sLeCAttrib.iLePathSize, sizeof( sLeCAttrib.iLePortType ) );
	CB_PrependComBuf( pComBufNew, &sLeCAttrib.iLePortNum, sizeof( sLeCAttrib.iLePortType ) );
	CB_PrependComBuf( pComBufNew, &sLeCAttrib.iLePortType, sizeof( sLeCAttrib.iLePortType ) );

	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
 ** pt_ProcessGetAttrSingleInstance()
 **---------------------------------------------------------------------------
 */
UINT16	pt_ProcessGetAttrSingleInstance( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	UINT16			iAttribute;
	UINT16			iStatus;
	UINT16			*piLeAttribute;
	UINT16			iIndex;
	UINT16			iPathSize;

	iIndex = pTrrbl->iInstance - 1;

	/*
	 ** Find which attribute to get.
	 */
	if( ( iStatus = CI_ParseIoi( pTrrbl->pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		return( iStatus );
	}
	/*
	 ** Copy the attribute into the combuf.
	 */
	switch( iAttribute )
	{
	case PT_IA_PORT_TYPE:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_ExpandComBuf( pComBuf, sizeof( UINT16 ) );
		piLeAttribute = CB_GetDataPtrComBuf( pComBuf );
		*piLeAttribute = UC_iTOiLe( PtPortDef[ iIndex ].iPortType );
		break;

	case PT_IA_PORT_NUM:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_ExpandComBuf( pComBuf, sizeof( UINT16 ) );
		piLeAttribute = CB_GetDataPtrComBuf( pComBuf );
		*piLeAttribute = UC_iTOiLe( PtPortDef[ iIndex ].iPortNum );
		break;

	case PT_IA_PORT_OBJECT:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) + CD_PORT_OBJ_PATH_SIZE ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_PrependComBuf( pComBuf, &PtPortDef[ iIndex ].iPath[ 0 ], CD_PORT_OBJ_PATH_SIZE );
		CB_ExpandComBuf( pComBuf, sizeof( UINT16 ) );
		piLeAttribute = CB_GetDataPtrComBuf( pComBuf );
		*piLeAttribute = UC_iTOiLe( CD_PORT_OBJ_PATH_SIZE >> 1 );
		break;

	case PT_IA_PORT_NAME:
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + ( PtPortDef[ iIndex ].bNameSize + 1 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_PrependComBuf( pComBuf, PtPortDef[ iIndex ].pbName, PtPortDef[ iIndex ].bNameSize );
		CB_PreSetComBuf( pComBuf, PtPortDef[ iIndex ].bNameSize );
		break;

	case PT_IA_NODE_ADDRESS:
		iPathSize = CI_PhyMacToNetworkId( PtPortDef[ iIndex ].iPortNum, CD_p[ PtPortDef[ iIndex ].iPortNum ].lMacId, &pt_aPortSeg[ 0 ] );
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + iPathSize ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_PrependComBuf( pComBuf, &pt_aPortSeg[ 0 ], iPathSize );
		break;

	case PT_IA_PORT_ROUT://NSV3 Porting : attr 10 , port routing,revision 2
		if( ( pComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT32 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBuf;
		CB_PrependComBuf( pComBuf, &PtPortDef[ iIndex ].port_rout, sizeof( UINT32 ) );
		break;

	default:
		iStatus = CI_GRC_UNDEFINED_ATTR;
		break;
	}
	return( iStatus );
}
//=============================================================
//NSV3 Porting : pt_ProcessSetAttrSingleInstance()
//=============================================================
UINT16	pt_ProcessSetAttrSingleInstance( CD_PacketTrrblType *pTrrbl )
{
	UINT16						iStatus;
	UINT16						iAttribute;

	if( ( iStatus = CI_ParseIoi( pTrrbl->pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		return( iStatus );
	}
	switch( iAttribute )
	{
	case PT_CA_REVISION:
		iStatus =  CI_GRC_ATTR_NOT_SETTABLE;
		break;

	case PT_IA_PORT_NUM:
		iStatus =  CI_GRC_ATTR_NOT_SETTABLE;
		break;

	case PT_IA_PORT_OBJECT:
		iStatus =  CI_GRC_ATTR_NOT_SETTABLE;
		break;

	case PT_IA_PORT_NAME:
		iStatus =  CI_GRC_ATTR_NOT_SETTABLE;
		break;

	case PT_IA_NODE_ADDRESS:
		iStatus =  CI_GRC_ATTR_NOT_SETTABLE;
		break;

	case PT_IA_PORT_ROUT:
		iStatus =  CI_GRC_ATTR_NOT_SETTABLE;
		break;

	default:
		iStatus = CI_GRC_UNDEFINED_ATTR;
		break;
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return iStatus;
#endif
}

/****************************************************************************
 **
 ** Public Services
 **
 *****************************************************************************
 */
/*---------------------------------------------------------------------------
 ** PT_ObjectTask()
 **---------------------------------------------------------------------------
 */
TASKRETURN	PT_ObjectTask( TASKPARAM )
{
	pt_upsTrrblType upsTrrbl;

	/*
	 ** Register ourselves with the message router.
	 */
	upsTrrbl.Register				= GS_NewTrrbl( MR_RegistrationTrrblType );
	upsTrrbl.Register->eRequest 	= TREQ_REGISTER_OBJECT;
	upsTrrbl.Register->iClass		= PT_CLASS_NUMBER;
	upsTrrbl.Register->pParam		= (void *)PT_xQid;
	upsTrrbl.Register->pFunc		= NULL;
	upsTrrbl.Register->iClassNameLength	= PT_CLASSNAME_LENGTH;
	upsTrrbl.Register->pClassName		= &PT_ClassName[0];
	GS_PutMsgQueue( MR_xQid, upsTrrbl.Register );

	/*
	 ** Process request tribbles one at a time (in an endless task loop).
	 */

	while ( 1 )
	{
		/*
		 ** Process tribbles one at a time.
		 ** Make sure we've gotten an expected tribble.
		 */
		GS_MeasurePoint( CIP_TID_PT, 0xFF );
		upsTrrbl.Generic = GS_TakeMsgQueue( PT_xQid );
		GS_MeasurePoint( CIP_TID_PT, 0x00 );
		switch ( upsTrrbl.Generic->eRequest )
		{
		case TREQ_RX_UNSCHEDULED_PACKET:
		case TREQ_MR_UNSCHEDULED_PACKET:
			/*
			 ** Unscheduled packet received. Just fall through to the packet processing code.
			 */
			pt_RxUnscheduledPacket( upsTrrbl.Packet );
			break;
		}
	}
}

/*---------------------------------------------------------------------------
 ** PT_Init()
 **---------------------------------------------------------------------------
 */
void	PT_Init( AB_ParamType nParam )
{
	UINT16			i;
	PT_PortDefType	*pPtPortDef;

	switch( nParam )
	{
	case AB_CREATE_RESOURCE:
		/*
		 ** Create the task.
		 */
		for( i = 0 ; pt_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
		{
			GS_CreateTask( &pt_TaskSeed[ i ] );
			AB_Wdt();
		}
		/*
		 ** Create the event.
		 */
		for( i = 0 ; pt_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
		{
			GS_CreateEvent( pt_EventSeed[ i ].xEid, pt_EventSeed[ i ].pName );
			AB_Wdt();
		}
		break;

	case AB_INIT_RESOURCE:
		pt_iMaxInstance = 0;

#ifdef	CD_SM_OBJECTS
		pPtPortDef = &PtPortDef[ pt_iMaxInstance++ ];
		pPtPortDef->iPortType	= CD_CONTROLNET_TYPE;
		pPtPortDef->iPortNum	= CD_CONTROLNET_PORT;
		pPtPortDef->bNameSize	= CD_CONTROLNET_NAME_SIZE;
		pPtPortDef->pbName		= (UINT8 *)CD_CONTROLNET_NAME;
		pPtPortDef->iPath[0]	= 0x20;
		pPtPortDef->iPath[1]	= CD_CONTROLNET_CLASS;
		pPtPortDef->iPath[2]	= 0x24;
		pPtPortDef->iPath[3]	= 0x01;
#endif
#ifdef	CD_PC_OBJECTS
		pPtPortDef = &PtPortDef[ pt_iMaxInstance++ ];
		pPtPortDef->iPortType	= CD_PC21BUS_TYPE;
		pPtPortDef->iPortNum	= CD_PC21BUS_PORT;
		pPtPortDef->bNameSize	= CD_PC21BUS_NAME_SIZE;
		pPtPortDef->pbName		= (UINT8 *)CD_PC21BUS_NAME;
		pPtPortDef->iPath[0]	= 0x20;
		pPtPortDef->iPath[1]	= CD_PC21BUS_CLASS;
		pPtPortDef->iPath[2]	= 0x24;
		pPtPortDef->iPath[3]	= 0x01;
#endif
#ifdef	CD_EN_OBJECTS
		pPtPortDef = &PtPortDef[ pt_iMaxInstance++ ];
		pPtPortDef->iPortType	= CD_ETHERNET_TYPE;
		pPtPortDef->iPortNum	= CD_ETHERNET_PORT;
		pPtPortDef->bNameSize	= CD_ETHERNET_NAME_SIZE;
		pPtPortDef->pbName		= (UINT8 *)CD_ETHERNET_NAME;
		pPtPortDef->iPath[0]	= 0x20;
		pPtPortDef->iPath[1]	= CD_ETHERNET_CLASS;
		pPtPortDef->iPath[2]	= 0x24;
		pPtPortDef->iPath[3]	= 0x01;
		pPtPortDef->port_rout   = 0x00000000UL;
#endif
#ifdef	CD_SL_OBJECTS
		pPtPortDef = &PtPortDef[ pt_iMaxInstance++ ];
		pPtPortDef->iPortType	= CD_SERIAL_USB_TYPE;
		pPtPortDef->iPortNum	= CD_SERIAL_USB_PORT;
		pPtPortDef->bNameSize	= CD_SERIAL_USB_NAME_SIZE;
		pPtPortDef->pbName		= (UINT8 *)CD_SERIAL_USB_NAME;
		pPtPortDef->iPath[0]	= 0x20;
		pPtPortDef->iPath[1]	= CD_SERIAL_USB_CLASS;
		pPtPortDef->iPath[2]	= 0x24;
		pPtPortDef->iPath[3]	= 0x01;

		pPtPortDef = &PtPortDef[ pt_iMaxInstance++ ];
		pPtPortDef->iPortType	= CD_SERIAL_232_TYPE;
		pPtPortDef->iPortNum	= CD_SERIAL_232_PORT;
		pPtPortDef->bNameSize	= CD_SERIAL_232_NAME_SIZE;
		pPtPortDef->pbName		= (UINT8 *)CD_SERIAL_232_NAME;
		pPtPortDef->iPath[0]	= 0x20;
		pPtPortDef->iPath[1]	= CD_SERIAL_232_CLASS;
		pPtPortDef->iPath[2]	= 0x24;
		pPtPortDef->iPath[3]	= 0x01;
#endif
#ifdef	CD_GN_OBJECTS
		pPtPortDef = &PtPortDef[ pt_iMaxInstance++ ];
		pPtPortDef->iPortType	= CD_DEVICENET_TYPE;
		pPtPortDef->iPortNum	= CD_GENERAL_PORT;
		pPtPortDef->bNameSize	= CD_DEVICENET_NAME_SIZE;
		pPtPortDef->pbName		= (UINT8 *)CD_DEVICENET_NAME;
		pPtPortDef->iPath[0]	= 0x20;
		pPtPortDef->iPath[1]	= CD_GENERAL_CLASS;
		pPtPortDef->iPath[2]	= 0x24;
		pPtPortDef->iPath[3]	= 0x01;
#endif
		PT_xQid = GS_NewTskMsg( CIP_TID_PT, CIP_EID_PT_QUEUE );
		break;

	case AB_START_TASK:
		for( i = 0 ; pt_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
		{
			GS_StartTask( &pt_TaskSeed[ i ], NULL );
			AB_Wdt();
		}
		break;
	}
}

