/****************************************************************************
**
** File Name
** ---------
**
** EV_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the Ethernet non-volatile storage utilities.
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

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */

#include "ev_util.h"

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
ev_ServiceStateType ev_ServiceState[ EV_SRVI_END ] =
{
	{ FALSE, ( UINT16 )ETN_SVCSETTCPIP, 	NULL },
	{ FALSE, ( UINT16 )ETN_SVCCLRTCPIP, 	NULL },
	{ FALSE, ( UINT16 )ETN_SVCSETETHLINK,	NULL },
	{ FALSE, ( UINT16 )ETN_SVCCLRETHLINK,	NULL }
};

const	GS_TaskSeedType 		ev_TaskSeed[] =
{
#ifdef	EN_USE_EV_SERVICE
	{ CIP_TID_EV,	(GS_TaskFuncType)EV_Task,	CIP_PRI_EV, CIP_STK_EV, "CIP_EV_TASK"	},
#endif
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};

const	GS_MsgBoxSeedType		ev_MsgBoxSeed[] =
{
	{ CIP_MID_EV,				"CIP_EV_Mbox"		},
	{ GS_MID_NULL,			""	}
};

const	GS_SemaphoreSeedType	ev_SemaphoreSeed[] =
{
	{ CIP_SID_EV_RESOURCE,	"CIP_EV_RESOURCE_Sem"	},
	{ GS_SID_NULL,			""	}
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** ev_WriteResponse()
**---------------------------------------------------------------------------
*/
void	ev_WriteResponse( ETN_MessageType *ev_msg )
{
	UINT16				iSrvcode;
	UINT16				i;
	ev_ServiceStateType *pServiceState;
	EV_ResTrrblType 	*pEvResTrrbl;

	pServiceState = NULL;
	iSrvcode = ( ev_msg->iSrvcode & ETN_SVCCODEMASK );
	for( i = 0 ; i < ( UINT16 )EV_SRVI_END ; i++ )
	{
		if( ev_ServiceState[ i ].iSrvcode == iSrvcode )
		{
			pServiceState = &ev_ServiceState[ i ];
			break;
		}
	}
	if( pServiceState == NULL )
	{
		return;
	}
	if( !pServiceState->fActive )
	{
		return;
	}
	pEvResTrrbl = GS_NewTrrbl( EV_ResTrrblType );
	pEvResTrrbl->eRequest		= TREQ_EV_RESPONSE;
	pEvResTrrbl->eServiceIndex	= ( ev_ServiceIndexType )i;
	pEvResTrrbl->iRespsts		= ( UINT16 )ev_msg->iRespsts;
	GS_PutMsgQueue( pServiceState->xQueue, pEvResTrrbl );
	pServiceState->fActive	= FALSE;
	return;
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** EV_WriteRequest()
**---------------------------------------------------------------------------
*/
BOOL8	EV_WriteRequest( ev_ServiceIndexType eIndex, void *pData, GS_MsgQueueType xQueue )
{
	ETN_MessageType *ev_msg;

#ifdef LINUX
	//TODO: because GS_GetBlock( &ev_msg, ETN_OSMSGBLOCKID ) is nop.
	ETN_MessageType _ev_msg;
	ev_msg = &_ev_msg;
#endif

	ev_ServiceState[ eIndex ].xQueue	= xQueue;
	ev_ServiceState[ eIndex ].fActive	= TRUE;

	GS_GetBlock( &ev_msg, ETN_OSMSGBLOCKID );
	ev_msg->lMsghead	= 0;
	ev_msg->iDtskid 	= ETN_TSKID_MAIN;
	ev_msg->iDmbxid 	= ETN_MBXID_MAIN;
#ifdef	EN_USE_EV_SERVICE
	ev_msg->iStskid 	= CIP_TID_EV;
#endif
	ev_msg->iSmbxid 	= CIP_MID_EV;
	ev_msg->iSrvcode	= ev_ServiceState[ eIndex ].iSrvcode;
	ev_msg->pParam		= pData;
	if( GS_SendMessage( ev_msg->iDmbxid, ev_msg ) != GS_OK )
	{
		GS_ReleaseBlock( ETN_OSMSGBLOCKID, ev_msg );
		ev_ServiceState[ eIndex ].fActive = FALSE;
		return( FALSE );
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** EV_Task()
**---------------------------------------------------------------------------
*/
TASKRETURN	EV_Task( TASKPARAM )
{
	ETN_MessageType *ev_msg;

	while( 1 )
	{
#ifdef	EN_USE_EV_SERVICE
		GS_MeasurePoint( CIP_TID_EV, 0xFF );
#endif

		GS_ReceiveMessage( &ev_msg, CIP_MID_EV );

#ifdef	EN_USE_EV_SERVICE
		GS_MeasurePoint( CIP_TID_EV, 0x00 );
#endif

		/*
		** command
		*/
		if( !( ev_msg->iSrvcode & ETN_SVCRESFLAG ) )
		{
			GS_ReleaseBlock( ETN_OSMSGBLOCKID, ev_msg );
		}
		/*
		** response
		*/
		else
		{
			ev_WriteResponse( ev_msg );
			GS_ReleaseBlock( ETN_OSMSGBLOCKID, ev_msg );
		}
	}
}

/*---------------------------------------------------------------------------
** EV_Init
**---------------------------------------------------------------------------
*/
void	EV_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; ev_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &ev_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the message box.
			*/
			for( i = 0 ; ev_MsgBoxSeed[ i ].xMid != GS_MID_NULL ; i++ )
			{
				GS_CreateMsgBox( ev_MsgBoxSeed[ i ].xMid, ev_MsgBoxSeed[ i ].pName );
				AB_Wdt();
			}
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; ev_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( ev_SemaphoreSeed[ i ].xSid, ev_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			break;

		case AB_START_TASK:
			for( i = 0 ; ev_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &ev_TaskSeed[ i ], NULL );
				AB_Wdt();
			}
			break;
	}
}

