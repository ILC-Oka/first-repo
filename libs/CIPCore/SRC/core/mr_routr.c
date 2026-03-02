/****************************************************************************
**
** File Name
** ---------
**
** MR_ROUTR.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module contains the Message Router object code.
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

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* communications device public interfaces		   */
#include "mr.h" 		/* Message Router public interfaces 			   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   */

#include "mr_routr.h"	/* Message Router private interfaces			   */
#include "mg.h"

#include <stdio.h>
#include <string.h>

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Public data
**
*****************************************************************************
*/
GS_MsgQueueType  MR_xQid;

/****************************************************************************
**
** Private data
**
*****************************************************************************
*/
mr_DataType 					mr_s;
mr_ServiceRecType				mr_ServiceRec[ MR_MAX_SERVICE_TRANS_RECS ];
UINT16							mr_ComplexRespBuff[ CD_MAX_UNSCHEDULED_DATA_SIZE >> 1 ];

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const	GS_TaskSeedType 		mr_TaskSeed[] =
{
	{ CIP_TID_MR,	(GS_TaskFuncType)MR_ObjectTask, CIP_PRI_MR, CIP_STK_MR, "CIP_MR_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};
*/
GS_TaskSeedType 		mr_TaskSeed[] =
{
	{ CIP_TID_MR,	(GS_TaskFuncType)MR_ObjectTask, 0,			CIP_STK_MR, "CIP_MR_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_EventSeedType		mr_EventSeed[] =
{
	{ CIP_EID_MR_QUEUE, 		"CIP_MR_QUEUE_Event"		},
	{ GS_EID_NULL,	""	}
};

const	GS_SemaphoreSeedType	mr_SemaphoreSeed[] =
{
	{ CIP_SID_MR_ROUTING_TBL,	"CIP_MR_ROUTING_TBL_Sem"	},
	{ GS_SID_NULL,	""	}
};

const UINT8		MR_ClassName[] = "Message_Router";

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** mr_RegisterObject()
**---------------------------------------------------------------------------
*/
void	mr_RegisterObject( MR_RegistrationTrrblType *pTrrbl )
{
	mr_RoutingTableEntryType	*pEntry;
//	BOOL8						fRet = FALSE;
//	UINT16						iClass;

	pTrrbl->eStatus = NA_SUCCESS;
	/*
	** Make sure the routing table will not overflow with the next object registration
	** (remember, applications are allowed to register their own objects).
	*/

	if( mr_s.iObjects >= MR_MAX_OBJECTS )
	{
		pTrrbl->eStatus = MR_OBJECT_PREVIOUSLY_REGISTERED;
	}
	else
	{
		if( mr_Lookup( pTrrbl->iClass ) == NULL )
		{
			if( pTrrbl->iClassNameLength <= MR_CLASS_NAME_LENGTH_MAX )
			{
				pEntry = mr_LookupByClassName( (UINT32)pTrrbl->iClassNameLength, pTrrbl->pClassName );
				if( pEntry == NULL )
				{
					/*
					** Put the new entry at the end of the table.
					*/
					pEntry = &mr_s.asRoutingTable[ mr_s.iObjects ];
					pEntry->iClass				= pTrrbl->iClass;
					pEntry->pFunc					= pTrrbl->pFunc;
					pEntry->pParam				= pTrrbl->pParam;
					pEntry->iMessageSize		= CD_MAX_UNSCHEDULED_DATA_SIZE;
					pEntry->iClassNameLength	= pTrrbl->iClassNameLength;
					pEntry->pClassName			= pTrrbl->pClassName;
					/*
					** Bump the registered object count.
					*/
					mr_s.iObjects++;
				}
				else
				{
					pTrrbl->eStatus = MR_OBJECT_PREVIOUSLY_REGISTERED;
				}
			}
			else
			{
				pTrrbl->eStatus = MR_BAD_CLASSNAME_LENGTH;
			}
		}
		else
		{
			/*
			** Complain if this object and instance are already in the routing table.
			*/
			pTrrbl->eStatus = MR_OBJECT_PREVIOUSLY_REGISTERED;
		}
	}
}

/*---------------------------------------------------------------------------
** mr_RegisterLargeObject()
**---------------------------------------------------------------------------
*/
void	mr_RegisterLargeObject( MR_RegistrationTrrblType *pTrrbl )
{
	mr_RoutingTableEntryType	*pEntry;
//	BOOL8						fRet = FALSE;
//	UINT16						iClass;

	pTrrbl->eStatus = NA_SUCCESS;
	/*
	** Make sure the routing table will not overflow with the next object registration
	** (remember, applications are allowed to register their own objects).
	*/

	if( mr_s.iObjects >= MR_MAX_OBJECTS )
	{
		pTrrbl->eStatus = MR_OBJECT_PREVIOUSLY_REGISTERED;
	}
	else
	{
		if( mr_Lookup( pTrrbl->iClass ) == NULL )
		{
			if( pTrrbl->iClassNameLength <= MR_CLASS_NAME_LENGTH_MAX )
			{
				pEntry = mr_LookupByClassName( (UINT32)pTrrbl->iClassNameLength, pTrrbl->pClassName );
				if( pEntry == NULL )
				{
					/*
					** Put the new entry at the end of the table.
					*/
					pEntry = &mr_s.asRoutingTable[ mr_s.iObjects ];
					pEntry->iClass				= pTrrbl->iClass;
					pEntry->pFunc					= pTrrbl->pFunc;
					pEntry->pParam				= pTrrbl->pParam;
					pEntry->iMessageSize		= pTrrbl->iMessageSize;
					pEntry->iClassNameLength	= pTrrbl->iClassNameLength;
					pEntry->pClassName			= pTrrbl->pClassName;
					/*
					** Bump the registered object count.
					*/
					mr_s.iObjects++;
				}
				else
				{
					pTrrbl->eStatus = MR_OBJECT_PREVIOUSLY_REGISTERED;
				}
			}
			else
			{
				pTrrbl->eStatus = MR_BAD_CLASSNAME_LENGTH;
			}
		}
		else
		{
			/*
			** Complain if this object and instance are already in the routing table.
			*/
			pTrrbl->eStatus = MR_OBJECT_PREVIOUSLY_REGISTERED;
		}
	}
}

/*---------------------------------------------------------------------------
** mr_DeRegisterObject()
**---------------------------------------------------------------------------
*/
void	mr_DeRegisterObject( MR_RegistrationTrrblType *pTrrbl )
{
	mr_RoutingTableEntryType	*pEntry;
	mr_RoutingTableEntryType	*pLastEntry;

	pTrrbl->eStatus = NA_SUCCESS;
	/*
	** Find the entry in the table.
	*/
	if( ( pEntry = mr_Lookup( pTrrbl->iClass ) ) != NULL )
	{
		/*
		** Found the entry.
		** Move the last table entry into its place if this is not the last table entry.  Fixed entries insure the table
		** will never be made completely empty.
		*/
		if( pEntry != ( pLastEntry = &mr_s.asRoutingTable[ mr_s.iObjects - 1 ] ) )
		{
			*pEntry = *pLastEntry;
		}
		/*
		** Bump the registered object count.
		*/
		mr_s.iObjects--;
	}
	else
	{
		pTrrbl->eStatus = MR_OBJECT_UNREGISTERD;
	}
}

/*---------------------------------------------------------------------------
** mr_Lookup()
**---------------------------------------------------------------------------
*/
mr_RoutingTableEntryType *mr_Lookup( UINT16 iClass )
{
	UINT16						i;
	mr_RoutingTableEntryType	*pEntry;

	/*
	** Set up to scan the entire object table.
	*/
	pEntry = &mr_s.asRoutingTable[ 0 ];

	for( i = mr_s.iObjects; i > 0; i-- )
	{
		/*
		** Look for a class match.
		*/
		if( pEntry->iClass == iClass )
		{
			return( pEntry );
		}
		/*
		** Next entry in the routing table.
		*/
		pEntry++;
	}
	/*
	** Not found. Return in defeat.
	*/
	return( NULL );
}

/*---------------------------------------------------------------------------
** mr_LookupByClassName()
**---------------------------------------------------------------------------
*/
mr_RoutingTableEntryType *mr_LookupByClassName( UINT32 lClassNameLength, const UINT8* pClassName )
{
	BOOL8						fRet = FALSE;
	mr_RoutingTableEntryType	*pEntry;
	UINT16						iObjectsCount;

	/*
	** Set up to scan the entire object table.
	*/
	pEntry = &mr_s.asRoutingTable[ 0 ];
	for( iObjectsCount = mr_s.iObjects; iObjectsCount > 0; iObjectsCount-- )
	{
		/*
		** Look for a class name match.
		*/
		if( (UINT32)pEntry->iClassNameLength == lClassNameLength )
		{
			fRet = UC_CompareMem( (UINT8*)pClassName, (UINT8*)pEntry->pClassName, pEntry->iClassNameLength );
			if( fRet == TRUE )
			{
				return( pEntry );
			}
		}
		/*
		** Next entry in the routing table.
		*/
		pEntry++;
	}
	return( NULL );
}

/*---------------------------------------------------------------------------
** mr_RouteRequest()
**---------------------------------------------------------------------------
*/
void	mr_RouteRequest( CD_PacketTrrblType *pTrrbl )
{
	UINT16						iClass;
	UINT16						iInstance;
	CI_GoodReplyHeaderType		*pReply;
	UINT8						bService;
	UINT8						bStatus;
	UINT16						iObjStatus;
	mr_RoutingTableEntryType	*pEntry;
	UINT16						iExplicitSize;
	CI_KeyType 					sKey;
	BOOL8 						isEleKeyFound;
	BOOL8 						validateResult;

	bStatus = CI_ParseElectronicKey( pTrrbl->pComBuf, &sKey, &isEleKeyFound );
	if( bStatus == CI_GRC_SUCCESS )
	{
		if( isEleKeyFound )
		{
			validateResult = CM_ValidateKey( &sKey, &iObjStatus );
			if( !validateResult )
			{
				pReply	 = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
				bService = pReply->bService;
				CB_ClearComBuf( pTrrbl->pComBuf );
				CI_PrependReplyHeaderExt( pTrrbl->pComBuf, bService, CI_GRC_BAD_KEY_IN_PATH, iObjStatus );
				/*
				** Unroutable. Return the tribble back to the sender.
				*/
				pTrrbl->eStatus = MR_UNROUTABLE_PACKET;
				GS_ReturnTrrblCombuf( pTrrbl );
				return;
			}
		}
	}
	else
	{
		pReply	 = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
		bService = pReply->bService;
		CB_ClearComBuf( pTrrbl->pComBuf );
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, bStatus );
		/*
		** Unroutable. Return the tribble back to the sender.
		*/
		pTrrbl->eStatus = MR_UNROUTABLE_PACKET;
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}

	iExplicitSize = CB_GetDataSizeComBuf( pTrrbl->pComBuf );
	/*
	** Parse the class & instance from the IOI.
	** Use that to route the message.
	*/
	if( ( bStatus = CI_ParseIoi( pTrrbl->pComBuf, &iClass, &iInstance ) ) == CI_GRC_SUCCESS )
	{
		/*
		** See if the class and instance are in the table.
		*/
		if( ( pEntry = mr_Lookup( iClass ) ) != NULL )
		{
			if ( pEntry->iMessageSize >= iExplicitSize )
			{
				/*
				** Entry found in router table.
				** Stuff the class and instance in the trrbl.
				** Route the message and return NULL (no error).
				*/
				pTrrbl->iClass	  = iClass;
				pTrrbl->iInstance = iInstance;
				if( ( pTrrbl->iClass == MR_CLASS_NUMBER ) && ( pTrrbl->eRequest == TREQ_MR_UNSCHEDULED_PACKET ) )
				{
					mr_UnscheduledPacketReq( pTrrbl );
					pTrrbl->eStatus = MR_UNROUTABLE_PACKET;
					GS_ReturnTrrblCombuf( pTrrbl );
				}
				if( pEntry->pFunc == NULL )
				{
					GS_PutMsgQueue( (GS_MsgQueueType)pEntry->pParam, pTrrbl );
				}
				else
				{
					( pEntry->pFunc )( pEntry->pParam, (GS_TrrblType *)pTrrbl );
				}
				return;
			}
			else
			{
				bStatus = CI_GRC_REQUEST_TOO_LARGE;
			}
		}
		else
		{
			bStatus = CI_GRC_BAD_CLASS_INSTANCE;
		}
	}

	pReply	 = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
	bService = pReply->bService;
	CB_ClearComBuf( pTrrbl->pComBuf );
	CI_PrependReplyHeader( pTrrbl->pComBuf, bService, bStatus );
	/*
	** Unroutable. Return the tribble back to the sender.
	*/
	pTrrbl->eStatus = MR_UNROUTABLE_PACKET;
	GS_ReturnTrrblCombuf( pTrrbl );
}

/*---------------------------------------------------------------------------
** mr_ResponseComplexService()
**---------------------------------------------------------------------------
*/
void	mr_ResponseComplexService( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType			*pComBuf;
	UINT16					iRespSize;
	CI_GoodReplyHeaderType	*pReply;

	pComBuf 	= pTrrbl->pComBuf;
	iRespSize	= CB_GetDataSizeComBuf( pComBuf );
	if( ( mr_s.sCurrentRec.lRespSize + (UINT32)iRespSize ) > CD_MAX_UNSCHEDULED_DATA_SIZE )
	{
		CB_DeleteComBuf( pComBuf );
		mr_CompleteComplexService( CI_GRC_RESPONSE_TOO_LARGE );
		return;
	}
	UC_CopyMem( mr_s.sCurrentRec.pbDataSet, (UINT8 *)CB_GetDataPtrComBuf( pComBuf ), iRespSize );
	pReply = (CI_GoodReplyHeaderType *)CB_GetDataPtrComBuf( pComBuf );
	if( pReply->bGenStatus != CI_GRC_SUCCESS )
	{
		( (CI_GoodReplyHeaderType *)&mr_ComplexRespBuff[ 0 ] )->bGenStatus = CI_GRC_SERVICE_ERROR;
	}
	CB_DeleteComBuf( pComBuf );
	mr_s.sCurrentRec.pbDataSet		+= iRespSize;
	mr_s.sCurrentRec.lRespSize		+= iRespSize;
	mr_s.sCurrentRec.lRespDataSize	+= iRespSize;
	mr_s.sCurrentRec.iActiveIndex++;
	if( mr_s.sCurrentRec.iActiveIndex < mr_s.sCurrentRec.iNumService )
	{
		mr_s.sCurrentRec.piOffsSet++;
		*mr_s.sCurrentRec.piOffsSet = UC_iTOiLe( ( UINT16 )mr_s.sCurrentRec.lRespDataSize );
	}
	mr_IssueComplexService();
}

/*---------------------------------------------------------------------------
** mr_InitComplexService()
**---------------------------------------------------------------------------
*/
void	mr_InitComplexService( mr_ServiceRecType *pReq	)
{
	CB_ComBufType			*pComBuf;
	UINT16					iNumService;
	UINT32					lOffs;
	CI_GoodReplyHeaderType	*pReply;

	pComBuf = pReq->Packet->pComBuf;
	iNumService = *( (UINT16 *)CB_GetDataPtrComBuf( pComBuf ) );
	UC_iTOiLeSET( iNumService );
	lOffs = sizeof( UINT16 ) + ( sizeof( UINT16 ) * iNumService );

	mr_s.sCurrentRec.iNumService	= iNumService;
	mr_s.sCurrentRec.iActiveIndex	= 0;
	mr_s.sCurrentRec.pRec			= pReq;
	mr_s.sCurrentRec.pbDataGet		= (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + lOffs );
	mr_s.sCurrentRec.pbDataSet		= (UINT8 *)( (UINT32)&mr_ComplexRespBuff[ 0 ] + sizeof( CI_GoodReplyHeaderType ) + lOffs );
	mr_s.sCurrentRec.piOffsGet		= (UINT16 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + sizeof( UINT16 ) );
	mr_s.sCurrentRec.piOffsSet		= (UINT16 *)( (UINT32)&mr_ComplexRespBuff[ 0 ] + sizeof( CI_GoodReplyHeaderType ) + sizeof( UINT16 ) );
	mr_s.sCurrentRec.lRespSize		= lOffs + sizeof( CI_GoodReplyHeaderType );
	mr_s.sCurrentRec.lReqDataSize	= ( UINT32 )CB_GetDataSizeComBuf( pComBuf ) - lOffs;
	mr_s.sCurrentRec.lRespDataSize	= 0;

	pReply = (CI_GoodReplyHeaderType *)&mr_ComplexRespBuff[ 0 ];
	pReply->bService		= MR_SC_COMPLEX_SERVICE | CI_SC_REPLY_MASK;
	pReply->bIoiSize		= 0;
	pReply->bGenStatus		= CI_GRC_SUCCESS;
	pReply->bObjStatusSize	= 0;

	*( mr_s.sCurrentRec.piOffsSet - 1 ) = UC_iTOiLe( iNumService );
	*( mr_s.sCurrentRec.piOffsSet ) 	= 0;

	*( mr_s.ObjReqPacket ) = *( pReq->Packet );
	mr_s.ObjReqPacket->eRequest 	= TREQ_MR_UNSCHEDULED_PACKET;
	mr_s.ObjReqPacket->xReturnQueue = MR_xQid;
}

/*---------------------------------------------------------------------------
** mr_CompleteComplexService()
**---------------------------------------------------------------------------
*/
void	mr_CompleteComplexService( UINT16 iGrc )
{
	CB_ComBufType		*pAnsComBuf;
	CD_PacketTrrblType	*pTrrbl;
	mr_ServiceRecType	*pReq;
	UINT16				*pi;

	pReq	= mr_s.sCurrentRec.pRec;
	pTrrbl	= pReq->Packet;
	if( iGrc == CI_GRC_SUCCESS )
	{
		if( ( pAnsComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + mr_s.sCurrentRec.lRespSize ) ) == NULL )
		{
			CB_ClearComBuf( pTrrbl->pComBuf );
			CI_PrependReplyHeader( pTrrbl->pComBuf, MR_SC_COMPLEX_SERVICE, CI_GRC_NO_RESOURCE );
			GS_ReturnTrrblCombuf( pTrrbl );
		}
		else
		{
			CB_DeleteComBuf( pTrrbl->pComBuf );
			pTrrbl->pComBuf = pAnsComBuf;
			CB_ExpandComBuf( pAnsComBuf, mr_s.sCurrentRec.lRespSize );
			CB_WordAlignComBuf( pAnsComBuf, FALSE );
			pi = (UINT16 *)CB_GetDataPtrComBuf( pAnsComBuf );
			UC_CopyMemWords( pi, &mr_ComplexRespBuff[ 0 ], ( mr_s.sCurrentRec.lRespSize + 1 ) >> 1 );
			GS_ReturnTrrblCombuf( pTrrbl );
		}
	}
	else
	{
		CB_ClearComBuf( pTrrbl->pComBuf );
		CI_PrependReplyHeader( pTrrbl->pComBuf, MR_SC_COMPLEX_SERVICE, iGrc );
		GS_ReturnTrrblCombuf( pTrrbl );
	}
	pReq->pNext 	= mr_s.psFreeRecs;
	mr_s.psFreeRecs = pReq;

	mr_s.sCurrentRec.pRec = NULL;
	pReq = mr_s.psActiveRecs;
	if( ( pReq = pReq->pNext ) == mr_s.psActiveRecs )
	{
		return;
	}
	LQ_RemoveDoubleLinkQueue( pReq );
	mr_InitComplexService( pReq );
	GS_PutMsgQueueBits( MR_xQid, 0x01 );
	return;
}

/*---------------------------------------------------------------------------
** mr_IssueComplexService()
**---------------------------------------------------------------------------
*/
void	mr_IssueComplexService( void )
{
	UINT16			iOffs;
	UINT32			lDataSize;
	CB_ComBufType	*pComBuf;
	UINT8			*pb;

	if( mr_s.sCurrentRec.iActiveIndex >= mr_s.sCurrentRec.iNumService )
	{
		mr_CompleteComplexService( CI_GRC_SUCCESS );
		return;
	}
	iOffs = UC_iTOiLe( *mr_s.sCurrentRec.piOffsGet );
	if( ( mr_s.sCurrentRec.iActiveIndex + 1 ) >= mr_s.sCurrentRec.iNumService )
	{
		lDataSize = mr_s.sCurrentRec.lReqDataSize;
	}
	else
	{
		lDataSize = ( UINT32 )( UC_iTOiLe( *( mr_s.sCurrentRec.piOffsGet + 1 ) ) - iOffs );
	}
	if( ( pComBuf = CB_NewComBuf( lDataSize ) ) == NULL )
	{
		mr_CompleteComplexService( CI_GRC_NO_RESOURCE );
		return;
	}
	CB_ExpandComBuf( pComBuf, lDataSize );
	CB_WordAlignComBuf( pComBuf, FALSE );
	pb = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
	UC_CopyMem( pb, mr_s.sCurrentRec.pbDataGet, lDataSize );

	mr_s.sCurrentRec.piOffsGet++;
	mr_s.sCurrentRec.pbDataGet += lDataSize;
	mr_s.sCurrentRec.lReqDataSize -= lDataSize;

	mr_s.ObjReqPacket->pComBuf = pComBuf;
	mr_RouteRequest( mr_s.ObjReqPacket );
}

/*---------------------------------------------------------------------------
** mr_ComplexServiceProc()
**---------------------------------------------------------------------------
*/
BOOL8	mr_ComplexServiceProc( CD_PacketTrrblType *pTrrbl, UINT16 *pGrc )
{
	CB_ComBufType		*pComBuf;
	CI_IoiType			*pIOI;
	UINT16				iReqSize;
	UINT16				iNumService;
	mr_ServiceRecType	*pReq;
	UINT16				i;
	UINT16				iOffs, iPreOffs;
	UINT16				*pi;

	pComBuf   = pTrrbl->pComBuf;
	pIOI	  = CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		*pGrc = CI_GRC_BAD_PATH;
		return( FALSE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		*pGrc = CI_GRC_CONFIG_TOO_SMALL;
		return( FALSE );
	}
	pi = (UINT16 *)CB_GetDataPtrComBuf( pComBuf );
	iNumService = *( pi );
	UC_iTOiLeSET( iNumService );
	if( !iNumService )
	{
		*pGrc = CI_GRC_BAD_DATA;
		return( FALSE );
	}
	if( iReqSize < ( sizeof( UINT16 ) + ( ( sizeof( UINT16 ) + sizeof( UINT8 ) + sizeof( UINT8 ) ) * iNumService ) ) )
	{
		*pGrc = CI_GRC_CONFIG_TOO_SMALL;
		return( FALSE );
	}
	pi++;
	iPreOffs = 0;
	for( i = 0 ; i < iNumService ; i++ )
	{
		iOffs = UC_iTOiLe( *( pi ) );
		if( ( i == 0 ) && ( iOffs != 0 ) )
		{
			*pGrc = CI_GRC_BAD_DATA;
			return( FALSE );
		}
		if( iPreOffs > iOffs )
		{
			*pGrc = CI_GRC_BAD_DATA;
			return( FALSE );
		}
		iPreOffs = iOffs + sizeof( UINT8 ) + sizeof( UINT8 );
		pi++;
	}
	if( iReqSize < ( iOffs + sizeof( UINT8 ) + sizeof( UINT8 ) ) )
	{
		*pGrc = CI_GRC_CONFIG_TOO_SMALL;
		return( FALSE );
	}
	if( ( pReq = mr_s.psFreeRecs ) == NULL )
	{
		*pGrc = CI_GRC_NO_RESOURCE;
		return( FALSE );
	}
	mr_s.psFreeRecs = pReq->pNext;
	pReq->Packet	= pTrrbl;
	if( mr_s.sCurrentRec.pRec == NULL )
	{
		mr_InitComplexService( pReq );
		GS_PutMsgQueueBits( MR_xQid, 0x01 );
		return( TRUE );
	}
	LQ_PutDoubleLinkQueue( mr_s.psActiveRecs, pReq );
	return( TRUE );
}

/*---------------------------------------------------------------------------
** mr_UnscheduledPacketReq()
**---------------------------------------------------------------------------
*/
BOOL8	mr_UnscheduledPacketReq( CD_PacketTrrblType *pTrrbl )
{
	CI_IoiType		*pIOI;
	UINT8			bService;
	UINT16			iGrc;
	CB_ComBufType	*pComBuf;

	pComBuf 	= pTrrbl->pComBuf;
	pIOI		= CB_GetDataPtrComBuf( pComBuf );
	bService	= pIOI->bService;
	if( ( pTrrbl->iInstance != 0 )&&( pTrrbl->iInstance != 1 ) )
	{
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_CLASS_INSTANCE );
		return( FALSE );
	}
	if( bService == MR_SC_COMPLEX_SERVICE )
	{
		if( pTrrbl->eRequest == TREQ_RX_UNSCHEDULED_PACKET )
		{
			if( mr_ComplexServiceProc( pTrrbl, &iGrc ) )
			{
				return( TRUE );
			}
		}
		else
		{
			iGrc = CI_GRC_BAD_SERVICE;
		}
	}
	else
	{
		iGrc = CI_GRC_BAD_SERVICE;
	}
	CB_ClearComBuf( pComBuf );
	CI_PrependReplyHeader( pComBuf, bService, iGrc );
	return( FALSE );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** MR_GetMsgQueueByClass()
**---------------------------------------------------------------------------
*/
void	*MR_GetMsgQueueByClass( UINT16 iClass, MR_pFuncRoutingType *ppFunc )
{
	mr_RoutingTableEntryType	*pEntry;
	void						*pParam;

	GS_GetSemaphore( CIP_SID_MR_ROUTING_TBL );
	{
		if( ( pEntry = mr_Lookup( iClass ) ) == NULL )
		{
			GS_PutSemaphore( CIP_SID_MR_ROUTING_TBL );
			return( NULL );
		}
		pParam	= pEntry->pParam;
		*ppFunc = pEntry->pFunc;
	}
	GS_PutSemaphore( CIP_SID_MR_ROUTING_TBL );
	return( pParam );
}

/*---------------------------------------------------------------------------
** MR_GetMsgQueueByCombuf()
**---------------------------------------------------------------------------
*/
void	*MR_GetMsgQueueByCombuf( CD_PacketTrrblType *pTrrbl, MR_pFuncRoutingType *ppFunc )
{
	UINT16					iClass;
	UINT16					iInstance;
	CI_GoodReplyHeaderType	*pReply;
	UINT8					bService;
	UINT8					bStatus;
	UINT16					iObjStatus;
	void					*pParam;
	CI_KeyType 				sKey;
	BOOL8 					isEleKeyFound;
	BOOL8 					validateResult;

	bStatus = CI_ParseElectronicKey( pTrrbl->pComBuf, &sKey, &isEleKeyFound );
	if( bStatus == CI_GRC_SUCCESS )
	{
		if( isEleKeyFound )
		{
			validateResult = CM_ValidateKey( &sKey, &iObjStatus );
			if( !validateResult )
			{
				pReply	 = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
				bService = pReply->bService;
				CB_ClearComBuf( pTrrbl->pComBuf );
				CI_PrependReplyHeaderExt( pTrrbl->pComBuf, bService, CI_GRC_BAD_KEY_IN_PATH, iObjStatus );
				return( NULL );
			}
		}
	}
	else
	{
		pReply	 = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
		bService = pReply->bService;
		CB_ClearComBuf( pTrrbl->pComBuf );
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, bStatus );
		return( NULL );
	}

	/*
	** Parse the class & instance from the IOI.
	** Use that to route the message.
	*/
	if( ( bStatus = CI_ParseIoi( pTrrbl->pComBuf, &iClass, &iInstance ) ) != CI_GRC_SUCCESS )
	{
		pReply	 = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
		bService = pReply->bService;
		CB_ClearComBuf( pTrrbl->pComBuf );
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, bStatus );
		return( NULL );
	}
	if( ( pParam = MR_GetMsgQueueByClass( iClass, ppFunc ) ) == NULL )
	{
		pReply	 = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
		bService = pReply->bService;
		CB_ClearComBuf( pTrrbl->pComBuf );
		CI_PrependReplyHeader( pTrrbl->pComBuf, bService, CI_GRC_BAD_CLASS_INSTANCE );
		return( NULL );
	}
	pTrrbl->iClass	  = iClass;
	pTrrbl->iInstance = iInstance;
	return( pParam );
}


/*---------------------------------------------------------------------------
** MR_GetCIPObjectListService()
**---------------------------------------------------------------------------
*/
StatusType MR_GetCIPObjectListService( NA_ClassInfoParamType** psList, UINT32 *lObjectNum )
{
//	BOOL8						fRet = FALSE;
	mr_RoutingTableEntryType	*pEntry;
	UINT16						iObjectsCount;
	NA_ClassInfoParamType		*psCIPObjectList;
	NA_ClassInfoParamType		*pData;


	GS_GetSemaphore( CIP_SID_MR_ROUTING_TBL );
	{
		/*
		** Set up to scan the entire object table.
		*/
		*lObjectNum = mr_s.iObjects;
		pEntry = &mr_s.asRoutingTable[ 0 ];
		/*
		** Get MemoryArea for Cleate ObjectList
		*/
		psCIPObjectList = GS_Malloc( (*lObjectNum) * sizeof( NA_ClassInfoParamType ) + sizeof( DWORD ) );
		if( psCIPObjectList != NULL )
		{
			pData = psCIPObjectList;
			*(DWORD*)pData = *lObjectNum;
			pData = ( NA_ClassInfoParamType*)((DWORD*)pData + 1 );
			for( iObjectsCount = mr_s.iObjects; iObjectsCount > 0; iObjectsCount-- )
			{
				/*
				** Look for a class name match.
				*/
				pData->lClassId			= (UINT32)pEntry->iClass;
				pData->lClassNameLength	= (UINT32)pEntry->iClassNameLength;
				memcpy( &(pData->abClassName[0]), pEntry->pClassName, pData->lClassNameLength );

				/*
				** Next entry in the routing table & ObjectList.
				*/
				pEntry++;
				pData++;
			}
		}
		else
		{
			return( MR_RESOURCE_UNAVAILABLE );
		}
	}
	GS_PutSemaphore( CIP_SID_MR_ROUTING_TBL );

	*psList = psCIPObjectList ;

	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** MR_GetCIPObjectClassIDService()
**---------------------------------------------------------------------------
*/
StatusType MR_GetCIPObjectClassIDService( NA_ClassInfoParamType* psNA_ClassInfoParam )
{
//	BOOL8						fRet = FALSE;
	mr_RoutingTableEntryType	*pEntry;
//	UINT16						iObjectsCount;
//	UINT16						iClass;
	StatusType					status;

	/* scan the entire object table.*/
	GS_GetSemaphore( CIP_SID_MR_ROUTING_TBL );
	pEntry = mr_LookupByClassName( psNA_ClassInfoParam->lClassNameLength, (const UINT8*)&psNA_ClassInfoParam->abClassName );
	GS_PutSemaphore( CIP_SID_MR_ROUTING_TBL );

	if( pEntry != NULL )
	{
		/* Object found. Return Success Status set */
		psNA_ClassInfoParam->lClassId = (UINT32)pEntry->iClass;
		status = NA_SUCCESS;
	}
	else
	{
		/* Not found. Return status set. */
		psNA_ClassInfoParam->lClassId = 0;
		status = MR_OBJECT_UNREGISTERD;
	}
	return( status );

}

/*---------------------------------------------------------------------------
** MR_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	MR_ObjectTask( TASKPARAM )
{
	CM_ConnectionRecordType *psConnRecord;
	mr_upsTrrblType 		pTrrbl;
	/*
	** Register the message router with the message router.
	*/
	pTrrbl.Register = GS_NewTrrbl( MR_RegistrationTrrblType );
	pTrrbl.Register->eRequest	= TREQ_REGISTER_OBJECT;
	pTrrbl.Register->iClass 	= MR_CLASS_NUMBER;
	pTrrbl.Register->pParam 	= (void *)MR_xQid;
	pTrrbl.Register->pFunc		= NULL;
	pTrrbl.Register->iClassNameLength	= MR_CLASSNAME_LENGTH;
	pTrrbl.Register->pClassName			= &MR_ClassName[0];
	GS_PutMsgQueue( MR_xQid, pTrrbl.Register );

	/*
	** Wait for tribbles to be thrown in our direction.
	*/
	while( 1 )
	{
		GS_MeasurePoint( CIP_TID_MR, 0xFF );
		pTrrbl.Generic = GS_TakeMsgQueue( MR_xQid );
		GS_MeasurePoint( CIP_TID_MR, 0x00 );
		/*
		** Tribble directed to the message router.
		*/

		switch( pTrrbl.Generic->eRequest )
		{
			case TREQ_BIT_MSG:
				mr_IssueComplexService();
				break;

			case TREQ_RX_UNSCHEDULED_PACKET:
				if( !mr_UnscheduledPacketReq( pTrrbl.Packet ) )
				{
					GS_ReturnTrrblCombuf( pTrrbl.Packet );
				}
				break;

			case TREQ_APP_OPEN:
				/*
				** Bail if the connection request is not class 3 app triggered.
				*/
				if( pTrrbl.Packet->iInstance != 1 )
				{
					pTrrbl.AppOpen->psConnRecord->bGenStatus = CI_GRC_FAILURE;
					pTrrbl.AppOpen->psConnRecord->iObjStatus = CM_ERC_BAD_SEGMENT;
					GS_ReturnTrrbl( pTrrbl.Generic );
					break;
				}
				if( ( ( pTrrbl.AppOpen->psConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) != CM_TCT_CLASS_3 ) ||
					( ( pTrrbl.AppOpen->psConnRecord->bClassTrigger & CM_TCT_CLIENTSERVER_MASK ) != CM_TCT_SERVER ) )
				{
					pTrrbl.AppOpen->psConnRecord->bGenStatus = CI_GRC_FAILURE;
					pTrrbl.AppOpen->psConnRecord->iObjStatus = CM_ERC_BAD_TRANSPORT;
					GS_ReturnTrrbl( pTrrbl.Generic );
					break;
				}
				/*
				** Connection OK. Fill in our request queue for Rx data.
				** Indicate that we're not interested in duplicate data received.
				** Fail the connection if we're at our connection limit.
				*/
				psConnRecord = pTrrbl.AppOpen->psConnRecord;
				psConnRecord->xQid	= MR_xQid;
				GS_ReturnTrrbl( pTrrbl.Generic );
				break;

			case TREQ_APP_OPEN_COMPLETE:
				/*
				** App open complete request. Nothing for us to do at this point.
				*/
				GS_ReturnTrrbl( pTrrbl.Generic );
				break;

			case TREQ_APP_CLOSE:
				/*
				** App close request.  We either got a forward close or timed out.
				** Bump the active connection count.
				*/
				if( pTrrbl.AppOpen->pComBuf != NULL )
				{
					CB_ClearComBuf( pTrrbl.AppOpen->pComBuf );
				}
				GS_ReturnTrrbl( pTrrbl.Generic );
				break;

			case TREQ_RX_CLASS3_PACKET:
				/*
				** Received packet via a connection to the router.
				** Tweak the request code (this is a special case) and route it.
				*/
				pTrrbl.Packet->eRequest = TREQ_RX_UNSCHEDULED_PACKET;
				mr_RouteRequest( pTrrbl.Packet );
				break;

			case TREQ_REGISTER_OBJECT:
				/*
				** Register an object and instance combination in the routing table.
				*/
				GS_GetSemaphore( CIP_SID_MR_ROUTING_TBL );
				{
					mr_RegisterObject( pTrrbl.Register );
				}
				GS_PutSemaphore( CIP_SID_MR_ROUTING_TBL );
				GS_ReturnTrrbl( pTrrbl.Register );
				break;

			case TREQ_REGISTER_LARGE_OBJECT:
				/*
				** Register an object and instance combination in the routing table.
				*/
				GS_GetSemaphore( CIP_SID_MR_ROUTING_TBL );
				{
					mr_RegisterLargeObject( pTrrbl.Register );
				}
				GS_PutSemaphore( CIP_SID_MR_ROUTING_TBL );
				GS_ReturnTrrbl( pTrrbl.Register );
				break;

			case TREQ_DEREGISTER_OBJECT:
				/*
				** Remove an object and instance combination from the routing table.
				*/
				GS_GetSemaphore( CIP_SID_MR_ROUTING_TBL );
				{
					mr_DeRegisterObject( pTrrbl.Register );
				}
				GS_PutSemaphore( CIP_SID_MR_ROUTING_TBL );
				GS_ReturnTrrbl( pTrrbl.Register );
				break;

			case TREQ_MR_UNSCHEDULED_PACKET:
				mr_ResponseComplexService( pTrrbl.Packet );
				break;

			default:
				break;
		}
	}
}

/*---------------------------------------------------------------------------
** MR_Init()
**---------------------------------------------------------------------------
*/
void	MR_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; mr_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &mr_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the event.
			*/
			for( i = 0 ; mr_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( mr_EventSeed[ i ].xEid, mr_EventSeed[ i ].pName );
				AB_Wdt();
			}
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; mr_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( mr_SemaphoreSeed[ i ].xSid, mr_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			/*
			** Zero the count of registered objects & connections.
			*/
			mr_s.iObjects = 0;
			mr_s.sCurrentRec.pRec	= NULL;
			mr_s.psFreeRecs 		= NULL;
			for( i = 0 ; i < MR_MAX_SERVICE_TRANS_RECS ; i++ )
			{
				mr_ServiceRec[ i ].pNext = mr_s.psFreeRecs;
				mr_s.psFreeRecs = &mr_ServiceRec[ i ];
			}
			mr_s.psActiveRecs = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
			LQ_InitDoubleLinkQueue( mr_s.psActiveRecs );
			mr_s.ObjReqPacket = GS_NewTrrbl( CD_PacketTrrblType );
			MR_xQid = GS_NewTskMsg( CIP_TID_MR, CIP_EID_MR_QUEUE );
			break;

		case AB_START_TASK:
			for( i = 0 ; mr_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &mr_TaskSeed[ i ], NULL );
			}
			break;
	}
}

