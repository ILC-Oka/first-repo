/*
 *	Copyright (c) 1995,96 OMRON Corporation.
 *	All rights reserved.
 */

/*	NOTICE : THIS FILE INCLUDES JAPANESE CODE */


/*
******************************************************************************
DESCRIPTION:
				see. "FINS Command Reference manual"
						OMRON Corp. 1992
******************************************************************************
*/

#ifndef __finspdu_h__
#define __finspdu_h__

//#include <windef.h>
#include <Fgw/finshead.h>

#pragma pack(1)
/*
******************************************************************************
	F I N S COMMAND / RESPONSE
******************************************************************************
*/
typedef struct {
	BYTE MRC;				/* Main Request Code*/
	BYTE SRC;				/* Sub Request Code*/
} tFinsPduCommandCode, *pFinsPduCommandCode;

typedef struct {
	tFinsPduCommandCode command;	/*Command Code*/
	BYTE MRES;				/* Main RESponse code*/
	BYTE SRES;				/* Sub RESponse code*/
} tFinsPduResponseCode, *pFinsPduResponseCode;

#define	cFinsMresError_Gateway	((BYTE)0x80)	//Gateway error
#define cFinsSresError_Halt		((BYTE)0x80)	//CPU fatal error
#define	cFinsSresError_Cont		((BYTE)0x40)	//CPU non-fatal error

//macro for mask off unit error bits on response code
#define mMRES_MaskErrorBits(x)	((x) & (~cFinsMresError_Gateway) )
#define mSRES_MaskUnitErrorBits(x)	((x) & (~(cFinsSresError_Halt|cFinsSresError_Cont)) )


#define mMakeCommandCode(mrc,src) \
			((USHORT)( (((BYTE)(mrc)) <<8) | ((BYTE)(src))) )

/*
******************************************************************************
	Gateway error response
******************************************************************************
*/
typedef struct {
	tFinsPduResponseCode responseCode;
	RELAY relay;
} tFinsPduRelayErrorResponse, *pFinsPduRelayErrorResponse;

/*
******************************************************************************
	Routing Table
******************************************************************************
*/
/* Local network Table*/
typedef struct {
	BYTE netId;						/*Network Address*/
	BYTE unitId;					/*Unit Address*/
} tFinsPduOwnNetworksRec, *pFinsPduOwnNetworksRec;

typedef struct {
	BYTE numberOfNetworks;			/*num of Networks*/
	BYTE GCT;						/*GCT count*/
	tFinsPduOwnNetworksRec rec[16];	/*Local Network Items*/
} tFinsPduOwnNetworks, *pFinsPduOwnNetworks;


/*Relay Network Table*/
typedef struct {
	BYTE destNetId;					/*destination Network Address*/
	BYTE relayNetId;				/*relay network address*/
	BYTE relayNodeId;				/*relay node address*/
} tFinsPduRelayNetworkRec, *pFinsPduRelayNetworkRec;

/* FinsGateway Version1 compatibility ( type misstake)*/
typedef pFinsPduRelayNetworkRec	pFinsPduReleayNetworkRec;

typedef struct {
	BYTE numberOfNetworks;				/*num of networks*/
	tFinsPduRelayNetworkRec rec[20];	/*relay netowkr items*/
	BYTE dummy;
} tFinsPduRelayNetworks, *pFinsPduRelayNetworks;


/*Routing Table*/
typedef struct {
	tFinsPduOwnNetworks ownNetworks;
	tFinsPduRelayNetworks relayNetworks;
} tFinsPduRoutingTable, *pFinsPduRoutingTable;

typedef tFinsPduRoutingTable tFinsPduRouteTable, *pFinsPduRouteTable;

/*
******************************************************************************
	Datalink Table
******************************************************************************
*/
/*Datalink Table*/
typedef struct {
	BYTE cycleTime;				/*Cycle time*/
	BYTE assignCh[62*2];		/*LR CH# + DM CH# */
	BYTE numberOfNode;			/*num of registered nodes*/
	BYTE areaType;				/*status area type*/
	BYTE refreshCh[3];			/*status reflesh start CH*/
	BYTE startLR[4];			/*start area type + LR start CH*/
	BYTE startDM[4];			/*start area type + DM start CH*/
	BYTE nodeId[62];
} tFinsPduDatalinkTable, *pFinsPduDatalinkTable;

typedef tFinsPduDatalinkTable tFinsPduSlkDatalinkTable;
typedef pFinsPduDatalinkTable pFinsPduSlkDatalinkTable;

/*
******************************************************************************
 	SYSMAC LINK network parameter
******************************************************************************
*/
/*SLK network parameter*/
typedef struct {
	BYTE cycleTime;				/*cycle time*/
	BYTE maxNodeId;				/*max node address*/
	BYTE poleNodes;				/*num of polling nodes*/
	BYTE eventFrame;			/**/
	BYTE timerToken;			/**/
	BYTE retryCountToken;		/**/
	BYTE retryCountEvent;		/**/
	BYTE timerUser;				/**/
	BYTE bufferAddress[63*2];	/* */
	BYTE errorCyclic;			/**/
	BYTE reserved[5];			/*RESERVED*/
	BYTE masterNodeId;			/**/
	BYTE defaultNo;				/**/
} tFinsPduSlkNetworkParameter, *pFinsPduSlkNetworkParameter;

/*
******************************************************************************
 	(0x0501)
******************************************************************************
*/
typedef struct {
	BYTE szMachineType[20];
	BYTE szMachineVersion[20];
} tFinsPduMachineInfo, *pFinsPduMachineInfo;

#define C_WINSOCK_HOSTNAME_LEN	20
typedef struct {
	DWORD dwMajorVersion;
	DWORD dwMinorVersion;
	DWORD dwBuildNumber;
	DWORD dwPlatformId;
} tWindowsVersion, *pWindowsVersion;

typedef struct {
	tWindowsVersion winVersion;
	BYTE szHostName[C_WINSOCK_HOSTNAME_LEN];
} tFinsPduWindowsInfo, *pFinsPduWindowsInfo;
/*
******************************************************************************
 	　(0x0701, 0x0702)
******************************************************************************
*/
//
#define _UNDER_99(hex)	((hex) % 100)

//
typedef struct {
	BYTE year;	//
	BYTE month;
	BYTE day;
	BYTE hour;	//
	BYTE minute;
	BYTE second;
	BYTE dayofweek; //
} tFinsPduBcdDate, *pFinsPduBcdDate;

/*
******************************************************************************
 	(0x0502)
******************************************************************************
*/
//
#define SETLASTUNIT(s)		(((BYTE)(s)) | 0x80)

typedef struct {
	BYTE unitNo;	//
	BYTE szMachineType[20]; //
} tFinsPduConnectInfo, *pFinsPduConnectInfo;

/*
******************************************************************************
 	(0x0201, 0x0202, 0x0203)
******************************************************************************
*/
/**/
#define MAKESHORT(low,high)		((USHORT)(((BYTE)(low) << 8) | ((BYTE)(high))))	
#define MAKECHANNEL(s)			MAKESHORT((s).high,(s).low)
#define GETCHANNEL(s)			MAKESHORT((s).high,(s).low)
/**/
#define	MAKEDWORD(a, b)			MAKELONG(a, b)
#define SETCHANNEL(s,c)			{(s).high=HIBYTE(c); (s).low=LOBYTE(c);}
#define	SETDCHANNEL(loww,highw,dw)	\
					{SETCHANNEL(loww,LOWORD(dw)); SETCHANNEL(highw, HIWORD(dw));}

typedef struct {
	BYTE high;
	BYTE low;
} tBigEndian;

typedef tBigEndian tParameterType;
typedef tBigEndian tChannelOffset;
typedef tBigEndian tNumberOfFactor;
typedef tBigEndian tChannelSize;
typedef tBigEndian tChannelValue;

typedef struct {
	tParameterType type;
	tChannelOffset offset;
	tChannelSize size;
} tFinsPduParameter, *pFinsPduParameter; 
 
//
typedef struct {
	tFinsPduCommandCode	code;
	tFinsPduParameter	param;
} tFinsPduReadParamCommand, *pFinsPduReadParamCommand;

//
typedef struct {
	tFinsPduResponseCode code;
	tFinsPduParameter param;
	tFinsPduRouteTable table;
} tFinsPduReadParamResponse, *pFinsPduReadParamResponse;


//
typedef struct {
	tFinsPduCommandCode	code;
	tFinsPduParameter	param;
	tFinsPduRouteTable	table;
} tFinsPduWriteParamCommand, *pFinsPduWriteParamCommand;

//
typedef struct {
	tFinsPduCommandCode	code;
	tFinsPduParameter	param;
	tChannelValue		value;
} tFinsPduClearParamCommand, *pFinsPduClearParamCommand;
/*
******************************************************************************
 	
******************************************************************************
*/

/*
---------------------------------------------------
	
---------------------------------------------------
*/
/* Variable Area */
typedef struct {
	BYTE type1;						/*Var type*/
	BYTE type2;						/*Var Type*/
	BYTE startAddr1;				/*start Address*/
	BYTE startAddr2;				/*start Address*/
	BYTE wordSize1;					/*num elements*/
	BYTE wordSize2;					/*num elements*/
} tFinsPduSpecVariable, *pFinsPduSpecVariable;

/*
---------------------------------------------------
	
---------------------------------------------------
*/
typedef struct {
	BYTE type;				//Var Type
	tChannelOffset offset;	//
	BYTE relay;				//
} tFinsPduVarInfo, *pFinsPduVarInfo;

/*
---------------------------------------------------
	0x0101:	read Var Area
---------------------------------------------------
*/
/*Command Format*/
typedef struct {
	tFinsPduCommandCode	code;	//command code
	tFinsPduVarInfo	var;		//var info
	tNumberOfFactor	factor;		//num elements
} tFinsPduReadCommand, *pFinsPduReadCommand;

/*response Format*/
typedef struct {
	tFinsPduResponseCode code;	//response code
	BYTE data[1];				//data
} tFinsPduReadResponse, *pFinsPduReadResponse;

/*
---------------------------------------------------
	0x0102:	write Var area
---------------------------------------------------
*/
/*command format*/
typedef struct {
	tFinsPduCommandCode	code;	//command code
	tFinsPduVarInfo	var;		// var info
	tNumberOfFactor	factor;		// num elements
	BYTE  data[1]; 				//data
} tFinsPduWriteCommand, *pFinsPduWriteCommand;

/*
---------------------------------------------------
	0x0103:	
---------------------------------------------------
*/
/*command format */
typedef struct {
	tFinsPduCommandCode	code;	//command code
	tFinsPduVarInfo	var;		//
	tNumberOfFactor	factor;		//
	tChannelValue value;		//
} tFinsPduClearCommand, *pFinsPduClearCommand;

/*
---------------------------------------------------
	0x0104:	
---------------------------------------------------
*/

typedef struct {
	BYTE type;		//
	BYTE bitValue;	//
} tFinsPduBitValue, *pFinsPduBitValue;

typedef struct {
	BYTE type;		//
	WORD wordValue;	//
} tFinsPduChannelValue, *pFinsPduChannelValue;

/*command format*/
typedef struct {
	tFinsPduCommandCode	code;	//command code
	tFinsPduVarInfo	aVar[1];	//
} tFinsPduComplexReadCommand, *pFinsPduComplexReadCommand;

/*response format*/
typedef struct {
	tFinsPduResponseCode code;	//response code
	BYTE data[1];				//
} tFinsPduComplexReadResponse, *pFinsPduComplexReadResponse;

/*
---------------------------------------------------
	0x0105:	
---------------------------------------------------
*/
/*command format*/
typedef struct {
	tFinsPduCommandCode	code;	//command code
	tFinsPduVarInfo	src;		//
	tFinsPduVarInfo	dest;		//
	tChannelSize size;			//
} tFinsPduMoveCommand, *pFinsPduMoveCommand;

/*
---------------------------------------------------
	0x0401
---------------------------------------------------
*/
typedef tBigEndian tProgramNumber;
typedef struct {
	tFinsPduCommandCode commandCode;
	tProgramNumber programNumber;
	BYTE mode;
} tFinsPduModeChangeCommand, *pFinsPduModeChangeCommand;

typedef struct {
	tFinsPduResponseCode responseCode;
} tFinsPduModeChangeResponse, *pFinsPduModeChangeResponse;

/*
---------------------------------------------------
	0x0501
---------------------------------------------------
*/
typedef struct {
	tFinsPduCommandCode 	commandCode;
} tFinsPduControllerInfoCommand, *pFinsPduControllerInfoCommand;

typedef struct {
	tFinsPduResponseCode	responseCode;
	tFinsPduMachineInfo	machineInfo;
} tFinsPduControllerInfoResponse, *pFinsPduControllerInfoResponse;


/*
---------------------------------------------------
	0x0601
---------------------------------------------------
*/
#define	FINS_LOGGINGMSG_MAX		16

typedef tBigEndian tStopInfo; 
typedef tBigEndian tContinueInfo;
typedef tBigEndian tExistMessage;
typedef tBigEndian tFalFalsNumber;

typedef struct {
	tFinsPduCommandCode		commandCode;
} tFinsPduControllerStatusCommand, *pFinsPduControllerStatusCommand;

typedef struct {		  
	tFinsPduResponseCode responseCode;
	BYTE runStatus;
	BYTE mode;
	tStopInfo		stopInfo;		
	tContinueInfo	continueInfo;
	tExistMessage	existMessage;
	tFalFalsNumber	falFalsNumber;
	BYTE	message[FINS_LOGGINGMSG_MAX];
} tFinsPduControllerStatusResponse, *pFinsPduControllerStatusResponse;

/*
---------------------------------------------------
	0x0801
---------------------------------------------------
*/
typedef struct {
	tFinsPduCommandCode commandCode;
	BYTE data[1];
} tFinsPduEchoBackCommand, *pFinsPduEchoBackCommand;

typedef struct {
	tFinsPduResponseCode responseCode;
	BYTE data[1];
} tFinsPduEchoBackResponse, *pFinsPduEchoBackResponse;

/*
---------------------------------------------------
	0x2301
---------------------------------------------------
*/
typedef tBigEndian tNum;
typedef tBigEndian tSetReset;

typedef struct {
	tFinsPduCommandCode commandCode;
	tNum		num;
	tSetReset	setReset;
	tFinsPduVarInfo	varInfo;
} tFinsPduSetResetCommand, *pFinsPduSetResetCommand;

typedef struct {
	tFinsPduResponseCode responseCode;
	tNum		num;
	tSetReset	setReset;
	tFinsPduVarInfo	varInfo;
} tFinsPduSetResetResponse, *pFinsPduSetResetResponse;

/*
******************************************************************************
 	
******************************************************************************
*/
/*
---------------------------------------------------
	error log store format
---------------------------------------------------
*/
typedef	struct	{
	USHORT errcode;	/* */
	USHORT detcode;	/* */
	BYTE minute;	/* */
	BYTE second;	/* */
	BYTE day;		/* */
	BYTE hour;		/* */
	BYTE year;		/* */
	BYTE month;		/* */
} tFinsPduErrLogRec, *pFinsPduErrLogRec;

/*
---------------------------------------------------
	0x2102:	
---------------------------------------------------
*/
/*command format*/
typedef struct {
	tFinsPduCommandCode code;
	tBigEndian offset;
	tBigEndian nfactor;
} tFinsPduGetErrLogCommand, *pFinsPduGetErrLogCommand;

/*response format*/
/* tFinsPduGetErrLogResponse has a bug, but, be keeped for compatibility */
typedef struct _Response_Struc {
	tFinsPduResponseCode code;
	tBigEndian maxRecord;
	tBigEndian readFactor;
	tBigEndian nfactor;
	tFinsPduErrLogRec logHistory[1]; //
} tFinsPduGetErrLogResponse, *pFinsPduGetErrLogResponse;

/* tFinsPduGetErrLogResponse2 is correct */
typedef struct _Tag_tFinsPduGetErrLogResponse2 {
	tFinsPduResponseCode code;
	tBigEndian maxRecord;
	tBigEndian nfactor;
	tBigEndian readFactor;
	tFinsPduErrLogRec logHistory[1]; //
} tFinsPduGetErrLogResponse2, *pFinsPduGetErrLogResponse2;

/*
---------------------------------------------------
0x2301:	Forced set/reset
---------------------------------------------------
*/

typedef struct {
	WORD command;
	tFinsPduVarInfo	value;
} tFinsPduForceSRVarInfo,*pFinsPduForceSRVarInfo;

enum 
{ 
	eFinsForceCommand_ForceReset = 0x0000,
	eFinsForceCommand_ForceSet = 0x0001,
	eFinsForceCommand_Reset = 0x4000,
	eFinsForceCommand_Set = 0x4001,
	eFinsForceCommand_ReleaseAndOff = 0x8000,
	eFinsForceCommand_ReleaseAndOn = 0x8001,
	eFinsForceCommand_Release = 0xffff
};

typedef struct {
	tFinsPduCommandCode	code;
	tNumberOfFactor	factor;
	tFinsPduForceSRVarInfo	aVar[1];
} tFinsPduForceSRCommand,*pFinsPduForceSRCommand;

/*
---------------------------------------------------
	0x3220
---------------------------------------------------
*/
#define		C_UUID_SIZE				16
#define		C_INTERFACE_MAX			11
#define		C_METHOD_MAX			32
#define		C_INTERFACENAME_LENGTH	32
#define		C_METHODNAME_LENGTH		C_INTERFACENAME_LENGTH
#define		C_METHOD_PARAMETER_SIZE	2048
typedef BYTE	tInterfaceUUID[C_UUID_SIZE];

typedef struct {
	tBigEndian		dispId1;
	tBigEndian		dispId2;
} tMethodDispId;

/*----------------------------------------------------
 * 0x3225
 *----------------------------------------------------*/
typedef struct {
	tFinsPduCommandCode		code;
	tInterfaceUUID			uuid;
	tMethodDispId			dispId;
	BYTE					args[C_METHOD_PARAMETER_SIZE];
} tFinsPduExecuteMethodCommand;
typedef struct {
	tBigEndian				status1;
	tBigEndian				status2;
} tFinsPduMethodStatus;
typedef struct {
	tFinsPduResponseCode	code;
	tInterfaceUUID			uuid;
	tMethodDispId			dispId;
	tFinsPduMethodStatus	status;
	BYTE					args[C_METHOD_PARAMETER_SIZE];
} tFinsPduExecuteMethodResponse;

///////////////////////////////////////////
//	Data Link Table for Controller Link. //
///////////////////////////////////////////
#define C_CLKNSB_MAX_NODE				(62)
#define C_CLK_MAX_AVAILABLE_NODE		(32)	// 
typedef struct {				
	BYTE		byType;			//
	tBigEndian	offset;			//
	BYTE		byBitNo;		//
} tAreaInfo, *pAreaInfo;		

//Controller Link Datalink Table
typedef struct {
	tBigEndian	entryNodes;		//
	struct {
		tAreaInfo	status;		//
		tAreaInfo	area1;		//
		tAreaInfo	area2;		//
	} toMapArea;
	struct {
		BYTE byOrder[C_CLKNSB_MAX_NODE]; //
	} refreshNode;
	struct {
		tBigEndian area1Size;	//
		tBigEndian area2Size;	//
		tBigEndian area1Offset;	//
		tBigEndian area2Offset;	//
	} fromNodeArea[C_CLKNSB_MAX_NODE];
} tFinsPduClkDatalinkTable, *pFinsPduClkDatalinkTable;

#pragma pack()

#endif /*__finspdu_h__*/
