/****************************************************************************
**
** File name
** ---------
**
** SY_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** The Assembly Object.
**
** Implements the messaging and real time portion of the assembly object.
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

#ifdef	SY_USE_SERVICE

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* Communications device public interfaces		   */
#include "mr.h" 		/* Message router component public interfaces	   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection manager public interfaces 		   */
#include "id.h" 		/* Identity Object public interfaces			   */
#include "um.h" 		/* UCMM interfaces (for rx packet pre-routing)	   */
#include "nv.h" 		/* Non-Volatile object public interfaces		   */
#include "sy.h" 		/* Assembly Object public interfaces			   */

#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif

#include "na.h" 		/* CIP application public interface 			   */

#ifdef CD_EN_OBJECTS
#include "en.h" 		/* Ethernet CD public interfaces				   */
#endif

#include "sy_obj.h" 	/* Assembly Object private interfaces			   */

/* #define	DEBUG_APP_UNUSE */

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType SY_xQid;
BOOL8			SY_fTxRun;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
BOOL8						sy_fRegIns = FALSE;
sy_DataType 				sy_s;
sy_InstanceType 			sy_Instance[ SY_MAX_INSTANCE ];
sy_InstanceType 			*sy_InstanceTable[ SY_QUANTITY_INSTANCE ];
sy_InstanceType 			sy_TxInstanceIdle;
sy_InstanceType 			sy_RxInstanceIdle;
sy_MemAidFuncType			sy_MemAidFunc[ SY_MAX_INSTANCE << 1 ];
sy_AppIfRecordType			sy_AppIfRecord[ SY_MAX_INSTANCE << 1 ];
sy_MemberType				sy_MembereBuff[ SY_TOTAL_MEMBERS ];
sy_ConnRecordType			syConnectionList[ SY_MAX_CONNECTIONS ];
sy_NvSaveParamType			sy_NvBuffer;
NA_C1RegCodeDefType 		sy_ErrorCodeTbl[ SY_MAX_REG_ERROR_CODE ];
#ifdef CD_SM_OBJECTS
UINT16						sy_SchTxListSize[ SY_MAX_INT_COUNT_MOD ];
#endif
UINT16						sy_buf[ 500 >> 1 ];

const	sy_RunIdleDisDevRecsType	sy_RunIdleDisDevRecs[] =
{
	{ SY_RIB_ALL,  0x0001, 0x000c, 0x0025, 0x01, 0x02 },
	{ SY_RIB_NULL, 0x0000, 0x0000, 0x0000, 0x00, 0x00 }
};

const	GS_TaskSeedType 	sy_TaskSeed[] =
{
	{ CIP_TID_SY,	(GS_TaskFuncType)SY_ObjectTask, CIP_PRI_SY, CIP_STK_SY, "CIP_SY_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};

const	GS_EventSeedType	sy_EventSeed[] =
{
	{ CIP_EID_SY_QUEUE, "CIP_SY_QUEUE_Event"	},
	{ GS_EID_NULL,	""	}
};
const	GS_SemaphoreSeedType	sy_SemaphoreSeed[] =
{
	{ CIP_SID_SY_BUFFER, "CIP_SY_BUFFER_Sem"	},
	{ GS_SID_NULL,	""	}
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** sy_MallocInstance()
**---------------------------------------------------------------------------
*/
sy_InstanceType *sy_MallocInstance( void )
{
	sy_InstanceType *pInstance;

	if( ( pInstance = sy_s.psFreeInstance ) == NULL )
	{
		return( NULL );
	}
	sy_s.psFreeInstance = pInstance->pNext;
	UC_SetMemDWords( (UINT32 *)pInstance, 0, sizeof( sy_InstanceType ) >> 2 );
	return( pInstance );
}

#ifdef CD_SM_OBJECTS
/*---------------------------------------------------------------------------
** sy_AddSchTxListSize()
**---------------------------------------------------------------------------
*/
BOOL8	sy_AddSchTxListSize( UINT16 iTxRate, UINT16 iTxStartNut, UINT16 iDataSize )
{
	UINT16	iBaseDataSize;
	UINT16	i;

	if( ( iTxRate > ( SY_MAX_INT_COUNT_MOD ) ) || ( iTxRate == 0 ) || ( iTxStartNut > ( SY_MAX_INT_COUNT_MOD - 1 ) ) )
	{
		return( FALSE );
	}
	iBaseDataSize = iDataSize + CD_MAC_HEADER_SIZE;
	for( i = iTxStartNut ; i < SY_MAX_INT_COUNT_MOD ; i+= iTxRate )
	{
		if( ( sy_SchTxListSize[ i ] + iBaseDataSize ) > CD_MAX_SCHEDULED_BAND_SIZE )
		{
			return( FALSE );
		}
	}
	for( i = iTxStartNut ; i < SY_MAX_INT_COUNT_MOD ; i+= iTxRate )
	{
		sy_SchTxListSize[ i ] += iBaseDataSize;
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** sy_DelSchTxListSize()
**---------------------------------------------------------------------------
*/
void	sy_DelSchTxListSize( UINT16 iTxRate, UINT16 iTxStartNut, UINT16 iDataSize )
{
	UINT16	iBaseDataSize;
	UINT16	i;

	iBaseDataSize = iDataSize + CD_MAC_HEADER_SIZE;
	for( i = iTxStartNut ; i < SY_MAX_INT_COUNT_MOD ; i+= iTxRate )
	{
		if( sy_SchTxListSize[ i ] < iBaseDataSize )
		{
			sy_SchTxListSize[ i ] = 0;
		}
		else
		{
			sy_SchTxListSize[ i ] -= iBaseDataSize;
		}
	}
}
#endif

/*---------------------------------------------------------------------------
** sy_FindUniCode()
**---------------------------------------------------------------------------
*/
BOOL8	sy_FindUniCode( UINT16 iUniCode )
{
	sy_AppIfRecordType	*pRec;

	pRec = sy_s.pActiveAppIfRecord;
	while( 1 )
	{
		if( ( pRec = pRec->pNext ) == sy_s.pActiveAppIfRecord )
		{
			return( FALSE );
		}
		else
		{
			if( pRec->iUniCode == iUniCode )
			{
				return( TRUE );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_SelectUniCode()
**---------------------------------------------------------------------------
*/
UINT16	sy_SelectUniCode( void )
{
	UINT16	iUniCode;

	/*
	** Pick a unique local unique code for this connection.
	*/
	if( sy_s.fUniCodeWrapped )
	{
		/*
		** We're reusing IDs. Scan the active connection list until we find
		** an unused one. Skip over unique code 0, which is used as a flag.
		*/
		while( sy_FindUniCode( sy_s.iUniCode ) )
		{
			sy_s.iUniCode += ( sy_s.iUniCode == 0xFFFF ) ? 2 : 1;
		}
	}
	iUniCode = sy_s.iUniCode;
	/*
	** Bump the unique code to prepare for the next time,
	** checking for and noting if we wrap.
	*/
	if( sy_s.iUniCode == 0xFFFF )
	{
		sy_s.iUniCode = 1;
		sy_s.fUniCodeWrapped = TRUE;
	}
	else
	{
		sy_s.iUniCode++;
	}
	/*
	** Return the selected unique code.
	*/
	return( iUniCode );
}

/*---------------------------------------------------------------------------
** sy_AllocateAppIfRecord()
**---------------------------------------------------------------------------
*/
sy_AppIfRecordType	*sy_AllocateAppIfRecord( UINT16 iNumberMember, UINT16 iHeaderSize, UINT16 iRefreshWord )
{
	sy_AppIfRecordType	*pRec;
	sy_MemAidFuncType	*pMemAidFunc;

	pMemAidFunc = NULL;
	if( iNumberMember )
	{
		if( ( pMemAidFunc = sy_s.pFreeMemAidFunc ) == NULL )
		{
			return( NULL );
		}
		sy_s.pFreeMemAidFunc = pMemAidFunc->pNext;
		pMemAidFunc->iCount = 0;
	}
	if( ( pRec = sy_s.pFreeAppIfRecord ) == NULL )
	{
		if( pMemAidFunc != NULL )
		{
			pMemAidFunc->pNext = sy_s.pFreeMemAidFunc;
			sy_s.pFreeMemAidFunc = pMemAidFunc;
		}
		return( NULL );
	}
	sy_s.pFreeAppIfRecord = pRec->pNext;
	pRec->bLink 		= SY_FORWARD_OPEN;
	pRec->fOpen			= FALSE;
	pRec->fRefreshComp	= FALSE;
	pRec->iUniCode		= sy_SelectUniCode();
	pRec->iHeaderSize	= iHeaderSize;
	pRec->iRefreshWord	= iRefreshWord;
	pRec->pMemAidFunc	= pMemAidFunc;
	LQ_PutDoubleLinkQueue( sy_s.pActiveAppIfRecord, pRec );
	return( pRec );
}

/*---------------------------------------------------------------------------
** sy_DeallocateAppIfRecord()
**---------------------------------------------------------------------------
*/
void	sy_DeallocateAppIfRecord( sy_AppIfRecordType *pRec )
{
	if( pRec->pMemAidFunc != NULL )
	{
		pRec->pMemAidFunc->pNext = sy_s.pFreeMemAidFunc;
		sy_s.pFreeMemAidFunc = pRec->pMemAidFunc;
	}
	LQ_RemoveDoubleLinkQueue( pRec );
	pRec->pNext = sy_s.pFreeAppIfRecord;
	sy_s.pFreeAppIfRecord	= pRec;
	pRec->fOpen			 	= FALSE;
	pRec->fRefreshComp		= FALSE;
	pRec->bLink 			= SY_LINK_IDLE;
}

/*---------------------------------------------------------------------------
** sy_CheckUseRunIdle()
**---------------------------------------------------------------------------
*/
BOOL8	sy_CheckUseRunIdle( CI_KeyType *psKey )
{
	UINT16	i;

	for( i = 0 ; sy_RunIdleDisDevRecs[ i ].iCheckBit != SY_RIB_NULL ; i++ )
	{
		if( sy_RunIdleDisDevRecs[ i ].iCheckBit & SY_RIB_VENDOR )
		{
			if( sy_RunIdleDisDevRecs[ i ].iVendorId != psKey->iVendorId )
			{
				continue;
			}
		}
		if( sy_RunIdleDisDevRecs[ i ].iCheckBit & SY_RIB_TYPE )
		{
			if( sy_RunIdleDisDevRecs[ i ].iProductType != psKey->iProductType )
			{
				continue;
			}
		}
		if( sy_RunIdleDisDevRecs[ i ].iCheckBit & SY_RIB_CODE )
		{
			if( sy_RunIdleDisDevRecs[ i ].iProductCode != psKey->iProductCode )
			{
				continue;
			}
		}
		if( sy_RunIdleDisDevRecs[ i ].iCheckBit & SY_RIB_MAJOR )
		{
			if( sy_RunIdleDisDevRecs[ i ].bMajorRevision != psKey->bMajorRevision )
			{
				continue;
			}
		}
		if( sy_RunIdleDisDevRecs[ i ].iCheckBit & SY_RIB_MINOR )
		{
			if( sy_RunIdleDisDevRecs[ i ].bMinorRevision != psKey->bMinorRevision )
			{
				continue;
			}
		}
		return( FALSE );
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** sy_AllocateInstance()
**---------------------------------------------------------------------------
*/
sy_InstanceType *sy_AllocateInstance( UINT16 *pInsNum )
{
	sy_InstanceType 	*pInstance;
	UINT16	i;

	for( i = 0 ; i < SY_QUANTITY_INSTANCE ; i++ )
	{
		if( sy_InstanceTable[ i ] == NULL )
		{
			if( i < SY_USER_INSTANCE_SIZE_0 )
			{
				*pInsNum = i + SY_USER_INSTANCE_START_0;
			}
			else
			{
				*pInsNum = i - SY_USER_INSTANCE_START_0 + SY_USER_INSTANCE_START_1;
			}
			if( ( pInstance = sy_MallocInstance() ) != NULL )
			{
				return( pInstance );
			}
		}
	}
	return( NULL );
}

/*---------------------------------------------------------------------------
** sy_FreeMember()
**---------------------------------------------------------------------------
*/
void	sy_FreeMember( sy_InstanceType *pInstance )
{
	UINT16			i;

	for( i = 0 ; i < pInstance->iNumberMember ; i++ )
	{
		pInstance->pMember[ i ]->pNext = sy_s.pFreeMemberRecs;
		sy_s.pFreeMemberRecs = pInstance->pMember[ i ];
	}
	pInstance->iNumberMember = 0;
}

/*---------------------------------------------------------------------------
** sy_AllocateMember()
**---------------------------------------------------------------------------
*/
sy_MemberType	*sy_AllocateMember( void )
{
	sy_MemberType	*pRec;

	if( ( pRec = sy_s.pFreeMemberRecs ) == NULL )
	{
		return( NULL );
	}
	sy_s.pFreeMemberRecs = pRec->pNext;
	return( pRec );
}

/*---------------------------------------------------------------------------
** sy_FindRecordID()
**---------------------------------------------------------------------------
*/
sy_ConnRecordType	*sy_FindRecordID( UINT16 iRecordID )
{
	sy_ConnRecordType	*pConnect;

	pConnect = sy_s.psActiveConnRecs;
	while( 1 )
	{
		if( ( pConnect = pConnect->pNext ) == sy_s.psActiveConnRecs )
		{
			return( NULL );
		}
		else
		{
			if( pConnect->iRecordID == iRecordID )
			{
				return( pConnect );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_FindConnectTxTransport()
**---------------------------------------------------------------------------
*/
sy_ConnRecordType	*sy_FindConnectTxTransport( sy_InstanceType *pTxInstance, CM_ConnectionRecordType *psConnRec, UINT8 bTxHeaderFormat, BOOL8 *pfFined )
{
	sy_ConnRecordType	*pConnect;

	*pfFined = FALSE;
	pConnect = sy_s.psActiveConnRecs;
	while( 1 )
	{
		if( ( pConnect = pConnect->pNext ) == sy_s.psActiveConnRecs )
		{
			return( NULL );
		}
		else
		{
			if( pConnect->iConnParams == CM_CP_TYPE_MULTICAST )
			{
				if( ( pConnect->pTxInstance 	== pTxInstance )&&
					( pConnect->lTxRpi			== psConnRec->lTxRpi )&&
					( pConnect->bTimeoutMult	== psConnRec->bTimeoutMult )&&
					( pConnect->bTxHeaderFormat	== bTxHeaderFormat )&&
					( pConnect->pTxAppIfRecord->pBfInstance->bTransportClass == ( psConnRec->bClassTrigger & CM_TCT_CLASS_MASK ) ) )
				{
					if( pConnect->bLink == SY_FORWARD_OPEN )
					{
						*pfFined = TRUE;
					}
					else
					{
						return( pConnect );
					}
				}
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_FindConnectTxInstance()
**---------------------------------------------------------------------------
*/
BOOL8	sy_FindConnectTxInstance( sy_AppIfRecordType *pTxAppIfRecord )
{
	sy_ConnRecordType	*pConnect;

	pConnect = sy_s.psActiveConnRecs;
	while( 1 )
	{
		if( ( pConnect = pConnect->pNext ) == sy_s.psActiveConnRecs )
		{
			return( FALSE );
		}
		else
		{
			if( pConnect->pTxAppIfRecord == pTxAppIfRecord )
			{
				return( TRUE );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_FindConnectAllInstance()
**---------------------------------------------------------------------------
*/
sy_ConnRecordType	*sy_FindConnectAllInstance( sy_InstanceType *pInstance )
{
	sy_ConnRecordType	*pConnect;

	pConnect = sy_s.psActiveConnRecs;
	while( 1 )
	{
		if( ( pConnect = pConnect->pNext ) == sy_s.psActiveConnRecs )
		{
			return( NULL );
		}
		else
		{
			if( ( pConnect->pTxInstance == pInstance )||( pConnect->pRxInstance == pInstance ) )
			{
				return( pConnect );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_InsCloseDelete()
**---------------------------------------------------------------------------
*/
BOOL8	sy_InsCloseDelete( sy_InstanceType *pInstance )
{
	sy_ConnRecordType	*pConnect;
	UINT16				i;
	CD_C1CloseTrrblType *pSyCloseTrrbl;

	if( ( pConnect = sy_FindConnectAllInstance( pInstance ) ) == NULL )
	{
		sy_FreeMember( pInstance );

		sy_InstanceTable[ sy_GetInstanceTableNo( pInstance->iInstanceNumber ) ] = NULL;
		LQ_RemoveDoubleLinkQueue( pInstance );
		pInstance->pNext	 = sy_s.psFreeInstance;
		sy_s.psFreeInstance  = pInstance;

		sy_s.iNumInstance--;
		sy_s.iMaxInstance = 0;
		for( i = 1 ; i <= SY_QUANTITY_INSTANCE ; i++ )
		{
			if( sy_InstanceTable[ SY_QUANTITY_INSTANCE - i ] != NULL )
			{
				sy_s.iMaxInstance = sy_InstanceTable[ SY_QUANTITY_INSTANCE - i ]->iInstanceNumber;
				break;
			}
		}
		return( TRUE );

	}
	else
	{
		pInstance->iState |= SY_ISTATE_DELETE_WAIT;

		pSyCloseTrrbl = GS_NewTrrbl( CD_C1CloseTrrblType );
		pSyCloseTrrbl->eRequest = TREQ_C1_CONNECT_CLOSE;
		pSyCloseTrrbl->iId		= pConnect->iRecordID;
		GS_PutMsgQueue( CM_xQid, pSyCloseTrrbl );
		return( FALSE );
	}
}

/*---------------------------------------------------------------------------
** sy_CreateSet()
**---------------------------------------------------------------------------
*/
UINT16	sy_CreateSet( sy_InstanceType *pInstance, UINT16 iInsNum, UINT16 iReqSize, UINT8 *pDat )
{
	UINT16			iNumberMember;
	UINT32			lTotalBitCount;
	UINT16			i;
	UINT8			bGrc;
	UINT8			bPathSizeWord;
	sy_MemberType	*pMember;

	pInstance->iState			= 0;
	pInstance->iNumberMember	= 0;
	pInstance->iInstanceNumber	= iInsNum;

	if( ( iNumberMember = UC_iTOiLe( *(UINT16 *)pDat ) ) > SY_MAX_MEMBERS )
	{
		return( CI_GRC_BAD_DATA );
	}
	pDat		+= 2;
	iReqSize	-= 2;

	lTotalBitCount = 0;
	for( i = 0 ; i < iNumberMember ; i++ )
	{
		if( iReqSize < ( sizeof( UINT16 ) << 1 ) )
		{
			sy_FreeMember( pInstance );
			return( CI_GRC_CONFIG_TOO_SMALL );
		}
		if( ( pInstance->pMember[ i ] = sy_AllocateMember() ) == NULL )
		{
			sy_FreeMember( pInstance );
			return( CI_GRC_NO_RESOURCE );
		}
		pInstance->iNumberMember++;
		pMember = pInstance->pMember[ i ];
		pMember->iDataSizeBit = UC_iTOiLe( *(UINT16 *)pDat );
		pDat		+= 2;
		iReqSize	-= 2;
		lTotalBitCount += (UINT32)pMember->iDataSizeBit;

		pMember->iPathSizeByte = UC_iTOiLe( *(UINT16 *)pDat );
		pDat		+= 2;
		iReqSize	-= 2;
		if( iReqSize < pMember->iPathSizeByte )
		{
			sy_FreeMember( pInstance );
			return( CI_GRC_CONFIG_TOO_SMALL );
		}
		if( pMember->iPathSizeByte > SY_MAX_MEMBER_PATH_SIZE )
		{
			sy_FreeMember( pInstance );
			return( CI_GRC_BAD_DATA );
		}
		bPathSizeWord = ( UINT8 )( pMember->iPathSizeByte >> 1 );
		pMember->aPath[ 0 ] = *pDat;
		pMember->aPath[ 1 ] = 0;
		if( !CI_ParseLogicalSeg( &pDat, &bPathSizeWord, CI_LOGICAL_SEG_CLASS, (UINT16 *)&pMember->aPath[ 2 ], &bGrc ) )
		{
			sy_FreeMember( pInstance );
			return( CI_GRC_BAD_PATH_SIZE );
		}
		if( bGrc != CI_GRC_SUCCESS )
		{
			sy_FreeMember( pInstance );
			return( ( UINT16 )bGrc );
		}
		pMember->aPath[ 4 ] = *pDat;
		pMember->aPath[ 5 ] = 0;
		if( !CI_ParseLogicalSeg( &pDat, &bPathSizeWord, CI_LOGICAL_SEG_INSTANCE, (UINT16 *)&pMember->aPath[ 6 ], &bGrc ) )
		{
			sy_FreeMember( pInstance );
			return( CI_GRC_BAD_PATH_SIZE );
		}
		if( bGrc != CI_GRC_SUCCESS )
		{
			sy_FreeMember( pInstance );
			return( ( UINT16 )bGrc );
		}
		if( bPathSizeWord != 0 )
		{
			sy_FreeMember( pInstance );
			return( CI_GRC_BAD_PATH );
		}
		iReqSize -= pMember->iPathSizeByte;
		if( pMember->iPathSizeByte & 0x0001 )
		{
			pDat++;
			iReqSize--;
		}
	}
	if( ( pInstance->iSizeByte = ( UINT16 )( ( lTotalBitCount + 7 ) / 8 ) ) > CD_MAX_SCHEDULED_DATA_SIZE )
	{
		sy_FreeMember( pInstance );
		return( CI_GRC_BAD_DATA );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** sy_SetMemberList()
**---------------------------------------------------------------------------
*/
UINT16	sy_SetMemberList( sy_InstanceType *pInstance, UINT16 iReqSize, UINT8 *pDat )
{
	UINT32			lTotalBitCount;
	UINT16			iMemberCount = 0;
	UINT8			bGrc;
	UINT8			bPathSizeWord;
	sy_MemberType	*pMember;
	sy_InstanceType sBackupInstance;

	/* Backup Instance parameter */
	sBackupInstance = *pInstance;

	pInstance->iState			= 0;
	pInstance->iNumberMember	= 0;
	lTotalBitCount = 0;

	while( iReqSize > 0 )
	{
		if( iMemberCount > ( SY_MAX_MEMBERS - 1 ) )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_CONFIG_TOO_BIG );
		}
		if( iReqSize < ( sizeof( UINT16 ) << 1 ) )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_CONFIG_TOO_SMALL );
		}
		if( ( pInstance->pMember[ iMemberCount ] = sy_AllocateMember() ) == NULL )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_NO_RESOURCE );
		}
		pInstance->iNumberMember++;
		pMember = pInstance->pMember[ iMemberCount ];
		pMember->iDataSizeBit = UC_iTOiLe( *(UINT16 *)pDat );
		pDat		+= 2;
		iReqSize	-= 2;
		lTotalBitCount += (UINT32)pMember->iDataSizeBit;

		pMember->iPathSizeByte = UC_iTOiLe( *(UINT16 *)pDat );
		pDat		+= 2;
		iReqSize	-= 2;
		if( iReqSize < pMember->iPathSizeByte )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_CONFIG_TOO_SMALL );
		}
		if( pMember->iPathSizeByte > SY_MAX_MEMBER_PATH_SIZE )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_BAD_DATA );
		}
		bPathSizeWord = ( UINT8 )( pMember->iPathSizeByte >> 1 );
		pMember->aPath[ 0 ] = *pDat;
		pMember->aPath[ 1 ] = 0;
		if( !CI_ParseLogicalSeg( &pDat, &bPathSizeWord, CI_LOGICAL_SEG_CLASS, (UINT16 *)&pMember->aPath[ 2 ], &bGrc ) )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_BAD_PATH_SIZE );
		}
		if( bGrc != CI_GRC_SUCCESS )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( ( UINT16 )bGrc );
		}
		pMember->aPath[ 4 ] = *pDat;
		pMember->aPath[ 5 ] = 0;
		if( !CI_ParseLogicalSeg( &pDat, &bPathSizeWord, CI_LOGICAL_SEG_INSTANCE, (UINT16 *)&pMember->aPath[ 6 ], &bGrc ) )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_BAD_PATH_SIZE );
		}
		if( bGrc != CI_GRC_SUCCESS )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( ( UINT16 )bGrc );
		}
		if( bPathSizeWord != 0 )
		{
			sy_FreeMember( pInstance );
			*pInstance = sBackupInstance;
			return( CI_GRC_BAD_PATH );
		}
		iReqSize -= pMember->iPathSizeByte;
		if( pMember->iPathSizeByte & 0x0001 )
		{
			pDat++;
			iReqSize--;
		}
		iMemberCount++;
	}
	if( ( pInstance->iSizeByte = ( UINT16 )( ( lTotalBitCount + 7 ) / 8 ) ) > CD_MAX_SCHEDULED_DATA_SIZE )
	{
		sy_FreeMember( pInstance );
		*pInstance = sBackupInstance;
		return( CI_GRC_BAD_DATA );
	}
	sy_FreeMember( &sBackupInstance );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** sy_CreateAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	sy_CreateAllInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CI_IoiType			*pIOI;
	UINT16				iReqSize;
	UINT8				*pDat;
	sy_InstanceType 	*pInstance;
	UINT16				iInstance;
	UINT16				iGrc;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );

	if( sy_s.eNvState != SY_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !NA_DvConfigCheckWait( 0 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
	if( ( pInstance = sy_AllocateInstance( &iInstance ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	if( iReqSize != 0 )
	{
		if( ( iGrc = sy_CreateSet( pInstance, iInstance, iReqSize, pDat ) ) != CI_GRC_SUCCESS )
		{
			pInstance->pNext	 = sy_s.psFreeInstance;
			sy_s.psFreeInstance  = pInstance;
			CB_ClearComBuf( pComBuf );
			return( iGrc );
		}
	}
	else
	{
		pInstance->iInstanceNumber	= iInstance;
	}
	/*
	** Hook the new connection record in at the head of the linked list.
	*/
	LQ_PutDoubleLinkQueue( sy_s.psActiveInstance, pInstance );
	sy_InstanceTable[ sy_GetInstanceTableNo( iInstance ) ] = pInstance;

	if( !sy_s.iNumInstance )
	{
		NA_NvParamExistIndiNonWait( NV_PARAM_ID_SY, TRUE );
	}
	sy_s.iNumInstance++;
	if( sy_s.iMaxInstance < iInstance )
	{
		sy_s.iMaxInstance = iInstance;
	}
	CB_ClearComBuf( pComBuf );
	CB_PreSetComBufWord( pComBuf, UC_iTOiLe( iInstance ) );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** sy_DeleteAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	sy_DeleteAllInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CI_IoiType			*pIOI;
	sy_InstanceType 	*pInstance;
	sy_ReqSaveType		*pReqSave;

	/*
	** Pull out the items of interest from the tribble and combuf.
	*/
	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( sy_s.eNvState != SY_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( sy_s.xDelInsReqSave.psTrrbl != NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !NA_DvConfigCheckWait( 0 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
	while( 1 )
	{
		pInstance = sy_s.psActiveInstance->pNext;
		if( pInstance == sy_s.psActiveInstance )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_SUCCESS );
		}
		if( !sy_InsCloseDelete( pInstance ) )
		{
			pReqSave = &sy_s.xDelInsReqSave;
			pReqSave->psTrrbl	= psTrrbl;
			pReqSave->pComBuf	= pComBuf;
			sy_s.fDelInsAll 	= TRUE;
			return( CI_GRC_STILL_PROCESSING );
		}
	}
}

/*---------------------------------------------------------------------------
** sy_GetAttributeAllClass()
**---------------------------------------------------------------------------
*/
UINT16	sy_GetAttributeAllClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CB_ComBufType		*pComBufNew;
	CI_IoiType			*pIOI;
	sy_LeClassAttrType	*pLeClassAttr;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( sy_s.eNvState >= SY_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( sy_LeClassAttrType ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, sizeof( sy_LeClassAttrType ) );
	pLeClassAttr = (sy_LeClassAttrType *)CB_GetDataPtrComBuf( pComBufNew );
	pLeClassAttr->iLeRevision		= UC_iTOiLe( SY_REVISION );
	pLeClassAttr->lLeMaxInstance	= UC_iTOiLe( sy_s.iMaxInstance );
	pLeClassAttr->lLeNumInstance	= UC_iTOiLe( sy_s.iNumInstance );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** sy_GetAttributeSingleClass()
**---------------------------------------------------------------------------
*/
UINT16	sy_GetAttributeSingleClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CB_ComBufType		*pComBufNew;
	UINT16				iAttribute;
	UINT16				iGrc;
	CI_IoiType			*pIOI;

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
	if( sy_s.eNvState >= SY_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	switch( iAttribute )
	{
		case SY_CA_REVISION:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( SY_REVISION ) );
			return( CI_GRC_SUCCESS );

		case SY_CA_MAX_INSTANCE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( sy_s.iMaxInstance ) );
			return( CI_GRC_SUCCESS );

		case SY_CA_NUM_INSTANCE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( sy_s.iNumInstance ) );
			return( CI_GRC_SUCCESS );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** sy_ProcessSave()
**---------------------------------------------------------------------------
*/
UINT16	sy_ProcessSave( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	UINT16			iStatus;
	sy_ReqSaveType	*pReqSave;
	CI_IoiType		*pIOI;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( sy_s.eNvState != SY_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( sy_s.xDelInsReqSave.psTrrbl != NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ID_CheckResetState() )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
	if( ( iStatus = sy_SaveToNV( NULL ) ) == CI_GRC_STILL_PROCESSING )
	{
		pReqSave = &sy_s.xNvReqSave;
		pReqSave->psTrrbl	= psTrrbl;
		pReqSave->pComBuf	= pComBuf;
	}
	else
	{
		CB_ClearComBuf( pComBuf );
	}
	return( iStatus );
}

/*---------------------------------------------------------------------------
** sy_GetAttributeSingleIns()
**---------------------------------------------------------------------------
*/
UINT16	sy_GetAttributeSingleIns( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	UINT16						iAttribute;
	UINT16						iGrc;
	CI_IoiType					*pIOI;
	sy_InstanceType 			*pInstance;
	UINT32						lBuffSize;
	UINT16						i;
	sy_MemberType				*pMember;
	UINT8						*pb;
	ME_DataAccessRequestType	sMeDataAccess;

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
	if( sy_s.eNvState >= SY_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !sy_CheckInstanceNo( iInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = sy_GetInstanceData( iInstance );
	if( pInstance == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	switch( iAttribute )
	{
		case SY_IA_NUM_MEM_LIST:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( pInstance->iNumberMember ) );
			return( CI_GRC_SUCCESS );

		case SY_IA_MEM_LIST:
			lBuffSize = 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				lBuffSize += sizeof( UINT16 );
				lBuffSize += sizeof( UINT16 );
				lBuffSize += ( UINT32 )pMember->iPathSizeByte;
				if( pMember->iPathSizeByte & 0x0001 )
				{
					lBuffSize++;
				}
			}
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + lBuffSize ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_ExpandComBuf( pComBufNew, ( UINT16 )lBuffSize );
			pb = (UINT8 *)CB_GetDataPtrComBuf( pComBufNew );
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				*(UINT16 *)pb = UC_iTOiLe( pMember->iDataSizeBit );
				pb += 2;
				*(UINT16 *)pb = UC_iTOiLe( pMember->iPathSizeByte );
				pb += 2;
				*pb++ = pMember->aPath[ 0 ];
				if( ( pMember->aPath[ 0 ] & CI_LOGICAL_SEG_FORMAT_MASK ) == CI_LOGICAL_SEG_8_BIT )
				{
					*pb++ = ( UINT8 )( *( (UINT16 *)&pMember->aPath[ 2 ] ) );
				}
				else
				{
					*pb++ = 0;
					*( (UINT16 *)pb ) = UC_iTOiLe( *( (UINT16 *)&pMember->aPath[ 2 ] ) );
					pb += 2;
				}
				*pb++ = pMember->aPath[ 4 ];
				if( ( pMember->aPath[ 4 ] & CI_LOGICAL_SEG_FORMAT_MASK ) == CI_LOGICAL_SEG_8_BIT )
				{
					*pb++ = ( UINT8 )( *( (UINT16 *)&pMember->aPath[ 6 ] ) );
				}
				else
				{
					*pb++ = 0;
					*( (UINT16 *)pb ) = UC_iTOiLe( *( (UINT16 *)&pMember->aPath[ 6 ] ) );
					pb += 2;
				}
				if( pMember->iPathSizeByte & 0x0001 )
				{
					*pb = 0x00;
					pb++;
				}
			}
			return( CI_GRC_SUCCESS );

		case SY_IA_DATA:
			lBuffSize = 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
			}
			if( ( lBuffSize = ( lBuffSize + 7 ) >> 3 ) > ( CD_MAX_UNSCHEDULED_DATA_SIZE - sizeof( CI_GoodReplyHeaderType ) ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_RESPONSE_TOO_LARGE );
			}
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + lBuffSize ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_ExpandComBuf( pComBufNew, ( UINT16 )lBuffSize );
			UC_SetMem( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ), 0, ( UINT16 )lBuffSize );
			lBuffSize = 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				sMeDataAccess.iClass		= *( (UINT16 *)&pMember->aPath[ 2 ] );
				sMeDataAccess.iInstance 	= *( (UINT16 *)&pMember->aPath[ 6 ] );
				sMeDataAccess.fGet			= TRUE;
				if( i == ( pInstance->iNumberMember - 1 ) )
				{
					sMeDataAccess.fLastMember = TRUE;
				}
				else
				{
					sMeDataAccess.fLastMember = FALSE;
				}
				sMeDataAccess.iOffsetOfTrg	= 0;
				sMeDataAccess.iOffsetOfBuf	= ( UINT16 )lBuffSize;
				sMeDataAccess.iDataSize 	= pMember->iDataSizeBit;
				sMeDataAccess.pbBuffer		= (UINT8 *)CB_GetDataPtrComBuf( pComBufNew );
				if( NA_MeDataAccessWait( &sMeDataAccess ) != NA_SUCCESS )
				{
					CB_ClearComBuf( pComBufNew );
					return( CI_GRC_DEV_IN_WRONG_STATE );
				}
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
			}
			return( CI_GRC_SUCCESS );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** sy_SetAttributeSingleIns()
**---------------------------------------------------------------------------
*/
UINT16	sy_SetAttributeSingleIns( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType				*pComBuf;
	UINT16						iAttribute;
	UINT16						iGrc;
	CI_IoiType					*pIOI;
	sy_InstanceType 			*pInstance;
	UINT32						lBuffSize;
	UINT16						i;
	sy_MemberType				*pMember;
	ME_DataAccessRequestType	sMeDataAccess;
	UINT8*						pMemberListData;
	UINT16						iMemberListSize;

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
	if( sy_s.eNvState >= SY_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !sy_CheckInstanceNo( iInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = sy_GetInstanceData( iInstance );
	if( pInstance == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	switch( iAttribute )
	{
		case SY_IA_DATA:
			lBuffSize = 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
			}
			lBuffSize = ( lBuffSize + 7 ) >> 3;
			if( ( UINT32 )CB_GetDataSizeComBuf( pComBuf ) < lBuffSize )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			if( ( UINT32 )CB_GetDataSizeComBuf( pComBuf ) > lBuffSize )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
			lBuffSize = 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				sMeDataAccess.iClass		= *( (UINT16 *)&pMember->aPath[ 2 ] );
				sMeDataAccess.iInstance 	= *( (UINT16 *)&pMember->aPath[ 6 ] );
				sMeDataAccess.fGet			= FALSE;
				if( i == ( pInstance->iNumberMember - 1 ) )
				{
					sMeDataAccess.fLastMember = TRUE;
				}
				else
				{
					sMeDataAccess.fLastMember = FALSE;
				}
				sMeDataAccess.iOffsetOfTrg	= 0;
				sMeDataAccess.iOffsetOfBuf	= ( UINT16 )lBuffSize;
				sMeDataAccess.iDataSize 	= pMember->iDataSizeBit;
				sMeDataAccess.pbBuffer		= (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
				if( NA_MeDataAccessWait( &sMeDataAccess ) != NA_SUCCESS )
				{
					CB_ClearComBuf( pComBuf );
					return( CI_GRC_DEV_IN_WRONG_STATE );
				}
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
			}
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_SUCCESS );

		case SY_IA_MEM_LIST:
			pMemberListData = CB_GetDataPtrComBuf( pComBuf );
			iMemberListSize = CB_GetDataSizeComBuf( pComBuf );
			if( iMemberListSize != 0 )
			{
				iGrc = sy_SetMemberList( pInstance, iMemberListSize, pMemberListData );
			}
			else
			{
				iGrc = CI_GRC_CONFIG_TOO_SMALL;
			}
			CB_ClearComBuf( pComBuf );
			return( iGrc );

		case SY_IA_NUM_MEM_LIST:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_ATTR_NOT_SETTABLE );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** sy_GetAttributeFragmentIns()
**---------------------------------------------------------------------------
*/
UINT16	sy_GetAttributeFragmentIns( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	UINT16						iAttribute;
	UINT16						iGrc;
	CI_IoiType					*pIOI;
	sy_InstanceType 			*pInstance;
	UINT32						lBuffSize;
	UINT32						lOffsetBit;
	UINT16						iDataSizeBit;
	UINT16						i;
	sy_MemberType				*pMember;
	UINT16						iReqSize;
	sy_FragmentReqType			sFragmentReq;
	ME_DataAccessRequestType	sMeDataAccess;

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
	if( sy_s.eNvState >= SY_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( sy_FragmentReqType ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( sy_FragmentReqType ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	sFragmentReq = *(sy_FragmentReqType *)CB_GetDataPtrComBuf( pComBuf );
	UC_iTOiLeSET( sFragmentReq.iDataSizeBit );
	UC_iTOiLeSET( sFragmentReq.iOffsetSizeBit );

	if( !sy_CheckInstanceNo( iInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = sy_GetInstanceData( iInstance );
	if( pInstance == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	switch( iAttribute )
	{
		case SY_IA_DATA:
			if( ( ( sFragmentReq.iDataSizeBit + 7 ) >> 3 ) > ( CD_MAX_UNSCHEDULED_DATA_SIZE - sizeof( CI_GoodReplyHeaderType ) ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_RESPONSE_TOO_LARGE );
			}
			lBuffSize = 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
			}
			if( ( UINT32 )sFragmentReq.iOffsetSizeBit >= lBuffSize )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_DATA );
			}
			if( ( ( UINT32 )sFragmentReq.iOffsetSizeBit + ( UINT32 )sFragmentReq.iDataSizeBit ) > lBuffSize )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_DATA );
			}
			lBuffSize = ( UINT32 )( ( sFragmentReq.iDataSizeBit + 7 ) >> 3 );
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + lBuffSize ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_ExpandComBuf( pComBufNew, ( UINT16 )lBuffSize );
			UC_SetMem( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ), 0, ( UINT16 )lBuffSize );
			lBuffSize	= 0;
			lOffsetBit	= 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				if( ( lBuffSize + ( UINT32 )pMember->iDataSizeBit ) > ( UINT32 )sFragmentReq.iOffsetSizeBit )
				{
					lOffsetBit = ( UINT32 )sFragmentReq.iOffsetSizeBit - lBuffSize;
					break;
				}
				else
				{
					lBuffSize += ( UINT32 )pMember->iDataSizeBit;
				}
			}
			lBuffSize = 0;
			for( ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				iDataSizeBit = ( ( lBuffSize + ( UINT32 )pMember->iDataSizeBit ) <= ( UINT32 )sFragmentReq.iDataSizeBit )
					? pMember->iDataSizeBit
					: ( UINT16 )( ( UINT32 )sFragmentReq.iDataSizeBit - lBuffSize );
				sMeDataAccess.iClass		= *( (UINT16 *)&pMember->aPath[ 2 ] );
				sMeDataAccess.iInstance 	= *( (UINT16 *)&pMember->aPath[ 6 ] );
				sMeDataAccess.fGet			= TRUE;
				if( i == ( pInstance->iNumberMember - 1 ) )
				{
					sMeDataAccess.fLastMember = TRUE;
				}
				else
				{
					sMeDataAccess.fLastMember = FALSE;
				}
				sMeDataAccess.iOffsetOfTrg	= ( UINT16 )lOffsetBit;
				sMeDataAccess.iOffsetOfBuf	= ( UINT16 )lBuffSize;
				sMeDataAccess.iDataSize 	= iDataSizeBit;
				sMeDataAccess.pbBuffer		= (UINT8 *)CB_GetDataPtrComBuf( pComBufNew );
				if( NA_MeDataAccessWait( &sMeDataAccess ) != NA_SUCCESS )
				{
					CB_ClearComBuf( pComBufNew );
					return( CI_GRC_DEV_IN_WRONG_STATE );
				}
				if( ( lBuffSize + ( UINT32 )pMember->iDataSizeBit ) >= ( UINT32 )sFragmentReq.iDataSizeBit )
				{
					break;
				}
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
				lOffsetBit = 0;
			}
			return( CI_GRC_SUCCESS );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** sy_SetAttributeFragmentIns()
**---------------------------------------------------------------------------
*/
UINT16	sy_SetAttributeFragmentIns( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType				*pComBuf;
	UINT16						iAttribute;
	UINT16						iGrc;
	CI_IoiType					*pIOI;
	sy_InstanceType 			*pInstance;
	UINT32						lBuffSize;
	UINT32						lOffsetBit;
	UINT16						iDataSizeBit;
	UINT16						i;
	sy_MemberType				*pMember;
	UINT16						iReqSize;
	sy_FragmentReqType			sFragmentReq;
	ME_DataAccessRequestType	sMeDataAccess;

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
	if( iReqSize < sizeof( sy_FragmentReqType ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	sFragmentReq = *(sy_FragmentReqType *)CB_GetDataPtrComBuf( pComBuf );
	UC_iTOiLeSET( sFragmentReq.iDataSizeBit );
	UC_iTOiLeSET( sFragmentReq.iOffsetSizeBit );
	CB_ShrinkComBuf( pComBuf, sizeof( sy_FragmentReqType ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < ( ( sFragmentReq.iDataSizeBit + 7 ) >> 3 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( ( sFragmentReq.iDataSizeBit + 7 ) >> 3 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( sy_s.eNvState >= SY_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !sy_CheckInstanceNo( iInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = sy_GetInstanceData( iInstance );
	if( pInstance == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	switch( iAttribute )
	{
		case SY_IA_DATA:
			lBuffSize = 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
			}
			if( ( UINT32 )sFragmentReq.iOffsetSizeBit >= lBuffSize )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_DATA );
			}
			if( ( ( UINT32 )sFragmentReq.iOffsetSizeBit + ( UINT32 )sFragmentReq.iDataSizeBit ) > lBuffSize )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_DATA );
			}
			lBuffSize	= 0;
			lOffsetBit	= 0;
			for( i = 0 ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				if( ( lBuffSize + ( UINT32 )pMember->iDataSizeBit ) > ( UINT32 )sFragmentReq.iOffsetSizeBit )
				{
					lOffsetBit = ( UINT32 )sFragmentReq.iOffsetSizeBit - lBuffSize;
					break;
				}
				else
				{
					lBuffSize += ( UINT32 )pMember->iDataSizeBit;
				}
			}
			lBuffSize = 0;
			for( ; i < pInstance->iNumberMember ; i++ )
			{
				pMember = pInstance->pMember[ i ];
				iDataSizeBit = ( ( lBuffSize + ( UINT32 )pMember->iDataSizeBit ) <= ( UINT32 )sFragmentReq.iDataSizeBit )
					? pMember->iDataSizeBit
					: ( UINT16 )( ( UINT32 )sFragmentReq.iDataSizeBit - lBuffSize );
				sMeDataAccess.iClass		= *( (UINT16 *)&pMember->aPath[ 2 ] );
				sMeDataAccess.iInstance 	= *( (UINT16 *)&pMember->aPath[ 6 ] );
				sMeDataAccess.fGet			= FALSE;
				if( i == ( pInstance->iNumberMember - 1 ) )
				{
					sMeDataAccess.fLastMember = TRUE;
				}
				else
				{
					sMeDataAccess.fLastMember = FALSE;
				}
				sMeDataAccess.iOffsetOfTrg	= ( UINT16 )lOffsetBit;
				sMeDataAccess.iOffsetOfBuf	= ( UINT16 )lBuffSize;
				sMeDataAccess.iDataSize 	= iDataSizeBit;
				sMeDataAccess.pbBuffer		= (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
				if( NA_MeDataAccessWait( &sMeDataAccess ) != NA_SUCCESS )
				{
					CB_ClearComBuf( pComBuf );
					return( CI_GRC_DEV_IN_WRONG_STATE );
				}
				if( ( lBuffSize + ( UINT32 )pMember->iDataSizeBit ) >= ( UINT32 )sFragmentReq.iDataSizeBit )
				{
					break;
				}
				lBuffSize += ( UINT32 )pMember->iDataSizeBit;
				lOffsetBit = 0;
			}
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_SUCCESS );

		case SY_IA_NUM_MEM_LIST:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_ATTR_NOT_SETTABLE );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** sy_CreateInstance()
**---------------------------------------------------------------------------
*/
UINT16	sy_CreateInstance( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType		*pComBuf;
	CI_IoiType			*pIOI;
	UINT16				iReqSize;
	UINT8				*pDat;
	sy_InstanceType 	*pInstance;
	UINT16				iGrc;
	UINT16				iTableNo;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );
	if( sy_s.eNvState != SY_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !NA_DvConfigCheckWait( 0 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
	if( !sy_CheckInstanceNo( iInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	iTableNo = sy_GetInstanceTableNo( iInstance );
	if( sy_InstanceTable[ iTableNo ] != NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_OBJ_ALREADY_EXISTS );
	}
	if( ( pInstance = sy_MallocInstance() ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	if( iReqSize != 0 )
	{
		if( ( iGrc = sy_CreateSet( pInstance, iInstance, iReqSize, pDat ) ) != CI_GRC_SUCCESS )
		{
			pInstance->pNext	 = sy_s.psFreeInstance;
			sy_s.psFreeInstance  = pInstance;
			CB_ClearComBuf( pComBuf );
			return( iGrc );
		}
	}
	else
	{
		pInstance->iInstanceNumber	= iInstance;
	}

	/*
	** Hook the new connection record in at the head of the linked list.
	*/
	LQ_PutDoubleLinkQueue( sy_s.psActiveInstance, pInstance );
	sy_InstanceTable[ iTableNo ] = pInstance;

	if( !sy_s.iNumInstance )
	{
		NA_NvParamExistIndiNonWait( NV_PARAM_ID_SY, TRUE );
	}
	sy_s.iNumInstance++;
	if( sy_s.iMaxInstance < iInstance )
	{
		sy_s.iMaxInstance = iInstance;
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** sy_DeleteInstance()
**---------------------------------------------------------------------------
*/
UINT16	sy_DeleteInstance( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType		*pComBuf;
	CI_IoiType			*pIOI;
	sy_InstanceType 	*pInstance;
	sy_ReqSaveType		*pReqSave;

	/*
	** Pull out the items of interest from the tribble and combuf.
	*/
	pComBuf 	= psTrrbl->pComBuf;
	pIOI		= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( sy_s.eNvState != SY_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( sy_s.xDelInsReqSave.psTrrbl != NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !NA_DvConfigCheckWait( 0 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
	if( !sy_CheckInstanceNo( iInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = sy_GetInstanceData( iInstance );
	if( pInstance == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	if( sy_InsCloseDelete( pInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
	else
	{
		pReqSave = &sy_s.xDelInsReqSave;
		pReqSave->psTrrbl	= psTrrbl;
		pReqSave->pComBuf	= pComBuf;
		sy_s.fDelInsAll 	= FALSE;
		return( CI_GRC_STILL_PROCESSING );
	}
}

/*---------------------------------------------------------------------------
** sy_AppErrCodeCheck()
**---------------------------------------------------------------------------
*/
UINT16	sy_AppErrCodeCheck( StatusType eStatus )
{
	UINT16	i;

	for( i = 0 ; i < sy_s.iNumErrorCode ; i++ )
	{
		if( sy_ErrorCodeTbl[ i ].lNaStatus == ( UINT32 )eStatus )
		{
			return( sy_ErrorCodeTbl[ i ].iCiCode );
		}
	}
	return( CM_ERC_APP_REQ_FAILS );
}

/*---------------------------------------------------------------------------
** sy_MemberOpen()
**---------------------------------------------------------------------------
*/
UINT16	sy_MemberOpen( sy_AppIfRecordType *pAppIfRecord, sy_InstanceType *pInstance, UINT16 iCCInstance, UINT16 bConnectFlag )
{
	UINT16				i;
	ME_OpenRequestType	OpenReq;
	sy_MemberType		*pMember;
	UINT16				iTranBufOffset;
	StatusType			eStatus;

	iTranBufOffset = 0;
	for( i = 0 ; i < pInstance->iNumberMember ; i++ )
	{
		pMember = pInstance->pMember[ i ];
		OpenReq.iClass			= *( (UINT16 *)&pMember->aPath[ 2 ] );
		OpenReq.iInstance		= *( (UINT16 *)&pMember->aPath[ 6 ] );
		OpenReq.lTid			= ( UINT32 )pAppIfRecord;
		OpenReq.Refresh.BIT.Id	= 0;
		if( ( i + 1 ) == pInstance->iNumberMember )
		{
			OpenReq.Refresh.BIT.EndFlag = 1;
		}
		else
		{
			OpenReq.Refresh.BIT.EndFlag = 0;
		}
		if( bConnectFlag & SY_CONNECT_CONSUMER_BIT )
		{
			OpenReq.fConsume		= TRUE;
		}
		else
		{
			OpenReq.fConsume		= FALSE;
		}
		if( !( bConnectFlag & CM_PS_ORIGINATOR ) )
		{
			OpenReq.fTarget 		= TRUE;
			OpenReq.iCCInstance 	= 0;
		}
		else
		{
			OpenReq.fTarget 		= FALSE;
			OpenReq.iCCInstance 	= iCCInstance;
		}
		OpenReq.iTranBufOffset	= iTranBufOffset;
		OpenReq.iSyncSize		= pMember->iDataSizeBit;
		OpenReq.iSYInstance 	= pInstance->iInstanceNumber;
		iTranBufOffset += pMember->iDataSizeBit;
#ifndef DEBUG_APP_UNUSE
		if( ( eStatus = NA_MeOpenWait( &OpenReq ) ) != NA_SUCCESS )
		{
			return( sy_AppErrCodeCheck( eStatus ) );
		}
#endif
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** sy_MemberOpenComplete()
**---------------------------------------------------------------------------
*/
UINT16	sy_MemberOpenComplete( sy_AppIfRecordType *pAppIfRecord, sy_InstanceType *pInstance, UINT16 iRecordId, sy_MemAidFuncType *pMemAidFunc )
{
	UINT16				i;
	ME_OpenCompleteType CompleteReq;
	sy_MemberType		*pMember;

	for( i = 0 ; i < pInstance->iNumberMember ; i++ )
	{
		pMember = pInstance->pMember[ i ];
		CompleteReq.iClass		= *( (UINT16 *)&pMember->aPath[ 2 ] );
		CompleteReq.iInstance	= *( (UINT16 *)&pMember->aPath[ 6 ] );
		CompleteReq.lTid		= ( UINT32 )pAppIfRecord;
		CompleteReq.iCid		= iRecordId;
#ifndef DEBUG_APP_UNUSE
		NA_MeOpenCompleteWait( &CompleteReq );
		pMemAidFunc->iAid[ i ]			= CompleteReq.iAid;
		pMemAidFunc->pFuncIndicate[ i ] = CompleteReq.pFuncIndicate;
#else
		pMemAidFunc->iAid[ i ]			= 0;
		pMemAidFunc->pFuncIndicate[ i ] = NULL;
#endif
		pMemAidFunc->iCount++;
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** sy_MemberClose()
**---------------------------------------------------------------------------
*/
void	sy_MemberClose( sy_AppIfRecordType *pAppIfRecord, sy_InstanceType *pInstance )
{
	UINT16				i;
	ME_CloseRequestType CloseReq;
	sy_MemberType		*pMember;

	for( i = 0 ; i < pInstance->iNumberMember ; i++ )
	{
		pMember = pInstance->pMember[ i ];
		CloseReq.iClass 	= *( (UINT16 *)&pMember->aPath[ 2 ] );
		CloseReq.iInstance	= *( (UINT16 *)&pMember->aPath[ 6 ] );
		CloseReq.lTid		= ( UINT32 )pAppIfRecord;
#ifndef DEBUG_APP_UNUSE
		NA_MeCloseWait( &CloseReq );
#endif
	}
}

/*---------------------------------------------------------------------------
** sy_ProcessAppOpen()
**---------------------------------------------------------------------------
*/
void	sy_ProcessAppOpen( CM_AppOpenCloseTrrblType *psTrrbl )
{
	CM_ConnectionRecordType *psConnRecord;
	sy_ConnRecordType		*pConnect, *pConDm;
	UINT16					iConnParams;
	UINT16					bConnectFlag;
	sy_InstanceType 		*pTxInstance, *pRxInstance;
	BOOL8					fTxMemOpen;
	BOOL8					fTxAppIfAlloc;
	BOOL8					fMulticast;
#ifdef CD_SM_OBJECTS
	BOOL8					fAddSchTx;
#endif
	BOOL8					fFined;
	BOOL8					fRxRunIdleCheck;
	UINT16					iRefreshWord;
	UINT16					iTxTransportIdSave;
	UINT16					iGrc;
#ifdef	BF_USE_SERVICE
	BF_InstanceType 		*pTxBfInstance, *pRxBfInstance;
	BOOL8					fTxBfAlloc;

	UINT8					bTxHeaderFormat;
	UINT8					bRxHeaderFormat;

#endif
	BOOL8					fError;

#ifdef CD_SM_OBJECTS
	fAddSchTx		= FALSE;
#endif
#ifdef	BF_USE_SERVICE
	pTxBfInstance	= NULL;
	pRxBfInstance	= NULL;
	fTxBfAlloc		= FALSE;
#endif
	fTxMemOpen		= FALSE;
	fTxAppIfAlloc	= FALSE;
	fMulticast		= FALSE;
	fError 			= FALSE;
	fFined			= FALSE;
	bConnectFlag	= 0;
	bTxHeaderFormat = 0;
	bRxHeaderFormat = 0;

	/*
	** Grab all of the interesting information from the tribble.
	*/
	psConnRecord = psTrrbl->psConnRecord;
	/*
	** Bail out if there are less than 2 connection points defined.
	*/
	if( ( !psConnRecord->iConnPointProducer )&&( !psConnRecord->iConnPointConsumer ) )
	{
		psConnRecord->iObjStatus = CM_ERC_BAD_CONN_POINT;
		fError = TRUE;
		goto BailOut;
	}
	if( ( pConnect = sy_s.psFreeConnRecs ) == NULL )
	{
		psConnRecord->iObjStatus = CM_ERC_NO_CM_RESOURCES;
		fError = TRUE;
		goto BailOut;
	}
	pConnect->iTxTransportId = 0;

	if( psTrrbl->iState & CM_PS_ORIGINATOR )
	{
		/*
		** Originator
		*/
		bConnectFlag |= CM_PS_ORIGINATOR;
		iConnParams = psConnRecord->iOTConnParams & CM_CP_TYPE_MASK;
		if( sy_CheckUseRunIdle( &psConnRecord->sKey ) )
		{
			fRxRunIdleCheck = TRUE;
		}
		else
		{
			fRxRunIdleCheck = FALSE;
		}
		bTxHeaderFormat	= psConnRecord->bOTHeaderFormat;
		bRxHeaderFormat	= psConnRecord->bTOHeaderFormat;
	}
	else
	{
		/*
		** Target
		*/
		iConnParams = psConnRecord->iTOConnParams & CM_CP_TYPE_MASK;
		fRxRunIdleCheck = TRUE;
		bTxHeaderFormat	= psConnRecord->bTOHeaderFormat;
		bRxHeaderFormat	= psConnRecord->bOTHeaderFormat;
	}
	/************************************************************************************
	** Producer
	************************************************************************************/
	if( psConnRecord->iTxDataSize > CD_MAX_SCHEDULED_DATA_SIZE )
	{
		psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
		fError = TRUE;
		goto BailOut;
	}
	if( (UINT16)psConnRecord->bHeaderProducer > psConnRecord->iTxDataSize )
	{
		psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
		fError = TRUE;
		goto BailOut;
	}
	if( !psConnRecord->iConnPointProducer )
	{
		if( psConnRecord->iTxDataSize - (UINT16)psConnRecord->bHeaderProducer )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
			fError = TRUE;
			goto BailOut;
		}
		pTxInstance = &sy_TxInstanceIdle;
		iRefreshWord = 0;
	}
	else
	{
		if( !sy_CheckInstanceNo( psConnRecord->iConnPointProducer ) )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_POINT;
			fError = TRUE;
			goto BailOut;
		}
		pTxInstance = sy_GetInstanceData( psConnRecord->iConnPointProducer );
		if( pTxInstance == NULL )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_POINT;
			fError = TRUE;
			goto BailOut;
		}
		if( pTxInstance->iState & SY_ISTATE_DELETE_WAIT )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_POINT;
			fError = TRUE;
			goto BailOut;
		}
		if( pTxInstance->iSizeByte != ( psConnRecord->iTxDataSize - (UINT16)psConnRecord->bHeaderProducer ) )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
			fError = TRUE;
			goto BailOut;
		}
		iRefreshWord = ( ( psConnRecord->iTxDataSize - (UINT16)psConnRecord->bHeaderProducer ) + 1 ) >> 1;
	}
	if( iConnParams == CM_CP_TYPE_MULTICAST )
	{
		if( ( pConDm = sy_FindConnectTxTransport( pTxInstance, psConnRecord, bTxHeaderFormat, &fFined ) ) != NULL )
		{
			if( pConDm->iTxTransportId )
			{
				iTxTransportIdSave				= psConnRecord->iTxTransportId;
				psConnRecord->iTxTransportId	= pConDm->iTxTransportId;
#ifdef EN_USE_CLASS_1
				psConnRecord->iTxSocPort		= pConDm->iTxSocPort;
				psConnRecord->lTxSocAddr		= pConDm->lTxSocAddr;
#endif
#ifdef CD_SM_OBJECTS
				psConnRecord->bTxStartNut		= pConDm->bTxStartNut;
#endif
				pConnect->pTxAppIfRecord		= pConDm->pTxAppIfRecord;
				pConnect->iTxTransportId		= pConDm->iTxTransportId;
#ifdef	BF_USE_SERVICE
				pTxBfInstance = pConDm->pTxAppIfRecord->pBfInstance;
#endif
				fMulticast = TRUE;
			}
		}
		else
		{
			if( fFined )
			{
				psConnRecord->iObjStatus = CM_ERC_OWNER_CONFLICT;
				fError = TRUE;
				goto BailOut;
			}
		}
	}
	if( !fMulticast )
	{
#ifdef CD_SM_OBJECTS
		if( !sy_AddSchTxListSize( (UINT16)psConnRecord->bTxRate, (UINT16)psConnRecord->bTxStartNut, psConnRecord->iTxDataSize ) )
		{
			psConnRecord->iObjStatus = CM_ERC_NO_BANDWIDTH;
			fError = TRUE;
			goto BailOut;
		}
		fAddSchTx = TRUE;
#endif
#ifdef	BF_USE_SERVICE
		if( ( pTxBfInstance = BF_AllocateInstance( iRefreshWord, (UINT16)psConnRecord->bHeaderProducer, (UINT8)( psConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ), TRUE ) ) == NULL )
		{
			psConnRecord->iObjStatus = CM_ERC_NO_APP_RESOURCES;
			fError = TRUE;
			goto BailOut;
		}
		fTxBfAlloc = TRUE;
#endif
		if( ( pConnect->pTxAppIfRecord = sy_AllocateAppIfRecord( pTxInstance->iNumberMember, (UINT16)psConnRecord->bHeaderProducer, iRefreshWord ) ) == NULL )
		{
			psConnRecord->iObjStatus = CM_ERC_NO_APP_RESOURCES;
			fError = TRUE;
			goto BailOut;
		}
		fTxAppIfAlloc	= TRUE;
		pConnect->pTxAppIfRecord->fOpen = TRUE;
#ifdef	BF_USE_SERVICE
		pConnect->pTxAppIfRecord->pBfInstance	= pTxBfInstance;
#endif
		fTxMemOpen		= TRUE;		/* •¡”ƒƒ“ƒo“o˜^‚ðl—¶‚µ‚Äsy_MemberOpen()‘O‚É—\‚ßƒtƒ‰ƒO‚ð—§‚Ä‚Ä‚¨‚­ */
		if( ( iGrc = sy_MemberOpen( pConnect->pTxAppIfRecord, pTxInstance, ( (UINT16)psConnRecord->xUserHandle + 1 ), bConnectFlag ) ) != CI_GRC_SUCCESS )
		{
			psConnRecord->iObjStatus = iGrc;
			fError = TRUE;
			goto BailOut;
		}
	}
	/************************************************************************************
	** Consumer
	************************************************************************************/
	if( psConnRecord->iRxDataSize > CD_MAX_SCHEDULED_DATA_SIZE )
	{
		psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
		fError = TRUE;
		goto BailOut;
	}
	if( (UINT16)psConnRecord->bHeaderConsumer > psConnRecord->iRxDataSize )
	{
		psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
		fError = TRUE;
		goto BailOut;
	}
	if( !psConnRecord->iConnPointConsumer )
	{
		if( psConnRecord->iRxDataSize - (UINT16)psConnRecord->bHeaderConsumer )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
			fError = TRUE;
			goto BailOut;
		}
		pRxInstance = &sy_RxInstanceIdle;
		iRefreshWord = 0;
	}
	else
	{
		if( !sy_CheckInstanceNo( psConnRecord->iConnPointConsumer ) )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_POINT;
			fError = TRUE;
			goto BailOut;
		}
		pRxInstance = sy_GetInstanceData( psConnRecord->iConnPointConsumer );
		if( pRxInstance == NULL )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_POINT;
			fError = TRUE;
			goto BailOut;
		}
		if( pRxInstance->iState & SY_ISTATE_DELETE_WAIT )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_POINT;
			fError = TRUE;
			goto BailOut;
		}
		if( pRxInstance->iSizeByte != ( psConnRecord->iRxDataSize - (UINT16)psConnRecord->bHeaderConsumer ) )
		{
			psConnRecord->iObjStatus = CM_ERC_BAD_CONN_SIZE;
			fError = TRUE;
			goto BailOut;
		}
		if( pRxInstance->bRxlink == SY_FORWARD_OPEN )
		{
			psConnRecord->iObjStatus = CM_ERC_OWNER_CONFLICT;
			fError = TRUE;
			goto BailOut;
		}
		if( pRxInstance->bRxlink == SY_LINK_ON )
		{
			psConnRecord->iObjStatus = CM_ERC_OWNER_CONFLICT;
			fError = TRUE;
			goto BailOut;
		}
		iRefreshWord = ( ( psConnRecord->iRxDataSize - (UINT16)psConnRecord->bHeaderConsumer ) + 1 ) >> 1;
	}
#ifdef	BF_USE_SERVICE
	if( iRefreshWord )
	{
		if( ( pRxBfInstance = BF_AllocateInstance( iRefreshWord, (UINT16)psConnRecord->bHeaderConsumer, (UINT8)( psConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ), FALSE ) ) == NULL )
		{
			psConnRecord->iObjStatus = CM_ERC_NO_APP_RESOURCES;
			fError = TRUE;
			goto BailOut;
		}
	}
#endif
	if( ( pConnect->pRxAppIfRecord = sy_AllocateAppIfRecord( pRxInstance->iNumberMember, (UINT16)psConnRecord->bHeaderConsumer, iRefreshWord ) ) == NULL )
	{
		BF_DeallocateInstance( pRxBfInstance );
		psConnRecord->iObjStatus = CM_ERC_NO_APP_RESOURCES;
		fError = TRUE;
		goto BailOut;
	}
	pConnect->pRxAppIfRecord->fRxRunIdleCheck = fRxRunIdleCheck;
	pConnect->pRxAppIfRecord->fOpen = TRUE;
#ifdef	BF_USE_SERVICE
	pConnect->pRxAppIfRecord->pBfInstance	= pRxBfInstance;
#endif
	if( ( iGrc = sy_MemberOpen( pConnect->pRxAppIfRecord, pRxInstance, ( (UINT16)psConnRecord->xUserHandle + 1 ), ( bConnectFlag | SY_CONNECT_CONSUMER_BIT ) ) ) != CI_GRC_SUCCESS )
	{
		sy_MemberClose( pConnect->pRxAppIfRecord, pRxInstance );
		sy_DeallocateAppIfRecord( pConnect->pRxAppIfRecord );
		BF_DeallocateInstance( pRxBfInstance );
		psConnRecord->iObjStatus = iGrc;
		fError = TRUE;
		goto BailOut;
	}

	/*
	** If there was an error, empty the reply packet prior to returning it.
	*/
BailOut:
	if( fError )
	{
		psConnRecord->bGenStatus = CI_GRC_FAILURE;

#ifdef CD_SM_OBJECTS
		if( fAddSchTx )
		{
			sy_DelSchTxListSize( (UINT16)psConnRecord->bTxRate, (UINT16)psConnRecord->bTxStartNut, psConnRecord->iTxDataSize );
		}
#endif
		if( fTxMemOpen )
		{
			sy_MemberClose( pConnect->pTxAppIfRecord, pTxInstance );
		}
		if( fTxAppIfAlloc )
		{
			sy_DeallocateAppIfRecord( pConnect->pTxAppIfRecord );
		}
#ifdef	BF_USE_SERVICE
		if( fTxBfAlloc )
		{
			BF_DeallocateInstance( pTxBfInstance );
		}
#endif
		if( fMulticast )
		{
			psConnRecord->iTxTransportId = iTxTransportIdSave;
		}
		if( psTrrbl->pComBuf != NULL )
		{
			CB_ClearComBuf( psTrrbl->pComBuf );
		}
	}
	else
	{
#ifdef EN_USE_REAL_UDP
		psConnRecord->pRxCopyFunction		= ( psConnRecord->iConnPointConsumer != 0 ) ? sy_RxExchange : NULL;
		psConnRecord->pTxCopyFunction		= sy_TxLock;
		psConnRecord->pTxGetBuffFunction	= sy_TxGetBuff;
#else
		psConnRecord->pRxCopyFunction		= ( psConnRecord->iConnPointConsumer != 0 ) ? sy_RxCopy : NULL;
		psConnRecord->pTxCopyFunction		= sy_TxCopy;
#endif
		psConnRecord->xTxAppSpecific		= (void *)pConnect->pTxAppIfRecord;
		psConnRecord->xRxAppSpecific		= (void *)pConnect->pRxAppIfRecord;
		psConnRecord->iTxUniCode			= pConnect->pTxAppIfRecord->iUniCode;
		psConnRecord->iRxUniCode			= pConnect->pRxAppIfRecord->iUniCode;

		sy_s.psFreeConnRecs = pConnect->pNext;
		LQ_PutDoubleLinkQueue( sy_s.psActiveConnRecs, pConnect );
		pConnect->bLink 			= SY_FORWARD_OPEN;
		pConnect->iRecordID 		= psConnRecord->iRecordId;
		pConnect->iTxHeaderSize 	= (UINT16)psConnRecord->bHeaderProducer;
		pConnect->iRxHeaderSize 	= (UINT16)psConnRecord->bHeaderConsumer;
		pConnect->bTxHeaderFormat 	= bTxHeaderFormat;
		pConnect->bRxHeaderFormat 	= bRxHeaderFormat;
		pConnect->lTxRpi			= psConnRecord->lTxRpi;

#ifdef CD_SM_OBJECTS
		pConnect->bTxStartNut	= psConnRecord->bTxStartNut;
#endif
		pConnect->bTimeoutMult	= psConnRecord->bTimeoutMult;
		pConnect->iConnParams	= iConnParams;
		pConnect->pTxInstance	= pTxInstance;
		pConnect->pRxInstance	= pRxInstance;
		pConnect->fMulticast	= fMulticast;
		pRxInstance->bRxlink	= SY_FORWARD_OPEN;
	}
	GS_ReturnTrrblCombuf( psTrrbl );
}

/*---------------------------------------------------------------------------
** sy_ProcessAppOpenComplete()
**---------------------------------------------------------------------------
*/
void	sy_ProcessAppOpenComplete( CM_AppOpenCloseTrrblType *psTrrbl )
{
	sy_ConnRecordType		*pConnect;
	CM_ConnectionRecordType *psConnRecord;
	sy_AppIfRecordType		*pAppIfRecord;

	psConnRecord = psTrrbl->psConnRecord;
	if( ( pConnect = sy_FindRecordID( psConnRecord->iRecordId ) ) == NULL )
	{
		GS_ReturnTrrblCombuf( psTrrbl );
		return;
	}
#ifdef EN_USE_CLASS_1
	pConnect->iTxSocPort	= psConnRecord->iTxSocPort;
	pConnect->lTxSocAddr	= psConnRecord->lTxSocAddr;
#endif
	pConnect->pRxInstance->iRxTransportId	= psConnRecord->iRxTransportId;
	pConnect->pRxInstance->bRxlink			= SY_LINK_ON;
	pConnect->iTxTransportId				= psConnRecord->iTxTransportId;
	pConnect->bLink 						= SY_LINK_ON;
	/*
	** Producer
	*/
	pAppIfRecord = pConnect->pTxAppIfRecord;
	pAppIfRecord->bLink 		= SY_LINK_ON;

	if( !pConnect->fMulticast )
	{
		sy_MemberOpenComplete( pAppIfRecord, pConnect->pTxInstance, psConnRecord->iTxTransportId, pAppIfRecord->pMemAidFunc );
	}

	/*
	** Consumer
	*/
	pAppIfRecord = pConnect->pRxAppIfRecord;
	pAppIfRecord->bLink 		= SY_LINK_ON;
	sy_MemberOpenComplete( pAppIfRecord, pConnect->pRxInstance, psConnRecord->iRxTransportId, pAppIfRecord->pMemAidFunc );
	/*
	** Let the connection manager know we're ready to start passing data.
	*/
	GS_ReturnTrrblCombuf( psTrrbl );
}

/*---------------------------------------------------------------------------
** sy_ProcessAppClose()
**---------------------------------------------------------------------------
*/
void	sy_ProcessAppClose( CM_AppOpenCloseTrrblType *psTrrbl )
{
	sy_ConnRecordType		*pConnect;
	CM_ConnectionRecordType *psConnRecord;
	sy_InstanceType 		*pDelInstance;
	sy_ReqSaveType			*pReqSave;
	BOOL8					fDelComp;
	BOOL8					fTxClose;
#ifdef	BF_USE_SERVICE
	BF_InstanceType 		*pBfInstance;
#endif

	psConnRecord = psTrrbl->psConnRecord;
	if( ( pConnect = sy_FindRecordID( psConnRecord->iRecordId ) ) == NULL )
	{
		GS_ReturnTrrblCombuf( psTrrbl );
		return;
	}
	LQ_RemoveDoubleLinkQueue( pConnect );
	pConnect->pNext = sy_s.psFreeConnRecs;
	sy_s.psFreeConnRecs = pConnect;
	pConnect->bLink 			= SY_LINK_IDLE;
	pConnect->iTxTransportId	= 0;
	pConnect->fMulticast		= FALSE;

	pConnect->pRxInstance->bRxlink			= SY_LINK_IDLE;
	pConnect->pRxInstance->iRxTransportId	= 0;
	sy_MemberClose( pConnect->pRxAppIfRecord, pConnect->pRxInstance );
	sy_DeallocateAppIfRecord( pConnect->pRxAppIfRecord );
#ifdef	BF_USE_SERVICE
	if( ( pBfInstance = pConnect->pRxAppIfRecord->pBfInstance ) != NULL )
	{
		BF_DeallocateInstance( pBfInstance );
	}
#endif
	fTxClose = TRUE;
	if( pConnect->iConnParams == CM_CP_TYPE_MULTICAST )
	{
		if( sy_FindConnectTxInstance( pConnect->pTxAppIfRecord ) )
		{
			fTxClose = FALSE;
		}
	}
	if( fTxClose )
	{
#ifdef CD_SM_OBJECTS
		sy_DelSchTxListSize( (UINT16)psConnRecord->bTxRate, (UINT16)psConnRecord->bTxStartNut, psConnRecord->iTxDataSize );
#endif
		sy_MemberClose( pConnect->pTxAppIfRecord, pConnect->pTxInstance );
		sy_DeallocateAppIfRecord( pConnect->pTxAppIfRecord );
#ifdef	BF_USE_SERVICE
		if( ( pBfInstance = pConnect->pTxAppIfRecord->pBfInstance ) != NULL )
		{
			BF_DeallocateInstance( pBfInstance );
		}
#endif
	}
	pDelInstance = pConnect->pRxInstance;
	if( pDelInstance->iState & SY_ISTATE_DELETE_WAIT )
	{
		goto AppCloseDelStart;
	}
	pDelInstance = pConnect->pTxInstance;
	if( pDelInstance->iState & SY_ISTATE_DELETE_WAIT )
	{
		goto AppCloseDelStart;
	}
	/*
	** If this is an app close caused by a forward close, return an empty
	** data segment. Otherwise, this is a close caused by a timeout and
	** therefore there is no forward close, no data segment, etc, etc...
	*/
	if( psTrrbl->pComBuf != NULL )
	{
		CB_ClearComBuf( psTrrbl->pComBuf );
	}
	GS_ReturnTrrblCombuf( psTrrbl );
	return;

AppCloseDelStart:
	if( sy_InsCloseDelete( pDelInstance ) )
	{
		fDelComp = TRUE;
		if( sy_s.fDelInsAll )
		{
			while( 1 )
			{
				pDelInstance = sy_s.psActiveInstance;
				if( ( pDelInstance = pDelInstance->pNext ) == sy_s.psActiveInstance )
				{
					break;
				}
				if( !sy_InsCloseDelete( pDelInstance ) )
				{
					fDelComp = FALSE;
					break;
				}
			}
		}
		if( fDelComp )
		{
			pReqSave = &sy_s.xDelInsReqSave;
			if( pReqSave->psTrrbl != NULL )
			{
				CB_ClearComBuf( pReqSave->pComBuf );
				CI_PrependReplyHeader( pReqSave->pComBuf, CI_SC_DELETE, CI_GRC_SUCCESS );
				GS_ReturnTrrblCombuf( pReqSave->psTrrbl );
				pReqSave->psTrrbl = NULL;
			}
		}
	}
	if( psTrrbl->pComBuf != NULL )
	{
		CB_ClearComBuf( psTrrbl->pComBuf );
	}
	GS_ReturnTrrblCombuf( psTrrbl );
}

/*---------------------------------------------------------------------------
** sy_ProcessRequest()
**---------------------------------------------------------------------------
*/
void	sy_ProcessRequest( CD_PacketTrrblType *psTrrbl )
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
			case SY_SC_GET_CLASS_ALL:
				iGrc = sy_GetAttributeAllClass( psTrrbl );
				break;

			case CI_SC_CREATE:
				if( !sy_fRegIns )
				{
					iGrc = sy_CreateAllInstance( psTrrbl );
				}
				else
				{
					CB_ClearComBuf( pComBuf );
					iGrc = CI_GRC_BAD_SERVICE;
				}
				break;

			case CI_SC_DELETE:
				if( !sy_fRegIns )
				{
					iGrc = sy_DeleteAllInstance( psTrrbl );
				}
				else
				{
					CB_ClearComBuf( pComBuf );
					iGrc = CI_GRC_BAD_SERVICE;
				}
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = sy_GetAttributeSingleClass( psTrrbl );
				break;

			case SY_SC_SAVE_INSTANCE:
				if( !sy_fRegIns )
				{
					iGrc = sy_ProcessSave( psTrrbl );
				}
				else
				{
					CB_ClearComBuf( pComBuf );
					iGrc = CI_GRC_BAD_SERVICE;
				}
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
	else
	{
		switch( bService )
		{
			case CI_SC_GET_ATTR_SINGLE:
				iGrc = sy_GetAttributeSingleIns( psTrrbl, psTrrbl->iInstance );
				break;

			case CI_SC_SET_ATTR_SINGLE:
				iGrc = sy_SetAttributeSingleIns( psTrrbl, psTrrbl->iInstance );
				break;

			case SY_SC_GET_ATTR_FRAGMENT_SERVICE:
				iGrc = sy_GetAttributeFragmentIns( psTrrbl, psTrrbl->iInstance );
				break;

			case SY_SC_SET_ATTR_FRAGMENT_SERVICE:
				iGrc = sy_SetAttributeFragmentIns( psTrrbl, psTrrbl->iInstance );
				break;

			case SY_SC_CREATE_INSTANCE:
				if( !sy_fRegIns )
				{
					iGrc = sy_CreateInstance( psTrrbl, psTrrbl->iInstance );
				}
				else
				{
					CB_ClearComBuf( pComBuf );
					iGrc = CI_GRC_BAD_SERVICE;
				}
				break;

			case CI_SC_DELETE:
				if( !sy_fRegIns )
				{
					iGrc = sy_DeleteInstance( psTrrbl, psTrrbl->iInstance );
				}
				else
				{
					CB_ClearComBuf( pComBuf );
					iGrc = CI_GRC_BAD_SERVICE;
				}
				break;

			default:
				/*
				** Unsupported Service Code
				*/
				CB_ClearComBuf( pComBuf );
				iGrc = CI_GRC_BAD_SERVICE;
				break;
		}
	}
	if( iGrc != CI_GRC_STILL_PROCESSING )
	{
		pComBuf  = psTrrbl->pComBuf;
		CI_PrependReplyHeader( pComBuf, bService, iGrc );
		GS_ReturnTrrblCombuf( psTrrbl );
	}
}

/*---------------------------------------------------------------------------
** sy_ProcessSyClose()
**---------------------------------------------------------------------------
*/
void	sy_ProcessSyClose( SY_CloseTrrblType *SyClose )
{
	sy_ConnRecordType	*pConnect;
	CD_C1CloseTrrblType *pSyCloseTrrbl;

	pConnect = sy_s.psActiveConnRecs;
	while( 1 )
	{
		if( ( pConnect = pConnect->pNext ) == sy_s.psActiveConnRecs )
		{
			GS_ReturnTrrbl( SyClose );
			return;
		}
		else
		{
			if( ( pConnect->pTxAppIfRecord == (sy_AppIfRecordType *)( SyClose->lTid ) )||
				( pConnect->pRxAppIfRecord == (sy_AppIfRecordType *)( SyClose->lTid ) ) )
			{
				pSyCloseTrrbl = GS_NewTrrbl( CD_C1CloseTrrblType );
				pSyCloseTrrbl->eRequest = TREQ_C1_CONNECT_CLOSE;
				pSyCloseTrrbl->iId		= pConnect->iRecordID;
				GS_PutMsgQueue( CM_xQid, pSyCloseTrrbl );
				GS_RelinquishTask();
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_ParamSet()
**---------------------------------------------------------------------------
*/
void	sy_ParamSet( sy_NvSaveParamType *pNvBuffer )
{
	sy_InstanceType *pInstance;
	sy_MemberType	*pMember;
	UINT32			lTotalBitCount;
	UINT16			i;

	pInstance = sy_MallocInstance();
	pInstance->iState			= 0;
	pInstance->iNumberMember	= pNvBuffer->iNumberMember;
	pInstance->iInstanceNumber	= pNvBuffer->iInstanceNumber;

	/*
	** Hook the new connection record in at the head of the linked list.
	*/
	LQ_PutDoubleLinkQueue( sy_s.psActiveInstance, pInstance );
	sy_InstanceTable[ sy_GetInstanceTableNo( pInstance->iInstanceNumber ) ] = pInstance;
	lTotalBitCount = 0;

	for( i = 0 ; i < pNvBuffer->iNumberMember ; i++ )
	{
		pInstance->pMember[ i ] = sy_AllocateMember();
		pMember = pInstance->pMember[ i ];
		pMember->iDataSizeBit	= pNvBuffer->Member[ i ].iDataSizeBit;
		pMember->iPathSizeByte	= pNvBuffer->Member[ i ].iPathSizeByte;
		UC_CopyMem( &pMember->aPath[ 0 ], &pNvBuffer->Member[ i ].aPath[ 0 ], SY_MAX_MEMBER_PATH_SIZE );
		lTotalBitCount += (UINT32)pMember->iDataSizeBit;
	}
	pInstance->iSizeByte = (UINT16)( ( lTotalBitCount + 7 ) / 8 );

	sy_s.iNumInstance++;
	if( sy_s.iMaxInstance < pNvBuffer->iInstanceNumber )
	{
		sy_s.iMaxInstance = pNvBuffer->iInstanceNumber;
	}
}

/*---------------------------------------------------------------------------
** sy_ParamGet()
**---------------------------------------------------------------------------
*/
void	sy_ParamGet( sy_NvSaveParamType *pNvBuffer, sy_InstanceType *pInstance )
{
	UINT16			i;
	sy_MemberType	*pMember;

	pNvBuffer->iInstanceNumber = pInstance->iInstanceNumber;
	pNvBuffer->iNumberMember = pInstance->iNumberMember;
	for( i = 0 ; i < pInstance->iNumberMember ; i++ )
	{
		pMember = pInstance->pMember[ i ];
		pNvBuffer->Member[ i ].iDataSizeBit 	= pMember->iDataSizeBit;
		pNvBuffer->Member[ i ].iPathSizeByte	= pMember->iPathSizeByte;
		UC_CopyMem( &pNvBuffer->Member[ i ].aPath[ 0 ], &pMember->aPath[ 0 ], SY_MAX_MEMBER_PATH_SIZE );
	}
}

/*---------------------------------------------------------------------------
** sy_ReturnNVTrrbl()
**---------------------------------------------------------------------------
*/
void	sy_ReturnNVTrrbl( UINT16 iStatus )
{
	sy_ReqSaveType	*pReqSave;

	pReqSave = &sy_s.xNvReqSave;
	if( pReqSave->psTrrbl == NULL )
	{
		return;
	}
	CB_ClearComBuf( pReqSave->pComBuf );
	CI_PrependReplyHeader( pReqSave->pComBuf, SY_SC_SAVE_INSTANCE, (UINT8)iStatus );
	GS_ReturnTrrblCombuf( pReqSave->psTrrbl );
	pReqSave->psTrrbl = NULL;
}

/*---------------------------------------------------------------------------
** sy_LoadFromNV()
**---------------------------------------------------------------------------
*/
void	sy_LoadFromNV( NV_ReqTrrblType *pTrrbl )
{
	if( pTrrbl == NULL )
	{
		GS_GetSemaphore( CIP_SID_NV_RESOURCE );

		pTrrbl = GS_NewTrrbl( NV_ReqTrrblType );
		pTrrbl->nArea			= NV_PARAM_ID_SY;
		pTrrbl->eRequest		= TREQ_NV_FIND_DATA;
		pTrrbl->xReturnQueue	= SY_xQid;
		GS_PutMsgQueue( NV_xQid, pTrrbl );
		sy_s.eNvState = SY_NV_READ_FIND;
	}
	else
	{
		if( pTrrbl->eStatus != NA_SUCCESS )
		{
			GS_PutSemaphore( CIP_SID_NV_RESOURCE );

			GS_DeleteTrrbl( pTrrbl );
			sy_s.eNvState = SY_NV_IDLE;
			sy_InitResource();
			sy_InitComplete();
		}
		else
		{
			switch( sy_s.eNvState )
			{
				case SY_NV_READ_FIND:
					pTrrbl->eRequest = TREQ_NV_READ_CHECK_ID;
					GS_PutMsgQueue( NV_xQid, pTrrbl );
					sy_s.eNvState = SY_NV_READ_CHECK_ID;
					break;

				case SY_NV_READ_CHECK_ID:
					pTrrbl->eRequest = TREQ_NV_READ_DATA;
					pTrrbl->lSize	 = sizeof( UINT32 ) >> 1;
					pTrrbl->lOffset  = 0;
					pTrrbl->piBuffer = (UINT16 *)&sy_s.lNvCount;
					GS_PutMsgQueue( NV_xQid, pTrrbl );
					sy_s.eNvState = SY_NV_READ_COUNT;
					sy_s.lNvCurrentCount = 0;
					sy_s.lNvOffset = sizeof( UINT32 );
					break;

				case SY_NV_READ_COUNT:
					if( sy_s.lNvCount != 0 )
					{
						pTrrbl->eRequest = TREQ_NV_READ_DATA;
						pTrrbl->lSize	 = sizeof( sy_NvSaveParamType ) >> 1;
						pTrrbl->lOffset  = sy_s.lNvOffset;
						pTrrbl->piBuffer = (UINT16 *)&sy_NvBuffer;
						GS_PutMsgQueue( NV_xQid, pTrrbl );
						sy_s.eNvState = SY_NV_READ_DATA;
						sy_s.lNvOffset += sizeof( sy_NvSaveParamType );
						sy_s.lNvCurrentCount = 1;
					}
					else
					{
						GS_PutSemaphore( CIP_SID_NV_RESOURCE );

						GS_DeleteTrrbl( pTrrbl );
						sy_s.eNvState = SY_NV_IDLE;
						sy_InitComplete();
					}
					break;

				case SY_NV_READ_DATA:
					sy_ParamSet( &sy_NvBuffer );

					if( sy_s.lNvCurrentCount < sy_s.lNvCount )
					{
						pTrrbl->eRequest = TREQ_NV_READ_DATA;
						pTrrbl->lSize	 = sizeof( sy_NvSaveParamType ) >> 1;
						pTrrbl->lOffset  = sy_s.lNvOffset;
						pTrrbl->piBuffer = (UINT16 *)&sy_NvBuffer;
						GS_PutMsgQueue( NV_xQid, pTrrbl );
						sy_s.eNvState = SY_NV_READ_DATA;
						sy_s.lNvOffset += sizeof( sy_NvSaveParamType );
						sy_s.lNvCurrentCount++;
					}
					else
					{
						GS_PutSemaphore( CIP_SID_NV_RESOURCE );

						GS_DeleteTrrbl( pTrrbl );
						sy_s.eNvState = SY_NV_IDLE;
						sy_InitComplete();
					}
					break;
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_SaveToNV()
**---------------------------------------------------------------------------
*/
UINT16	sy_SaveToNV( NV_ReqTrrblType *pTrrbl )
{
	sy_InstanceType *pInstance;

	if( pTrrbl == NULL )
	{
		GS_GetSemaphore( CIP_SID_NV_RESOURCE );

		pTrrbl = GS_NewTrrbl( NV_ReqTrrblType );
		pTrrbl->nArea			= NV_PARAM_ID_SY;
		pTrrbl->eRequest		= TREQ_NV_WRITE_OPEN;
		pTrrbl->xReturnQueue	= SY_xQid;
		GS_PutMsgQueue( NV_xQid, pTrrbl );
		sy_s.eNvState = SY_NV_WRITE_OPEN;
		sy_s.lNvCurrentCount	= 0;
		sy_s.iNvCurrentInstance = sy_s.psActiveInstance;
		sy_s.lNvOffset			= sizeof( UINT32 );
		return( CI_GRC_STILL_PROCESSING );
	}
	/*
	** Response from a previously issued NV object service request.
	** If any part failed, abandon the loading and go back to default data.
	*/
	if( pTrrbl->eStatus != NA_SUCCESS )
	{
		GS_PutSemaphore( CIP_SID_NV_RESOURCE );

		GS_DeleteTrrbl( pTrrbl );
		sy_s.eNvState = SY_NV_IDLE;

		sy_ReturnNVTrrbl( CI_GRC_DATA_WRITE_FAILURE );
		return( CI_GRC_DATA_WRITE_FAILURE );
	}
	switch( sy_s.eNvState )
	{
		case SY_NV_WRITE_OPEN:
			pTrrbl->eRequest = TREQ_NV_WRITE_CHECK_ID;
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			sy_s.eNvState = SY_NV_WRITE_CHECK_ID;
			return( CI_GRC_STILL_PROCESSING );

		case SY_NV_WRITE_CHECK_ID:
		case SY_NV_WRITE_DATA:
			pInstance = sy_s.iNvCurrentInstance;
			if( ( pInstance = pInstance->pNext ) == sy_s.psActiveInstance )
			{
				pTrrbl->eRequest = TREQ_NV_WRITE_DATA;
				pTrrbl->lSize	 = sizeof( UINT32 ) >> 1;
				pTrrbl->lOffset  = 0;
				pTrrbl->piBuffer = (UINT16 *)&sy_s.lNvCurrentCount;
				GS_PutMsgQueue( NV_xQid, pTrrbl );
				sy_s.eNvState = SY_NV_WRITE_COUNT;
			}
			else
			{
				sy_ParamGet( &sy_NvBuffer, pInstance );

				pTrrbl->eRequest = TREQ_NV_WRITE_DATA;
				pTrrbl->lSize	 = sizeof( sy_NvSaveParamType ) >> 1;
				pTrrbl->lOffset  = sy_s.lNvOffset;
				pTrrbl->piBuffer = (UINT16 *)&sy_NvBuffer;
				GS_PutMsgQueue( NV_xQid, pTrrbl );
				sy_s.eNvState = SY_NV_WRITE_DATA;
				sy_s.lNvOffset += sizeof( sy_NvSaveParamType );
				sy_s.lNvCurrentCount++;
				sy_s.iNvCurrentInstance = pInstance;
			}
			return( CI_GRC_STILL_PROCESSING );

		case SY_NV_WRITE_COUNT:
			pTrrbl->eRequest = TREQ_NV_WRITE_CLOSE;
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			sy_s.eNvState = SY_NV_WRITE_CLOSE;
			return( CI_GRC_STILL_PROCESSING );

		case SY_NV_WRITE_CLOSE:
			GS_PutSemaphore( CIP_SID_NV_RESOURCE );

			GS_DeleteTrrbl( pTrrbl );
			sy_s.eNvState = SY_NV_IDLE;

			sy_ReturnNVTrrbl( CI_GRC_SUCCESS );
			return( CI_GRC_SUCCESS );
	}
}

/*---------------------------------------------------------------------------
** sy_InitResource
**---------------------------------------------------------------------------
*/
void	sy_InitResource( void )
{
	sy_ConnRecordType	*pConnect;
	sy_InstanceType 	*pInstance;
	UINT16				i;

	sy_s.iMaxInstance = 0;
	sy_s.iNumInstance = 0;

	sy_s.pFreeMemberRecs = NULL;
	for( i = 0 ; i < SY_TOTAL_MEMBERS ; i++ )
	{
		sy_MembereBuff[ i ].pNext = sy_s.pFreeMemberRecs;
		sy_s.pFreeMemberRecs = &sy_MembereBuff[ i ];
	}
	pInstance = &sy_Instance[ 0 ];
	for( i = 0 ; i < SY_MAX_INSTANCE ; i++ )
	{
		pInstance->bRxlink			= SY_LINK_IDLE;
		pInstance->iRxTransportId	= 0;
		pInstance++;
	}
	sy_TxInstanceIdle.iState			= 0;
	sy_TxInstanceIdle.iSizeByte 		= 0;
	sy_TxInstanceIdle.iNumberMember 	= 0;

	sy_RxInstanceIdle.iState			= 0;
	sy_RxInstanceIdle.iSizeByte 		= 0;
	sy_RxInstanceIdle.iNumberMember 	= 0;
	sy_RxInstanceIdle.bRxlink			= SY_LINK_IDLE;
	sy_RxInstanceIdle.iRxTransportId	= 0;

	sy_s.psFreeConnRecs = NULL;
	pConnect = &syConnectionList[ 0 ];
	for( i = 0 ; i < SY_MAX_CONNECTIONS ; i++ )
	{
		pConnect->bLink 			= SY_LINK_IDLE;
		pConnect->iTxTransportId	= 0;
		pConnect->fMulticast		= FALSE;
		pConnect->pNext 			= sy_s.psFreeConnRecs;
		sy_s.psFreeConnRecs = pConnect;
		pConnect++;
	}
	LQ_InitDoubleLinkQueue( sy_s.psActiveConnRecs );

	sy_s.pFreeAppIfRecord = NULL;
	for( i = 0 ; i < ( SY_MAX_INSTANCE << 1 ) ; i++ )
	{
		sy_AppIfRecord[ i ].bLink = SY_LINK_IDLE;
		sy_AppIfRecord[ i ].pNext = sy_s.pFreeAppIfRecord;
		sy_s.pFreeAppIfRecord = &sy_AppIfRecord[ i ];
	}
	LQ_InitDoubleLinkQueue( sy_s.pActiveAppIfRecord );

	sy_s.pFreeMemAidFunc = NULL;
	for( i = 0 ; i < ( SY_MAX_INSTANCE << 1 ); i++ )
	{
		sy_MemAidFunc[ i ].pNext = sy_s.pFreeMemAidFunc;
		sy_s.pFreeMemAidFunc = &sy_MemAidFunc[ i ];
	}
#ifdef CD_SM_OBJECTS
	for( i = 0 ; i < SY_MAX_INT_COUNT_MOD ; i++ )
	{
		sy_SchTxListSize[ i ] = 0;
	}
#endif
	/*
	** Initialize the Instance list.
	*/
	sy_s.psFreeInstance = NULL;
	for( i = 0 ; i < SY_MAX_INSTANCE ; i++ )
	{
		sy_Instance[ i ].pNext = sy_s.psFreeInstance;
		sy_s.psFreeInstance = &sy_Instance[ i ];
	}
	LQ_InitDoubleLinkQueue( sy_s.psActiveInstance );

	for( i = 0; i < SY_QUANTITY_INSTANCE; i++ )
	{
		sy_InstanceTable[ i ] = NULL;
	}
}

/*---------------------------------------------------------------------------
** sy_InitComplete()
**---------------------------------------------------------------------------
*/
void	sy_InitComplete( void )
{
	NA_StartCompTrrblType	*pNaStartCompTrrbl;

	if( !sy_fRegIns )
	{
		if( sy_s.iNumInstance )
		{
			NA_NvParamExistIndiNonWait( NV_PARAM_ID_SY, TRUE );
		}
		else
		{
			NA_NvParamExistIndiNonWait( NV_PARAM_ID_SY, FALSE );
		}
	}
	/*
	** Start the ethernet stuff rolling by sending a tribble its way
	*/
	pNaStartCompTrrbl = GS_NewTrrbl( NA_StartCompTrrblType );
	pNaStartCompTrrbl->eRequest = TREQ_NA_START_COMPLETE;
	pNaStartCompTrrbl->iFlag	= NA_IWAIT_BIT_SY;
	GS_PutMsgQueue( gSrvObjectTaskQueue, pNaStartCompTrrbl );
}

#ifdef EN_USE_REAL_UDP
/*---------------------------------------------------------------------------
** sy_RxExchange()
**---------------------------------------------------------------------------
*/
void	*sy_RxExchange( void *pAppSpecific, UINT16 iRxUniCode, UINT8 *pabPacket )
{
	sy_MemAidFuncType	*pRxMemAidFunc;
	pFuncIndicateType	pFuncIndicate;
	UINT16				i;
	UINT8				*pbRetBuff;

	if( ( (sy_AppIfRecordType *)pAppSpecific )->bLink != SY_LINK_ON )
	{
		return( pabPacket );
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->iUniCode != iRxUniCode )
	{
		return( pabPacket );
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize )
	{
		if( ( (sy_AppIfRecordType *)pAppSpecific )->fRxRunIdleCheck )
		{
			if( !( *( pabPacket + EN_REAL_HEADER_BYTE ) & 0x01 ) )
			{
				return( pabPacket );
			}
		}
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance == NULL )
	{
		return( pabPacket );
	}
	BF_ConsumeCurrentExg( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance, (UINT16 *)pabPacket, pbRetBuff );
	( (sy_AppIfRecordType *)pAppSpecific )->fRefreshComp = TRUE;
	/*
	** Copy the received data into the appropriate part of the dual buffer.
	*/
	if( ( pRxMemAidFunc = ( (sy_AppIfRecordType *)pAppSpecific )->pMemAidFunc ) != NULL )
	{
		for( i = 0 ; i < pRxMemAidFunc->iCount ; i++ )
		{
			if( ( pFuncIndicate = pRxMemAidFunc->pFuncIndicate[ i ] ) != NULL )
			{
				( pFuncIndicate )( pRxMemAidFunc->iAid[ i ], pabPacket + ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize + EN_REAL_HEADER_BYTE );
			}
		}
	}
	return( pbRetBuff );
}

/*---------------------------------------------------------------------------
** sy_TxLock()
**---------------------------------------------------------------------------
*/
void	*sy_TxLock( void *pAppSpecific, UINT16 iTxUniCode )
{
	UINT16	iHeaderSizeWord;
	UINT8	*pbRetBuff;

	if( ( (sy_AppIfRecordType *)pAppSpecific )->bLink != SY_LINK_ON )
	{
		return( NULL );
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->iUniCode != iTxUniCode )
	{
		return( NULL );
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance == NULL )
	{
		return( NULL );
	}
	BF_ProduceCurrentLock( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance, pbRetBuff );

	if( ( iHeaderSizeWord = ( ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize >> 1 ) ) != 0 )
	{
		UC_SetMemWords( (UINT16 *)( pbRetBuff + EN_REAL_HEADER_BYTE ), 0, iHeaderSizeWord );
		if( SY_fTxRun )
		{
			*( pbRetBuff + EN_REAL_HEADER_BYTE ) = 0x01;
		}
	}
	return( pbRetBuff );
}

/*---------------------------------------------------------------------------
** sy_TxGetBuff()
**---------------------------------------------------------------------------
*/
BOOL8	sy_TxGetBuff( void *pAppSpecific, UINT16 iTxUniCode, UINT16 **piBuff )
{
	if( ( (sy_AppIfRecordType *)pAppSpecific )->bLink == SY_LINK_IDLE )
	{
		return( FALSE );
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->iUniCode != iTxUniCode )
	{
		return( FALSE );
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance == NULL )
	{
		return( FALSE );
	}
	*piBuff 		= ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance->abBuff[ 0 ];
	*( piBuff + 1 ) = ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance->abBuff[ 1 ];
	*( piBuff + 2 ) = ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance->pTxExchange;
	return( TRUE );
}

#else
/*---------------------------------------------------------------------------
** sy_RxCopy()
**---------------------------------------------------------------------------
*/
void	sy_RxCopy( void *pAppSpecific, UINT16 iRxUniCode, UINT8 *pabPacket )
{
	sy_MemAidFuncType	*pRxMemAidFunc;
	pFuncIndicateType	pFuncIndicate;
	UINT16				i;

	if( ( (sy_AppIfRecordType *)pAppSpecific )->bLink != SY_LINK_ON )
	{
		return;
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->iUniCode != iRxUniCode )
	{
		return;
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize )
	{
		if( ( (sy_AppIfRecordType *)pAppSpecific )->fRxRunIdleCheck )
		{
			if( !( *pabPacket & 0x01 ) )
			{
				return;
			}
		}
		pabPacket += ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize;
	}
#ifdef	BF_USE_SERVICE
	if( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance != NULL )
	{
		BF_ConsumeCurrentSet( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance, pabPacket, ( (sy_AppIfRecordType *)pAppSpecific )->iRefreshWord );
	}
#endif
	( (sy_AppIfRecordType *)pAppSpecific )->fRefreshComp = TRUE;
	/*
	** Copy the received data into the appropriate part of the dual buffer.
	*/
	if( ( pRxMemAidFunc = ( (sy_AppIfRecordType *)pAppSpecific )->pMemAidFunc ) != NULL )
	{
		for( i = 0 ; i < pRxMemAidFunc->iCount ; i++ )
		{
			if( ( pFuncIndicate = pRxMemAidFunc->pFuncIndicate[ i ] ) != NULL )
			{
				( pFuncIndicate )( pRxMemAidFunc->iAid[ i ], pabPacket );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** sy_TxCopy()
**---------------------------------------------------------------------------
*/
void	sy_TxCopy( void *pAppSpecific, UINT8 *pabPacket, UINT16 iTxUniCode, UINT16 iTxSizeByte )
{
	sy_MemAidFuncType	*pTxMemAidFunc;
	pFuncIndicateType	pFuncIndicate;
	UINT16				i;
	UINT16				iHeaderSizeWord;
	BOOL8				fRefresh;

#ifdef CD_EN_OBJECTS
	pabPacket += 2;
#endif
	if( ( (sy_AppIfRecordType *)pAppSpecific )->bLink != SY_LINK_ON )
	{
		UC_SetMemWords( (UINT16 *)pabPacket, 0, iTxSizeByte >> 1 );
		return;
	}
	if( ( (sy_AppIfRecordType *)pAppSpecific )->iUniCode != iTxUniCode )
	{
		UC_SetMemWords( (UINT16 *)pabPacket, 0, iTxSizeByte >> 1 );
		return;
	}
#ifdef	BF_USE_SERVICE
	if( ( iHeaderSizeWord = ( ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize >> 1 ) ) != 0 )
	{
		UC_SetMemWords( (UINT16 *)pabPacket, 0, iHeaderSizeWord );
		if( SY_fTxRun )
		{
			*pabPacket = 0x01;
		}
	}
	/*
	** Copy the received data into the appropriate part of the dual buffer.
	*/
	if( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance != NULL )
	{
		BF_ProduceCurrentSet( ( (sy_AppIfRecordType *)pAppSpecific )->pBfInstance, pabPacket + ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize, ( (sy_AppIfRecordType *)pAppSpecific )->iRefreshWord );
	}
#else
	/*
	** Copy the received data into the appropriate part of the dual buffer.
	*/
	fRefresh = TRUE;
	if( ( pTxMemAidFunc = ( (sy_AppIfRecordType *)pAppSpecific )->pMemAidFunc ) != NULL )
	{
		for( i = 0 ; i < pTxMemAidFunc->iCount ; i++ )
		{
			if( ( pFuncIndicate = pTxMemAidFunc->pFuncIndicate[ i ] ) != NULL )
			{
				if( !( pFuncIndicate )( pTxMemAidFunc->iAid[ i ], pabPacket + ( (sy_AppIfRecordType *)pAppSpecific )->iTxHeaderSize ) )
				{
					fRefresh = FALSE;
				}
			}
		}
	}
	if( ( iHeaderSizeWord = ( ( (sy_AppIfRecordType *)pAppSpecific )->iHeaderSize >> 1 ) ) != 0 )
	{
		UC_SetMemWords( (UINT16 *)pabPacket, 0, iHeaderSizeWord );
		if( SY_fTxRun )
		{
			*pabPacket = 0x01;
		}
	}
#endif
}
#endif

/*---------------------------------------------------------------------------
** sy_GetInstanceData()
**---------------------------------------------------------------------------
*/
sy_InstanceType *sy_GetInstanceData( UINT16 iInstanceNo )
{
	/*
	**	Convert Assembly Instance Number
	**		 -> Assembly Instance Data pointer
	*/
	if( ( iInstanceNo >= SY_USER_INSTANCE_START_0 ) && ( iInstanceNo < ( SY_USER_INSTANCE_START_0 + SY_USER_INSTANCE_SIZE_0 ) ) )
	{
		return( sy_InstanceTable[ iInstanceNo - SY_USER_INSTANCE_START_0 ] );
	}
	else if( ( iInstanceNo >= SY_USER_INSTANCE_START_1 ) && ( iInstanceNo < ( SY_USER_INSTANCE_START_1 + SY_USER_INSTANCE_SIZE_1 ) ) )
	{
		return( sy_InstanceTable[ iInstanceNo + SY_USER_INSTANCE_START_0 - SY_USER_INSTANCE_START_1 ] );
	}
	else
	{
		return( NULL );
	}
}

/*---------------------------------------------------------------------------
** sy_GetInstanceTableNo()
**---------------------------------------------------------------------------
*/
UINT16 sy_GetInstanceTableNo( UINT16 iInstanceNo )
{
	if( ( iInstanceNo >= SY_USER_INSTANCE_START_0 ) && ( iInstanceNo < ( SY_USER_INSTANCE_START_0 + SY_USER_INSTANCE_SIZE_0 ) ) )
	{
		return( iInstanceNo - SY_USER_INSTANCE_START_0 );
	}
	else if( ( iInstanceNo >= SY_USER_INSTANCE_START_1 ) && ( iInstanceNo < ( SY_USER_INSTANCE_START_1 + SY_USER_INSTANCE_SIZE_1 ) ) )
	{
		return( iInstanceNo + SY_USER_INSTANCE_SIZE_0 - SY_USER_INSTANCE_START_1 );
	}
}

/*---------------------------------------------------------------------------
** sy_CheckInstanceNo()
**---------------------------------------------------------------------------
*/
BOOL8 sy_CheckInstanceNo( UINT16 iInstanceNo )
{
	if( ( ( iInstanceNo >= SY_USER_INSTANCE_START_0 ) && ( iInstanceNo < ( SY_USER_INSTANCE_START_0 + SY_USER_INSTANCE_SIZE_0 ) ) )
	 || ( ( iInstanceNo >= SY_USER_INSTANCE_START_1 ) && ( iInstanceNo < ( SY_USER_INSTANCE_START_1 + SY_USER_INSTANCE_SIZE_1 ) ) ) )
	{
		return( TRUE );
	}
	else
	{
		return( FALSE );
	}
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** SY_RxGetBf()
**---------------------------------------------------------------------------
*/
#ifdef	BF_USE_SERVICE
StatusType	SY_RxGetBf( UINT32 lTid, UINT16 **piRxData )
{
	sy_AppIfRecordType	*pAppIfRecord;

	pAppIfRecord = (sy_AppIfRecordType *)lTid;
	if( !pAppIfRecord->fOpen )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	if( pAppIfRecord->pBfInstance == NULL )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	if( !pAppIfRecord->fRefreshComp )
	{
		return( NA_INVALID_DATA );
	}
	BF_AppConsumeCurrentGet( *piRxData, pAppIfRecord->pBfInstance );
	return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** SY_TxGetBf()
**---------------------------------------------------------------------------
*/
#ifdef	BF_USE_SERVICE
StatusType	SY_TxGetBf( UINT32 lTid, UINT16 **piTxData )
{
	sy_AppIfRecordType	*pAppIfRecord;

	pAppIfRecord = (sy_AppIfRecordType *)lTid;
	if( !pAppIfRecord->fOpen )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	if( pAppIfRecord->pBfInstance == NULL )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	BF_AppProduceCurrentGet( *piTxData, pAppIfRecord->pBfInstance );
	return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** SY_RxReleaseBf()
**---------------------------------------------------------------------------
*/
#ifdef	BF_USE_SERVICE
StatusType	SY_RxReleaseBf( UINT32 lTid )
{
	sy_AppIfRecordType	*pAppIfRecord;

	pAppIfRecord = (sy_AppIfRecordType *)lTid;
	if( !pAppIfRecord->fOpen )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	if( pAppIfRecord->pBfInstance == NULL )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	BF_AppConsumeCurrentRelease( pAppIfRecord->pBfInstance );
	return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** SY_TxReleaseBf()
**---------------------------------------------------------------------------
*/
#ifdef	BF_USE_SERVICE
StatusType	SY_TxReleaseBf( UINT32 lTid )
{
	sy_AppIfRecordType	*pAppIfRecord;

	pAppIfRecord = (sy_AppIfRecordType *)lTid;
	if( !pAppIfRecord->fOpen )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	if( pAppIfRecord->pBfInstance == NULL )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	BF_AppProduceCurrentRelease( pAppIfRecord->pBfInstance );
	return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** SY_TxGetCurrentBf()
**---------------------------------------------------------------------------
*/
#ifdef	BF_USE_SERVICE
StatusType	SY_TxGetCurrentBf( UINT32 lTid, UINT16 **piTxData )
{
	sy_AppIfRecordType	*pAppIfRecord;

	pAppIfRecord = (sy_AppIfRecordType *)lTid;
	if( !pAppIfRecord->fOpen )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	if( pAppIfRecord->pBfInstance == NULL )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	BF_AppProduceNonCurrentGet( *piTxData, pAppIfRecord->pBfInstance );
	return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** SY_TxTransportFree
**---------------------------------------------------------------------------
*/
BOOL8	SY_TxTransportFree( UINT16 iConnPointProducer, UINT16 iTxTransportId )
{
	sy_InstanceType 	*pTxInstance;
	sy_ConnRecordType	*pConnect;

	pTxInstance = ( iConnPointProducer ) ? sy_GetInstanceData( iConnPointProducer ) : &sy_TxInstanceIdle;
	if( pTxInstance == NULL )
	{
		return( TRUE );
	}
	pConnect = sy_s.psActiveConnRecs;
	while( 1 )
	{
		if( ( pConnect = pConnect->pNext ) == sy_s.psActiveConnRecs )
		{
			return( TRUE );
		}
		else
		{
			if( ( pConnect->pTxInstance == pTxInstance )&&( pConnect->iTxTransportId == iTxTransportId ) )
			{
				return( FALSE );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** SY_RegInsService
**---------------------------------------------------------------------------
*/
StatusType	SY_RegInsService( NA_C1RegInsType *pNaC1RegIns )
{
	NA_C1RegMemberType	*pC1RegMember;
	UINT16				i;

	sy_fRegIns = TRUE;

	if( !sy_CheckInstanceNo( pNaC1RegIns->iInsNumber ) )
	{
		return( NA_BAD_PARAM_VALUE );
	}
	if( sy_GetInstanceData( pNaC1RegIns->iInsNumber ) != NULL )
	{
		return( NA_OBJ_ALREADY_EXISTS );
	}
	if( pNaC1RegIns->iNumMember > SY_MAX_MEMBERS )
	{
		return( NA_BAD_PARAM_VALUE );
	}
	sy_NvBuffer.iInstanceNumber = pNaC1RegIns->iInsNumber;
	sy_NvBuffer.iNumberMember	= pNaC1RegIns->iNumMember;
	pC1RegMember = (NA_C1RegMemberType *)( (UINT16 *)pNaC1RegIns + 2 );
	for( i = 0 ; i < pNaC1RegIns->iNumMember ; i++ )
	{
		sy_NvBuffer.Member[ i ].iDataSizeBit	= pC1RegMember->iDataSizeBit;
		sy_NvBuffer.Member[ i ].iPathSizeByte	= 8;
		sy_NvBuffer.Member[ i ].aPath[ 0 ]		= 0x21;
		sy_NvBuffer.Member[ i ].aPath[ 1 ]		= 0;
		*( (UINT16 *)&sy_NvBuffer.Member[ i ].aPath[ 2 ] ) = pC1RegMember->iClass;
		sy_NvBuffer.Member[ i ].aPath[ 4 ]		= 0x25;
		sy_NvBuffer.Member[ i ].aPath[ 5 ]		= 0;
		*( (UINT16 *)&sy_NvBuffer.Member[ i ].aPath[ 6 ] ) = pC1RegMember->iInstance;
		pC1RegMember++;
	}
	sy_ParamSet( &sy_NvBuffer );
	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** SY_RegErrorCode
**---------------------------------------------------------------------------
*/
StatusType	SY_RegErrorCode( NA_C1RegErrorCodeType *pNaC1RegErrorCode )
{
	UINT8 *pb;

	if( pNaC1RegErrorCode->iNumCode > SY_MAX_REG_ERROR_CODE )
	{
		return( NA_REQUEST_TOO_LARGE );
	}
	pb = (UINT8 *)&pNaC1RegErrorCode->iNumCode;
	pb += 4;
	UC_CopyMemDWords( (UINT32 *)&sy_ErrorCodeTbl[ 0 ], (UINT32 *)pb, ( UINT32 )pNaC1RegErrorCode->iNumCode << 1 );
	sy_s.iNumErrorCode = pNaC1RegErrorCode->iNumCode;
	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** SY_GetAssemblyTable()
**---------------------------------------------------------------------------
*/
StatusType	SY_GetAssemblyTable( NA_AssemDataType *pNaAssemData )
{
	NA_AssemInsType 	*pNaWriteInstance;
	NA_AssemMemType 	*pNaWriteMember;
	sy_InstanceType 	*pInstance;
	UINT16				i;
	UINT16				iSize = 0;
	UINT16				iActiveCount = 0;
	UINT16				iMemberOffset;

	if( sy_s.eNvState >= SY_NV_READ )
	{
		return( SY_BAD_OBJ_MODE );
	}

	GS_GetSemaphore( CIP_SID_SY_BUFFER );
	{
		/*
		** Set total number of active instances.
		*/
		pNaAssemData->iTotal = sy_s.iNumInstance;
		pNaAssemData->iGetInsNum = 0;

		if(pNaAssemData->iTotal == 0)
		{
			GS_PutSemaphore( CIP_SID_SY_BUFFER );
			return( NA_SUCCESS );
		}
		else if( pNaAssemData->iReqTableNo > pNaAssemData->iTotal )
		{
			GS_PutSemaphore( CIP_SID_SY_BUFFER );
			return( NA_RESOURCES_UNAVAILABLE );
		}
		pNaWriteInstance = (NA_AssemInsType *)&sy_buf[0];
		pInstance = sy_s.psActiveInstance;
		while( 1 )
		{
			if( ( pInstance = pInstance->pNext ) != sy_s.psActiveInstance )
			{
				if( iActiveCount >= pNaAssemData->iReqTableNo )
				{
					/*
					** Check rest of ComBuf size.
					*/
					iSize += pInstance->iNumberMember * 6 + 4;
					if( iSize >= sizeof( sy_buf ) )
					{
						break;
					}
					/*
					** Set instance parameters
					*/
					pNaWriteInstance->iAssemInsID = pInstance->iInstanceNumber;
					pNaWriteInstance->iTotalMemNum = pInstance->iNumberMember;
					pNaWriteMember = (NA_AssemMemType *)( (UINT8 *)&pNaWriteInstance->iTotalMemNum + sizeof(UINT16) );
					iMemberOffset = 0;
					for( i = 0 ; i < pInstance->iNumberMember ; i++ )
					{
						( pNaWriteMember + i )->iMemClsID  = *(UINT16 *)&pInstance->pMember[ i ]->aPath[ 2 ];
						( pNaWriteMember + i )->iMemInsID  = *(UINT16 *)&pInstance->pMember[ i ]->aPath[ 6 ];
						( pNaWriteMember + i )->iMemOffset = iMemberOffset;
						iMemberOffset += *(UINT16 *)&pInstance->pMember[ i ]->iDataSizeBit;
					}
					pNaWriteInstance = (NA_AssemInsType *)( (UINT8 *)( &( pNaWriteMember + i )->iMemClsID ) );
					pNaAssemData->iGetInsNum++;
				}
				iActiveCount++;
				/*
				** Have gotten all active instances ?
				*/
				if( iActiveCount == pNaAssemData->iTotal )
				{
					break;
				}
			}
			else
			{
				break;
			}
		}
	}
	pNaAssemData->pInstance = (NA_AssemInsType *)&sy_buf[ 0 ];
	GS_PutSemaphore( CIP_SID_SY_BUFFER );
	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** SY_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	SY_ObjectTask( TASKPARAM )
{
	sy_upsTrrblType upsTrrbl;

	/*
	** Register the assembly object with the message router.
	*/
	upsTrrbl.Register = GS_NewTrrbl( MR_RegistrationTrrblType );
	upsTrrbl.Register->eRequest 	= TREQ_REGISTER_OBJECT;
	upsTrrbl.Register->iClass		= SY_CLASS_NUMBER;
	upsTrrbl.Register->pParam		= (void *)SY_xQid;
	upsTrrbl.Register->pFunc		= NULL;
	GS_PutMsgQueue( MR_xQid, upsTrrbl.Register );

	if( !sy_fRegIns )
	{
		sy_LoadFromNV( NULL );
	}
	else
	{
		sy_InitComplete();
	}
	/*
	** An Object's Task Loop Runs Forever...
	*/
	while( 1 )
	{
		/*
		** Process tribbles as they arrive.
		*/
		GS_MeasurePoint( CIP_TID_SY, 0xFF );
		upsTrrbl.Generic = GS_TakeMsgQueue( SY_xQid );
		GS_MeasurePoint( CIP_TID_SY, 0x00 );
		switch( upsTrrbl.Generic->eRequest )
		{
			case TREQ_APP_OPEN:
				sy_ProcessAppOpen( upsTrrbl.AppOpenClose );
				break;

			case TREQ_APP_OPEN_COMPLETE:
				sy_ProcessAppOpenComplete( upsTrrbl.AppOpenClose );
				break;

			case TREQ_APP_CLOSE:
				sy_ProcessAppClose( upsTrrbl.AppOpenClose );
				break;

			case TREQ_RX_UNSCHEDULED_PACKET:
			case TREQ_MR_UNSCHEDULED_PACKET:
				GS_GetSemaphore( CIP_SID_SY_BUFFER );
				{
					sy_ProcessRequest( upsTrrbl.Packet );
				}
				GS_PutSemaphore( CIP_SID_SY_BUFFER );
				break;

			case TREQ_SY_CLOSE:
				sy_ProcessSyClose( upsTrrbl.SyClose );
				break;

			case TREQ_NV_FIND_DATA:
			case TREQ_NV_READ_DATA:
			case TREQ_NV_READ_CHECK_ID:
				sy_LoadFromNV( upsTrrbl.NvMsg );
				break;

			case TREQ_NV_WRITE_OPEN:
			case TREQ_NV_WRITE_DATA:
			case TREQ_NV_WRITE_CLOSE:
			case TREQ_NV_WRITE_CHECK_ID:
				sy_SaveToNV( upsTrrbl.NvMsg );
				break;
		}
	}
}

/*---------------------------------------------------------------------------
** SY_Init()
**---------------------------------------------------------------------------
*/
void	SY_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; sy_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &sy_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the event.
			*/
			for( i = 0 ; sy_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( sy_EventSeed[ i ].xEid, sy_EventSeed[ i ].pName );
				AB_Wdt();
			}
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; sy_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( sy_SemaphoreSeed[ i ].xSid, sy_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			sy_s.eNvState				= SY_NV_IDLE;
			sy_s.xNvReqSave.psTrrbl 	= NULL;
			sy_s.xDelInsReqSave.psTrrbl = NULL;
			sy_s.iUniCode				= 1;
			sy_s.fUniCodeWrapped		= FALSE;
			SY_fTxRun					= TRUE;
			sy_s.psActiveConnRecs		= GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
			sy_s.pActiveAppIfRecord 	= GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
			sy_s.psActiveInstance		= GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
			sy_s.iNumErrorCode			= 0;
			sy_InitResource();
			SY_xQid = GS_NewTskMsg( CIP_TID_SY, CIP_EID_SY_QUEUE );
			break;

		case AB_START_TASK:
			for( i = 0 ; sy_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &sy_TaskSeed[ i ], NULL );
				AB_Wdt();
			}
			break;
	}
}

#endif	/* SY_USE_SERVICE */
