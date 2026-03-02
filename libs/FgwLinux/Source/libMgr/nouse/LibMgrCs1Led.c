/*
 *	(c) Copyright OMRON Corporation 1998,2003
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwError.h>
#include <Fgw/FgwLibMgr.h>
#include <Fgw/FgwLibClient.h>

//--------------------------------------------------
//--------------------------------------------------
DWORD FgwCs1_LedCntl(
	WORD	mode,
	WORD	addr,
	BYTE	*pCntl
	)
{
	int		i;
	int		data;
	char	work[32];
	tFgwLibMgrMsg message;

	//--------------------------------------------------
	// make a command
	//--------------------------------------------------
	memset( &message, 0x0, sizeof( message ));
	message.messageType = eFgwLibMgrCmd_CS1Status;

	//----- Check supervisor mode(0:normal 1:supervisor)
	if( mode != 0 && mode != 1 )
	{
		return FALSE;
	}

	//----- Check offset(0-4:USER setting. 5:Ready 6:Battery)
	if( addr > 6 )
	{
		return FALSE;
	}

	//----- Check cntl(0:OFF, 1:ON)
	if( pCntl == NULL || strlen( pCntl ) > sizeof( work ))
	{
		return FALSE;
	}
	for( i = 0; i < strlen( pCntl ); i++ )
	{
		work[i] = toupper( pCntl[i] );
	}
	work[i]='\0';
	if( strcmp( work, "OFF" ) == 0 )
	{
		data = 0;
	}
	else if( strcmp( work, "ON" ) == 0 )
	{
		data = 1;
	}
	else if( strcmp( work, "FIRST" ) == 0 )
	{
		data = 2;
	}
	else if( strcmp( work, "LOW" ) == 0 )
	{
		data = 3;
	}
	else
	{
		return FALSE;
	}

	sprintf(
		message.data,
		"%d-%d-%d-%d",
		eFgwLibMgrCmd_CS1Status_LED_Cntl,
		mode,
		addr,
		data
	);

	//--------------------------------------------------
	// call a server-side command
	//--------------------------------------------------
	return ( FgwLib_call(&message, strlen(message.data)));
}
