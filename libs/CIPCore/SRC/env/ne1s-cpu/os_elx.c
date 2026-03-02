/****************************************************************************
**
** File Name
** ---------
**
** OS_ELX.c
**
*****************************************************************************
**
** Description
** -----------
**
** ELX-TRON specific OE implementation.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#include "os_elx.h"

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
unsigned long   os_ErrId;

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** os_ResourceErr()
**---------------------------------------------------------------------------
*/
void    os_ResourceErr( unsigned long lErrId )
{
    os_ErrId = lErrId;
    while( 1 ) {}
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** OS_CreateTask()
**---------------------------------------------------------------------------
*/
void    OS_CreateTask( OS_TaskSeedType *pPrm )
{
    T_CTSK  k_ctsk;

    YMON_name   = pPrm->pName;
    YMON_base   = NULLP;
    YMON_slice  = -1;

    k_ctsk.exinf    = NULLP;
    k_ctsk.tskatr   = TA_HLNG;
    k_ctsk.task     = pPrm->pRoutine;
    k_ctsk.itskpri  = pPrm->nPrio;
    k_ctsk.stksz    = pPrm->lStackSize;

    if( CRE_TSK( pPrm->xTid, &k_ctsk ) != E_OK )
    {
        os_ResourceErr( 1 );
    }
}

/*---------------------------------------------------------------------------
** OS_CreateEvent()
**---------------------------------------------------------------------------
*/
void    OS_CreateEvent( ID xEid, B *pName )
{
    T_CFLG  k_cflg;

    YMON_name = pName;

    k_cflg.exinf    = NULLP;
    k_cflg.flgatr   = TA_WMUL;
    k_cflg.iflgptn  = 0x00000000;

    if( CRE_FLG( xEid, &k_cflg ) != E_OK )
    {
        os_ResourceErr( 2 );
    }
}

/*---------------------------------------------------------------------------
** OS_CreateSemaphore()
**---------------------------------------------------------------------------
*/
void    OS_CreateSemaphore( ID xSid, B *pName )
{
    T_CSEM  k_csem;

    YMON_name = pName;

    k_csem.exinf    = NULLP;
    k_csem.sematr   = TA_TFIFO;
    k_csem.isemcnt  = 1;
    k_csem.maxsem   = 1;

    if( CRE_SEM( xSid, &k_csem ) != E_OK )
    {
        os_ResourceErr( 3 );
    }
}

/*---------------------------------------------------------------------------
** OS_CreateMsgBox()
**---------------------------------------------------------------------------
*/
void    OS_CreateMsgBox( ID xMid, B *pName )
{
    T_CMBX  k_cmbx;

    YMON_name = pName;

    k_cmbx.exinf    = NULLP;
    k_cmbx.mbxatr   = TA_TFIFO;
    k_cmbx.bufcnt   = 256;

    if( CRE_MBX( xMid, &k_cmbx ) != E_OK )
    {
        os_ResourceErr( 4 );
    }
}

/*---------------------------------------------------------------------------
** OS_CreatePool()
**---------------------------------------------------------------------------
*/
void    OS_CreatePool( ID xPid, INT iCount, INT iSize, B *pName )
{
    T_CMPF  k_pool;

    YMON_name = pName;
    YMON_base = NULLP;

    k_pool.exinf    = NULLP;
    k_pool.mpfatr   = TA_TFIFO;
    k_pool.mpfcnt   = iCount;
    k_pool.blfsz    = iSize;

    if( CRE_MPF( xPid, &k_pool ) != E_OK )
    {
        os_ResourceErr( 5 );
    }
}

/*---------------------------------------------------------------------------
** OS_WaitEvent()
**---------------------------------------------------------------------------
*/
UINT    OS_WaitEvent( ID xEid )
{
    UINT    lFlag;

    wai_flg( &lFlag, xEid, 0xFFFFFFFF, TWF_ORW | TWF_CLR );
    return( lFlag );
}

/*---------------------------------------------------------------------------
** OS_EnterIMask()
**---------------------------------------------------------------------------
*/
unsigned long   OS_EnterIMask( unsigned long newmsk )
{
    unsigned long   oldmsk;

    oldmsk = get_imask();
    set_imask( newmsk );
    return( oldmsk );
}

