/****************************************************************************
**
** File Name
** ---------
**
** en_sock.c
**
*****************************************************************************
**
** Description
** -----------
**
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#include <stdio.h>
#include <string.h>

#include "CiComm.h"

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */

#include "en_sock.h"
#include <netdb.h>
/* #include "eusocket.h" */

extern in_addr_t inet_addr (const char *__cp);

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** EN_SOC_InetAddr
**---------------------------------------------------------------------------
*/
BOOL8	EN_SOC_InetAddr( UINT32 *pAddr, INT8 *pStr )
{
	UINT16	i, dCount;
	INT8	bDat;

	dCount = 0;
	i = 0;
	while( *( pStr + i ) != 0 )
	{
		if( i > EN_TCP_MAX_HOSTNAME_LENGTH )
		{
			return( FALSE );
		}
		if( ( bDat = *( pStr + i ) )  == '.' )
		{
			dCount++;
		}
		else
		{
			if( ( bDat < 0x30 ) || ( bDat > 0x39 ) )
			{
				return( FALSE );
			}
		}
		i++;
	}
	if( dCount == 3 )
	{
		*pAddr = (UINT32)( inet_addr( (char *)pStr ) );
		return( TRUE );
	}
	else
	{
		return( FALSE );
	}
}

/*---------------------------------------------------------------------------
** EN_SOC_GetHostByName
**---------------------------------------------------------------------------
*/
BOOL8	EN_SOC_GetHostByName( UINT32 *pAddr, INT8 *pStr )
{
	struct hostent	*psHostEnt;
	UINT32			lIPAddr;

	psHostEnt = (struct hostent *)NULL;
	psHostEnt = gethostbyname( (const char *)pStr );
	if( psHostEnt == (struct hostent *)NULL )
	{
		return( FALSE );
	}
	UC_CopyMem( (UINT8 *)&lIPAddr, (UINT8 *)psHostEnt->h_addr, sizeof(UINT32) );
	*pAddr = lIPAddr;
	return( TRUE );
}

/*---------------------------------------------------------------------------
** EN_SOC_LookupHost
**---------------------------------------------------------------------------
*/
BOOL8	EN_SOC_LookupHost( UINT32 *pAddr, INT8 *pStr )
{
	BOOL8 fRet;

	GS_GetSemaphore( CIP_SID_EN_SOCKET );
	{
		fRet = TRUE;
		/*
		** Warning, the hostGetByName call uses a LOT of memory - about 7k! Make sure any
		** tasks that call this routine have enough stack allocated.  Also note that
		** name lookup with DNS is potentially very time consuming.  The timeout for
		** name lookup is about 2 minutes.	This might occur if the routers are
		** confgured erroniously etc.
		*/
		if( !EN_SOC_InetAddr( pAddr, pStr ) )
		{
			/*
			** Look up the name, assumed initially it is in dotted format.
			** If it wasn't dotted, maybe it's a symbolic name
			*/
			if( !EN_SOC_GetHostByName( pAddr, pStr ) )
			{
				fRet = FALSE;
			}
		}
	}
	GS_PutSemaphore( CIP_SID_EN_SOCKET );

	return( fRet );
}

/*---------------------------------------------------------------------------
** EN_SOC_sendmsg
**---------------------------------------------------------------------------
*/
INT32	EN_SOC_sendmsg( INT32 sd, struct msghdr *mp, UINT8 *pBuffer )
{
	char			*pSet;
	INT32			iSetCount, i;
	struct iovec	*iov;
	INT32			lRetSts;

	iov = mp->msg_iov;
	pSet = (char *)pBuffer;
	iSetCount = 0;
	for( i = 0 ; i < mp->msg_iovlen ; i++ )
	{
		UC_CopyMem( (UINT8 *)pSet, (UINT8 *)iov->iov_base, iov->iov_len );
		pSet		+= iov->iov_len;
		iSetCount	+= iov->iov_len;
		iov++;
	}

	if( mp->msg_name == 0x00 )
	{

		lRetSts = (INT32)send( sd, (char *)pBuffer, iSetCount, 0 );
	}
	else
	{
			

		lRetSts = (INT32)sendto( sd, (char *)pBuffer, iSetCount, 0, (struct sockaddr *)mp->msg_name, sizeof(struct sockaddr_in) );
	}
	return( lRetSts );
}

