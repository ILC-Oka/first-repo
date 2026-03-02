/****************************************************************************
**
** File Name
** ---------
**
** CB_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** Communications buffers utilities.
**
** Communications buffers (ComBufs) are a structure with an attached buffer
** that provide a way for headers to be prepended and stripped from a packet
** as it passes through the communications stack without data copies or
** moves.
**
** This source module contains a collection of communication buffers related
** utilities.
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h"         /* basic services API public interfaces            */
#include "gs.h"         /* general services component public interfaces    */
#include "cb.h"         /* communication buffers public interfaces         */

#undef BUILD_DEB

#ifdef BUILD_DEB
#include "def_ini_ext.H"
extern UINT8	*abGsHeapArea;
#define CB_PANIC_CODE 0x12345678

/*extern  UINT8   abGsHeapArea[ GS_TOTAL_HEAP_SIZE ];  */
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** CB_NewComBuf()
**---------------------------------------------------------------------------
*/
CB_ComBufType* CB_NewComBuf( UINT16 iSize )
{
    CB_ComBufType   *pCb;
    UINT16          iCbSize;

#ifdef BUILD_DEB
    if( ( ( iSize + sizeof( CB_ComBufType ) ) > GS_HEAP_MAX_BLK_SIZE )||( iSize == 0 ) )
    {
        NA_Panic( CB_PANIC_CODE, 0x01 );
        return( NULL );
    }
#endif
    /*
    ** Compute total size of combuf (struct & buffer).  Malloc memory for it.
    ** Bail if the allocation failed.
    */
    if( ( pCb = (CB_ComBufType *)GS_Malloc( iSize + sizeof( CB_ComBufType ) ) ) == NULL )
    {
        CHECKPOINT;
        return NULL;
    }
    /*
    ** Grab the actual heap block size from the allocated block.
    **
    ** Initialize the data structure portion of the combuf.
    ** Fill in requested and max buffer sizes (used by CB_TradeForBigger).
    ** Zero the current data size.
    ** Set the data pointer to 1 past the end of the buffer.
    ** Set the use count to unused.
    */
    iCbSize = *( (UINT16*)( pCb ) );

    pCb->iReqSize  = iSize;
    pCb->iBufSize  = iCbSize - sizeof( CB_ComBufType );
    pCb->iDataSize = 0;
    pCb->pData     = (UINT8*)( pCb ) + iCbSize;
    pCb->bUseCount = 1;
    /*
    ** Send back a pointer to the new ComBuf.
    */
    return pCb;
}

/*---------------------------------------------------------------------------
** CB_DeleteComBuf()
**---------------------------------------------------------------------------
*/
void CB_DeleteComBuf( CB_ComBufType* pComBuf )
{
    UINT32  fCritSts;
    fCritSts = GS_EnterCritical();
    {
#ifdef BUILD_DEB
        if( ( (UINT32)pComBuf < (UINT32)&abGsHeapArea[ 0 ] )||
            ( (UINT32)pComBuf > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
        {
            NA_Panic( CB_PANIC_CODE, 0x11 );
            return;
        }
        if( ( (UINT32)pComBuf - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
        {
            NA_Panic( CB_PANIC_CODE, 0x12 );
            return;
        }
        if( !pComBuf->bUseCount )
        {
            NA_Panic( CB_PANIC_CODE, 0x13 );
            return;
        }
        if( (UINT32)pComBuf->pData > ( (UINT32)pComBuf + (UINT32)pComBuf->iBufSize + sizeof( CB_ComBufType ) + 1 ) )
        {
            NA_Panic( CB_PANIC_CODE, 0x14 );
            return;
        }
        if( (UINT32)pComBuf->pData < ( (UINT32)pComBuf + sizeof( CB_ComBufType ) - 1 ) )
        {
            NA_Panic( CB_PANIC_CODE, 0x15 );
            return;
        }
#endif
        if( --( pComBuf->bUseCount ) == 0 )
        {
            GS_FreeCriti( pComBuf );
        }
    }
    GS_ExitCritical( fCritSts );
}
/*---------------------------------------------------------------------------
** CB_AttachComBuf()
**---------------------------------------------------------------------------
*/
void    CB_AttachComBuf( CB_ComBufType *pComBuf )
{
    UINT32  fCritSts;

    fCritSts = GS_EnterCritical();
    {
        (pComBuf)->bUseCount++;
    }
    GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** CB_TradeForBiggerClear()
**---------------------------------------------------------------------------
*/
CB_ComBufType   *CB_TradeForBiggerClear( CB_ComBufType *pComBuf, UINT16 iNewDataSize )
{
    CB_ComBufType   *pComBufNew;

    /*
    ** Allocate new or recycle as appropriate.
    */
    if( iNewDataSize > pComBuf->iBufSize )
    {
        /*
        ** Original is too small. Attempt to allocate a new, bigger combuf.
        ** Toss the original if successful. Clear the original if not.
        */
        if( ( pComBufNew = CB_NewComBuf( iNewDataSize ) ) != NULL )
        {
            CB_DeleteComBuf( pComBuf );
            return( pComBufNew );
        }
        else
        {
            CB_ClearComBuf( pComBuf );
            CHECKPOINT;
            return( NULL );
        }
    }
    /*
    ** Original plenty big enough.
    ** Clear the contents of the original and return it.
    */
    CB_ClearComBuf( pComBuf );
    return( pComBuf );
}

/*---------------------------------------------------------------------------
** CB_TradeCheckEmptySize()
**---------------------------------------------------------------------------
*/
CB_ComBufType   *CB_TradeCheckEmptySize( CB_ComBufType *pComBuf, UINT16 iReqEmptySize )
{
    CB_ComBufType   *pComBufNew;

    if( ( UINT32 )pComBuf->pData - ( ( UINT32 )pComBuf + ( UINT32 )( sizeof( CB_ComBufType ) ) ) < ( UINT32 )iReqEmptySize )
    {
        if( ( pComBufNew = CB_NewComBuf( pComBuf->iDataSize + iReqEmptySize ) ) != NULL )
        {
            CB_PrependComBuf( pComBufNew, pComBuf->pData, pComBuf->iDataSize );
            CB_DeleteComBuf( pComBuf );
            return( pComBufNew );
        }
        else
        {
            CB_ClearComBuf( pComBuf );
            CHECKPOINT;
            return( NULL );
        }
    }
    else
    {
        return( pComBuf );
    }
}

/*---------------------------------------------------------------------------
** CB_TradeCheckBufferSize()
**---------------------------------------------------------------------------
*/
BOOL8   CB_TradeCheckBufferSize( CB_ComBufType **pCB, UINT16 iBufSize )
{
    CB_ComBufType   *pComBufNew;
    CB_ComBufType   *pComBuf;

    pComBuf = *pCB;
    if( pComBuf->iBufSize < iBufSize )
    {
        if( ( pComBufNew = CB_NewComBuf( iBufSize ) ) != NULL )
        {
            CB_PrependComBuf( pComBufNew, pComBuf->pData, pComBuf->iDataSize );
            CB_DeleteComBuf( pComBuf );
            *pCB = pComBufNew;
            return( TRUE );
        }
    }
    return( FALSE );
}

/*---------------------------------------------------------------------------
** CB_WordAlignComBuf()
**---------------------------------------------------------------------------
*/
void    CB_WordAlignComBuf( CB_ComBufType *pComBuf, BOOL8 fMoveData )
{
    if ( ( UINT32 )( pComBuf->pData ) & 1L )
    {
        if ( fMoveData )
        {
            UC_CopyMem( pComBuf->pData - 1, pComBuf->pData, pComBuf->iDataSize );
        }
        pComBuf->pData--;
    }
}

/*---------------------------------------------------------------------------
** CB_DoubleWordAlignComBuf()
**---------------------------------------------------------------------------
*/
void    CB_DoubleWordAlignComBuf( CB_ComBufType *pComBuf, BOOL8 fMoveData )
{
	UINT32  lAdjustSize;

	/*
	** Adjust only if data is not aligned to a word boundary.
	*/
	lAdjustSize = ( (UINT32)( pComBuf->pData ) & 3L );
	if ( lAdjustSize != 0 )
	{
		/*
		** Move the existing data in the combuf if requested,
		** then adjust the size and data pointer.
		*/
		if ( fMoveData )
		{
			UC_CopyMem( pComBuf->pData - lAdjustSize, pComBuf->pData, pComBuf->iDataSize );
		}
		pComBuf->pData -= lAdjustSize;
	}
}

