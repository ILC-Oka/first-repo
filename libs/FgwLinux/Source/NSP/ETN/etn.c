/*
 *	(c) Copyright OMRON Corporation 1998,2001
 *		All Rights Reserved
 */
#ifdef __USAGE
%C 

%C is The ETN_UNIT of FinsGatewayLinux
#endif

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <netinet/udp.h>
#include <netdb.h>
//#include <unix.h>
#include <pthread.h>
#include <linux/if.h>

#include <Fgw/FgwConfig.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/finsgw.h>
#include <Fgw/finspdu.h>
#include <Fgw/FinsResp.h>
#include <Fgw/FgwLog.h>
#include <Fgw/FgwProfile.h>
#include <Fgw/EvtMem.h>

//----------------------------------------------------
// External Function Prototypes
//----------------------------------------------------
extern unsigned long inet_addr(const char *cp);

#define cETNPROFILE_SECTIONNAME		"ETN"
#define cETNPROFILE_ENTRYNAME		cETNPROFILE_SECTIONNAME
#define cETNPROFILE_FINSSECTION		"ETN/FINS"
#define cETNPROFILE_IPTABLESECTION	"ETN/IpTable"
#define cETNPROFILE_IPTABLEENTRY	"IpTable"
#define cETNPROFILE_IPTABLEPROXY	"IpTableProxy"
#define cETNPROFILE_RES2765			"Res2765"
#define	cPROFILE_PORTNUM			"UdpPortNumber"

#define cSYSPROFILE_ETHSECTION		"Ethernet"
#define	cSYSPROFILE_GATEWAY			"IPRouter"
#define	cSYSPROFILE_FILENAME		"System.ini"

typedef struct _HeadAndData {
	FINSHEAD	head;
	BYTE		data[2048];
} tHeadAndData, *pHeadAndData;

#pragma pack(1)
typedef struct _tagIpTable {
	BYTE				dummyZero;
	NODEID				nodeId;
	struct in_addr		ipaddr;
} tIpTableRec, *pIpTableRec;
//#pragma pack()

#define cIPTABLE_MAXENTRY	100
tIpTableRec			gIpTable[cIPTABLE_MAXENTRY];
struct in_addr		gIpTableProxyAddr;
char				gIPTblIx[256];
struct in_addr		gIpRouterAddr;

tHeadAndData		rhd;
tHeadAndData		shd;
tHeadAndData 		chd;

BOOL				gExitFlag;
UNITID				gUnitId;
NODEID				gNodeId;
HANDLE				gLog;
HNET				hFinsSender;
HNET				hFinsReceiver;
int					gSocket;
int					gUdpPortNumber;
int					gRes2765;
int					gThreadRet;
long				gMyIpAddress;
pthread_t			gThreadId;			// thread handler
pthread_attr_t		gThreadAttr;		// thread attribute

//--------------------------------
// Error Log
//--------------------------------
enum
{
	eLogStart, 
	eLogTerminate,
	eLogSignalReceived,
	eLogFork,
	eLogFinsNew,
	eLogGetUnitId,
	eLogBind,
//	eLogNoIpTable,
	eLogSendto,
	eLogRecvfrom,
	eLogRecvFew,
//	eLogFindNode,
	eLogDupFins,
	eLogEnd
};
static tFgwLogMessageForm gLogForms[eLogEnd+1] = 
{
	{ eLogStart, "start to running" },
	{ eLogTerminate, "stop to running" },
	{ eLogSignalReceived, "signal received (signo=%d)" },
	{ eLogFork, "fork failed: errno %d, %s" },
	{ eLogFinsNew, "Fins_new failed" },
	{ eLogGetUnitId, "couldn't get UnitId from Profile" },
	{ eLogBind, "bind error: errno %d, %s" },
//	{ eLogNoIpTable, "no IP Talbe entry on this system" },
	{ eLogSendto, "sendto failed: errno %d, %s" },
	{ eLogRecvfrom, "recvfrom error: errno %d, %s" },
	{ eLogRecvFew, "recvfrom has less length: errno %d, %s" },
//	{ eLogFindNode, "coudn't find node %d on IpTable" },
	{ eLogDupFins, "Fins_duplicate failed" },
	{ cFGWLOG_MSGTERMINATE, NULL }
};

#ifdef DEBUG
	#define		DBP(x)		printf		x
#else
	#define		DBP(x)
#endif

void signal_handler(int signalNumber_nouse)
{
	(void)signalNumber_nouse;
	gExitFlag = TRUE;
}

// Check whether NTLK has not yet been connected with PLC in the case of relay net
static int tr0_read(void)
{
	int		dataTR1001 = 0;
	EM_ADDRESS	emAddr;
	HANDLE		hMem;

	emAddr.byTypeOfFactor = EM_WORD_TYPE;
	emAddr.byLocateOnWord = 0;
	emAddr.dwWordOffset = 1001;
	emAddr.dwNumberOfFactors = 1;

	hMem = Em_openMemory( "$TR", 0);
	Em_readMemory( hMem, &emAddr, &dataTR1001, 2 );
	Em_closeMemory( hMem );
	return	dataTR1001;
}

// Store IP table to SubProfile(Etn.ini)
// It is called from FinsService2750()
static BOOL IpTable_store(void)
{
	int index;
	char iptableStr[1024];
	char* strPtr = iptableStr;
	BYTE* inaddrPtr;

	memset(iptableStr, 0, sizeof(iptableStr));

	for( index = 0; index < cIPTABLE_MAXENTRY; index++ )
	{
		if ( gIpTable[index].nodeId == 0 )
			break;

		inaddrPtr = (BYTE*)(&gIpTable[index].ipaddr);
		strPtr += sprintf( (char*)strPtr, "(%d,%d.%d.%d.%d)",
						gIpTable[index].nodeId,
						inaddrPtr[0],
						inaddrPtr[1],
						inaddrPtr[2],
						inaddrPtr[3]
						);
	}

	DBP(("new iptable = %s\n", iptableStr));
	FgwProfile_setString(
			cETNPROFILE_IPTABLESECTION,
			cETNPROFILE_IPTABLEENTRY,
			iptableStr,
			cFGWMSGPROFILE_FILENAME 
			);

	return TRUE;
}

// It is called from IpTable_load()
static BOOL isValidIpAddress( u_long ipaddr )
{
	u_long netid, hostid, subnet;

	if ( IN_CLASSA(ipaddr) )
		subnet = IN_CLASSA_NET;
	else if ( IN_CLASSB(ipaddr) )
		subnet = IN_CLASSB_NET;
	else 
		subnet = IN_CLASSC_NET;

	netid  = ipaddr &  subnet;
	hostid = ipaddr & ~subnet;

	if ( (netid==0) || (hostid==0) || (netid==subnet) || (hostid==~subnet) )
		return FALSE;

	return TRUE;
}

// It is called from IpTable_load()
static BOOL getIpTableProxyByProfile( void )
{
	struct hostent* host;
	char proxyStr[500];

	FgwProfile_getString(
			cETNPROFILE_IPTABLESECTION,
			cETNPROFILE_IPTABLEPROXY,
			"",
			proxyStr,
			sizeof(proxyStr),
			cFGWMSGPROFILE_FILENAME 
			);

	if ( strlen(proxyStr) > 0 )
	{
		host = gethostbyname(proxyStr);
		if ( host != NULL )
			gIpTableProxyAddr = *((struct in_addr*)host->h_addr);
		else
			gIpTableProxyAddr.s_addr = inet_addr(proxyStr);

		return TRUE;
	}

	return FALSE;
}

//----------------------------------------
// It is called from main()
//----------------------------------------
#define mIsValidNodeId(n)	( ((n) >= 0x00) && ( (n) <= 0xff) )
static BOOL IpTable_load(void)
{
	char iptableStr[1024];
	char* nodeStr;
	int index;
	BOOL bGotProxy;

	// Table of { NodeID -> index of IpTable }
	memset(gIPTblIx, -1, sizeof(gIPTblIx) );

	//clear IP Table
	memset(gIpTable, 0, sizeof(gIpTable));

	bGotProxy = getIpTableProxyByProfile();

	FgwProfile_getString(
			cETNPROFILE_IPTABLESECTION,
			cETNPROFILE_IPTABLEENTRY,
			"",
			iptableStr,
			sizeof(iptableStr),
			cFGWMSGPROFILE_FILENAME 
			);

	if ( ! iptableStr[0] && ! bGotProxy )
		return FALSE;

	nodeStr = strtok(iptableStr, " ,)(\n");
	if ( nodeStr == NULL )
		return FALSE;

	index = 0;
	do
	{
		int nodeId;

		if ( FgwStringToNumeric(nodeStr, &nodeId, 0) )
		{
			char* ipaddrStr;
			struct hostent* host;
			tIpTableRec rec;

			ipaddrStr = strtok( NULL, " ,)(\n");
			if ( ipaddrStr == NULL )
				break;

			host = gethostbyname(ipaddrStr);
			if ( host != NULL )
				rec.ipaddr = *((struct in_addr*)host->h_addr);
			else
				rec.ipaddr.s_addr = inet_addr(ipaddrStr);

			if ( mIsValidNodeId(nodeId) && isValidIpAddress(rec.ipaddr.s_addr) )
			{
				rec.nodeId = nodeId;
				gIpTable[index] = rec;
				gIPTblIx[nodeId] = index;

				index++;
				if ( index >= cIPTABLE_MAXENTRY )
					break;
			}
		}

		nodeStr = strtok(NULL, " ,)(\n");
	}while( nodeStr );

	return TRUE;
}

//----------------------------------------------------
// It is called from Etn_Socket_Send()
//----------------------------------------------------
static pIpTableRec IpTable_findByNodeId( NODEID nodeId )
{
#if 1
	pIpTableRec		pp = gIpTable;
	pIpTableRec		pE = pp + cIPTABLE_MAXENTRY;

	while( pp != pE )
	{
		if ( pp->nodeId == 0 )
			break;

		if ( pp->nodeId == nodeId )
			return pp;

		pp++;
	}

	return NULL;
#else
	char	ix = gIPTblIx[nodeId];
	if ( ix < 0 )
		return	NULL;
	return	&gIpTable[(int)ix];
#endif
}

//----------------------------------------------------
// It is called from FinsService2760()
//----------------------------------------------------
static int IpTable_getNumContents(void)
{
	pIpTableRec		pp = gIpTable;
	pIpTableRec		pE = pp + cIPTABLE_MAXENTRY;

	while( pp != pE )
	{
		if ( pp->nodeId == 0 )
			break;

		pp++;
	}

	return pp - gIpTable;
}


//----------------------------------------------------
BOOL getProfile(void)
{
	int nodeId;

	//Initializing global variables
	gExitFlag = FALSE;
	gUnitId = 17;
	gNodeId = 40;
	hFinsSender = hFinsReceiver = NULL;
	gSocket = 0;
	gUdpPortNumber = 9600;
	gMyIpAddress = 0;
	gRes2765 = 0;

	//My Unit Number
	{
		int unitId;
		BOOL bResult;

		bResult = FgwProfile_getUnitId( cFGWMSGPROFILE_FILENAME,
										cETNPROFILE_ENTRYNAME,
										&unitId
										);
		if ( ! bResult )
		{
			FgwLog_report(gLog, LOG_INFO, eLogGetUnitId, gLogForms, NULL, 0);
			return FALSE;
		}
		gUnitId = unitId;
		DBP(("gUnitId=%d\n", gUnitId ));
	}

	//My Node Number
	{
		char nodeIdStr[50];
		FgwProfile_getString(	cETNPROFILE_FINSSECTION,
								cPROFILE_NODEID,
								"40",
								nodeIdStr,
								sizeof(nodeIdStr),
								cFGWMSGPROFILE_FILENAME 
								);
		FgwStringToNumeric(nodeIdStr, &nodeId, 0);
		gNodeId = nodeId;
		DBP(("gNodeId=%d\n", gNodeId ));
	}

	//Ethernet Port Number (default=9600)
	{
		char PortNumStr[50];
		FgwProfile_getString(	cETNPROFILE_FINSSECTION,
								cPROFILE_PORTNUM,
								"9600",
								PortNumStr,
								sizeof(PortNumStr),
								cFGWMSGPROFILE_FILENAME 
								);
		FgwStringToNumeric(PortNumStr, &gUdpPortNumber, 0);
		DBP(("gUdpPortNumber=%d\n", gUdpPortNumber ));
	}

	//Default Gateway
	{
		struct hostent* host;
		char tmpStr[50];
		BYTE* p;

		FgwProfile_getString(
				cSYSPROFILE_ETHSECTION,
				cSYSPROFILE_GATEWAY,
				"",
				tmpStr,
				sizeof(tmpStr),
				cSYSPROFILE_FILENAME 
				);

		if ( strlen(tmpStr) > 0 )
		{
			host = gethostbyname(tmpStr);
			if ( host != NULL )
				gIpRouterAddr = *((struct in_addr*)host->h_addr);
			else
				gIpRouterAddr.s_addr = inet_addr(tmpStr);
		}

		p = (BYTE*)&gIpRouterAddr.s_addr;
		// If it is 0.0.0.0, do not
		if ( gIpRouterAddr.s_addr ){
			sprintf(tmpStr, "route add default gw %d.%d.%d.%d", p[0], p[1], p[2], p[3] );
			// Maybe it needs the root priviledge!!
			system( tmpStr );
		}
	}

	//2765 response type (default=0 [127.0.0.1])
	{
		char Res2765[50];
		FgwProfile_getString(	cETNPROFILE_FINSSECTION,
								cETNPROFILE_RES2765,
								"0",
								Res2765,
								sizeof(Res2765),
								cFGWMSGPROFILE_FILENAME 
								);
		FgwStringToNumeric(Res2765, &gRes2765, 0);
		DBP(("gRes2765=%d\n", gRes2765 ));
	}

	return TRUE;
}

//----------------------------------------------------
BOOL openFins(void)
{
	//-----------------------------------------
	// open FinsMsg port as UnitID
	//-----------------------------------------
	hFinsReceiver = Fins_new(gUnitId, "FGW-ETN");
	if ( hFinsReceiver == NULL )
	{
		FgwLog_report(gLog, LOG_ERR, eLogFinsNew, gLogForms, NULL, 0);
		return FALSE;
	}

	//-----------------------------------------
	// put this Unit as Network Provider
	//-----------------------------------------
	Fins_changeNetworkProvider( hFinsReceiver, gNodeId, 2048);

	//-----------------------------------------------
	// Duplicate FINS port for sending
	//-----------------------------------------------
	hFinsSender = Fins_duplicateHandleForSender( gUnitId, "ETN");
	if ( hFinsSender == NULL )
	{
		FgwLog_report(gLog, LOG_ERR, eLogDupFins, gLogForms, NULL, 0);
		return FALSE;
	}

	return TRUE;
}

//----------------------------------------------------
int openSocket(void)
{
	//-----------------------------------------
	// open a socket as DataGram/UDP
	//-----------------------------------------
	gSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

	if ( gSocket != -1 )
	{
		struct ifreq		ifr;
		struct sockaddr_in	in_addr;

		// set non-blocking mode
	//	int		nonblock = 1;
	//	ioctl( gSocket, FIONBIO, &nonblock );

		// get my IP address for automatic node-IP address conversion
		ifr.ifr_addr.sa_family = AF_INET;
		strcpy( ifr.ifr_name, "eth0" );
		ioctl( gSocket, SIOCGIFADDR, &ifr );
		gMyIpAddress = ((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr.s_addr;
		DBP(("gMyIpAddress=%lX\n", gMyIpAddress ));

		//-----------------------------------------
		// bind this socket as FINS port (default port #9600)
		//-----------------------------------------
		in_addr.sin_family = AF_INET;
		in_addr.sin_addr.s_addr = htonl(INADDR_ANY);
		in_addr.sin_port = htons(gUdpPortNumber);

		if ( bind( gSocket, (struct sockaddr*)&in_addr, sizeof(in_addr)) < 0 )
		{
			FgwLog_report(gLog, LOG_ERR, eLogBind, gLogForms, NULL, 1, errno, strerror(errno));
			close(gSocket);
			gSocket = -1;
		}
	}
	
	return gSocket;
}



//----------------------------------------------------
void Etn_Socket_Send( int datalen )
{
	int 		ret;
	long		ipaddr;
	int			nodeadr;

	if ( mTestProperty(rhd.head.gwPci, C_PROPERTY_TO_OTHER_NET) )
	{
		// For relay net, use the relay node number described on FINSGW block of FINSHEAD.
		nodeadr = rhd.head.gwPci.u.relay.byNodeAddr;
	}
	else
	{
		// For local net, use the node number of my network described on FINSPCI block of FINSHEAD.
		nodeadr = rhd.head.finsPci.DA1;
	}

	// decide the IP address to send
	{
		// if node exists in IP_table, use its IP addr
		pIpTableRec	iptableRec = IpTable_findByNodeId( nodeadr );

		if ( iptableRec != NULL )
		{
			ipaddr = iptableRec->ipaddr.s_addr;
		}
#if 0
		else if ( gIpTableProxyAddr.s_addr != 0 )
		{
			ipaddr = gIpTableProxyAddr.s_addr;
		}
#endif
		else
		{
			// IP address{HH.HL.LH.LL} is stored as the order { LL.LH.HL.HH } on both ipaddr and gMyIpAddress
			ipaddr = (gMyIpAddress & 0x00FFFFFF) | (((unsigned int)nodeadr) << 24); 
		}
	}

	{
		struct sockaddr_in	to;

//		memset( &to, 0, sizeof(to));
		to.sin_family      = AF_INET;
		to.sin_port        = htons(gUdpPortNumber);
		memcpy( &to.sin_addr.s_addr,  &ipaddr, sizeof(ipaddr));
		memset( &to.sin_zero, 0, sizeof(to.sin_zero));
//		to.sin_len = sizeof(ipaddr);

		//The GWPCI block of FINSHEAD is not included in ethernet message.
		datalen += sizeof(FINSPCI);

		// send a FINS message on Ethernet
		ret = sendto( gSocket, &rhd.head.finsPci, datalen, 0, (struct sockaddr *)&to, sizeof(to) );
		if( ret < 0 ) 
		{
			FgwLog_report(gLog, LOG_WARNING, eLogSendto, gLogForms, NULL, 0, errno, strerror(errno));
		}
	}
}

//----------------------------------------------------
// FinsService0501 : information of the unit identification
//----------------------------------------------------
static DWORD FinsService0501(	//return value - response Size
	BYTE* command,
	DWORD commandSize_nouse,
	BYTE* response
	)
{
//#pragma pack(1)
//						"01234567890123456789"
#define cMODELNAME 		"ETN_UNIT/NS-Series  "
#define cVERSIONNAME	"V2.50               "
	struct _resp {
		tFinsPduResponseCode code;
		tFinsPduMachineInfo info;
	} *resp = (struct _resp*)response;
//#pragma pack()

	(void)commandSize_nouse;
	resp->code.command.MRC = command[0];
	resp->code.command.SRC = command[1];
	resp->code.MRES = 0;
	resp->code.SRES = 0;
	memcpy(resp->info.szMachineType, cMODELNAME, sizeof(resp->info.szMachineType));
	memcpy(resp->info.szMachineVersion, cVERSIONNAME, sizeof(resp->info.szMachineVersion));

	return sizeof(struct _resp);
}

//----------------------------------------------------
// FinsService2750 : save IP address table to Etn.ini
//----------------------------------------------------
static DWORD FinsService2750(
	BYTE* command,
	DWORD commandSize,
	BYTE* response
	)
{
//#pragma pack(1)
	struct _Command2750_Struct {
		tFinsPduCommandCode code;
		tBigEndian numRecs;
		tIpTableRec recs[1];
	} *finsCommand = ( struct _Command2750_Struct*)command;
	struct _responseStruct {
		tFinsPduResponseCode code;
	} *resp = (struct _responseStruct*)response;
//#pragma pack()
	int numRecs;

	resp->code.command.MRC = command[0];
	resp->code.command.SRC = command[1];
	resp->code.MRES = 0;
	resp->code.SRES = 0;

	//------------------
	//command size check
	//------------------
	if ( commandSize < (sizeof(*finsCommand) - sizeof(tIpTableRec)) )
	{
		return FgwMsgManip_makeResponse(command, response, MRES_FORM_ERR, SRES_COM_LEN_LESS);
	}

	//get numRecs as intel value
	numRecs = GETCHANNEL(finsCommand->numRecs);

	if ( (numRecs < 0 ) || ( numRecs  > (int)(sizeof(gIpTable)/sizeof(tIpTableRec))) )
	{
		return FgwMsgManip_makeResponse(command, response, MRES_PARA_ERR, SRES_PARA_ERR);
	}
	if ( ((numRecs-1)*sizeof(tIpTableRec)+sizeof(*finsCommand)) != commandSize )
	{
		return FgwMsgManip_makeResponse(command, response, MRES_FORM_ERR, SRES_CNT_NO_MATCH);
	}

	if ( numRecs > 0 )
	{
		int index;

		//check FINS node ID and IP address
		for ( index = 0; index < numRecs; index++ )
		{
			if ( finsCommand->recs[index].dummyZero != 0 )
				return FgwMsgManip_makeResponse(command, response, MRES_PARA_ERR, SRES_PARA_ERR);

			if ( ! isValidIpAddress(finsCommand->recs[index].ipaddr.s_addr) )
				return FgwMsgManip_makeResponse(command, response, MRES_PARA_ERR, SRES_PARA_ERR);
		}

		//clear the IP Table
		memset(gIpTable, 0, sizeof(gIpTable));

		//set new recs on the IP Table
		memcpy( gIpTable, finsCommand->recs, sizeof(tIpTableRec)*numRecs);

		//store the IP table
		IpTable_store();
	}

	return sizeof(*resp);
}

//----------------------------------------------------
// FinsService2760 : send IP address table records
//----------------------------------------------------
static DWORD FinsService2760(
	BYTE* command,
	DWORD commandSize,
	BYTE* response
	)
{
//#pragma pack(1)
	struct _Command2760_Struct {
		tFinsPduCommandCode code;
		tBigEndian numRecords;
	} *finsCommand = ( struct _Command2760_Struct*)command;
	struct _responseStruct {
		tFinsPduResponseCode code;
		tBigEndian maxRecords;
		tBigEndian numContents;
		tBigEndian numRecords;
		tIpTableRec recs[1];
	} *resp = (struct _responseStruct*)response;
//#pragma pack()
	WORD numRecs;
	int numContents;

	resp->code.command.MRC = command[0];
	resp->code.command.SRC = command[1];
	resp->code.MRES = 0;
	resp->code.SRES = 0;

	//------------------
	//command size check
	//------------------
	if ( commandSize < sizeof(*finsCommand) )
	{
		return FgwMsgManip_makeResponse(command, response, MRES_FORM_ERR, SRES_COM_LEN_LESS);
	}
	if ( commandSize > sizeof(*finsCommand))
	{
		return FgwMsgManip_makeResponse(command, response, MRES_FORM_ERR, SRES_COM_LEN_OVER);
	}

	//resonse size check

	//get num records on intel
	numRecs = GETCHANNEL(finsCommand->numRecords);
	numContents = IpTable_getNumContents();
	if ( numRecs > numContents )
		numRecs = numContents;

	//stuff some values on response
	SETCHANNEL(resp->maxRecords, sizeof(gIpTable)/sizeof(tIpTableRec));
	SETCHANNEL(resp->numContents, numContents);
	SETCHANNEL(resp->numRecords, numRecs);

	if ( numRecs > 0 )
		memcpy( resp->recs, gIpTable, sizeof(tIpTableRec)*numRecs);

	return sizeof(*resp) + (sizeof(tIpTableRec)*(numRecs-1));
}

//----------------------------------------------------
// FinsService2765 : read my ip address and node
//----------------------------------------------------
static DWORD FinsService2765(
	BYTE* command,
	DWORD commandSize,
	BYTE* response
	)
{
	response[ 0] = 0x27;
	response[ 1] = 0x65;

	if ( commandSize < 2 )
		return FgwMsgManip_makeResponse(command, response, MRES_FORM_ERR, SRES_COM_LEN_LESS);
	if ( commandSize > 2)
		return FgwMsgManip_makeResponse(command, response, MRES_FORM_ERR, SRES_COM_LEN_OVER);

	response[ 2] = 0;
	response[ 3] = 0;
	response[ 4] = 0;
	response[ 5] = 1;
	response[ 6] = 0;
	response[ 7] = gNodeId;
	if ( gRes2765 ){
		response[ 8] = gMyIpAddress;
		response[ 9] = gMyIpAddress >>  8;
		response[10] = gMyIpAddress >> 16;
		response[11] = gMyIpAddress >> 24;
	}else{
		response[ 8] = 127;
		response[ 9] = 0;
		response[10] = 0;
		response[11] = 1;
	}

	return 12;
}

//----------------------------------------------------
//----------------------------------------------------
void FinsService(
	pHeadAndData phd,		// &shd or &rhd
	DWORD cmdLen,
	struct sockaddr_in* ipAddr
)
{
	DWORD rspLen;
	pFinsPduCommandCode command = (pFinsPduCommandCode)(phd->data);

	switch( mMakeCommandCode(command->MRC, command->SRC))
	{
	case 0x0501:	rspLen = FinsService0501( phd->data, cmdLen, chd.data );	break;
	case 0x2760:	rspLen = FinsService2760( phd->data, cmdLen, chd.data );	break;
	case 0x2765:	rspLen = FinsService2765( phd->data, cmdLen, chd.data );	break;
	case 0x2750:	rspLen = FinsService2750( phd->data, cmdLen, chd.data );	break;
	default:		rspLen = FgwMsgManip_makeResponse( phd->data, chd.data, MRES_NO_DEF_ERR, SRES_NO_DEF_COM );break;
	}
	
	//-------------------------------------------
	FinsHead_composeResponse( &chd.head, &(phd->head) );
	if ( chd.head.finsPci.SA1 == C_FINS_PCI_DA1_BROADCAST)
	{
		chd.head.finsPci.SA1 = gNodeId;
	}

	if ( ! ipAddr )
	{
		Fins_sendData(hFinsReceiver, &chd.head, chd.data, rspLen);
	}
	else
	{
		int	ret;

		rspLen += sizeof(FINSPCI);
		
#ifdef DEBUG
		DumpDataPrint2(stdout, &chd.head.finsPci, rspLen);
#endif

		ret = sendto( gSocket, &chd.head.finsPci, rspLen, 0, (struct sockaddr *)ipAddr, sizeof(struct sockaddr_in) );
		if( ret < 0 ) 
		{
			FgwLog_report(gLog, LOG_WARNING, eLogSendto, gLogForms, NULL, 0, errno, strerror(errno));
		}
	}
}

//----------------------------------------------------
// receiver: 
//	1) receive from FGW
//	2) send to Ethernet
//----------------------------------------------------
int receiver(void)
{
	while ( !gExitFlag )
	{
		//-----------------------------------------------
		// Waiting for receive a data from FGW
		//-----------------------------------------------
		int		len = Fins_receiveData( hFinsReceiver, &rhd.head, rhd.data, sizeof(rhd.data), INFINITE );

		if ( len < 0 )
		{
			continue;
		}

		if( C_PROTOCOL_FINS != rhd.head.gwPci.usProtoType )
		{
			continue;
		}

		if ( Fins_IsOwnMessage(hFinsReceiver, &rhd.head))
		{
			// parse a message to myself (to FgwEtn)
			FinsService( &rhd, len, NULL );
		}
		else
		{
			// send a FINS message to Ethernet
			Etn_Socket_Send( len );
		}
	}

	return 0;
}

//----------------------------------------------------
// sender: 
//	1) duplicate handle for sending FINS message
//	2) receive from Ethernet
//	3) send to FGW
//----------------------------------------------------
void* sender(void* no_use)
{
	struct sockaddr_in		from;
	int						fromAddrLen;
	int						bConnectedNTLK = 0;

	while ( !gExitFlag )
	{
		//-----------------------------------------------
		// waiting for receive a data from Ethernet
		//-----------------------------------------------
		int cSize;
		int	fromlen = sizeof(shd.head.finsPci) + sizeof(shd.data);

		fromAddrLen = sizeof(from);
		cSize = recvfrom( gSocket, &shd.head.finsPci, fromlen, 0, (struct sockaddr *)&from, (socklen_t *)&fromAddrLen );
		if ( cSize < 0 )
		{
			if ( errno == 11 )
			{
				//Retry after waiting a while if not received because of non-blocking mode
				usleep( 50 );
				continue;
			}

			FgwLog_report(gLog, LOG_WARNING, eLogRecvfrom, gLogForms, NULL, 0, errno, strerror(errno));
			continue;
		}

		// The FINS command has 2 bytes at least.
		if ( cSize < (int)(sizeof(FINSPCI)+2) )
		{
			FgwLog_report(gLog, LOG_WARNING, eLogRecvFew, gLogForms, NULL, 0, errno, strerror(errno));
			continue;
		}

		// get FINS command length (remove FINSPCI block)
		cSize -= sizeof(FINSPCI);

		// Because the ethernet message has no gwPci block, add gwPci block as C_PROTOCOL_FINS
		memset(&shd.head.gwPci, 0, sizeof(shd.head.gwPci));
		shd.head.gwPci.usProtoType = C_PROTOCOL_FINS;

#ifdef DEBUG
		DumpDataPrint2(stdout, &shd.head, sizeof(shd.head));
#endif

		// For relay net
		if ( ! bConnectedNTLK )
		{
			if ( (shd.head.finsPci.DNA == 111) || (shd.head.finsPci.DNA == 112) )
			{
				if ( tr0_read() != 0 )
				{
					// The command to NTLK unit is igrnored if NTLK has not yet connected with PLC
					continue;
				}
			}

			// After NTLK can connect with PLC once, this check is unnecessary.
			bConnectedNTLK = 1;
		}

		if ( Fins_IsOwnMessage(hFinsSender, &shd.head) )
		{
			FinsService( &shd, cSize, &from );
		}
#if 0
		else if( IsOwnIpAddress(mp->ip_addr) )
		{
		}
#endif
		else 
		{
			// send a FINS message to FGW
			Fins_sendData( hFinsSender, &shd.head, shd.data, cSize );
		}
	}

	gThreadRet = 0;
	pthread_exit(&gThreadRet);
	return no_use;
}

//------------------------------------------------
// Original is 2 processes model -> 2 Threads model
int etn_thread_start(void){
	pthread_attr_init( &gThreadAttr );
	gThreadId = 0;
	return	pthread_create( &gThreadId, &gThreadAttr, sender, "");
}

int start_unit(void)
{
	gLog = FgwLog_open( NULL, "FGW-ETN");

	if( ! getProfile() ){
		return 1;
	}

	if( openSocket() == -1 ){
		return 1;
	}
	
	if( ! openFins() ){
		return 1;
	}

	IpTable_load();

	signal(SIGINT,  signal_handler);
	signal(SIGTERM, signal_handler);

	//------------------------------------------
	// set Priority and Schedule Type
	//------------------------------------------
//	FgwProfile_setPriorityEx( cFGWMSGPROFILE_FILENAME, cETNPROFILE_ENTRYNAME);
//	FgwProfile_setScheduleType( cFGWMSGPROFILE_FILENAME, cETNPROFILE_ENTRYNAME);

	if ( etn_thread_start() != 0 ){
		FgwLog_report(gLog, LOG_ERR, eLogFork, gLogForms, NULL, 0, errno, strerror(errno));
		return	2;
	}

	return	0;
}

void exit_unit(void)
{
	FgwLog_report(gLog, LOG_INFO, eLogTerminate, gLogForms, NULL, 0);
	if ( gThreadId )
	{
		pthread_join( gThreadId, NULL);
	}

	if( gSocket != -1 )
	{
		close(gSocket);
	}

	if( hFinsReceiver != NULL )
	{
		Fins_delete( hFinsReceiver );
	}

	FgwLog_close(gLog);
}

//------------------------------------------------
// main procedure
//------------------------------------------------
int main(int ac_nouse, char**av_nouse)
{
	(void)ac_nouse;
	(void)av_nouse;
	if ( ! start_unit() )
		receiver();

	exit_unit();
	return	0;
}

