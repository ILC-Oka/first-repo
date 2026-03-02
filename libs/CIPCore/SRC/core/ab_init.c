/****************************************************************************
**
** File Name
** ---------
** AB_INIT.C
**
*****************************************************************************
**
** Description
** -----------
** Basic Services API Initialization Module.
**
** This source file contains the complete (constructor) type initialization
** for the combined APIs.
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
#include "eusvc.h"
#endif

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* communications device public interfaces		   */

#include "mr.h" 		/* message router component public interfaces	   */
#include "um.h" 		/* unconnected message manager public interfaces   */
#include "id.h" 		/* Identity Object public interfaces			   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   */


#ifdef	SY_USE_SERVICE
#include "sy.h" 		/* Assembly Object component public interfaces	   */
#endif

#ifdef	CC_USE_SERVICE
#include "cc.h" 		/* CNet Connection/Scheduling Object public ints   */
#endif

#include "nv.h" 		/* Non-Volatile Object public interfaces		   */
#include "pt.h" 		/* Port Object public interfaces				   */
#include "mg.h" 		/* Message utility public interface 			   */

#ifdef CD_SM_OBJECTS
#include "cn.h" 		/* ControlNet object public interfaces			   */
#include "sm.h" 		/* Smac driver internal definitions 			   */
#include "kp.h" 		/* Keeper public interfaces 					   */
#endif

#ifdef CD_EN_OBJECTS
#include "en.h" 		/* Ethernet backplane CD public interfaces		   */
#include "tp.h" 		/* TCP/IP interface public interfaces			   */
#include "el.h" 		/* Ethernet link public interfaces				   */
#include "ei.h" 		/* Ethernet list indentity public interfaces	   */
#ifdef	EN_USE_CLASS_1
#include "er.h" 		/* Ethernet real-time driver public interfaces	   */
#endif
#endif

#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif
#include "na.h" 		/* CIP application public interface 			   */

#include "ab_init.h"
#include "na_inf.h"

/****************************************************************************
*****************************************************************************
*/
/*extern void GS_Init( AB_ParamType nParam );*/

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
WDTFunction ab_pFuncWdt;

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** ab_GetRevision
**---------------------------------------------------------------------------
*/
NaStatusType	ab_GetRevision( DV_RevisionRequestType *pDvRevisionRequest )
{
	pDvRevisionRequest->bMajorRevision = AB_MAJOR_REVISION;
	pDvRevisionRequest->bMinorRevision = AB_MINOR_REVISION;
	return( NA_SUCCESS );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** AB_Wdt()
**---------------------------------------------------------------------------
*/
void	AB_Wdt( void )
{
	if( ab_pFuncWdt != NULL )
	{
		( ab_pFuncWdt )();
	}
}

/*---------------------------------------------------------------------------
** AB_Init()
**---------------------------------------------------------------------------
*/
void AB_Init( AB_ParamType nParam, WDTFunction pFuncWdt )
{
	ab_pFuncWdt = pFuncWdt;

	GS_Init( nParam );
	MR_Init( nParam );
	NV_Init( nParam );
	MG_Init( nParam );
	PT_Init( nParam );
	CD_Init( nParam );

#ifdef CD_SM_OBJECTS
	CN_Init( nParam );
#endif
	UM_Init( nParam );
	NA_Init( nParam );
#ifdef	SY_USE_SERVICE
	if( nParam != AB_START_TASK )
	{
		SY_Init( nParam );
	}

#endif
}
/*---------------------------------------------------------------------------
** AB_Start()
**---------------------------------------------------------------------------
*/
void AB_Start( AB_ParamType nParam, WDTFunction pFuncWdt )
{
#ifndef CC_USE_SERVICE
	ST_CmOrgRegistConTblType	sCmOrgRegistConTbl;
#ifdef	NA_USE_C3_INDICATE
	ST_CmGenRegistConTblType	sCmGenRegistConTbl;
#endif
#endif
	ab_pFuncWdt = pFuncWdt;

	if( nParam == AB_INIT_RESOURCE )
	{
		NAS_RegAppService( ASID_DV_REVISION_1, 0, 0, 0, ( pFuncNaClientType )ab_GetRevision );
	}

	ID_Init( nParam );
	CM_Init( nParam );

#ifdef	BF_USE_SERVICE
	BF_Init( nParam );
#endif

#ifdef	SY_USE_SERVICE
	if( nParam == AB_START_TASK )
	{
		SY_Init( nParam );
	}
#endif

#ifdef CD_SM_OBJECTS
	KP_Init( nParam );
#endif

#ifdef CD_EN_OBJECTS
	TP_Init( nParam );
	EL_Init( nParam );
	EI_Init( nParam );
#ifdef	EN_USE_CLASS_1
	ER_Init( nParam );
#endif
#endif
#ifdef	CC_USE_SERVICE
	CC_Init( nParam );
#else
	if( nParam == AB_INIT_RESOURCE )
	{
		sCmOrgRegistConTbl.iParamNum	= 0;
		sCmOrgRegistConTbl.iPad1		= 0x00;
		NA_CmOrgRegistConTblIndiNonWait( &sCmOrgRegistConTbl );
#ifdef	NA_USE_C3_INDICATE
		sCmGenRegistConTbl.iParamNum	= 0;
		NA_CmGenRegistConTblIndiNonWait( &sCmGenRegistConTbl );
#endif
	}
#endif
#ifdef	TN_USE_SERVICE
	TN_Init( nParam );
#endif
}

