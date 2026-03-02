/****************************************************************************
**
** File Name
** ---------
**
** CM_ORIG.C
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
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h" 		/* basic services API public interfaces 		   	*/
#include "gs.h" 		/* General Services 							   	*/
#include "cb.h" 		/* ComBuf support								   	*/
#include "ci.h" 		/* General ControlNet definitions				   	*/
#include "cd.h" 		/* Communications Device public interfaces		   	*/
#include "id.h" 		/* Identity Object public interfaces			   	*/

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   	*/
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   	*/
#include "mr.h" 		/* Message Router public interfaces 			   	*/
#include "um.h" 		/* UCMM public interfaces						   	*/
#include "na.h"

#ifdef CD_SM_OBJECTS
#include "cn.h" 		/* ControlNet object specific					   	*/
#include "sm.h" 		/* SMAC ASIC public interfaces					   	*/
#include "kp.h" 		/* Keeper Object public services				   	*/
#endif

#ifdef CD_PC_OBJECTS
#include "pc.h" 		/* PC21Bus Backplane public interfaces			   	*/
#endif

#include "cm_targt.h"	/* Connection Manager Target private interfaces    	*/
#include "cm_orig.h"	/* Connection Manager Originator private interfaces	*/
#include "cm_bridge.h"	/* Connection Manager Bridge private interfaces    	*/
/* debug */#include <stdio.h>
/****************************************************************************
**
** Private services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** cm_CloseConnection()
**---------------------------------------------------------------------------
*/
void	cm_CloseConnection( CM_OriginateTrrblType *pTrrblOrig )
{
	CM_ConnectionRecordType *pConnRecord;

	/*
	** Find the connection to close.
	*/
	if( ( pConnRecord = cm_FindRecordId( pTrrblOrig->iRecordId ) ) != NULL )
	{
		/*
		** Connection found.
		** Save the close request tribble, bump the processing state of the connection,
		** and issue the forward close packet to the target.
		*/
		pConnRecord->pTrrblOrig 		= pTrrblOrig;
		pConnRecord->xUserHandle		= pTrrblOrig->xUserHandle;
		pConnRecord->xQidOrig			= pTrrblOrig->xReturnQueue;
		pConnRecord->iState 			|= CM_PS_CLOSING;
		pConnRecord->eCauseClose		= CM_CLOSE_FORWARD;
		pConnRecord->bClosePathSizeWord = pTrrblOrig->bPathSize;

		if( pTrrblOrig->fIssueForwardClose )
		{
			cm_IssueFwdClose( pConnRecord );
		}
		else
		{
			pConnRecord->lSteps |= ( CM_PT_FC_ISSUED | CM_PT_FC_RETURNED );
			cm_ContinueProcessing( pConnRecord );
		}
	}
	else
	{
		pTrrblOrig->eStatus = CM_INVALID_CONNECTION_ID;
		pTrrblOrig->bGenStatus = CI_GRC_FAILURE;
		pTrrblOrig->iExtStatus = CM_ERC_BAD_CONNECTION;
		pTrrblOrig->bExtStatusSizeWord = 1;
		GS_ReturnTrrbl( pTrrblOrig );
	}
	return;
}

/*---------------------------------------------------------------------------
** cm_FixedTagBuild()
**---------------------------------------------------------------------------
*/
UINT8	cm_FixedTagBuild( UINT16 iPort, UINT8 bDestMac, CB_ComBufType *pExpComBuf )
{
	UINT8 bFixedTag;

	bFixedTag = CD_p[ iPort ].bFixedTag;
#ifdef CD_SM_OBJECTS
	if( iPort == CD_CONTROLNET_PORT )
	{
		CI_IoiCIType* pCIHed;
		UINT8* pb;
		UINT16 iClass;

		pCIHed = (CI_IoiCIType *)CB_GetDataPtrComBuf( pExpComBuf );
		if( !( pCIHed->bClassSeg & CI_LOGICAL_SEG_16_BIT ) )
		{
			iClass = (UINT16)pCIHed->bClass;
		}
		else
		{
			pb = &pCIHed->bClass;
			pb++;
			iClass = UC_iTOiLe( *( (UINT16 *)(pb) ) );
		}
		if( ( iClass == KP_CLASS_NUMBER )&&( bDestMac == CN_BROADCAST_MAC_ID ) )
		{
			bFixedTag = CN_UCMM_ALT_FTAG;
		}
	}
#endif
	return bFixedTag;
}

/*---------------------------------------------------------------------------
** cm_IssueFwdClose()
**---------------------------------------------------------------------------
*/
void	cm_IssueFwdClose( CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType			*pComBuf;
	CM_LeFwdCloseType		*psLeFwdClose;
	CI_IoiCIType			*psIoi;
	UM_ClientTrrblType		*pTrrblUcmm;
	UINT8					b;
	UINT8					*pbPath;
	UINT8					bPathSize;
	UINT16					iConnPathSize;
	CM_OriginateTrrblType	*pTrrblOrig;
	UINT16					iBridgeCount;

	/*
	** Allocate a combuf for the forward close packet to be sent to the target.
	*/
	pTrrblOrig = pConnRecord->pTrrblOrig;
	if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
	{
		/*
		** The first portion of the connection path contains:
		**	  OT schedule segment
		**	  OT schedule
		**	  Port segment
		**	  Destination mac id
		**	  TO schedule segment
		**	  TO schedule
		*/
		pbPath = (UINT8 *)( pTrrblOrig->paiLePath );
		bPathSize = pTrrblOrig->bPathSize;

		pbPath++;
		if( *pbPath == 0 )
		{
			*pbPath = *(pbPath + 4) = pTrrblOrig->bTOSchedule;
		}
		pbPath++;
		bPathSize--;

		pbPath++;
		pbPath++;
		bPathSize--;
	}
	else
	{
		/*
		** The first portion of the connection path contains:
		**	  Port segment
		**	  Destination mac id
		*/
		pbPath = (UINT8 *)( pTrrblOrig->paiLePath );
		bPathSize = pTrrblOrig->bPathSize;
		if( ( *pbPath & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_N_BIT )
		{
			b = *( pbPath + 1 );
			pbPath += ( 2 + b );
			if( b & 0x01 )
			{
				pbPath++;
			}
			bPathSize -= ( ( ( b + 1 ) >> 1 ) + 1 );
		}
		else
		{
			pbPath += 2;
			bPathSize--;
		}
	}
	iBridgeCount = CI_BridgeCountCalc( ( UINT16 )bPathSize << 1, pbPath );
	iConnPathSize = ( UINT16 )bPathSize + ( UINT16 )pTrrblOrig->bConfigSize1 + ( UINT16 )pTrrblOrig->bConfigSize2;
	if( ( pTrrblOrig->bConfigSize1 != 0 )||( pTrrblOrig->bConfigSize2 != 0 ) )
	{
		iConnPathSize++;
	}
	pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeFwdCloseType ) + ( iConnPathSize << 1 ) );
	if( pTrrblOrig->bConfigSize2 != 0 )
	{
		CB_PrependComBuf( pComBuf, pTrrblOrig->paiLeConfig2, pTrrblOrig->bConfigSize2 << 1 );
	}
	if( pTrrblOrig->bConfigSize1 != 0 )
	{
		CB_PrependComBuf( pComBuf, pTrrblOrig->paiLeConfig1, pTrrblOrig->bConfigSize1 << 1 );
	}
	b = pTrrblOrig->bConfigSize1 + pTrrblOrig->bConfigSize2;
	if( b != 0 )
	{
		CB_PreSetComBuf( pComBuf, b );
		b = CI_DATA_SEGMENT;
		CB_PreSetComBuf( pComBuf, b );
	}
	/*
	** Put the remainder of the connection path into the packet.
	*/
	CB_PrependComBuf( pComBuf, pbPath, ( UINT16 )bPathSize << 1 );
	/*
	** Build the forward close portion of the packet in the combuf.
	*/
	CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdCloseType ) );
	psLeFwdClose = CB_GetDataPtrComBuf( pComBuf );

	psLeFwdClose->bOpenPriorityTickTime = pConnRecord->bClosePriorityTickTime;
	psLeFwdClose->bOpenTimeoutTicks 	= pConnRecord->bCloseTimeoutTicks;

	psLeFwdClose->iLeOConnectionSn = UC_iTOiLe( pConnRecord->iRecordId );
	psLeFwdClose->iLeOVendorId	   = UC_iTOiLe( ID_CurrentSts.iVendor );

	UC_bTObLongSwap( &psLeFwdClose->lLeODeviceSn[0], &ID_CurrentSts.lSerialNumber[0] );

	psLeFwdClose->bClosePathSize	= ( UINT8 )iConnPathSize;
	psLeFwdClose->bReserved 		= 0x00;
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

	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		pTrrblUcmm->nTimeout				= CD_p[ pConnRecord->iPortId ].nForwardReqTime;
	}
	else
	{
		pTrrblUcmm->nTimeout				= CM_DecodeTimePerTickAndTicks( pConnRecord->bClosePriorityTickTime, pConnRecord->bCloseTimeoutTicks );
	}
	pTrrblUcmm->pRequest					= pComBuf;
	pTrrblUcmm->pResponse					= NULL;
	pTrrblUcmm->iPort						= pConnRecord->iPortId;
	pTrrblUcmm->lDestMac					= pConnRecord->lMacId;
	pTrrblUcmm->bFixedTag					= cm_FixedTagBuild( pConnRecord->iPortId, (UINT8)pConnRecord->lMacId, pComBuf );
	pTrrblUcmm->bUcmmCode					= UM_REQUEST_ACKED;
	pTrrblUcmm->sMessageType.BIT.bRequest	= CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType		= CD_MSG_TP_FORWARD_CLOSE;
	pTrrblUcmm->sMessageType.BIT.bClass 	= pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK;
	pTrrblUcmm->bRemainHops 				= ( UINT8 )iBridgeCount;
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
** cm_BuildFwdOpen()
**---------------------------------------------------------------------------
*/
CB_ComBufType	*cm_BuildFwdOpen( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount )
{
	UINT8					bPathSize;
	UINT16					iConnPathSize;
	CB_ComBufType			*pComBuf;
	UINT8					*pbPath;
	CI_IoiCIType			*psIoi;
	CM_LeFwdOpenType		*psLeFwdOpen;
	CM_OriginateTrrblType	*pTrrblOrig;
	UINT8					b;
	union
	{
		UINT8	BYTE[ 2 ];
		UINT16	WORD;
	}dat;

	pTrrblOrig = pConnRecord->pTrrblOrig;
	if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
	{
		/*
		** The first portion of the connection path contains:
		**	  OT schedule segment
		**	  OT schedule
		**	  Port segment
		**	  Destination mac id
		**	  TO schedule segment
		**	  TO schedule
		*/
		pbPath = (UINT8 *)( pTrrblOrig->paiLePath );
		bPathSize = pTrrblOrig->bPathSize;
		pbPath++;
		if( *pbPath == 0 )
		{
			*pbPath = *( pbPath + 4 ) = pTrrblOrig->bTOSchedule;
		}
		pbPath++;
		bPathSize--;

		pbPath++;
		pbPath++;
		bPathSize--;
	}
	else
	{
		/*
		** The first portion of the connection path contains:
		**	  Port segment
		**	  Destination mac id
		*/
		pbPath = (UINT8 *)( pTrrblOrig->paiLePath );
		bPathSize = pTrrblOrig->bPathSize;
		if( ( *pbPath & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_N_BIT )
		{
			b = *( pbPath + 1 );
			pbPath += ( 2 + b );
			if( b & 0x01 )
			{
				pbPath++;
			}
			bPathSize -= ( ( ( b + 1 ) >> 1 ) + 1 );
		}
		else
		{
			pbPath += 2;
			bPathSize--;
		}
	}
	*piBridgeCount = CI_BridgeCountCalc( ( UINT16 )bPathSize << 1, pbPath );
	iConnPathSize = ( UINT16 )bPathSize + ( UINT16 )pTrrblOrig->bConfigSize1 + ( UINT16 )pTrrblOrig->bConfigSize2;
	if( ( pTrrblOrig->bConfigSize1 != 0 )||( pTrrblOrig->bConfigSize2 != 0 ) )
	{
		iConnPathSize++;
	}
	pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeFwdOpenType ) + ( iConnPathSize << 1 ) );
	if( pTrrblOrig->bConfigSize2 != 0 )
	{
		CB_PrependComBuf( pComBuf, pTrrblOrig->paiLeConfig2, pTrrblOrig->bConfigSize2 << 1 );
	}
	if( pTrrblOrig->bConfigSize1 != 0 )
	{
		CB_PrependComBuf( pComBuf, pTrrblOrig->paiLeConfig1, pTrrblOrig->bConfigSize1 << 1 );
	}
	if( b = pTrrblOrig->bConfigSize1 + pTrrblOrig->bConfigSize2 )
	{
		CB_PreSetComBuf( pComBuf, b );
		b = CI_DATA_SEGMENT;
		CB_PreSetComBuf( pComBuf, b );
	}
	/*
	** Put the remainder of the connection path into the packet.
	*/
	CB_PrependComBuf( pComBuf, pbPath, ( UINT16 )bPathSize << 1 );
	/*
	** Build the forward open portion of the packet in the combuf.
	** Adjust the connection path size to include the module config blobs we just put into the packet.
	*/
	CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdOpenType ) );
	psLeFwdOpen = CB_GetDataPtrComBuf( pComBuf );

	psLeFwdOpen->bOpenPriorityTickTime = pConnRecord->bOpenPriorityTickTime;
	psLeFwdOpen->bOpenTimeoutTicks	   = pConnRecord->bOpenTimeoutTicks;

	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
			{
				if( pConnRecord->LeTxTag.BYTE[ 0 ] == 0 )
				{
					pConnRecord->LeTxTag.BYTE[ 0 ] = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
					pConnRecord->LeTxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->iTxTransportId & 0x00ff );
					pConnRecord->LeTxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->iTxTransportId >> 8 ) & 0x00ff );
				}
			}
			else
			{
				if( pConnRecord->LeTxTag.DWORD == 0 )
				{
					pConnRecord->LeTxTag.DWORD = ( UINT32 )pConnRecord->iTxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
				}
			}
		}
		if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
		{
			if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
			{
				if( pConnRecord->LeRxTag.BYTE[ 0 ] == 0 )
				{
					pConnRecord->LeRxTag.BYTE[ 0 ] = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
					pConnRecord->LeRxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->iRxTransportId & 0x00ff );
					pConnRecord->LeRxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->iRxTransportId >> 8 ) & 0x00ff );
				}
			}
			else
			{
				if( pConnRecord->LeRxTag.DWORD == 0 )
				{
					pConnRecord->LeRxTag.DWORD = ( UINT32 )pConnRecord->iRxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
				}
			}
		}

		if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
		{
			psLeFwdOpen->sLeOTConnId.T24.bMacId = pConnRecord->LeTxTag.BYTE[ 0 ];
			dat.BYTE[ 0 ] = pConnRecord->LeTxTag.BYTE[ 1 ];
			dat.BYTE[ 1 ] = pConnRecord->LeTxTag.BYTE[ 2 ];
			psLeFwdOpen->sLeOTConnId.T24.iLeConnNumber	= dat.WORD;
			psLeFwdOpen->sLeOTConnId.T24.bAbandoned 	= 0x00;

			psLeFwdOpen->sLeTOConnId.T24.bMacId = pConnRecord->LeRxTag.BYTE[ 0 ];
			dat.BYTE[ 0 ] = pConnRecord->LeRxTag.BYTE[ 1 ];
			dat.BYTE[ 1 ] = pConnRecord->LeRxTag.BYTE[ 2 ];
			psLeFwdOpen->sLeTOConnId.T24.iLeConnNumber	= dat.WORD;
			psLeFwdOpen->sLeTOConnId.T24.bAbandoned 	= 0x00;
		}
		else
		{
			UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], pConnRecord->LeTxTag.DWORD );
			UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], pConnRecord->LeRxTag.DWORD );
		}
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
	psLeFwdOpen->iLeOConnectionSn	= UC_iTOiLe( pConnRecord->iRecordId );
	psLeFwdOpen->iLeOVendorId		= UC_iTOiLe( ID_CurrentSts.iVendor );
	UC_bTObLongSwap( &psLeFwdOpen->lLeODeviceSn[ 0 ], &ID_CurrentSts.lSerialNumber[ 0 ] );
	psLeFwdOpen->bTimeoutMult		= pTrrblOrig->bTimeoutMult;
	UC_bTObLong( &psLeFwdOpen->lLeOTRpi[ 0 ], &pTrrblOrig->lLeOTRpi[ 0 ] );
	psLeFwdOpen->iLeOTConnParams	= pTrrblOrig->iLeOTParams;
	UC_bTObLong( &psLeFwdOpen->lLeTORpi[ 0 ], &pTrrblOrig->lLeTORpi[ 0 ] );
	psLeFwdOpen->iLeTOConnParams	= pTrrblOrig->iLeTOParams;
	psLeFwdOpen->bClassTrigger		= pTrrblOrig->bClassTrigger;
	psLeFwdOpen->bConnPathSize		= ( UINT8 )iConnPathSize;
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
** cm_IssueFwdOpen()
**---------------------------------------------------------------------------
*/
void	cm_IssueFwdOpen( CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType			*pComBuf;
	UM_ClientTrrblType		*pTrrblUcmm;
	UINT16					iBridgeCount;

	pComBuf = cm_BuildFwdOpen( pConnRecord, &iBridgeCount );

	pTrrblUcmm = GS_NewTrrbl( UM_ClientTrrblType );
	pTrrblUcmm->eRequest					= TREQ_UCMM_CLIENT_REQUEST;
	pTrrblUcmm->xReturnQueue				= CM_xQid;
	pTrrblUcmm->xUserHandle 				= (void *)pConnRecord->iRecordId;

	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		pTrrblUcmm->nTimeout				= CD_p[ pConnRecord->iPortId ].nForwardReqTime;
	}
	else
	{
		pTrrblUcmm->nTimeout				= CM_DecodeTimePerTickAndTicks( pConnRecord->bOpenPriorityTickTime, pConnRecord->bOpenTimeoutTicks );
	}

	pTrrblUcmm->pRequest					= pComBuf;
	pTrrblUcmm->pResponse					= NULL;
	pTrrblUcmm->iPort						= pConnRecord->iPortId;
	pTrrblUcmm->lDestMac					= pConnRecord->lMacId;
	pTrrblUcmm->bFixedTag					= cm_FixedTagBuild( pConnRecord->iPortId, (UINT8)pConnRecord->lMacId, pComBuf );
	pTrrblUcmm->bUcmmCode					= UM_REQUEST_ACKED;
	pTrrblUcmm->sMessageType.BIT.bRequest	= CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType		= CD_MSG_TP_FORWARD_OPEN;
	pTrrblUcmm->sMessageType.BIT.bClass 	= pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK;
	pTrrblUcmm->bRemainHops 				= ( UINT8 )iBridgeCount;
	pTrrblUcmm->pConnRecord 				= (void *)pConnRecord;
#ifdef EN_USE_CLASS_1
	pTrrblUcmm->iOTPort 					= pConnRecord->iTxSocPort;
	pTrrblUcmm->iTOPort 					= pConnRecord->iRxSocPort;
	pTrrblUcmm->lOTAddr 					= pConnRecord->lTxSocAddr;
	pTrrblUcmm->lTOAddr 					= pConnRecord->lRxSocAddr;
#endif
	pTrrblUcmm->lUserTimeout = pConnRecord->lUserTimeout;
	GS_PutMsgQueue( UM_xQid, pTrrblUcmm );

	pConnRecord->lSteps |= CM_PT_FO_ISSUED;
}

/*---------------------------------------------------------------------------
** cm_BuildLargeFwdOpen()
**---------------------------------------------------------------------------
*/
#ifdef	CM_USE_LARGE_FOPEN
CB_ComBufType	*cm_BuildLargeFwdOpen( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount )
{
	UINT8					bPathSize;
	UINT16					iConnPathSize;
	CB_ComBufType			*pComBuf;
	UINT8					*pbPath;
	CI_IoiCIType			*psIoi;
	CM_LeLargeFwdOpenType	*psLeFwdOpen;
	CM_OriginateTrrblType	*pTrrblOrig;
	UINT8					b;
	UINT32					lConnParamsWork;
	union
	{
		UINT8	BYTE[ 2 ];
		UINT16	WORD;
	}dat;

	/*
	** Allocate a combuf for the forward open packet to be sent to the target.
	*/
	pTrrblOrig = pConnRecord->pTrrblOrig;
	if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
	{
		/*
		** The first portion of the connection path contains:
		**	  OT schedule segment
		**	  OT schedule
		**	  Port segment
		**	  Destination mac id
		**	  TO schedule segment
		**	  TO schedule
		*/
		pbPath = (UINT8 *)( pTrrblOrig->paiLePath );
		bPathSize = pTrrblOrig->bPathSize;
		pbPath++;
		if( *pbPath == 0 )
		{
			*pbPath = *( pbPath + 4 ) = pTrrblOrig->bTOSchedule;
		}
		pbPath++;
		bPathSize--;

		pbPath++;
		pbPath++;
		bPathSize--;
	}
	else
	{
		/*
		** The first portion of the connection path contains:
		**	  Port segment
		**	  Destination mac id
		*/
		pbPath = (UINT8 *)( pTrrblOrig->paiLePath );
		bPathSize = pTrrblOrig->bPathSize;
		if( ( *pbPath & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_N_BIT )
		{
			b = *( pbPath + 1 );
			pbPath += ( 2 + b );
			if( b & 0x01 )
			{
				pbPath++;
			}
			bPathSize -= ( ( ( b + 1 ) >> 1 ) + 1 );
		}
		else
		{
			pbPath += 2;
			bPathSize--;
		}
	}
	*piBridgeCount = CI_BridgeCountCalc( ( UINT16 )bPathSize << 1, pbPath );
	iConnPathSize = ( UINT16 )bPathSize + ( UINT16 )pTrrblOrig->bConfigSize1 + ( UINT16 )pTrrblOrig->bConfigSize2;
	if( ( pTrrblOrig->bConfigSize1 != 0 )||( pTrrblOrig->bConfigSize2 != 0 ) )
	{
		iConnPathSize++;
	}
	pComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( CI_IoiCIType ) + sizeof( CM_LeLargeFwdOpenType ) + ( iConnPathSize << 1 ) );
	if( pTrrblOrig->bConfigSize2 != 0 )
	{
		CB_PrependComBuf( pComBuf, pTrrblOrig->paiLeConfig2, pTrrblOrig->bConfigSize2 << 1 );
	}
	if( pTrrblOrig->bConfigSize1 != 0 )
	{
		CB_PrependComBuf( pComBuf, pTrrblOrig->paiLeConfig1, pTrrblOrig->bConfigSize1 << 1 );
	}
	if( b = pTrrblOrig->bConfigSize1 + pTrrblOrig->bConfigSize2 )
	{
		CB_PreSetComBuf( pComBuf, b );
		b = CI_DATA_SEGMENT;
		CB_PreSetComBuf( pComBuf, b );
	}
	/*
	** Put the remainder of the connection path into the packet.
	*/
	CB_PrependComBuf( pComBuf, pbPath, bPathSize << 1 );
	/*
	** Build the forward open portion of the packet in the combuf.
	** Adjust the connection path size to include the module config blobs we just put into the packet.
	*/
	CB_ExpandComBuf( pComBuf, sizeof( CM_LeLargeFwdOpenType ) );
	psLeFwdOpen = CB_GetDataPtrComBuf( pComBuf );

	psLeFwdOpen->bOpenPriorityTickTime = pConnRecord->bOpenPriorityTickTime;
	psLeFwdOpen->bOpenTimeoutTicks	   = pConnRecord->bOpenTimeoutTicks;

	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	   || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
			{
				if( pConnRecord->LeTxTag.BYTE[ 0 ] == 0 )
				{
					pConnRecord->LeTxTag.BYTE[ 0 ] = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
					pConnRecord->LeTxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->iTxTransportId & 0x00ff );
					pConnRecord->LeTxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->iTxTransportId >> 8 ) & 0x00ff );
				}
			}
			else
			{
				if( pConnRecord->LeTxTag.DWORD == 0 )
				{
					pConnRecord->LeTxTag.DWORD = ( UINT32 )pConnRecord->iTxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
				}
			}
		}
		if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
		{
			if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
			{
				if( pConnRecord->LeRxTag.BYTE[ 0 ] == 0 )
				{
					pConnRecord->LeRxTag.BYTE[ 0 ] = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
					pConnRecord->LeRxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->iRxTransportId & 0x00ff );
					pConnRecord->LeRxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->iRxTransportId >> 8 ) & 0x00ff );
				}
			}
			else
			{
				if( pConnRecord->LeRxTag.DWORD == 0 )
				{
					pConnRecord->LeRxTag.DWORD = ( UINT32 )pConnRecord->iRxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
				}
			}
		}
		if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
		{
			psLeFwdOpen->sLeOTConnId.T24.bMacId = pConnRecord->LeTxTag.BYTE[ 0 ];
			dat.BYTE[ 0 ] = pConnRecord->LeTxTag.BYTE[ 1 ];
			dat.BYTE[ 1 ] = pConnRecord->LeTxTag.BYTE[ 2 ];
			psLeFwdOpen->sLeOTConnId.T24.iLeConnNumber	= dat.WORD;
			psLeFwdOpen->sLeOTConnId.T24.bAbandoned 	= 0x00;

			psLeFwdOpen->sLeTOConnId.T24.bMacId = pConnRecord->LeRxTag.BYTE[ 0 ];
			dat.BYTE[ 0 ] = pConnRecord->LeRxTag.BYTE[ 1 ];
			dat.BYTE[ 1 ] = pConnRecord->LeRxTag.BYTE[ 2 ];
			psLeFwdOpen->sLeTOConnId.T24.iLeConnNumber	= dat.WORD;
			psLeFwdOpen->sLeTOConnId.T24.bAbandoned 	= 0x00;
		}
		else
		{
			UC_lTObSwap( &psLeFwdOpen->sLeOTConnId.aT32[ 0 ], pConnRecord->LeTxTag.DWORD );
			UC_lTObSwap( &psLeFwdOpen->sLeTOConnId.aT32[ 0 ], pConnRecord->LeRxTag.DWORD );
		}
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
	psLeFwdOpen->iLeOConnectionSn	= UC_iTOiLe( pConnRecord->iRecordId );
	psLeFwdOpen->iLeOVendorId		= UC_iTOiLe( ID_CurrentSts.iVendor );
	UC_bTObLongSwap( &psLeFwdOpen->lLeODeviceSn[0], &ID_CurrentSts.lSerialNumber[ 0 ] );
	psLeFwdOpen->bTimeoutMult		= pTrrblOrig->bTimeoutMult;

	UC_bTObLong( &psLeFwdOpen->lLeOTRpi[ 0 ], &pTrrblOrig->lLeOTRpi[ 0 ] );

	lConnParamsWork = ( UINT32 )( UC_iTOiLe( pTrrblOrig->iLeOTParams ) );
	lConnParamsWork = ( lConnParamsWork << 16 ) & 0xFE000000;
	lConnParamsWork |= ( UINT32 )pTrrblOrig->iConnectSizeOT;
	UC_lTObSwap( &psLeFwdOpen->lLeOTConnParams[ 0 ], lConnParamsWork );

	UC_bTObLong( &psLeFwdOpen->lLeTORpi[ 0 ], &pTrrblOrig->lLeTORpi[ 0 ] );

	lConnParamsWork = ( UINT32 )( UC_iTOiLe( pTrrblOrig->iLeTOParams ) );
	lConnParamsWork = ( lConnParamsWork << 16 ) & 0xFE000000;
	lConnParamsWork |= ( UINT32 )pTrrblOrig->iConnectSizeTO;
	UC_lTObSwap( &psLeFwdOpen->lLeTOConnParams[ 0 ], lConnParamsWork );

	psLeFwdOpen->bClassTrigger		= pTrrblOrig->bClassTrigger;
	psLeFwdOpen->bConnPathSize		= ( UINT8 )iConnPathSize;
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
#endif

/*---------------------------------------------------------------------------
** cm_IssueLargeFwdOpen()
**---------------------------------------------------------------------------
*/
#ifdef	CM_USE_LARGE_FOPEN
void	cm_IssueLargeFwdOpen( CM_ConnectionRecordType *pConnRecord )
{
	CB_ComBufType		*pComBuf;
	UM_ClientTrrblType	*pTrrblUcmm;
	UINT16				iBridgeCount;

	pComBuf = cm_BuildLargeFwdOpen( pConnRecord, &iBridgeCount );

	pTrrblUcmm = GS_NewTrrbl( UM_ClientTrrblType );
	pTrrblUcmm->eRequest					= TREQ_UCMM_CLIENT_REQUEST;
	pTrrblUcmm->xReturnQueue				= CM_xQid;
	pTrrblUcmm->xUserHandle 				= (void *)pConnRecord->iRecordId;

	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		pTrrblUcmm->nTimeout				= CD_p[ pConnRecord->iPortId ].nForwardReqTime;
	}
	else
	{
		pTrrblUcmm->nTimeout				= CM_DecodeTimePerTickAndTicks( pConnRecord->bOpenPriorityTickTime, pConnRecord->bOpenTimeoutTicks );
	}

	pTrrblUcmm->pRequest					= pComBuf;
	pTrrblUcmm->pResponse					= NULL;
	pTrrblUcmm->iPort						= pConnRecord->iPortId;
	pTrrblUcmm->lDestMac					= pConnRecord->lMacId;
	pTrrblUcmm->bFixedTag					= cm_FixedTagBuild( pConnRecord->iPortId, (UINT8)pConnRecord->lMacId, pComBuf );
	pTrrblUcmm->bUcmmCode					= UM_REQUEST_ACKED;
	pTrrblUcmm->sMessageType.BIT.bRequest	= CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType		= CD_MSG_TP_FORWARD_OPEN;
	pTrrblUcmm->sMessageType.BIT.bClass 	= pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK;
	pTrrblUcmm->bRemainHops 				= ( UINT8 )iBridgeCount;
	pTrrblUcmm->pConnRecord 				= (void *)pConnRecord;
#ifdef EN_USE_CLASS_1
	pTrrblUcmm->iOTPort 					= pConnRecord->iTxSocPort;
	pTrrblUcmm->iTOPort 					= pConnRecord->iRxSocPort;
	pTrrblUcmm->lOTAddr 					= pConnRecord->lTxSocAddr;
	pTrrblUcmm->lTOAddr 					= pConnRecord->lRxSocAddr;
#endif
	pTrrblUcmm->lUserTimeout = pConnRecord->lUserTimeout;
	GS_PutMsgQueue( UM_xQid, pTrrblUcmm );

	pConnRecord->lSteps |= CM_PT_FO_ISSUED;
}
#endif

/*---------------------------------------------------------------------------
** cm_OpenConnection()
**---------------------------------------------------------------------------
*/
void	cm_OpenConnection( CM_OriginateTrrblType *pTrrbl )
{
	CM_ConnectionRecordType *pConnRecord;
	UINT8					bTrpClass;
	UINT16					iOTConnParams;
	UINT16					iTOConnParams;

	if( pTrrbl->eStatus != NA_SUCCESS )
	{
		switch( pTrrbl->eStatus )
		{
			case CD_MACID_INVALID:
				pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
				pTrrbl->iExtStatus 			= CM_ERC_BAD_LINK_ADDRESS;
				pTrrbl->bExtStatusSizeWord 	= 1;
				pTrrbl->iTConnMaxSize		= 0;
				break;

			case CD_PORTID_INVALID:
				pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
				pTrrbl->iExtStatus 			= CM_ERC_BAD_PORT;
				pTrrbl->bExtStatusSizeWord 	= 1;
				pTrrbl->iTConnMaxSize		= 0;
				break;

			default:
				pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
				pTrrbl->iExtStatus 			= CM_ERC_MISCELLANEOUS;
				pTrrbl->bExtStatusSizeWord 	= 1;
				pTrrbl->iTConnMaxSize		= 0;
				break;
		}
		NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
		GS_ReturnTrrbl( pTrrbl );
		return;
	}
	bTrpClass = pTrrbl->bClassTrigger & CM_TCT_CLASS_MASK;
	switch( bTrpClass )
	{
#ifdef CD_USE_CLASS_0
		case CM_TCT_CLASS_0:
			break;
#endif
#ifdef CD_USE_CLASS_1
		case CM_TCT_CLASS_1:
			break;
#endif
		case CM_TCT_CLASS_3:
			break;

		default:
			pTrrbl->eStatus 			= CM_FAULT_TYPE;
			pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
			pTrrbl->iExtStatus 			= CM_ERC_BAD_TRANSPORT;
			pTrrbl->bExtStatusSizeWord 	= 1;
			pTrrbl->iTConnMaxSize		= 0;

			NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
			GS_ReturnTrrbl( pTrrbl );
			return;
	}
	if( ( bTrpClass  == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) )
	{
		if( !( cm_s.bAllowClass1 & CM_ALLOW_ORIGINATOR ) )
		{
			pTrrbl->eStatus = CM_CLASS1_DISABLE;
			GS_ReturnTrrbl( pTrrbl );
			return;
		}
	}
	iOTConnParams = UC_iTOiLe( pTrrbl->iLeOTParams );
	if( ( ( iOTConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_MULTICAST ) && ( ( iOTConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_POINT ) )
	{
		pTrrbl->eStatus 			= CM_BAD_CONN_TYPE;
		pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
		pTrrbl->iExtStatus 			= CM_ERC_BAD_CONN_TYPE;
		pTrrbl->bExtStatusSizeWord 	= 1;
		pTrrbl->iTConnMaxSize		= 0;
		NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
		GS_ReturnTrrbl( pTrrbl );
		return;
	}
	iTOConnParams = UC_iTOiLe( pTrrbl->iLeTOParams );
	if( ( ( iTOConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_MULTICAST ) && ( ( iTOConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_POINT ) )
	{
		pTrrbl->eStatus 			= CM_BAD_CONN_TYPE;
		pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
		pTrrbl->iExtStatus 			= CM_ERC_BAD_CONN_TYPE;
		pTrrbl->bExtStatusSizeWord 	= 1;
		pTrrbl->iTConnMaxSize		= 0;
		NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
		GS_ReturnTrrbl( pTrrbl );
		return;
	}
	if( ( pConnRecord = cm_MallocConnRec() ) == NULL )
	{
		pTrrbl->eStatus 			= CM_ALLOC_FAILED;
		pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
		pTrrbl->iExtStatus 			= CM_ERC_NO_CM_RESOURCES;
		pTrrbl->bExtStatusSizeWord 	= 1;
		pTrrbl->iTConnMaxSize		= 0;
		NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
		GS_ReturnTrrbl( pTrrbl );
		return;
	}
	pConnRecord->iState = CM_PS_ORIGINATOR;
#ifdef	CM_USE_LARGE_FOPEN
	if( ( pTrrbl->iConnectSizeOT > CM_CP_SIZE_MASK )
	 || ( pTrrbl->iConnectSizeTO > CM_CP_SIZE_MASK )
	 || ( pTrrbl->fLargeForwardOpen ) )
	{
		pConnRecord->fLargeOpen = TRUE;
	}
	else
	{
		pConnRecord->fLargeOpen = FALSE;
		iOTConnParams = ( iOTConnParams & ( ~CM_CP_SIZE_MASK ) ) | ( pTrrbl->iConnectSizeOT & CM_CP_SIZE_MASK );
		pTrrbl->iLeOTParams = UC_iTOiLe( iOTConnParams );
		iTOConnParams = ( iTOConnParams & ( ~CM_CP_SIZE_MASK ) ) | ( pTrrbl->iConnectSizeTO & CM_CP_SIZE_MASK );
		pTrrbl->iLeTOParams = UC_iTOiLe( iTOConnParams );
	}
	if( bTrpClass == CM_TCT_CLASS_0 )
	{
		pConnRecord->iRxDataSize = pTrrbl->iConnectSizeTO;
		pConnRecord->iTxDataSize = pTrrbl->iConnectSizeOT;
	}
	else
	{
		pConnRecord->iRxDataSize = pTrrbl->iConnectSizeTO - 2;
		pConnRecord->iTxDataSize = pTrrbl->iConnectSizeOT - 2;
	}
#else
	if( bTrpClass == CM_TCT_CLASS_0 )
	{
		pConnRecord->iRxDataSize = iTOConnParams & CM_CP_SIZE_MASK;
		pConnRecord->iTxDataSize = iOTConnParams & CM_CP_SIZE_MASK;
	}
	else
	{
		pConnRecord->iRxDataSize = ( iTOConnParams & CM_CP_SIZE_MASK ) - 2;
		pConnRecord->iTxDataSize = ( iOTConnParams & CM_CP_SIZE_MASK ) - 2;
	}
#endif
	if( ( pConnRecord->iPortId = pTrrbl->iPortId ) > CD_LAST_PORT )
	{
		cm_FreeConnRec( pConnRecord );
		pTrrbl->eStatus 			= CM_FAULT_TYPE;
		pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
		pTrrbl->iExtStatus 			= CM_ERC_BAD_PORT;
		pTrrbl->bExtStatusSizeWord 	= 1;
		pTrrbl->iTConnMaxSize		= 0;
		NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
		GS_ReturnTrrbl( pTrrbl );
		return;
	}
	if( ( ( pConnRecord->lMacId = pTrrbl->lMacId ) == CD_p[ pConnRecord->iPortId ].lMacId )
	 || ( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) && ( ( pConnRecord->lMacId = pTrrbl->lMacId ) & 0xFF000000 ) == 0x7F000000 ) )

	{
		cm_FreeConnRec( pConnRecord );
		pTrrbl->eStatus 			= CM_FAULT_TYPE;
		pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
		pTrrbl->iExtStatus 			= CM_ERC_BAD_LINK_AD_TO_SELF;
		pTrrbl->bExtStatusSizeWord 	= 1;
		pTrrbl->iTConnMaxSize		= 0;
		NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
		GS_ReturnTrrbl( pTrrbl );
		return;
	}
	if( CD_p[ pConnRecord->iPortId ].iPortType == 0 )
	{
		cm_FreeConnRec( pConnRecord );
		pTrrbl->eStatus 			= CM_FAULT_TYPE;
		pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
		pTrrbl->iExtStatus 			= CM_ERC_BAD_PORT;
		pTrrbl->bExtStatusSizeWord 	= 1;
		pTrrbl->iTConnMaxSize		= 0;
		NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
									(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
		GS_ReturnTrrbl( pTrrbl );
		return;
	}
	pConnRecord->pTrrblOrig 		= pTrrbl;
	pConnRecord->sKey 				= pTrrbl->sKey;
	pConnRecord->xUserHandle		= pTrrbl->xUserHandle;
	pConnRecord->xQidOrig			= pTrrbl->xReturnQueue;
	pConnRecord->bClassTrigger		= pTrrbl->bClassTrigger;

	pConnRecord->bTimeoutMult		= pTrrbl->bTimeoutMult;
	if( ( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) || ( pConnRecord->iPortId == CD_GENERAL_PORT ) )
		&& ( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) ) )
	{
		pConnRecord->lTxRpi 		= UC_bTOlSwap( &pTrrbl->lLeOTRpi[ 0 ] );
		pConnRecord->lRxRpi 		= UC_bTOlSwap( &pTrrbl->lLeTORpi[ 0 ] );
		pConnRecord->lTimeout		= cm_TimeOutCalculation( UC_bTOlSwap( &pTrrbl->lLeTORpi[ 0 ] ), pConnRecord->bTimeoutMult );
	}
	else
	{
		pConnRecord->lOTApi 		= UC_bTOlSwap( &pTrrbl->lLeOTRpi[ 0 ] );
		pConnRecord->lTOApi 		= UC_bTOlSwap( &pTrrbl->lLeTORpi[ 0 ] );
		pConnRecord->lTimeout		= cm_TimeOutCalculation( pConnRecord->lTOApi, pConnRecord->bTimeoutMult );
#ifdef CD_SM_OBJECTS
		if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
		{
			cm_UnpackSchedule( pConnRecord, pTrrbl->bOTSchedule );
			if( !cm_TimeOutValueCheck( pConnRecord->lOTApi, pConnRecord ) )
			{
				cm_FreeConnRec( pConnRecord );
				pTrrbl->eStatus 			= CM_FAULT_TYPE;
				pTrrbl->bGenStatus 			= CI_GRC_FAILURE;
				pTrrbl->iExtStatus 			= CM_ERC_UCSEND_PARAM_ERR;
				pTrrbl->bExtStatusSizeWord 	= 1;
				pTrrbl->iTConnMaxSize		= 0;
				NA_CmOrgErrOpenIndiNonWait( pTrrbl->iExtStatus,	(UINT16)pTrrbl->xUserHandle + 1,
											(UINT8)pTrrbl->iPortId, (UINT8)pTrrbl->lMacId );
				GS_ReturnTrrbl( pTrrbl );
				return;
			}
		}
#endif
	}
	pConnRecord->iOTConnParams		= iOTConnParams;
	pConnRecord->iTOConnParams		= iTOConnParams;
	pConnRecord->iClass 			= pTrrbl->iClass;
	pConnRecord->iInstance			= 1;
	pConnRecord->iConnPointConsumer = pTrrbl->iInstanceConsumer;
	pConnRecord->iConnPointProducer = pTrrbl->iInstanceProducer;
	pConnRecord->bOTHeaderFormat	= pTrrbl->bOTHeaderFormat;
	pConnRecord->bTOHeaderFormat	= pTrrbl->bTOHeaderFormat;
	pConnRecord->bHeaderConsumer	= pTrrbl->bHeaderConsumer;
	pConnRecord->bHeaderProducer	= pTrrbl->bHeaderProducer;

	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		pConnRecord->iRxTransportId = CM_TRAN_ID_POSTPONED;
		pConnRecord->iTxTransportId = CM_TRAN_ID_POSTPONED;
	}
	pConnRecord->fBridge			= FALSE;
	/*
	** Initialize transport related information in the connection record.
	*/
	pConnRecord->xQid				= GS_NO_QUEUE;
	/*
	** Fill in the tags in the connection record.
	** Leave the tags we pick 0.
	** The transport code will select a tag and fill in the details.
	*/
	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			/*
			** Originator to target connection (O-T) (We're the producer).
			** Multicast, we pick the tag.
			*/
			pConnRecord->iTxTransportId = CM_TRAN_ID_UNSTARTED;
#ifdef EN_USE_CLASS_1
			pConnRecord->eTxAddressing	= CD_ADM_SELF_MULTICAST;
#endif
		}
		else
		{
#ifdef EN_USE_CLASS_1
			pConnRecord->eTxAddressing	= CD_ADM_OTHER;
#endif
		}
		if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
		{
			/*
			** Target to originator connection (T-O) (We're the consumer).
			** Point to point, we pick the tag.
			*/
			pConnRecord->iRxTransportId = CM_TRAN_ID_UNSTARTED;
#ifdef EN_USE_CLASS_1
			pConnRecord->eRxAddressing	= CD_ADM_SELF_UNICAST;
#endif
		}
		else
		{
#ifdef EN_USE_CLASS_1
			pConnRecord->eRxAddressing	= CD_ADM_OTHER;
#endif
		}
		pConnRecord->bOpenPriorityTickTime = 3;
		pConnRecord->bOpenTimeoutTicks	   = 250;	/* This equates to 2 seconds */
	}
	else
	{
		pConnRecord->fTransportSet	= FALSE;
		pConnRecord->sOTConnId.lT32 = 0;
		pConnRecord->sTOConnId.lT32 = 0;
		pConnRecord->iLeSeqCount	= 1;
		pConnRecord->fSequenceCountWrapped = FALSE;
		CM_EncodeTimePerTickAndTicks( pTrrbl->lForwardOpenCloseTimeout, &pConnRecord->bOpenPriorityTickTime, &pConnRecord->bOpenTimeoutTicks );
	}
	pConnRecord->bClosePriorityTickTime = pConnRecord->bOpenPriorityTickTime;
	pConnRecord->bCloseTimeoutTicks 	= pConnRecord->bOpenTimeoutTicks;
	pConnRecord->bOpenPathSizeWord 		= pTrrbl->bPathSize;
	pConnRecord->lUserTimeout			= pTrrbl->lUserTimeout;

	/*
	** Hook the new connection record in at the head of the linked list.
	*/
#if 0
	GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
	{
#endif
		LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pConnRecord );
#if 0
	}
	GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
	cm_IssueAppOpenClose( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessFwdReply()
**---------------------------------------------------------------------------
*/
void	cm_ProcessFwdReply( UM_ClientTrrblType *pTrrbl )
{
	CB_ComBufType			*pComBuf;
	CM_ConnectionRecordType *pConnRecord;
	CM_LeFwdOpenReplyType	*psLeFwdOpenReply;
	CI_LeBadReplyHeaderAddType *psLeReplyHeader;
	UINT8					*pbDat;
	UINT16					dm;
	UINT16					iIoiSize;
	UINT16					*piObjStatus;
	UINT8					bReplyDataSize;
#ifdef CM_USE_IO_BRIDGE
	CM_ConnectionRecordType *pLink;
	void					*pNewApp;
#endif

	/*
	** Get the basic info about the connection.
	*/
	pComBuf = pTrrbl->pResponse;
	if( ( pConnRecord = cm_FindRecordId( ( UINT16 )( pTrrbl->xUserHandle ) ) ) == NULL )
	{
		GS_DeleteTrrbl( pTrrbl );
		if( pComBuf != NULL )
		{
			CB_DeleteComBuf( pComBuf );
		}
		return;
	}
	/*
	** Copy any returned error codes into the connection record.
	** Retain any previously logged error codes.
	*/
	if( pConnRecord->bGenStatus != CI_GRC_SUCCESS )
	{
		goto CmpFwdReplyCkeck;
	}
	if( ( pTrrbl->eStatus != NA_SUCCESS ) || ( pComBuf == NULL ) )
	{
		pConnRecord->bGenStatus = CI_GRC_FAILURE;
		pConnRecord->iObjStatus	= ( ( pTrrbl->eStatus == UM_CLIENT_ABORT_PACKET ) || ( pTrrbl->eStatus == UM_CLIENT_ABORT_PACKET ) )
									? pTrrbl->iExtStatus : CM_ERC_UCSEND_TIMED_OUT;
		pConnRecord->iTConnMaxSize	= 0;
		pConnRecord->bObjStatusSizeWord = 1;
		if( pConnRecord->lSteps & CM_PT_FC_ISSUED )
		{
			pConnRecord->eFwdCloseSts	= CM_FWD_REQ_TIMEOUT;
		}
		else
		{
			pConnRecord->eFwdOpenSts	= CM_FWD_REQ_TIMEOUT;
		}
		goto CmpFwdReplyCkeck;
	}
	if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CI_GoodReplyHeaderType ) )
	{
		pConnRecord->bGenStatus 	= CI_GRC_FAILURE;
		pConnRecord->iObjStatus 	= CM_ERC_MISCELLANEOUS;
		pConnRecord->iTConnMaxSize	= 0;
		pConnRecord->bObjStatusSizeWord = 1;
		if( pConnRecord->lSteps & CM_PT_FC_ISSUED )
		{
			pConnRecord->eFwdCloseSts	= CM_FWD_INVALID_RESP;
		}
		else
		{
			pConnRecord->eFwdOpenSts	= CM_FWD_INVALID_RESP;
		}
		goto CmpFwdReplyCkeck;
	}
	psLeReplyHeader = CB_GetDataPtrComBuf( pComBuf );
	iIoiSize = sizeof( CI_GoodReplyHeaderType ) + ( ( UINT16 )psLeReplyHeader->bObjStatusSize << 1 );
	if( CB_GetDataSizeComBuf( pComBuf ) < iIoiSize )
	{
		pConnRecord->bGenStatus 	= CI_GRC_FAILURE;
		pConnRecord->iObjStatus 	= CM_ERC_MISCELLANEOUS;
		pConnRecord->iTConnMaxSize	= 0;
		pConnRecord->bObjStatusSizeWord = 1;
		if( pConnRecord->lSteps & CM_PT_FC_ISSUED )
		{
			pConnRecord->eFwdCloseSts	= CM_FWD_INVALID_RESP;
		}
		else
		{
			pConnRecord->eFwdOpenSts	= CM_FWD_INVALID_RESP;
		}
		goto CmpFwdReplyCkeck;
	}
	pConnRecord->bGenStatus = psLeReplyHeader->bGenStatus;
	pConnRecord->bObjStatusSizeWord = psLeReplyHeader->bObjStatusSize;
	piObjStatus = (UINT16*)( psLeReplyHeader + 1 );
	pConnRecord->iObjStatus = ( psLeReplyHeader->bObjStatusSize != 0 ) ? UC_iTOiLe( *piObjStatus ) : 0;
	pConnRecord->iTConnMaxSize = ( psLeReplyHeader->bObjStatusSize > 1 ) ? UC_iTOiLe( *( piObjStatus + 1 ) ) : 0;

	if( psLeReplyHeader->bGenStatus != CI_GRC_SUCCESS )
	{
		if( CB_GetDataSizeComBuf( pComBuf ) < ( iIoiSize + sizeof( CM_LeFwdOpenErrorReplyType ) + sizeof( UINT16 ) ) )
		{
			pConnRecord->bGenStatus 	= CI_GRC_FAILURE;
			pConnRecord->iObjStatus 	= CM_ERC_MISCELLANEOUS;
			pConnRecord->iTConnMaxSize	= 0;
			pConnRecord->bObjStatusSizeWord = 1;
#ifdef CM_USE_LARGE_FOPEN
			if( ( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN ) ||
				( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_LARGE_FWD_OPEN ) )
#else
			if( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN )
#endif
			{
				pConnRecord->eFwdOpenSts	= CM_FWD_INVALID_RESP;
			}
			else
			{
				pConnRecord->eFwdCloseSts	= CM_FWD_INVALID_RESP;
			}
			goto CmpFwdReplyCkeck;
		}
		pbDat = (UINT8 *)CB_GetDataPtrComBuf( pComBuf ) + iIoiSize + sizeof( CM_LeFwdOpenErrorReplyType );
#ifdef CM_USE_LARGE_FOPEN
		if( ( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN ) ||
			( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_LARGE_FWD_OPEN ) )
#else
		if( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN )
#endif
		{
			pConnRecord->bOpenPathSizeWord = *pbDat;
			pConnRecord->eFwdOpenSts	= CM_FWD_ERR_RESP;
		}
		else
		{
			pConnRecord->bClosePathSizeWord = *pbDat;
			pConnRecord->eFwdCloseSts	= CM_FWD_ERR_RESP;
		}
#ifdef	CD_GN_OBJECTS
#ifdef CM_USE_LARGE_FOPEN
		if( ( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN ) ||
			( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_LARGE_FWD_OPEN ) )
#else
		if( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN )
#endif
		{
			if( ( pConnRecord->iPortId == CD_GENERAL_PORT ) &&
				( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
			   || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
			{
				if( pConnRecord->iObjStatus == CM_ERC_NO_CID_RESOURCES )
				{
					if( pConnRecord->eForwardRetrySts == CM_FRTSTS_INIT )
					{
						pConnRecord->eForwardRetrySts = CM_FRTSTS_READY;
					}
				}
			}
		}
#endif
		goto CmpFwdReplyCkeck;
	}
	else
	{
#ifdef CM_USE_LARGE_FOPEN
		if( ( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN ) ||
			( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_LARGE_FWD_OPEN ) )
#else
		if( ( psLeReplyHeader->bService & ~CI_SC_REPLY_MASK ) == CM_SC_FWD_OPEN )
#endif
		{
			if( CB_GetDataSizeComBuf( pComBuf ) < ( iIoiSize + sizeof( CM_LeFwdOpenReplyType ) + sizeof( UINT16 ) ) )
			{
				pConnRecord->bGenStatus 	= CI_GRC_FAILURE;
				pConnRecord->iObjStatus 	= CM_ERC_MISCELLANEOUS;
				pConnRecord->iTConnMaxSize	= 0;
				pConnRecord->bObjStatusSizeWord = 1;
				pConnRecord->eFwdOpenSts	= CM_FWD_INVALID_RESP;
				goto CmpFwdReplyCkeck;
			}
			bReplyDataSize = *( (UINT8 *)( ( UINT32 )CB_GetDataPtrComBuf( pComBuf ) + ( UINT32 )iIoiSize + sizeof( CM_LeFwdOpenReplyType ) ) );
			if( CB_GetDataSizeComBuf( pComBuf ) < ( iIoiSize + sizeof( CM_LeFwdOpenReplyType ) + sizeof( UINT16 ) + ( ( UINT16 )bReplyDataSize << 1 ) ) )
			{
				bReplyDataSize = ( UINT8 )( ( CB_GetDataSizeComBuf( pComBuf ) - ( iIoiSize + sizeof( CM_LeFwdOpenReplyType ) + sizeof( UINT16 ) ) ) >> 1 );
			}
#ifdef	CD_GN_OBJECTS
			pConnRecord->pFoReplyPacketWordSize = ( UINT16 )( ( ( sizeof( CM_LeFwdOpenReplyType ) + sizeof( UINT16 ) ) >> 1 ) + bReplyDataSize );
		 	UC_CopyMemWords( pConnRecord->pFoReplyPacket, (UINT16 *)( ( UINT32 )CB_GetDataPtrComBuf( pComBuf ) + ( UINT32 )iIoiSize ), pConnRecord->pFoReplyPacketWordSize );
#endif
			if( ( bReplyDataSize )&&( pConnRecord->fBridge ) )
			{
				pConnRecord->pFwdOpenReplyData = CB_NewComBuf( bReplyDataSize << 1 );
				CB_PrependComBuf( pConnRecord->pFwdOpenReplyData,
								  (UINT8 *)( ( UINT32 )CB_GetDataPtrComBuf( pComBuf ) + (UINT32)iIoiSize + sizeof( CM_LeFwdOpenReplyType ) + sizeof( UINT16 ) ),
								  bReplyDataSize << 1 );
			}
			pConnRecord->eFwdOpenSts = CM_FWD_SUCCESS;
		}
		else
		{
			if( CB_GetDataSizeComBuf( pComBuf ) < ( iIoiSize + sizeof( CM_LeFwdCloseReplyType ) + sizeof( UINT16 ) ) )
			{
				pConnRecord->bGenStatus 	= CI_GRC_FAILURE;
				pConnRecord->iObjStatus 	= CM_ERC_MISCELLANEOUS;
				pConnRecord->iTConnMaxSize	= 0;
				pConnRecord->bObjStatusSizeWord = 1;
				pConnRecord->eFwdCloseSts	= CM_FWD_INVALID_RESP;
				goto CmpFwdReplyCkeck;
			}
			bReplyDataSize = *( (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + (UINT32)iIoiSize + sizeof( CM_LeFwdCloseReplyType ) ) );
			if( CB_GetDataSizeComBuf( pComBuf ) < ( iIoiSize + sizeof( CM_LeFwdCloseReplyType ) + sizeof( UINT16 ) + ( (UINT16)bReplyDataSize << 1 ) ) )
			{
				bReplyDataSize = (UINT8)( ( CB_GetDataSizeComBuf( pComBuf ) - ( iIoiSize + sizeof( CM_LeFwdCloseReplyType ) + sizeof( UINT16 ) ) ) >> 1 );
			}
			if( ( bReplyDataSize )&&( pConnRecord->fBridge ) )
			{
				pConnRecord->pFwdCloseReplyData = CB_NewComBuf( bReplyDataSize << 1 );
				CB_PrependComBuf( pConnRecord->pFwdCloseReplyData,
								  (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + (UINT32)iIoiSize + sizeof( CM_LeFwdCloseReplyType ) + sizeof( UINT16 ) ),
								  bReplyDataSize << 1 );
			}
			pConnRecord->eFwdCloseSts = CM_FWD_SUCCESS;
		}
	}
CmpFwdReplyCkeck:
	/*
	** If we've had any failure, Clinton and act as if the forward close
	** has already been sent and replied to.  This insures that the generic
	** cleanup code won't try to send a forward close for a connection
	** that never really opened.
	*/
	pConnRecord->eStatus = pTrrbl->eStatus;
	if( pConnRecord->bGenStatus != CI_GRC_SUCCESS )
	{
		if( pTrrbl->eStatus == UM_CLIENT_ABORT_PACKET_NO_SOCKET )
		{
			pConnRecord->lSteps |= CM_PT_F_TRAN_ISSUED + CM_PT_F_TRAN_RETURNED;
		}
		if( pConnRecord->eCauseClose == CM_CLOSE_NOCAUSE )
		{
			pConnRecord->eCauseClose = CM_CLOSE_FORWARD;
		}
		pConnRecord->lSteps |= CM_PT_FO_RETURNED + CM_PT_FC_ISSUED + CM_PT_FC_RETURNED;

		GS_DeleteTrrbl( pTrrbl );
		if( pComBuf != NULL )
		{
			CB_DeleteComBuf( pComBuf );
		}
		cm_ContinueProcessing( pConnRecord );
		return;
	}
	/*
	** Good reply. Note that it's been received and continue processing.
	*/
	if( pConnRecord->lSteps & CM_PT_FC_ISSUED )
	{
		pConnRecord->lSteps |= CM_PT_FC_RETURNED;
		GS_DeleteTrrbl( pTrrbl );
		CB_DeleteComBuf( pComBuf );
		cm_ContinueProcessing( pConnRecord );
		return;
	}
	pConnRecord->lSteps |= CM_PT_FO_RETURNED;
	/*
	** Forward open succeeded - connection accepted by target.
	** Strip off the header and get to the interesting reply data.
	*/
	CB_ShrinkComBuf( pComBuf, sizeof( CI_GoodReplyHeaderType ) );
	psLeFwdOpenReply = CB_GetDataPtrComBuf( pComBuf );
	/*
	** Copy the information returned from the target into the connection record.
	*/
	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
		{
			pConnRecord->LeRxTag.BYTE[ 0 ] = psLeFwdOpenReply->sLeTOConnId.T24.bMacId;
			dm = UC_iTOiLe( psLeFwdOpenReply->sLeTOConnId.T24.iLeConnNumber );
			pConnRecord->LeRxTag.BYTE[ 1 ] = (UINT8)( dm & 0x00FF );
			pConnRecord->LeRxTag.BYTE[ 2 ] = (UINT8)( ( dm >> 8 ) & 0x00ff );

			pConnRecord->LeTxTag.BYTE[ 0 ] = psLeFwdOpenReply->sLeOTConnId.T24.bMacId;
			dm = UC_iTOiLe( psLeFwdOpenReply->sLeOTConnId.T24.iLeConnNumber );
			pConnRecord->LeTxTag.BYTE[ 1 ] = (UINT8)( dm & 0x00FF );
			pConnRecord->LeTxTag.BYTE[ 2 ] = (UINT8)( ( dm >> 8 ) & 0x00ff );
		}
		else
		{
			pConnRecord->LeRxTag.DWORD = UC_bTOlSwap( &psLeFwdOpenReply->sLeTOConnId.aT32[ 0 ] );
			pConnRecord->LeTxTag.DWORD = UC_bTOlSwap( &psLeFwdOpenReply->sLeOTConnId.aT32[ 0 ] );
			pConnRecord->sTOConnId.lT32 = pConnRecord->LeRxTag.DWORD;
			pConnRecord->sOTConnId.lT32 = pConnRecord->LeTxTag.DWORD;
#ifdef	CD_GN_OBJECTS
			if( pConnRecord->iPortId == CD_GENERAL_PORT )
			{
				UC_bTObLong( &( ( (CM_LeFwdOpenType *)( pConnRecord->pFoPacket ) )->sLeTOConnId.aT32[ 0 ] ), &psLeFwdOpenReply->sLeTOConnId.aT32[ 0 ] );
				UC_bTObLong( &( ( (CM_LeFwdOpenType *)( pConnRecord->pFoPacket ) )->sLeOTConnId.aT32[ 0 ] ), &psLeFwdOpenReply->sLeOTConnId.aT32[ 0 ] );
			}
#endif
#ifdef EN_USE_CLASS_1
			if( pConnRecord->eTxAddressing == CD_ADM_OTHER )
			{
				if( pTrrbl->iOTPort )
				{
					pConnRecord->iTxSocPort = pTrrbl->iOTPort;
					pConnRecord->lTxSocAddr = pTrrbl->lOTAddr;
				}
			}
			if( pConnRecord->eRxAddressing == CD_ADM_OTHER )
			{
				if( pTrrbl->iTOPort )
				{
					pConnRecord->iRxSocPort = pTrrbl->iTOPort;
					pConnRecord->lRxSocAddr = pTrrbl->lTOAddr;
				}
			}
#endif
		}
	}
	else
	{
		pConnRecord->sOTConnId.lT32 = UC_bTOlSwap( &psLeFwdOpenReply->sLeOTConnId.aT32[ 0 ] );
		pConnRecord->sTOConnId.lT32 = UC_bTOlSwap( &psLeFwdOpenReply->sLeTOConnId.aT32[ 0 ] );
#ifdef	CD_GN_OBJECTS
		if( pConnRecord->iPortId == CD_GENERAL_PORT )
		{
			UC_bTObLong( &( ( (CM_LeFwdOpenType *)( pConnRecord->pFoPacket ) )->sLeTOConnId.aT32[ 0 ] ), &psLeFwdOpenReply->sLeTOConnId.aT32[ 0 ] );
			UC_bTObLong( &( ( (CM_LeFwdOpenType *)( pConnRecord->pFoPacket ) )->sLeOTConnId.aT32[ 0 ] ), &psLeFwdOpenReply->sLeOTConnId.aT32[ 0 ] );
		}
#endif
	}
	/*
	** Mark any postponed transports as unopened since it's now OK to open them.
	*/
	if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
	 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
	{
		if( pConnRecord->iTxTransportId == CM_TRAN_ID_POSTPONED )
		{
			pConnRecord->iTxTransportId = CM_TRAN_ID_UNSTARTED;
		}
		if( pConnRecord->iRxTransportId == CM_TRAN_ID_POSTPONED )
		{
			pConnRecord->iRxTransportId = CM_TRAN_ID_UNSTARTED;
		}
	}
#ifdef CM_USE_IO_BRIDGE
	/*
	** Exchange multicast app.
	*/
	if( ( ( pConnRecord->iPortId == CD_GENERAL_PORT ) || ( pConnRecord->iPortId == CD_ETHERNET_PORT ) ) &&
		( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 ) || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
	{
		if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
		{
			pNewApp = (void *)( cm_SearchAppMultiTrg( (cm_AppIfRecordType *)pConnRecord->xRxAppSpecific,
													  pConnRecord->iPortId,
													  pConnRecord->lMacId,
													  pConnRecord->sTOConnId.lT32 ) );
			if( pNewApp != pConnRecord->xRxAppSpecific )
			{
				pLink = pConnRecord->pLinkPri;
				pLink->xTxAppSpecific = pConnRecord->xRxAppSpecific = pNewApp;
				if( pLink->iPortId == CD_GENERAL_PORT )
				{
					UC_lTObSwap( &( ( (CM_LeFwdOpenType *)( pLink->pFoPacket ) )->sLeTOConnId.aT32[ 0 ] ), ( (cm_AppIfRecordType *)pNewApp )->lTargetConnId );
				}
				if( pLink->iPortId == CD_ETHERNET_PORT )
				{
					pLink->sTOConnId.lT32 	= ( (cm_AppIfRecordType *)pNewApp )->lTargetConnId;
					pLink->LeTxTag.DWORD 	= pLink->sTOConnId.lT32;
					pLink->iTxTransportId	= ( (cm_AppIfRecordType *)pNewApp )->lTargetTransportId;
					pLink->iTxSocPort		= ( (cm_AppIfRecordType *)pNewApp )->iSocPort;
					pLink->lTxSocAddr		= ( (cm_AppIfRecordType *)pNewApp )->lSocAddr;
				}
			}
		}
	}
#endif
	/*
	** Toss the reply tribble and packet.
	** Continue processing.
	*/
	GS_DeleteTrrbl( pTrrbl );
	CB_DeleteComBuf( pComBuf );
	cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ReturnOrigTrrbl()
**---------------------------------------------------------------------------
*/
void	cm_ReturnOrigTrrbl( CM_ConnectionRecordType *pConnRecord, BOOL8 fOpenErr )
{
	/*
	** If there is no origination tribble to return, build a new one.
	*/
	if( pConnRecord->pTrrblOrig == NULL )
	{
		pConnRecord->pTrrblOrig = GS_NewTrrbl( CM_OriginateTrrblType );
		pConnRecord->pTrrblOrig->eRequest		= TREQ_ORIG_CLOSE_CONNECTION;
		pConnRecord->pTrrblOrig->xReturnQueue	= pConnRecord->xQidOrig;
		pConnRecord->pTrrblOrig->xUserHandle	= pConnRecord->xUserHandle;
	}
	/*
	** Fill in the status and other details before returning the tribble.
	*/
	if( pConnRecord->bGenStatus == CI_GRC_SUCCESS )
	{
		pConnRecord->pTrrblOrig->eStatus = NA_SUCCESS;
	}
	else
	{
		if( pConnRecord->eStatus == NA_SUCCESS )
		{
#if 0
			/* debug */printf("CM eStatus = FAILURE\n");
			/* debug */printf("ConnectionRecord = {\n");
			/* debug */printf(" iRecordId = %d \n",pConnRecord->iRecordId);
			/* debug */printf(" bGenStatus = %x \n",pConnRecord->bGenStatus);
			/* debug */printf(" iObjStatus = %x \n",pConnRecord->iObjStatus);
			/* debug */printf(" lMacId     = %08x \n",pConnRecord->lMacId);
			/* debug */printf(" eCauseClose= %d \n",pConnRecord->eCauseClose);
			/* debug */printf(" }\n");
			if( fOpenErr == TRUE )
			{
				/* debug */printf("fOpenErr = TRUE \n");
			}
			else
			{
				/* debug */printf("fOpenErr = FALSE \n");
			}
#endif
			pConnRecord->pTrrblOrig->eStatus = FAILURE;
		}
		else
		{
			pConnRecord->pTrrblOrig->eStatus = pConnRecord->eStatus;
		}
	}

	if( pConnRecord->eCauseClose == CM_CLOSE_APP_REQUEST )
	{
		pConnRecord->pTrrblOrig->eStatus = CM_CLASS1_DISABLE;
	}

	pConnRecord->pTrrblOrig->bGenStatus = pConnRecord->bGenStatus;
	pConnRecord->pTrrblOrig->iExtStatus = pConnRecord->iObjStatus;
	pConnRecord->pTrrblOrig->iRecordId	= pConnRecord->iRecordId;
	pConnRecord->pTrrblOrig->fOpenError = fOpenErr;

	if( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_3 )
	{
		pConnRecord->pTrrblOrig->eCauseClose 		= pConnRecord->eCauseClose;
		pConnRecord->pTrrblOrig->bClosePathSizeWord = pConnRecord->bClosePathSizeWord;
		pConnRecord->pTrrblOrig->bOpenPathSizeWord 	= pConnRecord->bOpenPathSizeWord;
		pConnRecord->pTrrblOrig->iTConnMaxSize 		= pConnRecord->iTConnMaxSize;
		pConnRecord->pTrrblOrig->bExtStatusSizeWord	= pConnRecord->bObjStatusSizeWord;
		pConnRecord->pTrrblOrig->iTransportId		= pConnRecord->iTxTransportId;
	}
	GS_ReturnTrrbl( pConnRecord->pTrrblOrig );
	pConnRecord->pTrrblOrig = NULL;
}

