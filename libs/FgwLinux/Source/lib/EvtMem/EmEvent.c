/*
 * (c) Copyright OMRON Corporation 1998
 *	All Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#include <sys/proxy.h>		//for qnx_proxy_detach
#endif //defined(__QNX__)

#include <Fgw/FgwShmem.h>
#include <Fgw/FgwError.h>
#include "EvtMem.h"
#include "EmEvent.h"
#include "EvtMemPrivate.h"

#if defined(__QNX__)
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pEmEventPortRec EmEventPort_searchFromProxy(
	pFgwEmEventSegment seg,
	int proxy
	)
{
	pEmEventPortRec port = seg->ports;
	pEmEventPortRec portEnd = port + cFGWEM_MAXEVENTPORT;

	while( port != portEnd )
	{
		if ( mEmEventPort_isUse(port) && ( port->proxy == proxy ) )
			return port;
		port++;
	}
	return NULL;
}
#endif //defined(__QNX__)
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pEmEventPortRec EmEventPort_searchPort(
	pFgwEmEventSegment seg,
	LPSTR appName
	)
{
	pEmEventPortRec port = seg->ports;
	pEmEventPortRec portEnd = port + cFGWEM_MAXEVENTPORT;

	while ( port != portEnd )
	{
		if ( mEmEventPort_isUse(port) && ! strcmp( port->name, appName) )
		{
			return port;
		}
		port++;
	}
	mFgwError_pushPoint();
	return NULL;
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
int EmEventPort_searchPortAsIndex(
	pFgwEmEventSegment seg,
	LPSTR appName
	)
{
	short index;
	pEmEventPortRec port = seg->ports;

	for ( index = 0; index < cFGWEM_MAXEVENTPORT; index++, port++)
	{
		if ( ! mEmEventPort_isUse(port) ) 
			continue;
		if ( ! strcmp( port->name, appName) )
			return index;
	}
	return -1;
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pEmEventPortRec EmEventPort_searchFree(
	pFgwEmEventSegment seg
	)
{
	pEmEventPortRec port = seg->ports;
	pEmEventPortRec portEnd = port + cFGWEM_MAXEVENTPORT;

	while ( port != portEnd )
	{
		if ( ! mEmEventPort_isUse(port) )
			return port;
		port++;
	}
	return NULL;
}
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
BOOL EmEventPort_remove(
	pFgwEmEventSegment seg_nouse,
	pEmEventPortRec port
	)
{
	(void)seg_nouse;
	mEmEventPort_offUse(port);
	unlink(port->sockAddr.sun_path);

	return TRUE;
}
#if 0
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pEmEventPortRec EmEventPort_duplicateForSender(
	pFgwEmEventSegment seg,
	const char* name
	)
{
	pEmEventPortRec port;

	//IF no exist the unit, return error
	if ( (port = EmEventPort_searchPort(seg, name)) == NULL )
		return NULL;

	//setup data
	//port->senderProcess = getpid();

	return port;
}
#endif //0
/*----------------------------------------------------------
 * NOTICE: caller must lock the segment
 *----------------------------------------------------------*/
pEmEventPortRec EmEventPort_add(
	pFgwEmEventSegment seg,
	char* name,
	struct sockaddr_un* sockAddr
	)
{
	pEmEventPortRec port;

	//IF already exist the unit, return error
	port = EmEventPort_searchPort(seg, name);
	if ( port != NULL )
	{
		mFgwError_pushPoint();
		return NULL;
	}

	//Search free unit
	port = EmEventPort_searchFree(seg);
	if ( port == NULL )
	{
		mFgwError_pushPoint();
		return NULL;
	}

	//setup data
	port->receiverProcess = getpid();
	port->sockAddr = *sockAddr;
	//port->event.eventType = eEmEventType_Empty;
	strncpy(port->name, name, sizeof(port->name));
	port->name[sizeof(port->name)-1] = '\0'; //fail safe

	return port;
}
