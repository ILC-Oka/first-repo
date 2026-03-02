/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C 

%C is The CPU_UNIT on this system.
#endif

#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <time.h>		/*for localtime()*/
#ifdef __QNX__
#include <sys/osinfo.h>
#endif /*__QNX__*/

#include <sys/utsname.h>	/* for uname() */

#include <Fgw/FgwGenericType.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/finsgw.h>
#include <Fgw/finspdu.h>
#include <Fgw/FgwConfig.h>
#include <Fgw/EvtMem.h>
#include <Fgw/FinsResp.h>
#include <Fgw/FgwLog.h>
#include <Fgw/FgwProfile.h>

#ifndef cCPUUNIT_MEMORYALIAS_MAX
#define		cCPUUNIT_MEMORYALIAS_MAX     32
#endif
#define NB_V1 //暫定対応

/*--------------------------------------------------*/
/* PROTOTYPES*/
/*--------------------------------------------------*/
extern BOOL FgwMsgRoute_storeToProfile(
	HNET hFins
	);
extern BOOL FgwMsgRoute_getRouteTable(
	HNET hFins,
	pFinsPduRouteTable route
	);
extern BOOL FgwMsgRoute_setRouteTable(
	HNET hFins,
	DWORD offset,
	DWORD size,
	BYTE* newRoute
	);
extern BOOL FgwMsgRoute_clearRouteTable(
	HNET hFins,
	tRouteClearDirection clearDirection
	);

extern unsigned char readModel( void );
extern void swab(const void *from, void *to, ssize_t n);

/*--------------------------------------------------*/
/* MACROS & DEFINE*/
/*--------------------------------------------------*/
#define BITPOS(n)	((n)%8)
#define BYTEPOS(n)	((n)/8)
#define GETBIT(array, n)	((((array)[BYTEPOS(n)]) & (0x01<<BITPOS(n))) != 0)

#define mGetAccessSize(v)	( ((v) & 0xC0)>>6)

#define C_BIT_ACCESS	0
#define C_BYTE_ACCESS	1
#define C_WORD_ACCESS	2
#define C_DWORD_ACCESS	4

//*   モデル名をmtd1より取得するための定義         */
//*   develop\libs\TS_20\TS_20.c に同じdefine定義あり  */
#define MTD_DEVICENAME		"/dev/mtd1"
#define MODEL_NAME_OFFSET	0x135
#define MODEL_NAME_LENGTH	25
#define MODEL_ID_OFFSET		0x100
/*--------------------------------------------------*/
/* TYPEDEFS*/
/*--------------------------------------------------*/
typedef struct _tagGlobalData
{
	HNET		hFins;
	FINSHEAD	headCommand;
	FINSHEAD	headResponse;
	DWORD		sizeOfMessage;
	BYTE*		command;
	BYTE*		response;
	DWORD		commandSize;
	DWORD		responseSize;
	BOOL		bExit;
	HANDLE 		hLog;
	tFinsPduMachineInfo hardwareInfo;
	char		rtcSetCommand[50];		/*for FINS 0x0702*/
	char		bCPU_UNIT[30];
	char		bSYSP_VER[20];
	char		bOSSYSVER[20];
	DWORD		sendTimeout;			/*milisecond*/
} tGlobalData, *pGlobalData;
/*--------------------------------------------------*/
/*--------------------------------------------------*/
typedef struct
{
	BYTE areaType;
	char name[cCPUUNIT_MEMORYNAME_BYTE];
	HANDLE hMem;
} tMemoryAlias, *pMemoryAlias;
/*--------------------------------------------------*/
/* GLOBAL DATA*/
/*--------------------------------------------------*/
tGlobalData gd;
tMemoryAlias gMemoryAliases[cCPUUNIT_MEMORYALIAS_MAX];

/*--------------------------------*/
/* Error Log*/
/*--------------------------------*/
enum
{
	eLogStart, 
	eLogTerminate,
	eLogSignalReceived,
	eLogMakeResponse,
	eLogSendResponse,
	eLogFinsNew,
	eLogEmInfo,
	eLogEnd
};
static tFgwLogMessageForm gLogForms[] = 
{
	{ eLogStart, "start to running" },
	{ eLogTerminate, "stop to running" },
	{ eLogSignalReceived, "signal received (signo=%d)" },
	{ eLogMakeResponse, "couldn't make response" },
	{ eLogSendResponse, "coudn't send response" },
	{ eLogFinsNew, "Fins_new failed" },
	{ eLogEmInfo, "open EventMemory %s as type %#x" },
	{ cFGWLOG_MSGTERMINATE, NULL },
};

/*-----------------------------------------------------------*/
/* Load Event Memory Alias Infomation from Profile */
/*-----------------------------------------------------------*/
static int MemoryAlias_loadFromProfile(void)
{
	int index;
	int areaType;
	HANDLE hMem;
	char aliasesStr[MAX_PATH];
	char areaTypeStr[MAX_PATH];
	char* aliasesStrPtr;
	char* aliasName = aliasesStr;	/*dummy assign*/

	/*--------------------------*/
	/* get MemoryAliases enum*/
	/*--------------------------*/
	GetPrivateProfileString(
						cCPUUNIT_PROFILESECTION,
						cCPUUNIT_PROFILE_MEMORYALIASES,
						"",
						aliasesStr,
						sizeof(aliasesStr),
						cFGWMSGPROFILE_FILENAME
						);
	if ( strlen(aliasesStr) == 0 )
		return 0;
	*(aliasesStr+strlen(aliasesStr)) = '\n';

	/*--------------------------*/
	/* parse alias one by one*/
	/*--------------------------*/
	for ( aliasesStrPtr = aliasesStr, index = 0; ; )
	{
		aliasName = strtok( aliasesStrPtr, ", \n\0");
		if ( aliasName == NULL )
			break;

		aliasesStrPtr = aliasName + strlen(aliasName)+1;

		/*--------------------------*/
		/* get AreaType code by profile*/
		/*--------------------------*/
		GetPrivateProfileString(
						cCPUUNIT_PROFILESECTION,
						aliasName,
						"",
						areaTypeStr,
						sizeof(areaTypeStr),
						cFGWMSGPROFILE_FILENAME
						);

		if ( strlen(areaTypeStr) == 0 )
			continue;
		if ( ! FgwStringToNumeric(areaTypeStr, &areaType, 16) )
			continue;

		/*--------------------------*/
		/* stuff the data on MemoryAlias table*/
		/*--------------------------*/
		hMem = Em_openMemory(aliasName, 0);
		if ( hMem == NULL )
			continue;

		gMemoryAliases[index].hMem = hMem;
		strcpy( gMemoryAliases[index].name, aliasName);
		gMemoryAliases[index].areaType = areaType;

		FgwLog_report(gd.hLog, LOG_INFO, eLogEmInfo, gLogForms, NULL, 0, aliasName, areaType);

		index++;
	}

	return index;
}

/*-----------------------------------------------------------*/
/* Clear Event Memory Alias and load from Profile */
/*-----------------------------------------------------------*/
static void MemoryAlias_new(void)
{
	memset( gMemoryAliases, 0, sizeof(gMemoryAliases));
	MemoryAlias_loadFromProfile();
}

/*-----------------------------------------------------------*/
/* Delete All Event Memory Alias */
/*-----------------------------------------------------------*/
static void MemoryAlias_delete(void)
{
	register int index;

	/*-----------------------------*/
	/* cloas all EventMemory*/
	/*-----------------------------*/
	for ( index = 0; index < cCPUUNIT_MEMORYALIAS_MAX; index++)
	{
		if ( gMemoryAliases[index].name[0] == '\0' )
			return;

		if (gMemoryAliases[index].hMem != NULL )
		{
			Em_closeMemory(gMemoryAliases[index].hMem);
			gMemoryAliases[index].hMem = NULL;
		}
	}
}

/*-----------------------------------------------------------*/
/* Find Event Memory Alias by Area Type of Event Memory */
/*-----------------------------------------------------------*/
static pMemoryAlias MemoryAlias_findByAreaType(
	register BYTE areaType
	)
{
	register int index;
	register pMemoryAlias memory = gMemoryAliases;

	for ( index = cCPUUNIT_MEMORYALIAS_MAX; index; index--, memory++)
	{
		if ( memory->name[0] == '\0' )
			return NULL;

		if ( memory->areaType == areaType )
			return memory;
	}

	return NULL;
}

/*===========================================================*/
static void getHARDTYPE(void)
{

#ifdef NB_V1 //暫定対応
	char	s20[40];
	FILE*	f;

	/* NS**-T*xx-V3 */
	// sprintf( s20, "NA5-TYPE");
	// sprintf( gd.bCPU_UNIT, "CPU_UNIT /%-20s", s20 );
	// snprintf(gd.bCPU_UNIT, sizeof(gd.bCPU_UNIT), "CPU_UNIT /%-19s", s20);
	// NBではモデル情報をNANDに配置された EEPROMに格納
	// /dev/mtdXから読み出す(暫定)
	const char *mtd_device = MTD_DEVICENAME;
	off_t offset = MODEL_NAME_OFFSET;			// 読み出す開始オフセット（0始まり）lengthを含んで読出し
	size_t length = MODEL_NAME_LENGTH;			// 読み出す文字数
	char buffer[MODEL_NAME_LENGTH + 1] = {0};	// 文字列のため1バイト多く（ヌル終端用）
	off_t id_offset = MODEL_ID_OFFSET;
	short sId = 0;
	char clen = 0;

	f = fopen(mtd_device, "r");
	if (f == NULL)
	{
		perror("open error /dev/mtd1");
		return;
	}
	// NB Model ID Read
	if (fseek(f, id_offset, SEEK_SET) < 0)
	{
		perror("lseek error1");
		fclose(f);
		return;
	}
	if( fgets((char *)&sId,2,f) == NULL )
	{
		perror("read error:Model ID");
		fclose(f);
		return;
	}
	// NB Model name length & name
	if (fseek(f, offset, SEEK_SET) < 0)
	{
		perror("lseek error2");
		fclose(f);
		return;
	}
	if( fgets(buffer,length,f) == NULL )
	{
		perror("read error:Model name length & name");
		fclose(f);
	return;
	}
	clen = buffer[0];							// Get Model name length
	fclose(f);
	memset(s20,0,sizeof(s20));
	memcpy( s20, &buffer[1], clen);
	//sprintf( gd.bCPU_UNIT, "CPU_UNIT /%-20s", s20 );
	snprintf(gd.bCPU_UNIT, sizeof(gd.bCPU_UNIT), "CPU_UNIT /%-19s", s20);
//	printf("CPU_UNIT:s20 /%s;\n",s20);
//	printf("CPU_UNIT:gd.bCPU_UNIT /%s;\n",gd.bCPU_UNIT);

	/* System Program Version */
	s20[0] = 0;
	f = fopen( "/fr0/sys/version", "r" );

	if ( f ){
		char* p;
		fgets( s20, 30, f );
		fclose(f);
		p = strchr( s20, '=' );
		if ( p ){
			char* q = strchr( p + 1, 0x0A );
			if ( q ) *q = 0;
			strcpy( s20, p + 1 );
		}
	}	
	
	//sprintf( gd.bSYSP_VER, "%-20s", s20 );
	snprintf(gd.bSYSP_VER, sizeof(gd.bSYSP_VER), "%-19s", s20);	

	/* OS Version */
	if ( ! GetPrivateProfileString("OS", "OSVersion", "????", s20, 20, "/fr0/sys/version" ) )
		s20[0] = 0;
	//sprintf( gd.bOSSYSVER, "%-20s", s20 );
	snprintf(gd.bOSSYSVER, sizeof(gd.bOSSYSVER), "%-19s", s20);		

#else	

	#define		SPC		0x20
	const char cSiz1[8] = {'1','1','1','8','5','*','*','*'};
	const char cSiz2[8] = {'5','2','0',SPC,SPC,'*','*','*'};
	const char cReso[8] = {'X','S','V','V','Q','*','*','*'};
	char	model = readModel();
	char	s20[40];
	int		sz = model & 7;
	FILE*	f;

	/* NS**-T*xx-V3 */
	sprintf( s20, "NS%c%c-T%c0%c-V3"
		, cSiz1[sz]
		, cSiz2[sz]
		, cReso[sz]
		, (model & 32) ? '0' : '1' );  
	sprintf( gd.bCPU_UNIT, "CPU_UNIT /%-20s", s20 );

	/* System Program Version */
	s20[0] = 0;
	f = fopen( "/fr0/sys/version", "r" );
	if ( f ){
		char* p;
		fgets( s20, 30, f );
		fclose(f);
		p = strchr( s20, '=' );
		if ( p ){
			char* q = strchr( p + 1, 0x0A );
			if ( q ) *q = 0;
			strcpy( s20, p + 1 );
		}
	}
	sprintf( gd.bSYSP_VER, "%-20s", s20 );

	/* OS Version */
	if ( ! GetPrivateProfileString("OS", "OSVersion", "????", s20, 20, "/fr0/sys/version" ) )
		s20[0] = 0;
	sprintf( gd.bOSSYSVER, "%-20s", s20 );
#endif

}

/*===========================================================*/
static BOOL GlobalData_new(void)
{
	gd.bExit = FALSE;
	gd.hFins = NULL;
	gd.sizeOfMessage = 2048;

	if( (gd.command = (BYTE*)calloc(1, gd.sizeOfMessage)) == NULL )
		return FALSE;

	if( (gd.response = (BYTE*)calloc(1, gd.sizeOfMessage)) == NULL )
		return FALSE;

	gd.hLog = FgwLog_open( NULL, "FGW-CPU");
	gd.hFins = Fins_new( 0, "CPU_UNIT");

	if ( gd.hFins == NULL )
	{

#ifdef NB_V1 //暫定対応(GlobalData_deleteでgd.responseが再freeされる)
		free(gd.command);
		gd.command = NULL;
		free(gd.response);
		gd.response = NULL;
#else
		free(gd.command);
		free(gd.response);
#endif

		FgwLog_report(gd.hLog, LOG_ERR, eLogFinsNew, gLogForms, NULL, 0);
		return FALSE;
	}

	MemoryAlias_new();

	/*---------------------------*/
	/* for Hardware Version*/
	/*---------------------------*/
	{
		char tmpString[25];
		int stringSize;
#define cSpaceChar		0x20

		memset(&(gd.hardwareInfo), cSpaceChar, sizeof(gd.hardwareInfo)); 

		/*------------------------*/
		/* Hardware Type*/
		/*------------------------*/
		GetPrivateProfileString(
						cCPUUNIT_PROFILESECTION,
						cCPUUNIT_PROFILE_HARDWARETYPE,
						"",
						tmpString,
						sizeof(tmpString),
						cFGWMSGPROFILE_FILENAME
						);
		stringSize = strlen(tmpString);
		if (  stringSize > 0)
			memcpy( gd.hardwareInfo.szMachineType, tmpString, 
					min((size_t)stringSize,sizeof(gd.hardwareInfo.szMachineType)));

		/*------------------------*/
		/* Hardware Version*/
		/*------------------------*/
		GetPrivateProfileString(
						cCPUUNIT_PROFILESECTION,
						cCPUUNIT_PROFILE_HARDWAREVERSION,
						"",
						tmpString,
						sizeof(tmpString),
						cFGWMSGPROFILE_FILENAME
						);
		stringSize = strlen(tmpString);
		if (  stringSize > 0)
			memcpy(gd.hardwareInfo.szMachineVersion, tmpString, 
					min((size_t)stringSize, sizeof(gd.hardwareInfo.szMachineVersion)));

	}

	/*------------------------*/
	/*RTC set Command*/
	/*------------------------*/
	GetPrivateProfileString(
					cCPUUNIT_PROFILESECTION,
					cCPUUNIT_PROFILE_RTCSETCOMMAND,
					"",
					gd.rtcSetCommand,
					sizeof(gd.rtcSetCommand),
					cFGWMSGPROFILE_FILENAME
					);

	/*------------------------*/
	/* SendTimeout*/
	/*------------------------*/
	{
		char tmpStr[MAX_PATH];

		FgwProfile_getString(
						cCPUUNIT_PROFILESECTION,
						cCPUUNIT_PROFILE_SENDTIMEOUT,
						"1000",
						tmpStr,
						sizeof(tmpStr),
						cFGWMSGPROFILE_FILENAME
						);
		if (! FgwStringToNumeric( tmpStr, (int*)(&gd.sendTimeout), 0) )
		{
			gd.sendTimeout = 1000;
		}
	}

	getHARDTYPE();

	return TRUE;
}

/*===========================================================*/
static BOOL GlobalData_delete(void)
{
	MemoryAlias_delete();

	FgwLog_close(gd.hLog);

	if ( gd.hFins != NULL )
	{
		Fins_delete(gd.hFins);
		gd.hFins = NULL;
	}
	if ( gd.response != NULL )
	{
		free(gd.response);
		gd.response = NULL;
	}
	if ( gd.command != NULL )
	{
		free(gd.command);
		gd.command = NULL;
	}

	return TRUE;
}

/*===========================================================*/
void signal_handler(int signo_nouse)
{
	(void)signo_nouse;

	//FgwLog_report(gd.hLog, LOG_INFO, eLogSignalReceived, gLogForms, NULL, 0, signo);
	gd.bExit = TRUE;
}

/*===========================================================*/
static BOOL init(void)
{
	BOOL bResult;

	setbuf(stdout, NULL);

	/*------------------------------------------*/
	/* set Priority and ScheduleType*/
	/*------------------------------------------*/
#if 0
	FgwProfile_setPriorityEx( cFGWMSGPROFILE_FILENAME, cCPUUNIT_PROFILEENTRY );
	FgwProfile_setScheduleType( cFGWMSGPROFILE_FILENAME, cCPUUNIT_SCHEDULEENTRY);
#endif

	bResult = GlobalData_new();
	if ( ! bResult )
	{
		GlobalData_delete();
		return	FALSE;
	}

	/*------------------------------------------*/
	/* set signal handler*/
	/*------------------------------------------*/
	signal(SIGINT,  signal_handler);
	signal(SIGTERM, signal_handler);

	FgwLog_report(gd.hLog, LOG_INFO, eLogStart, gLogForms, NULL, 0);

	return TRUE;
}

/*===========================================================*/
static void terminate(void)
{
	FgwLog_report(gd.hLog, LOG_INFO, eLogTerminate, gLogForms, NULL, 0);
	GlobalData_delete();
}

/*===========================================================*/
static inline void makeResponse( USHORT errorCode )
{
	gd.responseSize = FgwMsgManip_makeResponse2(gd.command, gd.response, errorCode);
}

/*===========================================================*/
/* for FINS 0502 */
/*===========================================================*/
#define FILL_SIZE	20	/**/

static int SortUnits(
	pFinsPduConnectInfo connect, 
	int cbStartUnitNo, 
	int cbMaxFactor,
	CONNECTINFO connectUnits[], 
	int	cbConnectUnits
	)
{
	register int	i, cbUnitNo, cbFactor;
	int				len;	

	cbFactor = 0;
	for(cbUnitNo = cbStartUnitNo; cbUnitNo < 256; cbUnitNo++) 
	{
		for(i = 0; i < cbConnectUnits; i++) 
		{
			if(connectUnits[i].byUnitAddr == cbUnitNo) 
			{
				pFinsPduConnectInfo p = &(connect[cbFactor]);
				p->unitNo = cbUnitNo;

				len = strlen(connectUnits[i].szUnitName);
				if(FILL_SIZE < len)
					break; /**/
				strcpy( (char*) p->szMachineType, connectUnits[i].szUnitName);
				memset((BYTE *)p->szMachineType + len, ' ', FILL_SIZE - len);
				cbFactor++;

				if(cbFactor >= cbMaxFactor)
					return cbFactor;
			}	
		}			
	}
	return cbFactor;
}

/*===========================================================*/
/* FINS 0502 : Get Attached Units Information */ 
/*===========================================================*/
static void FinsService_Command0502(void)
{
//#pragma pack(1)
	typedef struct _Command0502_Struc  {
			tFinsPduCommandCode code;
			BYTE byStartUnitNo; /**/
		} COM0502;

	typedef struct _Command0502Opt_Struc  {
		tFinsPduCommandCode		code;
		BYTE byStartUnitNo;
		BYTE byMaxUnits;
	} COM0502OPT, *LPCOM0502OPT;

	struct _responseStruct {
		tFinsPduResponseCode	code;
		BYTE					byMaxUnits;
		tFinsPduConnectInfo		sConnect[1];
	} *response = (struct _responseStruct*)gd.response;
//#pragma pack()
	int maxFactor;
	int resultFactor;
	int numUnits;
	LPCOM0502OPT command = (LPCOM0502OPT)gd.command;
	CONNECTINFO connectUnits[cFGWMSG_MAXUNITS];

	/*---------------------------------------*/
	/* Command Size Check*/
	/*---------------------------------------*/
	if ( gd.commandSize < sizeof(COM0502 ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}
	if ( gd.commandSize > sizeof(COM0502OPT ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	/*---------------------------------------*/
	/* get required max units*/
	/*---------------------------------------*/
	if ( gd.commandSize == sizeof(COM0502) )
	{
		maxFactor = 25;
	}
	else
	{
		maxFactor = command->byMaxUnits;
	}


	/*---------------------------------------*/
	/* check response length*/
	/*---------------------------------------*/
	{
		DWORD responseSize;
		responseSize = sizeof(struct _responseStruct)+ (maxFactor-1)*sizeof(tFinsPduConnectInfo);
		if ( gd.sizeOfMessage < responseSize )
		{
			makeResponse( C_FINS_RES_PARAMETER_ERROR );		/* 0x110C */
			return;
		}
	}

	/*---------------------------------------*/
	/* get connect units*/
	/*---------------------------------------*/
	numUnits = Fins_getConnectUnits(gd.hFins, connectUnits, cFGWMSG_MAXUNITS);

	resultFactor = SortUnits(
						response->sConnect,
						command->byStartUnitNo,
						maxFactor,
						connectUnits,
						numUnits
						);

	response->byMaxUnits = ( resultFactor == numUnits )?SETLASTUNIT(resultFactor):resultFactor;

	response->code.MRES = 0;
	response->code.SRES = 0;
	gd.responseSize = sizeof(struct _responseStruct)+(resultFactor-1)*sizeof(tFinsPduConnectInfo);

}

/*===========================================================*/
/* FINS 0501 : Get CPU Information */ 
/*===========================================================*/
static void FinsService_Command0501(void)
{
//#pragma pack(1)
	struct _commandStruct {
		tFinsPduCommandCode code;
		BYTE	readType;
	} *command = (struct _commandStruct*)gd.command;
	struct _responseStruct {
		tFinsPduResponseCode code;
		char	bCPU_UNIT[30];
		char	bSYSP_VER[20];
		char	bOSSYSVER[20];
	} *response = (struct _responseStruct*)gd.response;
//#pragma pack()

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize > sizeof(struct _commandStruct) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	if ( gd.commandSize > sizeof(tFinsPduCommandCode) ) {
		if ( command->readType != 0x00 ) {
			makeResponse( C_FINS_RES_PARAMETER_ERROR );	/* 0x110C */
			return;
		}
	}

	response->code.MRES = 0;
	response->code.SRES = 0;

	memcpy(response->bCPU_UNIT, gd.bCPU_UNIT, 30 );
	memcpy(response->bSYSP_VER, gd.bSYSP_VER, 20 );
	memcpy(response->bOSSYSVER, gd.bOSSYSVER, 20 );

	gd.responseSize = sizeof(struct _responseStruct);
}

/*===========================================================*/
/* FINS 0101 : Read Event Memory */ 
/*===========================================================*/
static void FinsService_Command0101(void)
{
	pFinsPduReadCommand command = (pFinsPduReadCommand)gd.command;
	pFinsPduReadResponse response = (pFinsPduReadResponse)gd.response;
	EM_ADDRESS emAddr;
	DWORD numOfWords;
	DWORD requireBytes = 0;

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < sizeof(tFinsPduReadCommand) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}

	if ( gd.commandSize > sizeof(tFinsPduReadCommand) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	numOfWords = GETCHANNEL(command->factor);

	{
		pMemoryAlias memory;
		BOOL	bResult;

		memory = MemoryAlias_findByAreaType(command->var.type & 0x3F);
		if ( memory == NULL )
		{
			/*ERROR: not such area type*/
			makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
			return;
		}

		emAddr.dwNumberOfFactors = requireBytes = numOfWords;
		emAddr.dwWordOffset= GETCHANNEL(command->var.offset);
		emAddr.byLocateOnWord = 0;

		switch ( command->var.type & 0xc0 )
		{
		case 0x00:	/*bit access*/
			emAddr.byTypeOfFactor = EM_BIT_TYPE;
			emAddr.byLocateOnWord = command->var.relay;
			break;
		case 0x40:	/*byte access*/
			emAddr.byTypeOfFactor = EM_BYTE_TYPE;
		//	emAddr.byLocateOnWord = EM_BYTE_HIGH;	//(0)
			break;
		case 0x80:	/*word access*/
			emAddr.byTypeOfFactor = EM_WORD_TYPE;
			requireBytes *= sizeof(WORD);
			break;
		case 0xc0:	/*dword access*/
			emAddr.byTypeOfFactor = EM_DWORD_TYPE;
			requireBytes *= sizeof(DWORD);
			break;
		}

		/*----------------------------------------------*/
		/*	CHECK: response data length*/
		/*----------------------------------------------*/
		if ( requireBytes > (gd.sizeOfMessage - sizeof(tFinsPduResponseCode)))
		{
			makeResponse( C_FINS_RES_RESPONSE_TOO_LONG );		/* 0x110B */
			return;
		}

		/*----------------------------------------------*/
		/*	CHECK: locate on word                       */
		/*----------------------------------------------*/
		if ( emAddr.byLocateOnWord > 0x0F ) {
			makeResponse( C_FINS_RES_INVALID_OFFSET );		/* 0x1103 */
			return;
		}

		bResult = Em_readMemory( memory->hMem, &emAddr, response->data, requireBytes );
		if ( ! bResult )
		{
			makeResponse( C_FINS_RES_ACCESS_OUT_OF_SCOPE );		/* 0x1104 */
			return;
		}
	}

	response->code.MRES = 0;
	response->code.SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode) + requireBytes;
}

/*===========================================================*/
/* FINS 0102 : Write Event Memory */ 
/*===========================================================*/
static void FinsService_Command0102(void)
{
	pFinsPduWriteCommand command = (pFinsPduWriteCommand)gd.command;
	pFinsPduReadResponse response = (pFinsPduReadResponse)gd.response;
	EM_ADDRESS emAddr;
	DWORD numWords;
	DWORD requireBytes = 0;

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < sizeof(tFinsPduReadCommand ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}

	numWords = GETCHANNEL(command->factor);

	{
		pMemoryAlias memory;
		BOOL bResult;

		memory = MemoryAlias_findByAreaType(command->var.type & 0x3F);
		if ( memory == NULL )
		{
			/*ERROR: not such area type*/
			makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
			return;
		}

		emAddr.byLocateOnWord = 0;
		emAddr.dwWordOffset = GETCHANNEL(command->var.offset);
		emAddr.dwNumberOfFactors = requireBytes = numWords;

		switch ( command->var.type & 0xc0 )
		{
		case 0x00:	/*bit access*/
			emAddr.byTypeOfFactor = EM_BIT_TYPE;
			emAddr.byLocateOnWord = command->var.relay;
			break;
		case 0x40:	/*byte access*/
			emAddr.byTypeOfFactor = EM_BYTE_TYPE;
		//	emAddr.byLocateOnWord = EM_BYTE_HIGH;	// (0)
			break;
		case 0x80:	/*word access*/
			emAddr.byTypeOfFactor = EM_WORD_TYPE;
			requireBytes *= sizeof(WORD);
			break;
		case 0xc0:	/*dword access*/
			emAddr.byTypeOfFactor = EM_DWORD_TYPE;
			requireBytes *= sizeof(DWORD);
			break;
		}

		/*----------------------------------------------*/
		/*	CHECK: response data length*/
		/*----------------------------------------------*/
		if ( requireBytes > gd.sizeOfMessage)
		{
			makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
			return;
		}
		{
			DWORD size = sizeof(tFinsPduWriteCommand)-1+requireBytes;
			if ( size != gd.commandSize )
			{
				makeResponse( C_FINS_RES_MISMATCH_FACTOR );		/* 0x1003 */
				return;
			}
		}

		/*----------------------------------------------*/
		/*	CHECK: locate on word                       */
		/*----------------------------------------------*/
		if ( emAddr.byLocateOnWord > 0x0F ) {
			makeResponse( C_FINS_RES_INVALID_OFFSET );		/* 0x1103 */
			return;
		}

		bResult = Em_writeMemory( memory->hMem, &emAddr, command->data, requireBytes );
		if ( ! bResult )
		{
			makeResponse( C_FINS_RES_ACCESS_OUT_OF_SCOPE );		/* 0x1104 */
			return;
		}
	}

	response->code.MRES = 0;
	response->code.SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode);
}

/*===========================================================*/
/* FINS 0103 : Fill Event Memory */ 
/*===========================================================*/
static void FinsService_Command0103(void)
{
	pFinsPduClearCommand command = (pFinsPduClearCommand)gd.command;
	pFinsPduResponseCode response = (pFinsPduResponseCode)gd.response;
	EM_ADDRESS emAddr;
	DWORD numWords;
	pMemoryAlias memory;
	BOOL fWriteSuccess;

	if( gd.commandSize < sizeof(tFinsPduClearCommand)) 
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}
	if( gd.commandSize > sizeof(tFinsPduClearCommand)) 
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	memory = MemoryAlias_findByAreaType(command->var.type & 0x3F);
	if ( memory == NULL )
	{
		/*ERROR: not such area type*/
		makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
		return;
	}

	numWords = GETCHANNEL(command->factor);

	emAddr.byTypeOfFactor = EM_WORD_TYPE;
	emAddr.byLocateOnWord = 0;
	emAddr.dwWordOffset = GETCHANNEL(command->var.offset);
	emAddr.dwNumberOfFactors = numWords;

	{
		DWORD i;
		WORD value = GETCHANNEL(command->value);
		WORD* workBuffer = (WORD*)calloc(1, numWords * sizeof(WORD));

		if(workBuffer == NULL)
		{
			makeResponse( C_FINS_RES_CPU_ERROR );		/* 0x0302 */
			return;
		}

		// LE -> BE
		swab( &value, &value, sizeof(WORD) );

		for(i = 0; i < numWords; i++) 
			workBuffer[i] = value;

		fWriteSuccess = Em_writeMemory( memory->hMem, &emAddr, workBuffer, numWords*sizeof(WORD) );
		free(workBuffer);
	}
	
	if(!fWriteSuccess)
	{
		makeResponse( C_FINS_RES_ACCESS_OUT_OF_SCOPE );		/* 0x1104 */
		return;
	}

	response->MRES = 0;
	response->SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode);
}

/*--------------------------------------------
; for FINS 0104
;=============================================*/
static WORD AddChannelData(
	HANDLE hEmMemory, 
	tFinsPduVarInfo var, 
	pFinsPduChannelValue pChannelValue
	)
{
	const DWORD	numWords = 1;
	BOOL		fReadSuccess;
	EM_ADDRESS	emAddr;
	WORD		wWordData;

	if(var.relay != 0x00)
		return C_FINS_RES_PARAMETER_ERROR;		/* 0x110C */

	emAddr.byTypeOfFactor = EM_WORD_TYPE;
	emAddr.byLocateOnWord = 0;
	emAddr.dwWordOffset = GETCHANNEL(var.offset);
	emAddr.dwNumberOfFactors = numWords;

	fReadSuccess = Em_readMemory(hEmMemory, &emAddr, &wWordData, numWords*sizeof(WORD));
	if(!fReadSuccess) 
	{
		return C_FINS_RES_ACCESS_OUT_OF_SCOPE;		/* 0x1104 */
	}

#if 0
	//swap
	swab( &wWordData, &wWordData, sizeof(WORD) );
#endif

	pChannelValue->type = var.type;
	pChannelValue->wordValue = wWordData;
	return C_FINS_RES_SUCCESS;		/* 0x0000 */
}
/*-----------------------------
; for FINS 0104
;==============================*/
static DWORD CheckInChannelData(
	HANDLE hEmMemory, 
	tFinsPduVarInfo var,
	pFinsPduComplexReadResponse workResponse,
	DWORD dataSize,
	WORD* errorCode
	)
{
	DWORD responseSize;

	*errorCode = C_FINS_RES_SUCCESS;		/* 0x0000 */

	responseSize = sizeof(tFinsPduResponseCode) + dataSize + sizeof(tFinsPduChannelValue);
	if(responseSize > cFGWMSGPROFILE_MAXMSGSIZE) 
	{
		*errorCode = C_FINS_RES_RESPONSE_TOO_LONG;		/* 0x110B */
		return 0;
	}

	*errorCode = AddChannelData( hEmMemory, var, (pFinsPduChannelValue)&(workResponse->data[dataSize]) );

	if(*errorCode != C_FINS_RES_SUCCESS) 		/* 0x0000 */
	{
		return 0;
	}

	dataSize += sizeof(tFinsPduChannelValue);
	return dataSize;
}
/*--------------------------------
; for FINS 0104
;=================================*/
static WORD AddBitData(
	HANDLE hEmMemory, 
	tFinsPduVarInfo var, 
	pFinsPduBitValue pBitValue
	)
{
	const DWORD	numWords = 1;
	EM_ADDRESS	emAddr;

	if(0x0f < var.relay)
		return C_FINS_RES_PARAMETER_ERROR;		/* 0x110C */

	emAddr.byTypeOfFactor = EM_WORD_TYPE;
	emAddr.byLocateOnWord = 0;
	emAddr.dwWordOffset = GETCHANNEL(var.offset);
	emAddr.dwNumberOfFactors = numWords;

	{
		BYTE		byteDataOfBigEndian[2], byteDataOfLittleEndian[2];
		PWORD		pWordData = (PWORD)byteDataOfBigEndian;

		BOOL	fReadSuccess = Em_readMemory(hEmMemory, &emAddr, pWordData, numWords*2);
		if(!fReadSuccess) 
		{
			//DWORD dwErrCode = GetLastError();
			//return ConvertEmErrCodeToFinsErrCode(dwErrCode);
			return C_FINS_RES_ACCESS_OUT_OF_SCOPE;		/* 0x1104 */
		}
	
		//
		byteDataOfLittleEndian[0] = byteDataOfBigEndian[1];
		byteDataOfLittleEndian[1] = byteDataOfBigEndian[0];

		pBitValue->type = var.type;
		pBitValue->bitValue = GETBIT(byteDataOfLittleEndian, var.relay);	
	}
	
	return C_FINS_RES_SUCCESS;		/* 0x0000 */
}
/*-------------------------------
; for FINS 0104
;================================*/
static DWORD CheckInBitData(
	HANDLE hEmMemory, 
	tFinsPduVarInfo var,
	pFinsPduComplexReadResponse workResponse,
	DWORD dataSize,
	WORD* errorCode
	)
{
	DWORD	responseSize = sizeof(tFinsPduResponseCode) + dataSize + sizeof(tFinsPduBitValue);
	if(responseSize > cFGWMSGPROFILE_MAXMSGSIZE) 
	{
		*errorCode = C_FINS_RES_RESPONSE_TOO_LONG;		/* 0x110B */
		return 0;
	}

	*errorCode = AddBitData( hEmMemory, var, (pFinsPduBitValue)&(workResponse->data[dataSize]) );

	if(*errorCode != C_FINS_RES_SUCCESS) 		/* 0x0000 */
	{
		return 0;
	}

	dataSize += sizeof(tFinsPduBitValue);
	return dataSize;
}


/*===========================================================*/
/* FINS 0104 : Read Multiple Event Memory */ 
/*===========================================================*/
static void FinsService_Command0104(void)
{
	pFinsPduComplexReadCommand command = (pFinsPduComplexReadCommand)gd.command;
	pFinsPduComplexReadResponse	response = (pFinsPduComplexReadResponse)gd.response;
	pFinsPduComplexReadResponse		workResponse;

	if( gd.commandSize < sizeof(tFinsPduComplexReadCommand)) 
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}

	workResponse = (pFinsPduComplexReadResponse)calloc(1, cFGWMSGPROFILE_MAXMSGSIZE);
	if(workResponse == NULL) 
	{
		makeResponse( C_FINS_RES_CPU_ERROR );			/* 0x0302 */
		return;
	}

	{
		int	index;
		int cmdVarLen = gd.commandSize - sizeof(tFinsPduCommandCode);
		pMemoryAlias memory;
		WORD errorCode;
		DWORD dataSize;

		// check the length of variables information
		if((cmdVarLen % sizeof(tFinsPduVarInfo)) != 0) 
		{
			makeResponse( C_FINS_RES_COMMAND_FORMAT_ERROR );	/* 0x1004 */
			return;
		}
		cmdVarLen /= sizeof(tFinsPduVarInfo);
		
		dataSize = 0;
		
		for(index = 0; index < cmdVarLen; index++)
		{
			memory = MemoryAlias_findByAreaType(command->aVar[index].type & 0x3F);
			if ( memory == NULL )
			{
				/*ERROR: not such area type*/
				makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
				free(workResponse);
				return;
			}

			switch( mGetAccessSize(command->aVar[index].type) )
			{
			case C_BIT_ACCESS:
				dataSize = CheckInBitData( memory->hMem, command->aVar[index], workResponse, dataSize, &errorCode );
				break;

			case C_WORD_ACCESS:
				dataSize = CheckInChannelData( memory->hMem, command->aVar[index], workResponse, dataSize, &errorCode );
				break;

			default: 
				makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
				free(workResponse);
				return;
			}

			/**/
			if(dataSize == 0)
			{
				makeResponse( errorCode );
				free(workResponse);
				return; //
			}

		} /* for */
	
		memcpy(response->data, workResponse->data, dataSize);
		gd.responseSize = sizeof(tFinsPduComplexReadResponse) -1 + dataSize;

		response->code.MRES = 0;
		response->code.SRES = 0;
	}

	free(workResponse);
}

/*===========================================================*/
/* FINS 0105 : Copy between Event Memory */ 
/*===========================================================*/
static void FinsService_Command0105(void)
{
	pFinsPduMoveCommand	command = (pFinsPduMoveCommand)gd.command;
	pFinsPduResponseCode response = (pFinsPduResponseCode)gd.response;
	pMemoryAlias srcMemory;
	pMemoryAlias dstMemory;

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if(gd.commandSize < sizeof(tFinsPduMoveCommand))
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}
	if(gd.commandSize > sizeof(tFinsPduMoveCommand)) 
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	/* Word access only*/
	if(command->src.relay != 0x00 || command->dest.relay != 0x00)
	{
		makeResponse( C_FINS_RES_PARAMETER_ERROR );		/* 0x110C */
		return;
	}

	srcMemory = MemoryAlias_findByAreaType(command->src.type & 0x3F);
	dstMemory = MemoryAlias_findByAreaType(command->dest.type & 0x3F);
	if ( (srcMemory == NULL) || (dstMemory == NULL) )
	{
		/*ERROR: not such area type*/
		makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
		return;
	}

	{
		DWORD	numWords = GETCHANNEL(command->size);
		EM_ADDRESS emAddr;
		BOOL fReadSuccess;
		BOOL fWriteSuccess;
		LPVOID workBuffer = calloc(1, numWords * sizeof(WORD));
		if(workBuffer == NULL)
		{
			makeResponse( C_FINS_RES_CPU_ERROR );		/* 0x0302 */
			return;
		}

		emAddr.byTypeOfFactor = EM_WORD_TYPE;
		emAddr.byLocateOnWord = 0;
		emAddr.dwWordOffset = GETCHANNEL(command->src.offset);
		emAddr.dwNumberOfFactors = numWords;
		numWords *= sizeof(WORD);

		fReadSuccess = Em_readMemory( srcMemory->hMem, &emAddr, workBuffer, numWords );
		if(!fReadSuccess)
		{
			makeResponse( C_FINS_RES_ACCESS_OUT_OF_SCOPE );		/* 0x1104 */
			free(workBuffer);
			return;
		}

		emAddr.dwWordOffset = GETCHANNEL(command->dest.offset);
		fWriteSuccess = Em_writeMemory( dstMemory->hMem, &emAddr, workBuffer, numWords );
		if(!fWriteSuccess)
		{
			makeResponse( C_FINS_RES_ACCESS_OUT_OF_SCOPE );		/* 0x1104 */
			free(workBuffer);
			return;
		}

		free(workBuffer);
	}
	
	response->MRES = 0;
	response->SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode);
}

/*===========================================================*/
/* FINS 2301 : Set/Reset bit of Event Memory */ 
/*===========================================================*/
static void FinsService_Command2301(void)
{
	pFinsPduSetResetCommand 	command = (pFinsPduSetResetCommand)gd.command;
	struct var2301 {
		tSetReset	setReset;
		tFinsPduVarInfo	varInfo;
	};

	if( gd.commandSize < sizeof(pFinsPduSetResetCommand) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}

	{
		int	num = GETCHANNEL( command->num );
		DWORD cmdVarLen = gd.commandSize - sizeof(tFinsPduCommandCode) - 2;
		struct var2301* pVar = (struct var2301*) &(command->setReset);
		pMemoryAlias memory;
		EM_ADDRESS emAddr;
		WORD wData;
		BOOL bResult; 

		if( cmdVarLen != sizeof(struct var2301) * num ) 
		{
			makeResponse( C_FINS_RES_COMMAND_FORMAT_ERROR );	/* 0x1004 */
			return;
		}
		
		emAddr.byTypeOfFactor = EM_BIT_TYPE;
		emAddr.dwNumberOfFactors = 1;

		while( num-- > 0 )
		{
			memory = MemoryAlias_findByAreaType( pVar->varInfo.type & 0x3F);
			if ( memory == NULL )
			{
				/*ERROR: not such area type*/
				makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
				return;
			}

			if ( 0 != mGetAccessSize(pVar->varInfo.type & 0xC0) )
			{
				makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
				return;
			}

			if ( pVar->varInfo.relay > 0x0F )
			{
				makeResponse( C_FINS_RES_INVALID_OFFSET );		/* 0x1103 */
				return;
			}

			wData = ( pVar->setReset.low & 1 ) ? 0xFFFF : 0;

			emAddr.dwWordOffset = GETCHANNEL(pVar->varInfo.offset);
			emAddr.byLocateOnWord = pVar->varInfo.relay;

			bResult = Em_writeMemory( memory->hMem, &emAddr, &wData, 1 );
			if ( ! bResult )
			{
				makeResponse( C_FINS_RES_ACCESS_OUT_OF_SCOPE );		/* 0x1104 */
				return;
			}

			pVar++;
		} /* for */	
	}

	makeResponse( 0 );
}

/*===========================================================*/
/* FINS 0701 : Get Local Time */ 
/*===========================================================*/
static void FinsService_Command0701(void)
{
//#pragma pack(1)
	struct _tagResponse0701
	{
		tFinsPduResponseCode code;
		tFinsPduBcdDate date;
	} *response = (struct _tagResponse0701*)gd.response;
//#pragma pack()

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < sizeof(tFinsPduCommandCode ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}

	{
		time_t currentTime;
		struct tm localTime;
		struct tm* tmpTime;

		time(&currentTime);
		//_localtime(&currentTime, &localTime);
		tmpTime = localtime(&currentTime);
		localTime = *tmpTime;

		response->date.year = toBCD(localTime.tm_year);
		response->date.month = toBCD(localTime.tm_mon+1);	/*Jan - 0*/
		response->date.day = toBCD(localTime.tm_mday);
		response->date.hour = toBCD(localTime.tm_hour);
		response->date.minute = toBCD(localTime.tm_min);
		response->date.second = toBCD(localTime.tm_sec);
		response->date.dayofweek = toBCD(localTime.tm_wday);
	}

	response->code.MRES = 0;
	response->code.SRES = 0;

	gd.responseSize = sizeof(struct _tagResponse0701);
}

#if  defined(USE_FINS0702)
/*===========================================================*/
/* for FINS 0702 */
/*===========================================================*/
static BOOL convertFinsDateToSystemDate(
	pFinsPduBcdDate finsDate, 
	struct tm *SystemDate
	)
{
	/*-------------------------*/
	/*checck the decimal number*/
	if ( !mIsValidBcdByte(finsDate->year) )
		return FALSE;
	if ( !mIsValidBcdByte(finsDate->month) )
		return FALSE;
	if ( !mIsValidBcdByte(finsDate->day) )
		return FALSE;
	if ( !mIsValidBcdByte(finsDate->hour))
		return FALSE;
	if ( !mIsValidBcdByte(finsDate->minute))
		return FALSE;
	if ( !mIsValidBcdByte(finsDate->second))
		return FALSE;

	/*--------------------------------------------*/
	/*convert the data*/
	SystemDate->tm_year	= mBcdToBin(finsDate->year);
	SystemDate->tm_mon	= mBcdToBin(finsDate->month) - 1;	/*0 origin*/
	SystemDate->tm_mday	= mBcdToBin(finsDate->day);
	SystemDate->tm_hour	= mBcdToBin(finsDate->hour);
	SystemDate->tm_min	= mBcdToBin(finsDate->minute);
	SystemDate->tm_sec	= mBcdToBin(finsDate->second);

	/*add the year as 4 order value*/
	if (SystemDate->tm_year < 70 )
	{
		/*after 2000year*/
		SystemDate->tm_year += 100;
	}

	return TRUE;
}

/*===========================================================*/
/* FINS 0702 : Set Local Time */ 
/*===========================================================*/
static void FinsService_Command0702(void)
{
//#pragma pack(1)
	/*coomand format*/
	struct _TagCommand0702
	{
		tFinsPduCommandCode		code;
		tFinsPduBcdDate			date;
	} *command = (struct _TagCommand0702*)gd.command;

	/*response format*/
	struct _tagResponse0702
	{
		tFinsPduResponseCode code;
	} *response = (struct _tagResponse0702*)gd.response;
//#pragma pack()
	tFinsPduBcdDate	finsDate;

	memset( &finsDate, 0, sizeof(finsDate));
	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < (sizeof(*command) - sizeof(command->date.second) - sizeof(command->date.dayofweek)) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}
	if ( gd.commandSize > sizeof(*command) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	/*copy date on FINS command to local struct*/
	memcpy( &finsDate, &(command->date), gd.commandSize - sizeof(tFinsPduCommandCode));

	/*---------------------------------------*/
	/* Set LocalTime  */
	/*---------------------------------------*/
	{
		struct tm SystemDate;
		struct timespec setTimeSpec;
		BOOL bResult;

		memset( &SystemDate	, 0, sizeof(SystemDate));

		/*check the parameter as BCD*/
		bResult = convertFinsDateToSystemDate(&finsDate, &SystemDate);
		if ( ! bResult )
		{
			makeResponse( C_FINS_RES_PARAMETER_ERROR );		/* 0x110C */
			return;
		}
		
		/*-----------------------*/
		/*Set Time*/
		/*-----------------------*/
		tzset();
		setTimeSpec.tv_sec = mktime( &SystemDate);
		setTimeSpec.tv_nsec = 0;
		if ( clock_settime(CLOCK_REALTIME, &setTimeSpec) )
		{
			if ( errno == EPERM )
				makeResponse( C_FINS_RES_NOT_CHANGE );		/* 0x2108 */
			else
				makeResponse( C_FINS_RES_PARAMETER_ERROR );	/* 0x110C */
			return;
		}

		/*-------------------------*/
		/*set hardware clock*/
		/*-------------------------*/
		if ( strlen(gd.rtcSetCommand) > 0 )
		{
			system(gd.rtcSetCommand);
		}
	}
	
	response->code.MRES = 0;
	response->code.SRES = 0;

	gd.responseSize = sizeof(struct _tagResponse0702);
}
#endif //defined(USE_FINS0702)


/*===========================================================*/
/* FINS 0801 : Loop back message  */ 
/*===========================================================*/
static void FinsService_Command0801(void)
{
//#pragma pack(1)
	struct _tagCommand0801
	{
		tFinsPduCommandCode code;
		BYTE data[1];
	} *command = (struct _tagCommand0801*)gd.command;
	struct _tagResponse0801
	{
		tFinsPduResponseCode code;
		BYTE data[1];
	} *response = (struct _tagResponse0801*)gd.response;
//#pragma pack()
	DWORD dataSize = gd.commandSize - sizeof(tFinsPduCommandCode);

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize <= sizeof(tFinsPduCommandCode ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}

	/*----------------------------------------------*/
	/*	CHECK: response length*/
	/*----------------------------------------------*/
	if ( gd.sizeOfMessage <  (sizeof(tFinsPduResponseCode)+dataSize ))
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	memcpy(response->data, command->data, dataSize);

	response->code.MRES = 0;
	response->code.SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode) + dataSize;
}


/*===========================================================*/
/* for FINS 0201 */
/*===========================================================*/
static void GetRouteTable(void)
{
	pFinsPduReadParamCommand command = (pFinsPduReadParamCommand)gd.command;
	pFinsPduReadParamResponse response = (pFinsPduReadParamResponse)gd.response;
	USHORT readSize;
	USHORT offset;

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < sizeof(tFinsPduReadParamCommand ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}
	if ( gd.commandSize > sizeof(tFinsPduReadParamCommand ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	readSize = MAKECHANNEL(command->param.size)*2;
	offset = MAKECHANNEL(command->param.offset)*2;

	memcpy(&response->param, &command->param, sizeof(tFinsPduParameter));

	switch( offset )
	{
	case 0:
		switch( readSize )
		{
		case 0:
		case sizeof(tFinsPduOwnNetworks):
		case sizeof(tFinsPduRouteTable):
			break;
		default:
			makeResponse( C_FINS_RES_ACCESS_SIZE_ERROR );	/* 0x1102 */
			return;
		}
		break;
	case sizeof(tFinsPduOwnNetworks):
		switch( readSize )
		{
		case 0:
		case sizeof(tFinsPduRelayNetworks):
			break;
		default:
			makeResponse( C_FINS_RES_ACCESS_SIZE_ERROR );	/* 0x1102 */
			return;
		}
		break;
	}

	{
		tFinsPduRouteTable route;

		if ( ! FgwMsgRoute_getRouteTable(gd.hFins, &route) )
		{
			makeResponse( C_FINS_RES_PARAMETER_ERROR );		/* 0x110C */
			return;
		}
		memcpy( &response->table, ((BYTE*)&route) + offset, readSize);
	}

	response->code.MRES = 0;
	response->code.SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode) + sizeof(tFinsPduParameter) + readSize;
}
/*===========================================================*/
/* for FINS 0202 */
/*===========================================================*/
static void SetRouteTable(void)
{
	pFinsPduWriteParamCommand command = (pFinsPduWriteParamCommand)gd.command;
	pFinsPduReadParamResponse response = (pFinsPduReadParamResponse)gd.response;
	DWORD commandSize = sizeof(tFinsPduCommandCode) + sizeof(tFinsPduParameter);
	USHORT writeSize;
	USHORT offset;

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < commandSize )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}
	if ( gd.commandSize > sizeof(tFinsPduWriteParamCommand ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	writeSize = (MAKECHANNEL(command->param.size)&0x7fff)*2;
	offset = MAKECHANNEL(command->param.offset)*2;

	/*memcpy(&response->param, &command->param, sizeof(tFinsPduParameter));*/

	switch( offset )
	{
	case 0:
		switch( writeSize )
		{
		case 0:
		case sizeof(tFinsPduOwnNetworks):
		case sizeof(tFinsPduRouteTable):
			break;
		default:
			makeResponse( C_FINS_RES_ACCESS_SIZE_ERROR );	/* 0x1102 */
			return;
		}
		break;
	case sizeof(tFinsPduOwnNetworks):
		switch( writeSize )
		{
		case 0:
		case sizeof(tFinsPduRelayNetworks):
			break;
		default:
			makeResponse( C_FINS_RES_ACCESS_SIZE_ERROR );	/* 0x1102 */
			return;
		}
		break;
	}

	if ( ! FgwMsgRoute_setRouteTable(gd.hFins, offset, writeSize, (BYTE*)&(command->table)) )
	{
		makeResponse( C_FINS_RES_PARAMETER_ERROR );		/* 0x110C */
		return;
	}

	response->code.MRES = 0;
	response->code.SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode);
}
/*===========================================================*/
/* for FINS 0203 */
/*===========================================================*/
static void ClearRouteTable(void)
{
	pFinsPduClearParamCommand command = (pFinsPduClearParamCommand)gd.command;
	DWORD size;
	DWORD offset;
	tRouteClearDirection clearDirection = 0;

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < sizeof(tFinsPduClearParamCommand ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}
	if ( gd.commandSize > sizeof(tFinsPduClearParamCommand ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	size = MAKECHANNEL(command->param.size)*2;
	offset = MAKECHANNEL(command->param.offset)*2;

	switch( offset )
	{
	case 0:
		switch( size )
		{
		case (0xffff*2):
		case sizeof(tFinsPduRouteTable):
			clearDirection = eRouteClear_Both;
			break;
		case sizeof(tFinsPduOwnNetworks):
			clearDirection = eRouteClear_Local;
			break;
		case 0:
			break;
		default:
			makeResponse( C_FINS_RES_ACCESS_SIZE_ERROR );	/* 0x1102 */
			return;
		}
		break;
	case sizeof(tFinsPduOwnNetworks):
		switch( size )
		{
		case sizeof(tFinsPduRelayNetworks):
			clearDirection = eRouteClear_Relay;
			break;
		case 0:
			break;
		default:
			makeResponse( C_FINS_RES_ACCESS_SIZE_ERROR );	/* 0x1102 */
			return;
		}
		break;
	}

	if ( ! FgwMsgRoute_clearRouteTable(gd.hFins, clearDirection))
	{
		makeResponse( C_FINS_RES_PARAMETER_ERROR );		/* 0x110C */
		return;
	}

	makeResponse( C_FINS_RES_SUCCESS );		/* 0x0000 */
}

/*===========================================================*/
/* FINS 0201 : Read Route Table */ 
/*===========================================================*/
static void FinsService_Command0201(void)
{
	pFinsPduReadParamCommand command = (pFinsPduReadParamCommand)gd.command;
	USHORT paramType;

	paramType = MAKECHANNEL(command->param.type);

	switch( paramType )
	{
	case 0x8013:
		GetRouteTable();
		break;
	default:
		makeResponse( C_FINS_RES_NOT_SUPPORT_AREA);	/* 0x1101 */
		break;
	}
}
/*===========================================================*/
/* FINS 0202 : Write Route Table */ 
/*===========================================================*/
static void FinsService_Command0202(void)
{
	pFinsPduWriteParamCommand command = (pFinsPduWriteParamCommand)gd.command;
	USHORT paramType = MAKECHANNEL(command->param.type);

	switch( paramType )
	{
	case 0x8013:
		SetRouteTable();
		break;
	default:
		makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
		break;
	}
}

/*===========================================================*/
/* FINS 0225 : Save Route Table to INI */ 
/*===========================================================*/
static void FinsService_Command0225(void)
{
	pFinsPduResponseCode response = (pFinsPduResponseCode)gd.response;

	/*----------------------------------------------*/
	/*	CHECK: client command size*/
	/*----------------------------------------------*/
	if ( gd.commandSize < sizeof(tFinsPduCommandCode ) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_SHORT );	/* 0x1002 */
		return;
	}

	if ( gd.commandSize > sizeof(tFinsPduCommandCode) )
	{
		makeResponse( C_FINS_RES_COMMAND_TOO_LONG );	/* 0x1001 */
		return;
	}

	if ( ! FgwMsgRoute_storeToProfile(gd.hFins) )
	{
		makeResponse( C_FINS_RES_PARAMETER_ERROR );		/* 0x110C */
		return;
	}

	response->MRES = 0;
	response->SRES = 0;

	gd.responseSize = sizeof(tFinsPduResponseCode);
}

/*===========================================================*/
/* FINS 0203 : Clear Route Table */ 
/*===========================================================*/
static void FinsService_Command0203(void)
{
	pFinsPduClearParamCommand command = (pFinsPduClearParamCommand)gd.command;
	USHORT paramType;

	paramType = MAKECHANNEL(command->param.type);

	switch( paramType )
	{
	case 0x8013:
		ClearRouteTable();
		break;
	default:
		makeResponse( C_FINS_RES_NOT_SUPPORT_AREA );	/* 0x1101 */
		break;
	}
}

/*===========================================================*/
static void FinsService_dispatch(void)
{
	pFinsPduCommandCode command = (pFinsPduCommandCode)gd.command;
	USHORT commandCode = mMakeCommandCode(command->MRC, command->SRC);

	gd.response[0] = gd.command[0];
	gd.response[1] = gd.command[1];

	switch( commandCode )
	{
	case 0x0101:	FinsService_Command0101();		break;
	case 0x0102:	FinsService_Command0102();		break;
	case 0x0103:	FinsService_Command0103();		break;
	case 0x0104:	FinsService_Command0104();		break;
	case 0x0105:	FinsService_Command0105();		break;
	case 0x0201:	FinsService_Command0201();		break;
	case 0x0202:	FinsService_Command0202();		break;
	case 0x0203:	FinsService_Command0203();		break;
	case 0x0225:	FinsService_Command0225();		break;
	case 0x0501:	FinsService_Command0501();		break;
	case 0x0502:	FinsService_Command0502();		break;
	case 0x0701:	FinsService_Command0701();		break;
#if  defined(USE_FINS0702)
	case 0x0702:	FinsService_Command0702();		break;
#endif
	case 0x0801:	FinsService_Command0801();		break;
	case 0x2301:	FinsService_Command2301();		break;
	default:
		/*ERROR:*/
		makeResponse( C_FINS_RES_NOT_SUPPORT_COMMAND );		/* 0x0401 */
		return;
	}
}

/*===========================================================*/
static void FinsService_doService(void)
{
	int ret;

	if ( mIsFinsResponse(&gd.headCommand))
	{
		return;
	}

	ret = FinsHead_composeResponse(&gd.headResponse, &gd.headCommand);
	if ( ret == C_RETURN_CODE_FAILED )
	{
		if ( gd.headCommand.finsPci.ICF & C_FINS_PCI_ICF_NO_ACK_RESPONSE)
		{
			return;
		}

		/*ERROR*/
		FgwLog_report(gd.hLog, LOG_ERR, eLogMakeResponse, gLogForms, NULL, 0);
		return;
	}

	FinsService_dispatch();

	ret = Fins_sendDataEx( gd.hFins, &gd.headResponse, gd.response, gd.responseSize, gd.sendTimeout );
	if ( ret == C_RETURN_CODE_FAILED )
	{
		/*ERROR*/
		FgwLog_report(gd.hLog, LOG_ERR, eLogSendResponse, gLogForms, NULL, 0);
	}
}


/*===========================================================*/
static void worker(void)
{
	while( ! gd.bExit )
	{
		gd.commandSize = Fins_receiveData( gd.hFins, &gd.headCommand, gd.command, gd.sizeOfMessage, INFINITE );
		if ( ((DWORD)C_RETURN_CODE_FAILED != gd.commandSize )
		  && (C_PROTOCOL_FINS == gd.headCommand.gwPci.usProtoType) )
		{
			FinsService_doService();
		}
	}
}

/*===========================================================*/
int main(int argc_nouse, char**argv_nouse)
{
	(void)argc_nouse;
	(void)argv_nouse;

	init();
	
	worker();

	terminate();

	return 0;
}

