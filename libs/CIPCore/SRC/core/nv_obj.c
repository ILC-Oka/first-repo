/****************************************************************************
**
** File name
** ---------
**
** NV_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** The Non-Volatile Storage Object.
**
** This object also include support for non-volatile storage needs
** internal to the device.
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
#include "gs.h" 		/* General Services public interfaces			   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* Communications device public interfaces		   */
#include "id.h" 		/* Identity Object public interfaces			   */
#include "um.h" 		/* UCMM interfaces (for rx packet pre-routing)	   */
#include "mr.h" 		/* Message router component public interfaces	   */
#include "nv.h" 		/* Non-Volatile object public interfaces		   */
#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif
/*#include "na.h" 	*/	/* CIP application public interface 			   */

#include "nv_obj.h"
#include "na.h"

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType 	NV_xQid;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
nv_DataType 					nv_s;

const	UINT32					nv_ParamCheckId[ NV_PARAM_LAST_ID ] =
{
	0x5A01A501, 	/* Identity parameter							*/
	0x5A02A502, 	/* Asembly parameter							*/
	0x5A03A502, 	/* Keeper mac parameter 						*/
	0x5A04A506, 	/* Connection configuration parameter			*/
	0x5A05A506		/* Tag name parameter							*/
};

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const	GS_TaskSeedType 		nv_TaskSeed[] =
{
	{ CIP_TID_NV,	(GS_TaskFuncType)NV_ObjectTask, CIP_PRI_NV, CIP_STK_NV, "CIP_NV_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	  }
};
*/
GS_TaskSeedType 		nv_TaskSeed[] =
{
	{ CIP_TID_NV,	(GS_TaskFuncType)NV_ObjectTask, 0,          CIP_STK_NV, "CIP_NV_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	  }
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_EventSeedType		nv_EventSeed[] =
{
	{ CIP_EID_NV_QUEUE, 		"CIP_NV_QUEUE_Event"		},
	{ GS_EID_NULL,	""	}
};

const	GS_SemaphoreSeedType	nv_SemaphoreSeed[] =
{
	{ CIP_SID_NV_RESOURCE,	"CIP_NV_RESOURCE_Sem"	},
	{ GS_SID_NULL,	""	}
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** nv_FindData()
**---------------------------------------------------------------------------
*/
void	nv_FindData( NV_ReqTrrblType *psTrrbl )
{
	MS_SumCheckType sMsSumCheck;

	nv_s.lReadOffset = sizeof( UINT32 );

	sMsSumCheck.nArea = psTrrbl->nArea;
	if( ( psTrrbl->eStatus = NA_MsSumCheckWait( &sMsSumCheck ) ) == NA_SUCCESS )
	{
		if( sMsSumCheck.iResult != MS_SUM_CHECK_RESULT_OK )
		{
			psTrrbl->eStatus = AP_FAULT_TYPE;
			NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_READ_ERROR, sMsSumCheck.iResult );
		}
	}
	else
	{
		NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_READ_ERROR, (UINT16)psTrrbl->eStatus );
	}
}

/*---------------------------------------------------------------------------
** nv_ReadCheckId()
**---------------------------------------------------------------------------
*/
void	nv_ReadCheckId( NV_ReqTrrblType *psTrrbl )
{
	MS_ReadWriteType	sMsReadWriteType;
	UINT32				lReadId;

	sMsReadWriteType.nArea		= psTrrbl->nArea;
	sMsReadWriteType.lSize		= sizeof( UINT32 );
	sMsReadWriteType.lOffset	= nv_s.lReadOffset;
	sMsReadWriteType.piBuffer	= (UINT16 *)&lReadId;
	if( ( psTrrbl->eStatus = NA_MsReadDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_READ_ERROR, (UINT16)psTrrbl->eStatus );
	}
	else
	{
		if( lReadId != nv_ParamCheckId[ psTrrbl->nArea ] )
		{
			psTrrbl->eStatus = NA_FAULT_TYPE;
			NA_NvParamErrorIndiNonWait( psTrrbl->nArea );
		}
	}
	nv_s.lReadOffset += sizeof( UINT32 );
}

/*---------------------------------------------------------------------------
** nv_ReadData()
**---------------------------------------------------------------------------
*/
void	nv_ReadData( NV_ReqTrrblType *psTrrbl )
{
	MS_ReadWriteType	sMsReadWriteType;

	if( psTrrbl->lSize != 0 )
	{
		sMsReadWriteType.nArea		= psTrrbl->nArea;
		sMsReadWriteType.lSize		= psTrrbl->lSize << 1;
		sMsReadWriteType.lOffset	= psTrrbl->lOffset + nv_s.lReadOffset;
		sMsReadWriteType.piBuffer	= psTrrbl->piBuffer;
		if( ( psTrrbl->eStatus = NA_MsReadDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
		{
			NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_READ_ERROR, (UINT16)psTrrbl->eStatus );
		}
	}
	else
	{
		psTrrbl->eStatus = NA_SUCCESS;
	}
}

/*---------------------------------------------------------------------------
** nv_WriteClose()
**---------------------------------------------------------------------------
*/
void	nv_WriteClose( NV_ReqTrrblType *psTrrbl )
{
	MS_ReadWriteType	sMsReadWriteType;
	MS_AreaType 		sMsArea;

	sMsReadWriteType.nArea		= psTrrbl->nArea;
	sMsReadWriteType.lSize		= sizeof( UINT32 );
	sMsReadWriteType.lOffset	= 0;
	sMsReadWriteType.piBuffer	= (UINT16 *)&nv_s.lWriteSize;
	if( ( psTrrbl->eStatus = NA_MsWriteDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_WRITE_ERROR, (UINT16)psTrrbl->eStatus );
		NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_STOP );
		return;
	}
	sMsArea.nArea = psTrrbl->nArea;
	if( ( psTrrbl->eStatus = NA_MsCloseWait( &sMsArea ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_WRITE_ERROR, (UINT16)psTrrbl->eStatus );
	}
	else
	{
		NA_NvUpdateIndiNonWait( psTrrbl->nArea );
	}
	NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_STOP );
}

/*---------------------------------------------------------------------------
** nv_WriteData()
**---------------------------------------------------------------------------
*/
void	nv_WriteData( NV_ReqTrrblType *psTrrbl )
{
	MS_ReadWriteType	sMsReadWriteType;

	if( psTrrbl->lSize != 0 )
	{
		nv_s.lWriteSize += psTrrbl->lSize;

		sMsReadWriteType.nArea		= psTrrbl->nArea;
		sMsReadWriteType.lSize		= psTrrbl->lSize << 1;
		sMsReadWriteType.lOffset	= psTrrbl->lOffset + nv_s.lWriteOffset;
		sMsReadWriteType.piBuffer	= psTrrbl->piBuffer;
		if( ( psTrrbl->eStatus = NA_MsWriteDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
		{
			NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_WRITE_ERROR, (UINT16)psTrrbl->eStatus );
			NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_STOP );
		}
	}
	else
	{
		psTrrbl->eStatus = NA_SUCCESS;
	}
}

/*---------------------------------------------------------------------------
** nv_WriteCheckId()
**---------------------------------------------------------------------------
*/
void	nv_WriteCheckId( NV_ReqTrrblType *psTrrbl )
{
	MS_ReadWriteType	sMsReadWriteType;
	UINT32				lWriteId;

	nv_s.lWriteSize += ( sizeof( UINT32 ) >> 1 );
	lWriteId = nv_ParamCheckId[ psTrrbl->nArea ];

	sMsReadWriteType.nArea		= psTrrbl->nArea;
	sMsReadWriteType.lSize		= sizeof( UINT32 );
	sMsReadWriteType.lOffset	= nv_s.lWriteOffset;
	sMsReadWriteType.piBuffer	= (UINT16 *)&lWriteId;
	if( ( psTrrbl->eStatus = NA_MsWriteDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_WRITE_ERROR, (UINT16)psTrrbl->eStatus );
		NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_STOP );
	}
	nv_s.lWriteOffset += sizeof( UINT32 );
}

/*---------------------------------------------------------------------------
** nv_WriteOpen()
**---------------------------------------------------------------------------
*/
void	nv_WriteOpen( NV_ReqTrrblType *psTrrbl )
{
	MS_AreaType sMsArea;

	NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_START );
	sMsArea.nArea = psTrrbl->nArea;
	if( ( psTrrbl->eStatus = NA_MsOpenWait( &sMsArea ) ) == NA_SUCCESS )
	{
		nv_s.lWriteSize 	= 0;
		nv_s.lWriteOffset	= sizeof( UINT32 );
	}
	else
	{
		NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_WRITE_ERROR, (UINT16)psTrrbl->eStatus );
		NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_STOP );
	}
}

/*---------------------------------------------------------------------------
** nv_WriteOpenWithRange()
**---------------------------------------------------------------------------
*/
void	nv_WriteOpenWithRange( NV_ReqTrrblType *psTrrbl )
{
	MS_StartWithRangeType	sMsStartWithRange;
	MS_AreaType 			sMsArea;

	NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_START );
	sMsStartWithRange.nArea = psTrrbl->nArea;
	sMsStartWithRange.lSize = ( psTrrbl->lSize << 1 ) + sizeof( UINT32 );
	if( ( psTrrbl->eStatus = NA_MsOpenWithRangeWait( &sMsStartWithRange ) ) == NA_SUCCESS )
	{
		nv_s.lWriteSize 	= 0;
		nv_s.lWriteOffset	= sizeof( UINT32 );
		return;
	}
	if( psTrrbl->eStatus == NA_UNSUPPORTED_REQUEST )
	{
		sMsArea.nArea = psTrrbl->nArea;
		if( ( psTrrbl->eStatus = NA_MsOpenWait( &sMsArea ) ) == NA_SUCCESS )
		{
			nv_s.lWriteSize 	= 0;
			nv_s.lWriteOffset	= sizeof( UINT32 );
			return;
		}
	}
	NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_WRITE_ERROR, (UINT16)psTrrbl->eStatus );
	NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_STOP );
	return;
}

/*---------------------------------------------------------------------------
** nv_Clear()
**---------------------------------------------------------------------------
*/
void	nv_Clear( NV_ReqTrrblType *psTrrbl )
{
	MS_AreaType sMsArea;

	NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_START );
	sMsArea.nArea = psTrrbl->nArea;
	if( ( psTrrbl->eStatus = NA_MsClearParamWait( &sMsArea ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( psTrrbl->nArea, MEM_WRITE_ERROR, (UINT16)psTrrbl->eStatus );
	}
	else
	{
		NA_NvUpdateIndiNonWait( psTrrbl->nArea );
	}
	NA_NvAccessStsIndiNonWait( psTrrbl->nArea, NV_WT_STOP );
}

/*---------------------------------------------------------------------------
** nv_DirectWrite()
**---------------------------------------------------------------------------
*/
void	nv_DirectWrite( NV_ReqTrrblType *psTrrbl )
{
	nv_WriteOpen( psTrrbl );
	if( psTrrbl->eStatus != NA_SUCCESS )
	{
		return;
	}
	nv_WriteData( psTrrbl );
	if( psTrrbl->eStatus != NA_SUCCESS )
	{
		return;
	}
	nv_WriteClose( psTrrbl );
}

/*---------------------------------------------------------------------------
** nv_DirectCheckIdWrite()
**---------------------------------------------------------------------------
*/
void	nv_DirectCheckIdWrite( NV_ReqTrrblType *psTrrbl )
{
	nv_WriteOpen( psTrrbl );
	if( psTrrbl->eStatus != NA_SUCCESS )
	{
		return;
	}
	nv_WriteCheckId( psTrrbl );
	if( psTrrbl->eStatus != NA_SUCCESS )
	{
		return;
	}
	nv_WriteData( psTrrbl );
	if( psTrrbl->eStatus != NA_SUCCESS )
	{
		return;
	}
	nv_WriteClose( psTrrbl );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** NV_FlashDirectRead
**---------------------------------------------------------------------------
*/
BOOL8	NV_FlashDirectRead( UINT16 *pDes, NvParamIdType nArea, UINT32 lReadSize )
{
	MS_SumCheckType 	sMsSumCheck;
	MS_ReadWriteType	sMsReadWriteType;
	StatusType			eStatus;

	sMsSumCheck.nArea = nArea;
	if( ( eStatus = NA_MsSumCheckWait( &sMsSumCheck ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, (UINT16)eStatus );
		return( FALSE );
	}
	else
	{
		if( sMsSumCheck.iResult != MS_SUM_CHECK_RESULT_OK )
		{
			NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, sMsSumCheck.iResult );
			return( FALSE );
		}
	}
	sMsReadWriteType.nArea		= nArea;
	sMsReadWriteType.lSize		= lReadSize << 1;
	sMsReadWriteType.lOffset	= sizeof( UINT32 );
	sMsReadWriteType.piBuffer	= pDes;
	if( ( eStatus = NA_MsReadDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, (UINT16)eStatus );
		return( FALSE );
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** NV_FlashDirectReadIdCheck
**---------------------------------------------------------------------------
*/
BOOL8	NV_FlashDirectReadIdCheck( UINT16 *pDes, NvParamIdType nArea )
{
	MS_SumCheckType 	sMsSumCheck;
	MS_ReadWriteType	sMsReadWriteType;
	UINT32				lReadSize;
	UINT32				lReadId;
	StatusType			eStatus;

	sMsSumCheck.nArea = nArea;
	if( ( eStatus = NA_MsSumCheckWait( &sMsSumCheck ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, (UINT16)eStatus );
		return( FALSE );
	}
	else
	{
		if( sMsSumCheck.iResult != MS_SUM_CHECK_RESULT_OK )
		{
			NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, sMsSumCheck.iResult );
			return( FALSE );
		}
	}
	sMsReadWriteType.nArea		= nArea;
	sMsReadWriteType.lSize		= sizeof( UINT32 );
	sMsReadWriteType.lOffset	= 0;
	sMsReadWriteType.piBuffer	= (UINT16 *)&lReadSize;
	if( ( eStatus = NA_MsReadDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, (UINT16)eStatus );
		return( FALSE );
	}
	if( lReadSize <= ( sizeof( UINT32 ) >> 1 ) )
	{
		NA_NvParamErrorIndiNonWait( nArea );
		return( FALSE );
	}
	sMsReadWriteType.nArea		= nArea;
	sMsReadWriteType.lSize		= sizeof( UINT32 );
	sMsReadWriteType.lOffset	= sizeof( UINT32 );
	sMsReadWriteType.piBuffer	= (UINT16 *)&lReadId;
	if( ( eStatus = NA_MsReadDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, (UINT16)eStatus );
		return( FALSE );
	}
	if( lReadId != nv_ParamCheckId[ nArea ] )
	{
		NA_NvParamErrorIndiNonWait( nArea );
		return( FALSE );
	}
	lReadSize -= sizeof( UINT32 ) >> 1;
	sMsReadWriteType.nArea		= nArea;
	sMsReadWriteType.lSize		= lReadSize << 1;
	sMsReadWriteType.lOffset	= sizeof( UINT32 ) << 1;
	sMsReadWriteType.piBuffer	= pDes;
	if( ( eStatus = NA_MsReadDataWait( &sMsReadWriteType ) ) != NA_SUCCESS )
	{
		NA_NvStorageStsIndiNonWait( nArea, MEM_READ_ERROR, (UINT16)eStatus );
		return( FALSE );
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** NV_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	NV_ObjectTask( TASKPARAM )
{
	nv_TrrblType	upsTrrbl;

	while( 1 )
	{
		GS_MeasurePoint( CIP_TID_NV, 0xFF );
#ifdef NB_V1
		upsTrrbl.Generic = (GS_TrrblType*)GS_TakeMsgQueue( NV_xQid );
#else
		upsTrrbl.Generic = GS_TakeMsgQueue( NV_xQid );
#endif
		GS_MeasurePoint( CIP_TID_NV, 0x00 );

		switch( upsTrrbl.Generic->eRequest )
		{
			case TREQ_NV_FIND_DATA:
				nv_FindData( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_READ_CHECK_ID:
				nv_ReadCheckId( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_READ_DATA:
				nv_ReadData( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_WRITE_CLOSE:
				nv_WriteClose( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_WRITE_DATA:
				nv_WriteData( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_WRITE_CHECK_ID:
				nv_WriteCheckId( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_WRITE_OPEN:
				nv_WriteOpen( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_WRITE_OPEN_WITH_RANGE:
				nv_WriteOpenWithRange( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_CLEAR:
				nv_Clear( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_MAC_DOWNLOAD:
			case TREQ_NV_DIRECT_CHECKID_WRITE:
				nv_DirectCheckIdWrite( upsTrrbl.ReqTrrbl );
				break;

			case TREQ_NV_DIRECT_WRITE:
				nv_DirectWrite( upsTrrbl.ReqTrrbl );
				break;
		}
		/*
		** Done processing. Return the tribble with the success/failure status.
		*/
		GS_ReturnTrrbl( upsTrrbl.Generic );
	}
}

/*---------------------------------------------------------------------------
** NV_Init()
**---------------------------------------------------------------------------
*/
void	NV_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; nv_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &nv_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the event.
			*/
			for( i = 0 ; nv_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( nv_EventSeed[ i ].xEid, nv_EventSeed[ i ].pName );
				AB_Wdt();
			}
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; nv_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( nv_SemaphoreSeed[ i ].xSid, nv_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			NV_xQid = GS_NewTskMsg( CIP_TID_NV, CIP_EID_NV_QUEUE );
			break;

		case AB_START_TASK:
			for( i = 0 ; nv_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &nv_TaskSeed[ i ], NULL );
				AB_Wdt();
			}
			break;
	}
}

