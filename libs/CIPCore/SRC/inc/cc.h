/****************************************************************************
**
** File Name
** ---------
**
** CC.H
**
*****************************************************************************
**
** Description
** -----------
**
** Public interfaces for the Connection Scheduling/Configuration Objects.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON  Corporation. 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef CC_H
#define CC_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Class and revision numbers.
**
**---------------------------------------------------------------------------
*/
#ifdef CS_USE_SERVICE
#define CS_CLASS_NUMBER 		 	0xf2
#define CS_REVISION 				1
#define CS_MAX_INSTANCES			1
#endif

#define CC_CLASS_NUMBER 		 	0xf3
#define CC_REVISION 				1

/*---------------------------------------------------------------------------
**
** Implimentation defined attribute revision supported.
**
**---------------------------------------------------------------------------
*/
#ifdef	CM_USE_LARGE_FOPEN
#define CC_IMP_DEFINED_REV		  	104
#else
#define CC_IMP_DEFINED_REV		  	102
#endif

/*---------------------------------------------------------------------------
**
** Class and instance attribute numbers.
**
**---------------------------------------------------------------------------
*/
#define CC_CA_REVISION					1
#define CC_CA_MAX_INSTANCE				2
#define CC_CA_NUM_INSTANCES 			3
#define CC_CA_REV_OF_IA_IMP_DEF 		8
#define CC_CA_SIGNATURE 				9

#define CC_IA_CONN_STATUS				1
#define CC_IA_CONN_FLAGS				2
#define CC_IA_DEVICE_ID 				3
#define CC_IA_INSTANCE_NUMBER			4
#define CC_IA_CONN_PARAMS				5
#define CC_IA_CONN_PATH 				6
#define CC_IA_MODULE_CONFIG1			7
#define CC_IA_CONN_NAME 				8
#define CC_IA_IMP_DEFINED				9
#define CC_IA_MODULE_CONFIG2			10
#define CC_IA_PROXY_DEVICE_ID			11
#define CC_IA_CONNECTION_DISABLE		12
#define CC_IA_SAFETY_PARAMS				13
#define CC_IA_CONN_PRAM_CRC				14
#define CC_IA_CONFIG_INSTANCE			15
#define CC_IA_ID_ALLOCATION				16
#define CC_IA_TARGET_CONN_SERIAL_NUMBER	17

/*---------------------------------------------------------------------------
**
** Class specific service codes.
**
**---------------------------------------------------------------------------
*/
#define CC_SC_KICK_TIMER			0x4b
#define CC_SC_OPEN_CONNECTION		0x4c
#define CC_SC_CLOSE_CONNECTION		0x4d
#define CC_SC_STOP_CONNECTION		0x4e
#define CC_SC_CHANGE_START			0x4f
#define CC_SC_GET_STATUS			0x50
#define CC_SC_CHANGE_COMPLETE		0x51
#define CC_SC_AUDIT_CHANGES 		0x52

#ifdef	CS_USE_SERVICE
#define CS_SC_KICK_TIMER			0x4b
#define CS_SC_READ					0x4c
#define CS_SC_CONDITIONAL_WRITE		0x4d
#define CS_SC_CHANGE_START			0x4f
#define CS_SC_BREAK_CONNECTIONS		0x50
#define CS_SC_CHANGE_COMPLETE		0x51
#define CS_SC_RESTART_CONNECTIONS	0x52
#endif

/*---------------------------------------------------------------------------
**
** General response codes and extended response codes.
** All of the common general response codes are defined in the file CI.H.
** Extended codes are shifted into the high byte for easier passing
** between functions.
**
**---------------------------------------------------------------------------
*/
#define CC_GRC_EXTENDED 		 	0xD0

#define CC_ERC_CONN_CLOSED_STOPED	0x0001
#define CC_ERC_CONN_OPEN_PEND	 	0x0002
#define CC_ERC_CONN_CLOSE_PEND	 	0x0003

#define CC_ERC_NORES_INSTANCE	  	0x0001
#define CC_ERC_NORES_MEMORY		  	0x0002

/*---------------------------------------------------------------------------
**
** Connection Flags values.
**
**---------------------------------------------------------------------------
*/
#define CC_CF_TYPE_MASK				0x01
#define CC_CF_TYPE_ORIGINATOR	 	0x00
#define CC_CF_TYPE_TARGET		 	0x01

#define CC_CF_STYLE_MASK		 	0x0E
#define CC_CF_STYLE_32_BIT_RP	 	0x00
#define CC_CF_STYLE_ZERO_LEN	 	0x02
#define CC_CF_STYLE_PURE_DATA	 	0x04
#define CC_CF_STYLE_HEART_BEAT	  	0x06
#define CC_CF_STYLE_SAFETY			0x09

/*---------------------------------------------------------------------------
**
** Transport class & trigger values.
**
**---------------------------------------------------------------------------
*/
#define CC_TCT_TRIGGER_MASK 	 	0x70
#define CC_TCT_TRIGGER_CYCLIC	 	0x00
#define CC_TCT_TRIGGER_CHANGE	 	0x10
#define CC_TCT_TRIGGER_APP		 	0x20

#define CC_TCT_CLASS_MASK		 	0x0F
#define CC_TCT_CLASS_0			 	0x00
#define CC_TCT_CLASS_1			 	0x01
#define CC_TCT_CLASS_2			 	0x02
#define CC_TCT_CLASS_3			 	0x03

/*---------------------------------------------------------------------------
**
** Connection timeout values.
**
**---------------------------------------------------------------------------
*/
#define	CC_TMO_MULTI_MASK			0x07

/*---------------------------------------------------------------------------
**
** Connection Disable Flag
**
**---------------------------------------------------------------------------
*/
#define CC_CONN_ENABLE				0x00
#define CC_CONN_DISABLE				0x01

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Class attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeClassAttributeType
{
   	LeUINT16 	iLeRevision;
   	UINT8	 	lLeMaxInstance[ 4 ];
   	UINT8	 	lLeNumInstances[ 4 ];
	UINT8		iLeImpDefinedRev[ 4 ];
   	UINT8	 	lLeNetSignature[ 4 ];
}
CC_LeClassAttributeType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Connection status.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAConnStatusType
{
	UINT8		bStatus;
   	UINT8		bPad;
   	LeUINT16	iLeExtendedStatus;
}
CC_LeIAConnStatusType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Connection flags.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAConnFlagsType
{
	LeUINT16	iLeFlags;
}
CC_LeIAConnFlagsType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Device ID.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIADeviceIdType
{
   	LeUINT16  	iLeVendorId;
   	LeUINT16  	iLeProductType;
   	LeUINT16  	iLeProductCode;
   	UINT8		bMajorRev;
   	UINT8		bMinorRev;
}
CC_LeIADeviceIdType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Instance Number.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAInstanceNumberType
{
	UINT8  		lLeInstanceNumber[ 4 ];
}
CC_LeIAInstanceNumberType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Connection parameters.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAConnParamsType
{
   	UINT8	 	bTimeoutMult;
   	UINT8	 	bClassTrigger;
   	UINT8	 	lLeOTRpi[ 4 ];
   	LeUINT16	iLeOTParams;
   	UINT8	 	lLeTORpi[ 4 ];
	LeUINT16   	iLeTOParams;
}
CC_LeIAConnParamsType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Connection path.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAConnPathType
{
   	UINT8		bOpenPathSize;
	UINT8		bPad		;
/* 	LeUINT16  	aiLePath[]; */
}
CC_LeIAConnPathType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Module configuration information.
** This structure is used for both module configuration attributes.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAModuleConfigType
{
	LeUINT16  	iLeSize;
/* 	UINT8		abData[]; */
}
CC_LeIAModuleConfigType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Connection name.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAConnNameType
{
   	UINT8  	bSize;
	UINT8  	bPad;
/* 	UINT16	aiLeName[]; */
}
CC_LeIAConnNameType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure - Implimentation defined data.
** Both the generic header and the specifics for this implimentation.
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAImpDefinedType
{
   	LeUINT16  	iLeRevision;
	LeUINT16  	iLeSize;
/* 	UINT8		abData[]; alias CC_LeIAImpDefinedDetailType */
}
CC_LeIAImpDefinedType;

#ifdef	CM_USE_LARGE_FOPEN
/*
** Format Rev.104
*/
typedef struct CC_LeIAImpDefinedDetailType
{
	/*
   	** Input (T-O) direction.
   	*/
   	LeUINT16  	iLeClassTO;
   	LeUINT16  	iLeInstanceTO;
   	LeUINT16  	iLeOffsetTO;
   	/*
   	** Output (O-T) direction.
   	*/
   	LeUINT16  	iLeClassOT;
   	LeUINT16  	iLeInstanceOT;
   	LeUINT16	iLeOffsetOT;
   	/*
   	** Schedule number.
   	*/
   	UINT8		bOTSchedule;
   	UINT8		bTOSchedule;
   	/*
   	** Status information.
   	*/
   	UINT8		bStsEnable;
   	UINT8		bPortNum;
   	UINT8		bUserNum;
   	UINT8		bPad1;
   	/*
   	** Connection size.
   	*/
   	LeUINT16	iLeConnectSizeTO;
   	LeUINT16	iLeConnectSizeOT;
   	/*
   	** Connection section information.
   	*/
   	UINT8		lLeUserConfigInfo[ 4 ];
}
CC_LeIAImpDefinedDetailType;
#else
/*
** Format Rev.102
*/
typedef struct CC_LeIAImpDefinedDetailType
{
	/*
   	** Input (T-O) direction.
   	*/
   	LeUINT16  	iLeClassTO;
   	LeUINT16  	iLeInstanceTO;
   	LeUINT16  	iLeOffsetTO;
   	/*
   	** Output (O-T) direction.
   	*/
   	LeUINT16  	iLeClassOT;
   	LeUINT16  	iLeInstanceOT;
   	LeUINT16	iLeOffsetOT;
   	/*
   	** Schedule number.
   	*/
   	UINT8		bOTSchedule;
   	UINT8		bTOSchedule;
   	/*
   	** Header Format.
   	*/
   	UINT8		bHeaderFormat;
   	UINT8		bReserved;
   	/*
   	** Status infomation.
   	*/
   	UINT8		bStsEnable;
   	UINT8		bPortNum;
   	UINT8		bUserNum;
   	UINT8		bPad1;
}
CC_LeIAImpDefinedDetailType;
#endif

/*---------------------------------------------------------------------------
**
** CC_IAConnectionDisableType
**
**---------------------------------------------------------------------------
*/
typedef struct CC_IAConnDisableType
{
   	BOOL8  	fConnDisable;
}
CC_IAConnDisableType;

/*---------------------------------------------------------------------------
**
** CC_LeIASafetyParamType
**
**---------------------------------------------------------------------------
*/
#pragma pack 1
typedef struct CC_LeIASafetyParamType
{
	UINT8 		bPad1;
	UINT8 		bPad2;
  	LeUINT16	iLeConfigCRC_L;
  	LeUINT16	iLeConfigCRC_H;
	LeUINT16	lLeConfigSignatureTime_L;
	LeUINT16	lLeConfigSignatureTime_H;
	LeUINT16	iLeConfigSignatureDate;
	LeUINT32	lLeTimeCorrectionEPI;
	LeUINT16	iTimeCorrectionConnParam;
	UINT8		bLeTargetUNID[10];
	UINT8		bLeOriginatorUNID[10];
	UINT8		iLePingIntEPIMulti[2];
	UINT8		iLeTimeCoordMsgMinMulti[2];
	UINT8		iLeNetTimeExpMulti[2];
	UINT8		bTimeoutMultiplier;
	UINT8		bMaxConsumerNumber;
}
CC_LeIASafetyParamType;
#pragma unpack

/*---------------------------------------------------------------------------
**
** CC_LeIAConnParamCRCType
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAConnParamCRCType
{
	LeUINT32	lLeConnParamCRC;
}CC_LeIAConnParamCRCType;

/*---------------------------------------------------------------------------
**
** CC_LeIAConfigInstanceType
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAConfigInstanceType
{
	LeUINT16	iLeConfigInstance;
}CC_LeIAConfigInstanceType;

/*---------------------------------------------------------------------------
**
** CC_LeIAIdAllocationType
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIAIdAllocationType
{
	BOOL8		fLeIdAllocation;
}CC_LeIAIdAllocationType;

/*---------------------------------------------------------------------------
**
** CC_LeIATargetConnSerialNumType
**
**---------------------------------------------------------------------------
*/
typedef struct CC_LeIATargetConnSerialNumType
{
	LeUINT16	iLeTargetConnSerialNum;
}CC_LeIATargetConnSerialNumType;

/*---------------------------------------------------------------------------
**
** CC_GetStatusHeaderType
**
**---------------------------------------------------------------------------
*/
typedef struct CC_GetStatusHeaderType
{
	LeUINT16	iLeIndicator;
	LeUINT16  	iLeNumStatus;
}
CC_GetStatusHeaderType;

/*---------------------------------------------------------------------------
**
** CC_GetStatusInstanceType
**
**---------------------------------------------------------------------------
*/
typedef struct CC_GetStatusInstanceType
{
	UINT8  					lLeInstanceNumber[ 4 ];
	CC_LeIAConnStatusType	sStatus;
}
CC_GetStatusInstanceType;

#ifdef	CS_USE_SERVICE
/*---------------------------------------------------------------------------
**
** Class attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct CS_LeClassAttributeType
{
   	LeUINT16	iLeRevision;
   	UINT8		lLeMaxInstance[ 4 ];
	UINT8		lLeNumInstances[ 4 ];
}
CS_LeClassAttributeType;
#endif

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern GS_MsgQueueType CC_xQid;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
#ifdef CD_SM_OBJECTS
EXTFUNC void		CC_NetModeCgangeInfo	( UINT8 NewMode );
#endif
EXTFUNC TASKRETURN	CC_ObjectTask			( TASKPARAM );
EXTFUNC	void		CC_Init					( AB_ParamType nParam );

#endif

