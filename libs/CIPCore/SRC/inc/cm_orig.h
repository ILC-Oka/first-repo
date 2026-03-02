/****************************************************************************
**
** File Name
** ---------
**
** CM_ORIG.H
**
*****************************************************************************
**
** Description
** -----------
**
** Private definitions for the originator portion of the Connection Manager Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef CM_ORIG_H
#define CM_ORIG_H

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC void 			cm_CloseConnection		( CM_OriginateTrrblType *pTrrbl );
EXTFUNC void 			cm_OpenConnection		( CM_OriginateTrrblType *pTrrbl );
EXTFUNC UINT8			cm_FixedTagBuild		( UINT16 iPort, UINT8 bDestMac, CB_ComBufType *pExpComBuf );
EXTFUNC void 			cm_IssueFwdClose		( CM_ConnectionRecordType *pConnRecord );
EXTFUNC CB_ComBufType	*cm_BuildFwdOpen		( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount );
EXTFUNC void 			cm_IssueFwdOpen			( CM_ConnectionRecordType *pConnRecord );
#ifdef	CM_USE_LARGE_FOPEN
EXTFUNC CB_ComBufType	*cm_BuildLargeFwdOpen	( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount );
EXTFUNC void 			cm_IssueLargeFwdOpen	( CM_ConnectionRecordType *pConnRecord );
#endif
EXTFUNC void 			cm_ProcessFwdReply		( UM_ClientTrrblType *pTrrbl );
EXTFUNC void			cm_ReturnOrigTrrbl		( CM_ConnectionRecordType *pConnRecord, BOOL8 fOpenErr );

#endif
