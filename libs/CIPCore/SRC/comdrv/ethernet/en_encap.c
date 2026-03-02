/****************************************************************************
** (C)  Copyright OMRON Corporation 2001,2002-2007 : All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** Ethernet Encapsulation Protocol interface.
*****************************************************************************
*/
enum {eDebug = 0};

#include <stdio.h>
#include <stdlib.h>

#ifndef NB_V1
#define	_BITS_UIO_H	//linux
#endif
#include <linux/tcp.h>

#if !defined (_WIN32)
#include <netdb.h>
#endif

#include "CiComm.h"
#include "eusvc.h"

#include "ab.h"         /* basic services API public interfaces            */
#include "gs.h"         /* General Services                                */
#include "cb.h"         /* ComBuf support                                  */
#include "ci.h"         /* General ControlNet definitions                  */
#include "cd.h"         /* Communications Device public interfaces         */
#include "um.h"         /* UCMM Client request interfaces                  */

#ifdef  BF_USE_SERVICE
#include "bf.h"         /* Buffer fragment mapper interface                */
#endif

#include "cm.h"         /* Connection Manager public interfaces            */
#include "en.h"         /* Ethernet backplane CD public interfaces         */

#ifdef  TN_USE_SERVICE
#include "tn.h"         /* Tag name server Object public interfaces        */
#endif

#include "tp.h"         /* TCP/IP interface public interfaces              */
#ifdef  EN_USE_CLASS_1
#include "er.h"         /* Ethernet real-time driver public interfaces     */
#endif

#include "id.h"

#include "en_sock.h"
#include "en_encap.h"
#include "en_cd.h"

#include <FgwError.h>

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Public data
**
*****************************************************************************
*/
MCAST               sStnMcastTable[ STN_MCAST_MAX ];
ECE                 *psActiveIncHost;
ECE                 *psFreeIncHost;
ECE                 *psActiveOutHost;
ECE                 *psFreeOutHost;
ECE                 sUDPEce;
UINT8               SendUDPFrameBuffer[ TX_MAXFRAMELEN ];
PKTBUF              *psFreePktbufRecs;

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
ECE                 sIncHostList[ EN_MAX_INCOMING_CONNECTIONS ];
ECE                 sOutHostList[ EN_MAX_OUTGOING_CONNECTIONS ];
UINT8               SendFrameBuffer[ EN_MAX_TCP_SOCKETS ][ TX_MAXFRAMELEN ];
PKTBUF              sPktbufTable[ PKTBUF_TBL_MAX ];
*/
ECE                 *sIncHostList;
ECE                 *sOutHostList;
UINT8               **SendFrameBuffer;
PKTBUF              *sPktbufTable;
/* --------------- CIPCore.ini-file Setting End ------------------- */


#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REALUDP
ECE                 sClass1Ece;
#endif
#endif

UINT32              lEnInConnectCount       = 0;
UINT32              lEnOutConnectCount      = 0;
UINT32              lTotal_lECE_connects    = 0;
UINT16              iECE_UnitCount          = 0;

UINT32              lEnBroadcastIpAddr;

extern  en_EncapTaskInfoType    en_UDPTaskInfo;

extern  const   GS_TaskSeedType en_TaskSeed[];

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
extern  GS_TaskSeedType     en_TCPRecvTask[];
extern  GS_TaskSeedType     en_TCPSendTask[];
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

#ifndef LINUX
enum
{
    SHUT_RD,
    SHUT_WR,
    SHUT_RDWR
};
#endif

/****************************************************************************
**
** Private data
**
*****************************************************************************
*/
/* Canned response data for the List Services command */
static ENCAP_OBJ_SERVICE list_services_data =
{
    {
        UC_iTOiLe( ENCAP_OBJTYPE_SERVICE_COMM ),
        UC_iTOiLe( ENCAP_SERVICE_SIZE )
    },
    {
        UC_iTOiLe( ENCAP_COMMSERVICE_VERSION ),
#ifdef EN_USE_CLASS_1
        UC_iTOiLe( ENCAP_COMMSERVICE_CIP_DIRECT | ENCAP_COMMSERVICE_IO_CONNECT ),
#else
        UC_iTOiLe( ENCAP_COMMSERVICE_CIP_DIRECT ),
#endif
        ENCAP_COMMSERVICE_NAME
    }
};

/* Canned response data for the List Targets command */
ENCAP_OBJ_TARGET list_target_data =
{
    {
        UC_iTOiLe( ENCAP_OBJTYPE_TARGET ),
        UC_iTOiLe( ENCAP_TARGET_SIZE )
    },
    UC_iTOiLe( ENCAP_PROTOCOL_VERSION ),
    UC_iTOiLe( 0 ),
    {
        0,
        0,
        0,
        0
    },      /* Target socket address */
    '\0'    /* Target Name */
};

static ENCAP_RC_DATA register_data =
{
    UC_iTOiLe( ENCAP_PROTOCOL_VERSION ),
    UC_iTOiLe( 0 )
};

/* Canned response data for the List identity command */
ENCAP_LIST_IDENT_SERVICE list_identity_data =
{
    {
        UC_iTOiLe( ENCAP_OBJTYPE_CIP_IDENTITY ),
        0,
    },
    UC_iTOiLe( ENCAP_PROTOCOL_VERSION ),
    0,
    0,
    0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,0,0,0
};

/* CPF header template */
CPFHDR   cpfhdr_tmpl =
{
    UC_iTOiLe( 2 ),
    UC_iTOiLe( CPF_TAG_ADR_SEQUENCED ),
    UC_iTOiLe( 8 ),
    0, 0,
    0, 0,
    UC_iTOiLe( CPF_TAG_PKT_CONNECTED ),
    0
};


#define SWAPWORD(data)		((data<<8)& 0xff00)|((data>>8) & 0x00ff);

/****************************************************************************
**
** Private services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** __recvmsg
**---------------------------------------------------------------------------
*/
static INT32 __recvmsg( INT32 lSockFd, void* iovBase, INT32 iovLength, UINT32 flags, struct sockaddr* from, INT32* fromLength, struct in_pktinfo* arrivedPktInfo )
{
	struct msghdr	msg;
	struct iovec	iov;
	INT32			receiveSize;
	struct cmsghdr	*cmptr;
	union
	{
		struct cmsghdr	cm;
		UINT8			control[ CMSG_SPACE( sizeof( struct in_pktinfo ) ) ];
	} control_un;

#ifdef NB_V1
	UC_SetMem( (UINT8 *)&msg, 0, sizeof(msg) );
#else
	UC_SetMem( &msg, 0, sizeof(msg) );
#endif
	msg.msg_control    = control_un.control;
	msg.msg_controllen = sizeof( control_un.control );
	msg.msg_flags      = 0;

	msg.msg_name    = from;
	msg.msg_namelen = *fromLength;
	iov.iov_base    = iovBase;
	iov.iov_len     = iovLength;
	msg.msg_iov     = &iov;
	msg.msg_iovlen  = 1;
	
	/* receive UDP message */
	if( ( receiveSize = recvmsg( lSockFd, &msg, flags ) ) < 0 )
	{
		return receiveSize;
	}
	*fromLength = msg.msg_namelen;

	if( arrivedPktInfo == NULL )
	{
		return receiveSize;
	}

#ifdef NB_V1
	UC_SetMem( (UINT8 *)arrivedPktInfo, 0, sizeof( struct in_pktinfo ) );
#else
	UC_SetMem( arrivedPktInfo, 0, sizeof( struct in_pktinfo ) );
#endif
	
	if( ( size_t )msg.msg_controllen < sizeof( struct cmsghdr ) || ( msg.msg_flags & MSG_CTRUNC ) )
	{
		/* No information available */
		return receiveSize;
	}

	for( cmptr = CMSG_FIRSTHDR( &msg ); cmptr != NULL; cmptr = CMSG_NXTHDR( &msg, cmptr ) )
	{
		if( ( cmptr->cmsg_level == IPPROTO_IP ) && ( cmptr->cmsg_type == IP_PKTINFO ) )
		{
			/* destination address available */
#ifdef NB_V1
			UC_CopyMem( (UINT8 *)arrivedPktInfo, (UINT8 *)CMSG_DATA( cmptr ), sizeof( struct in_pktinfo ) );
#else
			UC_CopyMem( arrivedPktInfo, ( struct in_pktinfo * )CMSG_DATA( cmptr ), sizeof( struct in_pktinfo ) );
#endif
			break;
		}
	}

	return receiveSize;
}
/*---------------------------------------------------------------------------
** en_cd_PktbufAlloc( )
**---------------------------------------------------------------------------
*/
PKTBUF  *en_cd_PktbufAlloc( void )
{
	PKTBUF  *psPktbuf;
	UINT32  fCritSts;

	fCritSts = GS_EnterCritical();
	{
		if( ( psPktbuf = psFreePktbufRecs ) == NULL )
		{
			GS_ExitCritical( fCritSts );
			return( NULL );
		}
		psFreePktbufRecs = psPktbuf->pNext;
	}
	GS_ExitCritical( fCritSts );

	/*
	** Initialize packet buffer fields
	*/
	UC_SetMemWords( (UINT16 *)( &psPktbuf->sEce ), 0, PKTBUF_TAG_HEADER_SIZE >> 1 );
	psPktbuf->pData = &psPktbuf->abData[ 0 ];
	return( psPktbuf );
}

/*---------------------------------------------------------------------------
** en_cd_PktbufFree( )
**---------------------------------------------------------------------------
*/
void    en_cd_PktbufFree( PKTBUF *psPktbuf )
{
    UINT32  fCritSts;

    fCritSts = GS_EnterCritical();
    {
        psPktbuf->pNext     = psFreePktbufRecs;
        psFreePktbufRecs    = psPktbuf;
    }
    GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** en_cd_SetSocketAddresses( )
**---------------------------------------------------------------------------
*/
void    en_cd_SetSocketAddresses( PKTBUF *psPktbuf, ECM_SOCK_ADDR *sa )
{
	CPF_SOCKADDR_TAG    so_tag;
	unsigned char       *pdata;
	int                 add_len;
	int                 n_tags;

	add_len = 0;
	n_tags  = 0;
	/*
	** Set pointer to the start of addenda.  On an incoming msg
	** the addenda pointer might have already been set up if there
	** were TAG_SOCKADDR's, but if there were none, or this is an
	** msg we originate, we need to set up the addenda pointer here.
	*/



	if( psPktbuf->pAdd )
	{
		pdata = psPktbuf->pAdd;
	}
	else
	{
		psPktbuf->pAdd = pdata = (void *)( ( int )psPktbuf->pData + psPktbuf->lLength );
	}
	/*
	** Clear out prototype socket tag and set non-changing fields
	*/
	UC_SetMem( (UINT8 *)&so_tag, 0, sizeof( so_tag ) );
	so_tag.sTag.iTag_length     = UC_iTOiLe( ENCAP_SOCKADDR_SIZE );
//================================================================================
//  [ NSV3 Pordting ]   Changes for Large FWD open AF_INET endianness issue 
//================================================================================
#if	0
	so_tag.sock.sSo.iSin_family = AF_INET;
#else
	so_tag.sock.sSo.iSin_family = htons(AF_INET);
#endif
	/*
	** Create O->T tag and copy it into the packet
	*/

	if( sa->sReceive.sin_port )
	{

		so_tag.sTag.iTag_type = UC_iTOiLe( CPF_TAG_SOCKADDR_OT );
		so_tag.sock.sSo.lSin_addr = sa->sReceive.sin_addr.s_addr;
		so_tag.sock.sSo.iSin_port = sa->sReceive.sin_port;

		UC_CopyMem( (UINT8 *)pdata, (UINT8 *)&so_tag, CPF_SOCKADDR_TAG_SIZE );

		add_len += CPF_SOCKADDR_TAG_SIZE;
		pdata   += CPF_SOCKADDR_TAG_SIZE;
		n_tags++;
	}
	/*
	** Create T->O tag and copy it into the packet
	*/

	if( sa->sTransmit.sin_port )
	{

		so_tag.sTag.iTag_type = UC_iTOiLe( CPF_TAG_SOCKADDR_TO );
		so_tag.sock.sSo.lSin_addr = sa->sTransmit.sin_addr.s_addr;
		so_tag.sock.sSo.iSin_port = sa->sTransmit.sin_port;

		UC_CopyMem( (UINT8 *)pdata, (UINT8 *)&so_tag, CPF_SOCKADDR_TAG_SIZE );

		add_len += CPF_SOCKADDR_TAG_SIZE;
		pdata   += CPF_SOCKADDR_TAG_SIZE;
		n_tags++;
	}
	/*
	** Update the PKTBUF fields to indicate the additional tags.
	** Note the object count includes the Null Address type, the
	** Unconnected message, plus any sockaddr info tags.
	*/
	if( n_tags )
	{
		psPktbuf->lAdd_len                  = add_len;
		psPktbuf->sEncap.sObj_list.iO_count = n_tags + 2;
		psPktbuf->sEncap.lValid             |= PKTBUF_ENCAPV_ADD;
	}



}

/*---------------------------------------------------------------------------
** en_cd_AllocMcastAddress( )
**---------------------------------------------------------------------------
*/
MCAST   *en_cd_AllocMcastAddress( void )
{
	MCAST *pMinAllocMcast;
	UINT16  i;

	pMinAllocMcast = &sStnMcastTable[ 0 ];

	for( i = 1; i < STN_MCAST_MAX; i++ )
	{
		if( sStnMcastTable[ i ].iAllocNum < pMinAllocMcast->iAllocNum )
		{
		    pMinAllocMcast = &sStnMcastTable[ i ];
		}
	}
	pMinAllocMcast->iAllocNum++;

	return( pMinAllocMcast );
}

/*---------------------------------------------------------------------------
** en_cd_FreeMcastAddress( )
**---------------------------------------------------------------------------
*/
void    en_cd_FreeMcastAddress( MCAST *map )
{
    map->iAllocNum--;
}

/*---------------------------------------------------------------------------
** en_cd_CreateMcastTable( )
**---------------------------------------------------------------------------
*/
void    en_cd_CreateMcastTable( UINT32 ipaddr, UINT32 netmask )
{
	MCAST   *map;
	UINT32  i;
	UINT32  host;
	UINT32  ma;

	if( !netmask )
	{
		if( IN_CLASSA( ipaddr ) )
		{
		    netmask = IN_CLASSA_NET;
		}
		else if( IN_CLASSB( ipaddr ) )
		{
		    netmask = IN_CLASSB_NET;
		}
		else
		{
		    netmask = IN_CLASSC_NET;
		}
	}
	host = ( ipaddr - 1 ) & ( ~netmask );

	ma = CIP_STN_MCAST_BASE + ( ( host & CIP_MCAST_HMASK ) << STN_MCAST_BSHIFT );
	for( i = 0 , map = &sStnMcastTable[ 0 ] ; i < STN_MCAST_MAX ; i++, map++, ma++ )
	{
		UC_SetMem( (UINT8 *)&map->sMc_addr, 0, sizeof( struct sockaddr_in ) );
		map->sMc_addr.sin_family        = AF_INET;
		map->sMc_addr.sin_port          = htons( CLASS1_UDP_PORT );
		map->sMc_addr.sin_addr.s_addr   = ma;
		map->iAllocNum                  = 0;
	}
}

/*---------------------------------------------------------------------------
** en_cd_InitTargetData( )
**---------------------------------------------------------------------------
*/
void    en_cd_InitTargetData( void )
{
	UINT8           *p;
	UINT16          iNameSize;
	UINT32          lNetMask;

//=============================================================================
//[NSV3 Porting] : changes for Socket family AF_INET (0x0200 swapped to 0x0002)
//=============================================================================
	/*list_identity_data.sS.iSin_family     =  AF_INET;*/		// OS9000 code
	list_identity_data.sS.iSin_family       =  htons(AF_INET);	// NSV3 porting: to resolve endianess issue
	list_identity_data.sS.iSin_port         = htons( ENCAP_SERVER_PORT );
	UC_lTObLong( &list_identity_data.sS.lSin_addr[ 0 ],(TP_GetIpAddress()) );

	list_target_data.sS.s_sock.iSin_family  = AF_INET;
	list_target_data.sS.s_sock.iSin_port    = htons( ENCAP_SERVER_PORT );
	list_target_data.sS.s_sock.lSin_addr    = TP_GetIpAddress();
	UC_SetMem( &list_target_data.sS.achS_name[ 0 ], 0, sizeof( list_target_data.sS.achS_name ) );

	iNameSize = TP_GetHostNameSize();
	if( ( iNameSize == 0 )||( iNameSize >= sizeof( list_target_data.sS.achS_name ) ) )
	{
		p = (UINT8 *)&list_target_data.sS.s_sock.lSin_addr;
		UC_ConvertIpStr( &list_target_data.sS.achS_name[ 0 ], p );
	}
	else
	{
		UC_CopyMem( (UINT8 *)&list_target_data.sS.achS_name[ 0 ], TP_GetHostName(), iNameSize );
	}

	lNetMask = TP_GetSubnetMask();
	lEnBroadcastIpAddr = ( list_target_data.sS.s_sock.lSin_addr & lNetMask ) | ~lNetMask;
	/*
	**  create the multicast table based on IP address
	*/
	en_cd_CreateMcastTable( TP_GetIpAddress(), lNetMask );
}

/*---------------------------------------------------------------------------
** en_cd_PostListen( )
**---------------------------------------------------------------------------
*/
INT32   en_cd_PostListen( void )
{
	UINT32              lFlagTrue = ~0;
	INT32               lSize_buf;
	INT32               lSockFd;
	struct sockaddr_in  sSrv_addr;

	if( ( lSockFd = socket( PF_INET, SOCK_STREAM, 0 ) ) < 0 )
	{
		/*
		** Socket error.  Without a socket we cannot do anything
		*/
		GS_TerminateSelfTask();
	}
	UC_SetMem( (UINT8 *)&sSrv_addr, 0, sizeof( sSrv_addr ) );
	sSrv_addr.sin_family        = AF_INET;
	sSrv_addr.sin_addr.s_addr   = 0;
	sSrv_addr.sin_port          = htons( ENCAP_SERVER_PORT );
	/*
	** Bind the server to TCP_PORT, which the client knows
	*/
	setsockopt( lSockFd, SOL_SOCKET, SO_REUSEADDR, ( char * ) &lFlagTrue, sizeof( lFlagTrue ) );
	setsockopt( lSockFd, SOL_SOCKET, SO_KEEPALIVE, ( char * ) &lFlagTrue, sizeof( lFlagTrue ) );
	/*
	** Get a size buffer at least large enough for a full packet, and also
	** keep it a power of 2. Keep it at least 4k in size
	*/
	lSize_buf = TCP_SOCKET_BUF_SIZE;
	while( lSize_buf < PKTBUF_MAX_DATA )
	{
		lSize_buf <<= 1;
	}
	setsockopt( lSockFd, SOL_SOCKET, SO_SNDBUF, ( char * ) &lSize_buf, sizeof( lSize_buf ) );
	setsockopt( lSockFd, SOL_SOCKET, SO_RCVBUF, ( char * ) &lSize_buf, sizeof( lSize_buf ) );

	if( bind( lSockFd, (struct sockaddr *)&sSrv_addr, sizeof( sSrv_addr ) ) < 0 )
	{
		/*
		** If we can't bind, no one can conect, fatal out
		*/
		GS_TerminateSelfTask();
	}
	if( listen( lSockFd, 5 ) < 0 )
	{
		/*
		** If we can't bind, no one can conect, fatal out
		*/
		GS_TerminateSelfTask();
	}
	return( lSockFd );
}

/*---------------------------------------------------------------------------
** en_cd_ListServicesRequest( )
**---------------------------------------------------------------------------
*/
void    en_cd_ListServicesRequest( ECE *psEce )
{
	PKTBUF  *psPktBuf;

	if( ( psPktBuf = en_cd_PktbufAlloc( ) ) != NULL )
	{
		psPktBuf->sEncap.sHdr.iEncaph_command       = ENCAP_CMD_LISTSERVICES;
		psPktBuf->sEncap.sHdr.lEncaph_status        = 0;
		psPktBuf->sEncap.sHdr.lEncaph_session       = 0;
		psPktBuf->sEncap.sHdr.alEncaph_context[ 0 ] = 0;
		psPktBuf->sEncap.sHdr.alEncaph_context[ 1 ] = 0;
		psPktBuf->sEncap.sHdr.iEncaph_length        = 0;
		psPktBuf->sEncap.lValid                     = 0;
		psPktBuf->lLength                           = 0;
	}
	if( !en_cd_SendEncapCommand( psEce, psPktBuf ) )
	{
		en_cd_PktbufFree( psPktBuf );
	}
}
/*---------------------------------------------------------------------------*/
/* cipApp_timeoutHandler                                                     */
/*---------------------------------------------------------------------------*/
void en_cd_timeoutHandler( int signo )
{
//	_os_rte();
}

/*---------------------------------------------------------------------------
** en_cd_TcpConnect( )
**---------------------------------------------------------------------------
*/
BOOL8   en_cd_TcpConnect( struct sockaddr_in *psF_Addr, INT32 *lSockfd, UINT32 lConnectTimeout )
{
	INT32               lNewSockFd;
	INT32               nStatus = 0;
	UINT32              lOptSet = 1;
	struct sockaddr_in  sCli_addr;
	UINT32              lSize;
	UINT32              fHaveFd;
	int                 alarmId = -1;
	void*               prevSignalHandler;
	UINT32					fCritSts = 0;

	fHaveFd = FALSE;
	do
	{
		/*
		** create a socket to use for outgoing connections
		*/
		if( ( lNewSockFd = socket( AF_INET, SOCK_STREAM, 0 ) ) < 0 )
		{
			nStatus = lNewSockFd;
			break;
		}
		fHaveFd = TRUE;
		/*
		** set common socket options.  Should not get any errors at
		** this point, but check for them anyway.
		*/
		lSize = 6144;
		if( ( nStatus = setsockopt( lNewSockFd, SOL_SOCKET, SO_SNDBUF, (char *)&lSize, sizeof( lSize ) ) ) < 0 )
		{
			break;
		}
		lSize = 6144;
		if( ( nStatus = setsockopt( lNewSockFd, SOL_SOCKET, SO_RCVBUF, (char *)&lSize, sizeof( lSize ) ) ) < 0 )
		{
			break;
		}
		if( ( nStatus = setsockopt( lNewSockFd, SOL_SOCKET, SO_KEEPALIVE, (char *)&lOptSet, sizeof( lOptSet ) ) ) < 0 )
		{
			break;
		}
		if( ( nStatus = setsockopt( lNewSockFd, IPPROTO_TCP, TCP_NODELAY, (char *)&lOptSet, sizeof( lOptSet ) ) ) < 0 )
		{
			break;
		}
#ifdef EIPU /* EIP Unit only */
		{
			int optval;
			optval = 3;
			if( ( nStatus = setsockopt( lNewSockFd, IPPROTO_TCP, TCP_MAXRT, (char *)&optval, sizeof( int ) ) ) < 0 )
			{
				break;
			}
		}
#endif
		UC_SetMem( (UINT8 *)&sCli_addr, 0, sizeof( sCli_addr ) );
		sCli_addr.sin_family        = AF_INET;
		sCli_addr.sin_port          = 0;
		sCli_addr.sin_addr.s_addr   = 0;

		if( ( nStatus = bind( lNewSockFd, (struct sockaddr *)&sCli_addr, sizeof( sCli_addr ) ) ) < 0 )
		{
			break;
		}

#ifdef OS9000
		lConnectTimeout = ( lConnectTimeout > ENCAP_CONNECT_TIMEOUT_MARGIN )
			 ? ( lConnectTimeout - ENCAP_CONNECT_TIMEOUT_MARGIN ) : ENCAP_CONNECT_TIMEOUT_MARGIN;
		fCritSts = GS_EnterCritical();
		{
			prevSignalHandler = GS_Signal(SIGCONNECTCANCEL, en_cd_timeoutHandler);
			alarmId = GS_SetAlarm( SIGCONNECTCANCEL, ( lConnectTimeout * CLOCKS_PER_SEC ) / 1000 );
			if ( alarmId == -1 )
			{
				GS_Signal(SIGCONNECTCANCEL, prevSignalHandler);
				GS_ExitCritical( fCritSts );
				break;
			}
#endif

			/*
			** Initiate a connection to the host
			*/
			if( ( nStatus = connect( lNewSockFd, (struct sockaddr *)psF_Addr, sizeof( *psF_Addr ) ) ) < 0 )
			{
				/*
				** Something happened.
				** Could be that the host we were going to connect to shut down.
				** This should not be a fatal error as it might not be our fault.
				*/
				GS_ExitCritical( fCritSts );
				break;
			}
#ifdef OS9000
		}
		GS_ExitCritical( fCritSts );
#endif
	} while( 0 );

#ifdef OS9000
	if( alarmId != -1 )
	{
		GS_DeleteAlarm(alarmId);
		GS_Signal(SIGCONNECTCANCEL, prevSignalHandler);
	}
#endif

    if( nStatus < 0 )
    {
		if( fHaveFd )
		{
			close( lNewSockFd );
		}
		return( FALSE );
	}
	else
	{
		*lSockfd = lNewSockFd;
		return( TRUE );
	}
}

/*---------------------------------------------------------------------------
** en_cd_EncapErrorReply( )
**---------------------------------------------------------------------------
*/
void    en_cd_EncapErrorReply( ECE *psEce, PKTBUF *psPktBuf, UINT32 lValue, void *data, INT32 nDataLen )
{
	ENCAPH  *psEncapHdr = (ENCAPH *)( &psPktBuf->sEncap.sHdr );

	psPktBuf->pData = &psPktBuf->abData[ 0 ];
	psPktBuf->lLength = nDataLen;
	if( nDataLen )
	{
		UC_CopyMem( (UINT8 *)&psPktBuf->abData[ 0 ], (UINT8 *)data,  nDataLen );
	}
	psEncapHdr->iEncaph_length = nDataLen;
	psEncapHdr->lEncaph_status = lValue;
	psPktBuf->sEncap.lValid = 0;
	if( !en_cd_SendEncapCommand( psEce, psPktBuf ) )
	{
		en_cd_PktbufFree( psPktBuf );
	}
}

/*---------------------------------------------------------------------------
** en_cd_CheckAndGetServices( )
**---------------------------------------------------------------------------
*/
INT32   en_cd_CheckAndGetServices( void *data, INT32 lLen, ENCAP_SERVICE *psServices )
{
	ENCAP_OBJ_LIST  *psObjList;
	ENCAP_OBJ_HDR   *psObjHdr;
	ENCAP_SERVICE   *psEncapService;
	INT32           nObjCount;
	INT32           nObjLen;
	INT32           i;
	INT32           nValid = FALSE;

	do
	{
		/*
		** Must have at least a standard object list header
		*/
		if( lLen < ENCAP_OBJ_LIST_SIZE )
		{
		    break;
		}
		psObjList = data;
		nObjCount = UC_iTOiLe( psObjList->iO_count );

		lLen -= ENCAP_OBJ_LIST_SIZE;
		psObjHdr = ( ENCAP_OBJ_HDR * )( ( INT32 ) psObjList + ENCAP_OBJ_LIST_SIZE );
		psEncapService = ( ENCAP_SERVICE * ) NULL;

		for( i = 0 ; i < nObjCount ; i++ )
		{
		    /*
		    ** Check the length to make sure a standard object header exists.
		    ** Extract the object length, and make sure that it is consistent with
		    ** the remaining length.
		    */
		    if( lLen < ENCAP_OBJ_HDR_SIZE )
		    {
		        break;
		    }
		    nObjLen = UC_iTOiLe( psObjHdr->iObj_length );
		    lLen -= ENCAP_OBJ_HDR_SIZE;
		    if( lLen < nObjLen )
		    {
		        break;
		    }
		    /*
		    ** The desired object is COMMSERVICE
		    */
		    if( psObjHdr->iObj_type == UC_iTOiLe( ENCAP_OBJTYPE_SERVICE_COMM ) )
		    {
		        psEncapService = ( ENCAP_SERVICE * ) & ( ( ( ENCAP_OBJ_TARGET * ) psObjHdr )->sS );
		        break;
		    }
		    else
		    {
		        psObjHdr = ( ENCAP_OBJ_HDR * ) ( ( INT32 )psObjHdr + ENCAP_OBJ_HDR_SIZE + nObjLen );
		        lLen -= nObjLen;
		    }
		}
		/*
		** Check version and flags in any COMMSERVICE object which was found
		*/
		if( psEncapService )
		{
		    UC_iTOiLeSET( psEncapService->iS_version );
		    if( psEncapService->iS_version != ENCAP_COMMSERVICE_VERSION )
		    {
		        break;
		    }
		    UC_iTOiLeSET( psEncapService->iS_flags );
		    if( ( psEncapService->iS_flags & ENCAP_COMMSERVICE_CIP_DIRECT ) == 0 )
		    {
		        break;
		    }
		    *psServices = *psEncapService;
		    nValid = TRUE;
		}
	} while ( 0 );
	return ( nValid );
}

/*---------------------------------------------------------------------------
** en_cd_RegisterRequest( )
**---------------------------------------------------------------------------
*/
PKTBUF  *en_cd_RegisterRequest( ECE *psEce )
{
	PKTBUF          *psPktBuf;
	ENCAP_RC_DATA   *psRCData;

	if( ( psPktBuf = en_cd_PktbufAlloc( ) ) != NULL )
	{
		psPktBuf->sEncap.sHdr.iEncaph_command       = ENCAP_CMD_REGISTERSESSION;
		psPktBuf->sEncap.sHdr.lEncaph_status        = 0;
		psPktBuf->sEncap.sHdr.lEncaph_session       = 0;
		psPktBuf->sEncap.sHdr.alEncaph_context[ 0 ] = 0;
		psPktBuf->sEncap.sHdr.alEncaph_context[ 1 ] = 0;
		psPktBuf->sEncap.sHdr.iEncaph_length = ENCAP_RC_DATA_SIZE;

		psRCData = psPktBuf->pData;
		psRCData->iRc_version = UC_iTOiLe( ENCAP_PROTOCOL_VERSION );
		psRCData->iRc_flags = 0;

		psPktBuf->sEncap.lValid = 0;
		psPktBuf->lLength = ENCAP_RC_DATA_SIZE;
	}
	return( psPktBuf );
}

/*---------------------------------------------------------------------------
** en_cd_ListServicesReceived( )
**---------------------------------------------------------------------------
*/
void    en_cd_ListServicesReceived( ECE *psEce, PKTBUF *psPktBuf )
{
	ENCAPH  *psEncapHdr = (ENCAPH *)( &psPktBuf->sEncap.sHdr );
	INT32   valid = FALSE;
	PKTBUF  *psRRequest;

	switch( psEce->sEid.u.type )
	{
		/*
		** Process a request from a client for a list of our services
		*/
		case ECE_TYPE_INBOUND:
		    /*
		    ** Check length of command specific data. There shouldn't be any.
		    */
		    if( psEncapHdr->iEncaph_length != 0 )
		    {
		        en_cd_EncapErrorReply( psEce, psPktBuf, ENCAP_E_BADDATA, NULL, 0 );
		    }
		    else
		    {
		        if( psEncapHdr->lEncaph_status == ENCAP_E_SUCCESS )
		        {
		            UC_CopyMem( (UINT8 *)&psPktBuf->abData[ 0 ], (UINT8 *)&list_services_data, sizeof( list_services_data ) );
		            psPktBuf->lLength = sizeof( list_services_data );
		            psPktBuf->sEncap.sObj_list.iO_count = 1;
		            psPktBuf->sEncap.lValid = PKTBUF_ENCAPV_OBJ;
		            psEncapHdr->lEncaph_status = 0;
		            psEncapHdr->iEncaph_length = ENCAP_OBJ_LIST_SIZE + psPktBuf->lLength;
		            if( !en_cd_SendEncapCommand( psEce, psPktBuf ) )
		            {
		                en_cd_PktbufFree( psPktBuf );
		            }
		        }
		        else
		        {
		            en_cd_PktbufFree( psPktBuf );
		        }
		    }
		    break;

		case ECE_TYPE_OUTBOUND:
		    /*
		    ** Process a ListServices reply.  Parse the reply to
		    ** verify that the Communications service is supported, has the correct
		    ** version, and supports CIP direct execution. If all of the criteria are
		    ** met, then attempt to register with the server.
		    */
		    do
		    {
		        /*
		        ** Only valid state for the ECE is CONNECTED
		        */
		        if( psEce->lState != ECE_STATE_CONNECTED )
		        {
		            break;
		        }
		        /*
		        ** A non-zero status indicates that the request was not accepted.
		        */
		        if( psEncapHdr->lEncaph_status != ENCAP_E_SUCCESS )
		        {
		            break;
		        }
		        /*
		        ** The ENCAP length must be consistent with remaining data
		        */
		        if( psEncapHdr->iEncaph_length != psPktBuf->lLength )
		        {
		            break;
		        }
		        /*
		        ** Call function to parse the packet and verify that the server
		        ** supports the requested function.
		        */
		        valid = en_cd_CheckAndGetServices( psPktBuf->pData, psPktBuf->lLength, &psEce->sServices );
		    } while ( 0 );
		    /*
		    ** Free the incoming request so that a buffer is available for the
		    ** next ENCAP command that we may potentially send.  If all the checks
		    ** have passed, then attempt to Register with the server.  Close out
		    ** the ECE if the ListServices was incorrect or the Register request
		    ** could not be generated.
		    */
		    en_cd_PktbufFree( psPktBuf );
		    if ( valid == FALSE )
		    {
		        en_cd_CloseEce( psEce, FALSE );
		    }
		    else
		    {
		        if( ( psRRequest = en_cd_RegisterRequest( psEce ) ) != NULL )
		        {
		            if( !en_cd_SendEncapCommand( psEce, psRRequest ) )
		            {
		                en_cd_PktbufFree( psRRequest );
		            }
		            else
		            {
		                if ( psEce->lState == ECE_STATE_CONNECTED )
		                {
		                    psEce->lState = ECE_STATE_REGISTER;
		                }
		            }
		        }
		        else
		        {
		            en_cd_CloseEce( psEce, FALSE );
		        }
		    }
		    break;
		/*
		** Not sure how this could happen, but we should crash on the error.
		*/
		default:
		    break;
	}
}

/*----------------------------------------------------------------------------
** en_cd_ListInterfacesReceived( )
**---------------------------------------------------------------------------
**/
void    en_cd_ListInterfacesReceived( ECE *psEce, PKTBUF *psPktBuf )
{
	ENCAPH  *psEncapHdr = ( ENCAPH * )( &psPktBuf->sEncap.sHdr );

	switch( psEce->sEid.u.type )
	{
		/*
		** Process a request from a client for a list of our services
		*/
		case ECE_TYPE_INBOUND:
		    /*
		    ** Check length of command specific data. There shouldn't be any.
		    */
		    if( psEncapHdr->iEncaph_length != 0 )
		    {
		        en_cd_EncapErrorReply( psEce, psPktBuf, ENCAP_E_BADDATA, NULL, 0 );
		    }
		    else
		    {
		        if( psEncapHdr->lEncaph_status == ENCAP_E_SUCCESS )
		        {
		            psPktBuf->sEncap.sObj_list.iO_count = 0;   /* Currently not implemented */

		            psPktBuf->lLength = psPktBuf->sEncap.sObj_list.iO_count * ENCAP_OBJ_TARGET_SIZE;
		            psPktBuf->sEncap.lValid = PKTBUF_ENCAPV_OBJ;
		            psEncapHdr->lEncaph_status = 0;
		            psEncapHdr->iEncaph_length = ENCAP_OBJ_LIST_SIZE + psPktBuf->lLength;
		            if( !en_cd_SendEncapCommand( psEce, psPktBuf ) )
		            {
		                en_cd_PktbufFree( psPktBuf );
		            }
		        }
		        else
		        {
		            en_cd_PktbufFree( psPktBuf );
		        }
		    }
		    break;
		/*
		** Silently ignore the command...
		*/
		case ECE_TYPE_OUTBOUND:
		    en_cd_PktbufFree( psPktBuf );
		    break;
		/*
		** Not sure how this could happen, but we should crash on the error.
		*/
		default:
		    break;
	}
}

/*---------------------------------------------------------------------------
** en_cd_ListTargetsReceived( )
**---------------------------------------------------------------------------
*/
void    en_cd_ListTargetsReceived( ECE *psEce, PKTBUF *psPktBuf )
{
    ENCAPH  *psEncapHdr = ( ENCAPH * )( &psPktBuf->sEncap.sHdr );

    switch( psEce->sEid.u.type )
    {
        /*
        ** Process a request from a client for target ( server ) information
        */
        case ECE_TYPE_INBOUND:
            /*
            ** Check length of command specific data. There shouldn't be any.
            */
            if ( psEncapHdr->iEncaph_length != 0 )
            {
                en_cd_EncapErrorReply( psEce, psPktBuf, ENCAP_E_BADDATA, NULL, 0 );
            }
            else
            {
                if ( psEncapHdr->lEncaph_status == ENCAP_E_SUCCESS )
                {
                    UC_CopyMem( (UINT8 *)&psPktBuf->abData[ 0 ], (UINT8 *)&list_target_data, sizeof( list_target_data ) );
                    psPktBuf->lLength = sizeof( list_target_data );
                    psPktBuf->sEncap.sObj_list.iO_count = 1;
                    psPktBuf->sEncap.lValid = PKTBUF_ENCAPV_OBJ;
                    psEncapHdr->lEncaph_status = 0;
                    psEncapHdr->iEncaph_length = ENCAP_OBJ_LIST_SIZE + psPktBuf->lLength;
                    if( !en_cd_SendEncapCommand( psEce, psPktBuf ) )
                    {
                        en_cd_PktbufFree( psPktBuf );
                    }
                }
                else
                {
                    en_cd_PktbufFree( psPktBuf );
                }
            }
            break;
        /*
        ** Silently ignore the command
        */
        case ECE_TYPE_OUTBOUND:
            en_cd_PktbufFree( psPktBuf );
            break;
        /*
        ** Not sure how this could happen, but we should crash on the error.
        */
        default:
            break;
    }
}

/*----------------------------------------------------------------------------
** en_cd_ListIdentityReceived( )
**---------------------------------------------------------------------------
**/
void    en_cd_ListIdentityReceived( ECE *psEce, PKTBUF *psPktBuf )
{
    ENCAPH  *psEncapHdr = ( ENCAPH * )( &psPktBuf->sEncap.sHdr );
    ENCAP_LIST_IDENT_SERVICE    *pslist;
    UINT32                      lWaitTime;
    UINT16                      iDataSize;




    switch( psEce->sEid.u.type )
    {
        /*
        ** Process a request from a client for a list of our services
        */
        case ECE_TYPE_INBOUND:
            if( psEncapHdr->iEncaph_length != 0 )
            {
                if( psEncapHdr->iEncaph_length < ( sizeof( ENCAP_OBJ_LIST ) + sizeof( ENCAP_LIST_IDENT_SERVICE ) ) )
                {
                    en_cd_PktbufFree( psPktBuf );
                    return;
                }
                EN_CD_ListIdentityResponse( psPktBuf->sEce.sAddr.sin_addr.s_addr );
                en_cd_PktbufFree( psPktBuf );
            }
            else
            {
                if ( psEncapHdr->lEncaph_status == ENCAP_E_SUCCESS )
                {
                    UC_CopyMem( (UINT8 *)&psPktBuf->abData[ 0 ], (UINT8 *)&list_identity_data, sizeof( list_identity_data ) );
                    pslist = (ENCAP_LIST_IDENT_SERVICE *)&psPktBuf->abData[ 0 ];
                    iDataSize = ID_GetIdentity( (UINT8 *)&pslist->sS.iVendor ) + 18;
                    pslist->sH.iObj_length = UC_iTOiLe( iDataSize );

                    psPktBuf->lLength = (UINT32)( iDataSize + 4 );
                    psPktBuf->sEncap.sObj_list.iO_count = 1;
                    psPktBuf->sEncap.lValid = PKTBUF_ENCAPV_OBJ;
                    psEncapHdr->lEncaph_status = 0;
                    psEncapHdr->iEncaph_length = ENCAP_OBJ_LIST_SIZE + psPktBuf->lLength;

                    /* List identity response delay algorithm */
//=========================================================================================
// [ NSV3 Porting ]  : Implimentation of dynamic response delay
//=========================================================================================
					if( psPktBuf->sEce.fBroadcast )
					{
#if 0
                    	lWaitTime = EN_CD_LIST_RESP_SEND_BASE_DELAY			// response delay calculated based on ip address host
                    	            + ( EN_CD_LIST_RESP_SEND_ADD_DELAY * ( list_target_data.sS.s_sock.lSin_addr & 0x000000FF ) );

#else

						static int lWaitTime_prev, req_prev;
						int r_num = 0 ;
						int req_delay;

// MaxResponseDelay calculation :

						if((psEncapHdr->alEncaph_context[ 0 ]) == NULL || (psEncapHdr->alEncaph_context[ 0 ]) > 2000 || (psEncapHdr->alEncaph_context[ 0 ]) == 0 ) {
							req_delay = 2000;													// if request is 0ms or greater 2000ms then consider 2000ms as MaxRespose delay
						}
						else if((psEncapHdr->alEncaph_context[ 0 ]) < 500){
							req_delay= 500;													    // if request less than 500ms then consider Maxresponse Delay as 500ms
						}
						else{
							req_delay = (psEncapHdr->alEncaph_context[ 0 ]);                    // else requested Max response Delay
						}

//************************
//random number generator
//************************

						r_num =(rand() % (req_delay-50) );						// random number generated in range of 0-Max response Delay (-50 for  system induced latency)
						lWaitTime =   r_num;									// random number added to base delay

// condition check for delay not greater than request max delay

						if( req_delay == req_prev ){
							lWaitTime = lWaitTime_prev + 123 ;				// to maintain mean difference between Two same consicutive delay requests, increased the lWaitTime with 123ms 																    // increasing the delay by 123 ms.
						}

						if(lWaitTime >(req_delay-50)){						 // If delay value overruns the request in same delay requests , roll off and start from 0ms.
							lWaitTime=0;
						}

						req_prev  = req_delay;
						lWaitTime_prev=lWaitTime;
#endif /*NSV3 porting*/

                    	GS_DelayTask( lWaitTime );
					}

                    if( !en_cd_SendEncapCommand( psEce, psPktBuf ) )
                    {
                        en_cd_PktbufFree( psPktBuf );
                    }
                }
                else
                {
                    en_cd_PktbufFree( psPktBuf );
                }
            }
            break;
        /*
        ** Silently ignore the command...
        */
        case ECE_TYPE_OUTBOUND:
            en_cd_PktbufFree( psPktBuf );
            break;
        /*
        ** Not sure how this could happen, but we should crash on the error.
        */
        default:
            break;
    }
}

/*---------------------------------------------------------------------------
** en_cd_RegisterReceived( )
**---------------------------------------------------------------------------
*/
void    en_cd_RegisterReceived( ECE *psEce, PKTBUF *psPktBuf )
{
	ENCAPH          *psEncapHdr = ( ENCAPH * )( &psPktBuf->sEncap.sHdr );
	EnCdMessageType *pEnCdMessage;
	void            *data = NULL;
	INT32           data_len = 0;
	INT32           status = ENCAP_E_SUCCESS;
	UINT32          lSid;
	ENCAP_RC_DATA   *rc;
	INT32           valid = FALSE;
	UINT32          fCritSts;

	switch( psEce->sEid.u.type )
	{
		/*
		** Process a request from a client to register
		*/
		case ECE_TYPE_INBOUND:
		    rc = (ENCAP_RC_DATA *)psPktBuf->pData;

		    if( psEncapHdr->lEncaph_status != ENCAP_E_SUCCESS )
		    {
		        en_cd_PktbufFree( psPktBuf );
		        return;
		    }
		    do
		    {
		        /*
		        ** Check the length of command specific data. If the length is
		        ** correct, assume that the length in the ENCAP header matches the
		        ** length for the PKTBUF data area.
		        */
		        if( psEncapHdr->iEncaph_length != ENCAP_RC_DATA_SIZE )
		        {
		            status = ENCAP_E_BADDATA;
		            break;
		        }
		        if( psEncapHdr->lEncaph_opt != 0 )
		        {
		            en_cd_PktbufFree( psPktBuf );
		            return;
		        }
		        /*
		        ** Check for an attempt to register a session on an endpoint that
		        ** doesn't allow it, such as the UDP/IP listener.
		        */
		        if( psEce->lFlags & ECE_FLAG_NOSESSION )
		        {
		            status = ENCAP_E_UNHANDLED_CMD;
		            break;
		        }
		        /*
		        ** Check for duplicate session request.  Protocol is not clear on
		        ** the response for this case, but it should be treated as an
		        ** error.
		        */
		        if( psEce->lState == ECE_STATE_ACTIVE )
		        {
		            status = ENCAP_E_UNHANDLED_CMD;
		            break;
		        }
		        /*
		        ** Any error from this point returns the version and flags of this
		        ** task.
		        */
		        data = &register_data;
		        data_len = sizeof( register_data );
		        /*
		        ** Verify that versions of the protocol match
		        */
		        UC_iTOiLeSET( rc->iRc_version );
		        if( rc->iRc_version != ENCAP_PROTOCOL_VERSION )
		        {
		            status = ENCAP_E_UNSUPPORTED_REV;
		            break;
		        }
		        /*
		        ** Verify that server can support the requested capabilities
		        */
		        UC_iTOiLeSET( rc->iRc_flags );
		        if( rc->iRc_flags != 0 )
		        {
		            status = ENCAP_E_UNSUPPORTED_REV;
		            break;
		        }
		        /*
		        ** Checks have passed.  Indicate that the client is registered
		        */
		        psEce->lState = ECE_STATE_ACTIVE;
		        psEce->lSid = psEce->sEid.l;
		        fCritSts = GS_EnterCritical();
		        {
		            if( psEce->lUse != ECE_USE_FREE )
		            {
		                pEnCdMessage = (EnCdMessageType *)GS_MallocCriti( sizeof( EnCdMessageType ) );
		                pEnCdMessage->lMsghead      = 0;
		                pEnCdMessage->Command       = SENDSID;
		                pEnCdMessage->pS.PacketBuf  = NULL;
		                if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
		                {
		                    GS_FreeCriti( pEnCdMessage );
		                }
		            }
		        }
		        GS_ExitCritical( fCritSts );
		    } while ( 0 );
		    /*
		    ** Return success or error.  Copy back our RegisterSession Data. Note
		    ** that lengths in ENCAP header and packet are the same.
		    */
		    if( status == ENCAP_E_SUCCESS )
		    {
		        UC_CopyMem( (UINT8 *)&psPktBuf->abData[ 0 ], (UINT8 *)&register_data, sizeof( register_data ) );
		        psEncapHdr->lEncaph_session = psEce->lSid;
		        psEncapHdr->lEncaph_status = 0;
		        if( !en_cd_SendEncapCommand( psEce, psPktBuf ) )
		        {
		            en_cd_PktbufFree( psPktBuf );
		        }
		    }
		    else
		    {
		        en_cd_EncapErrorReply( psEce, psPktBuf, status, data, data_len );
		    }
		    break;

		/*
		** Process a response to our request to register
		*/
		case ECE_TYPE_OUTBOUND:
		    do
		    {
		        /*
		        ** Only valid state for the ECE is REGISTER
		        */
		        if( psEce->lState != ECE_STATE_REGISTER )
		        {
		            break;
		        }
		        /*
		        ** A non-zero status indicates that the request was not accepted.
		        ** Check length of command specific data. If length is correct,
		        ** assume that the length in the ENCAP header matches the length of
		        ** the PKTBUF data area.
		        */
		        if( psEncapHdr->lEncaph_status != ENCAP_E_SUCCESS )
		        {
		            break;
		        }
		        if( psEncapHdr->iEncaph_length != ENCAP_RC_DATA_SIZE )
		        {
		            break;
		        }
		        rc = psPktBuf->pData;
		        /*
		        ** Verify that versions of the protocol match
		        */
		        UC_iTOiLeSET( rc->iRc_version );
		        if( rc->iRc_version != ENCAP_PROTOCOL_VERSION )
		        {
		            break;
		        }
		        /*
		        ** Extract session identifier from the ENCAP message and set the
		        ** valid flag so that the next step in creating the session is
		        ** performed.
		        */
		        lSid = psEncapHdr->lEncaph_session;
		        valid = TRUE;
		    } while ( 0 );
		    /*
		    ** Free the incoming request so that a buffer is available for the
		    ** next ENCAP command that we may potentially send.
		    */
		    en_cd_PktbufFree( psPktBuf );
		    /*
		    ** If checks have passed, then the session is established. Set state
		    ** to active, save the session identifier and arm the inactivity
		    ** timer.
		    */
		    if( valid == TRUE )
		    {
		        psEce->lSid     = lSid;
		        psEce->lState   = ECE_STATE_ACTIVE;
		        /*
		        ** Command to let the tx task know we are connected
		        ** with Session Id of new connection
		        */
		        fCritSts = GS_EnterCritical();
		        {
		            if( psEce->lUse != ECE_USE_FREE )
		            {
		                pEnCdMessage = (EnCdMessageType *)GS_MallocCriti( sizeof( EnCdMessageType ) );
		                pEnCdMessage->lMsghead      = 0;
		                pEnCdMessage->Command       = SENDSID;
		                pEnCdMessage->pS.PacketBuf  = NULL;
		                pEnCdMessage->Sid           = lSid;
		                if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
		                {
		                    GS_FreeCriti( pEnCdMessage );
		                }
		            }
		        }
		        GS_ExitCritical( fCritSts );
		    }
		    else
		    {
		        en_cd_CloseEce( psEce, FALSE );
		    }
		    break;
	/*
	** Not sure how this could happen, but we should crash on the error.
	*/
	default:
		break;
	}
}

/*---------------------------------------------------------------------------
** en_cd_UnRegisterReceived( )
**---------------------------------------------------------------------------
*/
void    en_cd_UnRegisterReceived( ECE *psEce, PKTBUF *psPktBuf )
{
	INT32   status;
	ENCAPH  *psEncapHdr = ( ENCAPH * )( &psPktBuf->sEncap.sHdr );

	switch( psEce->sEid.u.type )
	{
		/*
		** Command received on inbound session.  Perform basic checks of packet.
		** Generate error reply or close out session.
		*/
		case ECE_TYPE_INBOUND:
		    do
		    {
		        if( ( psEce->lState != ECE_STATE_ACTIVE )||( psEce->lSid != psEncapHdr->lEncaph_session ) )
		        {
		            status = ENCAP_E_BAD_SESSIONID;
		            break;
		        }
		        /*
		        ** Check length of command specific data. There shouldn't be any.
		        */
		        if( psEncapHdr->iEncaph_length != 0 )
		        {
		            status = ENCAP_E_BADDATA;
		            break;
		        }
		        status = ENCAP_E_SUCCESS;
		    } while ( 0 );
		    /*
		    ** Error in packet.  The PKTBUF can be used to generate and send a reply.
		    */
		    if( status != ENCAP_E_SUCCESS )
		    {
		        en_cd_EncapErrorReply( psEce, psPktBuf, status, NULL, 0 );
		    }
		    else
		    {
		        en_cd_CloseEce( psEce, FALSE );
		        en_cd_PktbufFree( psPktBuf );
		    }
		    break;

		/*
		** Command ( reply ) received on outbound session.  Close out session
		** always.
		*/
		case ECE_TYPE_OUTBOUND:
		    en_cd_CloseEce( psEce, FALSE );
		    en_cd_PktbufFree( psPktBuf );
		    break;
	}
}

/*---------------------------------------------------------------------------
** en_cd_DataTransferReceived( )
**---------------------------------------------------------------------------
*/
void    en_cd_DataTransferReceived( ECE *psEce, PKTBUF *psPktBuf )
{
	CPF_TAG tag;
	INT32   iO_count;
	INT32   tag_len;
	INT32   len;
	INT32   i;
	ENCAPH  *psEncapHdr;
	INT32   status;
	char    *data;
	INT32   ot;
	INT32   to;

	psEncapHdr = (ENCAPH *)( &psPktBuf->sEncap.sHdr );
	status = ENCAP_E_SUCCESS;
	data = psPktBuf->pData;
	ot = 0;
	to = 0;
	do
	{
		/*
		** The Session must be established before any of the data transfer commands can be used.
		*/
		if( ( psEce->lState != ECE_STATE_ACTIVE )||( psEce->lSid != psEncapHdr->lEncaph_session ) )
		{
		    status = ENCAP_E_BAD_SESSIONID;
		    break;
		}
		/*
		** Get any remaining parameters for the command, but only if the status code indicates success.
		*/
		if( psEncapHdr->lEncaph_status == ENCAP_E_SUCCESS )
		{
		    /*
		    ** Get the initial data length from ENCAP header.  The length is used
		    ** to sanity check the rest of the packet as parameters are parsed.
		    */
		    len = psEncapHdr->iEncaph_length;
		    if( len < ENCAP_DT_HDR_SIZE )
		    {
		        status = ENCAP_E_BADDATA;
		        break;
		    }
		    /*
		    ** Grab the parameters from the data transfer header. Adjust the
		    ** packet pointer and the remaining length to account for the values
		    ** that were just read.
		    */
		    UC_CopyMem( (UINT8 *)&psPktBuf->sEncap.sDt_hdr, (UINT8 *)data, ENCAP_DT_HDR_SIZE );
		    UC_iTOiLeSET( psPktBuf->sEncap.sDt_hdr.iDt_timeout );
		    psPktBuf->sEncap.lValid |= PKTBUF_ENCAPV_DT;

		    data = ( char * ) ( ( INT32 ) data + ENCAP_DT_HDR_SIZE );   /* Point beyond dt hdr */
		    len -= ENCAP_DT_HDR_SIZE;      /* Remove hdr from length field */
		    /*
		    ** Next, check for a standard object header which should precede the individual header tags.
		    */
		    if( len < ENCAP_OBJ_LIST_SIZE )
		    {
		        status = ENCAP_E_BADDATA;
		        break;
		    }
		    UC_CopyMem( (UINT8 *)&psPktBuf->sEncap.sObj_list, (UINT8 *)data, ENCAP_OBJ_LIST_SIZE );
		    UC_iTOiLeSET( psPktBuf->sEncap.sObj_list.iO_count );
		    psPktBuf->sEncap.lValid |= PKTBUF_ENCAPV_OBJ;

		    iO_count = psPktBuf->sEncap.sObj_list.iO_count;
		    /*
		    ** Point to the data beyond Objects
		    */
		    data = ( char * ) ( ( INT32 ) data + ENCAP_OBJ_LIST_SIZE );
		    /*
		    ** Remove the object length from the total
		    */
		    len -= ENCAP_OBJ_LIST_SIZE;
		    /*
		    ** Parse the tags in the packet. Convert the standard tag header to
		    ** host byte order. Set the appropriate valid bits in the valid mask
		    ** of the PKTBUF as the tags are validated.
		    */
		    for( i = 0; ( status == ENCAP_E_SUCCESS ) && ( i < iO_count ); i++ )
		    {
		        /*
		        ** Copy the tag header into a place where it can be converted into
		        ** host standard byte order.  Then decode the tag to find out where
		        ** it belongs.  Make sure that the tag length doesn't exceed the
		        ** amount of data remaining in the packet.
		        */
		        if( len < CPF_TAG_SIZE )
		        {
		            status = ENCAP_E_BADDATA;
		            break;
		        }
		        UC_CopyMem( (UINT8 *)&tag, (UINT8 *)data, CPF_TAG_SIZE );
		        UC_iTOiLeSET( tag.iTag_type );
		        UC_iTOiLeSET( tag.iTag_length );

		        tag_len = tag.iTag_length;
		        /*
		        ** Adjust the data length and data pointer to account for the tag header.
		        */
		        len -= CPF_TAG_SIZE;
		        data = ( char * ) ( ( INT32 ) data + CPF_TAG_SIZE );
		        /*
		        ** Does the tag length specify more data than the packet contains?
		        */
		        if ( tag_len > len )
		        {
		            status = ENCAP_E_BADDATA;
		            break;
		        }
		        /*
		        ** Switch out on the TAG types
		        */
		        switch( tag.iTag_type )
		        {
		            case CPF_TAG_ADR_NULL:
		            case CPF_TAG_ADR_LOCAL:
		            case CPF_TAG_ADR_OFFLINK:
		            case CPF_TAG_ADR_CONNECTED:
		                /*
		                ** The packet can have only one address tag.
		                ** The length of the tag can not exceed the storage reserved for it in the PKTBUF.
		                */
		                if( ( psPktBuf->sEncap.lValid & PKTBUF_ENCAPV_ADR ) || ( tag_len > sizeof( psPktBuf->sEncap.sAdr_tag.data ) ) )
		                {
		                    status = ENCAP_E_BADDATA;
		                    break;
		                }
		                psPktBuf->sEncap.sAdr_tag.sTag = tag;
		                if( tag_len )
		                {
		                    UC_CopyMem( (UINT8 *)&psPktBuf->sEncap.sAdr_tag.data.g, (UINT8 *)data, tag_len );
		                    data = ( char * ) ( ( INT32 ) data + tag_len );
		                    len -= tag_len;
		                }
		                psPktBuf->sEncap.lValid |= PKTBUF_ENCAPV_ADR;
		                break;

		            case CPF_TAG_PKT_PCCC:
		            case CPF_TAG_PKT_UCMM:
		            case CPF_TAG_PKT_CONNECTED:
		                /*
		                ** The packet can have only one packet data tag. This tag is allowed to consume the rest of the data in the packet.
		                */
		                if( psPktBuf->sEncap.lValid & PKTBUF_ENCAPV_PKT )
		                {
		                    status = ENCAP_E_BADDATA;
		                    break;
		                }
		                psPktBuf->sEncap.sPkt_tag.sTag = tag;

		                psPktBuf->lLength = tag_len;
		                psPktBuf->pData = data;
		                psPktBuf->sEncap.lValid |= PKTBUF_ENCAPV_PKT;

		                len -= tag_len;
		                data = ( char * ) ( ( INT32 ) data + tag_len );
		                break;

		            case CPF_TAG_SOCKADDR_OT:
		                /*
		                ** The packet can have only one O->T socket address, it must be of size ENCAP_SOCKADDR_SIZE,
		                ** and the address and data tags must have been parsed.
		                */
		                if( ( ot ) || ( tag_len != ENCAP_SOCKADDR_SIZE ) ||
		                    ( (psPktBuf->sEncap.lValid & ( PKTBUF_ENCAPV_ADR | PKTBUF_ENCAPV_PKT )) != ( PKTBUF_ENCAPV_ADR | PKTBUF_ENCAPV_PKT ) ) )
		                {
		                    status = ENCAP_E_BADDATA;
		                    break;
		                }
		                /*
		                ** The first occurence of either the OT or TO address tags will set the packet addendum fields in the PKTBUF.
		                */
		                if ( !( psPktBuf->sEncap.lValid & PKTBUF_ENCAPV_ADD ) )
		                {
		                    psPktBuf->pAdd = ( char * ) ( ( INT32 ) data - CPF_TAG_SIZE );
		                    psPktBuf->lAdd_len = len + CPF_TAG_SIZE;
		                    psPktBuf->sEncap.lValid |= PKTBUF_ENCAPV_ADD;
		                }
		                len -= ENCAP_SOCKADDR_SIZE;
		                data = (char *)( ( INT32 ) data + ENCAP_SOCKADDR_SIZE );
		                ot++;
		                break;

		            case CPF_TAG_SOCKADDR_TO:
		                /*
		                ** The packet can have only one T->O socket address,
		                ** it must be of size ENCAP_SOCKADDR_SIZE, and the address and data tags must have been parsed.
		                */
		                if( ( to ) || ( tag_len != ENCAP_SOCKADDR_SIZE ) ||
		                    ( ( psPktBuf->sEncap.lValid & ( PKTBUF_ENCAPV_ADR | PKTBUF_ENCAPV_PKT ) ) != ( PKTBUF_ENCAPV_ADR | PKTBUF_ENCAPV_PKT ) ) )
		                {
		                    status = ENCAP_E_BADDATA;
		                    break;
		                }
		                /*
		                ** The first occurence of either the OT or TO address tags will set the packet addendum fields in the PKTBUF.
		                */
		                if( !( psPktBuf->sEncap.lValid & PKTBUF_ENCAPV_ADD ) )
		                {
		                    psPktBuf->pAdd = ( char * ) ( ( INT32 ) data - CPF_TAG_SIZE );
		                    psPktBuf->lAdd_len = len + CPF_TAG_SIZE;
		                    psPktBuf->sEncap.lValid |= PKTBUF_ENCAPV_ADD;
		                }
		                len -= ENCAP_SOCKADDR_SIZE;
		                data = (char *)( ( INT32 ) data + ENCAP_SOCKADDR_SIZE );
		                to++;
		                break;

		            default:
		                /*
		                ** Return an error on anything we don't know about
		                */
		                status = ENCAP_E_BADDATA;
		                break;
		        }
		    }
		    /*
		    ** Continue only if no other errors were detected
		    */
		    if( status == ENCAP_E_SUCCESS )
		    {
		        /*
		        ** One last check for extra data after processing all the packet tags.
		        */
		        if( len )
		        {
		            status = ENCAP_E_BADDATA;
		            break;
		        }
		        /*
		        ** Dispatch the message to the correct driver.  The driver
		        ** determines if the command can be supported and if the tags are
		        ** appropriate for the type of network it supports. If the driver
		        ** accepts the packet it returns ENCAP_E_SUCCESS.
		        **
		        ** Choose the target driver for the interface based on the data
		        ** type of the packet if the handle indicates 'direct' execution.
		        */
		        if( ( psPktBuf->sEncap.sDt_hdr.lDt_target == ENCAP_INTERFACE_HANDLE_DIRECT ) &&
		            ( ( CPF_TAG_PKT_CONNECTED == psPktBuf->sEncap.sPkt_tag.sTag.iTag_type ) ||
		              ( CPF_TAG_PKT_UCMM == psPktBuf->sEncap.sPkt_tag.sTag.iTag_type ) ) )
		        {
		            status = en_cd_EncapSessionInput( psPktBuf, psEce );
		        }
		        else
		        {
//=============================================================================
//[NSV3 Porting] : changes for RR data error replacing 0x6A with 0x3
//=============================================================================

#if 0
		            status = ENCAP_E_BAD_TARGET_ID;			// OS9000 code
#else
		            status = ENCAP_E_BADDATA;
#endif
		
		        }
		    }
		}
	} while ( 0 );
	/*
	** Error in packet.  The PKTBUF can be used to generate and send a reply.
	*/
	if ( status != ENCAP_E_SUCCESS )
	{
		if( psPktBuf->sEncap.sHdr.iEncaph_command != ENCAP_CMD_SEND_UNITDATA )
		{
		    en_cd_EncapErrorReply( psEce, psPktBuf, status, NULL, 0 );
		}
		else
		{
		    en_cd_PktbufFree( psPktBuf );
		}
	}
}

/*---------------------------------------------------------------------------
** en_cd_ProcessEncapMsg()
**---------------------------------------------------------------------------
*/
void    en_cd_ProcessEncapMsg( ECE *psEce, PKTBUF *psPktBuf, BOOL8 fTcp )
{
	ENCAPH  *psEncapHdr;

	psEncapHdr = (ENCAPH *)( &psPktBuf->sEncap.sHdr );
	/*
	** For NOOP command the PKTBUF is always discarded.
	*/
	if( psEncapHdr->iEncaph_command == ENCAP_CMD_NOOP )
	{
		en_cd_PktbufFree( psPktBuf );
		CHECKPOINT;
	}
	/*
	** For all other commands, check to see if the capacity of the PKTBUF data
	** area was exceeded.  Return error to sender if the length was exceeded.
	** Otherwise just process the command.
	*/
	else
	{
		if( ( fTcp ) && ( psPktBuf->sEncap.lValid == PKTBUF_ENCAPV_FLUSH ) )
		{
		    en_cd_EncapErrorReply( psEce, psPktBuf, ENCAP_E_BADDATA, NULL, 0 );
		}
		else
		{
		    switch( psEncapHdr->iEncaph_command )
		    {
		        /*
		        ** List Identity Services Command
		        */
		        case ENCAP_CMD_LISTIDENTITY:
		            en_cd_ListIdentityReceived( psEce, psPktBuf );
		            break;
		        /*
		        ** List Services command
		        */
		        case ENCAP_CMD_LISTSERVICES:
		            en_cd_ListServicesReceived( psEce, psPktBuf );
		            break;
		        /*
		        ** List Interfaces command
		        */
		        case ENCAP_CMD_LISTINTERFACES:
		            en_cd_ListInterfacesReceived( psEce, psPktBuf );
		            break;
		        /*
		        ** List Targets command
		        */
		        case ENCAP_CMD_LISTTARGETS:
		            en_cd_ListTargetsReceived( psEce, psPktBuf );
		            break;
		        /*
		        ** Register Session command.
		        */
		        case ENCAP_CMD_REGISTERSESSION:
		            en_cd_RegisterReceived( psEce, psPktBuf );
		            break;
		        /*
		        ** UnRegister Session command.
		        */
		        case ENCAP_CMD_UNREGISTERSESSION:
		            en_cd_UnRegisterReceived( psEce, psPktBuf );
		            break;
		        /*
		        ** Indicate Status command received
		        */
		        case ENCAP_CMD_INDICATESTATUS:
//===========================================================
//NSV3 Porting : changes for  0x0072 reserved command test
//===========================================================
#if 0
		        	//en_cd_PktbufFree( psPktBuf );
#else
		        	en_cd_EncapErrorReply( psEce, psPktBuf, ENCAP_E_UNHANDLED_CMD, NULL, 0 ); // error reply added of (0x0001) error code
#endif
		        	break;
		        /*
		        ** Data Transfer commands supported
		        */
		        case ENCAP_CMD_SEND_RRDATA:
		        case ENCAP_CMD_SEND_UNITDATA:
		            en_cd_DataTransferReceived( psEce, psPktBuf );
		            break;
		        /*
		        ** Command not handled.  Return with error.
		        */
		        default:
		            en_cd_EncapErrorReply( psEce, psPktBuf, ENCAP_E_UNHANDLED_CMD, NULL, 0 );
		    }
		}
	}
}

/*---------------------------------------------------------------------------
** en_cd_FormatIOV( )
**---------------------------------------------------------------------------
*/
void    en_cd_FormatIOV( PKTBUF *psPktbuf, SOCK_WDESC *psWriteDesc )
{
	UINT32          lTotal;
	struct iovec    *iov = &psWriteDesc->asW_iovec[0];
	UINT32          lCount = 0;
	ENCAPH          *psEncapHdr = ( ENCAPH * )( &psPktbuf->sEncap.sHdr );

	psEncapHdr->iEncaph_length = 0;
	lTotal = 0;
	/*
	** Set up write descriptor to write out the message
	*/
	UC_SetMem( (UINT8 *)psWriteDesc, 0, sizeof( *psWriteDesc ) );
	psWriteDesc->psW_iov = iov;
	/*
	** Create vector entry to write out the header.
	*/
	iov->iov_base = (char *)&psPktbuf->sEncap.sHdr;
	iov->iov_len = ENCAP_HDR_SIZE;
	iov++;
	lCount++;
	/*
	** If the packet has data transfer parameters present, convert the
	** tag and create a vector for the tag.
	*/
	if( psPktbuf->sEncap.lValid & PKTBUF_ENCAPV_DT )
	{
		iov->iov_base = (char *)&psPktbuf->sEncap.sDt_hdr;
		iov->iov_len = ENCAP_DT_HDR_SIZE;
		UC_iTOiLeSET( psPktbuf->sEncap.sDt_hdr.iDt_timeout );
		psEncapHdr->iEncaph_length += ENCAP_DT_HDR_SIZE;
		iov++;
		lCount++;
	}
	/*
	** If an object lCount is present, convert the lCount and create a
	** vector for the field.
	*/
	if( psPktbuf->sEncap.lValid & PKTBUF_ENCAPV_OBJ )
	{
		iov->iov_base = (char *)&psPktbuf->sEncap.sObj_list;
		iov->iov_len = ENCAP_OBJ_LIST_SIZE;
		UC_iTOiLeSET( psPktbuf->sEncap.sObj_list.iO_count );
		psEncapHdr->iEncaph_length += ENCAP_OBJ_LIST_SIZE;
		iov++;
		lCount++;
	}
	/*
	** If an address tag is present, convert the tag and create a vector
	** for the tag.
	*/
	if( psPktbuf->sEncap.lValid & PKTBUF_ENCAPV_ADR )
	{
		iov->iov_base = (char *)&psPktbuf->sEncap.sAdr_tag;
		iov->iov_len = psPktbuf->sEncap.sAdr_tag.sTag.iTag_length + CPF_TAG_SIZE;
		psEncapHdr->iEncaph_length += psPktbuf->sEncap.sAdr_tag.sTag.iTag_length + CPF_TAG_SIZE;
		UC_iTOiLeSET( psPktbuf->sEncap.sAdr_tag.sTag.iTag_type );
		UC_iTOiLeSET( psPktbuf->sEncap.sAdr_tag.sTag.iTag_length );
		iov++;
		lCount++;
	}
	/*
	** If a packet tag is present, convert the tag and create a vector
	** for the tag.  Note that the PKTBUF length accounts for the actual
	** data described by the packet tag.
	*/
	if( psPktbuf->sEncap.lValid & PKTBUF_ENCAPV_PKT )
	{
		iov->iov_base = (char *)&psPktbuf->sEncap.sPkt_tag;
		iov->iov_len = CPF_TAG_SIZE;
		psEncapHdr->iEncaph_length += CPF_TAG_SIZE;
		/*
		** The tag is specified in the data portion and will
		** be added to the header there
		*/
		UC_iTOiLeSET( psPktbuf->sEncap.sPkt_tag.sTag.iTag_type );
		UC_iTOiLeSET( psPktbuf->sEncap.sPkt_tag.sTag.iTag_length );
		iov++;
		lCount++;
	}
	/*
	** Create a vector for the data portion of the packet.  Note that the
	** ENCAP header length specifies the lTotal lSize of the message.
	*/
	iov->iov_base = (char *)psPktbuf->pData;
	iov->iov_len = psPktbuf->lLength;
	psEncapHdr->iEncaph_length += psPktbuf->lLength;
	iov++;
	lCount++;
	/*
	** Adjust the last vector to account for any additional data in the
	** packet. The additional tags follow the packet data so only the
	** length needs to be adjusted.
	*/
	if( psPktbuf->sEncap.lValid & PKTBUF_ENCAPV_ADD )
	{
		iov->iov_base = (char *)psPktbuf->pAdd;
		iov->iov_len = psPktbuf->lAdd_len;
		psEncapHdr->iEncaph_length += psPktbuf->lAdd_len;
		iov++;
		lCount++;
	}
	/*
	** Convert fields in the fixed lSize header
	*/
	lTotal = psEncapHdr->iEncaph_length;
	UC_iTOiLeSET( psEncapHdr->iEncaph_command );
	UC_iTOiLeSET( psEncapHdr->iEncaph_length );
	UC_lTOlLeSET( psEncapHdr->lEncaph_status );
	UC_lTOlLeSET( psEncapHdr->lEncaph_opt );

	psWriteDesc->lW_length = lTotal + ENCAP_HDR_SIZE;
	psWriteDesc->lW_iovlen = lCount;
}

/*---------------------------------------------------------------------------
** en_cd_TCPSend
**---------------------------------------------------------------------------
*/
BOOL8   en_cd_TCPSend( INT32 lSockfd, SOCK_WDESC *psWriteDesc, INT32 *nErr, en_EncapTaskInfoType *pTaskRec )
{
	struct msghdr   sWriteMsg;
	INT32           nBytes;
	INT32           lWriteBytes;
	struct iovec    *iov;
	INT32           lVBytes;

	UC_SetMem( (UINT8 *)&sWriteMsg, 0, sizeof( sWriteMsg ) );
	sWriteMsg.msg_iov       = psWriteDesc->psW_iov;
	sWriteMsg.msg_iovlen    = psWriteDesc->lW_iovlen;

	if( ( nBytes = EN_SOC_sendmsg( lSockfd, &sWriteMsg, &SendFrameBuffer[ pTaskRec->iIndex ][ 0 ] ) ) < 0 )
	{
		/* *nErr = TCPGetSockError(); */
		*nErr = errno;
		return( FALSE );
	}
	else
	{
		/*
		** Update write length and check for partial write.  Update
		** write descriptor to reflect the  data that was just
		** written.   The vector pointer and length are untouched if
		** the entire write completed.
		*/
		psWriteDesc->lW_length -= (UINT32)nBytes;

		if( ( psWriteDesc->lW_length ) && ( (UINT32)nBytes ) )
		{
		    lWriteBytes = (UINT32)nBytes;
		    iov = psWriteDesc->psW_iov;

		    while( lWriteBytes )
		    {
		        lVBytes = UC_Min( lWriteBytes, iov->iov_len );
		        if( lVBytes )
		        {
		            iov->iov_base = (void *) ((INT8 *)iov->iov_base + lVBytes);
		            iov->iov_len -= lVBytes;
		        }
		        if( iov->iov_len == 0 )
		        {
		            psWriteDesc->lW_iovlen--;
		            iov++;
		        }
		        lWriteBytes -= lVBytes;
		    }
		    psWriteDesc->psW_iov = iov;
		}
		return( TRUE );
	}
}

/*---------------------------------------------------------------------------
** en_cd_UDPSend( )
**---------------------------------------------------------------------------
*/
void    en_cd_UDPSend( INT32 lSockfd, SOCK_WDESC *psWriteDesc, struct sockaddr_in *to )
{
	struct msghdr   sWriteMsg;

	UC_SetMem( (UINT8 *)&sWriteMsg, 0, sizeof( sWriteMsg ) );
	sWriteMsg.msg_iov       = psWriteDesc->psW_iov;
	sWriteMsg.msg_iovlen    = psWriteDesc->lW_iovlen;

	if( to )
	{
		sWriteMsg.msg_name = (caddr_t)to;
	}
	EN_SOC_sendmsg( lSockfd, &sWriteMsg, &SendUDPFrameBuffer[ 0 ] );
}

/*---------------------------------------------------------------------------
** en_cd_GetSocketAddresses( )
**---------------------------------------------------------------------------
*/
void    en_cd_GetSocketAddresses( PKTBUF *psPktbuf, ECM_SOCK_ADDR *sa )
{
	CPF_TAG             tag;
	struct sockaddr_in  *sp;
	ENCAP_SOCKADDR      *st;
	char                *data;
	int                 len;

	/*
	** Initialize to default, no socket tags present
	*/
	UC_SetMem( (UINT8 *)&sa->sReceive, 0, sizeof( sa->sReceive ) );
	sa->sReceive.sin_family = AF_INET;

	UC_SetMem( (UINT8 *)&sa->sTransmit, 0, sizeof( sa->sTransmit ) );
	sa->sTransmit.sin_family = AF_INET;

	if( psPktbuf->sEncap.lValid & PKTBUF_ENCAPV_ADD )
	{
		data    = psPktbuf->pAdd;
		len     = psPktbuf->lAdd_len;
		/*
		** Clear flag after extracting the tags
		*/
		psPktbuf->sEncap.lValid &= ( ~PKTBUF_ENCAPV_ADD );

		while( len > 0 )
		{
		    /*
		    ** Copy the tag into a scratch area and convert the fields to host byte order.
		    */
		    UC_CopyMem( (UINT8 *)&tag, (UINT8 *)data, CPF_TAG_SIZE );
		    UC_iTOiLeSET( tag.iTag_type );
		    UC_iTOiLeSET( tag.iTag_length );
		    /*
		    ** Adjust the data length and data pointer to account for the tag header.  Point at the socket data.
		    */
		    len -= CPF_TAG_SIZE;
		    data = (char *)( (unsigned long)data + CPF_TAG_SIZE );
		    st = (ENCAP_SOCKADDR *)data;
		    switch( tag.iTag_type )
		    {
		        case CPF_TAG_SOCKADDR_OT:
		            sp = &sa->sReceive;
		            break;

		        case CPF_TAG_SOCKADDR_TO:
		            sp = &sa->sTransmit;
		            break;

		        default:
		            len -= tag.iTag_length;
		            data = (char *)( ( unsigned long )data + tag.iTag_length );
		            continue;
		    }
		    /*
		    ** Copy the address and port in the packet to its correct parameter and advance the pointers.
		    */
		    sp->sin_addr.s_addr = UC_bTOlLong( (UINT8 *)&st->lSin_addr );
		    sp->sin_port        = st->iSin_port;

		    len -= ENCAP_SOCKADDR_SIZE;
		    data = (char *)( ( unsigned long )data + ENCAP_SOCKADDR_SIZE );
		}
	}
}

/*---------------------------------------------------------------------------
** en_cd_ParseClass1Packet( )
**---------------------------------------------------------------------------
*/
#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REAL_UDP
void    en_cd_ParseClass1Packet( PKTBUF *psPktbuf )
{
    UINT32                  lCid;
    CPFHDR                  *msg;
    UINT16                  iTransport;
    CD_TransportRecordType  *pTr;
    ECE                     *psTagEce;
    UINT32                  lSeqCount;
    UINT16                  iLeRxC1SeqCount;
    UINT16                  iLeRxC1DataSize;

    msg = (CPFHDR *)psPktbuf->pData;
    if( ( msg->iAs_type == CPF_TAG_ADR_SEQUENCED ) && ( msg->iAs_length == 8 ) )
    {
        lCid = UC_bTOlSwap( (UINT8 *)&msg->aiAs_cid[ 0 ] );
        /*
        ** The transport ID might have been assigned by the other node.  It does not necessarily match our convention.
        ** Therefore, we need to loop through all our transport records to find the correct transport
        */
        for( iTransport = CD_FIRST_C1C_TRANSPORT ; iTransport <= CD_LAST_C1C_TRANSPORT ; iTransport++ )
        {
            if( ( pTr = CD_LookupTransportRecord( iTransport ) ) == NULL )
            {
                continue;
            }
            if( pTr->iPortId != CD_ETHERNET_PORT )
            {
                continue;
            }
            /*
            ** Sanity check 2, Make sure transport ID's match
            */
            if( pTr->Tag.DWORD.lRx != lCid )
            {
                continue;
            }
            if( ( psTagEce = en_LookupGenTagEce( pTr->lCdLayerId ) ) == NULL )
            {
                continue;
            }
            /*
            ** Sanity check 3, Is this being sent by the same IP as opened the connection in the first place ?
            ** Note that this checks Class 1 point to point as well as multicast connections.
            */
            if( psTagEce->sAddr.sin_addr.s_addr != psPktbuf->sEce.sAddr.sin_addr.s_addr )
            {
                continue;
            }
            /*
            ** If we got to here after all the above checks, we have the correct transport.
            */
            break;
        }
        /*
        ** We did not find a match.
        */
        if( iTransport > CD_LAST_C1C_TRANSPORT )
        {
            return;
        }
        if( msg->iDs_type != UC_iTOiLe( CPF_TAG_PKT_CONNECTED ) )
        {
            return;
        }
        /*
        ** Check the Common Packet Encapsulation sequence count.  This count is incremented each time a message is sent out
        */
        lSeqCount = UC_bTOlSwap( (UINT8 *)&msg->aiAs_seq[ 0 ] );
        if( ( (INT32)( lSeqCount - pTr->lRxEncapSeqCount ) > 0 ) || ( !pTr->fEncapFirstMsgRec ) )
        {
            pTr->fEncapFirstMsgRec  = TRUE;
            pTr->lRxEncapSeqCount   = lSeqCount;
            /*
            ** Call the appropriate Rx copy function to copy the I/O data
            */
            if( pTr->pRxCopyFunction != NULL )
            {
                /* Check the connection data size */
                if( ( iLeRxC1DataSize = *(UINT16 *)( (UINT8 *)psPktbuf->pData + sizeof( CPFHDR ) - 2 ) ) == pTr->iLeRxC1DataSize )
                {
                    if( pTr->bClass == CM_TCT_CLASS_1 )
                    {
                        /* Check the sequence count */
                        if( ( ( iLeRxC1SeqCount = *(UINT16 *)( (UINT8 *)psPktbuf->pData + sizeof( CPFHDR ) ) ) != pTr->iLeRxC1SeqCount )
                            || ( !pTr->fC1FirstMsgRec ) )
                        {
                            ( pTr->pRxCopyFunction )( pTr->xRxAppSpecific, pTr->iRxUniCode, (UINT8 *)((UINT8 *)psPktbuf->pData + sizeof( CPFHDR ) + 2 ) );
                        }
                        pTr->iLeRxC1SeqCount    = iLeRxC1SeqCount;
                    }
                    else
                    {
                        ( pTr->pRxCopyFunction )( pTr->xRxAppSpecific, pTr->iRxUniCode, (UINT8 *)((UINT8 *)psPktbuf->pData + sizeof( CPFHDR ) + 2 ) );
                    }
                    pTr->fC1FirstMsgRec     = TRUE;

                    if( pTr->xRxTimer != NULL )
                    {
                        /* Retrigger the connection heart beat timer */
                        GS_RetriggerTimer( pTr->xRxTimer );
                    }
                }
                else
                {
                    if( ( pTr->bRxHeaderFormat == CM_RI_ZERO_LENGTH ) && ( iLeRxC1DataSize == 0 ) )
                    {
                        if( pTr->xRxTimer != NULL )
                        {
                            /* Retrigger the connection heart beat timer */
                            GS_RetriggerTimer( pTr->xRxTimer );
                        }
                    }
                }
            }
            else
            {
                /* Heartbeat */
                if( pTr->xRxTimer != NULL )
                {
                    /* Retrigger the connection heart beat timer */
                    GS_RetriggerTimer( pTr->xRxTimer );
                }
            }
        }
    }
}
#endif
#endif

/*---------------------------------------------------------------------------
** en_cd_ParseLpacket()
**---------------------------------------------------------------------------
*/
UINT32  en_cd_ParseLpacket( PKTBUF *psPktbuf, ECE *ece )
{
    UINT16                  iSizeInBytes;
    CB_ComBufType           *pCb;
    CD_PacketTrrblType      *pPacket;
    UM_UcmmHeaderType       *pUcmmHeader;
    CD_TransportRecordType  *pTr;
    UINT8                   *pb;
    UINT32                  lCid;
    ECE                     *psTagEce;

    iSizeInBytes = psPktbuf->lLength;
    if( psPktbuf->sEncap.sPkt_tag.sTag.iTag_type == CPF_TAG_PKT_UCMM )
    {
        if( GS_GetMsgQueueCount( UM_xQid ) > UM_UCMM_MAX_TRANS_RECS )
        {
            CD_AbortCountUp( &CD_p[ CD_ETHERNET_PORT ].lCipAbortRx );
            return( ENCAP_E_OUTOFMEM );
        }
        if( iSizeInBytes >= sizeof( CI_LeBadReplyHeaderType ) )
        {
            if( ( pCb = CB_NewComBuf( iSizeInBytes + sizeof( UM_UcmmHeaderType ) ) ) == NULL )
            {
                return( ENCAP_E_OUTOFMEM );
            }
        }
        else
        {
            if( ( pCb = CB_NewComBuf( sizeof( CI_LeBadReplyHeaderType ) + sizeof( UM_UcmmHeaderType ) ) ) == NULL )
            {
                return( ENCAP_E_OUTOFMEM );
            }
        }
        CB_PrependComBuf( pCb, psPktbuf->pData, iSizeInBytes );
        if( ( pPacket = GS_NewTrrbl( CD_PacketTrrblType ) ) == NULL )
        {
            CB_DeleteComBuf( pCb );
            return( ENCAP_E_OUTOFMEM );
        }
        pPacket->pComBuf             = pCb;
        pPacket->iPort               = CD_ETHERNET_PORT;
        pPacket->lMacId              = (UINT32)ece->sAddr.sin_addr.s_addr;
        pPacket->iTransport          = 0;
        pPacket->xReturnQueue        = CD_p[ CD_ETHERNET_PORT ].xTxUnschedLoQid;
        pPacket->fOpenCIPConnection  = FALSE;
        pPacket->fCloseCIPConnection = FALSE;

        if( ece->sEid.u.type == ECE_TYPE_INBOUND )
        {
            /*
            ** Inbound message
            */
            CB_WordAlignComBuf( pCb, TRUE );
            CB_ExpandComBuf( pCb, sizeof( UM_UcmmHeaderType ) );
            pUcmmHeader = (UM_UcmmHeaderType *)CB_GetDataPtrComBuf( pCb );
            pUcmmHeader->bLinkControl   = UM_REQUEST_NO_RETRY;
            pUcmmHeader->bResponseTime  = UM_EncodeResponseTimeout( (GS_MSecType)( (UINT32)psPktbuf->sEncap.sDt_hdr.iDt_timeout * 1000L ) );
            /*
            ** if there is socket information in the pktbuf addendum, save it in the ECE section for use by the CD layer.
            */
            en_cd_GetSocketAddresses( psPktbuf, &psPktbuf->sEce.sSa );
#ifdef EN_USE_CLASS_1
            pPacket->iOTPort = psPktbuf->sEce.sSa.sReceive.sin_port;
            pPacket->lOTAddr = psPktbuf->sEce.sSa.sReceive.sin_addr.s_addr;
            pPacket->iTOPort = psPktbuf->sEce.sSa.sTransmit.sin_port;
            pPacket->lTOAddr = psPktbuf->sEce.sSa.sTransmit.sin_addr.s_addr;
#endif
            /*
            ** Save the original message, which also has ece context which we will use for the reply
            */
            pPacket->xCdHandle      = psPktbuf;
            pPacket->pInboundEce    = (void *)ece;
            pPacket->iEceUniCount   = ece->iUniCount;
        }
        else
        {
            /*
            ** Since this is an outbound connection, verify that all messages
            ** received have our IP address in the 0th context position.
            ** This indicates it is a reply to a message we originated
            */
            if( psPktbuf->sEncap.sHdr.alEncaph_context[ 0 ] != list_target_data.sS.s_sock.lSin_addr )
            {
                return( ENCAP_E_BAD_TARGET_ID );
            }
            /*
            ** if there is socket information in the pktbuf addendum, save it in the ECE section for use by the CD layer.
            */
            en_cd_GetSocketAddresses( psPktbuf, &psPktbuf->sEce.sSa );
#ifdef EN_USE_CLASS_1
            pPacket->iOTPort = psPktbuf->sEce.sSa.sReceive.sin_port;
            pPacket->lOTAddr = psPktbuf->sEce.sSa.sReceive.sin_addr.s_addr;
            pPacket->iTOPort = psPktbuf->sEce.sSa.sTransmit.sin_port;
            pPacket->lTOAddr = psPktbuf->sEce.sSa.sTransmit.sin_addr.s_addr;
#endif
            CB_WordAlignComBuf( pCb, TRUE );
            CB_ExpandComBuf( pCb, sizeof( UM_UcmmHeaderType ) );
            pUcmmHeader = (UM_UcmmHeaderType *)CB_GetDataPtrComBuf( pCb );
            pUcmmHeader->bLinkControl   = UM_RESPONSE_NO_ACK;
            pUcmmHeader->iTransID       = ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ];
            /*
            ** Free the packetbuffer, we will not need it any longer
            ** set bRequest = 0 to indicate outbound, we originated this message
            ** that this is a reply to.  If this is the reply to a forward
            ** open we originated, we will need to store the SID with the other
            ** connection information. Unfortunately this is going to
            ** require more of the cd layer transports to know how to handle this.
            */
            en_cd_PktbufFree( psPktbuf );
            pPacket->xCdHandle      = ece;
            pPacket->pInboundEce    = NULL;
        }
        /*
        ** UCMM packet. Tribble plus combuf.
        ** Send to the UCMM object.
        */
        pPacket->eRequest   = TREQ_RX_FIXED_TAG_PACKET;
        pPacket->fFixed     = TRUE;
        GS_PutMsgQueue( UM_xQid, pPacket );
    }
    else if( psPktbuf->sEncap.sAdr_tag.sTag.iTag_type == CPF_TAG_ADR_CONNECTED )
    {
        lCid = UC_lTOlLe( psPktbuf->sEncap.sAdr_tag.data.sC.lCid );
        if( ( pTr = CD_LookupTransportRecord( lCid ) ) == NULL )
        {
            return( ENCAP_E_BAD_TARGET_ID );
        }
        if( pTr->iPortId != CD_ETHERNET_PORT )
        {
            return( ENCAP_E_BAD_TARGET_ID );
        }
        if( pTr->bClass != CM_TCT_CLASS_3 )
        {
            return( ENCAP_E_UNHANDLED_CMD );
        }
        if( ( psTagEce = en_LookupGenTagEce( pTr->lCdLayerId ) ) == NULL )
        {
            return( ENCAP_E_BAD_TARGET_ID );
        }
        if( psTagEce->lSid != ece->lSid )
        {
            return( ENCAP_E_BAD_TARGET_ID );
        }
        if( iSizeInBytes >= sizeof( CI_LeBadReplyHeaderType ) )
        {
            pCb = CB_NewComBuf( iSizeInBytes );
            if( pCb == NULL )
            {
                return( ENCAP_E_OUTOFMEM );
            }
        }
        else
        {
            pCb = CB_NewComBuf( sizeof( CI_LeBadReplyHeaderType ) );
            if( pCb == NULL )
            {
                return( ENCAP_E_OUTOFMEM );
            }
        }
        CB_ExpandComBuf( pCb, iSizeInBytes );
        CB_WordAlignComBuf( pCb, FALSE );
        pb = CB_GetDataPtrComBuf( pCb );
        UC_CopyMem( pb, psPktbuf->pData, iSizeInBytes );
        pPacket = GS_NewTrrbl( CD_PacketTrrblType );
        pPacket->pComBuf             = pCb;
        pPacket->iPort               = CD_ETHERNET_PORT;
        pPacket->lMacId              = (UINT32)ece->sAddr.sin_addr.s_addr;
        pPacket->iTransport          = pTr->iTransportId;
        pPacket->xReturnQueue        = CD_p[ CD_ETHERNET_PORT ].xTxUnschedLoQid;
        pPacket->pInboundEce         = NULL;
        pPacket->fOpenCIPConnection  = FALSE;
        pPacket->fCloseCIPConnection = FALSE;
        en_cd_PktbufFree( psPktbuf );
        CD_RouteClass3Packet( pPacket, pTr );
    }
	return( ENCAP_E_SUCCESS );
}

/*---------------------------------------------------------------------------
** en_cd_EncapSessionInput( )
**---------------------------------------------------------------------------
*/
INT32   en_cd_EncapSessionInput( PKTBUF *psPktBuf, ECE *psEce )
{
	INT32   status;

	status = ENCAP_E_SUCCESS;
	do
	{
		/*
		** First check the message size
		*/
		if( psPktBuf->sEncap.sPkt_tag.sTag.iTag_length > CIP_MAX_PACKET )
		{
		    status = ENCAP_E_BAD_LENGTH;
		    break;
		}
		switch( psPktBuf->sEncap.sHdr.iEncaph_command )
		{
		    /*
		    ** First determine the type of ENCAP command being used to transport the packet.
		    */
		    case ENCAP_CMD_SEND_RRDATA:
		        /*
		        ** Determine the type of CIP message and call the correct handler function.
		        */
		        if( ( psPktBuf->sEncap.sPkt_tag.sTag.iTag_type == CPF_TAG_PKT_UCMM )&&
		            ( psPktBuf->sEncap.sAdr_tag.sTag.iTag_type == CPF_TAG_ADR_NULL ) )
		        {
		            status = en_cd_ParseLpacket( psPktBuf, psEce );
		        }
		        else
		        {
		            status = ENCAP_E_BADDATA;
		        }
		        break;

		    case ENCAP_CMD_SEND_UNITDATA:
		        /*
		        ** The UNITDATA command has no additional tags after the address and data tags.
		        */
		        if( ( ( psPktBuf->sEncap.lValid & PKTBUF_ENCAPV_ADD ) == 0 )&&
		              ( psPktBuf->sEncap.sPkt_tag.sTag.iTag_type == CPF_TAG_PKT_CONNECTED )&&
		              ( psPktBuf->sEncap.sAdr_tag.sTag.iTag_type == CPF_TAG_ADR_CONNECTED ) )
		        {
		            status = en_cd_ParseLpacket( psPktBuf, psEce );
		        }
		        else
		        {
		            status = ENCAP_E_BADDATA;
		        }
		        break;

		    default:
		        status = ENCAP_E_UNHANDLED_CMD;
		        break;
		}
	} while ( 0 );
	return( status );
}

/*---------------------------------------------------------------------------
** en_AllocateEce
**---------------------------------------------------------------------------
*/
ECE     *en_AllocateEce( BOOL8 fIn, UINT32 *plTotalConnects )
{
	en_EncapTaskInfoType    *pTaskRec;
	ECE                     *psEce;
	UINT32                  fCritSts;


	fCritSts = GS_EnterCritical();
	{
		if( ( pTaskRec = en_AllocateTaskRecs() ) == NULL )
		{
		    GS_ExitCritical( fCritSts );
		    CHECKPOINT;
		    return( NULL );
		}
		if( fIn )
		{
		    if( ( psEce = psFreeIncHost ) == NULL )
		    {
		       /*  CHECKPOINT; */
		        en_DeallocateTaskRecs( pTaskRec );
		        GS_ExitCritical( fCritSts );
		        return( NULL );
		    }
		    psFreeIncHost = psEce->pNext;
		    UC_SetMem( (UINT8 *)psEce, 0, sizeof( ECE ) );
		    LQ_PutDoubleLinkQueue( psActiveIncHost, psEce );
		}
		else
		{
		    if( ( psEce = psFreeOutHost ) == NULL )
		    {
		       /*  CHECKPOINT; */
		        en_DeallocateTaskRecs( pTaskRec );
		        GS_ExitCritical( fCritSts );
		        return( NULL );
		    }
		    psFreeOutHost = psEce->pNext;
		    UC_SetMem( (UINT8 *)psEce, 0, sizeof( ECE ) );
		    LQ_PutDoubleLinkQueue( psActiveOutHost, psEce );
		}
		GS_ClearEventIsr( pTaskRec->xReleaseEid );
		psEce->lUse         = ECE_USE_CONNECT;
		psEce->fConnection  = FALSE;
		psEce->pEceAddress  = (void *)psEce;
		psEce->iUniCount    = iECE_UnitCount++;
		psEce->pTaskRec     = pTaskRec;
		psEce->fIn          = fIn;
		psEce->lSockFd      = 0;
		if( fIn )
		{
		    psEce->lUseCount = 0;   /* Number of CIP Connections */
		    lEnInConnectCount++;
		}
		else
		{
		    psEce->lUseCount = 1;   /* UCMM : always 1、Class0/1/3 : Number of CIP Connections */
		    lEnOutConnectCount++;
		}
		*plTotalConnects = ++lTotal_lECE_connects;
	}
	GS_ExitCritical( fCritSts );
	return( psEce );
}

/*---------------------------------------------------------------------------
** en_DeallocateEce
**---------------------------------------------------------------------------
*/
void    en_DeallocateEce( ECE *psEce )
{
	UINT32  fCritSts;
	fCritSts = GS_EnterCritical();
	{
		en_DeallocateTaskRecs( psEce->pTaskRec );
		psEce->lUse = ECE_USE_FREE;
		if( psEce->fIn )
		{
		    LQ_RemoveDoubleLinkQueue( psEce );
		    psEce->pNext = psFreeIncHost;
		    psFreeIncHost = psEce;
		    lEnInConnectCount--;
		}
		else
		{
		    LQ_RemoveDoubleLinkQueue( psEce );
		    psEce->pNext = psFreeOutHost;
		    psFreeOutHost = psEce;
		    lEnOutConnectCount--;
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** en_cd_SendEceUseAndUniCheck
**---------------------------------------------------------------------------
*/
BOOL8   en_cd_SendEceUseAndUniCheck( ECE *psEce )
{
	ECE     *psTargetEce;

	psTargetEce = (ECE *)psEce->pEceAddress;
	if( psTargetEce->lUse == ECE_USE_CONNECT )
	{
		if( psTargetEce->iUniCount == psEce->iUniCount )
		{
		    return( TRUE );
		}
	}
	return( FALSE );
}

/*---------------------------------------------------------------------------
** en_cd_SendEncapCommand( )
**---------------------------------------------------------------------------
*/
BOOL8   en_cd_SendEncapCommand( ECE *psEce, PKTBUF *psPktBuf )
{
    EnCdMessageType *pEnCdMessage;
    UINT32          fCritSts;

//=========================================================================================
// [ NSV3 Porting ]  : Delay for Synchronization with Profile Verification test
//=========================================================================================
	usleep(60);						//60 microsecond delay introducced for Synchronization
//=========================================================================================
    fCritSts = GS_EnterCritical();
    {
        if( psEce->lUse != ECE_USE_FREE )
        {
            pEnCdMessage = (EnCdMessageType *)GS_MallocCriti( sizeof( EnCdMessageType ) );
            pEnCdMessage->lMsghead      = 0;
            pEnCdMessage->Command       = SENDINCORPMESSAGE;
            pEnCdMessage->pS.PacketBuf  = psPktBuf;
            if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
            {
                GS_ExitCritical( fCritSts );
                GS_Free( pEnCdMessage );
                return( FALSE );
            }
            else
            {
                GS_ExitCritical( fCritSts );
                return( TRUE );
            }
        }
    }
    GS_ExitCritical( fCritSts );
    return( FALSE );
}

/*---------------------------------------------------------------------------
** en_cd_CloseEce( )
**---------------------------------------------------------------------------
*/
void    en_cd_CloseEce( ECE *psEce, BOOL8 fForceClose )
{
	UINT32  fCritSts;

	fCritSts = GS_EnterCritical();
	{
		en_cd_CloseEceCrit( psEce, fForceClose );
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** en_cd_CloseEceCrit( )
**---------------------------------------------------------------------------
*/
void    en_cd_CloseEceCrit( ECE *psEce, BOOL8 fForceClose )
{
	EnCdMessageType *pEnCdMessage;
	UINT32          lUseCount;

	GS_GetSemaphore( CIP_SID_EN_USE_TCP_COUNT );
	{
		psEce->lUseCount = ( psEce->lUseCount == 0 ) ? 0 : ( psEce->lUseCount - 1 );
		lUseCount = psEce->lUseCount;
	}
	GS_PutSemaphore( CIP_SID_EN_USE_TCP_COUNT );

	if( lUseCount == 0 )
	{
		if( ( psEce->lUse != ECE_USE_FREE ) && ( psEce->lUse != ECE_USE_CLOSING ) )
		{
		    psEce->lUse = ECE_USE_CLOSING;

		    pEnCdMessage = (EnCdMessageType *)GS_MallocCriti( sizeof( EnCdMessageType ) );
		    pEnCdMessage->lMsghead      = 0;
		    pEnCdMessage->Command       = CLOSECONNECTION;
		    pEnCdMessage->pS.PacketBuf  = NULL;
		    if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
		    {
		        GS_FreeCriti( pEnCdMessage );
		    }
		}
	}
}

/*---------------------------------------------------------------------------
** en_cd_UmTxAbort
**---------------------------------------------------------------------------
*/
void    en_cd_UmTxAbort( UINT16 iTransID, UINT16 iExtStatus, BOOL8 fSocketOpen )
{
	UM_TxAbortTrrblType *psTrrbl;

	if( ( psTrrbl = GS_NewTrrbl( UM_TxAbortTrrblType ) ) == NULL )
	{
		return;
	}
	psTrrbl->eRequest    = TREQ_TX_ABORT_PACKET;
	psTrrbl->iPort       = CD_ETHERNET_PORT;
	psTrrbl->iTransID    = iTransID;
	psTrrbl->iExtStatus  = iExtStatus;
	psTrrbl->fSocketOpen = fSocketOpen;
	GS_PutMsgQueue( UM_xQid, psTrrbl );
}

/*---------------------------------------------------------------------------
** en_ReleaseCompulsionOutGoing
**---------------------------------------------------------------------------
*/
BOOL8   en_ReleaseCompulsionOutGoing( void )
{
    ECE     *psEce;
    ECE     *psCloseEce;
    UINT32  lMaxUnUseTime;
    UINT32  fCritSts;

    psCloseEce      = NULL;
    lMaxUnUseTime   = 0;
    fCritSts = GS_EnterCritical();
    {
        psEce = psActiveOutHost;
        while( 1 )
        {
            if( ( psEce = psEce->pNext ) == psActiveOutHost )
            {
                break;
            }
            else
            {
                if( psEce->lUse == ECE_USE_CLOSING )
                {
                    GS_ExitCritical( fCritSts );
                    return( TRUE );
                }
                else if( psEce->lUse == ECE_USE_CONNECT )
                {
                    if( !psEce->fConnection )
                    {
                        if( lMaxUnUseTime <= psEce->lUnUseTime )
                        {
                            lMaxUnUseTime = psEce->lUnUseTime;
                            psCloseEce = psEce;
                        }
                    }
                }
            }
        }
        if( psCloseEce != NULL )
        {
            en_cd_CloseEceCrit( psCloseEce, FALSE );
            GS_ExitCritical( fCritSts );
            return( TRUE );
        }
    }
    GS_ExitCritical( fCritSts );
    return( FALSE );
}

/*---------------------------------------------------------------------------
** en_cd_FindActiveOutEce( )
**---------------------------------------------------------------------------
*/
ECE *en_cd_FindActiveOutEce( struct sockaddr_in *sIP_Server, BOOL8 *fClosing, BOOL8 fConnection )
{
    ECE     *psEce;

    psEce = psActiveOutHost;
    while( 1 )
    {
        if( ( psEce = psEce->pNext ) == psActiveOutHost )
        {
            psEce = NULL;
            break;
        }
        if( ( sIP_Server->sin_addr.s_addr == psEce->sAddr.sin_addr.s_addr ) && ( sIP_Server->sin_port == psEce->sAddr.sin_port ) )
        {
            if( psEce->fConnection == fConnection )
            {
                if( psEce->lUse == ECE_USE_CLOSING )
                {
                    *fClosing = TRUE;
                }
                break;
            }
        }
    }
    return( psEce );
}

#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
/*---------------------------------------------------------------------------
** en_cd_Class1SendCmpFunc( )
**---------------------------------------------------------------------------
*/
void    en_cd_Class1SendCmpFunc( void *pBuf )
{
    CPFHDR  *psMsg;

    psMsg = (CPFHDR *)( (UINT8 *)pBuf + ENET_UDP_HEADER_SIZE );
    psMsg->iAs_type = 0;
}

/*---------------------------------------------------------------------------
** en_cd_Class1RecvFunc( )
**---------------------------------------------------------------------------
*/
void    *en_cd_Class1RecvFunc( void *pBuf )
{
    CPFHDR                  *psMsg;
    UINT32                  lCid;
    UINT16                  iTransport;
    CD_TransportRecordType  *pTr;
    ECE                     *psTagEce;
    UINT32                  lS_addr;
    UINT32                  lSeqCount;
    UINT16                  iLeRxC1SeqCount;
    UINT16                  iSequenceCountSize;
    UINT16                  iLeRxC1DataSize;

    psMsg = (CPFHDR *)( (UINT8 *)pBuf + ENET_UDP_HEADER_SIZE );
    if( ( psMsg->iAs_type != UC_iTOiLe( CPF_TAG_ADR_SEQUENCED ) ) ||
        ( psMsg->iAs_length != UC_iTOiLe( 8 ) ) ||
        ( psMsg->iDs_type != UC_iTOiLe( CPF_TAG_PKT_CONNECTED ) ) )
    {
        return( pBuf );
    }
    lCid    = UC_bTOlSwap( (UINT8 *)&psMsg->aiAs_cid[ 0 ] );
    lS_addr = UC_bTOlLong( (UINT8 *)pBuf + ENET_SADDR_OFFSET_BYTE );
    /*
    ** The transport ID might have been assigned by the other node.  It does not necessarily match our convention.
    ** Therefore, we need to loop through all our transport records to find the correct transport
    */
    for( iTransport = CD_FIRST_C1C_TRANSPORT ; iTransport <= CD_LAST_C1C_TRANSPORT ; iTransport++ )
    {
        if( ( pTr = CD_LookupTransportRecord( iTransport ) ) == NULL )
        {
            continue;
        }
        if( pTr->iPortId != CD_ETHERNET_PORT )
        {
            continue;
        }
        /*
        ** Sanity check 2, Make sure transport ID's match
        */
        if( pTr->Tag.DWORD.lRx != lCid )
        {
            continue;
        }
        if( ( psTagEce = en_LookupGenTagEce( pTr->lCdLayerId ) ) == NULL )
        {
            continue;
        }
        /*
        ** Sanity check 3, Is this being sent by the same IP as opened the connection in the first place ?
        ** Note that this checks Class 1 point to point as well as multicast connections.
        */
        if( psTagEce->sSa.sReceive.sin_addr.s_addr != lS_addr )
        {
            continue;
        }
        /*
        ** If we got to here after all the above checks, we have the correct transport.
        */
        break;
    }
    /*
    ** We did not find a match.
    */
    if( iTransport > CD_LAST_C1C_TRANSPORT )
    {
        return( pBuf );
    }
    /*
    ** Check the Common Packet Encapsulation sequence count.  This count is incremented each time a message is sent out
    */
    lSeqCount = UC_bTOlSwap( (UINT8 *)&psMsg->aiAs_seq[ 0 ] );
    if( ( (INT32)( lSeqCount - pTr->lRxEncapSeqCount ) > 0 ) || ( !pTr->fEncapFirstMsgRec ) )
    {
        pTr->fEncapFirstMsgRec  = TRUE;
        pTr->lRxEncapSeqCount   = lSeqCount;
        /*
        ** Call the appropriate Rx copy function to copy the I/O data
        */
        if( pTr->pRxCopyFunction != NULL )
        {
            /* Check the connection data size */
            if( ( iLeRxC1DataSize = *(UINT16 *)( (UINT8 *)pBuf + EN_C1DATASIZE_OFFSET_BYTE ) ) == pTr->iLeRxC1DataSize )
            {
                /* Sequence count check */
                if( pTr->bClass == CM_TCT_CLASS_1 )
                {
                    if( ( ( iLeRxC1SeqCount = *(UINT16 *)( (UINT8 *)pBuf + EN_C1SEQUENCE_OFFSET_BYTE ) ) != pTr->iLeRxC1SeqCount )
                        || ( !pTr->fC1FirstMsgRec ) )
                    {
                        pBuf = ( pTr->pRxCopyFunction )( pTr->xRxAppSpecific, pTr->iRxUniCode, (UINT8 *)pBuf );
                    }
                    pTr->iLeRxC1SeqCount    = iLeRxC1SeqCount;
                }
                else
                {
                    pBuf = ( pTr->pRxCopyFunction )( pTr->xRxAppSpecific, pTr->iRxUniCode, (UINT8 *)pBuf );
                }
                pTr->fC1FirstMsgRec = TRUE;

                if( pTr->xRxTimer != NULL )
                {
                    /* Retrigger the connection heart beat timer */
                    GS_RetriggerTimerCriti( pTr->xRxTimer );
                }
            }
            else
            {
                iSequenceCountSize = ( pTr->bClass == CM_TCT_CLASS_0 ) ? 0 : 2;
                if( ( pTr->bRxHeaderFormat == CM_RI_ZERO_LENGTH ) && ( iLeRxC1DataSize == UC_iTOiLe( iSequenceCountSize ) ) )
                {
                    if( pTr->xRxTimer != NULL )
                    {
                        /* Retrigger the connection heart beat timer */
                        GS_RetriggerTimerCriti( pTr->xRxTimer );
                    }
                }
            }
        }
        else
        {
            /* Recieve heartbeat packet */
            if( pTr->xRxTimer != NULL )
            {
                /* Retrigger the connection heart beat timer */
                GS_RetriggerTimerCriti( pTr->xRxTimer );
            }
        }
    }
    return( pBuf );
}

#else
/*---------------------------------------------------------------------------
** en_cd_Class1RecvTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  en_cd_Class1RecvTask( TASKPARAM )
{
    INT32               lBytesReceived;
    struct sockaddr_in  sClientAddr;
    CPFHDR              *psMsg;
    PKTBUF              *psPacketBuf;
    INT32               lSockFd, lSockFd2;
    struct sockaddr_in  sSrv_addr;
    INT32               lSockAddrSize;
    UINT32              lConnIndex;

    lSockAddrSize = sizeof( struct sockaddr_in );

    UC_SetMem( (UINT8 *)&sSrv_addr, 0, sizeof( sSrv_addr ) );
    sSrv_addr.sin_family        = htons( AF_INET );
    sSrv_addr.sin_addr.s_addr   = htonl( 0 );
    sSrv_addr.sin_port          = htons( CLASS1_UDP_PORT );

    /*
    ** zero out the client multicast connection table
    */
    UC_SetMem( (UINT8 *)&sClass1Ece, 0, sizeof( ECE ) );

    if ( ( lSockFd = socket( AF_INET, SOCK_DGRAM, 0 ) ) < 0 )
    {
        /*
        ** Need a socket to do anything, so fatal out
        */
        GS_TerminateSelfTask();
    }
    /*
    **  Bind the server to PORT, which the client knows
    */
    if( bind( lSockFd, (struct sockaddr *)&sSrv_addr, sizeof( sSrv_addr ) ) < 0 )
    {
        /*
        ** If we can't bind, no one can conect, fatal out
        */
        GS_TerminateSelfTask();
    }
#if 0
    /* Copy a socket to use send task */
    lSockFd2 = dup_socket( lSockFd, CIP_TID_EN_CD_CLASS1_RECV, CIP_TID_EN_CD_CLASS1_SEND );
    if( lSockFd2 < 0 ){
        GS_TerminateSelfTask();
    }
#endif

    /*
    ** Assign an inbound connection id. Form the handle, idx is socket add in the lTotal number of connections
    */
    sClass1Ece.sEid.u.type  = ECE_TYPE_INBOUND;
    sClass1Ece.lState       = ECE_STATE_CONNECTED;
    sClass1Ece.sEid.u.idx   = lSockFd;
    sClass1Ece.sEid.u.seq   = ++lTotal_lECE_connects;
    sClass1Ece.lFlags       = ECE_FLAG_NOSESSION;  /* Mark as UDP connection */
    sClass1Ece.lSockFd      = lSockFd;

    GS_StartTask( &en_TaskSeed[ 7 ], 0 );       /* CIP_TID_EN_CD_CLASS1_SEND */

    while( ( psPacketBuf = en_cd_PktbufAlloc() ) == NULL )
    {
        GS_DelayTask( 1 );
    }
    while( 1 )
    {
        GS_MeasurePoint( CIP_TID_EN_CD_CLASS1_RECV, 0xFF );
        lBytesReceived = recvfrom( lSockFd, (char *)&psPacketBuf->abData[ 0 ], PKTBUF_MAX_DATA, 0, (struct sockaddr *)&sClientAddr, (int *)&lSockAddrSize );
        GS_MeasurePoint( CIP_TID_EN_CD_CLASS1_RECV, 0x00 );

        if( lBytesReceived <= 0 )
        {
            continue;
        }
        psPacketBuf->pData = &psPacketBuf->abData[ 0 ];
        psMsg = (CPFHDR *)psPacketBuf->pData;
        psPacketBuf->sEce.sAddr = sClientAddr;
        psMsg->iAs_type         = UC_iTOiLe( psMsg->iAs_type );
        psMsg->iAs_length       = UC_iTOiLe( psMsg->iAs_length );
        psPacketBuf->lLength    = lBytesReceived;
        /*
        ** Parse the encapsulated Class1 packet
        */
        en_cd_ParseClass1Packet( psPacketBuf );
    }
}
#endif
#endif

/*---------------------------------------------------------------------------
** en_cd_UDPRecvTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  en_cd_UDPRecvTask( TASKPARAM )
{
    INT32               lBytesReceived;
    struct sockaddr_in  sClientAddr;
    struct in_pktinfo   arrivedPktInfo;
    ENCAPH              *psEncapHdr;
    PKTBUF              *psPacketBuf;
    INT32               lSockAddrSize;
    INT32               lSockFd;
    struct sockaddr_in  sSrv_addr;
    UINT32              fCritSts;
    INT32               iOptionFlag;
	int i;
    lSockAddrSize = sizeof( struct sockaddr_in );

    UC_SetMem( (UINT8 *)&sSrv_addr, 0, sizeof( sSrv_addr ) );
    sSrv_addr.sin_family        = AF_INET;
    sSrv_addr.sin_addr.s_addr   = 0;
    sSrv_addr.sin_port          = htons( ENCAP_SERVER_PORT );

    if( ( lSockFd = socket( AF_INET, SOCK_DGRAM, 0 ) ) < 0 )
    {
        /*
        ** Need a socket to do anything, so fatal out
        */
        GS_TerminateSelfTask();
    }
    /*
    **  Bind the server to PORT, which the client knows
    */
    if( bind( lSockFd, (struct sockaddr *)&sSrv_addr, sizeof( sSrv_addr ) ) < 0 )
    {
        /*
        ** If we can't bind, no one can conect, fatal out
        */
        GS_TerminateSelfTask();
    }
#ifdef EIPU /*EIP Unit only*/
    {
        /* Copy a socket to use send task */
        INT32               lSockFd2;
        lSockFd2 = dup_socket( lSockFd, CIP_TID_EN_CD_UDP_RECV, CIP_TID_EN_CD_UDP_SEND );
        if( lSockFd2 < 0 ){
            GS_TerminateSelfTask();
        }
    }
#endif
    /*
    ** Assign an inbound connection id. Form the handle, idx is socket add in the lTotal number of connections
    */
    UC_SetMem( (UINT8 *)&sUDPEce, 0, sizeof( ECE ) );
    sUDPEce.lUse        = ECE_USE_CONNECT;
    sUDPEce.sEid.u.type = ECE_TYPE_INBOUND;
    sUDPEce.lState      = ECE_STATE_CONNECTED;
    sUDPEce.sEid.u.idx  = lSockFd;
    fCritSts = GS_EnterCritical();
    {
        sUDPEce.sEid.u.seq = ++lTotal_lECE_connects;
    }
    GS_ExitCritical( fCritSts );
    sUDPEce.lFlags      = ECE_FLAG_NOSESSION;   /* Mark as UDP connection */
    sUDPEce.lSockFd     = lSockFd;
    sUDPEce.pTaskRec    = &en_UDPTaskInfo;

    iOptionFlag = 1;     /* allow broadcast */
    setsockopt( lSockFd, SOL_SOCKET, SO_BROADCAST, ( char * ) &iOptionFlag, sizeof( iOptionFlag ) );
    setsockopt( lSockFd, IPPROTO_IP, IP_PKTINFO, ( char * ) &iOptionFlag, sizeof( iOptionFlag ) );
    GS_StartTask( &en_TaskSeed[ 5 ], 0 );       /* CIP_TID_EN_CD_UDP_SEND */

    while( 1 )
    {
        if( ( psPacketBuf = en_cd_PktbufAlloc() ) == NULL )
        {
            GS_DelayTask( 1 );
            continue;
        }
        psEncapHdr  = &psPacketBuf->sEncap.sHdr;
        GS_MeasurePoint( CIP_TID_EN_CD_UDP_RECV, 0xFF );
        lBytesReceived = __recvmsg( lSockFd, (void *)psEncapHdr, PKTBUF_MAX_DATA, 0, (struct sockaddr *)&sClientAddr, (INT32 *)&lSockAddrSize, &arrivedPktInfo );

        GS_MeasurePoint( CIP_TID_EN_CD_UDP_RECV, 0x00 );
        /*
        ** Probably trouble. Getting off the recv call told old us the socket was
        ** ready to read, but actually read gives us 0 bytes. Probably shut down
        ** at the other end.  We will shut down here too.
        */
        if( lBytesReceived <= 0 )
        {
            en_cd_PktbufFree( psPacketBuf );
            continue;
        }
        /*
        ** Swap the byte ordering
        */
        psEncapHdr->iEncaph_length  = UC_iTOiLe( psEncapHdr->iEncaph_length );
        psEncapHdr->iEncaph_command = UC_iTOiLe( psEncapHdr->iEncaph_command );
        /*
        ** Parse the encap command
        */
        psPacketBuf->sEce       = sUDPEce;
        psPacketBuf->sEce.sAddr = sClientAddr;

        /* Check broadcast packet */
        if( arrivedPktInfo.ipi_addr.s_addr == 0 )
        {
            /* invalid arrivedPktInfo */
            psPacketBuf->sEce.fBroadcast = TRUE; /* default behavior */
        }
        else if( arrivedPktInfo.ipi_addr.s_addr == htonl( INADDR_BROADCAST ) )
        {
            /* Limited broadcast */
            psPacketBuf->sEce.fBroadcast = TRUE;
        }
        else
        {
            if( arrivedPktInfo.ipi_addr.s_addr == lEnBroadcastIpAddr )
            {
                /* Local broadcast */
                psPacketBuf->sEce.fBroadcast = TRUE;
            }
        }

        en_cd_ProcessEncapMsg( &sUDPEce, psPacketBuf, FALSE );
    }
}

/*---------------------------------------------------------------------------
** en_cd_UDPSendTask
**---------------------------------------------------------------------------
*/
TASKRETURN  en_cd_UDPSendTask( TASKPARAM )
{
    EnCdMessageType *pEnCdMessage;
    SOCK_WDESC      sWriteDesc;

    while( 1 )
    {
        GS_MeasurePoint( CIP_TID_EN_CD_UDP_SEND, 0xFF );
        GS_ReceiveMessage( &pEnCdMessage, CIP_MID_EN_CD_UDP_SEND );
        GS_MeasurePoint( CIP_TID_EN_CD_UDP_SEND, 0x00 );
        switch( pEnCdMessage->Command )
        {
            /*
            ** Encap Message to send. SENDCOMMBUF same but at end we need to dipose of combuffer
            */
            case SENDINCORPMESSAGE:
            case SENDCOMMBUF:
                if( pEnCdMessage->pS.PacketBuf != NULL )
                {
                    /*
                    ** Form the iov's for sendmessage
                    */
                    en_cd_FormatIOV( pEnCdMessage->pS.PacketBuf, &sWriteDesc );
                    /*
                    ** Packets are sent in there entirety, no need to loop until complete message sent
                    */
                    en_cd_UDPSend( sUDPEce.lSockFd, &sWriteDesc, &pEnCdMessage->pS.PacketBuf->sEce.sAddr );
                    if( pEnCdMessage->pS.PacketBuf != NULL )
                    {
                        if( pEnCdMessage->Command == SENDCOMMBUF )
                        {
                            /*
                            ** Must delete the attached comm buff
                            */
                            CB_DeleteComBuf( pEnCdMessage->pS.PacketBuf->pCb );
                        }
                        en_cd_PktbufFree( pEnCdMessage->pS.PacketBuf );
                    }
                    GS_Free( pEnCdMessage );
                }
                break;

            default:
                GS_Free( pEnCdMessage );
        }
    }
}

/*---------------------------------------------------------------------------
** en_cd_PassiveWaitTask
**---------------------------------------------------------------------------
*/
TASKRETURN  en_cd_PassiveWaitTask( TASKPARAM )
{
    struct sockaddr_in  sCli_addr;
    ECE                 *psEce;
    INT32               lSockFd;
    INT32               lSockFd2;
    int                 lAddrLen;
    UINT32              lTotalConnects;

    lSockFd = en_cd_PostListen( );
    while( 1 )
    {
        UC_SetMem( (UINT8 *)&sCli_addr, 0, sizeof( sCli_addr ) );
        sCli_addr.sin_family        = AF_INET;
        sCli_addr.sin_addr.s_addr   = 0;  /* accept from anybody */
        sCli_addr.sin_port          = 0;
        lAddrLen = sizeof( sCli_addr );
        /*
        ** Wait for a connect request from the client
        */
        GS_MeasurePoint( CIP_TID_EN_CD_PASSIVE_WAIT, 0xFF );
        if( ( lSockFd2 = accept( lSockFd, ( struct sockaddr * )&sCli_addr, &lAddrLen ) ) < 0 )
        {
            /*
            ** Perhaps it is just temporary, log the problem, wait to allow us to
            ** catch our breadth and then continue
            */
            GS_DelayTask( 1000 );
            continue;
        }
        GS_MeasurePoint( CIP_TID_EN_CD_PASSIVE_WAIT, 0x00 );
        if( ( psEce = en_AllocateEce( TRUE, &lTotalConnects ) ) == NULL )
        {
            close( lSockFd2 );  /* Close the socket right away, we are up to our limit */
            continue;
        }
        if( lSockFd2 >= 0 )
        {
            getpeername( lSockFd2, (struct sockaddr *)&psEce->sAddr, &lAddrLen );
        }
        else
        {
            en_DeallocateEce( psEce );
            close( lSockFd2 );
        }
#ifdef EIPU /* EIP Unit only */
        {
            INT32   lSockFd3;

            /* Shift management of socket to another task(RecvTask) */
            lSockFd3 = trans_socket( lSockFd2, CIP_TID_EN_CD_PASSIVE_WAIT, psEce->pTaskRec->xRecvTid );
            if( lSockFd3 >= 0 )
            {
                psEce->lSockFd[ 0 ] = lSockFd3;
                psEce->sEid.u.type  = ECE_TYPE_INBOUND;         /* Assign an inbound connection id */
                psEce->lState       = ECE_STATE_CONNECTED;      /* We are connected */
                psEce->sEid.u.idx   = lSockFd3;                 /* Form the handle, idx is socket # */
                psEce->sEid.u.seq   = lTotalConnects;           /* Add in the Total # of connections */

                lAddrLen = sizeof( psEce->sAddr );

                GS_StartTask( psEce->pTaskRec->xRecvTid, psEce );
            }
            else
            {
                en_DeallocateEce( psEce );
                close( lSockFd2 );
            }
        }
#else
        psEce->lSockFd      = lSockFd2;
        psEce->sEid.u.type  = ECE_TYPE_INBOUND;         /* Assign an inbound connection id */
        psEce->lState       = ECE_STATE_CONNECTED;      /* We are connected */
        psEce->sEid.u.idx   = lSockFd2;                 /* Form the handle, idx is socket # */
        psEce->sEid.u.seq   = lTotalConnects;           /* Add in the Total # of connections */

        lAddrLen = sizeof( psEce->sAddr );

        if( GS_SendMessage( psEce->pTaskRec->xRecvMid, psEce ) != GS_OK )
        {
            CHECKPOINT;
        }
#endif
    }
}

/*---------------------------------------------------------------------------
** en_cd_MngOutgoingEncapTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  en_cd_MngOutgoingEncapTask( TASKPARAM )
{
    ECE                 *psEce;
    struct sockaddr_in  sIP_Server;
    EnCdMessageType     *pEnCdMessage;
    UINT32              lTotalConnects;
    BOOL8               fClosing;
    PKTBUF              *psPktbuf;
    UINT32              fCritSts;

    UC_SetMem( (UINT8 *)&sIP_Server, 0, sizeof( sIP_Server ) );
    sIP_Server.sin_family   = AF_INET;
    sIP_Server.sin_port     = htons( ENCAP_SERVER_PORT );

    while( 1 )
    {
        /*
        ** Queue to wait at
        */
        GS_MeasurePoint( CIP_TID_EN_CD_OUTGOING, 0xFF );
        GS_ReceiveMessage( &pEnCdMessage, CIP_MID_EN_OUT_GOING_ENCAP );
        GS_MeasurePoint( CIP_TID_EN_CD_OUTGOING, 0x00 );

        pEnCdMessage->lMsghead = 0;
        sIP_Server.sin_addr.s_addr = pEnCdMessage->lDestHost;
        fClosing = FALSE;

        switch( pEnCdMessage->Command )
        {
            case SENDCOMMBUF:
                psPktbuf = pEnCdMessage->pS.PacketBuf;
                if( ( pEnCdMessage->sMessageType.BIT.bType == CD_MSG_TP_FORWARD_OPEN ) ||
                    ( pEnCdMessage->sMessageType.BIT.bType == CD_MSG_TP_FORWARD_CLOSE_PASSES ) )
                {
                    fCritSts = GS_EnterCritical();
                    {
                        psEce = en_cd_FindActiveOutEce( &sIP_Server, &fClosing, TRUE );

                        if( fClosing )
                        {
                            GS_ExitCritical( fCritSts );
                            if( psPktbuf != NULL )
                            {
                                en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, FALSE );
                                CB_DeleteComBuf( psPktbuf->pCb );
                                en_cd_PktbufFree( psPktbuf );
                            }
                            GS_Free( pEnCdMessage );
                            break;
                        }
                        if( psEce != NULL )
                        {
                            GS_GetSemaphore( CIP_SID_EN_USE_TCP_COUNT );
                            {
                                psEce->lUseCount++;
                            }
                            GS_PutSemaphore( CIP_SID_EN_USE_TCP_COUNT );

                            if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
                            {
                                GS_ExitCritical( fCritSts );
                                if( psPktbuf != NULL )
                                {
                                    en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                    CB_DeleteComBuf( psPktbuf->pCb );
                                    en_cd_PktbufFree( psPktbuf );
                                }
                                GS_Free( pEnCdMessage );
                                break;
                            }
                            GS_ExitCritical( fCritSts );
                            break;
                        }
                    }
                    GS_ExitCritical( fCritSts );

                    if( ( psEce = en_AllocateEce( FALSE, &lTotalConnects ) ) == NULL )
                    {
                        if( psPktbuf != NULL )
                        {
                            en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, FALSE );
                            CB_DeleteComBuf( psPktbuf->pCb );
                            en_cd_PktbufFree( psPktbuf );
                        }
                        GS_Free( pEnCdMessage );
                    }
                    else
                    {
                        psEce->lState           = ECE_STATE_CONNECTING;
                        psEce->sAddr            = sIP_Server;
                        psEce->sEid.u.type      = ECE_TYPE_OUTBOUND;
                        psEce->fConnection      = TRUE;
                        psEce->lConnectTimeout  = pEnCdMessage->lConnectTimeout;

                        en_cd_ListServicesRequest( psEce );

                        fCritSts = GS_EnterCritical();
                        {
                            if( GS_SendMessageIsr( psEce->pTaskRec->xRecvMid, psEce ) != GS_OK )
                            {
                                CHECKPOINT;
                            }
                            if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
                            {
                                GS_ExitCritical( fCritSts );
                                if( psPktbuf != NULL )
                                {
                                    en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                    CB_DeleteComBuf( psPktbuf->pCb );
                                    en_cd_PktbufFree( psPktbuf );
                                }
                                GS_Free( pEnCdMessage );
                                break;
                            }
                        }
                        GS_ExitCritical( fCritSts );
                    }
                }
                else if( pEnCdMessage->sMessageType.BIT.bType == CD_MSG_TP_FORWARD_CLOSE )
                {
                    fCritSts = GS_EnterCritical();
                    {
                        psEce = en_cd_FindActiveOutEce( &sIP_Server, &fClosing, TRUE );

                        if( ( fClosing ) || ( psEce == NULL ) )
                        {
                            GS_ExitCritical( fCritSts );
                            if( psPktbuf != NULL )
                            {
                                en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                CB_DeleteComBuf( psPktbuf->pCb );
                                en_cd_PktbufFree( psPktbuf );
                            }
                            GS_Free( pEnCdMessage );
                            break;
                        }
                        if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
                        {
                            GS_ExitCritical( fCritSts );
                            if( psPktbuf != NULL )
                            {
                                en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                CB_DeleteComBuf( psPktbuf->pCb );
                                en_cd_PktbufFree( psPktbuf );
                            }
                            GS_Free( pEnCdMessage );
                            break;
                        }
                    }
                    GS_ExitCritical( fCritSts );
                }
                else
                {
                    fCritSts = GS_EnterCritical();
                    {
                        psEce = en_cd_FindActiveOutEce( &sIP_Server, &fClosing, FALSE );
                        if( fClosing )
                        {
                            GS_ExitCritical( fCritSts );
                            if( psPktbuf != NULL )
                            {
                                en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                CB_DeleteComBuf( psPktbuf->pCb );
                                en_cd_PktbufFree( psPktbuf );
                            }
                            GS_Free( pEnCdMessage );
                            break;
                        }
                        if( psEce != NULL )
                        {
                            if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
                            {
                                GS_ExitCritical( fCritSts );
                                if( psPktbuf != NULL )
                                {
                                    en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                    CB_DeleteComBuf( psPktbuf->pCb );
                                    en_cd_PktbufFree( psPktbuf );
                                }
                                GS_Free( pEnCdMessage );
                                break;
                            }
                            GS_ExitCritical( fCritSts );
                            break;
                        }
                    }
                    GS_ExitCritical( fCritSts );

                    if( ( psEce = en_AllocateEce( FALSE, &lTotalConnects ) ) == NULL )
                    {
                        if( en_ReleaseCompulsionOutGoing() )
                        {
                            if( GS_SendMessage( CIP_MID_EN_OUT_GOING_ENCAP, pEnCdMessage ) != GS_OK )
                            {
                                if( psPktbuf != NULL )
                                {
                                    en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                    CB_DeleteComBuf( psPktbuf->pCb );
                                    en_cd_PktbufFree( psPktbuf );
                                }
                                GS_Free( pEnCdMessage );
                            }
                            else
                            {
                                GS_RotReqPoint( CIP_TID_EN_CD_OUTGOING, 0x000f0001 );
                                GS_RelinquishTask();
                                GS_RotReqPoint( CIP_TID_EN_CD_OUTGOING, 0x000f0002 );
                            }
                        }
                        else
                        {
                            if( psPktbuf != NULL )
                            {
                                en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                CB_DeleteComBuf( psPktbuf->pCb );
                                en_cd_PktbufFree( psPktbuf );
                            }
                            GS_Free( pEnCdMessage );
                        }
                    }
                    else
                    {
                        psEce->lState           = ECE_STATE_CONNECTING;
                        psEce->sAddr            = sIP_Server;
                        psEce->sEid.u.type      = ECE_TYPE_OUTBOUND;
                        psEce->fConnection      = FALSE;
                        psEce->lConnectTimeout  = pEnCdMessage->lConnectTimeout;
                        en_cd_ListServicesRequest( psEce );

                        fCritSts = GS_EnterCritical();
                        {
                            if( GS_SendMessageIsr( psEce->pTaskRec->xRecvMid, psEce ) != GS_OK )
                            {
                                CHECKPOINT;
                            }
                            if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
                            {
                                GS_ExitCritical( fCritSts );
                                if( psPktbuf != NULL )
                                {
                                    en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
                                    CB_DeleteComBuf( psPktbuf->pCb );
                                    en_cd_PktbufFree( psPktbuf );
                                }
                                GS_Free( pEnCdMessage );
                            }
                        }
                        GS_ExitCritical( fCritSts );
                    }
                }
                break;

            case CLOSECONNECTION_FROM_AP:
                    fCritSts = GS_EnterCritical();
                    {
                        psEce = en_cd_FindActiveOutEce( &sIP_Server, &fClosing, FALSE );
                        if( ( fClosing ) || ( psEce == NULL ) )
                        {
                            GS_ExitCritical( fCritSts );
                            GS_ReturnTrrbl( pEnCdMessage->pS.pTrrbl );
                            GS_Free( pEnCdMessage );
                            break;
                        }
                        if( GS_SendMessage( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
                        {
                            GS_ExitCritical( fCritSts );
                            GS_ReturnTrrbl( pEnCdMessage->pS.pTrrbl );
                            GS_Free( pEnCdMessage );
                            break;
                        }
                    }
                    GS_ExitCritical( fCritSts );
                break;

            default:
                GS_Free( pEnCdMessage );
                break;
        }
    }
}

/*---------------------------------------------------------------------------
** en_cd_EncapRecvTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  en_cd_EncapRecvTask( TASKPARAM )
{
    ECE             *psEce;
    UINT32          lBufferIndex;
    INT32           lBytesReceived;
    INT32           lBytesRequested;
    struct
    {
        INT32       lBytesReceived;
        INT32       lMessageLength;
    }
    sIncomingMsg;
    UINT32          nFlush;
    ENCAPH          *psEncapHdr;
    struct linger   sLinger;
    PKTBUF          *psPacketBuf;
    INT32           lSockFd;
	char *tmp;
int i,j=0;

Encap_Receive_Task_Wait:
    if( GS_ReceiveMessage( &psEce, lTask_input ) != GS_OK )
    {
        CHECKPOINT;
    }
    /*
    ** Original thoughts were to create a pipe to this task to receive
    ** internal communication.  Pipes are a requirement because when
    ** sitting on a select, the only way to get off is via a descriptor
    ** comming true.  Due to the number of problems with pipes ( allocate
    ** memory up front, and can not be deleted, slower performance ) we
    ** try to craft the communications to get rid of pipes where ever
    ** possible. This means setting up a send and receive task.  The
    ** send task sitting on a message queue, the receive task being made
    ** such that it requires no internal communication.
    */
    if( psEce->sEid.u.type == ECE_TYPE_INBOUND )
    {
        /*
        ** Name is combo of IP address and 2 letter designation of direction
        */
        lSockFd = psEce->lSockFd;
    }
    else
    {
        psEce->lSid = 0;
        /*
        ** attempt to connect Server specified by to psEce->sAddr on open socket specified by lSockFd
        */
        if( !en_cd_TcpConnect( &psEce->sAddr, &lSockFd, psEce->lConnectTimeout ) )
        {
            psEce->lUse = ECE_USE_CLOSING;
            if( GS_SendMessage( psEce->pTaskRec->xStartMid, psEce ) != GS_OK )
            {
                CHECKPOINT;
            }
            GS_SetEvent( psEce->pTaskRec->xReleaseEid );
            goto Encap_Receive_Task_Wait;
        }
        psEce->sEid.u.idx   = lSockFd;              /* Form the handle, idx is socket # */
        psEce->lSockFd      = lSockFd;
        psEce->lState       = ECE_STATE_CONNECTED;  /* We are connected */
    }
    psEce->lFlags = 0;
#ifdef EIPU /* EIP Unit only */
    {
        INT32           lSockFd2;

        /* Copy a socket to use send task */
        lSockFd2 = dup_socket( lSockFd, psEce->pTaskRec->xRecvTid, psEce->pTaskRec->xSendTid );
        if( lSockFd2 < 0 )
        {
            psEce->lUse = ECE_USE_CLOSING;
            psEce->lSockFd[ 0 ] = NULL;
            close( lSockFd );
            GS_StartTask( psEce->pTaskRec->xSendTid, psEce );
            GS_DisableDispatch();
            GS_SetEvent( psEce->pTaskRec->xReleaseEid );
            GS_TerminateSelfTask();
        }
        else
        {
            psEce->sEid.u.idx   = lSockFd2;
            psEce->lSockFd[ 1 ] = lSockFd2;
        }
    }
#endif
    /*
    ** Set the socket to shutdown without delay on a close
    */
    sLinger.l_onoff     = 0;
    sLinger.l_linger    = 0;
    setsockopt( lSockFd, SOL_SOCKET, SO_LINGER, ( char * ) &sLinger, sizeof( sLinger ) );
    /*
    ** As mentioned above let's spin off the send task we talked about
    ** above.
    */
    if( GS_SendMessage( psEce->pTaskRec->xStartMid, psEce ) != GS_OK )
    {
        CHECKPOINT;
    }

    sIncomingMsg.lBytesReceived = 0;  /* Initialize to nothing being received */
    sIncomingMsg.lMessageLength = 0;

    while( 1 )
    {
        if( sIncomingMsg.lBytesReceived < sizeof( ENCAPH ) )
        {
            /*
            ** First part of message being received, need
            ** at least encap header
            */
            if ( sIncomingMsg.lBytesReceived == 0 )
            {
                if( ( psPacketBuf = en_cd_PktbufAlloc() ) == NULL )
                {
                    GS_DelayTask( 1 );
                    continue;
                }
                psEncapHdr  = &psPacketBuf->sEncap.sHdr;
            }
            /*
            ** start from where we last left off Get at least the header
            */

	
            GS_MeasurePoint( psEce->pTaskRec->xRecvTid, 0xFF );


lBytesReceived = recv( lSockFd, (char *)psEncapHdr + sIncomingMsg.lBytesReceived, sizeof( ENCAPH ) - sIncomingMsg.lBytesReceived, 0 );

            

	tmp  = (char *)psEncapHdr + sIncomingMsg.lBytesReceived;

            GS_MeasurePoint( psEce->pTaskRec->xRecvTid, 0x00 );
            /*
            ** Probably trouble. Getting off the recv call told old us the
            ** socket was ready to read, but actually read gives us 0 bytes.
            ** Probably shut down at the other end.  We will shut down here
            ** too.
            */
            if( lBytesReceived <= 0 )
            {
#if 0
                CHECKPOINT;
                printf( "Socket Error : 0x%x\n", errno );
#endif

                en_cd_PktbufFree( psPacketBuf );
                if( psEce->lUse == ECE_USE_CONNECT )
                {

                    en_cd_CloseEce( psEce, TRUE );
                }
                GS_SetEvent( psEce->pTaskRec->xReleaseEid );

                goto Encap_Receive_Task_Wait;
            }
            sIncomingMsg.lBytesReceived += lBytesReceived;
            /*
            **  Tally up lTotal so far, eventually we will have at least a
            ** header and we can determine the true length of the message
            */
            if( sIncomingMsg.lBytesReceived >= sizeof( ENCAPH ) )
            {
                /*
                ** WE have enough message in ( the header ) to make some
                ** determinations about the message. We can check the length of the
                ** mesage, if it is over our buffer  limit we are going to flush this
                ** one away.  If the message is a   ENCAPH_CMD_NOOP message we are also
                ** going to flush it since this has no data associated with it
                */
                nFlush = 0;
                /*
                ** Swap the byte ordering
                */
                psEncapHdr->iEncaph_length  = UC_iTOiLe( psEncapHdr->iEncaph_length );
                psEncapHdr->iEncaph_command = UC_iTOiLe( psEncapHdr->iEncaph_command );
                sIncomingMsg.lMessageLength = psEncapHdr->iEncaph_length + sizeof( ENCAPH );

                if( ( psEncapHdr->iEncaph_length > PKTBUF_MAX_DATA )||( psEncapHdr->iEncaph_command == ENCAP_CMD_NOOP ) )
                {
                    nFlush = 1;
                    psPacketBuf->sEncap.lValid = PKTBUF_ENCAPV_FLUSH;
                }
            }
        }
        else
        {
            /*
            ** already have at least a headers  worth, time to read some more though
            */
            lBufferIndex = ( nFlush != 0 ) ? 0 : sIncomingMsg.lBytesReceived - sizeof( ENCAPH );
            /*
            ** if we are flushing this message, just keep pouring it in at the
            ** start of the data buffer, otherwise put it where we left off on the
            ** last receive
            */
            lBytesRequested = ( PKTBUF_MAX_DATA < sIncomingMsg.lMessageLength - sIncomingMsg.lBytesReceived ) ?
                                PKTBUF_MAX_DATA : sIncomingMsg.lMessageLength - sIncomingMsg.lBytesReceived;
            /*
            ** We checked above to determine if this mesage will fit entirely in a
            ** buffer, that is why the check for buffersize is valid.  If the message
            ** would not fit in the buffer we would have set the nFlush flag and never
            ** incremented the lBufferIndex.  In this case we would always have
            ** the full buffer available also
            **
            ** recv from where we last left off
            */
            GS_MeasurePoint( psEce->pTaskRec->xRecvTid, 0xFE );
            lBytesReceived = recv( lSockFd, (char *)&psPacketBuf->abData[lBufferIndex], lBytesRequested, 0 );

            GS_MeasurePoint( psEce->pTaskRec->xRecvTid, 0x00 );
            /*
            ** Probably trouble. Select told us the socket was ready to read, but
            ** actually read gives us 0 bytes. Probably shut down at the other
            ** end. We will shut down here too.
            */
            if( lBytesReceived <= 0 )
            {
#if 0
                CHECKPOINT;
                printf( "Socket Error : 0x%x\n", errno );
#endif
                en_cd_PktbufFree( psPacketBuf );
                if( psEce->lUse == ECE_USE_CONNECT )
                {
                    en_cd_CloseEce( psEce, TRUE );
                }
                GS_SetEvent( psEce->pTaskRec->xReleaseEid );
                goto Encap_Receive_Task_Wait;
            }
            /*
            ** Tally up lTotal so far
            */
            sIncomingMsg.lBytesReceived += lBytesReceived;
        }
        if( sIncomingMsg.lBytesReceived == sIncomingMsg.lMessageLength )
        {
            /*
            ** Transfer the length of the data portion
            */
            psPacketBuf->lLength = psPacketBuf->sEncap.sHdr.iEncaph_length;
            sIncomingMsg.lBytesReceived = 0;
            sIncomingMsg.lMessageLength = 0;

            if( psEncapHdr->iEncaph_command == ENCAP_CMD_NOOP )
            {
                en_cd_PktbufFree( psPacketBuf );
            }
            else
            {
                /*
                ** Use sEce as a back reference to received msg. Parse the encap command
                */
                psPacketBuf->sEce = *psEce;
                en_cd_ProcessEncapMsg( psEce, psPacketBuf, TRUE );
            }
        }
        else if( sIncomingMsg.lBytesReceived > sIncomingMsg.lMessageLength )
        {
            /*
            ** if all data received this is bad, since we actually took in more bytes than we were suppose to
            */
            en_cd_PktbufFree( psPacketBuf );
            if( psEce->lUse == ECE_USE_CONNECT )
            {
                en_cd_CloseEce( psEce, TRUE );
            }
            GS_SetEvent( psEce->pTaskRec->xReleaseEid );
            goto Encap_Receive_Task_Wait;
        }
    }
}

/*---------------------------------------------------------------------------
** en_cd_EncapSendTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  en_cd_EncapSendTask( TASKPARAM )
{
	ECE                 *psEce;
	EnCdMessageType     *pEnCdMessage;
	INT32               nStatus;
	SOCK_WDESC          sWriteDesc;
	GS_MsgBoxType       sTempMsgQueue;
	UINT32              lActiveCheckCount;
	PKTBUF              *psPktbuf;
	UINT16              iWkEncaph_command;
	UINT32              lWkEncaph_context;
	UINT32              fCritSts;
	CD_DiscardTrrblType *pTrrbl;

Encap_Send_Task_Wait:
	if( GS_ReceiveMessage( &psEce, lTask_input ) != GS_OK )
	{
		CHECKPOINT;
	}
	if( psEce->lUse != ECE_USE_CONNECT )
	{
		GS_WaitEvent( psEce->pTaskRec->xReleaseEid );
		while( 1 )
		{
		    if( GS_ReceiveMessagePoll( &pEnCdMessage, psEce->pTaskRec->xSendMid ) == GS_OK )
		    {
		        if( pEnCdMessage->Command == CLOSECONNECTION_FROM_AP )
		        {
		            GS_ReturnTrrbl( pEnCdMessage->pS.pTrrbl );
		        }
		        else
		        {
		            if( ( psPktbuf = pEnCdMessage->pS.PacketBuf ) != NULL )
		            {
		                if( pEnCdMessage->Command == SENDCOMMBUF )
		                {
		                    if( ( psEce->sEid.u.type == ECE_TYPE_OUTBOUND ) &&
		                        ( psPktbuf->sEncap.sHdr.iEncaph_command == ENCAP_CMD_SEND_RRDATA ) )
		                    {
		                        en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_UCSEND_TIMED_OUT, FALSE );
		                    }
		                    CB_DeleteComBuf( psPktbuf->pCb );
		                }
		                en_cd_PktbufFree( psPktbuf );
		            }
		        }
		        GS_Free( pEnCdMessage );
		    }
		    else
		    {
		        break;
		    }
		}
		en_DeallocateEce( psEce );
		goto Encap_Send_Task_Wait;
	}
	lActiveCheckCount = 0;

	sTempMsgQueue = 0;
	if( psEce->sEid.u.type == ECE_TYPE_OUTBOUND )
	{
		/*
		** We can not send out any CIP messages until we have
		** connected and established an Encap session with the host.
		** In the meantime the client can be sending messages to us.
		** We need to create a temporary queue to store the client
		** originated messages until we have completed the connection
		** process.  Then we can send the client requests, delete the
		** temporary queue and continue nrmal processing
		*/
		sTempMsgQueue = psEce->pTaskRec->xTempMid;
	}
	while ( 1 )
	{
		GS_MeasurePoint( psEce->pTaskRec->xSendTid, 0xFF );
		if( ( psEce->sEid.u.type == ECE_TYPE_OUTBOUND ) &&
		    ( psEce->lState == ECE_STATE_ACTIVE ) &&
		    ( sTempMsgQueue ) )
		{
		    /*
		    ** We have just connected with a recent message.  We need to send the
		    ** messages that have been queued in the temporary queue, then we can
		    ** go back to the main queue
		    */
		    /*
		    ** All messages comming here of the same form
		    ** Don't wait, if message isn't there we've sent them all
		    */
		    if( GS_ReceiveMessagePoll( &pEnCdMessage, sTempMsgQueue ) != GS_OK )
		    {
				GS_MeasurePoint( psEce->pTaskRec->xSendTid, 0x00 );
		        sTempMsgQueue = 0;
		        continue;
		    }
		}
		else
		{
		    GS_ReceiveMessage( &pEnCdMessage, psEce->pTaskRec->xSendMid );
		}
		GS_MeasurePoint( psEce->pTaskRec->xSendTid, 0x00 );
		pEnCdMessage->lMsghead = 0;

		switch( pEnCdMessage->Command )
		{
		    case SENDINCORPMESSAGE:
		    case SENDCOMMBUF:
		        psPktbuf = pEnCdMessage->pS.PacketBuf;
		        if( psEce->sEid.u.type == ECE_TYPE_OUTBOUND )
		        {
		            psEce->lUnUseTime = 0;
		        }
		        if( psPktbuf != NULL )
		        {
		            /*
		            ** Before we can send that first message, we
		            ** must send the list list services and the
		            ** register request
		            */
		            if( ( psEce->sEid.u.type == ECE_TYPE_OUTBOUND ) &&
		                ( psEce->lState != ECE_STATE_ACTIVE ) &&
		                ( psPktbuf->sEncap.sHdr.iEncaph_command != ENCAP_CMD_LISTSERVICES ) &&
		                ( psPktbuf->sEncap.sHdr.iEncaph_command != ENCAP_CMD_REGISTERSESSION ) )
		            {
		                /*
		                ** Not yet registered, we need to queue this message. Do Not wait, lest the queue be
		                ** filled and we hang here permanently.  If we loose the message because the buffer is
		                ** filled the timer will go off and notify the application
		                */
		                if( GS_SendMessage( sTempMsgQueue, pEnCdMessage ) != GS_OK )
		                {
		                    if ( pEnCdMessage->Command == SENDCOMMBUF )
		                    {
		                        if( psPktbuf->sEncap.sHdr.iEncaph_command == ENCAP_CMD_SEND_RRDATA )
		                        {
		                            en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
		                        }
		                        CB_DeleteComBuf( psPktbuf->pCb );
		                    }
		                    en_cd_PktbufFree( psPktbuf );
		                    GS_Free( pEnCdMessage );
		                }
		                continue;
		            }
		            /*
		            ** Verify that all outbound messages have either our IP address in the context field (unconnected)
		            ** or 0 indicating they are truly originated by us and not a misdirected reply.
		            */
		            if( ( psEce->sEid.u.type == ECE_TYPE_OUTBOUND ) &&
		                ( psPktbuf->sEncap.sHdr.alEncaph_context[ 0 ] != list_target_data.sS.s_sock.lSin_addr ) &&
		                ( psPktbuf->sEncap.sHdr.alEncaph_context[ 0 ] != 0 ) )
		            {
		                if( pEnCdMessage->Command == SENDCOMMBUF )
		                {
		                    if( psPktbuf->sEncap.sHdr.iEncaph_command == ENCAP_CMD_SEND_RRDATA )
		                    {
		                        en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_NO_CM_RESOURCES, TRUE );
		                    }
		                    CB_DeleteComBuf( psPktbuf->pCb );
		                }
		                en_cd_PktbufFree( psPktbuf );
		                GS_Free( pEnCdMessage );
		                continue;
		            }
		            /*
		            ** Get the sock_wdesc ready for the send. Form the iov's for sendmessage
		            */
		            iWkEncaph_command = psPktbuf->sEncap.sHdr.iEncaph_command;
		            lWkEncaph_context = psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ];
		            psPktbuf->sEncap.sHdr.lEncaph_session = psEce->lSid;
		            en_cd_FormatIOV( psPktbuf, &sWriteDesc );
		            /*
		            ** Write to the socket.  Check for a possible error. Close down the connection if the
		            ** error is not one of the flow control errors.
		            */
		            do
		            {
		                if( !en_cd_TCPSend( psEce->lSockFd, &sWriteDesc, &nStatus, psEce->pTaskRec ) )
		                {
		                    if( ( psEce->sEid.u.type == ECE_TYPE_OUTBOUND ) &&
		                        ( pEnCdMessage->Command == SENDCOMMBUF ) &&
		                        ( iWkEncaph_command == ENCAP_CMD_SEND_RRDATA ) )
		                    {
		                        en_cd_UmTxAbort( ( UINT16 )lWkEncaph_context, CM_ERC_UCSEND_TIMED_OUT, TRUE );
		                    }
#if 0
							printf("Socket Error : 0x%x\n", nStatus);
#endif
                            if( nStatus != EWOULDBLOCK )
                            {
                                en_cd_CloseEce( psEce, TRUE );
                            }
                            break;
                        }
                        /*
                        ** If the write had completed, free the write buffer and clear the
                        ** write state in the psEce entry. Clear the lSockfd from the write lSockfd
                        ** map. Otherwise, Return with w_state of ECE_WS_PARTIAL ( set up
                        ** when the transfer was started ) if the entire message wasn't sent.
                        */
                    } while( sWriteDesc.lW_length != 0 );

                    if( pEnCdMessage->Command == SENDCOMMBUF )
                    {
                        CB_DeleteComBuf( psPktbuf->pCb );
                    }
                    en_cd_PktbufFree( psPktbuf );
                    GS_Free( pEnCdMessage );
                }
                break;

            case CLOSECONNECTION:
            case CLOSECONNECTION_FROM_AP:
                pTrrbl = ( pEnCdMessage->Command == CLOSECONNECTION_FROM_AP ) ? pEnCdMessage->pS.pTrrbl : NULL;
                GS_Free( pEnCdMessage );
                if( psEce->sEid.u.type == ECE_TYPE_OUTBOUND )
                {
                    psEce->lUnUseTime = 0;
                }
                shutdown( psEce->lSockFd, SHUT_RDWR );
				GS_DelayTask( 10 );				/* Delay 10 ms wait */
/*              _os_close( psEce->lSockFd );*/	/* OC. Tahara */
				close( psEce->lSockFd );		/* OC. Tahara */
                GS_WaitEvent( psEce->pTaskRec->xReleaseEid );
                while( 1 )
                {
                    if( GS_ReceiveMessagePoll( &pEnCdMessage, psEce->pTaskRec->xSendMid ) == GS_OK )
                    {
                        if( pEnCdMessage->Command == CLOSECONNECTION_FROM_AP )
                        {
                            GS_ReturnTrrbl( pEnCdMessage->pS.pTrrbl );
                        }
                        else
                        {
                            if( ( psPktbuf = pEnCdMessage->pS.PacketBuf ) != NULL )
                            {
                                if( pEnCdMessage->Command == SENDCOMMBUF )
                                {
                                    if( ( psEce->sEid.u.type == ECE_TYPE_OUTBOUND ) &&
                                        ( psPktbuf->sEncap.sHdr.iEncaph_command == ENCAP_CMD_SEND_RRDATA ) )
                                    {
                                        en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_UCSEND_TIMED_OUT, TRUE );
                                    }
                                    CB_DeleteComBuf( psPktbuf->pCb );
                                }
                                en_cd_PktbufFree( psPktbuf );
                            }
                        }
                        GS_Free( pEnCdMessage );
                    }
                    else
                    {
                        break;
                    }
                }
                /*
                ** check if we still have the temporary queue for storing outgoing messages
                */
				if( sTempMsgQueue )
                {
					while( 1 )
                    {
                        /*
                        ** We need to clear out any messages in our temporary queu also
                        */
                        if( GS_ReceiveMessagePoll( &pEnCdMessage, sTempMsgQueue ) == GS_OK )
                        {
                            if( pEnCdMessage->Command == CLOSECONNECTION_FROM_AP )
                            {
                                GS_ReturnTrrbl( pEnCdMessage->pS.pTrrbl );
                            }
                            else
                            {
                                if( ( psPktbuf = pEnCdMessage->pS.PacketBuf ) != NULL )
                                {
                                    if( pEnCdMessage->Command == SENDCOMMBUF )
                                    {
                                        if( ( psEce->sEid.u.type == ECE_TYPE_OUTBOUND ) &&
                                            ( psPktbuf->sEncap.sHdr.iEncaph_command == ENCAP_CMD_SEND_RRDATA ) )
                                        {
                                            en_cd_UmTxAbort( ( UINT16 )psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ], CM_ERC_UCSEND_TIMED_OUT, TRUE );
                                        }
                                        CB_DeleteComBuf( psPktbuf->pCb );
                                    }
                                    en_cd_PktbufFree( psPktbuf );
                                }
                            }
                            GS_Free( pEnCdMessage );
                        }
                    else
                        {
                        break;
                        }
                    }
                }
                if( pTrrbl != NULL )
                {
                    GS_ReturnTrrbl( pTrrbl );
                }
                en_DeallocateEce( psEce );
                goto Encap_Send_Task_Wait;
                break;

            case SENDSID:
					/*
					** The outgoing encap session has been created and we have just received a message verifying it
					*/
					if( psEce->sEid.u.type == ECE_TYPE_OUTBOUND )
					{
						psEce->lUnUseTime = 0;
					}
					GS_Free( pEnCdMessage );
					break;

            case ACTIVE_CHECK:
                psEce->fActTimerSet = FALSE;
					if( psEce->lUse == ECE_USE_CONNECT )
					{
						if( psEce->lState != ECE_STATE_ACTIVE )
						{
							if( lActiveCheckCount > ECE_ACTIVE_CHECK_TIME )
							{
								en_cd_CloseEce( psEce, FALSE );
								GS_Free( pEnCdMessage );
								break;
							}
							else
							{
								lActiveCheckCount++;
							}
						}
						if( psEce->sEid.u.type == ECE_TYPE_OUTBOUND )
						{
							if( !psEce->fConnection )
							{
								fCritSts = GS_EnterCritical();
								{
									psEce->lUnUseTime++;
								}
								GS_ExitCritical( fCritSts );
								if( psEce->lUnUseTime++ > ECE_CONNECT_RELEASE_TIME )
								{
									en_cd_CloseEce( psEce, FALSE );
									GS_Free( pEnCdMessage );
									break;
								}
							}
						}
					}
					GS_Free( pEnCdMessage );
					break;

			default:
				GS_Free( pEnCdMessage );
				break;
		}
	}
}

