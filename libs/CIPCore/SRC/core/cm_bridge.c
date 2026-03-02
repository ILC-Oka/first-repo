/****************************************************************************
**
** File Name
** ---------
**
** CM_BRIDGE.C
**
*****************************************************************************
**
** Description
** -----------
**
** Originator portion of the Connection Manager object.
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

#include "ab.h" 		/* basic services API public interfaces 		   		*/
#include "gs.h" 		/* General Services 							   		*/
#include "cb.h" 		/* ComBuf support								   		*/
#include "ci.h" 		/* General ControlNet definitions				   		*/
#include "cd.h" 		/* Communications Device public interfaces		   		*/
#include "id.h" 		/* Identity Object public interfaces			   		*/
#include "mr.h" 		/* Message Router Public Interfaces 			   		*/
#include "um.h" 		/* UCMM Client request interfaces				   		*/

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   		*/
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   		*/

#include "cm_targt.h"	/* Connection Manager Target private interfaces    		*/
#include "cm_orig.h"	/* Connection Manager Origination private interfaces	*/
#include "cm_bridge.h"	/* Connection Manager Bridge private interfaces    		*/
#include "na_srv.h"
#include "na.h"

/****************************************************************************
**
** Private data
**
*****************************************************************************
*/
LQ_QueueHeadNodeType	cmbs_sUnRecordList;

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** cm_ConnRecordRetryInit()
**---------------------------------------------------------------------------
*/
#ifdef	CD_GN_OBJECTS
void	cm_ConnRecordRetryInit( CM_ConnectionRecordType *pConnRecord )
{
	CM_LeFwdOpenType	*pLeFwdOpen;

	pConnRecord->eForwardRetrySts		= CM_FRTSTS_ON;
	pLeFwdOpen = (CM_LeFwdOpenType *)( pConnRecord->pFoPacket );
	UC_lTObLong( &( pLeFwdOpen->sLeOTConnId.aT32[ 0 ] ), pConnRecord->sLeOTConnIdSave.lT32 );
	UC_lTObLong( &( pLeFwdOpen->sLeTOConnId.aT32[ 0 ] ), pConnRecord->sLeTOConnIdSave.lT32 );
	pConnRecord->bGenStatus 			= CI_GRC_SUCCESS;
	pConnRecord->iObjStatus				= 0;
	pConnRecord->iTConnMaxSize			= 0;
	pConnRecord->bObjStatusSizeWord		= 0;
	pConnRecord->pFoReplyPacketWordSize	= 0;
	pConnRecord->sOTConnId.lT32			= 0;
	pConnRecord->sTOConnId.lT32			= 0;
	pConnRecord->fTransportSet			= FALSE;
	pConnRecord->iRxTransportId = CM_TRAN_ID_POSTPONED;
	pConnRecord->iTxTransportId	= CM_TRAN_ID_POSTPONED;
	if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
	{
		pConnRecord->iRxTransportId = CM_TRAN_ID_UNSTARTED;
	}
	if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
	{
		pConnRecord->iTxTransportId	= CM_TRAN_ID_UNSTARTED;
	}
	pConnRecord->iState					= CM_PS_ORIGINATOR + CM_PS_OPENING;
	pConnRecord->lSteps					= 0;
	pConnRecord->LeRxTag.DWORD			= 0;
	pConnRecord->LeTxTag.DWORD			= 0;
	pConnRecord->eCauseClose			= CM_CLOSE_NOCAUSE;
	pConnRecord->eFwdOpenSts			= CM_FWD_INIT;
	pConnRecord->eFwdCloseSts			= CM_FWD_INIT;
	pConnRecord->fSetFcPacket			= FALSE;
	if( pConnRecord->pFwdOpenReplyData != NULL )
	{
		CB_DeleteComBuf( pConnRecord->pFwdOpenReplyData );
		pConnRecord->pFwdOpenReplyData	= NULL;
	}
	if( pConnRecord->pFwdCloseReplyData != NULL )
	{
		CB_DeleteComBuf( pConnRecord->pFwdCloseReplyData );
		pConnRecord->pFwdCloseReplyData	= NULL;
	}
}
#endif

/*---------------------------------------------------------------------------
** cm_FindBridgeConnection()
**---------------------------------------------------------------------------
*/
cm_UnconnSendRecordType *cm_FindBridgeConnection( void *xUserHandle )
{
	cm_UnconnSendRecordType *psUnConnRecord;

	/*
	** Scan the connection record list looking for a match.
	** Return NULL if we fall off the end of the list without finding one.
	*/
	psUnConnRecord = cmbs_sUnRecordList.pNext;
	while( (void*)psUnConnRecord != &cmbs_sUnRecordList )
	{
		if( xUserHandle == (void *)psUnConnRecord )
		{
			return( psUnConnRecord );
		}
		psUnConnRecord = psUnConnRecord->pNext;
	}
	return( (cm_UnconnSendRecordType *)NULL );
}

/*---------------------------------------------------------------------------
** cm_IssueUnClientReq()
**---------------------------------------------------------------------------
*/
#ifdef	CD_GN_OBJECTS
BOOL8	cm_IssueUnClientReq( cm_UnconnSendRecordType *psUnConnRecord, UINT8 *pbGRC, UINT16 *piERC, UINT16 iBridgeCount, CM_BridgeTidRecType *pBridgeTidRec )
#else
BOOL8	cm_IssueUnClientReq( cm_UnconnSendRecordType *psUnConnRecord, UINT8 *pbGRC, UINT16 *piERC, UINT16 iBridgeCount )
#endif
{
	CB_ComBufType		*pComBuf;
	UM_ClientTrrblType	*pTrrblUcmm;

	if( ( pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + psUnConnRecord->iMessage_size ) ) == NULL )
	{
		*pbGRC = CI_GRC_FAILURE;
		*piERC = CM_ERC_NO_CM_RESOURCES;
		return(FALSE);
	}
	CB_PrependComBuf( pComBuf, psUnConnRecord->pMessagePDU, psUnConnRecord->iMessage_size );
	CB_WordAlignComBuf( pComBuf, TRUE );

	pTrrblUcmm = GS_NewTrrbl( UM_ClientTrrblType );
	pTrrblUcmm->eRequest					= TREQ_UCMM_BRIDGE_REQUEST;
	pTrrblUcmm->xReturnQueue				= CM_xQid;
	pTrrblUcmm->xUserHandle 				= (void *)psUnConnRecord;
	pTrrblUcmm->nTimeout					= CM_DecodeTimePerTickAndTicks( psUnConnRecord->bPriorityTickTime, psUnConnRecord->bTimeoutTicks );
	pTrrblUcmm->pRequest					= pComBuf;
	pTrrblUcmm->pResponse					= NULL;
	pTrrblUcmm->iPort						= psUnConnRecord->iPort;
	pTrrblUcmm->lDestMac					= psUnConnRecord->lDestMac;
	pTrrblUcmm->bFixedTag					= cm_FixedTagBuild( psUnConnRecord->iPort, (UINT8)psUnConnRecord->lDestMac, pComBuf );
	pTrrblUcmm->bUcmmCode					= UM_REQUEST_ACKED;
	pTrrblUcmm->sMessageType.BIT.bRequest	= CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType		= ( iBridgeCount != 0 ) ? CD_MSG_TP_UNCONNECTEDSEND : CD_MSG_TP_GENERAL;
	pTrrblUcmm->bRemainHops					= ( UINT8 )iBridgeCount;
#ifdef EN_USE_CLASS_1
	pTrrblUcmm->iOTPort 					= 0;
	pTrrblUcmm->iTOPort 					= 0;
	pTrrblUcmm->lOTAddr 					= 0;
	pTrrblUcmm->lTOAddr 					= 0;
#endif
#ifdef	CD_GN_OBJECTS
	pTrrblUcmm->pBridgeTidRec				= (void *)pBridgeTidRec;
#endif
	GS_PutMsgQueue( UM_xQid, pTrrblUcmm );

	return( TRUE );
}

/*---------------------------------------------------------------------------
** cm_BridgeAppOpen()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
cm_AppIfRecordType	*cm_BridgeAppOpen( UINT16 iDataSizeByte, UINT16 iOrgPort, UINT32 lOrgMacId, UINT16 iTrgPort, UINT32 lTrgMacId, UINT32 lConnId, BOOL8 fMulticast )
{
	cm_AppIfRecordType	*pAppIfRecord;

	if( ( pAppIfRecord = cm_s.psFreeAppIfReq ) == NULL )
	{
		return( NULL );
	}
	cm_s.psFreeAppIfReq = pAppIfRecord->pNext;
	if( ( pAppIfRecord->pBfInstance = BF_AllocateInstance( ( iDataSizeByte + 1 ) >> 1, 0, CM_TCT_CLASS_0, FALSE ) ) == NULL )
	{
		pAppIfRecord->pNext = cm_s.psFreeAppIfReq;
		cm_s.psFreeAppIfReq = pAppIfRecord;
		return( NULL );
	}
	pAppIfRecord->iUserCount		= 1;
	pAppIfRecord->iOriginatorPort	= iOrgPort;
	pAppIfRecord->lOriginatorMacId	= lOrgMacId;
	pAppIfRecord->iTargetPort		= iTrgPort;
	pAppIfRecord->lTargetMacId		= lTrgMacId;
	pAppIfRecord->fMulticast		= fMulticast;
	pAppIfRecord->lTargetConnId		= lConnId;
	pAppIfRecord->lOriginatorConnId	= 0xFFFFFFFF;
	LQ_PutDoubleLinkQueue( cm_s.psActiveAppIfReq, pAppIfRecord );
	return( pAppIfRecord );
}
#endif

/*---------------------------------------------------------------------------
** cm_BridgeAppClose()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
void	cm_BridgeAppClose( cm_AppIfRecordType *pAppIfRecord )
{
	if( --pAppIfRecord->iUserCount != 0 )
	{
		return;
	}
	BF_DeallocateInstance( pAppIfRecord->pBfInstance );
	LQ_RemoveDoubleLinkQueue( pAppIfRecord );
	pAppIfRecord->pNext = cm_s.psFreeAppIfReq;
	cm_s.psFreeAppIfReq = pAppIfRecord;
}
#endif

/*---------------------------------------------------------------------------
** cm_SearchAppMultiOrg()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
cm_AppIfRecordType	*cm_SearchAppMultiOrg( UINT16 iOrgPort, UINT32 lOrgMacId, UINT32 lConnId )
{
	cm_AppIfRecordType	*pAppIfRecord;

	pAppIfRecord = cm_s.psActiveAppIfReq;
	while( ( pAppIfRecord = pAppIfRecord->pNext ) != cm_s.psActiveAppIfReq )
	{
		if( pAppIfRecord->fMulticast )
		{
			if( ( pAppIfRecord->iOriginatorPort == iOrgPort ) &&
				( pAppIfRecord->lOriginatorMacId == lOrgMacId ) &&
				( pAppIfRecord->lTargetConnId == lConnId ) )
			{
				pAppIfRecord->iUserCount++;
				return( pAppIfRecord );
			}
		}
	}
	return( NULL );
}
#endif

/*---------------------------------------------------------------------------
** cm_SearchAppMultiTrg()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
cm_AppIfRecordType	*cm_SearchAppMultiTrg( cm_AppIfRecordType *pCurrentApp, UINT16 iTrgPort, UINT32 lTrgMacId, UINT32 lConnId )
{
	cm_AppIfRecordType	*pAppIfRecord;

	pAppIfRecord = cm_s.psActiveAppIfReq;
	while( ( pAppIfRecord = pAppIfRecord->pNext ) != cm_s.psActiveAppIfReq )
	{
		if( pAppIfRecord != pCurrentApp )
		{
			if( pAppIfRecord->fMulticast )
			{
				if( ( pAppIfRecord->iTargetPort == iTrgPort ) &&
					( pAppIfRecord->lTargetMacId == lTrgMacId ) &&
					( pAppIfRecord->lOriginatorConnId == lConnId ) )
				{
					cm_BridgeAppClose( pCurrentApp );
					pAppIfRecord->iUserCount++;
					return( pAppIfRecord );
				}
			}
		}
	}
	return( pCurrentApp );
}
#endif

/*---------------------------------------------------------------------------
** cm_BridgeAppInfoSet()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
void	cm_BridgeAppInfoSet( CM_ConnectionRecordType *pConnRecord, CM_ConnectionRecordType *pLinkRecord )
{
	cm_AppIfRecordType		*pAppIfRecord;
	CM_ConnectionRecordType *pEtherRec;

	pEtherRec = NULL;
	if( ( pEtherRec == NULL ) && ( pConnRecord->iPortId == CD_ETHERNET_PORT ) )
	{
		pEtherRec = pConnRecord;
	}
	if( ( pEtherRec == NULL ) && ( pLinkRecord->iPortId == CD_ETHERNET_PORT ) )
	{
		pEtherRec = pLinkRecord;
	}
	pAppIfRecord = (cm_AppIfRecordType *)pConnRecord->xRxAppSpecific;
	if( pAppIfRecord->iUserCount <= 1 )
	{
		pAppIfRecord->lTargetConnId				= pConnRecord->sOTConnId.lT32;
		pAppIfRecord->lTargetTransportId		= pConnRecord->iRxTransportId;
		pAppIfRecord->lOriginatorConnId			= pLinkRecord->sTOConnId.lT32;
		pAppIfRecord->lOriginatorTransportId	= pLinkRecord->iTxTransportId;
		if( pEtherRec != NULL )
		{
			pAppIfRecord->iSocPort				= pEtherRec->iRxSocPort;
			pAppIfRecord->lSocAddr				= pEtherRec->lRxSocAddr;
		}
	}
	pAppIfRecord = (cm_AppIfRecordType *)pConnRecord->xTxAppSpecific;
	if( pAppIfRecord->iUserCount <= 1 )
	{
		pAppIfRecord->lTargetConnId				= pConnRecord->sTOConnId.lT32;
		pAppIfRecord->lTargetTransportId		= pConnRecord->iTxTransportId;
		pAppIfRecord->lOriginatorConnId			= pLinkRecord->sTOConnId.lT32;
		pAppIfRecord->lOriginatorTransportId	= pLinkRecord->iRxTransportId;
		if( pEtherRec != NULL )
		{
			pAppIfRecord->iSocPort				= pEtherRec->iRxSocPort;
			pAppIfRecord->lSocAddr				= pEtherRec->lRxSocAddr;
		}
	}
}
#endif

/*---------------------------------------------------------------------------
** cm_BridgeTxGetBuff()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
BOOL8	cm_BridgeTxGetBuff( void *pAppSpecific, UINT16 iTxUniCode, UINT16 **piBuff )
{
	if( ( (cm_AppIfRecordType *)pAppSpecific )->pBfInstance == NULL )
	{
		return( FALSE );
	}
	*piBuff 		= ( (cm_AppIfRecordType *)pAppSpecific )->pBfInstance->abBuff[ 0 ];
	*( piBuff + 1 ) = ( (cm_AppIfRecordType *)pAppSpecific )->pBfInstance->abBuff[ 1 ];
	*( piBuff + 2 ) = NULL;
	return( TRUE );
}
#endif

/*---------------------------------------------------------------------------
** cm_BridgeTxLock()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
void	*cm_BridgeTxLock( void *pAppSpecific, UINT16 iTxUniCode )
{
	UINT8	*pbRetBuff;

	if( ( (cm_AppIfRecordType *)pAppSpecific )->pBfInstance == NULL )
	{
		return( NULL );
	}
	BF_ProduceCurrentLock( ( (cm_AppIfRecordType *)pAppSpecific )->pBfInstance, pbRetBuff );
	if( pbRetBuff == NULL )
	{
		return( (void *)1 );
	}
	return( pbRetBuff );
}
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** cm_ProcessUnSendReply()
**---------------------------------------------------------------------------
*/
void	cm_ProcessUnSendReply( UM_ClientTrrblType *pTrrbl )
{
	CB_ComBufType				*pComBuf;
	cm_UnconnSendRecordType 	*psUnConnRecord;
	CD_PacketTrrblType			*pRetTrrbl;
	CB_ComBufType  				*pComBufNew;
	UINT16						iExtStatus;
#ifdef	CD_GN_OBJECTS
	CM_BridgeTidRecType 		*pBridgeTidRec;
	CI_DevUsGoodReplyHeaderType	*pDevUsHeader;
	UINT16						iTransId;
	UINT8						bServiceId;
#endif

	/*
	** Get the basic info about the connection.
	*/
	pComBuf = pTrrbl->pResponse;
	if( ( psUnConnRecord = cm_FindBridgeConnection( pTrrbl->xUserHandle ) ) == NULL )
	{
		/*
		** Orphan response.  Connection record already deleted.
		** Just toss the tribble and response combuf.
		*/
		if( pComBuf != NULL )
		{
			CB_DeleteComBuf( pComBuf );
		}
		GS_DeleteTrrbl( pTrrbl );
		return;
	}
	pRetTrrbl = psUnConnRecord->pRetTrrbl;
#ifdef	CD_GN_OBJECTS
	pBridgeTidRec = (CM_BridgeTidRecType *)pTrrbl->pBridgeTidRec;
#endif
	if( pTrrbl->eStatus == NA_SUCCESS )
	{
		if( pComBuf == NULL )
		{
			GS_DeleteTrrbl( pTrrbl );
			pRetTrrbl->pComBuf = psUnConnRecord->pRetComBuf;
			pRetTrrbl->eStatus = NA_SUCCESS;
			switch( CD_p[ pRetTrrbl->iPort ].iPortType )
			{
#ifdef	CD_GN_OBJECTS
				case CD_DEVICENET_TYPE:
					CB_ClearComBuf( pRetTrrbl->pComBuf );
					pRetTrrbl->pComBuf->pData--;
					CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
					CI_DevPrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT, psUnConnRecord->iLeTransId );
					break;
#endif
#ifdef	CD_SM_OBJECTS
				case CD_CONTROLNET_TYPE:
					CB_ClearComBuf( pRetTrrbl->pComBuf );
					CB_PreSetComBuf( pRetTrrbl->pComBuf, 0 );
					CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
					CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
					break;
#endif
				default:
					CB_ClearComBuf( pRetTrrbl->pComBuf );
					pRetTrrbl->pComBuf->pData--;
					CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
					CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
					break;
			}
			goto BailOut;
		}
#ifdef	CD_GN_OBJECTS
		if( pBridgeTidRec != NULL )
		{
			if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CI_DevUsGoodReplyHeaderType ) )
			{
				CB_DeleteComBuf( pComBuf );
				GS_DeleteTrrbl( pTrrbl );
				pRetTrrbl->pComBuf = psUnConnRecord->pRetComBuf;
				pRetTrrbl->eStatus = NA_SUCCESS;
				switch( CD_p[ pRetTrrbl->iPort ].iPortType )
				{
					case CD_DEVICENET_TYPE:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						pRetTrrbl->pComBuf->pData--;
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_DevPrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT, psUnConnRecord->iLeTransId );
						break;
#ifdef	CD_SM_OBJECTS
					case CD_CONTROLNET_TYPE:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						CB_PreSetComBuf( pRetTrrbl->pComBuf, 0 );
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
						break;
#endif
					default:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						pRetTrrbl->pComBuf->pData--;
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
						break;
				}
				goto BailOut;
			}
			pDevUsHeader = (CI_DevUsGoodReplyHeaderType *)CB_GetDataPtrComBuf( pComBuf );
			iTransId = ( ( UINT16 )pDevUsHeader->iTransId[ 0 ] << 8 ) | ( UINT16 )pDevUsHeader->iTransId[ 1 ];
			if( iTransId != pBridgeTidRec->Id.WORD )
			{
				CB_DeleteComBuf( pComBuf );
				GS_DeleteTrrbl( pTrrbl );
				pRetTrrbl->pComBuf = psUnConnRecord->pRetComBuf;
				pRetTrrbl->eStatus = NA_SUCCESS;
				switch( CD_p[ pRetTrrbl->iPort ].iPortType )
				{
					case CD_DEVICENET_TYPE:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						pRetTrrbl->pComBuf->pData--;
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_DevPrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT, psUnConnRecord->iLeTransId );
						break;
#ifdef	CD_SM_OBJECTS
					case CD_CONTROLNET_TYPE:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						CB_PreSetComBuf( pRetTrrbl->pComBuf, 0 );
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
						break;
#endif
					default:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						pRetTrrbl->pComBuf->pData--;
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
						break;
				}
				goto BailOut;
			}
			CB_ShrinkOffsetComBuf( pComBuf, sizeof( UINT8 ), sizeof( UINT8 ) );
			*( (UINT8 *)CB_GetDataPtrComBuf( pComBuf ) + sizeof( UINT8 ) ) = 0;
			CB_WordAlignComBuf( pComBuf, TRUE );
		}
		else
		{
#endif
			if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CI_GoodReplyHeaderType ) )
			{
				CB_DeleteComBuf( pComBuf );
				GS_DeleteTrrbl( pTrrbl );
				pRetTrrbl->pComBuf = psUnConnRecord->pRetComBuf;
				pRetTrrbl->eStatus = NA_SUCCESS;
				switch( CD_p[ pRetTrrbl->iPort ].iPortType )
				{
#ifdef	CD_GN_OBJECTS
					case CD_DEVICENET_TYPE:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						pRetTrrbl->pComBuf->pData--;
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_DevPrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT, psUnConnRecord->iLeTransId );
						break;
#endif
#ifdef	CD_SM_OBJECTS
					case CD_CONTROLNET_TYPE:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						CB_PreSetComBuf( pRetTrrbl->pComBuf, 0 );
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
						break;
#endif
					default:
						CB_ClearComBuf( pRetTrrbl->pComBuf );
						pRetTrrbl->pComBuf->pData--;
						CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
						CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT );
						break;
				}
				goto BailOut;
			}
#ifdef	CD_GN_OBJECTS
		}
#endif
#ifdef	CD_GN_OBJECTS
		if( CD_p[ pRetTrrbl->iPort ].iPortType == CD_DEVICENET_TYPE )
		{
			pComBufNew = CB_TradeCheckEmptySize( pComBuf, DL_PACKET_HEADER_SIZE + sizeof( UINT8 ) );
			bServiceId = *( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ) );
			CB_PreSetComBuf( pComBufNew, bServiceId );
			CB_WordAlignComBuf( pComBufNew, TRUE );
			pDevUsHeader = (CI_DevUsGoodReplyHeaderType *)CB_GetDataPtrComBuf( pComBufNew );
			pDevUsHeader->iTransId[ 0 ] = ( UINT8 )( ( psUnConnRecord->iLeTransId >> 8 ) & 0x00FF );
			pDevUsHeader->iTransId[ 1 ] = ( UINT8 )( psUnConnRecord->iLeTransId & 0x00FF );
		}
		else
		{
#endif
			pComBufNew = CB_TradeCheckEmptySize( pComBuf, DL_PACKET_HEADER_SIZE );
#ifdef	CD_GN_OBJECTS
		}
#endif
		CB_DeleteComBuf( psUnConnRecord->pRetComBuf );
		pRetTrrbl->pComBuf = pComBufNew;
		GS_DeleteTrrbl( pTrrbl );
	}
	else
	{
		iExtStatus = ( pTrrbl->eStatus == UM_CLIENT_ABORT_PACKET ) ? pTrrbl->iExtStatus : CM_ERC_UCSEND_TIMED_OUT;
		if( pComBuf != NULL )
		{
			CB_DeleteComBuf( pComBuf );
		}
		GS_DeleteTrrbl( pTrrbl );
		pRetTrrbl->pComBuf = psUnConnRecord->pRetComBuf;
		pRetTrrbl->eStatus = NA_SUCCESS;
		switch( CD_p[ pRetTrrbl->iPort ].iPortType )
		{
#ifdef	CD_GN_OBJECTS
			case CD_DEVICENET_TYPE:
				CB_ClearComBuf( pRetTrrbl->pComBuf );
				pRetTrrbl->pComBuf->pData--;
				CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
				CI_DevPrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, iExtStatus, psUnConnRecord->iLeTransId );
				break;
#endif
#ifdef	CD_SM_OBJECTS
			case CD_CONTROLNET_TYPE:
				CB_ClearComBuf( pRetTrrbl->pComBuf );
				CB_PreSetComBuf( pRetTrrbl->pComBuf, 0 );
				CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
				CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, iExtStatus );
				break;
#endif
			default:
				CB_ClearComBuf( pRetTrrbl->pComBuf );
				pRetTrrbl->pComBuf->pData--;
				CB_PreSetComBuf( pRetTrrbl->pComBuf, psUnConnRecord->bConnectionPath_size );
				CI_PrependReplyHeaderExt( pRetTrrbl->pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_FAILURE, iExtStatus );
				break;
		}
	}
BailOut:
#ifdef	CD_GN_OBJECTS
	if( pBridgeTidRec != NULL )
	{
		CM_FreeBridgeTid( pBridgeTidRec );
	}
#endif
	LQ_RemoveDoubleLinkQueue( psUnConnRecord );
	GS_Free( psUnConnRecord );
	GS_ReturnTrrblCombuf( pRetTrrbl );
	return;
}

/*---------------------------------------------------------------------------
** cm_ProcessUnconnectedSend()
**---------------------------------------------------------------------------
*/
void	cm_ProcessUnconnectedSend( CD_PacketTrrblType *pTrrbl )
{
	UINT8					bGRC;
	UINT16					iERC;
	UINT8					bConnectionPath_size;
	UINT16					*pConnectionPath;
	UINT8					*pDat;
	CB_ComBufType			*pComBuf, *pComBufNew;
	cm_UnconnSendRecordType *psUnConnRecord;
	CM_LeUnSendReqType		*pLeUnconnSendReqType;
	UINT8					*pbPortSeg;
	UINT16					iCurrentSize;
	UINT16					iAddSize;
	UINT16					iMsgActLen, iNextPathSize;
	CI_IoiCIType			*pCIHed;
	CI_IoiType				*pIOI;
	UINT32					lTimeout;
	UINT16					iBridgeCount;
#ifdef	CD_GN_OBJECTS
	UINT16					iLeTransId;
	CM_BridgeTidRecType 	*pBridgeTidRec;
#endif

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_BAD_PATH );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
#ifdef	CD_GN_OBJECTS
	if( CD_p[ pTrrbl->iPort ].iPortType == CD_DEVICENET_TYPE )
	{
		if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( UINT16 ) )
		{
			CB_ClearComBuf( pComBuf );
			CI_PrependReplyHeader( pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_CONFIG_TOO_SMALL );
			GS_ReturnTrrblCombuf( pTrrbl );
			return;
		}
		iLeTransId = *( (UINT16 *)CB_GetDataPtrComBuf( pComBuf ) );
		CB_ShrinkComBuf( pComBuf, sizeof( UINT16 ) );
	}
#endif
	if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CM_LeUnSendReqType ) )
	{
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, CM_SC_UNCONNECTED_SEND, CI_GRC_CONFIG_TOO_SMALL );
#ifdef	CD_GN_OBJECTS
		if( CD_p[ pTrrbl->iPort ].iPortType == CD_DEVICENET_TYPE )
		{
			CB_PreSetComBufWord( pComBuf, iLeTransId );
		}
#endif
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	pLeUnconnSendReqType = CB_GetDataPtrComBuf( pComBuf );

	pDat = &pLeUnconnSendReqType->iMessagePDU;

	iMsgActLen = UC_iTOiLe( pLeUnconnSendReqType->iLeMessage_size );
	if( ( iMsgActLen & 0x0001 ) != 0)
	{
		iMsgActLen++;
	}
	pDat += iMsgActLen;

	bConnectionPath_size = *pDat;
	pConnectionPath = (UINT16 *)( pDat + 2 );

	bGRC = CI_GRC_SUCCESS;
	iERC = 0;
	/*
	** Allocate a new connection record.
	** If the allocation fails, return the appropriate error packet.
	*/
	if( ( psUnConnRecord = GS_Malloc( sizeof( cm_UnconnSendRecordType ) ) ) == NULL )
	{
		bGRC = CI_GRC_FAILURE;
		iERC = CM_ERC_NO_CM_RESOURCES;
		goto BailOut;
	}
	UC_SetMemWords( (UINT16 *)psUnConnRecord, 0, ( sizeof( cm_UnconnSendRecordType ) + 1 ) >> 1 );

	psUnConnRecord->pRetTrrbl				= pTrrbl;
	psUnConnRecord->pRetComBuf				= pComBuf;
	psUnConnRecord->iMessage_size			= UC_iTOiLe( pLeUnconnSendReqType->iLeMessage_size );
	psUnConnRecord->pMessagePDU 			= &pLeUnconnSendReqType->iMessagePDU;
	psUnConnRecord->bConnectionPath_size	= bConnectionPath_size;
	/*
	** Find the port in the path - will be the second segment
	** if schedule segments are included, or the first segment
	** if schedule segments are not included.
	*/
	if( ( *( (UINT8 *)pConnectionPath ) & CI_SEGMENT_TYPE_MASK ) == CI_NETWORK_SEGMENT )
	{
		/*
		** Assume first segment is schedule segment, and second segment is path segment, so save pointer to port seg
		*/
		if( ( *( (UINT8 *)pConnectionPath ) & CI_NETWORK_SEG_FORMAT_MASK ) == CI_NETWORK_SEG_1_BYTE )
		{
			iCurrentSize = 2;
		}
		else
		{
			iCurrentSize = ( ( UINT16 )( *( (UINT8 *)pConnectionPath + 1 ) ) << 1 ) + 2;
		}
	}
	else
	{
		/*
		** First segment is path segment, so save pointer to port seg
		*/
		iCurrentSize = 0;
	}
	pbPortSeg = (UINT8 *)pConnectionPath + iCurrentSize;
	/*
	** Get the port number, and test for valid port number.
	*/
	if( !cm_GetMacFromPath( pbPortSeg, &iAddSize, &psUnConnRecord->iPort, &psUnConnRecord->lDestMac, &iERC ) )
	{
		GS_Free( psUnConnRecord );
		bGRC = CI_GRC_FAILURE;
		goto BailOut;
	}
	iCurrentSize += iAddSize;
	/*
	** Calc timer
	*/
	lTimeout = (UINT32)CM_DecodeTimePerTickAndTicks( pLeUnconnSendReqType->bPriorityTickTime, pLeUnconnSendReqType->bTimeoutTicks );
	if( pTrrbl->fFixed )
	{
		/*
		** Receive from UCMM
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nUCMMTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nUCMMTimeout;
	}
	else
	{
		/*
		** Receive from Class3
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nLinkTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nLinkTimeout;
	}
	if( lTimeout == 0 )
	{
		GS_Free( psUnConnRecord );
		bGRC = CI_GRC_FAILURE;
		iERC = CM_ERC_UCSEND_TIMED_OUT;
		goto BailOut;
	}
	CM_EncodeTimePerTickAndTicks( lTimeout, &psUnConnRecord->bPriorityTickTime, &psUnConnRecord->bTimeoutTicks );
	/*
	** Check Bridge
	*/
	iBridgeCount = 0;
	if( (UINT16)bConnectionPath_size > ( iCurrentSize >> 1 ) )
	{
		iBridgeCount = CI_BridgeCountCalc( ((UINT16)bConnectionPath_size << 1) - iCurrentSize, (UINT8 *)pConnectionPath + iCurrentSize );

		/*in case of path error,message is supposed to be unconnected send.*/
		if( iBridgeCount == 0 )
		{
			iBridgeCount = 1;
		}
	}
#ifdef	CD_GN_OBJECTS
	pBridgeTidRec = NULL;
#endif
	if( iBridgeCount != 0 )
	{
		iNextPathSize = ( ( UINT16 )bConnectionPath_size << 1 ) - iCurrentSize;
#ifdef	CD_GN_OBJECTS
		if( CD_p[ psUnConnRecord->iPort ].iPortType == CD_DEVICENET_TYPE )
		{
			if( ( pComBufNew = CB_NewComBuf( sizeof( CI_IoiCIType ) + sizeof( UINT16 ) + 2 + 2 + iMsgActLen + 2 + iNextPathSize ) ) == NULL )
			{
				GS_Free( psUnConnRecord );
				bGRC = CI_GRC_FAILURE;
				iERC = CM_ERC_NO_CM_RESOURCES;
				goto BailOut;
			}
			if( ( pBridgeTidRec = CM_AllocBridgeTid() ) == NULL )
			{
				CB_DeleteComBuf( pComBufNew );
				GS_Free( psUnConnRecord );
				bGRC = CI_GRC_FAILURE;
				iERC = CM_ERC_NO_CM_RESOURCES;
				goto BailOut;
			}
		}
		else
		{
#endif
			if( ( pComBufNew = CB_NewComBuf( sizeof( CI_IoiCIType ) + 2 + 2 + iMsgActLen + 2 + iNextPathSize ) ) == NULL )
			{
				GS_Free( psUnConnRecord );
				bGRC = CI_GRC_FAILURE;
				iERC = CM_ERC_NO_CM_RESOURCES;
				goto BailOut;
			}
#ifdef	CD_GN_OBJECTS
		}
#endif
		pTrrbl->pComBuf = pComBufNew;
		psUnConnRecord->pRetComBuf = pComBufNew;

		CB_PrependComBuf( pComBufNew, (UINT8 *)pConnectionPath + iCurrentSize, iNextPathSize );
		CB_PreSetComBuf( pComBufNew, 0x00 );
		CB_PreSetComBuf( pComBufNew, (UINT8)( iNextPathSize >> 1 ) );

		if( ( psUnConnRecord->iMessage_size & 0x0001 ) != 0 )
		{
			CB_PreSetComBuf( pComBufNew, 0 );
		}
		CB_PrependComBuf( pComBufNew, psUnConnRecord->pMessagePDU, psUnConnRecord->iMessage_size );
		CB_PreSetComBufWord( pComBufNew, pLeUnconnSendReqType->iLeMessage_size );
		CB_PreSetComBuf( pComBufNew, psUnConnRecord->bTimeoutTicks );
		CB_PreSetComBuf( pComBufNew, psUnConnRecord->bPriorityTickTime );
#ifdef	CD_GN_OBJECTS
		if( CD_p[ psUnConnRecord->iPort ].iPortType == CD_DEVICENET_TYPE )
		{
			CB_PreSetComBufWord( pComBufNew, pBridgeTidRec->Id.WORD );
		}
#endif
		CB_ExpandComBuf( pComBufNew, sizeof( CI_IoiCIType ) );
		pCIHed = CB_GetDataPtrComBuf( pComBufNew );
		pCIHed->bService	 = CM_SC_UNCONNECTED_SEND;
		pCIHed->bIoiSize	 = 2;
		pCIHed->bClassSeg	 = CI_LOGICAL_SEGMENT | CI_LOGICAL_SEG_CLASS;
		pCIHed->bClass		 = CM_CLASS_NUMBER;
		pCIHed->bInstanceSeg = CI_LOGICAL_SEGMENT | CI_LOGICAL_SEG_INSTANCE;
		pCIHed->bInstance	 = 0x01;
#ifdef	CD_GN_OBJECTS
		if( CD_p[ psUnConnRecord->iPort ].iPortType == CD_DEVICENET_TYPE )
		{
			psUnConnRecord->iMessage_size = sizeof( CI_IoiCIType ) + sizeof( UINT16 ) + 2 + 2 + iMsgActLen + 2 + iNextPathSize;
		}
		else
		{
#endif
			psUnConnRecord->iMessage_size = sizeof( CI_IoiCIType ) + 2 + 2 + iMsgActLen + 2 + iNextPathSize;
#ifdef	CD_GN_OBJECTS
		}
#endif
		psUnConnRecord->pMessagePDU   = (UINT8 *)pCIHed;

		CB_DeleteComBuf( pComBuf );
		pComBuf = pComBufNew;
	}
#ifdef	CD_GN_OBJECTS
	if( !cm_IssueUnClientReq( psUnConnRecord, &bGRC, &iERC, iBridgeCount, pBridgeTidRec ) )
#else
	if( !cm_IssueUnClientReq( psUnConnRecord, &bGRC, &iERC, iBridgeCount ) )
#endif
	{
#ifdef	CD_GN_OBJECTS
		if( pBridgeTidRec != NULL )
		{
			CM_FreeBridgeTid( pBridgeTidRec );
		}
#endif
		GS_Free( psUnConnRecord );
		goto BailOut;
	}
#ifdef	CD_GN_OBJECTS
	if( CD_p[ pTrrbl->iPort ].iPortType == CD_DEVICENET_TYPE )
	{
		psUnConnRecord->iLeTransId = iLeTransId;
	}
#endif
	/*
	** Hook the new connection record in at the head of the linked list.
	*/
	LQ_PutDoubleLinkQueue( &cmbs_sUnRecordList, psUnConnRecord );
	/*
	** Toss an app open tribble to the object being connected to on our side to start off the processing sequence.
	*/
	return;
	/*
	** There was some problem in the initial processing.
	** Build a reply header and return it to the sender.
	*/
BailOut:
#ifdef	CD_GN_OBJECTS
	if( CD_p[ pTrrbl->iPort ].iPortType == CD_DEVICENET_TYPE )
	{
		CB_ClearComBuf( pComBuf );
		pComBuf->pData--;
		CB_PreSetComBuf( pComBuf, bConnectionPath_size );
		CI_DevPrependReplyHeaderExt( pComBuf, CM_SC_UNCONNECTED_SEND, bGRC, iERC, iLeTransId );
	}
	else
	{
#endif
		CB_ClearComBuf( pComBuf );
		pComBuf->pData--;
		CB_PreSetComBuf( pComBuf, bConnectionPath_size );
		CI_PrependReplyHeaderExt( pComBuf, CM_SC_UNCONNECTED_SEND, bGRC, iERC );
#ifdef	CD_GN_OBJECTS
	}
#endif
	GS_ReturnTrrblCombuf( pTrrbl );
	return;
}

/*---------------------------------------------------------------------------
** cm_BuildBridgeFwdOpen()
**---------------------------------------------------------------------------
*/
CB_ComBufType	*cm_BuildBridgeFwdOpen( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount )
{
	CB_ComBufType		*pComBuf;
	UINT16				iPathSize;
	CM_LeFwdOpenType	*psLeFwdOpen;
	CI_IoiCIType		*psIoi;

	if( pConnRecord->pFoBridgePathComBuf != NULL )
	{
		iPathSize = CB_GetDataSizeComBuf( pConnRecord->pFoBridgePathComBuf );
		*piBridgeCount = CI_BridgeCountCalc( iPathSize, CB_GetDataPtrComBuf( pConnRecord->pFoBridgePathComBuf ) );
		pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeFwdOpenType ) + iPathSize );
		CB_PrependComBuf( pComBuf, CB_GetDataPtrComBuf( pConnRecord->pFoBridgePathComBuf ), iPathSize );
	}
	else
	{
		iPathSize = 0;
		*piBridgeCount = 0;
		pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeFwdOpenType ) );
	}
	CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdOpenType ) );
	psLeFwdOpen = CB_GetDataPtrComBuf( pComBuf );

	psLeFwdOpen->bOpenPriorityTickTime = pConnRecord->bOpenPriorityTickTime;
	psLeFwdOpen->bOpenTimeoutTicks	   = pConnRecord->bOpenTimeoutTicks;

	if( pConnRecord->iPortId == CD_GENERAL_PORT )
	{
		UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], pConnRecord->sOTConnId.lT32 );
		UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], pConnRecord->sTOConnId.lT32 );
	}
	else
	{
		if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], pConnRecord->sOTConnId.lT32 );
		}
		else
		{
			UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], 0 );
		}
		if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
		{
			UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], pConnRecord->sTOConnId.lT32 );
		}
		else
		{
			UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], 0 );
		}
	}
	psLeFwdOpen->iLeOConnectionSn	= UC_iTOiLe( pConnRecord->iOConnectionSn );
	psLeFwdOpen->iLeOVendorId		= UC_iTOiLe( pConnRecord->iOVendorId );
	UC_lTObSwap( &psLeFwdOpen->lLeODeviceSn[ 0 ], pConnRecord->lODeviceSn );

	psLeFwdOpen->bTimeoutMult		= pConnRecord->bTimeoutMult;

	UC_lTObSwap( &psLeFwdOpen->lLeOTRpi[0], pConnRecord->lOTApi );
	psLeFwdOpen->iLeOTConnParams	= UC_iTOiLe( pConnRecord->iOTConnParams );

	UC_lTObSwap( &psLeFwdOpen->lLeTORpi[0], pConnRecord->lTOApi );
	psLeFwdOpen->iLeTOConnParams	= UC_iTOiLe( pConnRecord->iTOConnParams );

	psLeFwdOpen->bClassTrigger		= pConnRecord->bClassTrigger;
	psLeFwdOpen->bConnPathSize		= (UINT8)( iPathSize >> 1 );

	psLeFwdOpen->bReserved			= 0x00;
	psLeFwdOpen->iReserved			= 0x0000;
	/*
	** Build the IOI portion of the packet in the combuf.
	*/
	CB_ExpandComBuf( pComBuf, sizeof( CI_IoiCIType ) );
	psIoi = CB_GetDataPtrComBuf( pComBuf );

	psIoi->bService 	= CM_SC_FWD_OPEN;
	psIoi->bIoiSize 	= 2;
	psIoi->bClassSeg	= CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_8_BIT;
	psIoi->bClass		= CM_CLASS_NUMBER;
	psIoi->bInstanceSeg = CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_8_BIT;
	psIoi->bInstance	= 1;

	return( pComBuf );
}

/*---------------------------------------------------------------------------
** cm_IssueBridgeFwdOpen()
**---------------------------------------------------------------------------
*/
void	cm_IssueBridgeFwdOpen( CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType		*pComBuf;
	UM_ClientTrrblType	*pTrrblUcmm;
	UINT16				iBridgeCount;

	pComBuf = cm_BuildBridgeFwdOpen( pConnRecord, &iBridgeCount );

	pTrrblUcmm = GS_NewTrrbl( UM_ClientTrrblType );
	pTrrblUcmm->eRequest					= TREQ_UCMM_CLIENT_REQUEST;
	pTrrblUcmm->xReturnQueue				= CM_xQid;
	pTrrblUcmm->xUserHandle 				= (void *)pConnRecord->iRecordId;
	pTrrblUcmm->nTimeout					= CM_DecodeTimePerTickAndTicks( pConnRecord->bOpenPriorityTickTime, pConnRecord->bOpenTimeoutTicks );
	pTrrblUcmm->pRequest					= pComBuf;
	pTrrblUcmm->pResponse					= NULL;
	pTrrblUcmm->iPort						= pConnRecord->iPortId;
	pTrrblUcmm->lDestMac					= pConnRecord->lMacId;
	pTrrblUcmm->bFixedTag					= cm_FixedTagBuild( pConnRecord->iPortId, (UINT8)pConnRecord->lMacId, pComBuf );
	pTrrblUcmm->bUcmmCode					= UM_REQUEST_ACKED;
	pTrrblUcmm->sMessageType.BIT.bRequest	= CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType		= CD_MSG_TP_FORWARD_OPEN;
	pTrrblUcmm->sMessageType.BIT.bClass		= pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK;
	pTrrblUcmm->bRemainHops					= ( UINT8 )iBridgeCount;
	pTrrblUcmm->pConnRecord 				= (void *)pConnRecord;
#ifdef EN_USE_CLASS_1
	if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) &&
		( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	   || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
	{
		pTrrblUcmm->iOTPort 				= pConnRecord->iTxSocPort;
		pTrrblUcmm->iTOPort 				= pConnRecord->iRxSocPort;
		pTrrblUcmm->lOTAddr 				= pConnRecord->lTxSocAddr;
		pTrrblUcmm->lTOAddr 				= pConnRecord->lRxSocAddr;
	}
	else
	{
		pTrrblUcmm->iOTPort 				= 0;
		pTrrblUcmm->iTOPort 				= 0;
		pTrrblUcmm->lOTAddr 				= 0;
		pTrrblUcmm->lTOAddr 				= 0;
	}
#endif
	GS_PutMsgQueue( UM_xQid, pTrrblUcmm );

	pConnRecord->lSteps |= CM_PT_FO_ISSUED;
}

#ifdef CM_USE_LARGE_FOPEN
/*---------------------------------------------------------------------------
** cm_BuildBridgeLargeFwdOpen()
**---------------------------------------------------------------------------
*/
CB_ComBufType	*cm_BuildBridgeLargeFwdOpen( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount )
{
	CB_ComBufType			*pComBuf;
	UINT16					iPathSize;
	CI_IoiCIType			*psIoi;
	CM_LeLargeFwdOpenType	*psLeFwdOpen;
	UINT32					lConnParamsWork;

	if( pConnRecord->pFoBridgePathComBuf != NULL )
	{
		iPathSize = CB_GetDataSizeComBuf( pConnRecord->pFoBridgePathComBuf );
		*piBridgeCount = CI_BridgeCountCalc( iPathSize, CB_GetDataPtrComBuf( pConnRecord->pFoBridgePathComBuf ) );
		pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeLargeFwdOpenType ) + iPathSize );
		CB_PrependComBuf( pComBuf, CB_GetDataPtrComBuf( pConnRecord->pFoBridgePathComBuf ), iPathSize );
	}
	else
	{
		iPathSize = 0;
		*piBridgeCount = 0;
		pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeLargeFwdOpenType ) );
	}

	CB_ExpandComBuf( pComBuf, sizeof( CM_LeLargeFwdOpenType ) );
	psLeFwdOpen = CB_GetDataPtrComBuf( pComBuf );

	psLeFwdOpen->bOpenPriorityTickTime = pConnRecord->bOpenPriorityTickTime;
	psLeFwdOpen->bOpenTimeoutTicks	   = pConnRecord->bOpenTimeoutTicks;

	if( pConnRecord->iPortId == CD_GENERAL_PORT )
	{
		UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], pConnRecord->sOTConnId.lT32 );
		UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], pConnRecord->sTOConnId.lT32 );
	}
	else
	{
		if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], pConnRecord->sOTConnId.lT32 );
		}
		else
		{
			UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], 0 );
		}
		if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
		{
			UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], pConnRecord->sTOConnId.lT32 );
		}
		else
		{
			UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], 0 );
		}
	}
	psLeFwdOpen->iLeOConnectionSn	= UC_iTOiLe( pConnRecord->iOConnectionSn );
	psLeFwdOpen->iLeOVendorId		= UC_iTOiLe( pConnRecord->iOVendorId );
	UC_lTObSwap( &psLeFwdOpen->lLeODeviceSn[ 0 ], pConnRecord->lODeviceSn );

	psLeFwdOpen->bTimeoutMult		= pConnRecord->bTimeoutMult;

	UC_lTObSwap( &psLeFwdOpen->lLeOTRpi[0], pConnRecord->lOTApi );
	UC_lTObSwap( &psLeFwdOpen->lLeTORpi[0], pConnRecord->lTOApi );

	lConnParamsWork = ( UINT32 )( pConnRecord->iOTConnParams );
	lConnParamsWork = ( lConnParamsWork << 16 ) & 0xFE000000;
	lConnParamsWork |= ( UINT32 )( pConnRecord->iTxDataSize + 2 ); /* Exchange iRx -> iTx at ProcessBridgeLargeFwdOpen */
	UC_lTObSwap( &psLeFwdOpen->lLeOTConnParams[ 0 ], lConnParamsWork );

	lConnParamsWork = ( UINT32 )( pConnRecord->iTOConnParams );
	lConnParamsWork = ( lConnParamsWork << 16 ) & 0xFE000000;
	lConnParamsWork |= ( UINT32 )( pConnRecord->iRxDataSize + 2 );	/* Exchange iTx -> iRx at ProcessBridgeLargeFwdOpen */
	UC_lTObSwap( &psLeFwdOpen->lLeTOConnParams[ 0 ], lConnParamsWork );

	psLeFwdOpen->bClassTrigger		= pConnRecord->bClassTrigger;
	psLeFwdOpen->bConnPathSize		= (UINT8)( iPathSize >> 1 );

	psLeFwdOpen->bReserved			= 0x00;
	psLeFwdOpen->iReserved			= 0x0000;
	/*
	** Build the IOI portion of the packet in the combuf.
	*/
	CB_ExpandComBuf( pComBuf, sizeof( CI_IoiCIType ) );
	psIoi = CB_GetDataPtrComBuf( pComBuf );
	psIoi->bService 	= CM_SC_LARGE_FWD_OPEN;
	psIoi->bIoiSize 	= 2;
	psIoi->bClassSeg	= CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_8_BIT;
	psIoi->bClass		= CM_CLASS_NUMBER;
	psIoi->bInstanceSeg = CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_8_BIT;
	psIoi->bInstance	= 1;

	return( pComBuf );
}

/*---------------------------------------------------------------------------
** cm_IssueBridgeLargeFwdOpen()
**---------------------------------------------------------------------------
*/
void	cm_IssueBridgeLargeFwdOpen( CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType		*pComBuf;
	UM_ClientTrrblType	*pTrrblUcmm;
	UINT16				iBridgeCount;


	pComBuf = cm_BuildBridgeLargeFwdOpen( pConnRecord, &iBridgeCount );

	pTrrblUcmm = GS_NewTrrbl( UM_ClientTrrblType );
	pTrrblUcmm->eRequest					= TREQ_UCMM_CLIENT_REQUEST;
	pTrrblUcmm->xReturnQueue				= CM_xQid;
	pTrrblUcmm->xUserHandle 				= (void *)pConnRecord->iRecordId;
	pTrrblUcmm->nTimeout					= CM_DecodeTimePerTickAndTicks( pConnRecord->bOpenPriorityTickTime, pConnRecord->bOpenTimeoutTicks );
	pTrrblUcmm->pRequest					= pComBuf;
	pTrrblUcmm->pResponse					= NULL;
	pTrrblUcmm->iPort						= pConnRecord->iPortId;
	pTrrblUcmm->lDestMac					= pConnRecord->lMacId;
	pTrrblUcmm->bFixedTag					= cm_FixedTagBuild( pConnRecord->iPortId, (UINT8)pConnRecord->lMacId, pComBuf );
	pTrrblUcmm->bUcmmCode					= UM_REQUEST_ACKED;
	pTrrblUcmm->sMessageType.BIT.bRequest	= CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType		= CD_MSG_TP_FORWARD_OPEN;
	pTrrblUcmm->sMessageType.BIT.bClass		= pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK;
	pTrrblUcmm->bRemainHops					= ( UINT8 )iBridgeCount;
	pTrrblUcmm->pConnRecord 				= (void *)pConnRecord;
#ifdef EN_USE_CLASS_1
	if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) &&
		( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	   || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
	{
		pTrrblUcmm->iOTPort 				= pConnRecord->iTxSocPort;
		pTrrblUcmm->iTOPort 				= pConnRecord->iRxSocPort;
		pTrrblUcmm->lOTAddr 				= pConnRecord->lTxSocAddr;
		pTrrblUcmm->lTOAddr 				= pConnRecord->lRxSocAddr;
	}
	else
	{
		pTrrblUcmm->iOTPort 				= 0;
		pTrrblUcmm->iTOPort 				= 0;
		pTrrblUcmm->lOTAddr 				= 0;
		pTrrblUcmm->lTOAddr 				= 0;
	}
#endif
	GS_PutMsgQueue( UM_xQid, pTrrblUcmm );

	pConnRecord->lSteps |= CM_PT_FO_ISSUED;
}
#endif

/*---------------------------------------------------------------------------
** cm_IssueBridgeFwdClose()
**---------------------------------------------------------------------------
*/
void	cm_IssueBridgeFwdClose( CM_ConnectionRecordType *pConnRecord )
{
	UINT16				iPathSize;
	CB_ComBufType		*pComBuf;
	CM_LeFwdCloseType	*psLeFwdClose;
	CI_IoiCIType		*psIoi;
	UM_ClientTrrblType	*pTrrblUcmm;
	UINT16				iBridgeCount;

	if( pConnRecord->pFcBridgePathComBuf != NULL )
	{
		iPathSize = CB_GetDataSizeComBuf( pConnRecord->pFcBridgePathComBuf );
		iBridgeCount = CI_BridgeCountCalc( iPathSize, CB_GetDataPtrComBuf( pConnRecord->pFcBridgePathComBuf ) );
		pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeFwdCloseType ) + iPathSize );
		CB_PrependComBuf( pComBuf, CB_GetDataPtrComBuf( pConnRecord->pFcBridgePathComBuf ), iPathSize );
	}
	else
	{
		iPathSize = 0;
		iBridgeCount = 0;
		pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeFwdCloseType ) );
	}
	CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdCloseType ) );
	psLeFwdClose = CB_GetDataPtrComBuf( pComBuf );

	psLeFwdClose->bOpenPriorityTickTime = pConnRecord->bClosePriorityTickTime;
	psLeFwdClose->bOpenTimeoutTicks 	= pConnRecord->bCloseTimeoutTicks;
	psLeFwdClose->iLeOConnectionSn		= UC_iTOiLe( pConnRecord->iOConnectionSn );
	psLeFwdClose->iLeOVendorId			= UC_iTOiLe( pConnRecord->iOVendorId );
	UC_lTObSwap( &psLeFwdClose->lLeODeviceSn[ 0 ], pConnRecord->lODeviceSn );

	psLeFwdClose->bClosePathSize		= (UINT8)( iPathSize >> 1 );
	psLeFwdClose->bReserved 			= 0x00;
	/*
	** Build the IOI portion of the packet in the combuf.
	*/
	CB_ExpandComBuf( pComBuf, sizeof( CI_IoiCIType ) );
	psIoi = CB_GetDataPtrComBuf( pComBuf );
	psIoi->bService 	= CM_SC_FWD_CLOSE;
	psIoi->bIoiSize 	= 2;
	psIoi->bClassSeg	= CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_8_BIT;
	psIoi->bClass		= CM_CLASS_NUMBER;
	psIoi->bInstanceSeg = CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_8_BIT;
	psIoi->bInstance	= 1;
	/*
	** Issue the forward close packet to the target.
	*/
	pTrrblUcmm = GS_NewTrrbl( UM_ClientTrrblType );
	pTrrblUcmm->eRequest					= TREQ_UCMM_CLIENT_REQUEST;
	pTrrblUcmm->xReturnQueue				= CM_xQid;
	pTrrblUcmm->xUserHandle 				= (void *)pConnRecord->iRecordId;
	pTrrblUcmm->nTimeout					= CM_DecodeTimePerTickAndTicks( pConnRecord->bClosePriorityTickTime, pConnRecord->bCloseTimeoutTicks );
	pTrrblUcmm->pRequest					= pComBuf;
	pTrrblUcmm->pResponse					= NULL;
	pTrrblUcmm->iPort						= pConnRecord->iPortId;
	pTrrblUcmm->lDestMac					= pConnRecord->lMacId;
	pTrrblUcmm->bFixedTag					= cm_FixedTagBuild( pConnRecord->iPortId, (UINT8)pConnRecord->lMacId, pComBuf );
	pTrrblUcmm->bUcmmCode					= UM_REQUEST_ACKED;
	pTrrblUcmm->sMessageType.BIT.bRequest	= CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType		= ( !pConnRecord->fClosePasses ) ? CD_MSG_TP_FORWARD_CLOSE : CD_MSG_TP_FORWARD_CLOSE_PASSES;
	pTrrblUcmm->sMessageType.BIT.bClass		= pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK;
	pTrrblUcmm->bRemainHops					= ( UINT8 )iBridgeCount;
	pTrrblUcmm->pConnRecord 				= (void *)pConnRecord;
#ifdef EN_USE_CLASS_1
	pTrrblUcmm->iOTPort 					= 0;
	pTrrblUcmm->iTOPort 					= 0;
	pTrrblUcmm->lOTAddr 					= 0;
	pTrrblUcmm->lTOAddr 					= 0;
#endif
	GS_PutMsgQueue( UM_xQid, pTrrblUcmm );

	pConnRecord->lSteps |= CM_PT_FC_ISSUED;
}

/*---------------------------------------------------------------------------
** cm_IssueC1BridgeTransport()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
void	cm_IssueC1BridgeTransport( CM_ConnectionRecordType *pConnRecord, CM_ConnectionRecordType *pLinkRecord )
{
	CD_TransportTrrblType *pTrrbl;

	pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
	pTrrbl->eRequest		= TREQ_IO_BRIDGE_TRANSPORTS;
	pTrrbl->xReturnQueue	= CM_xQid;
	pTrrbl->iRecordId		= pConnRecord->iRecordId;
	pTrrbl->iSTxId			= pConnRecord->iTxTransportId;
	pTrrbl->iSRxId			= pConnRecord->iRxTransportId;
	pTrrbl->iATxId			= pLinkRecord->iTxTransportId;
	pTrrbl->iARxId			= pLinkRecord->iRxTransportId;
	pTrrbl->pConnRecord 	= (void *)pConnRecord;

	pConnRecord->lSteps |= CM_PT_B_TRAN_ISSUED;

	GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}
#endif

/*---------------------------------------------------------------------------
** cm_IssueC3BridgeTransport()
**---------------------------------------------------------------------------
*/
void	cm_IssueC3BridgeTransport( CM_ConnectionRecordType *pConnRecord, CM_ConnectionRecordType *pLinkRecord )
{
	CD_TransportTrrblType *pTrrbl;

	/*
	** Allocate and initialize a fresh transport tribble.
	*/
	pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
	pTrrbl->eRequest		= TREQ_BRIDGE_TRANSPORTS;
	pTrrbl->xReturnQueue	= CM_xQid;
	pTrrbl->iRecordId		= pConnRecord->iRecordId;
	pTrrbl->iTransportId	= pConnRecord->iTxTransportId;
	pTrrbl->iBridgeTid		= pLinkRecord->iTxTransportId;
	pTrrbl->pConnRecord 	= (void *)pConnRecord;

	pConnRecord->lSteps |= CM_PT_B_TRAN_ISSUED;
	/*
	** Send the request to the comm device task.
	*/
	GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_ProcessBridgeFwdOpen()
**---------------------------------------------------------------------------
*/
void	cm_ProcessBridgeFwdOpen( CD_PacketTrrblType *pTrrbl, CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType			*pComBuf;
	CM_LeFwdOpenType		*pLeFwdOpen;
	UINT32					LeDeviceSn;
	UINT8					*pbPath;
#ifdef	CD_GN_OBJECTS
	UINT8					*pbPathInter;
	UINT8					*pbPathInter2;
	CM_LeFwdOpenType		*pLeFwdOpenTrg;
#endif
	UINT16					iAddSize;
	UINT16					iBridgePathSize;
	UINT16					iObjStatus;
	CM_ConnectionRecordType *pTrg;
	UINT8					bConnPathSize;
	UINT32					lTimeout;
	UINT16 					iTrgPort;
	UINT8					bTrgClass;
#ifdef CM_USE_IO_BRIDGE
	cm_AppIfRecordType		*pAppIfRecord;
#endif

	pComBuf 		= pTrrbl->pComBuf;
	pLeFwdOpen		= (CM_LeFwdOpenType *)CB_GetDataPtrComBuf( pComBuf );
	LeDeviceSn		= UC_bTOlLong( &pLeFwdOpen->lLeODeviceSn[ 0 ] );
	bConnPathSize	= pConnRecord->bOpenPathSizeWord;
	if( ( pTrg = cm_MallocConnRec() ) == NULL )
	{
		cm_FreeConnRec( pConnRecord );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
#ifdef	CD_GN_OBJECTS
 	UC_CopyMemWords( pConnRecord->pFoPacket, (UINT16 *)pLeFwdOpen, CB_GetDataSizeComBuf( pComBuf ) >> 1 );
 	UC_CopyMemWords( pTrg->pFoPacket, (UINT16 *)pLeFwdOpen, CB_GetDataSizeComBuf( pComBuf ) >> 1 );
	pLeFwdOpenTrg = (CM_LeFwdOpenType *)( pTrg->pFoPacket );

	pbPathInter = (UINT8 *)pConnRecord->pFoPacket + sizeof( CM_LeFwdOpenType );
	pConnRecord->iRemainHops = CI_BridgeCountCalc( ( UINT16 )pLeFwdOpen->bConnPathSize << 1, pbPathInter ) - 1;
	pTrg->iRemainHops = pConnRecord->iRemainHops;

	pConnRecord->pbLeFoElxKeySeg 	= CI_SearchSegment( CI_LOGICAL_SEGMENT, CI_LOGICAL_SEG_KEY, CI_SEGMENT_TYPE_MASK | CI_LOGICAL_SEG_TYPE_MASK,
		pbPathInter, ( INT16 )pLeFwdOpen->bConnPathSize );
	pConnRecord->pbLeFoAppPathSeg	= CI_SearchSegment( CI_LOGICAL_SEGMENT, CI_LOGICAL_SEG_CLASS, CI_SEGMENT_TYPE_MASK | CI_LOGICAL_SEG_TYPE_MASK,
		pbPathInter, ( INT16 )pLeFwdOpen->bConnPathSize );
	pConnRecord->pbLeFoSafetySeg 	= CI_SearchSegment( CI_NETWORK_SEGMENT, CI_NETWORK_SEG_SAFETY, CI_SEGMENT_TYPE_MASK | CI_NETWORK_SEG_TYPE_MASK,
		pbPathInter, ( INT16 )pLeFwdOpen->bConnPathSize );

	pbPathInter2 = (UINT8 *)pTrg->pFoPacket + sizeof( CM_LeFwdOpenType );
	pTrg->pbLeFoElxKeySeg 	= ( pConnRecord->pbLeFoElxKeySeg == NULL ) ?
		NULL : (UINT8 *)( ( UINT32 )pbPathInter2 + ( ( UINT32 )pConnRecord->pbLeFoElxKeySeg - ( UINT32 )pbPathInter ) );
	pTrg->pbLeFoAppPathSeg	= ( pConnRecord->pbLeFoAppPathSeg == NULL ) ?
		NULL : (UINT8 *)( ( UINT32 )pbPathInter2 + ( ( UINT32 )pConnRecord->pbLeFoAppPathSeg - ( UINT32 )pbPathInter ) );
	pTrg->pbLeFoSafetySeg 	= ( pConnRecord->pbLeFoSafetySeg == NULL ) ?
		NULL : (UINT8 *)( ( UINT32 )pbPathInter2 + ( ( UINT32 )pConnRecord->pbLeFoSafetySeg - ( UINT32 )pbPathInter ) );
#endif
	pConnRecord->pLinkPri	= (void *)pTrg;
	pTrg->pLinkPri			= (void *)pConnRecord;
	pTrg->iState			= CM_PS_ORIGINATOR;
#ifdef	CM_USE_LARGE_FOPEN
	pTrg->fLargeOpen		= FALSE;
#endif
	/*
	** Get the port number, and test for valid port number.
	*/
	pbPath = (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + sizeof( CM_LeFwdOpenType ) );
	if( !cm_GetMacFromPath( pbPath, &iAddSize, &pTrg->iPortId, &pTrg->lMacId, &iObjStatus ) )
	{
		cm_FreeConnRec( pConnRecord );
		cm_FreeConnRec( pTrg );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_FWD_OPEN, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	pTrg->bClassTrigger 	= pConnRecord->bClassTrigger;
	iTrgPort 				= pTrg->iPortId;
	bTrgClass				= pTrg->bClassTrigger & CM_TCT_CLASS_MASK;
	/*
	** Calc timer
	*/
	lTimeout = ( UINT32 )CM_DecodeTimePerTickAndTicks( pLeFwdOpen->bOpenPriorityTickTime, pLeFwdOpen->bOpenTimeoutTicks );
	if( pTrrbl->fFixed )
	{
		/*
		** Receive from UCMM
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nUCMMTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nUCMMTimeout;
	}
	else
	{
		/*
		** Receive from Class3
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nLinkTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nLinkTimeout;
	}
	if( lTimeout == 0 )
	{
		cm_FreeConnRec( pConnRecord );
		cm_FreeConnRec( pTrg );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	CM_EncodeTimePerTickAndTicks( lTimeout, &pTrg->bOpenPriorityTickTime, &pTrg->bOpenTimeoutTicks );

	pConnRecord->bClosePriorityTickTime = pConnRecord->bOpenPriorityTickTime;
	pConnRecord->bCloseTimeoutTicks 	= pConnRecord->bOpenTimeoutTicks;
	pTrg->bClosePriorityTickTime		= pTrg->bOpenPriorityTickTime;
	pTrg->bCloseTimeoutTicks			= pTrg->bOpenTimeoutTicks;

	pTrg->lOTApi = pConnRecord->lOTApi;
	pTrg->lTOApi = pConnRecord->lTOApi;
	if( ( ( iTrgPort == CD_ETHERNET_PORT ) || ( iTrgPort == CD_GENERAL_PORT ) )
		&& ( ( bTrgClass == CM_TCT_CLASS_0 ) || ( bTrgClass == CM_TCT_CLASS_1 ) ) )
	{
		pTrg->lTxRpi = pTrg->lOTApi;
		pTrg->lRxRpi = pTrg->lTOApi;
	}
	pTrg->bTimeoutMult		= pConnRecord->bTimeoutMult;
	if( ( bTrgClass == CM_TCT_CLASS_0 ) || ( bTrgClass == CM_TCT_CLASS_1 ) )
	{
		pTrg->lTimeout	= cm_TimeOutCalculation( pTrg->lTOApi, pTrg->bTimeoutMult );
	}
	else
	{
		pTrg->lTimeout	= 0;
	}
#ifdef CD_SM_OBJECTS
	pTrg->bTxRate			= pConnRecord->bTxRate;
	pTrg->bTxStartNut		= pConnRecord->bTxStartNut;
#endif
	pTrg->iOConnectionSn	= pConnRecord->iOConnectionSn;
	pTrg->iOVendorId		= pConnRecord->iOVendorId;
	pTrg->lODeviceSn		= pConnRecord->lODeviceSn;
#ifdef CD_SM_OBJECTS
	if( !cm_TimeOutValueCheck( pTrg->lTOApi, pTrg ) )
	{
		cm_FreeConnRec( pConnRecord );
		cm_FreeConnRec( pTrg );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_RPI, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
#endif
	pTrg->iOTConnParams 	= pConnRecord->iOTConnParams;
	pTrg->iTOConnParams 	= pConnRecord->iTOConnParams;
	pTrg->iRxDataSize		= pConnRecord->iTxDataSize;
	pTrg->iTxDataSize		= pConnRecord->iRxDataSize;
	pTrg->fBridge		= TRUE;
	pTrg->xQid			= CD_p[ pConnRecord->iPortId ].xTxUnschedHiQid;
	pConnRecord->xQid	= CD_p[ iTrgPort ].xTxUnschedHiQid;
	if( ( iBridgePathSize = ( (UINT16)pLeFwdOpen->bConnPathSize << 1 ) - iAddSize ) != 0 )
	{
		if( ( pTrg->pFoBridgePathComBuf = CB_NewComBuf( iBridgePathSize ) ) == NULL )
		{
			cm_FreeConnRec( pConnRecord );
			cm_FreeConnRec( pTrg );
			cm_BuildFwdErrorReply( pComBuf,
								   pLeFwdOpen->iLeOConnectionSn,
								   pLeFwdOpen->iLeOVendorId,
								   LeDeviceSn,
								   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
			GS_ReturnTrrblCombuf( pTrrbl );
			return;
		}
		CB_PrependComBuf( pTrg->pFoBridgePathComBuf, pbPath + iAddSize, iBridgePathSize );
	}
	CB_ClearComBuf( pComBuf );
	/*
	** Fill in the tags in the connection record.
	** Leave the tags we pick 0.
	** The transport code will select a tag and fill in the details.
	*/
	pTrg->iRxTransportId 	= CM_TRAN_ID_UNSTARTED;
	pTrg->iTxTransportId	= CM_TRAN_ID_UNSTARTED;
	pTrg->fTransportSet 	= FALSE;
	pTrg->sOTConnId.lT32	= 0;
	pTrg->sTOConnId.lT32	= 0;
	/*
	** Fill in the tags in the connection record.
	** Leave the tags we pick 0.
	** The transport code will select a tag and fill in the details.
	*/
	if( ( bTrgClass == CM_TCT_CLASS_0 ) || ( bTrgClass == CM_TCT_CLASS_1 ) )
	{
		pTrg->iRxTransportId = CM_TRAN_ID_POSTPONED;
		pTrg->iTxTransportId = CM_TRAN_ID_POSTPONED;
		if( ( pTrg->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			/*
			** Originator to target connection (O-T) (We're the producer).
			** Multicast, we pick the tag.
			*/
			pTrg->iTxTransportId = CM_TRAN_ID_UNSTARTED;
#ifdef EN_USE_CLASS_1
			pTrg->eTxAddressing  = CD_ADM_SELF_MULTICAST;
#endif
		}
		else
		{
#ifdef EN_USE_CLASS_1
			pTrg->eTxAddressing  = CD_ADM_OTHER;
#endif
		}
		if( ( pTrg->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
		{
			/*
			** Target to originator connection (T-O) (We're the consumer).
			** Point to point, we pick the tag.
			*/
			pTrg->iRxTransportId = CM_TRAN_ID_UNSTARTED;
#ifdef EN_USE_CLASS_1
			pTrg->eRxAddressing  = CD_ADM_SELF_UNICAST;
#endif
		}
		else
		{
#ifdef EN_USE_CLASS_1
			pTrg->eRxAddressing  = CD_ADM_OTHER;
#endif
		}
	}
	/*
	** Hook the new connection record in at the head of the linked list.
	*/
	pConnRecord->iState |= CM_PS_OPENING;
	pTrg->iState		|= CM_PS_OPENING;

#ifdef CM_USE_IO_BRIDGE
	if( iTrgPort == CD_GENERAL_PORT )
	{
		UC_lTObSwap( &( pLeFwdOpenTrg->sLeOTConnId.aT32[ 0 ] ), 0xFFFFFFFF );
		UC_lTObSwap( &( pLeFwdOpenTrg->sLeTOConnId.aT32[ 0 ] ), 0xFFFFFFFF );
	}
	if( ( bTrgClass == CM_TCT_CLASS_0 ) || ( bTrgClass == CM_TCT_CLASS_1 ) )
	{
		/*
		** Originator to Target
		*/
		if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			if( ( pTrg->xTxAppSpecific = (void *)( cm_SearchAppMultiOrg( pConnRecord->iPortId, pConnRecord->lMacId, pConnRecord->sOTConnId.lT32 ) ) ) == NULL )
			{
				if( ( pTrg->xTxAppSpecific = (void *)( cm_BridgeAppOpen( pTrg->iTxDataSize,
																		 pConnRecord->iPortId,
																		 pConnRecord->lMacId,
																		 pTrg->iPortId,
																		 pTrg->lMacId,
																		 pConnRecord->sOTConnId.lT32,
																		 TRUE ) ) ) == NULL )
				{
					cm_FreeConnRec( pConnRecord );
					cm_FreeConnRec( pTrg );
					cm_BuildFwdErrorReply( pComBuf,
										   pLeFwdOpen->iLeOConnectionSn,
										   pLeFwdOpen->iLeOVendorId,
										   LeDeviceSn,
										   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
					GS_ReturnTrrblCombuf( pTrrbl );
					return;
				}
			}
			else
			{
				pAppIfRecord = (cm_AppIfRecordType *)pTrg->xTxAppSpecific;
				if( iTrgPort == CD_GENERAL_PORT )
				{
					UC_lTObSwap( &( pLeFwdOpenTrg->sLeOTConnId.aT32[ 0 ] ), pAppIfRecord->lOriginatorConnId );
				}
				if( iTrgPort == CD_ETHERNET_PORT )
				{
					pTrg->sOTConnId.lT32 	= pAppIfRecord->lOriginatorConnId;
					pTrg->LeTxTag.DWORD 	= pTrg->sOTConnId.lT32;
					pTrg->iTxTransportId	= pAppIfRecord->lOriginatorTransportId;
					pTrg->iTxSocPort		= pAppIfRecord->iSocPort;
					pTrg->lTxSocAddr		= pAppIfRecord->lSocAddr;
				}
			}
		}
		else
		{
			if( ( pTrg->xTxAppSpecific = (void *)( cm_BridgeAppOpen( pTrg->iTxDataSize,
																	 pConnRecord->iPortId,
																	 pConnRecord->lMacId,
																	 pTrg->iPortId,
																	 pTrg->lMacId,
																	 0xFFFFFFFF,
																	 FALSE ) ) ) == NULL )
			{
				cm_FreeConnRec( pConnRecord );
				cm_FreeConnRec( pTrg );
				cm_BuildFwdErrorReply( pComBuf,
									   pLeFwdOpen->iLeOConnectionSn,
									   pLeFwdOpen->iLeOVendorId,
									   LeDeviceSn,
									   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
				GS_ReturnTrrblCombuf( pTrrbl );
				return;
			}
		}
		pConnRecord->xRxAppSpecific = pTrg->xTxAppSpecific;
		/*
		** Target to Originator
		*/
		if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			if( ( pTrg->xRxAppSpecific = (void *)( cm_BridgeAppOpen( pTrg->iRxDataSize,
																	 pConnRecord->iPortId,
																	 pConnRecord->lMacId,
																	 pTrg->iPortId,
																	 pTrg->lMacId,
																	 0xFFFFFFFF,
																	 TRUE ) ) ) == NULL )
			{
				cm_FreeConnRec( pConnRecord );
				cm_FreeConnRec( pTrg );
				cm_BuildFwdErrorReply( pComBuf,
									   pLeFwdOpen->iLeOConnectionSn,
									   pLeFwdOpen->iLeOVendorId,
									   LeDeviceSn,
									   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
				GS_ReturnTrrblCombuf( pTrrbl );
				return;
			}
		}
		else
		{
			if( ( pTrg->xRxAppSpecific = (void *)( cm_BridgeAppOpen( pTrg->iRxDataSize,
																	 pConnRecord->iPortId,
																	 pConnRecord->lMacId,
																	 pTrg->iPortId,
																	 pTrg->lMacId,
																	 0xFFFFFFFF,
																	 FALSE ) ) ) == NULL )
			{
				cm_FreeConnRec( pConnRecord );
				cm_FreeConnRec( pTrg );
				cm_BuildFwdErrorReply( pComBuf,
									   pLeFwdOpen->iLeOConnectionSn,
									   pLeFwdOpen->iLeOVendorId,
									   LeDeviceSn,
									   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
				GS_ReturnTrrblCombuf( pTrrbl );
				return;
			}
		}
		pConnRecord->xTxAppSpecific 	= pTrg->xRxAppSpecific;

		pConnRecord->pTxGetBuffFunction = cm_BridgeTxGetBuff;
		pConnRecord->pTxCopyFunction	= cm_BridgeTxLock;
		pTrg->pTxGetBuffFunction		= cm_BridgeTxGetBuff;
		pTrg->pTxCopyFunction			= cm_BridgeTxLock;
	}
#endif
#ifdef	CD_GN_OBJECTS
	if( ( pTrg->iPortId == CD_GENERAL_PORT ) &&
		( ( ( pTrg->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	   || ( ( pTrg->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
	{
		pTrg->sLeOTConnIdSave.lT32 = UC_bTOlLong( &( pLeFwdOpenTrg->sLeOTConnId.aT32[ 0 ] ) );
		pTrg->sLeTOConnIdSave.lT32 = UC_bTOlLong( &( pLeFwdOpenTrg->sLeTOConnId.aT32[ 0 ] ) );
	}
#endif
#ifdef	CD_GN_OBJECTS
	cm_s.sCurrentRec.iRecordId 	= pConnRecord->iRecordId;
	cm_s.sCurrentRec.fForward	= TRUE;
	cm_s.sCurrentRec.iDisPortId	= pTrg->iPortId;
	cm_s.sCurrentRec.lDisMacId	= pTrg->lMacId;
#endif
#if 0
	GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
	{
#endif
		LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pConnRecord );
		LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pTrg );
#if 0
	}
	GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
	cm_ContinueProcessing( pTrg );
}

/*---------------------------------------------------------------------------
** cm_ProcessBridgeLargeFwdOpen()
**---------------------------------------------------------------------------
*/
#ifdef	CM_USE_LARGE_FOPEN
void	cm_ProcessBridgeLargeFwdOpen( CD_PacketTrrblType *pTrrbl, CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType			*pComBuf;
	CM_LeLargeFwdOpenType	*pLeFwdOpen;
	UINT32					LeDeviceSn;
	UINT8					*pbPath;
	UINT16					iAddSize;
	UINT16					iBridgePathSize;
	UINT16					iObjStatus;
	CM_ConnectionRecordType *pTrg;
	UINT8					bConnPathSize;
	UINT32					lTimeout;
	UINT8					iAddStatusSize;
	UINT16					iAddStatus[ 2 ];


	pComBuf 		= pTrrbl->pComBuf;
	pLeFwdOpen		= (CM_LeLargeFwdOpenType *)CB_GetDataPtrComBuf( pComBuf );
	LeDeviceSn		= UC_bTOlLong( &pLeFwdOpen->lLeODeviceSn[ 0 ] );
	bConnPathSize	= pConnRecord->bOpenPathSizeWord;

	if( ( pTrg = cm_MallocConnRec() ) == NULL )
	{
		cm_FreeConnRec( pConnRecord );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	pConnRecord->pLinkPri	= (void *)pTrg;
	pTrg->pLinkPri			= (void *)pConnRecord;
	pTrg->iState			= CM_PS_ORIGINATOR;
	pTrg->fLargeOpen		= TRUE;
	/*
	** Get the port number, and test for valid port number.
	*/
	pbPath = (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + sizeof( CM_LeLargeFwdOpenType ) );
	if( !cm_GetMacFromPath( pbPath, &iAddSize, &pTrg->iPortId, &pTrg->lMacId, &iObjStatus ) )
	{
		cm_FreeConnRec( pConnRecord );
		cm_FreeConnRec( pTrg );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	/*
	** Calc timer
	*/
	lTimeout = (UINT32)CM_DecodeTimePerTickAndTicks( pLeFwdOpen->bOpenPriorityTickTime, pLeFwdOpen->bOpenTimeoutTicks );
	if( pTrrbl->fFixed )
	{
		/*
		** Receive from UCMM
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nUCMMTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nUCMMTimeout;
	}
	else
	{
		/*
		** Receive from Class3
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nLinkTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nLinkTimeout;
	}
	if( lTimeout == 0 )
	{
		cm_FreeConnRec( pConnRecord );
		cm_FreeConnRec( pTrg );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	CM_EncodeTimePerTickAndTicks( lTimeout, &pTrg->bOpenPriorityTickTime, &pTrg->bOpenTimeoutTicks );

	pConnRecord->bClosePriorityTickTime = pConnRecord->bOpenPriorityTickTime;
	pConnRecord->bCloseTimeoutTicks 	= pConnRecord->bOpenTimeoutTicks;
	pTrg->bClosePriorityTickTime		= pTrg->bOpenPriorityTickTime;
	pTrg->bCloseTimeoutTicks			= pTrg->bOpenTimeoutTicks;

	pTrg->lOTApi			= pConnRecord->lOTApi;
	pTrg->lTOApi			= pConnRecord->lTOApi;
#ifdef CD_SM_OBJECTS
	pTrg->bTxRate			= pConnRecord->bTxRate;
	pTrg->bTxStartNut		= pConnRecord->bTxStartNut;
#endif
	pTrg->bTimeoutMult		= pConnRecord->bTimeoutMult;
	pTrg->lTimeout			= cm_TimeOutCalculation( pTrg->lTOApi, pTrg->bTimeoutMult );
	pTrg->bClassTrigger 	= pConnRecord->bClassTrigger;

	pTrg->iOConnectionSn	= pConnRecord->iOConnectionSn;
	pTrg->iOVendorId		= pConnRecord->iOVendorId;
	pTrg->lODeviceSn		= pConnRecord->lODeviceSn;

#ifdef CD_SM_OBJECTS
	if( !cm_TimeOutValueCheck( pTrg->lTOApi, pTrg ) )
	{
		cm_FreeConnRec( pConnRecord );
		cm_FreeConnRec( pTrg );
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdOpen->iLeOConnectionSn,
							   pLeFwdOpen->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_RPI, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
#endif
	pTrg->iOTConnParams = pConnRecord->iOTConnParams;
	pTrg->iTOConnParams = pConnRecord->iTOConnParams;
	pTrg->iRxDataSize	= pConnRecord->iTxDataSize;
	pTrg->iTxDataSize	= pConnRecord->iRxDataSize;
	if( ( pLeFwdOpen->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_3 )
	{
		if( ( pTrg->iRxDataSize > ( CD_p[ pTrg->iPortId ].iPortSize - 2 ) ) ||
			( pTrg->iTxDataSize > ( CD_p[ pTrg->iPortId ].iPortSize - 2 ) ) )
		{
			iAddStatusSize	= ( sizeof( UINT16 ) * 2 ) >> 1;
			iAddStatus[ 0 ]	= CM_ERC_BAD_CONN_SIZE;
			iAddStatus[ 1 ]	= CD_p[ pTrg->iPortId ].iPortSize;

			cm_FreeConnRec( pConnRecord );
			cm_FreeConnRec( pTrg );
			cm_BuildFwdErrorReplyAdd( pComBuf,
									  pLeFwdOpen->iLeOConnectionSn,
									  pLeFwdOpen->iLeOVendorId,
									  LeDeviceSn,
									  CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, iAddStatusSize, &iAddStatus[ 0 ], bConnPathSize );
			GS_ReturnTrrblCombuf( pTrrbl );
			return;
		}
	}
	pTrg->fBridge		= TRUE;
	pTrg->xQid			= CD_p[ pConnRecord->iPortId ].xTxUnschedHiQid;
	pConnRecord->xQid	= CD_p[ pTrg->iPortId ].xTxUnschedHiQid;
	if( ( iBridgePathSize = ( (UINT16)pLeFwdOpen->bConnPathSize << 1 ) - iAddSize ) != 0 )
	{
		if( ( pTrg->pFoBridgePathComBuf = CB_NewComBuf( iBridgePathSize ) ) == NULL )
		{
			cm_FreeConnRec( pConnRecord );
			cm_FreeConnRec( pTrg );
			cm_BuildFwdErrorReply( pComBuf,
								   pLeFwdOpen->iLeOConnectionSn,
								   pLeFwdOpen->iLeOVendorId,
								   LeDeviceSn,
								   CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
			GS_ReturnTrrblCombuf( pTrrbl );
			return;
		}
		CB_PrependComBuf( pTrg->pFoBridgePathComBuf, pbPath + iAddSize, iBridgePathSize );
	}
	CB_ClearComBuf( pComBuf );
	/*
	** Fill in the tags in the connection record.
	** Leave the tags we pick 0.
	** The transport code will select a tag and fill in the details.
	*/
	pTrg->fTransportSet 	= FALSE;
	pTrg->sOTConnId.lT32	= 0;
	pTrg->sTOConnId.lT32	= 0;
	/*
	** Hook the new connection record in at the head of the linked list.
	*/
	pConnRecord->iState |= CM_PS_OPENING;
	pTrg->iState		|= CM_PS_OPENING;
#ifdef	CD_GN_OBJECTS
	cm_s.sCurrentRec.iRecordId 	= pConnRecord->iRecordId;
	cm_s.sCurrentRec.fForward	= TRUE;
	cm_s.sCurrentRec.iDisPortId	= pTrg->iPortId;
	cm_s.sCurrentRec.lDisMacId	= pTrg->lMacId;
#endif
#if 0
	GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
	{
#endif
		LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pConnRecord );
		LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pTrg );
#if 0
	}
	GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
	cm_ContinueProcessing( pTrg );
}
#endif

/*---------------------------------------------------------------------------
** cm_ProcessBridgeFwdClose()
**---------------------------------------------------------------------------
*/
void	cm_ProcessBridgeFwdClose( CD_PacketTrrblType *pTrrbl, CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType			*pComBuf;
	CM_LeFwdCloseType		*pLeFwdClose;
	CM_ConnectionRecordType *pLink;
	UINT8					*pbPath;
	UINT32					lTimeout;
	UINT8					bConnPathSize;
	UINT32					LeDeviceSn;
	UINT16					iPortId;
	UINT32					lMacId;
	UINT16					iAddSize;
	UINT16					iBridgePathSize;
	UINT16					iObjStatus;
#ifdef	CD_GN_OBJECTS
	UINT8					*pbPathInter;
	UINT8					*pbPathInter2;
#endif

	pComBuf 		= pTrrbl->pComBuf;
	pLeFwdClose 	= (CM_LeFwdCloseType *)CB_GetDataPtrComBuf( pComBuf );
	bConnPathSize	= pLeFwdClose->bClosePathSize;
	LeDeviceSn		= UC_bTOlLong( &pLeFwdClose->lLeODeviceSn[ 0 ] );
	if( pConnRecord->fClosePasses )
	{
		if( ( pLink = cm_MallocConnRec() ) == NULL )
		{
			cm_FreeConnRec( pConnRecord );
			cm_BuildFwdErrorReply( pComBuf,
								   pLeFwdClose->iLeOConnectionSn,
								   pLeFwdClose->iLeOVendorId,
								   LeDeviceSn,
								   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
			GS_ReturnTrrblCombuf( pTrrbl );
			return;
		}
		pConnRecord->pLinkPri	= (void *)pLink;
		pLink->pLinkPri			= (void *)pConnRecord;
		pLink->fClosePasses		= pConnRecord->fClosePasses;
		pLink->fBridge			= pConnRecord->fBridge;
		pLink->iState			= CM_PS_ORIGINATOR;
		pLink->lSteps			|= ( CM_PT_FO_ISSUED + CM_PT_FO_RETURNED );
		pLink->iOConnectionSn	= pConnRecord->iOConnectionSn;
		pLink->iOVendorId		= pConnRecord->iOVendorId;
		pLink->lODeviceSn		= pConnRecord->lODeviceSn;
	}
	else
	{
		pLink = pConnRecord->pLinkPri;
	}
#ifdef	CD_GN_OBJECTS
 	UC_CopyMemWords( pConnRecord->pFcPacket, (UINT16 *)pLeFwdClose, CB_GetDataSizeComBuf( pComBuf ) >> 1 );
 	UC_CopyMemWords( pLink->pFcPacket, (UINT16 *)pLeFwdClose, CB_GetDataSizeComBuf( pComBuf ) >> 1 );
	pConnRecord->fSetFcPacket	= TRUE;
	pLink->fSetFcPacket			= TRUE;

	pbPathInter = (UINT8 *)pConnRecord->pFcPacket + sizeof( CM_LeFwdCloseType );
	pConnRecord->pbLeFcElxKeySeg 	= CI_SearchSegment( CI_LOGICAL_SEGMENT, CI_LOGICAL_SEG_KEY, CI_SEGMENT_TYPE_MASK | CI_LOGICAL_SEG_TYPE_MASK,
		pbPathInter, ( INT16 )pLeFwdClose->bClosePathSize );
	pConnRecord->pbLeFcAppPathSeg	= CI_SearchSegment( CI_LOGICAL_SEGMENT, CI_LOGICAL_SEG_CLASS, CI_SEGMENT_TYPE_MASK | CI_LOGICAL_SEG_TYPE_MASK,
		pbPathInter, ( INT16 )pLeFwdClose->bClosePathSize );
	pConnRecord->pbLeFcSafetySeg 	= CI_SearchSegment( CI_NETWORK_SEGMENT, CI_NETWORK_SEG_SAFETY, CI_SEGMENT_TYPE_MASK | CI_NETWORK_SEG_TYPE_MASK,
		pbPathInter, ( INT16 )pLeFwdClose->bClosePathSize );

	pbPathInter2 = (UINT8 *)pLink->pFcPacket + sizeof( CM_LeFwdCloseType );
	pLink->pbLeFcElxKeySeg 	= ( pConnRecord->pbLeFcElxKeySeg == NULL ) ?
		NULL : (UINT8 *)( ( UINT32 )pbPathInter2 + ( ( UINT32 )pConnRecord->pbLeFcElxKeySeg - ( UINT32 )pbPathInter ) );
	pLink->pbLeFcAppPathSeg	= ( pConnRecord->pbLeFcAppPathSeg == NULL ) ?
		NULL : (UINT8 *)( ( UINT32 )pbPathInter2 + ( ( UINT32 )pConnRecord->pbLeFcAppPathSeg - ( UINT32 )pbPathInter ) );
	pLink->pbLeFcSafetySeg 	= ( pConnRecord->pbLeFcSafetySeg == NULL ) ?
		NULL : (UINT8 *)( ( UINT32 )pbPathInter2 + ( ( UINT32 )pConnRecord->pbLeFcSafetySeg - ( UINT32 )pbPathInter ) );
#endif
	/*
	** Get the port number, and test for valid port number.
	*/
	pbPath = (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + sizeof( CM_LeFwdCloseType ) );
	if( !cm_GetMacFromPath( pbPath, &iAddSize, &iPortId, &lMacId, &iObjStatus ) )
	{
		if( pConnRecord->fClosePasses )
		{
			cm_FreeConnRec( pConnRecord );
			cm_FreeConnRec( pLink );
		}
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdClose->iLeOConnectionSn,
							   pLeFwdClose->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	if( pConnRecord->fClosePasses )
	{
		pLink->iPortId	= iPortId;
		pLink->lMacId 	= lMacId;
#ifdef	CD_GN_OBJECTS
		if( pLink->iPortId == CD_GENERAL_PORT )
		{
			pLink->bClassTrigger = ( CI_CountSegment( CI_LOGICAL_SEGMENT, CI_LOGICAL_SEG_CLASS, CI_SEGMENT_TYPE_MASK | CI_LOGICAL_SEG_TYPE_MASK,
					 				 pbPathInter, ( INT16 )pLeFwdClose->bClosePathSize ) >= 3 ) ?
									 CM_TCT_CLASS_0 : CM_TCT_CLASS_3;
		}
#endif
	}
	else
	{
		if( ( pLink->iPortId != iPortId ) || ( pLink->lMacId != lMacId ) )
		{
			cm_BuildFwdErrorReply( pComBuf,
								   pLeFwdClose->iLeOConnectionSn,
								   pLeFwdClose->iLeOVendorId,
								   LeDeviceSn,
								   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_BAD_CLOSE, bConnPathSize );
			GS_ReturnTrrblCombuf( pTrrbl );
			return;
		}
	}
	/*
	** Calc timer
	*/
	lTimeout = (UINT32)CM_DecodeTimePerTickAndTicks( pLeFwdClose->bOpenPriorityTickTime, pLeFwdClose->bOpenTimeoutTicks );
	if( pTrrbl->fFixed )
	{
		/*
		** Receive from UCMM
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nUCMMTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nUCMMTimeout;
	}
	else
	{
		/*
		** Receive from Class3
		*/
		lTimeout = ( lTimeout < CD_p[ pTrrbl->iPort ].nLinkTimeout ) ? 0 : lTimeout - CD_p[ pTrrbl->iPort ].nLinkTimeout;
	}
	if( lTimeout == 0 )
	{
		if( pConnRecord->fClosePasses )
		{
			cm_FreeConnRec( pConnRecord );
			cm_FreeConnRec( pLink );
		}
		cm_BuildFwdErrorReply( pComBuf,
							   pLeFwdClose->iLeOConnectionSn,
							   pLeFwdClose->iLeOVendorId,
							   LeDeviceSn,
							   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_UCSEND_TIMED_OUT, bConnPathSize );
		GS_ReturnTrrblCombuf( pTrrbl );
		return;
	}
	CM_EncodeTimePerTickAndTicks( lTimeout, &pLink->bClosePriorityTickTime, &pLink->bCloseTimeoutTicks );

	if( ( iBridgePathSize = ( (UINT16)pLeFwdClose->bClosePathSize << 1 ) - iAddSize ) != 0 )
	{
		if( ( pLink->pFcBridgePathComBuf = CB_NewComBuf( iBridgePathSize ) ) == NULL )
		{
			if( pConnRecord->fClosePasses )
			{
				cm_FreeConnRec( pConnRecord );
				cm_FreeConnRec( pLink );
			}
			cm_BuildFwdErrorReply( pComBuf,
								   pLeFwdClose->iLeOConnectionSn,
								   pLeFwdClose->iLeOVendorId,
								   LeDeviceSn,
								   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
			GS_ReturnTrrblCombuf( pTrrbl );
			return;
		}
		CB_PrependComBuf( pLink->pFcBridgePathComBuf, pbPath + iAddSize, iBridgePathSize );
	}
	CB_ClearComBuf( pComBuf );
	/*
	** Save the forward close tribble for future use.
	** Adjust the connection state & continue processing.
	*/
	pConnRecord->pTrrblFC 		= pTrrbl;
	pConnRecord->iState  		|= CM_PS_CLOSING;
	pConnRecord->eCauseClose	= CM_CLOSE_FORWARD;
	if( pConnRecord->fClosePasses )
	{
#if 0
		GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
		{
#endif
			LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pConnRecord );
			LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pLink );
#if 0
		}
		GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
	}
#ifdef	CD_GN_OBJECTS
	cm_s.sCurrentRec.iRecordId 	= pConnRecord->iRecordId;
	cm_s.sCurrentRec.fForward	= TRUE;
	cm_s.sCurrentRec.iDisPortId	= pLink->iPortId;
	cm_s.sCurrentRec.lDisMacId	= pLink->lMacId;
#endif
	cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_BridgeContinueOpening()
**---------------------------------------------------------------------------
*/
void	cm_BridgeContinueOpening( CM_ConnectionRecordType *pConnRecord )
{
	CM_ConnectionRecordType *pLink;
	CB_ComBufType			*pComBuf;
#ifdef CM_USE_IO_BRIDGE
	cm_AppIfRecordType		*pAppIfRecord;
	CM_LeFwdOpenType		*pLeFwdOpenTrg;
#endif

	/*
	** If there are transports to start, get them started.
	** If all the transports that are to be started at this time aren't, bail.
	*/
	if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) &&
		( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	   || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
	{
		if( pConnRecord->iTxTransportId == CM_TRAN_ID_UNSTARTED )
		{
			cm_IssueNewTransport( pConnRecord, TRUE );
			pConnRecord->iTxTransportId = CM_TRAN_ID_STARTING;
		}
		if( pConnRecord->iRxTransportId == CM_TRAN_ID_UNSTARTED )
		{
			cm_IssueNewTransport( pConnRecord, FALSE );
			pConnRecord->iRxTransportId = CM_TRAN_ID_STARTING;
		}
		if( ( pConnRecord->iTxTransportId > CM_TRAN_ID_POSTPONED ) ||
			( pConnRecord->iRxTransportId > CM_TRAN_ID_POSTPONED ) )
		{
			return;
		}
	}
	else
	{
		if( !( pConnRecord->lSteps & CM_PT_R_TRAN_ISSUED ) )
		{
			cm_IssueReserveTransport( pConnRecord );
		}
		if( !( pConnRecord->lSteps & CM_PT_R_TRAN_RETURNED ) )
		{
			return;
		}
	}
	/*
	** If we're originating this connection,
	** issue the forward open packet to the target.
	** Wait for the response to continue processing.
	*/
	if( pConnRecord->iState & CM_PS_ORIGINATOR )
	{
		if( !( pConnRecord->lSteps & CM_PT_FO_ISSUED ) )
		{
/* LargeForwardOpen start */
#ifdef	CM_USE_LARGE_FOPEN
			if( pConnRecord->fLargeOpen == TRUE )
			{
				cm_IssueBridgeLargeFwdOpen( pConnRecord );
			}
			else
			{
				cm_IssueBridgeFwdOpen( pConnRecord );
			}
#else
			cm_IssueBridgeFwdOpen( pConnRecord );
#endif
/* LargeForwardOpen end */
			return;
		}
		if( !( pConnRecord->lSteps & CM_PT_FO_RETURNED ) )
		{
			return;
		}
	}
	if( !( pConnRecord->lSteps & CM_PT_S_TRAN_ISSUED ) )
	{
		cm_IssueStartTransport( pConnRecord );
	}
	if( !( pConnRecord->lSteps & CM_PT_S_TRAN_RETURNED ) )
	{
		return;
	}
	if( !( pConnRecord->iState & CM_PS_ORIGINATOR ) )
	{
		if( !( pConnRecord->lSteps & CM_PT_B_TRAN_ISSUED ) )
		{
			pLink = pConnRecord->pLinkPri;
			if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 ) ||
				( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
			{
#ifdef CM_USE_IO_BRIDGE
				cm_BridgeAppInfoSet( pConnRecord, pLink );
				cm_IssueC1BridgeTransport( pConnRecord, pLink );
#endif
			}
			else
			{
				cm_IssueC3BridgeTransport( pConnRecord, pLink );
			}
		}
		if( !( pConnRecord->lSteps & CM_PT_B_TRAN_RETURNED ) )
		{
			return;
		}
	}
	if( pConnRecord->iState & CM_PS_ORIGINATOR )
	{
		pConnRecord->iState |= CM_PS_OPEN;
		pLink = pConnRecord->pLinkPri;
#ifdef	CD_GN_OBJECTS
		pLink->pFoReplyPacketWordSize = pConnRecord->pFoReplyPacketWordSize;
	 	UC_CopyMemWords( pLink->pFoReplyPacket, pConnRecord->pFoReplyPacket, pLink->pFoReplyPacketWordSize );
#endif
#ifdef CM_USE_IO_BRIDGE
		if( pLink->iPortId == CD_GENERAL_PORT )
		{
			pAppIfRecord = (cm_AppIfRecordType *)pLink->xRxAppSpecific;
			if( pAppIfRecord->lTargetConnId != 0xFFFFFFFF )
			{
				pLeFwdOpenTrg = (CM_LeFwdOpenType *)( pLink->pFoPacket );
				UC_lTObSwap( &( pLeFwdOpenTrg->sLeOTConnId.aT32[ 0 ] ), pAppIfRecord->lTargetConnId );
				pLink->sOTConnId.lT32 = pAppIfRecord->lTargetConnId;
			}
			pAppIfRecord = (cm_AppIfRecordType *)pLink->xTxAppSpecific;
			if( pAppIfRecord->lTargetConnId != 0xFFFFFFFF )
			{
				pLeFwdOpenTrg = (CM_LeFwdOpenType *)( pLink->pFoPacket );
				UC_lTObSwap( &( pLeFwdOpenTrg->sLeTOConnId.aT32[ 0 ] ), pAppIfRecord->lTargetConnId );
				pLink->sTOConnId.lT32 = pAppIfRecord->lTargetConnId;
			}
		}
#endif
		cm_ContinueProcessing( pLink );
		return;
	}
	if( pConnRecord->bGenStatus == CI_GRC_SUCCESS )
	{
		pComBuf = pConnRecord->pTrrblFO->pComBuf;
		pLink = pConnRecord->pLinkPri;
		if( pConnRecord->iPortId == CD_GENERAL_PORT )
		{
#ifdef	CD_GN_OBJECTS
			CB_PrependComBuf( pComBuf,
							  (UINT8 *)pConnRecord->pFoReplyPacket + sizeof( CM_LeFwdOpenReplyType ),
							  ( ( UINT16 )pConnRecord->pFoReplyPacketWordSize << 1 ) - sizeof( CM_LeFwdOpenReplyType ) );
			if( pLink->pFwdOpenReplyData != NULL )
			{
				CB_DeleteComBuf( pLink->pFwdOpenReplyData );
				pLink->pFwdOpenReplyData = NULL;
			}
#endif
		}
		else
		{
			if( pLink->pFwdOpenReplyData != NULL )
			{
				CB_PrependComBuf( pComBuf,
								  CB_GetDataPtrComBuf( pLink->pFwdOpenReplyData ),
								  CB_GetDataSizeComBuf( pLink->pFwdOpenReplyData ) );
				CB_PreSetComBuf( pComBuf, 0x00 );
				CB_PreSetComBuf( pComBuf, (UINT8)( CB_GetDataSizeComBuf( pLink->pFwdOpenReplyData ) >> 1 ) );
				CB_DeleteComBuf( pLink->pFwdOpenReplyData );
				pLink->pFwdOpenReplyData = NULL;
			}
			else
			{
				CB_PreSetComBuf( pComBuf, 0x00 );
				CB_PreSetComBuf( pComBuf, 0x00 );
			}
		}
	}
	cm_IssueFwdReply( pConnRecord, TRUE );
	pConnRecord->iState |= CM_PS_OPEN;
	/*
	** status indicate.
	*/
	cm_s.iC3OwnerCount++;
#ifdef	NA_USE_C3_INDICATE
	pLink = pConnRecord->pLinkPri;
	NA_CmGenOpenIndiNonWait( ( UINT32 )pConnRecord,
							 0x00000000,
							 ST_CM_TYPE_BRIDGE,
							 pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK,
							 (UINT8)pConnRecord->iPortId,
							 pConnRecord->lMacId,
							 pLink->iPortId,
							 pLink->lMacId );
#endif
#ifdef	CD_GN_OBJECTS
	cm_s.sCurrentRec.iRecordId = 0;
#endif
}

/*---------------------------------------------------------------------------
** cm_BridgeContinueClosing()
**---------------------------------------------------------------------------
*/
void	cm_BridgeContinueClosing( CM_ConnectionRecordType *pConnRecord )
{
	CM_ConnectionRecordType *pLink;
	CB_ComBufType			*pComBuf;

	if( !( pConnRecord->iState & CM_PS_ORIGINATOR ) )
	{
		pLink = pConnRecord->pLinkPri;
		if( !( pLink->iState & CM_PS_CLOSE ) )
		{
			pLink->eCauseClose = pConnRecord->eCauseClose;
			if( !( pLink->iState & CM_PS_CLOSING ) )
			{
				pLink->iState |= CM_PS_CLOSING;
				if( pLink->eCauseClose != CM_CLOSE_FORWARD )
				{
					pLink->lSteps |= ( CM_PT_FC_ISSUED | CM_PT_FC_RETURNED );
				}
				cm_ContinueProcessing( pLink );
				return;
			}
		}
	}
	if( pConnRecord->iState & CM_PS_ORIGINATOR )
	{
		/*
		** If we haven't issued a forward open, skip this whole mess.
		*/
		if( ( pConnRecord->lSteps & CM_PT_FO_ISSUED ) && ( pConnRecord->eCauseClose == CM_CLOSE_FORWARD ) )
		{
			if( !( pConnRecord->lSteps & CM_PT_FC_ISSUED ) )
			{
				cm_IssueBridgeFwdClose( pConnRecord );
				return;
			}
			if( !( pConnRecord->lSteps & CM_PT_FC_RETURNED ) )
			{
				return;
			}
		}
	}
	if( !pConnRecord->fClosePasses )
	{
		if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) &&
			( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
		   || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
		{
			if( ( pConnRecord->iRxTransportId == CM_TRAN_ID_UNSTARTED )||( pConnRecord->iRxTransportId == CM_TRAN_ID_POSTPONED ) )
			{
				pConnRecord->iRxTransportId = CM_TRAN_ID_UNUSED;
			}
			if( ( pConnRecord->iTxTransportId == CM_TRAN_ID_UNSTARTED )||( pConnRecord->iTxTransportId == CM_TRAN_ID_POSTPONED ) )
			{
				pConnRecord->iTxTransportId = CM_TRAN_ID_UNUSED;
			}
			cm_IssueDeleteTransports( pConnRecord );

			if( ( pConnRecord->iRxTransportId != CM_TRAN_ID_UNUSED ) || ( pConnRecord->iTxTransportId != CM_TRAN_ID_UNUSED ) )
			{
				return;
			}
		}
		else
		{
			if( ( pConnRecord->lSteps & CM_PT_R_TRAN_ISSUED ) && !( pConnRecord->lSteps & CM_PT_R_TRAN_RETURNED  ) )
			{
				return;
			}
			if( ( pConnRecord->lSteps & CM_PT_S_TRAN_ISSUED ) && !( pConnRecord->lSteps & CM_PT_S_TRAN_RETURNED  ) )
			{
				return;
			}
			if( pConnRecord->fTransportSet )
			{
				if( !( pConnRecord->lSteps & CM_PT_D_TRAN_ISSUED ) )
				{
					cm_IssueRemoveTransport( pConnRecord );
				}
			}
			else
			{
				pConnRecord->lSteps |= CM_PT_D_TRAN_ISSUED;
				pConnRecord->lSteps |= CM_PT_D_TRAN_RETURNED;
			}
			if( !( pConnRecord->lSteps & CM_PT_D_TRAN_RETURNED ) )
			{
				return;
			}
		}
	}
	/*
	** Return any forward open and forward close response packets.
	** Forward open is handled on the first call, forward close on the second.
	*/
	if( pConnRecord->pTrrblFO != NULL )
	{
		if( pConnRecord->bGenStatus == CI_GRC_SUCCESS )
		{
			pComBuf = pConnRecord->pTrrblFO->pComBuf;
			pLink = pConnRecord->pLinkPri;
			if( pLink->pFwdOpenReplyData != NULL )
			{
				CB_PrependComBuf( pComBuf,
								  CB_GetDataPtrComBuf( pLink->pFwdOpenReplyData ),
								  CB_GetDataSizeComBuf( pLink->pFwdOpenReplyData ) );
				CB_PreSetComBuf( pComBuf, 0x00 );
				CB_PreSetComBuf( pComBuf, (UINT8)( CB_GetDataSizeComBuf( pLink->pFwdOpenReplyData ) >> 1 ) );
				CB_DeleteComBuf( pLink->pFwdOpenReplyData );
				pLink->pFwdOpenReplyData = NULL;
			}
			else
			{
				CB_PreSetComBuf( pComBuf, 0x00 );
				CB_PreSetComBuf( pComBuf, 0x00 );
			}
		}
		pConnRecord->lSteps |= CM_PT_S_SOCKC_NOREQ;
		cm_IssueFwdReply( pConnRecord, TRUE );
	}
	if( pConnRecord->pTrrblFC != NULL )
	{
		if( pConnRecord->bGenStatus == CI_GRC_SUCCESS )
		{
			pComBuf = pConnRecord->pTrrblFC->pComBuf;
			pLink = pConnRecord->pLinkPri;
			if( pLink->pFwdCloseReplyData != NULL )
			{
				CB_PrependComBuf( pComBuf,
								  CB_GetDataPtrComBuf( pLink->pFwdCloseReplyData ),
								  CB_GetDataSizeComBuf( pLink->pFwdCloseReplyData ) );
				CB_PreSetComBuf( pComBuf, 0x00 );
				CB_PreSetComBuf( pComBuf, (UINT8)( CB_GetDataSizeComBuf( pLink->pFwdCloseReplyData ) >> 1 ) );
				CB_DeleteComBuf( pLink->pFwdCloseReplyData );
				pLink->pFwdCloseReplyData = NULL;
			}
			else
			{
				CB_PreSetComBuf( pComBuf, 0x00 );
				CB_PreSetComBuf( pComBuf, 0x00 );
			}
		}
		pConnRecord->lSteps |= CM_PT_S_SOCKC_NOREQ;
		cm_IssueFwdReply( pConnRecord, FALSE );
	}
	/*
	** close tcp/ip connection.
	*/
	if( pConnRecord->iState & CM_PS_ORIGINATOR )
	{
		if( pConnRecord->iPortId == CD_ETHERNET_PORT )
		{
			if( !( pConnRecord->lSteps & CM_PT_F_TRAN_ISSUED ) )
			{
				cm_IssueRemoveOrgFwdTransport( pConnRecord );
			}
			if( !( pConnRecord->lSteps & CM_PT_F_TRAN_RETURNED ) )
			{
				return;
			}
		}
	}
	else
	{
		if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) && ( !( pConnRecord->lSteps & CM_PT_S_SOCKC_NOREQ ) ) )
		{
			if( !( pConnRecord->lSteps & CM_PT_S_SOCKC_ISSUED ) )
			{
				cm_IssueRemoveTrgFwdTransport( pConnRecord );
			}
			if( !( pConnRecord->lSteps & CM_PT_S_SOCKC_RETURNED ) )
			{
				return;
			}
		}
	}
	pConnRecord->iState |= CM_PS_CLOSE;

	if( pConnRecord->iState & CM_PS_ORIGINATOR )
	{
		if( pConnRecord->bGenStatus != CI_GRC_SUCCESS )
		{
#ifdef	CD_GN_OBJECTS
			if( pConnRecord->eForwardRetrySts == CM_FRTSTS_READY )
			{
				cm_ConnRecordRetryInit( pConnRecord );
				cm_ContinueProcessing( pConnRecord );
				return;
			}
#endif
			pLink = pConnRecord->pLinkPri;
			pLink->eCauseClose	= pConnRecord->eCauseClose;
			pLink->bGenStatus	= pConnRecord->bGenStatus;
			pLink->iObjStatus 	= pConnRecord->iObjStatus;
			pLink->iTConnMaxSize= pConnRecord->iTConnMaxSize;
			pLink->bObjStatusSizeWord= pConnRecord->bObjStatusSizeWord;
			if( pConnRecord->eFwdOpenSts == CM_FWD_ERR_RESP )
			{
				pLink->bOpenPathSizeWord = pConnRecord->bOpenPathSizeWord;
			}
			if( pConnRecord->eFwdCloseSts == CM_FWD_ERR_RESP )
			{
				pLink->bClosePathSizeWord = pConnRecord->bClosePathSizeWord;
			}
		}
		else
		{
			pLink = pConnRecord->pLinkPri;
			pLink->eCauseClose 	= pConnRecord->eCauseClose;
			pLink->iState		|= CM_PS_CLOSING;
		}
		cm_ContinueProcessing( pLink );
		return;
	}
	/*
	** status indicate.
	*/
	if( pConnRecord->iState & CM_PS_OPEN )
	{
		cm_s.iC3OwnerCount--;
#ifdef	NA_USE_C3_INDICATE
		if( pConnRecord->eCauseClose == CM_CLOSE_TIMEOUT )
		{
			NA_CmGenTimeoutIndiNonWait( ( UINT32 )pConnRecord );
		}
		else
		{
			NA_CmGenCloseIndiNonWait( ( UINT32 )pConnRecord );
		}
#endif
	}
	pLink = pConnRecord->pLinkPri;
#if 0
	GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
	{
#endif
		LQ_RemoveDoubleLinkQueue( pLink );
		LQ_RemoveDoubleLinkQueue( pConnRecord );
#if 0
	}
	GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
	cm_FreeConnRec( pLink );
	cm_FreeConnRec( pConnRecord );
#ifdef	CD_GN_OBJECTS
	cm_s.sCurrentRec.iRecordId = 0;
#endif
}

