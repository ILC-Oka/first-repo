/****************************************************************************
**
** File Name
** ---------
**
** CiComm.H
**
*****************************************************************************
**
** Description
** -----------
**
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef CICOMM_H
#define CICOMM_H

/* #include <machine.h> */

#ifdef _OS_HI7700_4_
#include "os.h"
#endif
#ifdef SH7
#include "itron.h"
#endif
#ifdef ELX
#define ZNO_ERROR_CHECK
#include "ITRON.H"
#include "ELX_TRON.H"
#endif

#include "ab_trbl.h"	/* the tribble request codes enumeration		   */
#include <fd.h> 		/* fundamental defs - generic stuff 			   */

#ifdef PCI
#include "netcfgp.h"
#endif
#ifdef CNS
#include "netcfgc.h"
#endif
#ifdef NETC
#include "netcfgn.h"
#endif
#ifdef EIPU
#include "netcfge.h"
#endif
#ifdef ROUTER
#include "netcfgd.h"
#endif
#ifdef NS
#include "netcfgns.h"
#endif

#ifdef LINUX	//linux
#include "netcfgns.h"
#endif

#ifndef NB_V1
#define	_BITS_UIO_H	//linux
#endif
#include "na_api.h"

/****************************************************************************
**
** Public Service Definitions
**
*****************************************************************************
*/
#ifdef BUILD_MES
extern void SetMeasurePoint( int tskid, int number );
#endif

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** StatusType
**
**---------------------------------------------------------------------------
*/
typedef NaStatusType	StatusType;

#endif

