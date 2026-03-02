/*
 *	(c) Copyright OMRON Corporation 1998,2003
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#if defined(__QNX__)
#include <sys/kernel.h>
#include <sys/name.h>
#endif

#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/FgwError.h>
#include <Fgw/FgwLibMgr.h>
#include <Fgw/FgwLibClient.h>

#include "FgwProfile.h"

//--------------------------------------------------
// GLOBAL VARIABLE
//--------------------------------------------------

//--------------------------------------------------
//--------------------------------------------------
int FgwScm_enumServices(
	BYTE* servicesStr,	//in/out: each service devide by ", "
	DWORD servicesStrSize
	)
{
	char serviceStr[1024];
	char* token;
	int index;
	int strSize = 0;
	int sumSize = 0;

	GetPrivateProfileString(
		cFGWMSGPROFILE_SCMSECTION,
		cFGWMSGPROFILE_SCMENTRY,
		"",
		serviceStr,
		sizeof(serviceStr),
		cFGWMSGPROFILE_FILENAME 
		);

	token = strtok(serviceStr, " ,\n");
	for( index = 0;token != NULL ;index++)
	{
		if ( sumSize == 0 )
		{
			sumSize += strlen(token);
			if ( (strSize+strlen(token)) < servicesStrSize)
			{
				strSize = sprintf( servicesStr, "%s", token);
			}
		}
		else
		{
			sumSize += (strlen(token) + 1); //+1 for comma
			if ( (strSize+strlen(token)+1) < servicesStrSize)
			{
				strSize = sprintf( servicesStr, "%s,%s", servicesStr, token);
			}
		}
		token = strtok(NULL, " ,\n");
	}
	return (sumSize==0) ? sumSize : (sumSize+1);	//+1 for NULL
}
//--------------------------------------------------
//--------------------------------------------------
int FgwScm_enumRunningServices(
	BYTE* servicesStr,	//in/out: each service devide by ", "
	DWORD servicesStrSize
	)
{
#if defined(cFgwPlatform_QNX)
	tFgwLibMgrMsg message;
	pFgwLibMgrResp_Scm_enum respPtr;
	DWORD retVal;
	int size;

	//--------------------------------------------------
	// make a command
	//--------------------------------------------------
	message.messageType = eFgwLibMgrCmd_Scm_enum;

	//--------------------------------------------------
	// call a server-side command
	//--------------------------------------------------
	//FgwLib_call(&message);

	respPtr = (pFgwLibMgrResp_Scm_enum)message.data;

	retVal = respPtr->numServices;
	size = strlen(respPtr->servicesStr);

	if ( servicesStr != NULL )
	{
		memset( servicesStr, 0, servicesStrSize);

		if ( size <= servicesStrSize)
		{
			memcpy(servicesStr, respPtr->servicesStr, size);
		}
		else
		{
			char* lastPos;
			strncpy(servicesStr, respPtr->servicesStr, servicesStrSize);
			lastPos = strrchr((char*)servicesStr, (int)',');
			if ( lastPos != NULL )
				*lastPos = '\0';
		}
	}

	return size;
#endif //defined(cFgwPlatform_QNX)
	return 0;
}

//--------------------------------------------------
//--------------------------------------------------
DWORD FgwScm_startService(
	BYTE* name	//in/out: each service devide by ", "
	)
{
	tFgwLibMgrMsg message;
	tFgwLibMgrMsg_Scm_start* msgPtr = (tFgwLibMgrMsg_Scm_start*)message.data;

	//--------------------------------------------------
	// make a command
	//--------------------------------------------------
#if defined(cFgwPlatform_QNX)
	message.messageType = eFgwLibMgrCmd_Scm_start;
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
	message.messageType = eFgwLibMgrCmd_Scm;
	msgPtr->commandNo = eFgwLibMgrCmd_Scm_start;
#endif //defined(cFgwPlatform_QNX)

	strcpy(msgPtr->name, name);

	//--------------------------------------------------
	// call a server-side command
	//--------------------------------------------------
#if defined(cFgwPlatform_QNX)
	return ( FgwLib_call(&message );
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
	return ( FgwLib_call(&message, strlen(msgPtr->name)+sizeof(msgPtr->commandNo)));
#endif //defined(cFgwPlatform_QNX)

}
//--------------------------------------------------
//--------------------------------------------------
DWORD FgwScm_stopService(
	BYTE* name
	)
{
	tFgwLibMgrMsg message;
	tFgwLibMgrMsg_Scm_stop* msgPtr = (tFgwLibMgrMsg_Scm_stop*)message.data;

	//--------------------------------------------------
	// make a command
	//--------------------------------------------------
	memset( &message, 0x0, sizeof( message ));
#if defined(cFgwPlatform_QNX)
	message.messageType = eFgwLibMgrCmd_Scm_stop;
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
	message.messageType = eFgwLibMgrCmd_Scm;
	msgPtr->commandNo = eFgwLibMgrCmd_Scm_stop;
#endif //defined(cFgwPlatform_QNX)
	strcpy(msgPtr->name, name);

	//--------------------------------------------------
	// call a server-side command
	//--------------------------------------------------
#if defined(cFgwPlatform_QNX)
	return ( FgwLib_call(&message );
#endif //defined(cFgwPlatform_QNX)
#if defined(cFgwPlatform_Linux)
	return ( FgwLib_call(&message, strlen(msgPtr->name)+sizeof(msgPtr->commandNo)));
#endif //defined(cFgwPlatform_QNX)

	//return ((pFgwLibMgrRespError)&message)->errorCode;
}
//--------------------------------------------------
//--------------------------------------------------
DWORD FgwScm_restartService(
	BYTE* name
	)
{
	int	result;
	result = FgwScm_stopService( name );
	if( result != TRUE )
	{
		return result;
	}
	return FgwScm_startService( name );
}

