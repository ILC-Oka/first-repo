/****************************************************************************
**
** File Name
** ---------
**
** MR_ROUTR.H
**
*****************************************************************************
**
** Description
** -----------
**
** This source file contains the private interface definitions for the
** Message Router.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef MR_ROUTR_H
#define MR_ROUTR_H

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** mr_ServiceRecType
**
**---------------------------------------------------------------------------
*/
typedef struct mr_ServiceRecType
{
   	LQ_DOUBLE_LINK_HEADER( mr_ServiceRecType );
   	CD_PacketTrrblType	*Packet;
}
mr_ServiceRecType;

/*---------------------------------------------------------------------------
**
** Routing table entry structure.
**
**---------------------------------------------------------------------------
*/
typedef struct mr_RoutingTableEntryType
{
	UINT16				iClass;
	UINT16				iMessageSize;	/* the register message size		   */
	MR_pFuncRoutingType	pFunc;
   	void				*pParam;
	UINT16				iClassNameLength;
	const UINT8*		pClassName;
}
mr_RoutingTableEntryType;

/*---------------------------------------------------------------------------
**
** mr_CurrentRecType.
**
**---------------------------------------------------------------------------
*/
typedef struct mr_CurrentRecType
{
	UINT16				iActiveIndex;
	UINT16				iNumService;
	UINT8				*pbDataGet;
	UINT8				*pbDataSet;
	UINT16				*piOffsGet;
	UINT16				*piOffsSet;
	UINT32				lRespSize;
	UINT32				lReqDataSize;
	UINT32				lRespDataSize;
	mr_ServiceRecType	*pRec;
}
mr_CurrentRecType;

/*---------------------------------------------------------------------------
**
** All message router internal data.
**
**---------------------------------------------------------------------------
*/
typedef struct mr_DataType
{
	/* --------------- CIPCore.ini-file Setting ----------------------- */
	/*
   	mr_RoutingTableEntryType	asRoutingTable[ MR_MAX_OBJECTS ];
   	*/
   	mr_RoutingTableEntryType	*asRoutingTable;
   	/* --------------- CIPCore.ini-file Setting End ------------------- */

   	UINT8 						iObjects;
	mr_ServiceRecType			*psActiveRecs;
	mr_ServiceRecType			*psFreeRecs;
	mr_CurrentRecType			sCurrentRec;
	CD_PacketTrrblType			*ObjReqPacket;
}
mr_DataType;

/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by the message router.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union mr_upsTrrblType
{
   	GS_TrrblType			 	*Generic;
   	CD_PacketTrrblType		 	*Packet;
	CM_AppOpenCloseTrrblType	*AppOpen;
   	MR_RegistrationTrrblType	*Register;
}
mr_upsTrrblType;

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
void						mr_RegisterObject			( MR_RegistrationTrrblType *pTrrbl );
void						mr_RegisterLargeObject		( MR_RegistrationTrrblType *pTrrbl );
void 						mr_DeRegisterObject			( MR_RegistrationTrrblType *pTrrbl );
mr_RoutingTableEntryType	*mr_Lookup					( UINT16 iClass );
mr_RoutingTableEntryType 	*mr_LookupByClassName		( UINT32 lClassNameLength, const UINT8* pClassName );
void 						mr_RouteRequest				( CD_PacketTrrblType *pTrrbl );
void						mr_ResponseComplexService	( CD_PacketTrrblType *pTrrbl );
void						mr_InitComplexService		( mr_ServiceRecType *pReq  );
void						mr_CompleteComplexService	( UINT16 iGrc );
void						mr_IssueComplexService		( void );
BOOL8						mr_ComplexServiceProc		( CD_PacketTrrblType *pTrrbl, UINT16 *pGrc );
BOOL8						mr_UnscheduledPacketReq		( CD_PacketTrrblType *pTrrbl );

#endif

