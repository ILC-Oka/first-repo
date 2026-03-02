/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */

#include	<fcntl.h>
#include	<sys/stat.h>
#include	<sys/time.h>
#include	<sys/types.h>
#include	<sys/ioctl.h>
#include	<Fgw/FgwError.h>
#include	<Fgw/FgwLibMgr.h>
#include	<Fgw/FgwGenericType.h>
#include	<Fgw/FgwLibClient.h>
#include	"LibMgrPrivate.h"
#include	<FgwProfile.h>
#include	<FgwGenlib.h>

#define		cFGWLIBMGR_CS1	"CS1_STATUS"
#define		INBUSDRV_IOCTL_CPUINFO_CYC	33
#define		cPortDevFile	"/dev/port"
#define		cInbusDevFile	"/dev/inbus"
#define		cReadSection	"FgwLibMgr"
#define		cIntervalEntry	"CheckInterval"
#define		cReadPortEntry	"CpuInfoPort"
#define		cEmNameEntry	"WriteEmName"
#define		cRunModeEntry	"RunModeOffset"
#define		cBattEntry		"BattOffset"
#define		cPushSwEntry	"PushSwOffset"
#define		cLedOffsetEntry	"LedOffset"
#define		cSyncEntry		"DateSyncInterval"
#define		cLedPortEntry	"LedPort"
#define		cBattLowBit		0x0008
#define		cPushSwBit		0x0040
#define		cTimerInterval	100			//	msec.
#define		cNumOfLed		7
#define		cLedIsOff		-1
#define		cLedIsOn		0
#define		cFirstFlashLed	1
#define		cLowFlashLed	5

typedef	struct{
	int		status;		//	0:Normal 1:First 5:Low.
	int		count;		//	Remain.
}	tLedStatus;

tLedStatus	sLedStatus[cNumOfLed];
HANDLE sEvent = NULL;		//	Request Event handle.

//----------------------------------------------------------
// STATIC VARIABLE
//----------------------------------------------------------
static	tPortIoMng	sPortIoMng;

//----------------------------------------------------------
// PROTOTYPE
//----------------------------------------------------------
extern BOOL FgwStringToNumeric(
	LPSTR string,
	int *numeric,
	int base
	);

extern void swab(const void *from, void *to, ssize_t n);

//----------------------------------------------------------
// Load user setting from profile.
//----------------------------------------------------------
static	int	CS1Status_loadFromProfileGetULong(
BYTE	*pSection,
BYTE	*pEntry,
WORD	*pUserBuff,
WORD	defaultValue,
int		base
)
{
	int		result;
	BYTE	work[MAX_PATH];
	WORD	data;
	int		dataInt;

	//---------- Load from profile.
	result = FgwProfile_getString(
		pSection,
		pEntry,
		NULL,
		work,
		sizeof( work ),
		cFGWMSGPROFILE_FILENAME 
	);
	if( result == 0 )
	{
		*pUserBuff = defaultValue;
		return result;
	}

	//---------- ConvertString.
	//result = FgwStringToNumeric( work, &data, base);
	result = FgwStringToNumeric( work, &dataInt, 0 );
	data = (WORD)dataInt;
	if( result == TRUE )
	{
		*pUserBuff = data;
	}
	else
	{
		*pUserBuff = defaultValue;
	}
	return result;
}

//----------------------------------------------------------
// Load user setting from profile.
//----------------------------------------------------------
static	void	CS1Status_loadFromProfile(
pPortIoMng	portIoMng
)
{
	WORD	result;

	//---------- Load EM name.
	result = FgwProfile_getString(
		cReadSection,
		cEmNameEntry,
		NULL,
		portIoMng->emName,
		sizeof( portIoMng->emName ),
		cFGWMSGPROFILE_FILENAME 
	);

	//---------- Load PORT IO address.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cReadPortEntry,
		&sPortIoMng.readPortAdr,
		0,
		16
	);

	//---------- LED PORT address.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cLedPortEntry,
		&sPortIoMng.ledPortAdr,
		0,
		16
	);

	//---------- Load RUN mode offset.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cRunModeEntry,
		&sPortIoMng.runModeOffset,
		0,
		10
	);

	//---------- Load Batt offset.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cBattEntry,
		&sPortIoMng.battOffset,
		0,
		10
	);

	//---------- Load pushSw offset.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cPushSwEntry,
		&sPortIoMng.pushSwOffset,
		0,
		10
	);

	//---------- Load led offset.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cLedOffsetEntry,
		&sPortIoMng.ledOffset,
		0,
		10
	);

	//---------- Port check interval.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cIntervalEntry,
		&sPortIoMng.interval,
		0,
		10
	);

	//---------- Date sync interval.
	result = CS1Status_loadFromProfileGetULong(
		cReadSection,
		cSyncEntry,
		&sPortIoMng.syncInterval,
		0,
		10
	);
	return;
}

//----------------------------------------------------------
// Initialize
//----------------------------------------------------------
static BOOL	CS1Status_OnInit()		//CS1Status to EM.
{
	int					i;
	int					result;

	//---------- Initialize
	memset( &sPortIoMng, 0x0, sizeof( sPortIoMng ));
	for(i = 0; i < cNumOfLed; i++ )
	{
		sLedStatus[i].status = cLedIsOff;
	}

	//---------- Load user setting from profile.
	CS1Status_loadFromProfile(&sPortIoMng);

	//---------- open Device /dev/port.
	sPortIoMng.portDevFd = open( cPortDevFile, O_RDWR );
	if( sPortIoMng.portDevFd < 0 )
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogPortDevOpen, gLogForms_LibMgr, NULL, 0, cPortDevFile );
		return FALSE;
	}

	//---------- open Inerrbus
	for( i = 10; i > 0; i-- )
	{
		sPortIoMng.inbusDevFd = open( cInbusDevFile, O_RDWR );
		if( sPortIoMng.inbusDevFd > 0 )
		{
			break;
		}
		sleep(1);
	}
	if( i == 0 )
	{
//		FgwLog_report(gLog, LOG_WARNING, eLogCs1Open, gLogForms_LibMgr, NULL, 0, cInbusDevFile );
		mFgwError_pushPoint();
		return FALSE;
	}

	//---------- EM open.
	sPortIoMng.hMem = Em_openMemory(sPortIoMng.emName, 0);
	if( sPortIoMng.hMem == NULL )
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogEmOpen, gLogForms_LibMgr, NULL, 0, sPortIoMng.emName );
		return FALSE;
	}

	//---------- Check value
	if( sPortIoMng.interval	<= 0 )
	{
//		FgwLog_report(gLog, LOG_WARNING, eLogPortCheckInterval, gLogForms_LibMgr, NULL, 0, sPortIoMng.interval );
	}

	if( sPortIoMng.runModeOffset	== sPortIoMng.battOffset	||
		sPortIoMng.runModeOffset	== sPortIoMng.pushSwOffset	||
		sPortIoMng.runModeOffset	== sPortIoMng.ledOffset		||
		sPortIoMng.battOffset		== sPortIoMng.pushSwOffset	||
		sPortIoMng.battOffset		== sPortIoMng.ledOffset		||
		sPortIoMng.pushSwOffset		== sPortIoMng.ledOffset	
	)
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogSameAddr, gLogForms_LibMgr, NULL, 0, sPortIoMng.runModeOffset, sPortIoMng.battOffset, sPortIoMng.pushSwOffset, sPortIoMng.ledOffset );
		return FALSE;
	}

	//---------- Date sync interval( per interval).
	sPortIoMng.interval		= sPortIoMng.interval / cTimerInterval;
	sPortIoMng.syncInterval	= sPortIoMng.syncInterval * 1000 * 60 / cTimerInterval;

	//---------- Write Ready LED.
	if( sPortIoMng.portDevFd > 0 && sPortIoMng.ledPortAdr > 0 )
	{
		WORD	writeData;
		writeData = 0x20;
		lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
		(void)write( sPortIoMng.portDevFd, &writeData, sizeof( writeData ));
		sLedStatus[5].status = cLedIsOn;
	}

	//---------- Set LED event.
	{
		EM_CONDITION	cond;
		EM_ADDRESS		addr;

		addr.dwWordOffset		= sPortIoMng.ledOffset;
		addr.byTypeOfFactor		= EM_WORD_TYPE;
		addr.dwNumberOfFactors	= 1;
		cond.sInAddr			= addr;

		cond.sSendObj.eventRequireType = eEventRequireType_Event;
		strcpy(cond.sSendObj.u.sendObject_Event.lpszEventName,cFGWLIBMGR_NAME );
		cond.sSendObj.u.sendObject_Event.lEventId = eFgwLibMgrCmd_CS1Status;
		memset(
			cond.sSendObj.u.sendObject_Event.sSendArea.lpszMemoryName,
			0,
			sizeof(cond.sSendObj.u.sendObject_Event.sSendArea.lpszMemoryName)
		);
		strcpy(cond.sSendObj.u.sendObject_Event.sSendArea.lpszMemoryName, sPortIoMng.emName);
		cond.sSendObj.u.sendObject_Event.sSendArea.sAddress = addr;
		cond.sEst.sLogic.sLogicType = PrevEQ;
		cond.sEst.sPreviousResult = 2;
		cond.sEst.sAction[FtoF] = ExecuteOnTransit;
		cond.sEst.sAction[FtoT] = NothingOnTransit;
		cond.sEst.sAction[TtoT] = NothingOnTransit;
		cond.sEst.sAction[TtoF] = ExecuteOnTransit;
		Em_setCondition(sPortIoMng.hMem, &sPortIoMng.condId, &cond);
	}
	return TRUE;
}

//----------------------------------------------------------
// Terminate
//----------------------------------------------------------
static BOOL	CS1Status_OnQuit()
{
	//---------- Close EM-Event port.
	Em_clearCondition( sPortIoMng.hMem, sPortIoMng.condId );

	//---------- Close Event port.
	if( sEvent != NULL )
	{
		Em_closeEvent( sEvent );
	}
	//---------- Close EM.
	if( sPortIoMng.hMem != NULL )
	{
		Em_closeMemory( sPortIoMng.hMem );
		sPortIoMng.hMem = NULL;
	}
	//---------- Close devFile.
	if( sPortIoMng.portDevFd > 0 )
	{
		close( sPortIoMng.portDevFd );
	}
	if( sPortIoMng.inbusDevFd > 0 )
	{
		close( sPortIoMng.inbusDevFd );
	}
	return TRUE;
}

//----------------------------------------------------------
// Check flash led.
//----------------------------------------------------------
void	LibCS1_checkFlashLed()
{
	int		i;
	int		result;
	WORD	readData;
	WORD	writeData;
	EM_ADDRESS	emAddr;

	//---------- read port.
	writeData = 0x0;
	lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
	(void)read( sPortIoMng.portDevFd, &readData, sizeof( readData ));

	for(i = 0; i < cNumOfLed; i++ )
	{
		//---------- Check current status;
		if( sLedStatus[i].status == cLedIsOff )	continue;

		//---------- Create EM data.
		writeData |= ( 1 << i );
		if( sLedStatus[i].status == cLedIsOn )	continue;

		//---------- Check remain count.
		if( --sLedStatus[i].count > 0 )	continue;

		if(( readData & ( 1 << i ) ) == 0 )
		{
			readData = readData | ( 1 << i );
		}
		else
		{
			readData = readData & ~( 1 << i );
		}
		sLedStatus[i].count = sLedStatus[i].status;
	}

	//---------- write port.
	lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
	(void)write( sPortIoMng.portDevFd, &readData, sizeof( readData ));

	//---------- Set EM base parameter.
	emAddr.byTypeOfFactor	= EM_WORD_TYPE;
	emAddr.byLocateOnWord	= 0;
	emAddr.dwNumberOfFactors= 1;
	emAddr.dwWordOffset		= sPortIoMng.ledOffset;
	swab( &writeData, &writeData, sizeof( writeData ));
	result = Em_writeMemory(
		sPortIoMng.hMem,
		&emAddr,
		&writeData,
		sizeof( writeData )
	);
	if( result != TRUE )
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogledUpdate, gLogForms_LibMgr, NULL, 0 );
	}

}

//----------------------------------------------------------
//
//----------------------------------------------------------
static BOOL	CS1Status_OnSignal()
{
	tEmEventXfrData	sendData;

	//----- Send event to me..... OK????
	memset( &sendData, 0x0, sizeof( sendData ));
	sendData.eventId=eFgwLibMgrCmd_CS1Status;
	sprintf(
		sendData.u.ipc.data,
		"%d",
		eFgwLibMgrCmd_CS1Status_ReadStatus
	);
	Em_sendEventEx(sEvent,cFGWLIBMGR_NAME,&sendData);
	return TRUE;
}

//----------------------------------------------------------
// Check IO port, Write data to EM.
//----------------------------------------------------------
static BOOL	CS1Status_updateStatus(
T_SMI_MONI_AREA	*pCs1Msg
		)
{
	int			result;
	BYTE		work[16];
	WORD		readData;
	WORD		writeData;
	static int	sBattInfo = 0;
	EM_ADDRESS	emAddr;

	//---------- Set EM base parameter.
	emAddr.byTypeOfFactor	= EM_WORD_TYPE;
	emAddr.byLocateOnWord	= 0;
	emAddr.dwNumberOfFactors= 1;

	//-------------------- Get current status --------------------//


	//---------- Read port.
	lseek( sPortIoMng.portDevFd, sPortIoMng.readPortAdr, 0 );
	(void)read( sPortIoMng.portDevFd, &readData, sizeof( readData ));

	//---------- Get CPU status
	result = ioctl(
		sPortIoMng.inbusDevFd,
		INBUSDRV_IOCTL_CPUINFO_CYC,
		pCs1Msg
	);
	if( result != 0 )
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogCpuInfo, gLogForms_LibMgr, NULL, 0 );
		return FALSE;
	}

	//---------- Check EM handle
	if( sPortIoMng.hMem == NULL )
	{
		return FALSE;
	}


	//-------------------- Update EM --------------------//

	//---------- Update Batt.
	sprintf(
		work,
		"%04d",
		( readData & cBattLowBit ) / cBattLowBit
	);
	FgwStringToXfrData( work, (BYTE*)&writeData, sizeof( writeData ));
	emAddr.dwWordOffset		= sPortIoMng.battOffset;
	result = Em_writeMemory(
		sPortIoMng.hMem,
		&emAddr,
		&writeData,
		sizeof( writeData )
	);
	if( result != TRUE )
	{
//		FgwLog_report(gLog, LOG_WARNING, eLogBattUpdate, gLogForms_LibMgr, NULL, 0 );
		mFgwError_pushPoint();
	}

	//---------- Update Batt LED?
	if( sPortIoMng.portDevFd > 0 && sPortIoMng.ledPortAdr > 0 && sBattInfo != writeData )
	{
		WORD	ledData;
		lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
		(void)read( sPortIoMng.portDevFd, &ledData, sizeof( ledData ));

		if( writeData != 0 )
		{
			//---------- LED ON.
			ledData |= 0x40;			//	Batt LED address.
			sLedStatus[6].status = cLedIsOn;	//	Batt LED info.
		}
		else
		{
			//---------- LED OFF.
			ledData &= ~0x40;			//	Batt LED address.
			sLedStatus[6].status = cLedIsOff;	//	Batt LED info.
		}
		lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
		(void)write( sPortIoMng.portDevFd, &ledData, sizeof( ledData));
		sBattInfo = writeData;
	}

	//---------- Update PUSH-SW.
	sprintf(
		work,
		"%04d",
		( readData & cPushSwBit ) / cPushSwBit
	);
	FgwStringToXfrData( work, (BYTE*)&writeData, sizeof( writeData ));
	emAddr.dwWordOffset		= sPortIoMng.pushSwOffset;
	result = Em_writeMemory(
		sPortIoMng.hMem,
		&emAddr,
		&writeData,
		sizeof( writeData )
	);
	if( result != TRUE )
	{
		mFgwError_pushPoint();
//			FgwLog_report(gLog, LOG_WARNING, eLogPushSwUpdate, gLogForms_LibMgr, NULL, 0 );
	}

	//---------- Update RUN mode.
	sprintf(
		work,
		"%04d",
		pCs1Msg->cpu_status & 0xFF
	);
	FgwStringToXfrData( work, (BYTE*)&writeData, sizeof( writeData ));
	emAddr.dwWordOffset		= sPortIoMng.runModeOffset;
	result = Em_writeMemory(
		sPortIoMng.hMem,
		&emAddr,
		&writeData,
		sizeof( writeData )
	);
	if( result != TRUE )
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogRunModeUpdate, gLogForms_LibMgr, NULL, 0 );
	}

	return TRUE;
}

//----------------------------------------------------------
// Read CS1Status , Check LED.
//----------------------------------------------------------
static BOOL	CS1Status_CheckStatus()
{
	int			result;

#if 0
	time_t			localTime;
#endif //0
	static int		sSyncInterval = 0;
	static int		sPortCheckInterval = 0;
	static int		sFirstFlag = TRUE;

	struct tm		date;
	struct timespec	setTime;
	T_SMI_MONI_AREA	cs1Msg;

	//---------- Check flash LED.
	if( sFirstFlag != TRUE && sPortIoMng.portDevFd != 0 && sPortIoMng.ledPortAdr != 0 )
	{
		(void)LibCS1_checkFlashLed();
	}
	sFirstFlag = FALSE;

	//---------- Check FD.
	if( sPortIoMng.inbusDevFd == 0 || sPortIoMng.readPortAdr == 0 )
	{
		return FALSE;
	}

	if( --sPortCheckInterval  <= 0 )
	{
		CS1Status_updateStatus( &cs1Msg );
		sPortCheckInterval = sPortIoMng.interval;
	}

	//---------- Check date sync.
	if( --sSyncInterval > 0 )
	{
		return TRUE;
	}

	//---------- Date sync PLC->CPU.
	memset( &date, 0x0, sizeof( date ));
	date.tm_year	= mBcdToBin( cs1Msg.t_clock_info.u_data.byte.year );
	date.tm_mon		= mBcdToBin( cs1Msg.t_clock_info.u_data.byte.mon ) - 1;
	date.tm_mday	= mBcdToBin( cs1Msg.t_clock_info.u_data.byte.day );
	date.tm_hour	= mBcdToBin( cs1Msg.t_clock_info.u_data.byte.hour );
	date.tm_min		= mBcdToBin( cs1Msg.t_clock_info.u_data.byte.min );
	date.tm_sec		= mBcdToBin( cs1Msg.t_clock_info.u_data.byte.sec );
	if( date.tm_year < 70 )
	{
		date.tm_year += 100;
	}
	tzset();
#if 0
	localTime		= mktime(&date);
	setTime.tv_sec	= mktime(gmtime(&localTime));
#endif
	setTime.tv_sec	= mktime(&date);
	setTime.tv_nsec	= 0;
	clock_settime( CLOCK_REALTIME, &setTime );

	//---------- Update sync interval.
	sSyncInterval = sPortIoMng.syncInterval;
	return TRUE;
}

//----------------------------------------------------------
// LED control.
//----------------------------------------------------------
static BOOL LibCS1_ledCntl(
void	*pData
)
{
	int		mode;
	int		addr;
	int		cntl;
	BYTE	*pSubCode;
	BYTE	*pMode;
	BYTE	*pAddr;
	BYTE	*pCntl;
	WORD	readData;

	//---------- Check FD.
	if( sPortIoMng.portDevFd == 0 || sPortIoMng.ledPortAdr == 0 )
	{
		return FALSE;
	}
	//---------- Analyze arg.
	pSubCode= strtok( pData,	"-\n" );
	pMode	= strtok( NULL,		"-\n" );
	pAddr	= strtok( NULL,		"-\n" );
	pCntl	= strtok( NULL,		"-\n" );
	if( pMode == NULL || pAddr == NULL || pCntl == NULL )
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogIllegalLedArg, gLogForms_LibMgr, NULL, 0 );
		return FALSE;
	}
	if( ! FgwStringToNumeric( pMode, &mode, 0 ) ) 
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogIllegalLedModeArg, gLogForms_LibMgr, NULL, 0, pMode );
		return FALSE;
	}
	if( ! FgwStringToNumeric( pCntl, &cntl, 0 ) ) 
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogIllegalLedCntlArg, gLogForms_LibMgr, NULL, 0, pCntl );
		return FALSE;
	}
	if( ! FgwStringToNumeric( pAddr, &addr, 0 ) ) 
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogIllegalLedAddrArg, gLogForms_LibMgr, NULL, 0, pAddr );
		return FALSE;
	}

	if( mode == 0 && addr > 4 )
	{
		mFgwError_pushPoint();
//		FgwLog_report(gLog, LOG_WARNING, eLogIllegalPermit, gLogForms_LibMgr, NULL, 0 );
		return FALSE;
	}

	//---------- read port.
	lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
	(void)read( sPortIoMng.portDevFd, &readData, sizeof( readData ));

	if( cntl == 0 )
	{
		readData = readData & ~( 1 << addr );
		sLedStatus[addr].status = cLedIsOff;
		sLedStatus[addr].count	= 0;
	}
	else if( cntl == 1 )
	{
		readData |= ( 1 << addr );
		sLedStatus[addr].status = cLedIsOn;
		sLedStatus[addr].count	= 0;
	}
	else if( cntl == 2 )
	{
		readData |= ( 1 << addr );
		sLedStatus[addr].status = cFirstFlashLed;
	}
	else 
	{
		readData |= ( 1 << addr );
		sLedStatus[addr].status = cLowFlashLed;
	}

	//---------- write port.
	lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
	(void)write( sPortIoMng.portDevFd, &readData, sizeof( readData ));

	return TRUE;
}

//----------------------------------------------------------
// LED update from EM event.
//----------------------------------------------------------
static void CS1Status_updateLedFromEmEvent(
WORD	value
)
{
	int	i;
	WORD	writeData;

	//----- swab data.
	swab( &value, &value, sizeof( value ));

	//----- Check from curret status.
	for(writeData = i = 0; i < cNumOfLed; i++ )
	{
		if(( value & ( 1 << i ) ) == 0 )
		{
			sLedStatus[i].status = cLedIsOff;
			sLedStatus[i].count = 0;
		}
		else
		{
			writeData |= ( 1 << i );
			if( sLedStatus[i].status == cLedIsOff )
			{
				sLedStatus[i].status = cLedIsOn;
			}
		}
	}

	//---------- write port.
	lseek( sPortIoMng.portDevFd, sPortIoMng.ledPortAdr, 0 );
	(void)write( sPortIoMng.portDevFd, &writeData, sizeof( writeData ));
}

//----------------------------------------------------------
// Read CS1Status , Check LED.
//----------------------------------------------------------
static BOOL	CS1Status_OnService(
pid_t	client,
pEmEventXfrData	pMsg
)
{
	int		iCode;
	int		result;
	char	subCode[MAX_PATH];
	char	*pSubCode;

	//---------- Check Event type.
	if( pMsg->eventType == eEmEventType_Memory )
	{
		CS1Status_updateLedFromEmEvent( pMsg->u.memory.memoryValue );
		return TRUE;
	}

	strcpy( subCode, pMsg->u.ipc.data );
	pSubCode = strtok( subCode,	"-\n" );
	(void)FgwStringToNumeric( pSubCode, &iCode, 0 );
	if( iCode == eFgwLibMgrCmd_CS1Status_ReadStatus )
	{
		result = CS1Status_CheckStatus();
	}
	if( iCode == eFgwLibMgrCmd_CS1Status_LED_Cntl)
	{
		result = LibCS1_ledCntl( pMsg->u.ipc.data );
	}
	return result;
}

//----------------------------------------------------------
//
//----------------------------------------------------------
static	tFgwLibMgrPlugInFunctions	gPlugIn =
{
	"CS1 CPU_INFO",
	eFgwLibMgrCmd_CS1Status,
	SIGALRM,
	CS1Status_OnInit,
	CS1Status_OnQuit,
	CS1Status_OnSignal,
	CS1Status_OnService
};

//----------------------------------------------------------
//
//----------------------------------------------------------
BOOL PlugIn_Entry(
pFgwLibMgrPlugInFunctions *pFunc
)
{
	*pFunc = &gPlugIn;
	sEvent = Em_openEvent(
		cFGWLIBMGR_CS1
	);
	if( sEvent == NULL )
	{
		mFgwError_pushPoint();
		return FALSE;
	}
	return TRUE;
}

