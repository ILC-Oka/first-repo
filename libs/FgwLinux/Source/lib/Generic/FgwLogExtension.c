/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <Fgw/FgwLog.h>

//------------------------------------------------
// Extensible Log Method implementation.
// This implementation will do log on syslog
//------------------------------------------------
const char FgwLog_reportExtForm[] = "%s: ID=%.4lu| ";

//------------------------------------------------
//------------------------------------------------
BOOL FgwLog_reportExtension(
	HANDLE hLog,
	BYTE type,
	DWORD id,
	LPTSTR message,
	void* rawData_unused,
	size_t rawDataByteSize_unused
	)
{
	char workMessage[1024];

	(void)rawData_unused;
	(void)rawDataByteSize_unused;

	//-------------------------
	// make message for syslog
	//-------------------------
	sprintf(workMessage, FgwLog_reportExtForm, FgwLog_getAppName(hLog), id);

	//-------------------------
	// do Log by Syslogd
	//-------------------------
	syslog( type, "%s %s", workMessage, message);

	if ( type <= LOG_ERR )
		fprintf(stderr, "%s %s\n", workMessage, message);

	return TRUE;
}

//------------------------------------------------
//------------------------------------------------
BOOL FgwLog_reportExtQ(
	HANDLE hLog,
	BYTE type,
	DWORD id,
	LPTSTR message
	)
{
	char workMessage[1024];

	//-------------------------
	// make message for syslog
	//-------------------------
	sprintf(workMessage, FgwLog_reportExtForm, FgwLog_getAppName(hLog), id);

	//-------------------------
	// do Log by Syslogd
	//-------------------------
	syslog( type, "%s %s", workMessage, message);

	if ( type <= LOG_ERR )
		fprintf(stderr, "%s %s\n", workMessage, message);

	return TRUE;
}

