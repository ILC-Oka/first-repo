/****************************************************************************
**
** File Name
** ---------
**
** TP_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the TCP/IP interface Object.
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

#ifdef NB_V1
#include <stdlib.h>  // system() 関数の宣言を含む
#include <arpa/inet.h>  // htonl/htons の定義を含む
ETN_TPSTATUSTYPE	ETN_TCPGetEncapTimeout( UINT16 *pTpEncapTimeout );
ETN_TPSTATUSTYPE	ETN_TCPSetEncapTimeout( UINT16 *pTpEncapTimeout );

#endif
#include "ab.h" 		/* basic services API public interfaces 		*/
#include "gs.h" 		/* General Services 							*/
#include "cb.h" 		/* ComBuf support								*/
#include "ci.h" 		/* General ControlNet definitions				*/
#include "cd.h" 		/* Communications Device public interfaces		*/
#include "mr.h" 		/* Message Router public interfaces 			*/
#include "en.h" 		/* Ethernet CD public interfaces				*/
#include "tp.h" 		/* TCP/IP interface public interfaces			*/
#include "el.h" 		/* Ethernet link public interfaces				*/
#ifdef	EN_USE_EV_SERVICE
#include "ev_util.h"	*/
#endif

#include "na.h"
#include "id.h"
#include "tp_obj.h"

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType 	TP_xQid;
TP_DataType 		Tp_s;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
tp_NvWorkDataType	Tp_NvWorkData;
T_ETN_SETTCPIP		Tp_EvReqWork;
//==========================================================
// [ NSV3 Porting ] : Variable for Encapsulation Inactivity Timeout value to be stored
//==========================================================
UINT16		default_encap_timeout;

//==========================================================
// [ NSV3 Porting ] : Detect Interface Change
//==========================================================
BOOL notify_interface_change = 0;

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const	GS_TaskSeedType 	tp_TaskSeed[] =
{
	{ CIP_TID_TP,	(GS_TaskFuncType)TP_ObjectTask, CIP_PRI_TP, CIP_STK_TP, "CIP_TP_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""													}
};
*/
GS_TaskSeedType 	tp_TaskSeed[] =
{
	{ CIP_TID_TP,	(GS_TaskFuncType)TP_ObjectTask, 0, 			CIP_STK_TP, "CIP_TP_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""													}
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_EventSeedType	tp_EventSeed[] =
{
	{ CIP_EID_TP_QUEUE, 		"CIP_TP_QUEUE_Event"		},
	{ GS_EID_NULL,	""	}
};

const UINT8		TP_ClassName[] = "TCP/IP_Interface";

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** tp_GetAttrAllClass()
**---------------------------------------------------------------------------
*/
UINT16	tp_GetAttrAllClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	tp_LeClassAttributeType *pLeCAttrib;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( tp_LeClassAttributeType ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, sizeof( tp_LeClassAttributeType ) );
	pLeCAttrib = (tp_LeClassAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
	pLeCAttrib->iLeRevision 	   = UC_iTOiLe( TP_REVISION );
	pLeCAttrib->iLeMaxInstance	   = UC_iTOiLe( 1 );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tp_GetAttrSingleClass()
**---------------------------------------------------------------------------
*/
UINT16	tp_GetAttrSingleClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;
	CI_IoiType		*pIOI;
	UINT16			iAttribute;
	UINT16			iGrc;

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	switch( iAttribute )
	{
		case TP_CA_REVISION:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( TP_REVISION ) );
			break;

		case TP_CA_MAX_INSTANCE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( 1 ) );
			break;

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tp_GetAttrSingleInstance()
**---------------------------------------------------------------------------
*/
UINT16	tp_GetAttrSingleInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;
	CI_IoiType		*pIOI;
	UINT16			iAttribute;
	UINT16			iGrc;
	UINT16			iSize;
	UINT16			iPadSize;
	UINT8			*pb;
	UINT32			*pl;
	UINT16			*piLeAttribute;
	UINT8			bPhyObjPath[ 4 ];
	UINT16			i;
	UINT16          *inactivity_timeout;
	

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	switch( iAttribute )
	{
		case TP_IA_STATUS:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT32 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_TCPGetConfigStatus( &Tp_s.sEtnTpConfigStatus,notify_interface_change );
			CB_ExpandComBuf( pComBufNew, sizeof( UINT32 ) );
			UC_lTObSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ), ( UINT32 )Tp_s.sEtnTpConfigStatus.lStatus );
			break;

		case TP_IA_CONF_CAPA:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT32 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_TCPGetConfigStatus( &Tp_s.sEtnTpConfigStatus,notify_interface_change );
			CB_ExpandComBuf( pComBufNew, sizeof( UINT32 ) );
			UC_lTObSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ), ( UINT32 )Tp_s.sEtnTpConfigStatus.lCapability );
			break;

		case TP_IA_CONF_CTRL:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT32 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_TCPGetConfigControl( (T_ETN_INTERFACECONTROL *)&Tp_s.sEtnTpConfigStatus.lControl );
			CB_ExpandComBuf( pComBufNew, sizeof( UINT32 ) );
			UC_lTObSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ), ( UINT32 )Tp_s.sEtnTpConfigStatus.lControl );
			break;

		case TP_IA_PHY_LNK_OBJ:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) + TP_PHY_LNK_OBJ_PATH_SIZE ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			bPhyObjPath[ 0 ] = 0x20;
			bPhyObjPath[ 1 ] = EL_CLASS_NUMBER;
			bPhyObjPath[ 2 ] = 0x24;
			bPhyObjPath[ 3 ] = 0x01;
			CB_PrependComBuf( pComBufNew, &bPhyObjPath[ 0 ], TP_PHY_LNK_OBJ_PATH_SIZE );
			CB_ExpandComBuf( pComBufNew, sizeof( UINT16 ) );
			piLeAttribute = CB_GetDataPtrComBuf( pComBufNew );
			*piLeAttribute = UC_iTOiLe( TP_PHY_LNK_OBJ_PATH_SIZE >> 1 );
			break;

		case TP_IA_IF_CONF:
			ETN_TCPGetInterfaceConfig( &Tp_s.sEtnInterfaceConfig );
			iPadSize = 0;
			if( Tp_s.sEtnInterfaceConfig.iDomainNameSize & 0x0001 )
			{
				Tp_s.sEtnInterfaceConfig.abDomainName[ Tp_s.sEtnInterfaceConfig.iDomainNameSize ] = 0;
				iPadSize = 1;
			}
			iSize = ( sizeof( UINT32 ) * 5 ) + sizeof( UINT16 ) + Tp_s.sEtnInterfaceConfig.iDomainNameSize + iPadSize;
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + iSize ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PrependComBuf( pComBufNew, (UINT8 *)&Tp_s.sEtnInterfaceConfig.abDomainName[ 0 ], Tp_s.sEtnInterfaceConfig.iDomainNameSize + iPadSize );
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( Tp_s.sEtnInterfaceConfig.iDomainNameSize ) );
			CB_ExpandComBuf( pComBufNew, sizeof( UINT32 ) * 5 );
			pb = (UINT8 *) CB_GetDataPtrComBuf( pComBufNew );
			pl = (UINT32 *)&Tp_s.sEtnInterfaceConfig;
			for( i = 0 ; i < 5 ; i++ )
			{
//=============================================================
// [NSV3 Porting] : IP Address is getting swapped
//=============================================================
				(*pl) = htonl(*pl);  // NSV3 Porting : swap required for IP address
				UC_lTObSwap( pb, *pl );
				pb += 4;
				pl++;
			}
			break;

		case TP_IA_HOST_NAME:
			ETN_TCPGetHostName( &Tp_s.sEtnHostName );
			iPadSize = 0;
			if( Tp_s.sEtnHostName.iHostNameLength & 0x0001 )
			{
				Tp_s.sEtnHostName.abHostName[ Tp_s.sEtnHostName.iHostNameLength ] = 0;
				iPadSize = 1;
			}
			iSize = sizeof( UINT16 ) + Tp_s.sEtnHostName.iHostNameLength + iPadSize;
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + iSize ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );

				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PrependComBuf( pComBufNew, (UINT8 *)&Tp_s.sEtnHostName.abHostName[ 0 ], Tp_s.sEtnHostName.iHostNameLength + iPadSize );
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( Tp_s.sEtnHostName.iHostNameLength ) );
			break;
//======================================================================
// [NSV3 Porting] : TP_IA_ENCAP_INACT_TIME is for attribute 13(Encapsulation Inactivity Timeout)
//					Attribute 13 is get here.
//======================================================================
		case TP_IA_ENCAP_INACT_TIME:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			ETN_TCPGetEncapTimeout(&default_encap_timeout);
			Tp_s.sEtnEncaptime.encap_timeout = default_encap_timeout;
			CB_ExpandComBuf( pComBufNew, sizeof( UINT16 ) );
			inactivity_timeout = (UINT16 *)CB_GetDataPtrComBuf( pComBufNew );
			*inactivity_timeout = Tp_s.sEtnEncaptime.encap_timeout;

			break;

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}

	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tp_SetAttrSingleInstance()
**---------------------------------------------------------------------------
*/
UINT16	tp_SetAttrSingleInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iAttribute;
	UINT16			iGrc;
	UINT16			iPadSize;
	UINT8			*pb;
	UINT32			*pl;
	UINT16			i;
	UINT16			iReqSize;
	UINT16			iNameSize;

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	switch( iAttribute )
	{
		case TP_IA_CONF_CTRL:
			if( iReqSize < sizeof( UINT32 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			if( iReqSize > sizeof( UINT32 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
#ifdef	EN_USE_EV_SERVICE
			if( ( Tp_s.xEvReqSave.psTrrbl != NULL ) || ( Tp_s.pSaveParamClear != NULL ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}
#endif
			if( !NA_DvConfigCheckWait( 0 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			if( ID_CheckResetState() )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			Tp_NvWorkData.sEtnTpConfigStatus.lControl = ( unsigned long )UC_bTOlSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBuf ) );
#ifdef	EN_USE_EV_SERVICE
			Tp_s.xEvReqSave.psTrrbl 	= psTrrbl;
			Tp_s.xEvReqSave.bService	= CI_SC_SET_ATTR_SINGLE;
#endif
			Tp_EvReqWork.plControl			= &Tp_NvWorkData.sEtnTpConfigStatus.lControl;
			Tp_EvReqWork.pTpInterfaceConfig = NULL;
			Tp_EvReqWork.pTpHostName		= NULL;

#ifdef	EN_USE_EV_SERVICE
			if ( GS_GetSemaphorePoll( CIP_SID_EV_RESOURCE ) != GS_OK )
			{
				Tp_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}

			if( !EV_WriteRequest( EV_SRVI_SETTCPIP, (void *)&Tp_EvReqWork, TP_xQid ) )
			{
				GS_PutSemaphore( CIP_SID_EV_RESOURCE );
				Tp_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			return( CI_GRC_STILL_PROCESSING );
#else
			iGrc = ETN_TCPSetTcpIp(&Tp_EvReqWork);
			CB_ClearComBuf( pComBuf );

			switch( iGrc )
			{
				case ETN_TPSUCCESS:
					iGrc = CI_GRC_SUCCESS;
					break;

				case ETN_TPFAILPARAMETER:
					iGrc = CI_GRC_BAD_DATA;
					break;

				case ETN_TPFAILATTR_VALUE:
					iGrc = CI_GRC_BAD_ATTR_DATA;
					break;

				default:
					iGrc = CI_GRC_DATA_WRITE_FAILURE;
					break;
			}
			return( iGrc );
#endif

		case TP_IA_IF_CONF:
			if( iReqSize < ( ( sizeof( UINT32 ) * 5 ) + sizeof( UINT16 ) ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			pb = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
			iNameSize = UC_iTOiLe( *(UINT16 *)( pb + ( sizeof( UINT32 ) * 5 ) ) );
			if( iNameSize > EN_TCP_MAX_DOMAINNAME_LENGTH )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
			iPadSize = ( iNameSize & 0x0001 ) ? 1 : 0;
			if( iReqSize < ( ( sizeof( UINT32 ) * 5 ) + sizeof( UINT16 ) + iNameSize + iPadSize ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			if( iReqSize > ( ( sizeof( UINT32 ) * 5 ) + sizeof( UINT16 ) + iNameSize + iPadSize ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
#ifdef	EN_USE_EV_SERVICE
			if( ( Tp_s.xEvReqSave.psTrrbl != NULL ) || ( Tp_s.pSaveParamClear != NULL ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}
#endif
			if( !NA_DvConfigCheckWait( 1 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			if( ID_CheckResetState() )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			pl = (UINT32 *)&Tp_NvWorkData.sEtnInterfaceConfig;
			for( i = 0 ; i < 5 ; i++ )
			{
				*pl = UC_bTOlSwap( pb );
//=============================================================
// [NSV3 Porting] : IP Address is getting swapped
//=============================================================
				(*pl) = htonl(*pl);  // NSV3 Porting : swap required for IP address
				pb += 4;
				pl++;
			}
			Tp_NvWorkData.sEtnInterfaceConfig.iDomainNameSize = iNameSize;
			pb += 2;
			UC_CopyMem( &Tp_NvWorkData.sEtnInterfaceConfig.abDomainName[ 0 ], pb, iNameSize );
			if( iPadSize )
			{
				Tp_NvWorkData.sEtnInterfaceConfig.abDomainName[ iNameSize ] = 0;
			}
#ifdef	EN_USE_EV_SERVICE
			Tp_s.xEvReqSave.psTrrbl 	= psTrrbl;
			Tp_s.xEvReqSave.bService	= CI_SC_SET_ATTR_SINGLE;
#endif
			Tp_EvReqWork.plControl			= NULL;
			Tp_EvReqWork.pTpInterfaceConfig = &Tp_NvWorkData.sEtnInterfaceConfig;
			Tp_EvReqWork.pTpHostName		= NULL;

#ifdef	EN_USE_EV_SERVICE
			if ( GS_GetSemaphorePoll( CIP_SID_EV_RESOURCE ) != GS_OK )
			{
				Tp_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}

			if( !EV_WriteRequest( EV_SRVI_SETTCPIP, (void *)&Tp_EvReqWork, TP_xQid ) )
			{
				GS_PutSemaphore( CIP_SID_EV_RESOURCE );
				Tp_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			return( CI_GRC_STILL_PROCESSING );
#else
			notify_interface_change = 1;//[NSV3 Porting] : Interface change Request,set notify flag
			iGrc = ETN_TCPSetTcpIp(&Tp_EvReqWork);
			CB_ClearComBuf( pComBuf );

			switch( iGrc )
			{
				case ETN_TPSUCCESS:
					iGrc = CI_GRC_SUCCESS;
					break;

				case ETN_TPFAILPARAMETER:
					iGrc = CI_GRC_BAD_DATA;
					break;

				case ETN_TPFAILATTR_VALUE:
					iGrc = CI_GRC_BAD_ATTR_DATA;
					break;

				default:
					iGrc = CI_GRC_DATA_WRITE_FAILURE;
					break;
			}
			return( iGrc );
#endif
		case TP_IA_HOST_NAME:
			if( iReqSize < sizeof( UINT16 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			pb = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
			iNameSize = UC_iTOiLe( *(UINT16 *)pb );
			if( iNameSize > EN_TCP_MAX_HOSTNAME_LENGTH )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
			iPadSize = ( iNameSize & 0x0001 ) ? 1 : 0;
			if( iReqSize < ( sizeof( UINT16 ) + iNameSize + iPadSize ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			if( iReqSize > ( sizeof( UINT16 ) + iNameSize + iPadSize ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
#ifdef	EN_USE_EV_SERVICE
			if( ( Tp_s.xEvReqSave.psTrrbl != NULL ) || ( Tp_s.pSaveParamClear != NULL ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}
#endif
			if( !NA_DvConfigCheckWait( 0 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			if( ID_CheckResetState() )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_DEV_IN_WRONG_STATE );
			}
			Tp_NvWorkData.sEtnHostName.iHostNameLength = iNameSize;
			pb += 2;
			UC_CopyMem( &Tp_NvWorkData.sEtnHostName.abHostName[ 0 ], pb, iNameSize );
			if( iPadSize )
			{
				Tp_NvWorkData.sEtnHostName.abHostName[ iNameSize ] = 0;
			}
#ifdef	EN_USE_EV_SERVICE
			Tp_s.xEvReqSave.psTrrbl 	= psTrrbl;
			Tp_s.xEvReqSave.bService	= CI_SC_SET_ATTR_SINGLE;
#endif
			Tp_EvReqWork.plControl			= NULL;
			Tp_EvReqWork.pTpInterfaceConfig = NULL;
			Tp_EvReqWork.pTpHostName		= &Tp_NvWorkData.sEtnHostName;

#ifdef	EN_USE_EV_SERVICE
			if ( GS_GetSemaphorePoll( CIP_SID_EV_RESOURCE ) != GS_OK )
			{
				Tp_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_BAD_OBJ_MODE );
			}

			if( !EV_WriteRequest( EV_SRVI_SETTCPIP, (void *)&Tp_EvReqWork, TP_xQid ) )
			{
				GS_PutSemaphore( CIP_SID_EV_RESOURCE );
				Tp_s.xEvReqSave.psTrrbl = NULL;
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			return( CI_GRC_STILL_PROCESSING );
#else
			iGrc = ETN_TCPSetTcpIp(&Tp_EvReqWork);
			CB_ClearComBuf( pComBuf );

			switch( iGrc )
			{
				case ETN_TPSUCCESS:
					iGrc = CI_GRC_SUCCESS;
					break;

				case ETN_TPFAILPARAMETER:
					iGrc = CI_GRC_BAD_DATA;
					break;

				case ETN_TPFAILATTR_VALUE:
					iGrc = CI_GRC_BAD_ATTR_DATA;
					break;

				default:
					iGrc = CI_GRC_DATA_WRITE_FAILURE;
					break;
			}
			return( iGrc );
#endif
//======================================================================
// [NSV3 Porting] : TP_IA_ENCAP_INACT_TIME is for attribute 13(Encapsulation Inactivity Timeout)
//					Attribute 13 is set here and saved in a non-volatile memory.
//======================================================================
			case TP_IA_ENCAP_INACT_TIME:
						if( iReqSize < sizeof( UINT16 ) )
						{
							CB_ClearComBuf( pComBuf );
							return( CI_GRC_CONFIG_TOO_SMALL );
						}
						if( iReqSize > sizeof( UINT16 ) )
						{
							CB_ClearComBuf( pComBuf );
							return( CI_GRC_CONFIG_TOO_BIG );
						}

						if( !NA_DvConfigCheckWait( 0 ) )
						{
							CB_ClearComBuf( pComBuf );
							return( CI_GRC_DEV_IN_WRONG_STATE );
						}
						if( ID_CheckResetState() )
						{
							CB_ClearComBuf( pComBuf );
							return( CI_GRC_DEV_IN_WRONG_STATE );
						}
						 // the timeout value is received from buffer
						Tp_NvWorkData.sEtnEncaptime.encap_timeout = ( UINT16 )UC_bTOlSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBuf ) );
						default_encap_timeout =  Tp_NvWorkData.sEtnEncaptime.encap_timeout;
						 // timeout value is saved in nonvolatile memory
						iGrc = ETN_TCPSetEncapTimeout(&default_encap_timeout);
						CB_ClearComBuf( pComBuf );

						switch( iGrc )
						{
						case ETN_TPSUCCESS:
							iGrc = CI_GRC_SUCCESS;
							break;

						case ETN_TPFAILPARAMETER:
							iGrc = CI_GRC_BAD_DATA;
							break;

						case ETN_TPFAILATTR_VALUE:
							iGrc = CI_GRC_BAD_ATTR_DATA;
							break;

						default:
							iGrc = CI_GRC_DATA_WRITE_FAILURE;
							break;
						}
				return(iGrc);
		case TP_IA_STATUS:
		case TP_IA_CONF_CAPA:
		case TP_IA_PHY_LNK_OBJ:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_ATTR_NOT_SETTABLE );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tp_ProcessRequest()
**---------------------------------------------------------------------------
*/
void	tp_ProcessRequest( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT8			bService;
	UINT16			iGrc;

	/*
	** A received packet with a class or instance service or attribute request.
	** Pull out the combuf pointer and service code if we need to return the packet later.
	*/
	pComBuf  = psTrrbl->pComBuf;
	pIOI	 = CB_GetDataPtrComBuf( pComBuf );
	bService = pIOI->bService;
	/*
	** Class attributes
	*/
	if( psTrrbl->iInstance == 0 )
	{
		switch( bService )
		{
			case CI_SC_GET_ATTR_ALL:
				iGrc = tp_GetAttrAllClass( psTrrbl );
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = tp_GetAttrSingleClass( psTrrbl );
				break;

			default:
				CB_ClearComBuf( pComBuf );
				iGrc = CI_GRC_BAD_SERVICE;
				break;
		}
	}
	/*
	** Instance attributes
	*/
	else if( psTrrbl->iInstance == 1 )
	{
		switch( bService )
		{
			case CI_SC_GET_ATTR_SINGLE:
				iGrc = tp_GetAttrSingleInstance( psTrrbl );
				break;

			case CI_SC_SET_ATTR_SINGLE:
				iGrc = tp_SetAttrSingleInstance( psTrrbl );
				break;

			default:
				CB_ClearComBuf( pComBuf );
				iGrc = CI_GRC_BAD_SERVICE;
				break;
		}
	}
	else
	{
		CB_ClearComBuf( pComBuf );
		iGrc = CI_GRC_BAD_CLASS_INSTANCE;
	}
	if( iGrc != CI_GRC_STILL_PROCESSING )
	{
		pComBuf  = psTrrbl->pComBuf;
		CI_PrependReplyHeader( pComBuf, bService, iGrc );
		GS_ReturnTrrblCombuf( psTrrbl );
	}
}

#ifdef	EN_USE_EV_SERVICE
/*---------------------------------------------------------------------------
** tp_ProcessEvWriteResponse()
**---------------------------------------------------------------------------
*/
void	tp_ProcessEvWriteResponse( EV_ResTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CD_PacketTrrblType	*pSaveTrrbl;
	UINT16				iGrc;

	GS_PutSemaphore( CIP_SID_EV_RESOURCE );

	if( Tp_s.xEvReqSave.psTrrbl == NULL )
	{
		GS_DeleteTrrbl( psTrrbl );
		return;
	}
	pSaveTrrbl	= Tp_s.xEvReqSave.psTrrbl;
	pComBuf 	= pSaveTrrbl->pComBuf;
	CB_ClearComBuf( pComBuf );
	if( psTrrbl->iRespsts == ( UINT16 )ETN_TPSUCCESS )
	{
		iGrc = CI_GRC_SUCCESS;
	}
	else
	{
		if( psTrrbl->iRespsts == ( UINT16 )ETN_TPFAILPARAMETER )
		{
			iGrc = CI_GRC_BAD_DATA;
		}
		else if( psTrrbl->iRespsts == ( UINT16 )ETN_TPFAILATTR_VALUE )
		{
			iGrc = CI_GRC_BAD_ATTR_DATA;
		}
		else
		{
			iGrc = CI_GRC_DATA_WRITE_FAILURE;
		}
	}
	CI_PrependReplyHeader( pComBuf, Tp_s.xEvReqSave.bService, iGrc );
	GS_ReturnTrrblCombuf( pSaveTrrbl );

	Tp_s.xEvReqSave.psTrrbl = NULL;
	GS_DeleteTrrbl( psTrrbl );
}
#endif


/*---------------------------------------------------------------------------
** tp_ProcessParamClear()
**---------------------------------------------------------------------------
*/
void	tp_ProcessParamClear( EN_ClearTrrblType *psTrrbl )
{
#ifdef	EN_USE_EV_SERVICE
	Tp_s.pSaveParamClear = psTrrbl;
	if( !EV_WriteRequest( EV_SRVI_CLRTCPIP, NULL, TP_xQid ) )
	{
		Tp_s.pSaveParamClear = NULL;
		psTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
		GS_ReturnTrrbl( psTrrbl );
	}
#else
	UINT16	iResponse;

	iResponse = ETN_TCPClearTcpIp();
	if( iResponse == ETN_TPSUCCESS )
	{
		psTrrbl->eStatus = NA_SUCCESS;
	}
	else
	{
		psTrrbl->eStatus = FAILURE;
	}
	GS_ReturnTrrbl( psTrrbl );
#endif
}

#ifdef	EN_USE_EV_SERVICE
/*---------------------------------------------------------------------------
** tp_ProcessEvClearResponse()
**---------------------------------------------------------------------------
*/
void	tp_ProcessEvClearResponse( EV_ResTrrblType *psTrrbl )
{
	if( Tp_s.pSaveParamClear == NULL )
	{
		GS_DeleteTrrbl( psTrrbl );
		return;
	}
	if( psTrrbl->iRespsts == ( UINT16 )ETN_TPSUCCESS )
	{
		Tp_s.pSaveParamClear->eStatus = NA_SUCCESS;
	}
	else
	{
		Tp_s.pSaveParamClear->eStatus = FAILURE;
	}
	GS_ReturnTrrbl( Tp_s.pSaveParamClear );
	Tp_s.pSaveParamClear = NULL;
	GS_DeleteTrrbl( psTrrbl );
}
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** TP_InitConfig()
**---------------------------------------------------------------------------
*/
void	TP_InitConfig( void )
{
	ETN_TCPGetInterfaceConfig( &Tp_s.sEtnInterfaceConfig );
	ETN_TCPGetHostName( &Tp_s.sEtnHostName );
}

/*---------------------------------------------------------------------------
** TP_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	TP_ObjectTask( TASKPARAM )
{
	tp_upsTrrblType upsTrrbl;

	/*
	** Register ourselves with the message router.
	*/
	upsTrrbl.Register				= GS_NewTrrbl( MR_RegistrationTrrblType );
	upsTrrbl.Register->eRequest 	= TREQ_REGISTER_OBJECT;
	upsTrrbl.Register->iClass		= TP_CLASS_NUMBER;
	upsTrrbl.Register->pParam		= (void *)TP_xQid;
	upsTrrbl.Register->pFunc		= NULL;
	upsTrrbl.Register->iClassNameLength	= TP_CLASSNAME_LENGTH;
	upsTrrbl.Register->pClassName		= &TP_ClassName[0];
	GS_PutMsgQueue( MR_xQid, upsTrrbl.Register );

	/*
	** Process request tribbles one at a time (in an endless task loop).
	*/
	while( 1 )
	{
		/*
		** Process tribbles one at a time.
		** Make sure we've gotten an expected tribble.
		*/
		GS_MeasurePoint( CIP_TID_TP, 0xFF );
		upsTrrbl.Generic = GS_TakeMsgQueue( TP_xQid );
		GS_MeasurePoint( CIP_TID_TP, 0x00 );

		switch( upsTrrbl.Generic->eRequest )
		{
			case TREQ_RX_UNSCHEDULED_PACKET:
			case TREQ_MR_UNSCHEDULED_PACKET:
				tp_ProcessRequest( upsTrrbl.Packet );
				break;
#ifdef	EN_USE_EV_SERVICE
			case TREQ_EV_RESPONSE:
				if( upsTrrbl.EvRes->eServiceIndex == EV_SRVI_SETTCPIP )
				{
					tp_ProcessEvWriteResponse( upsTrrbl.EvRes );
				}
				else
				{
					tp_ProcessEvClearResponse( upsTrrbl.EvRes );
				}
				break;

			case TREQ_EN_PARAM_CLEAR:
				tp_ProcessParamClear( upsTrrbl.ParamClear );
				break;
#endif
		}
	}
}

/*---------------------------------------------------------------------------
** TP_Init()
**---------------------------------------------------------------------------
*/
void	TP_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; tp_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &tp_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the event.
			*/
			for( i = 0 ; tp_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( tp_EventSeed[ i ].xEid, tp_EventSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			ETN_TCPGetConfigStatus( &Tp_s.sEtnTpConfigStatus,notify_interface_change );
//======================================================================
// [NSV3 Porting] : Initialising default value of timeout
//======================================================================
			ETN_TCPGetEncapTimeout(&default_encap_timeout);
			system("/fr0/fgw/tcp_keepalive_time.sh");
#ifdef	EN_USE_EV_SERVICE
			Tp_s.xEvReqSave.psTrrbl = NULL;
			Tp_s.pSaveParamClear	= NULL;
#endif
			/*
			** Start out by setting the status to idle and allowing resets.
			*/
			TP_xQid = GS_NewTskMsg( CIP_TID_TP, CIP_EID_TP_QUEUE );
			break;

		case AB_START_TASK:
			for( i = 0 ; tp_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &tp_TaskSeed[ i ], NULL );
				AB_Wdt();
			}
			break;
	}
}

