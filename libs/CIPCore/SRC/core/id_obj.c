/****************************************************************************
**
** File Name
** ---------
**
** ID_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the Identity Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h"         /* basic services API public interfaces            */
#include "gs.h"         /* General Services                                */
#include "cb.h"         /* ComBuf support                                  */
#include "ci.h"         /* General ControlNet definitions                  */
#include "cd.h"         /* Communications Device public interfaces         */
#include "mr.h"         /* Message Router public interfaces                */

#ifdef  BF_USE_SERVICE
#include "bf.h"         /* Buffer fragment mapper interface                */
#endif

#include "cm.h"         /* Connection Manager public interfaces            */
#include "um.h"         /* UCMM interfaces (for rx packet pre-routing)     */
#include "nv.h"         /* Non-Volatile object public interfaces           */

#ifdef  TN_USE_SERVICE
#include "tn.h"         /* Tag name server Object public interfaces        */
#endif

#include "na.h"         /* CIP application public interface                */
#include "id.h"         /* Identity Object public interfaces               */

#ifdef CD_SM_OBJECTS
#include "cn.h"         /* ControlNet object specific                      */
#include "sm.h"         /* SMAC ASIC public interfaces                     */
#include "kp.h"         /* Keeper Object public services                   */
#endif

#ifdef CD_PC_OBJECTS
#include "pc.h"         /* PC21Bus Backplane public interfaces             */
#endif

#include "id_obj.h"     /* Identity Object private interfaces              */

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

#include <stdio.h>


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
extern BOOL8 seq_eq ;
#endif

GS_MsgQueueType     ID_xQid;
#ifdef ID_USE_SET_SERVICE
id_ReqSaveType      id_ReqSave;
#endif
ID_InternalAttrType ID_CurrentSts;




/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
id_StateType                    id_eState = ID_INITIAL;

#ifdef ID_USE_SEMAPHORE
id_SemaphoreType                id_Semaphore;
GS_TimerType                    id_SemTimer;
BOOL8                           id_SemTimerActive = FALSE;
UINT32                          id_SemSysTime;

const   id_SemaphoreType        id_SemDefault =
{
    { 0, { 0, 0, 0, 0 }, }, 0
};
#endif

UINT32                          id_dm2;
ID_InternalAttrType             id_NVParam;
#ifdef ID_USE_SET_SERVICE
ID_InternalAttrType             id_write_buff;
#endif


/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const   GS_TaskSeedType         id_TaskSeed[] =
{
    { CIP_TID_ID,   (GS_TaskFuncType)ID_ObjectTask, CIP_PRI_ID, CIP_STK_ID, "CIP_ID_TASK"   },
    { GS_TID_NULL,  NULL, 0, 0, ""                                                  }
};
*/
GS_TaskSeedType         id_TaskSeed[] =
{
    { CIP_TID_ID,   (GS_TaskFuncType)ID_ObjectTask, 0,          CIP_STK_ID, "CIP_ID_TASK"   },
    { GS_TID_NULL,  NULL, 0, 0, ""                                                  }
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const   GS_EventSeedType        id_EventSeed[] =
{
    { CIP_EID_ID_QUEUE,         "CIP_ID_QUEUE_Event"        },
    { GS_EID_NULL,  ""  }
};

const UINT8     ID_ClassName[] = "Identity";

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
#if ID_USE_SET_SERVICE
/*---------------------------------------------------------------------------
** id_ProcessNvRet()
**---------------------------------------------------------------------------
*/
void    id_ProcessNvRet( NV_ReqTrrblType *pTrrbl )
{
    StatusType  eStatus;
    UINT16      iStatus;

    eStatus = pTrrbl->eStatus;
    GS_DeleteTrrbl( pTrrbl );

    if( id_ReqSave.psTrrbl == NULL )
    {
        return;
    }
    if( eStatus == NA_SUCCESS )
    {
        iStatus = CI_GRC_SUCCESS;
    }
    else
    {
        iStatus = CI_GRC_DATA_WRITE_FAILURE;
    }
    CB_ClearComBuf( id_ReqSave.pComBuf );
    CI_PrependReplyHeader( id_ReqSave.pComBuf, id_ReqSave.bService, (UINT8)iStatus );
    GS_ReturnTrrblCombuf( id_ReqSave.psTrrbl );
    id_ReqSave.psTrrbl = NULL;
}
#endif

/*---------------------------------------------------------------------------
** id_ProcessClassGetAttrAll()
**---------------------------------------------------------------------------
*/
UINT16  id_ProcessClassGetAttrAll( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType           *pComBuf;
    CB_ComBufType           *pComBufNew;
    CI_IoiType              *pIOI;
    ID_LeClassAttributeType *pLeCAttrib;

    pComBuf = pTrrbl->pComBuf;
    pIOI    = CB_GetDataPtrComBuf( pComBuf );
    if( pIOI->bIoiSize != 0 )
    {
        return( CI_GRC_BAD_PATH );
    }
    if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( ID_LeClassAttributeType ) ) ) == NULL )
    {
        return( CI_GRC_NO_RESOURCE );
    }
    pTrrbl->pComBuf = pComBufNew;
    CB_ExpandComBuf( pComBufNew, sizeof( ID_LeClassAttributeType ) );
    pLeCAttrib = (ID_LeClassAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
    pLeCAttrib->iLeRevision        = UC_iTOiLe( ID_REVISION );
    pLeCAttrib->iLeMaxInstance     = UC_iTOiLe( 1 );
    pLeCAttrib->iLeNumberOfInstances     = 0;
    pLeCAttrib->iLeOptionalAttributeList = 0;

    CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_ALL, CI_GRC_SUCCESS );
    return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** id_ProcessClassGetAttrSingle()
**---------------------------------------------------------------------------
*/
UINT16  id_ProcessClassGetAttrSingle( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType   *pComBuf;
    CB_ComBufType   *pComBufNew;
    CI_IoiType      *pIOI;
    UINT16          iAttribute;
    UINT16          iGrc;

    pComBuf = pTrrbl->pComBuf;
    if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
    {
        return( iGrc );
    }
    pIOI    = CB_GetDataPtrComBuf( pComBuf );
    if( pIOI->bIoiSize != 0 )
    {
        return( CI_GRC_BAD_PATH );
    }
    switch( iAttribute )
    {
        case ID_CA_REVISION:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( ID_REVISION ) );
            break;

        case ID_CA_MAX_INSTANCE:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( 1 ) );
            break;

        default:
            return( CI_GRC_UNDEFINED_ATTR );
    }
    CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
    return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** id_ProcessClassGetRevision()
**---------------------------------------------------------------------------
*/
UINT16  id_ProcessClassGetRevision( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType           *pComBuf;
    CB_ComBufType           *pComBufNew;
    CI_IoiType              *pIOI;
    UINT16                  iReqSize;
    UINT8                   *pDat;
    UINT16                  i;
    DV_RevisionRequestType  sDvRevisionRequest;

    pComBuf = pTrrbl->pComBuf;
    pIOI    = CB_GetDataPtrComBuf( pComBuf );
    /*
    ** If there is anything remaining in the IOI, we have a problem.
    */
    if( pIOI->bIoiSize != 0 )
    {
        return( CI_GRC_BAD_PATH );
    }
    CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
    iReqSize    = CB_GetDataSizeComBuf( pComBuf );
    pDat        = CB_GetDataPtrComBuf( pComBuf );
    if( iReqSize == 0 )
    {
        if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + ( sizeof( DV_RevisionRequestType ) * ID_INDEX_REVISION_COUNT ) ) ) == NULL )
        {
            return( CI_GRC_NO_RESOURCE );
        }
        pTrrbl->pComBuf = pComBufNew;
        for( i = ID_INDEX_REVISION_COUNT ; i > 0 ; i-- )
        {
            if( !NA_DevRevisionGet( i, &sDvRevisionRequest ) )
            {
                sDvRevisionRequest.bMajorRevision = 0xff;
                sDvRevisionRequest.bMinorRevision = 0xff;
            }
            CB_PrependComBuf( pComBufNew, &sDvRevisionRequest, sizeof( DV_RevisionRequestType ) );
        }
    }
    else
    {
        if( iReqSize > sizeof( UINT16 ) )
        {
            return( CI_GRC_CONFIG_TOO_BIG );
        }
        if( iReqSize < sizeof( UINT16 ) )
        {
            return( CI_GRC_CONFIG_TOO_SMALL );
        }
        i = UC_iTOiLe( *(UINT16 *)pDat );
        if( ( i < 1 )||( i > ID_INDEX_REVISION_COUNT ) )
        {
            return( CI_GRC_BAD_DATA );
        }
        if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( DV_RevisionRequestType ) ) ) == NULL )
        {
            return( CI_GRC_NO_RESOURCE );
        }
        pTrrbl->pComBuf = pComBufNew;
        if( !NA_DevRevisionGet( i, &sDvRevisionRequest ) )
        {
            sDvRevisionRequest.bMajorRevision = 0xff;
            sDvRevisionRequest.bMinorRevision = 0xff;
        }
        CB_PrependComBuf( pComBufNew, &sDvRevisionRequest, sizeof( DV_RevisionRequestType ) );
    }
    CI_PrependReplyHeader( pComBufNew, ID_SC_GET_REVISION, CI_GRC_SUCCESS );
    return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** id_ProcessClassRequest()
**---------------------------------------------------------------------------
*/
void id_ProcessClassRequest( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType   *pComBuf;
    CI_IoiType      *pIOI;
    UINT8           bService;
    UINT16          iGrc;

    /*
    ** Valid tribble/combuf. Pull out the essential information.
    */
    pComBuf   = pTrrbl->pComBuf;
    pIOI      = CB_GetDataPtrComBuf( pComBuf );
    bService  = pIOI->bService;
    /*
    ** Class request. Get attribute all is the only thing supported.
    */
    switch( bService )
    {
        case CI_SC_GET_ATTR_ALL:
            if( ( iGrc = id_ProcessClassGetAttrAll( pTrrbl ) ) == CI_GRC_SUCCESS )
            {
                return;
            }
            break;

        case CI_SC_GET_ATTR_SINGLE:
            if( ( iGrc = id_ProcessClassGetAttrSingle( pTrrbl ) ) == CI_GRC_SUCCESS )
            {
                return;
            }
            break;

        case ID_SC_GET_REVISION:
            if( ( iGrc = id_ProcessClassGetRevision( pTrrbl ) ) == CI_GRC_SUCCESS )
            {
                return;
            }
            break;

        default:
            /*
            ** Unsupported request code. Return a bad reply header only.
            */
            iGrc = CI_GRC_BAD_SERVICE;
            break;
    }
    CB_ClearComBuf( pComBuf );
    CI_PrependReplyHeader( pComBuf, bService, (UINT8)iGrc );
}

/*---------------------------------------------------------------------------
** id_SemaphoreGetAttr()
**---------------------------------------------------------------------------
*/
#ifdef ID_USE_SEMAPHORE
void    id_SemaphoreGetAttr( CB_ComBufType *pComBuf )
{
    UINT16  iTime;
    UINT32  lSysTime;
    UINT32  lDelta;

    if( ( iTime = id_Semaphore.iTime ) != 0 )
    {
        lSysTime = GS_GetSystemCount();
        if( lSysTime >= id_SemSysTime )
        {
            lDelta = lSysTime - id_SemSysTime;
        }
        else
        {
            lDelta = ( ( 0xFFFFFFFF - id_SemSysTime ) + 1 ) + lSysTime;
        }
        if( iTime > ( UINT16 )lDelta )
        {
            iTime -= ( UINT16 )lDelta;
        }
        else
        {
            iTime = 1;
        }
        id_Semaphore.iTime = iTime;
        id_SemSysTime = GS_GetSystemCount();
    }
    CB_PreSetComBufWord( pComBuf, UC_iTOiLe( iTime ) );
    CB_PrependComBuf( pComBuf, (UINT8 *)&id_Semaphore.sClientKey, sizeof( id_ClientKeyType ) );
}
#endif

/*---------------------------------------------------------------------------
** id_ProcessInstanceGetAttrAll()
**---------------------------------------------------------------------------
*/
UINT16  id_ProcessInstanceGetAttrAll( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType               *pComBuf;
    CB_ComBufType               *pComBufNew;
    CI_IoiType                  *pIOI;
    UINT16                      iDevStatus;
    ID_LeInstanceAttributeType  *pLeIAttrib;

    pComBuf = pTrrbl->pComBuf;
    pIOI    = CB_GetDataPtrComBuf( pComBuf );
    /*
    ** If there is anything remaining in the IOI, we have a problem.
    */
    if( pIOI->bIoiSize != 0 )
    {
        return( CI_GRC_BAD_PATH );
    }
    /*
    ** Attempt to get a combuf big enough for the attribute data.
    ** Reply with an error if we fail.
    ** Connect the new combuf to the request tribble if we succeed.
    */
    if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( ID_LeInstanceAttributeType ) + ID_CurrentSts.bProductNameLength + 1 ) ) == NULL )
    {
        return( CI_GRC_NO_RESOURCE );
    }

	iDevStatus = NA_DevStsGet();
	iDevStatus = iDevStatus & ( ~ID_STATUS_OWNED_MASK );

    if( CM_ServerConnection() )
    {
        iDevStatus |= ID_STATUS_OWNED;
    }
    pTrrbl->pComBuf = pComBufNew;
    /*
    ** Copy the product name and size into the combuf.
    */
    CB_PrependComBuf( pComBufNew, &ID_CurrentSts.abProductName[ 0 ], ID_CurrentSts.bProductNameLength );
    CB_PreSetComBuf( pComBufNew, ID_CurrentSts.bProductNameLength );
    CB_WordAlignComBuf( pComBufNew, TRUE );
    /*
    ** Make enough extra room in the combuf for the rest of the reply.
    ** If we have a brain dead bus unit, insure that the start of
    ** the reply structure is word aligned. (no-op for good CPUs)
    */
    CB_ExpandComBuf( pComBufNew, sizeof( ID_LeInstanceAttributeType ) );
    /*
    ** Fill in the remainder of the instance attributes.
    ** Then prepend a reply header.
    */
    pLeIAttrib = CB_GetDataPtrComBuf( pComBufNew );

    pLeIAttrib->iLeVendor          = UC_iTOiLe( ID_CurrentSts.iVendor );
    pLeIAttrib->iLeProductType     = UC_iTOiLe( ID_CurrentSts.iProductType );
    pLeIAttrib->bMajorRevision     = ID_CurrentSts.bMajorRevision;
    pLeIAttrib->bMinorRevision     = ID_CurrentSts.bMinorRevision;
    pLeIAttrib->iLeStatus          = UC_iTOiLe( iDevStatus );
    UC_bTObLongSwap( &pLeIAttrib->lLeSerialNumber[ 0 ], &ID_CurrentSts.lSerialNumber[ 0 ] );
    pLeIAttrib->iLeProductCode     = UC_iTOiLe( ID_CurrentSts.iProductCode );

    CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_ALL, CI_GRC_SUCCESS );
    return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** id_ProcessInstanceGetAttrSingle()
**---------------------------------------------------------------------------
*/
UINT16  id_ProcessInstanceGetAttrSingle( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType   *pComBuf;
    CB_ComBufType   *pComBufNew;
    CI_IoiType      *pIOI;
    UINT16          iDevStatus = 0;
    UINT16          iGrc;
    UINT16          iAttribute;
    UINT8           lLeSerialNumber[ 4 ];
//================================================================
// NSV3 Porting : Static variable for prev attribute value
//================================================================
#if 1
    static UINT16 	prev_attr;
#endif

    pComBuf = pTrrbl->pComBuf;

    if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
    {
        return( iGrc );
    }

    pIOI = CB_GetDataPtrComBuf( pComBuf );
    if( pIOI->bIoiSize != 0 )
    {
    }

//================================================================
// NSV3 Porting : change for same sequence count response
//================================================================
#if 1
    if(seq_eq ){
    	iAttribute= prev_attr;
 //   	seq_eq = FALSE;			// Sequence count if same as previous respond prev attribute value
    }

    prev_attr=iAttribute;
#endif


    switch( iAttribute )
    {
        case ID_IA_VENDOR_ID:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( ID_CurrentSts.iVendor ) );
            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );

        case ID_IA_DEVICE_TYPE:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( ID_CurrentSts.iProductType ) );
            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );

        case ID_IA_PRODUCT_CODE:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( ID_CurrentSts.iProductCode ) );
            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );

        case ID_IA_REVISION:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT8 ) + sizeof( UINT8 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PreSetComBuf( pComBufNew, ID_CurrentSts.bMinorRevision );
            CB_PreSetComBuf( pComBufNew, ID_CurrentSts.bMajorRevision );
            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );

        case ID_IA_STATUS:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;

            iDevStatus = NA_DevStsGet();
            iDevStatus = iDevStatus & ( ~ID_STATUS_OWNED_MASK );

            if( CM_ServerConnection() )
            {
                iDevStatus |= ID_STATUS_OWNED;
            }
            CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( iDevStatus ) );
            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );

        case ID_IA_SERIAL_NUMBER:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT32 ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            UC_bTObLongSwap( &lLeSerialNumber[ 0 ], &ID_CurrentSts.lSerialNumber[ 0 ] );
            CB_PrependComBuf( pComBufNew, &lLeSerialNumber[ 0 ], sizeof( UINT32 ) );

//            CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( ID_CurrentSts.iVendor ) );
//            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );

           CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );

        case ID_IA_PRODUCT_NAME:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT8 ) + ID_CurrentSts.bProductNameLength ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PrependComBuf( pComBufNew, &ID_CurrentSts.abProductName[ 0 ], ID_CurrentSts.bProductNameLength );
            CB_PreSetComBuf( pComBufNew, ID_CurrentSts.bProductNameLength );
            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );
#ifdef ID_USE_SEMAPHORE
        case ID_IA_SEMAPHORE:
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( id_SemaphoreType ) ) ) == NULL )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            pTrrbl->pComBuf = pComBufNew;
            id_SemaphoreGetAttr( pComBufNew );
            CI_PrependReplyHeader( pComBufNew, CI_SC_GET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );
#endif
        default:
            return( CI_GRC_UNDEFINED_ATTR );
    }
}

/*---------------------------------------------------------------------------
** id_ProcessInstanceSetAttrSingle()
**---------------------------------------------------------------------------
*/
UINT16  id_ProcessInstanceSetAttrSingle( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType       *pComBuf;
	CI_IoiType          *pIOI;
	UINT16              iGrc;
	UINT16              iAttribute;
#ifdef ID_USE_SEMAPHORE
	UINT16              iReqSize;
	UINT16              iTime;
	id_SemaphoreType    *pReqSemaphore;
#endif

    pComBuf = pTrrbl->pComBuf;
    if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
    {
        return( iGrc );
    }
    pIOI = CB_GetDataPtrComBuf( pComBuf );
    if( pIOI->bIoiSize != 0 )
    {
        return( CI_GRC_BAD_PATH );
    }
    CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
    switch( iAttribute )
    {
#ifdef ID_USE_SEMAPHORE
        case ID_IA_SEMAPHORE:
            iReqSize = CB_GetDataSizeComBuf( pComBuf );
            if( iReqSize < sizeof( id_SemaphoreType ) )
            {
                return( CI_GRC_CONFIG_TOO_SMALL );
            }
            if( iReqSize > sizeof( id_SemaphoreType ) )
            {
                return( CI_GRC_CONFIG_TOO_BIG );
            }
            pReqSemaphore = (id_SemaphoreType *)CB_GetDataPtrComBuf( pComBuf );
            iTime = UC_iTOiLe( pReqSemaphore->iTime );
            if( ( iTime < ID_SEMAPHORE_MIN_TIME )||( iTime > ID_SEMAPHORE_MAX_TIME ) )
            {
                return( CI_GRC_BAD_ATTR_DATA );
            }
            if( !NA_DvConfigCheckWait( 0 ) )
            {
                return( CI_GRC_DEV_IN_WRONG_STATE );
            }
            if( ( id_Semaphore.iTime ) &&
                ( !UC_CompareMemWords( (UINT16 *)&id_Semaphore.sClientKey, (UINT16 *)&pReqSemaphore->sClientKey, sizeof( id_ClientKeyType ) >> 1 ) ) )
            {
                return( CI_GRC_NO_RESOURCE );
            }
            if( iTime != 0 )
            {
                id_Semaphore.sClientKey     = pReqSemaphore->sClientKey;
                id_Semaphore.iTime          = iTime;
                id_SemTimerActive           = TRUE;
                GS_ReloadBitMsgTimer( id_SemTimer, ( GS_MSecType )iTime );
                id_SemSysTime = GS_GetSystemCount();
            }
            else
            {
                id_Semaphore        = id_SemDefault;
                id_SemTimerActive   = FALSE;
                GS_StopBitMsgTimer( id_SemTimer );
            }
            CB_ClearComBuf( pComBuf );
            CI_PrependReplyHeader( pComBuf, CI_SC_SET_ATTR_SINGLE, CI_GRC_SUCCESS );
            return( CI_GRC_SUCCESS );
#endif
        case ID_IA_VENDOR_ID:
        case ID_IA_DEVICE_TYPE:
        case ID_IA_PRODUCT_CODE:
        case ID_IA_REVISION:
        case ID_IA_STATUS:
        case ID_IA_SERIAL_NUMBER:
        case ID_IA_PRODUCT_NAME:
            return( CI_GRC_ATTR_NOT_SETTABLE );

        default:
            return( CI_GRC_UNDEFINED_ATTR );
    }
}

/*---------------------------------------------------------------------------
** id_ProcessInstanceRequest()
**---------------------------------------------------------------------------
*/
BOOL8   id_ProcessInstanceRequest( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType       *pComBuf;
    CI_IoiType          *pIOI;
    UINT8               bService;
    UINT16              iGrc;
    DV_ResetRequestType sDvResetRequest;
    UINT16              iReqSize;

    /*
    ** Valid tribble/combuf. Pull out the essential information.
    */
    pComBuf   = pTrrbl->pComBuf;
    pIOI      = CB_GetDataPtrComBuf( pComBuf );
    bService  = pIOI->bService;
    /*
    ** Process per the service code.
    */
    switch( bService )
    {
        case CI_SC_GET_ATTR_ALL:
            if( ( iGrc = id_ProcessInstanceGetAttrAll( pTrrbl ) ) == CI_GRC_SUCCESS )
            {
                return( FALSE );
            }
            break;

        case CI_SC_GET_ATTR_SINGLE:
            if( ( iGrc = id_ProcessInstanceGetAttrSingle( pTrrbl ) ) == CI_GRC_SUCCESS )
            {
                return( FALSE );
            }
            break;

        case CI_SC_SET_ATTR_SINGLE:
            if( ( iGrc = id_ProcessInstanceSetAttrSingle( pTrrbl ) ) == CI_GRC_SUCCESS )
            {
                return( FALSE );
            }
            break;

        case CI_SC_RESET:
            if( pIOI->bIoiSize != 0 )
            {
                iGrc = CI_GRC_BAD_PATH;
                break;
            }
            CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
            iReqSize = CB_GetDataSizeComBuf( pComBuf );
            if( iReqSize > sizeof( UINT8 ) )
            {
                iGrc = CI_GRC_CONFIG_TOO_BIG;
                break;
            }
            /*
            ** Grab the parameter to determine the type of reset asked for.
            ** 0 = Power on reset.
            ** 1 = Set configuration to factory settings then power on reset.
            */
            if( iReqSize )
            {
                sDvResetRequest.fDefaultParam = *(BOOL8 *)( CB_GetDataPtrComBuf( pComBuf ) );
                if( ( ( UINT8 )sDvResetRequest.fDefaultParam != 0 ) && ( ( UINT8 )sDvResetRequest.fDefaultParam != 1 ) )
                {
                    iGrc = CI_GRC_BAD_DATA;
                    break;
                }
            }
            else
            {
                sDvResetRequest.fDefaultParam = 0;
            }
            if( id_eState == ID_RESET )
            {
                iGrc = CI_GRC_ALREADY_IN_MODE;
                break;
            }
            /*
            ** Are we allowed to reset service ?
            */
            if( ( !NA_ServiceRegistCheck( ASID_DV_RESET ) ) || ( !NA_ServiceRegistCheck( ASID_DV_RESET_CHECK ) ) )
            {
                iGrc = CI_GRC_DEV_IN_WRONG_STATE;
                break;
            }
            if( NA_DvResetCheckWait( &sDvResetRequest ) != NA_SUCCESS )
            {
//=========================================================================                
// [NSV3 Porting] Changes for identitiy object error code 				
//=========================================================================
#if 1
				
				if( ( UINT8 )sDvResetRequest.fDefaultParam == 1)
            	{
            		iGrc = 0x20;
            		break;
            	}
#endif				
				iGrc = CI_GRC_DEV_IN_WRONG_STATE;
			
			break;
            }
            /*
            ** Return an OK reply, wait a bit to let the reply go out.
            */
            CB_ClearComBuf( pComBuf );
            CI_PrependReplyHeader( pComBuf, bService, CI_GRC_SUCCESS );
            GS_ReturnTrrblCombuf( pTrrbl );

            GS_DelayTask( CD_p[ CD_RESET_WAIT_PORT ].nResetWaitTime );

            NA_DvResetNonWait( &sDvResetRequest );
            id_eState = ID_RESET;
            return( TRUE );

        default:
            /*
            ** Unsupported request code. Return a bad reply header only.
            */
            iGrc = CI_GRC_BAD_SERVICE;
            break;
    }
    /*
    ** Normal, non-reset return.
    */
    CB_ClearComBuf( pComBuf );
    CI_PrependReplyHeader( pComBuf, bService, (UINT8)iGrc );
    return( FALSE );
}

#if ID_USE_SET_SERVICE
/*---------------------------------------------------------------------------
** id_OriginalInstanceRequest()
**---------------------------------------------------------------------------
*/
void    id_OriginalInstanceRequest( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType               *pComBuf;
    CI_IoiType                  *pIOI;
    UINT8                       bService;
    UINT16                      iSize;
    ID_LeInstanceAttributeType  *id_datp;
    UINT8                       product_name_length, *product_namep, *idp;
    UINT16                      iGrc;
    NV_ReqTrrblType             *pIdTrrbl;

    /*
    ** Valid tribble/combuf. Pull out the essential information.
    */
    pComBuf   = pTrrbl->pComBuf;
    pIOI      = CB_GetDataPtrComBuf( pComBuf );
    bService  = pIOI->bService;
    /*
    ** Process per the service code.
    */
    switch( bService )
    {
        case CI_SC_SET_ATTR_ALL:
            /*
            ** If there is anything remaining in the IOI, we have a problem.
            */
            if( pIOI->bIoiSize != 0 )
            {
                iGrc =  CI_GRC_BAD_PATH;
                break;
            }
            CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
            iSize = CB_GetDataSizeComBuf( pComBuf );
            if( iSize < ( sizeof( ID_LeInstanceAttributeType ) + 1 ) )
            {
                iGrc = CI_GRC_CONFIG_TOO_SMALL;
                break;
            }
            idp = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
            id_datp = (ID_LeInstanceAttributeType *)idp;
            idp += sizeof( ID_LeInstanceAttributeType );
            product_name_length = *idp;
            product_namep = idp + 1;
            if( product_name_length > ID_PRODUCT_NAME_MAX )
            {
                iGrc = CI_GRC_CONFIG_TOO_BIG;
                break;
            }
            if( ( id_ReqSave.psTrrbl != NULL ) || ( id_eState != ID_RUN ) )
            {
                iGrc = CI_GRC_BAD_OBJ_MODE;
                break;
            }
            id_write_buff.iVendor               = UC_iTOiLe( id_datp->iLeVendor );
            id_write_buff.iProductType          = UC_iTOiLe( id_datp->iLeProductType );
            id_write_buff.iProductCode          = UC_iTOiLe( id_datp->iLeProductCode );
            id_write_buff.bMajorRevision        = id_datp->bMajorRevision;
            id_write_buff.bMinorRevision        = id_datp->bMinorRevision;
            UC_bTObLongSwap( &id_write_buff.lSerialNumber[ 0 ] , &id_datp->lLeSerialNumber[ 0 ] );
            id_write_buff.bProductNameLength    = product_name_length;
            UC_SetMem( &id_write_buff.abProductName[ 0 ], ' ', ID_PRODUCT_NAME_MAX );
            UC_CopyMem( &id_write_buff.abProductName[ 0 ], product_namep, product_name_length );

            id_ReqSave.psTrrbl      = pTrrbl;
            id_ReqSave.pComBuf      = pComBuf;
            id_ReqSave.bService     = bService;

            GS_GetSemaphore( CIP_SID_NV_RESOURCE );

            pIdTrrbl = GS_NewTrrbl( NV_ReqTrrblType );
            pIdTrrbl->eRequest      = TREQ_NV_DIRECT_WRITE;
            pIdTrrbl->nArea         = NV_PARAM_ID_ID;
            pIdTrrbl->lSize         = sizeof( ID_InternalAttrType ) >> 1;
            pIdTrrbl->lOffset       = 0;
            pIdTrrbl->piBuffer      = (UINT16 *)&id_write_buff;
            pIdTrrbl->xReturnQueue  = ID_xQid;

            GS_PutMsgQueue( NV_xQid, pIdTrrbl );
            return;

        default:
            /*
            ** Unsupported request code. Return a bad reply header only.
            ** Reply error code "Path_Destination_Unknown(0x05)" for Conformance test.
            */
            iGrc = CI_GRC_BAD_CLASS_INSTANCE;
            break;
    }
    CB_ClearComBuf( pComBuf );
    CI_PrependReplyHeader( pComBuf, bService, (UINT8)iGrc );
    GS_ReturnTrrblCombuf( pTrrbl );
}
#endif

/*---------------------------------------------------------------------------
** id_UmDiagnosticRequest()
**---------------------------------------------------------------------------
*/
#ifdef UM_USE_DIAGNOSTIC
void    id_UmDiagnosticRequest( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType   *pComBuf;
    CB_ComBufType   *pComBufNew;
    CI_IoiType      *pIOI;
    UINT8           bService;

    pComBuf   = pTrrbl->pComBuf;
    pIOI      = CB_GetDataPtrComBuf( pComBuf );
    bService  = pIOI->bService;
    switch( bService )
    {
        case CI_SC_GET_ATTR_ALL:
            if( pIOI->bIoiSize != 0 )
            {
                CB_ClearComBuf( pComBuf );
                CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_PATH );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UM_DiagCountType ) ) ) == NULL )
            {
                CB_ClearComBuf( pComBuf );
                CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PrependComBuf( pComBufNew, (UINT8 *)&UM_DiagCount, sizeof( UM_DiagCountType ) );
            CI_PrependReplyHeader( pComBufNew, bService, CI_GRC_SUCCESS );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;

        default:
            CB_ClearComBuf( pComBuf );
            CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_SERVICE );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
    }
}
#endif

/*---------------------------------------------------------------------------
** id_PcDiagnosticRequest()
**---------------------------------------------------------------------------
*/
#ifdef PC_USE_DIAGNOSTIC
void    id_PcDiagnosticRequest( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType   *pComBuf;
    CB_ComBufType   *pComBufNew;
    CI_IoiType      *pIOI;
    UINT8           bService;

    pComBuf   = pTrrbl->pComBuf;
    pIOI      = CB_GetDataPtrComBuf( pComBuf );
    bService  = pIOI->bService;
    switch( bService )
    {
        case CI_SC_GET_ATTR_ALL:
            if( pIOI->bIoiSize != 0 )
            {
                CB_ClearComBuf( pComBuf );
                CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_PATH );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( PC_DiagCountType ) ) ) == NULL )
            {
                CB_ClearComBuf( pComBuf );
                CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PrependComBuf( pComBufNew, (UINT8 *)&PC_DiagCount, sizeof( PC_DiagCountType ) );
            CI_PrependReplyHeader( pComBufNew, bService, CI_GRC_SUCCESS );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;

        default:
            CB_ClearComBuf( pComBuf );
            CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_SERVICE );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
    }
}
#endif

/*---------------------------------------------------------------------------
** id_SmDiagnosticRequest()
**---------------------------------------------------------------------------
*/
#ifdef SM_USE_DIAGNOSTIC
void    id_SmDiagnosticRequest( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType   *pComBuf;
    CB_ComBufType   *pComBufNew;
    CI_IoiType      *pIOI;
    UINT8           bService;

    pComBuf   = pTrrbl->pComBuf;
    pIOI      = CB_GetDataPtrComBuf( pComBuf );
    bService  = pIOI->bService;
    switch( bService )
    {
        case CI_SC_GET_ATTR_ALL:
            if( pIOI->bIoiSize != 0 )
            {
                CB_ClearComBuf( pComBuf );
                CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_PATH );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( SM_DiagCountType ) ) ) == NULL )
            {
                CB_ClearComBuf( pComBuf );
                CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            pTrrbl->pComBuf = pComBufNew;
            CB_PrependComBuf( pComBufNew, (UINT8 *)&SM_DiagCount, sizeof( SM_DiagCountType ) );
            CI_PrependReplyHeader( pComBufNew, bService, CI_GRC_SUCCESS );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;

        default:
            CB_ClearComBuf( pComBuf );
            CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_SERVICE );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
    }
}
#endif

/*---------------------------------------------------------------------------
** id_SemaphoreTimeOut()
**---------------------------------------------------------------------------
*/
#ifdef ID_USE_SEMAPHORE
void    id_SemaphoreTimeOut( void )
{
    id_Semaphore        = id_SemDefault;
    id_SemTimerActive   = FALSE;
}
#endif

/*---------------------------------------------------------------------------
** id_InitComplete()
**---------------------------------------------------------------------------
*/
void    id_InitComplete( void )
{
    NA_StartCompTrrblType   *pNaStartCompTrrbl;

    pNaStartCompTrrbl = GS_NewTrrbl( NA_StartCompTrrblType );
    pNaStartCompTrrbl->eRequest = TREQ_NA_START_COMPLETE;
    pNaStartCompTrrbl->iFlag    = NA_IWAIT_BIT_ID;
    GS_PutMsgQueue( gSrvObjectTaskQueue, pNaStartCompTrrbl );

    id_eState = ID_RUN;
}

/*---------------------------------------------------------------------------
** id_NVDefaultParamSet()
**---------------------------------------------------------------------------
*/
void    id_NVDefaultParamSet( void )
{
    UC_SetMemWords( (UINT16 *)&id_NVParam, 0, sizeof( ID_InternalAttrType ) >> 1 );

    id_NVParam.iVendor              = ID_DEF_VENDOR;
    id_NVParam.iProductType         = ID_DEF_PRODUCT_TYPE;
    id_NVParam.iProductCode         = ID_DEF_PRODUCT_CODE;
    id_NVParam.bMajorRevision       = ID_DEF_MAJOR_REVISION;
    id_NVParam.bMinorRevision       = ID_DEF_MINOR_REVISION;
    id_NVParam.iReserved1           = 0;
    UC_lTObLong( &id_NVParam.lSerialNumber[ 0 ], ID_DEF_SERIAL_NUMBER );
    id_NVParam.bProductNameLength   = ID_DEF_PRODUCT_NAME_LEN;
    UC_CopyMem( &id_NVParam.abProductName[ 0 ], (UINT8 *)ID_DEF_PRODUCT_NAME, ID_DEF_PRODUCT_NAME_LEN );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
#ifdef  ID_USE_GET_IDENTITY
/*---------------------------------------------------------------------------
** ID_GetIdentity()
**---------------------------------------------------------------------------
*/
UINT16  ID_GetIdentity( UINT8 *pbSet )
{
    ID_LeInstanceAttributeType  *id_datp;
    UINT8                       *pb;
    UINT16                      iDevStatus;

    iDevStatus = NA_DevStsGet();
    iDevStatus = iDevStatus & ( ~ID_STATUS_OWNED_MASK );
    if( CM_ServerConnection() )
    {
        iDevStatus |= ID_STATUS_OWNED;
    }
    id_datp = (ID_LeInstanceAttributeType *)pbSet;
    id_datp->iLeVendor          = UC_iTOiLe( ID_CurrentSts.iVendor );
    id_datp->iLeProductType     = UC_iTOiLe( ID_CurrentSts.iProductType );
    id_datp->iLeProductCode     = UC_iTOiLe( ID_CurrentSts.iProductCode );
    id_datp->bMajorRevision     = ID_CurrentSts.bMajorRevision;
    id_datp->bMinorRevision     = ID_CurrentSts.bMinorRevision;
    id_datp->iLeStatus          = UC_iTOiLe( iDevStatus );
    UC_bTObLongSwap( &id_datp->lLeSerialNumber[ 0 ], &ID_CurrentSts.lSerialNumber[ 0 ] );
    pb = pbSet + sizeof( ID_LeInstanceAttributeType );
    *pb++ = ID_CurrentSts.bProductNameLength;
    UC_CopyMem( pb, &ID_CurrentSts.abProductName[ 0 ], ( UINT16 )ID_CurrentSts.bProductNameLength );
    pb += ID_CurrentSts.bProductNameLength;
    switch( iDevStatus & ID_STATUS_STATE_MASK )
    {
        case ID_STATUS_SELF_TESTING:
            *pb = ID_STATE_DEVICE_SELFTEST;
            break;

        case ID_STATUS_NVS_UPDATE:
        case ID_STATUS_COMM_FAULT:
        case ID_STATUS_AWAIT_CONN:
        case ID_STATUS_NVS_BAD_CONFIG:
        case ID_STATUS_MAJOR_FAULT:
        case ID_STATUS_CONNECTED:
        case ID_STATUS_IDLE:
        case ID_STATUS_IP_ADDRESS:
        case ID_STATUS_IP_ADDRESS_CONFLICT:
            *pb = ID_STATE_OPERATIONAL;
            break;
    }
    if( ( iDevStatus & ID_STATUS_STATE_MASK ) == ID_STATUS_MAJOR_RECOVERABLE_FAULT )
    {
        *pb = ID_STATE_MAJOR_RECOVER_FAULT;
    }
    if( ( iDevStatus & ID_STATUS_STATE_MASK ) == ID_STATUS_MAJOR_UNRECOVERABLE_FAULT )
    {
        *pb = ID_STATE_MAJOR_UNRECOVER_FAULT;
    }
    return( sizeof( ID_LeInstanceAttributeType ) + (UINT16 )ID_CurrentSts.bProductNameLength + 2 );
}
#endif

/*---------------------------------------------------------------------------
** ID_GetProductName()
**---------------------------------------------------------------------------
*/
UINT8   ID_GetProductName( UINT8 *pbName, UINT16 *piNameSize )
{
    if( id_eState < ID_SETUP_PARAM )
    {
        return( CI_GRC_BAD_OBJ_MODE );
    }
    *piNameSize = ( UINT16 )ID_CurrentSts.bProductNameLength;
    UC_CopyMem( pbName, &ID_CurrentSts.abProductName[ 0 ], ( UINT16 )ID_CurrentSts.bProductNameLength );
    return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** ID_GetIdentityInternal()
**---------------------------------------------------------------------------
*/
UINT8   ID_GetIdentityInternal( NA_DiGetIdentityType *pNaDiGetIdentity )
{
    ID_InternalAttrType *pSet;

    if( id_eState < ID_SETUP_PARAM )
    {
        return( CI_GRC_BAD_OBJ_MODE );
    }
    pSet = (ID_InternalAttrType *)pNaDiGetIdentity;
    *pSet = ID_CurrentSts;
    return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** ID_CheckResetState()
**---------------------------------------------------------------------------
*/
BOOL8   ID_CheckResetState( void )
{
    if( id_eState == ID_RESET )
    {
        return( TRUE );
    }
    else
    {
        return( FALSE );
    }
}

/*---------------------------------------------------------------------------
** ID_Init()
**---------------------------------------------------------------------------
*/
void    ID_Init( AB_ParamType nParam )
{
    UINT16  i;

    switch( nParam )
    {
        case AB_CREATE_RESOURCE:
            /*
            ** Create the task.
            */
            for( i = 0 ; id_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
            {
                GS_CreateTask( &id_TaskSeed[ i ] );
                AB_Wdt();
            }
            /*
            ** Create the event.
            */
            for( i = 0 ; id_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
            {
                GS_CreateEvent( id_EventSeed[ i ].xEid, id_EventSeed[ i ].pName );
                AB_Wdt();
            }
            break;

        case AB_INIT_RESOURCE:
            /*
            ** Start out by setting the status to idle and allowing resets.
            */
#if ID_USE_SET_SERVICE
            id_ReqSave.psTrrbl  = NULL;
#endif
#ifdef ID_USE_SEMAPHORE
            id_Semaphore        = id_SemDefault;
            id_SemTimerActive   = FALSE;
#endif
            GS_GetSemaphore( CIP_SID_NV_RESOURCE );
            {
                if( !NV_FlashDirectRead( (UINT16 *)&id_NVParam, NV_PARAM_ID_ID, sizeof( ID_InternalAttrType ) >> 1 ) )
                {
                    NA_NvParamExistIndiNonWait( NV_PARAM_ID_ID, FALSE );
                    id_NVDefaultParamSet();
                }
                else
                {
                    if( id_NVParam.iVendor == 0xFF )
                    {
                        NA_NvParamExistIndiNonWait( NV_PARAM_ID_ID, FALSE );
                        id_NVDefaultParamSet();
                    }
                    else
                    {
                        NA_NvParamExistIndiNonWait( NV_PARAM_ID_ID, TRUE );
                    }
                }
                UC_CopyMemWords( (UINT16 *)&ID_CurrentSts,  (UINT16 *)&id_NVParam, sizeof( ID_InternalAttrType ) >> 1 );
            }
            GS_PutSemaphore( CIP_SID_NV_RESOURCE );
            id_eState = ID_SETUP_PARAM;
            ID_xQid = GS_NewTskMsg( CIP_TID_ID, CIP_EID_ID_QUEUE );
            break;

        case AB_START_TASK:
            for( i = 0 ; id_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
            {
                GS_StartTask( &id_TaskSeed[ i ], NULL );
                AB_Wdt();
            }
            break;
    }
}

/*---------------------------------------------------------------------------
** ID_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN  ID_ObjectTask( TASKPARAM )
{
    CB_ComBufType   *pComBuf;
    CI_IoiType      *pIOI;
    UINT8           bService;
    id_upsTrrblType upsTrrbl;
	FILE *fp;
    /*
    ** Register ourselves with the message router.
    */
    upsTrrbl.Register               = GS_NewTrrbl( MR_RegistrationTrrblType );
    upsTrrbl.Register->eRequest     = TREQ_REGISTER_OBJECT;
    upsTrrbl.Register->iClass       = ID_CLASS_NUMBER;
    upsTrrbl.Register->pParam       = (void *)ID_xQid;
    upsTrrbl.Register->pFunc        = NULL;
    upsTrrbl.Register->iClassNameLength = ID_CLASSNAME_LENGTH;
    upsTrrbl.Register->pClassName       = &ID_ClassName[0];
    GS_PutMsgQueue( MR_xQid, upsTrrbl.Register );

#ifdef ID_USE_SEMAPHORE
    id_SemTimer = GS_NewBitMsgTimer( ID_SEMAPHORE_DEF_TIME, ID_SEMAPHORE_DEF_TIME, ID_xQid, ID_SEMAPHORE_BIT );
#endif

    id_InitComplete();
    /*
    ** Process request tribbles one at a time (in an endless task loop).
    */
    while( 1 )
    {
        /*
        ** Process tribbles one at a time.
        ** Make sure we've gotten an expected tribble.
        */
        GS_MeasurePoint( CIP_TID_ID, 0xFF );
        upsTrrbl.Generic = GS_TakeMsgQueue( ID_xQid );
        GS_MeasurePoint( CIP_TID_ID, 0x00 );

        switch( upsTrrbl.Generic->eRequest )
        {
            case TREQ_BIT_MSG:
#ifdef ID_USE_SEMAPHORE
                if( ( upsTrrbl.BitMsg->iBitMsg & ID_SEMAPHORE_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & ID_SEMAPHORE_BIT ) )
                {
                    id_SemaphoreTimeOut();
                }
#endif
                continue;

            case TREQ_RX_UNSCHEDULED_PACKET:
            case TREQ_MR_UNSCHEDULED_PACKET:
                /*
                ** Unscheduled packet received. Just fall through to the packet processing code.
                */
                switch( upsTrrbl.Packet->iInstance )
                {
                    case 0:
                        id_ProcessClassRequest( upsTrrbl.Packet );
                        GS_ReturnTrrblCombuf( upsTrrbl.Packet );
                        break;

                    case 1:
                        if( !id_ProcessInstanceRequest( upsTrrbl.Packet ) )
                        {
                            GS_ReturnTrrblCombuf( upsTrrbl.Packet );
                        }
                        break;
#if ID_USE_SET_SERVICE
                    case ID_ORIGINAL_INS_NUM:
                        id_OriginalInstanceRequest( upsTrrbl.Packet );
                        break;
#endif
#ifdef UM_USE_DIAGNOSTIC
                    case UM_DIAGNOSTIC_INS_NUM:
                        id_UmDiagnosticRequest( upsTrrbl.Packet );
                        break;
#endif
#ifdef PC_USE_DIAGNOSTIC
                    case PC_DIAGNOSTIC_INS_NUM:
                        id_PcDiagnosticRequest( upsTrrbl.Packet );
                        break;
#endif
#ifdef SM_USE_DIAGNOSTIC
                    case SM_DIAGNOSTIC_INS_NUM:
                        id_SmDiagnosticRequest( upsTrrbl.Packet );
                        break;
#endif
                    default:
                        pComBuf  = upsTrrbl.Packet->pComBuf;
                        pIOI     = CB_GetDataPtrComBuf( pComBuf );
                        bService = pIOI->bService;
                        CB_ClearComBuf( pComBuf );
                        CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_CLASS_INSTANCE );
                        GS_ReturnTrrblCombuf( upsTrrbl.Packet );
                        break;
                }
                break;
#if ID_USE_SET_SERVICE
            case TREQ_NV_DIRECT_WRITE:
                GS_PutSemaphore( CIP_SID_NV_RESOURCE );
                id_ProcessNvRet( upsTrrbl.NvMsg );
                break;
#endif
        }
    }
}

