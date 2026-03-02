/****************************************************************************
**
** File Name
** ---------
**
** AB.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the public interfaces of the basic services API.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef AB_H
#define AB_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** AB revision numbers
**
**---------------------------------------------------------------------------
*/
#ifdef BUILD_DEB
#define AB_MAJOR_REVISION		0xf
#else
#define AB_MAJOR_REVISION		CIPCORE_MAJOR_REVISION
#endif
#define AB_MINOR_REVISION		CIPCORE_MINOR_REVISION

/*---------------------------------------------------------------------------
**
** AB_ParamType
**
**---------------------------------------------------------------------------
*/
typedef enum AB_ParamType
{
	AB_CREATE_RESOURCE,
	AB_INIT_RESOURCE,
	AB_START_TASK
}
AB_ParamType;

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
EXTFUNC void	AB_Wdt		( void );
EXTFUNC void	AB_Init 	( AB_ParamType nParam, WDTFunction pFuncWdt );
EXTFUNC void	AB_Start	( AB_ParamType nParam, WDTFunction pFuncWdt );

#endif

