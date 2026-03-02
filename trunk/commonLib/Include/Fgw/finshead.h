/*
 *	Copyright (c) 1995,96 OMRON Corporation.
 *	All rights reserved.
 */

/*	NOTICE : THIS FILE INCLUDES JAPANESE CODE */

#ifndef _FINSHEAD_H_
#define _FINSHEAD_H_

#include <Fgw/fins.h>

/*
=====================================================================
 　V E R S I O N   I N F O R M A T I O N
=====================================================================
*/
/*
 *  Release Version 1.00 for "FinsGW32.DLL" 
 */
#define FGW_CURRENT_MAJOR_VERSION			1
#define FGW_CURRENT_MINOR_VERSION			0
#define FGW_CURRENT_REVISION				0

/*
=====================================================================
 　B A S I C   D E F I N I T I O N S
=====================================================================
*/

//Unit Name Max Size ( Bytes)
#define MAX_COMMENT_SIZE  			16					

/*
 * PROTOCOL TYPE ID
 */
// FINS Message
#define C_PROTOCOL_FINS				((USHORT)0x0000)
// EVENT Message
#define C_PROTOCOL_EVENT			((USHORT)0x0001)
// IO CONTROL Message（depend on a Network Provider）
#define C_PROTOCOL_IOCTL			((USHORT)0x0002)

//Temperature Controler RAW Protocol
#define C_PROTOCOL_TEMPERATURE_RAW	((USHORT)20)

//SYSNET/SYSMAC NET C-mode Command
#define C_PROTOCOL_SYSNET_CMODE		((USHORT)30)

// PLC SYSMAC N1 Toolbus
#define C_PROTCOL_TOOLBUS_N1_RAW	((USHORT)31)

//Maximum Types on FinsGateway
#define C_PROTOCOL_MAXTYPES			((USHORT)64)

//Invalid Protocol Type
#define C_PROTOCOL_INVALID_TYPE		((USHORT)0xFFFF)

// 
//　
#define mInvalidProtocol(gwpci)		(C_PROTOCOL_MAXTYPES < (gwpci).usProtoType)

/*
 * Event Type
 */
// Event For Routing Table Chenged
#define C_EVENT_TYPE_ROUTE_CHANGE	0


/*
 * Type of Property
 */
#define C_PROPERTY_INITIALIZED		((UINT)0x00000000) 

//Local inter-unit message
#define C_PROPERTY_TO_LOCAL_UNIT	((UINT)0x00000001) 
//outer Node on Local Net message
#define C_PROPERTY_TO_OTHER_NODE	((UINT)0x00000002) 
//relay net message
#define C_PROPERTY_TO_OTHER_NET		((UINT)0x00000004)
//Broadcast on local net
#define C_PROPERTY_BROADCAST		((UINT)0x00000008)

//application message
#define C_PROPERTY_FROM_APPLICATION	((UINT)0x00000010)

//Local message
#define C_PROPERTY_LOCAL_MESSAGE	((UINT)0x00000100)


/*
=====================================================================
 　M A C R O   P R O C E D U R E S
=====================================================================
*/

/* 
 * usage:
 *	 mInitProperty(Var)
 * description:
 *  　initialize property
 */
#define mInitProperty(gwpci)	(((gwpci).uProperty) &= C_PROPERTY_INITIALIZED)

/* 
 * usage:
 *	 mSetProperty(Var, C_PROPERTY_TO_MY_MESSAGE | C_PROPERTY_LOCAL_MESSAGE)
 * description:
 *  
 */
#define mSetProperty(gwpci,c)	(((gwpci).uProperty) |= (c))
#define mResetProperty(gwpci,c)	(((gwpci).uProperty) &= ~(c))

/* usage:
 *	 mTestProperty(Var, C_PROPETRY_TO_MY_MESSAGE | C_PROPERTY_LOCAL_MESSAGE)
 * description:
 */
#define mTestProperty(gwpci,c)	((((gwpci).uProperty) & (c)) != 0) 											


/*
 * macros for FINS Command/Response
 */
#define __mTestResponseBit(pHead)	((pHead)->finsPci.ICF & C_FINS_PCI_ICF_RESPONSE_DATA)

#define mIsFinsCommand(pHead)	(__mTestResponseBit(pHead) == 0x00)
#define mIsFinsResponse(pHead)	(!mIsFinsCommand(pHead))

#define mIsFromApplication(pHead) mTestProperty((pHead)->gwPci, C_PROPERTY_FROM_APPLICATION)

#define mIsBroadcast(pHead)		mTestProperty((pHead)->gwPci, C_PROPERTY_BROADCAST)

/*
=====================================================================
 　B A S I C   T Y P E   D E F I N I T I O N S
=====================================================================
*/


#pragma	pack(1)

//Struct for Version
typedef struct _Version_Struc {
	BYTE		Major;		//major version
	BYTE		Minor;		//minor version
	BYTE		Revision;	//revision
	BYTE		Reserved;	//reserved
} FGW_VERSION;

//FINS Transport Address
typedef struct _FinsTAddress_Struc {
	BYTE		byNetAddr;	//network address
	BYTE		byNodeAddr;	//node address
	BYTE		byUnitAddr;	//unit address
} FINSADDR, *PFINSADDR, *LPFINSADDR;
//
////for compatibility
//typedef FINSADDR FINSADR, *PFINSADR, *LPFINSADR;
//
typedef struct _RelayNetwork_Struc {
	BYTE		byNetAddr;	//relay network address
	BYTE		byNodeAddr;	//relay node address
} RELAY;
//
typedef struct _TypeInfo_Struc {
	USHORT		usType;
} TYPEINFO;
//
////
////
typedef struct _FinsGatePci {
	UINT		uProperty;	// Property
	USHORT		usProtoType;//Protocol Type
	BYTE		byLocalDU;	//
	BYTE		byLocalSU;	//
	DWORD		sizeofData;	//data length except FINSHEAD
	union {
		RELAY		relay;	//
		TYPEINFO	event;	//
		TYPEINFO	ioctl;	//
	} u;
}	GWPCI, *PGWPCI, *LPGWPCI;
//
////Header
typedef struct _FinsHeader {
	GWPCI		gwPci;		//
	FINSPCI		finsPci;	//
}	FINSHEAD, *PFINSHEAD, *LPFINSHEAD;


#pragma pack()

#endif	/*_FINSHEAD_H_*/
