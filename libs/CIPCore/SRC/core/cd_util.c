/****************************************************************************
**
** File Name
** ---------
**
** CD_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** Common portion of the ASIC independent communications device interface.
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


#ifdef CD_EN_OBJECTS
/* #include "eusvc.h" */
#endif

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* Communications Device public interfaces		   */
#include "um.h" 		/* UCMM interfaces (for rx packet pre-routing)	   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection Manager (for rx packet pre-routing)  */

#ifdef CD_SM_OBJECTS
#include "cn.h" 		/* ControlNet object specific					   */
#include "sm.h" 		/* SMAC ASIC public interfaces					   */
#include "kp.h" 		/* Keeper Object public services				   */
#endif

#ifdef CD_PC_OBJECTS
#include "pc.h" 		/* PC21Bus Backplane public interfaces			   */
#endif

#ifdef CD_SL_OBJECTS
#include "sl.h" 		/* Serial CD public interfaces					   */
#endif

#ifdef CD_GN_OBJECTS
#include "gn.h" 		/* General CD public interfaces 				   */
#endif

#ifdef CD_EN_OBJECTS
#include "en.h" 		/* Ethernet CD public interfaces				   */

#ifdef	EN_USE_EV_SERVICE
#include "ev_util.h"	/* Ethernet non-volatile storage utilities		   */
#endif

#include "en_sock.h"
#endif

#include "cd_util.h"	/* Communications Device private interfaces 	   */

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
//================================================================
// NSV3 Porting :  variable flag for same sequence count received
//================================================================
#if 1
 BOOL8 seq_eq ;
#endif

CD_PortDataType 	CD_p[ CD_LAST_PORT + 1 ];
CD_DataType 		CD_s;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
CD_TransRecBuffType 	TransportRecBuff[ CD_NUM_CONNECTIONS ];
*/
CD_TransRecBuffType 	*TransportRecBuff;

#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
/*
LQ_QueueHeadNodeType	cd_RecIdsQueueHead[ CD_NUM_CONNECTIONS ];
CD_RecordIdsType		CD_RecordIds[ CD_NUM_CLASS_1 ];
*/
LQ_QueueHeadNodeType	*cd_RecIdsQueueHead;
CD_RecordIdsType		*CD_RecordIds;
#endif
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_SemaphoreSeedType	cd_SemaphoreSeed[] =
{
	{ CIP_SID_CD_TRANSPORT_REC, "CIP_CD_TRANSPORT_REC_Sem"	},
	{ GS_SID_NULL,	""	}
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** cd_TransportBuffAlloc()
**---------------------------------------------------------------------------
*/
CD_TransportRecordType	*cd_TransportBuffAlloc( void )
{
	CD_TransRecBuffType *pTransRecBuff;

	if( ( pTransRecBuff = CD_s.psFreeTransRecs ) == NULL )
	{
		return( NULL );
	}
	CD_s.psFreeTransRecs = pTransRecBuff->pNext;
	LQ_PutDoubleLinkQueue( CD_s.psActiveTransRecs, pTransRecBuff );
	return( &pTransRecBuff->rec );
}

/*---------------------------------------------------------------------------
** cd_TransportBuffFree()
**---------------------------------------------------------------------------
*/
void	cd_TransportBuffFree( CD_TransportRecordType *pRec )
{
	CD_TransRecBuffType *pTransRecBuff;

	pTransRecBuff = CD_s.psActiveTransRecs;
	while( 1 )
	{
		if( ( pTransRecBuff = pTransRecBuff->pNext ) == CD_s.psActiveTransRecs )
		{
			return;
		}
		else
		{
			if( &pTransRecBuff->rec == pRec )
			{
				LQ_RemoveDoubleLinkQueue( pTransRecBuff );
				pTransRecBuff->pNext = CD_s.psFreeTransRecs;
				CD_s.psFreeTransRecs = pTransRecBuff;
				return;
			}
		}
	}
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** CD_ConvFlexAddress
**---------------------------------------------------------------------------
*/
NaStatusType	CD_ConvFlexAddress( UINT32 *pAddr, UINT16 iPort, INT8 *pStr )
{
#ifdef CD_EN_OBJECTS
	if( iPort != CD_ETHERNET_PORT )
	{
		return( CD_PORTID_INVALID );
	}
	else
	{
		if( EN_SOC_LookupHost( pAddr, pStr ) )
		{
			return( NA_SUCCESS );
		}
		else
		{
			return( CD_MACID_INVALID );
		}
	}
#else
	return( FAILURE );
#endif
}

/*---------------------------------------------------------------------------
** CD_SetRxRecordId()
**---------------------------------------------------------------------------
*/
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
BOOL8	CD_SetRxRecordId( UINT16 iRecordId, CD_RecordIdsType *psActiveRecordIds )
{
	CD_RecordIdsType	*pRecordIds;

	if( ( pRecordIds = CD_s.psFreeRecordIds ) == NULL )
	{
		return( FALSE );
	}
	CD_s.psFreeRecordIds	= pRecordIds->pNext;
	pRecordIds->iRecordId	= iRecordId;
	LQ_PutDoubleLinkQueue( psActiveRecordIds, pRecordIds );
	return( TRUE );
}
#endif

/*---------------------------------------------------------------------------
** CD_DelRxRecordId()
**---------------------------------------------------------------------------
*/
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
void	CD_DelRxRecordId( UINT16 iRecordId, CD_RecordIdsType *psActiveRecordIds )
{
	CD_RecordIdsType	*pRecordIds;

	pRecordIds = psActiveRecordIds;
	while( 1 )
	{
		if( ( pRecordIds = pRecordIds->pNext ) == psActiveRecordIds )
		{
			return;
		}
		else
		{
			if( pRecordIds->iRecordId == iRecordId )
			{
				LQ_RemoveDoubleLinkQueue( pRecordIds );
				pRecordIds->pNext = CD_s.psFreeRecordIds;
				CD_s.psFreeRecordIds = pRecordIds;
				return;
			}
		}
	}
}
#endif

/*---------------------------------------------------------------------------
** CD_GetRxRecordId()
**---------------------------------------------------------------------------
*/
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
BOOL8	CD_GetRxRecordId( UINT16 *piRecordId, CD_RecordIdsType *psActiveRecordIds )
{
	CD_RecordIdsType	*pRecordIds;

	pRecordIds = psActiveRecordIds;
	if( ( pRecordIds = pRecordIds->pNext ) == psActiveRecordIds )
	{
		return( FALSE );
	}
	else
	{
		*piRecordId = pRecordIds->iRecordId;
		return( TRUE );
	}
}
#endif

/*---------------------------------------------------------------------------
** CD_TransportRecAlloc()
**---------------------------------------------------------------------------
*/
CD_TransportRecordType	*CD_TransportRecAlloc( UINT8 bClass, CD_TransportTrrblType *pTrrbl, UINT16 iPort, BOOL8 fRxMulticast )
{
	CD_TransportRecordType	*pTr;
	CD_TransRecInfoType 	*pRecInfo;
	UINT16					iTransportId;
	UINT16					iLastId;

	GS_GetSemaphore( CIP_SID_CD_TRANSPORT_REC );
	{
		if( ( pTr = cd_TransportBuffAlloc() ) == NULL )
		{
			GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
			return( NULL );
		}
		pTr->xRxTimer			= NULL;
		pTr->pRxTot 			= NULL;
		pTr->iLeSeqCount		= 0;
		pTr->fFirstSeq			= TRUE;
		pTr->lCdLayerId			= 0;
		pTr->fOriginator		= pTrrbl->fOriginator;
#ifdef CD_EN_OBJECTS
#ifdef EN_USE_CLASS_1
		pTr->lTxEncapSeqCount	= 0;
		pTr->fEncapFirstMsgRec	= FALSE;
		pTr->fC1FirstMsgRec 	= FALSE;
#endif
#endif
		/*
		** Load the basic information into the transport record.
		** Copy the connection size data size. The actual ASIC buffer size may be
		** larger to meet minimum packet requirements, but this is hidden
		** from the application.
		*/
		pTr->lMacId 			= pTrrbl->lMacId;
		pTr->iPortId			= iPort;
		pTr->bClass 			= bClass;
		pTr->fBridge			= pTrrbl->fBridge;
		pTr->iBridgeTid 		= 0;
#ifdef CM_USE_IO_BRIDGE
		pTr->iBridgeTxTid		= 0;
		pTr->iBridgeRxTid		= 0;
#endif
		pTr->pRxCopyFunction	= pTrrbl->pRxCopyFunction;
		pTr->pTxCopyFunction	= pTrrbl->pTxCopyFunction;
#ifdef EN_USE_REAL_UDP
		pTr->pTxGetBuffFunction = pTrrbl->pTxGetBuffFunction;
#endif
		pTr->xTxAppSpecific 	= pTrrbl->xTxAppSpecific;
		pTr->xRxAppSpecific 	= pTrrbl->xRxAppSpecific;
		pTr->iTxUniCode 		= pTrrbl->iTxUniCode;
		pTr->iRxUniCode 		= pTrrbl->iRxUniCode;
		pTr->xQid				= pTrrbl->xQid;
		pTr->iDataSize			= pTrrbl->fTx ? pTrrbl->iTxDataSize : pTrrbl->iRxDataSize;
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
		if( bClass == CM_TCT_CLASS_0 )
		{
			pTr->iLeRxC1DataSize	= UC_iTOiLe( pTr->iDataSize );
		}
		else
		{
			pTr->iLeRxC1DataSize	= UC_iTOiLe( pTr->iDataSize + 2 );
		}
#endif
#ifdef CD_SM_OBJECTS
		pTr->bTxRate			= pTrrbl->bTxRate;
		pTr->bTxStartNut		= pTrrbl->bTxStartNut;
#endif
		pTr->fRxMulticast		= fRxMulticast;
		pTr->fRxTimeout 		= FALSE;
		/*
		** Search the appropriate portion of the transport pointer table
		** based on the transport type we're creating.
		*/
		if( ( bClass == CM_TCT_CLASS_0 ) || ( bClass == CM_TCT_CLASS_1 ) )
		{
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
			pTr->bTxHeaderFormat = pTrrbl->bTxHeaderFormat;
			pTr->bRxHeaderFormat = pTrrbl->bRxHeaderFormat;
#endif
			if( pTrrbl->fTx )
			{
				iTransportId	= CD_FIRST_C1P_TRANSPORT;
				iLastId 		= CD_LAST_C1P_TRANSPORT;
			}
			else
			{
				iTransportId	= CD_FIRST_C1C_TRANSPORT;
				iLastId 		= CD_LAST_C1C_TRANSPORT;
			}
		}
		else
		{
			iTransportId	= CD_FIRST_C3_TRANSPORT;
			iLastId 		= CD_LAST_C3_TRANSPORT;
		}
		/*
		** Find a place in the transport pointer list.
		** Bail if it's full.
		** Stuff the pointer in the list and adjust the transport ID if it fits.
		*/
		while( ( CD_s.sTransRecInfo[ iTransportId - 1 ].apTransportRecords != NULL ) && ( iTransportId <= iLastId ) )
		{
			iTransportId++;
		}
		if( iTransportId > iLastId )
		{
			cd_TransportBuffFree( pTr );
			GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
			return( NULL );
		}
		pRecInfo = &CD_s.sTransRecInfo[ iTransportId - 1 ];
		pRecInfo->iRadioActiveBits++;
		pRecInfo->iRadioActiveBits &= CD_s.sRadioactive.iRadioactiveMask;
		pTr->iTransportId = ( ( pRecInfo->iRadioActiveBits << CD_s.sRadioactive.iBitCount ) | iTransportId );
		pRecInfo->apTransportRecords = pTr;
	}
	GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
	return( pTr );
}

/*---------------------------------------------------------------------------
** CD_TransportRecFree()
**---------------------------------------------------------------------------
*/
void	CD_TransportRecFree( CD_TransportRecordType *pTr )
{
	CD_TransportRecordType	*pBr;
	UINT32					fCritSts;

	GS_GetSemaphore( CIP_SID_CD_TRANSPORT_REC );
	{
		fCritSts = GS_EnterCritical();
		{
			if( pTr->bClass == CM_TCT_CLASS_3 )
			{
				if( ( pTr->fBridge ) && ( pTr->fOriginator ) )
				{
					if( pTr->iBridgeTid != 0 )
					{
						if( ( pBr = CD_LookupTransportRecord( pTr->iBridgeTid ) ) != NULL )
						{
							pBr->iBridgeTid = 0;
						}
					}
				}
			}
			CD_s.sTransRecInfo[ ( pTr->iTransportId & CD_s.sRadioactive.iTransportMask ) - 1 ].apTransportRecords = NULL;
			cd_TransportBuffFree( pTr );
		}
		GS_ExitCritical( fCritSts );
	}
	GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
}

/*---------------------------------------------------------------------------
** CD_TransportTimerRelease()
**---------------------------------------------------------------------------
*/
void	CD_TransportTimerRelease( CD_TransportRecordType *pTr )
{
	UINT32	fCritSts;

	fCritSts = GS_EnterCritical();
	{
		if( pTr->xRxTimer != NULL )
		{
			if( !GS_DelLinkedMsgTimerCriti( pTr->xRxTimer ) )
			{
				if( pTr->pRxTot != NULL )
				{
					pTr->pRxTot->iId = 0;
				}
			}
			else
			{
				if( pTr->pRxTot != NULL )
				{
					GS_DeleteTrrblCriti( pTr->pRxTot );
					pTr->pRxTot = NULL;
				}
			}
			pTr->xRxTimer = NULL;
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** CD_TransportTimerTimeout()
**---------------------------------------------------------------------------
*/
BOOL8	CD_TransportTimerTimeout( CD_TimeoutTrrblType *pTrrbl )
{
	CD_TransportRecordType	*pTr;
	UINT32					fCritSts;

	/*
	** Lookup the transport record. Bail if it's invalid.
	*/
	if( ( pTr = CD_LookupTransportRecord( pTrrbl->iCdTranportId ) ) == NULL )
	{
		return( FALSE );
	}
	pTr->fRxTimeout = TRUE;
	fCritSts = GS_EnterCritical();
	{
		if( pTr->xRxTimer != NULL )
		{
			GS_DelLinkedMsgTimerCriti( pTr->xRxTimer );
			pTr->xRxTimer = NULL;
		}
		pTr->pRxTot = NULL;
	}
	GS_ExitCritical( fCritSts );
	return( TRUE );
}

/*---------------------------------------------------------------------------
** CD_ChangeBridgeTxTid()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
void	CD_ChangeBridgeTxTid( UINT16 iSearchTid, UINT16 iNewTid )
{
	CD_TransportRecordType	*pRec;
	CD_TransRecBuffType 	*pTransRecBuff;
	UINT32					fCritSts;

	GS_GetSemaphore( CIP_SID_CD_TRANSPORT_REC );
	pTransRecBuff = CD_s.psActiveTransRecs;
	while( 1 )
	{
		if( ( pTransRecBuff = pTransRecBuff->pNext ) == CD_s.psActiveTransRecs )
		{
			GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
			return;
		}
		else
		{
			pRec = &pTransRecBuff->rec;
			if( pRec->iBridgeTxTid == iSearchTid )
			{
				fCritSts = GS_EnterCritical();
				{
					pRec->iBridgeTxTid = iNewTid;
				}
				GS_ExitCritical( fCritSts );
				GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
				return;
			}
		}
	}
}
#endif

/*---------------------------------------------------------------------------
** CD_TransportRxTagCheck()
**---------------------------------------------------------------------------
*/
CD_TransportRecordType	*CD_TransportRxTagCheck( UINT8 *pRxTag, UINT16 iPort )
{
	CD_TransportRecordType	*pRec;
	CD_TransRecBuffType 	*pTransRecBuff;

	GS_GetSemaphore( CIP_SID_CD_TRANSPORT_REC );
	pTransRecBuff = CD_s.psActiveTransRecs;
	while( 1 )
	{
		if( ( pTransRecBuff = pTransRecBuff->pNext ) == CD_s.psActiveTransRecs )
		{
			GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
			return( NULL );
		}
		else
		{
			pRec = &pTransRecBuff->rec;
			if( pRec->iPortId == iPort )
			{
				if( pRec->fServerConsumer )
				{
					if( iPort == CD_CONTROLNET_PORT )
					{
						if( ( pRec->Tag.BYTE.abRx[ 0 ] == *pRxTag )&&
							( pRec->Tag.BYTE.abRx[ 1 ] == *( pRxTag + 1 ) )&&
							( pRec->Tag.BYTE.abRx[ 2 ] == *( pRxTag + 2 ) ) )
						{
							GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
							return( pRec );
						}
					}
					else
					{
						if( pRec->Tag.DWORD.lRx == *( (UINT32 *)pRxTag ) )
						{
							GS_PutSemaphore( CIP_SID_CD_TRANSPORT_REC );
							return( pRec );
						}
					}
				}
			}
		}
	}
	return( NULL );
}

/*---------------------------------------------------------------------------
** CD_RouteClass3Packet()
**---------------------------------------------------------------------------
*/


void	CD_RouteClass3Packet( CD_PacketTrrblType *pTrrbl, CD_TransportRecordType *pTr )
{
	LeUINT16	iLeSeqCount;
	UINT32		fCritSts;

	/*
	** Retrigger the transport timer.
	** Do no further processing if we've already timed out.
	*/
	fCritSts = GS_EnterCritical();
	{
		if( pTr->xRxTimer != NULL )
		{
			if( !GS_RetriggerTimerCriti( pTr->xRxTimer ) )
			{
				GS_ExitCritical( fCritSts );
				GS_DeleteTrrblAndComBuf( pTrrbl );
				return;
			}
		}
	}
	GS_ExitCritical( fCritSts );
	/*
	** If we're a client, stomp the return queue for this packet to keep
	** it from getting sent back to the unscheduled transmit queue.
	** (After all, this is a reply, not a request.)
	*/
	pTrrbl->fFixed = FALSE;
	if( !pTr->fServerConsumer || pTr->fBridge )
	{
		pTrrbl->xReturnQueue = GS_NO_QUEUE;
	}
	if( !pTr->fBridge )
	{
		pTrrbl->iExplicitMaxSize = pTr->iDataSize;
		/*
		** Grab the sequence count for the new packet and look for duplicates.
		*/
		iLeSeqCount = *( (UINT16 *)( CB_GetDataPtrComBuf( pTrrbl->pComBuf ) ) );
		CB_ShrinkComBuf( pTrrbl->pComBuf, 2 );
		if( pTr->fServerConsumer )
		{
			/*
			** Server
			*/
			if( ( pTr->iLeSeqCount != iLeSeqCount ) || ( pTr->fFirstSeq ) )
			{
				pTrrbl->eRequest					= TREQ_RX_CLASS3_PACKET;
				pTrrbl->discern.Generic.iLeSeqCount = iLeSeqCount;
				GS_PutMsgQueue( pTr->xQid, pTrrbl );
				pTr->iLeSeqCount	= iLeSeqCount;
				pTr->fFirstSeq		= FALSE;

				seq_eq = FALSE; // mateen
				return;
			}
//================================================================
// NSV3 Porting : change for same sequence count response
//================================================================
#if 1
	/*changes added here : response buffer added for same sequence count
	 * this response buffer reply the previous buffer if sequence count is same
	 * in Get attribute single
	 * packet should be returned instead of being deleted.
	*/
			else if(pTr->iLeSeqCount == iLeSeqCount ){
				pTrrbl->eRequest					= TREQ_RX_CLASS3_PACKET;
				pTrrbl->discern.Generic.iLeSeqCount = iLeSeqCount;
				GS_PutMsgQueue( pTr->xQid, pTrrbl );
				pTr->iLeSeqCount	= iLeSeqCount;
				pTr->fFirstSeq		= FALSE;

				seq_eq = TRUE;

			return;

			}
#endif
			pTr->fFirstSeq = FALSE;
		}
		else
		{
			/*
			** Client
			*/
			pTrrbl->eRequest = TREQ_RX_CLASS3_PACKET;
			pTrrbl->discern.Generic.iLeSeqCount = iLeSeqCount;
			GS_PutMsgQueue( pTr->xQid, pTrrbl );
			pTr->iLeSeqCount	= iLeSeqCount;
			return;
		}
		/*
		** Duplicate or indiscren packet.
		** App doesn't want dups. Toss the packet.
		*/
		CB_DeleteComBuf( pTrrbl->pComBuf );
		GS_DeleteTrrbl( pTrrbl );
	}
	else
	{
		if( pTr->iBridgeTid == 0 )
		{
			CB_DeleteComBuf( pTrrbl->pComBuf );
			GS_DeleteTrrbl( pTrrbl );
		}
		else
		{
			pTrrbl->iTransport	= pTr->iBridgeTid;
			pTrrbl->eRequest	= TREQ_TX_CLASS3_BRIDGE;
			GS_PutMsgQueue( pTr->xQid, pTrrbl );
		}
	}
}

/*---------------------------------------------------------------------------
** CD_AbortCountUp()
**---------------------------------------------------------------------------
*/
void	CD_AbortCountUp( UINT32 *plCount )
{
	UINT32	fCritSts;

	fCritSts = GS_EnterCritical();
	{
		if( *plCount < 0xffffffff )
		{
			( *plCount )++;
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** CD_CipAbortCountGet()
**---------------------------------------------------------------------------
*/
void	CD_CipAbortCountGet( NA_DgAbortPacketsType *pNaDgAbortPackets )
{
	UINT16	i;
	UINT32	fCritSts;
	UINT32	lw;

	for( i = 0 ; i < CD_LAST_PORT ; i++ )
	{
		pNaDgAbortPackets->sPort[ i ].lTx = CD_p[ i + 1 ].lCipAbortTx;
		pNaDgAbortPackets->sPort[ i ].lRx = CD_p[ i + 1 ].lCipAbortRx;
		if( ( 0xffffffff - pNaDgAbortPackets->sPort[ i ].lRx ) >= ( lw = UM_SrvReqAbortCountGet( i ) ) )
		{
			pNaDgAbortPackets->sPort[ i ].lRx += lw;
		}
		else
		{
			pNaDgAbortPackets->sPort[ i ].lRx = 0xffffffff;
		}
		if( ( 0xffffffff - pNaDgAbortPackets->sPort[ i ].lRx ) >= ( lw = UM_SrvTimAbortCountGet( i ) ) )
		{
			pNaDgAbortPackets->sPort[ i ].lRx += lw;
		}
		else
		{
			pNaDgAbortPackets->sPort[ i ].lRx = 0xffffffff;
		}
	}
	for( i = CD_LAST_PORT ; i < 4 ; i++ )
	{
		pNaDgAbortPackets->sPort[ i ].lRx = 0;
		pNaDgAbortPackets->sPort[ i ].lTx = 0;
	}
	if( !pNaDgAbortPackets->fClear )
	{
		return;
	}
	fCritSts = GS_EnterCritical();
	{
		for( i = 0 ; i < CD_LAST_PORT ; i++ )
		{
			CD_p[ i + 1 ].lCipAbortRx = 0;
			CD_p[ i + 1 ].lCipAbortTx = 0;
			UM_SrvReqAbortCountClr( i );
			UM_SrvTimAbortCountClr( i );
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** CD_IpAbortCountGet()
**---------------------------------------------------------------------------
*/
void	CD_IpAbortCountGet( NA_DgAbortPacketsType *pNaDgAbortPackets )
{
	UINT16	i;
	UINT32	fCritSts;

	for( i = 0 ; i < CD_LAST_PORT ; i++ )
	{
		pNaDgAbortPackets->sPort[ i ].lRx = CD_p[ i + 1 ].lIpAbortRx;
		pNaDgAbortPackets->sPort[ i ].lTx = CD_p[ i + 1 ].lIpAbortTx;
	}
	for( i = CD_LAST_PORT ; i < 4 ; i++ )
	{
		pNaDgAbortPackets->sPort[ i ].lRx = 0;
		pNaDgAbortPackets->sPort[ i ].lTx = 0;
	}
	if( !pNaDgAbortPackets->fClear )
	{
		return;
	}
	fCritSts = GS_EnterCritical();
	{
		for( i = 0 ; i < CD_LAST_PORT ; i++ )
		{
			CD_p[ i + 1 ].lIpAbortRx = 0;
			CD_p[ i + 1 ].lIpAbortTx = 0;
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** CD_Init()
**---------------------------------------------------------------------------
*/
void	CD_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; cd_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( cd_SemaphoreSeed[ i ].xSid, cd_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			/*
			** Set Radioactive
			*/
			i = CD_LAST_TRANSPORTS;
			CD_s.sRadioactive.iTransportMask	= 0;
			CD_s.sRadioactive.iBitCount 		= 0;
			CD_s.sRadioactive.iRadioactiveMask	= 0x7fff;
			do
			{
				CD_s.sRadioactive.iTransportMask = ( CD_s.sRadioactive.iTransportMask << 1 ) | 1;
				i >>= 1;
				CD_s.sRadioactive.iBitCount += 1;
				CD_s.sRadioactive.iRadioactiveMask >>= 1;
			}
			while ( i != 0);
			for( i = 0 ; i <= CD_LAST_PORT ; i++ )
			{
				CD_p[ i ].iPortType 		= 0;
				CD_p[ i ].xConfigQid		= NULL;
				CD_p[ i ].xTxUnschedLoQid	= NULL;
				CD_p[ i ].xTxUnschedHiQid	= NULL;
			}
			for( i = 0 ; i < CD_LAST_TRANSPORTS ; i++ )
			{
				CD_s.sTransRecInfo[ i ].apTransportRecords	= NULL;
				CD_s.sTransRecInfo[ i ].iRadioActiveBits	= 0;
			}

			CD_s.psFreeTransRecs = NULL;
			for( i = 0 ; i < CD_NUM_CONNECTIONS ; i++ )
			{
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
				TransportRecBuff[ i ].rec.psActiveRecordIds = (CD_RecordIdsType *)&cd_RecIdsQueueHead[ i ];
				LQ_InitDoubleLinkQueue( TransportRecBuff[ i ].rec.psActiveRecordIds );
#endif
				TransportRecBuff[ i ].pNext = CD_s.psFreeTransRecs;
				CD_s.psFreeTransRecs = &TransportRecBuff[ i ];
			}
			CD_s.psActiveTransRecs = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
			LQ_InitDoubleLinkQueue( CD_s.psActiveTransRecs );

#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
			CD_s.psFreeRecordIds = NULL;
			for( i = 0 ; i < CD_NUM_CLASS_1 ; i++ )
			{
				CD_RecordIds[ i ].pNext = CD_s.psFreeRecordIds;
				CD_s.psFreeRecordIds = &CD_RecordIds[ i ];
			}
#endif
			break;

		case AB_START_TASK:
			break;
	}
#ifdef CD_SM_OBJECTS
	SM_CD_Init( nParam );
#endif
#ifdef CD_PC_OBJECTS
	PC_CD_Init( nParam );
#endif
#ifdef CD_SL_OBJECTS
	SL_CD_Init( nParam );
#endif
#ifdef CD_GN_OBJECTS
	GN_CD_Init( nParam );
#endif
#ifdef CD_EN_OBJECTS
/*	EV_Init( nParam ); */
	EN_CD_Init( nParam );
#endif
}

