/****************************************************************************
**
** File name
** ---------
**
** en_sock.h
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
#ifndef EN_SOCK_H
#define EN_SOCK_H

#if defined ( _OS_HI7700_4_ ) && 0

#include	"sys/types.h"
#include	"sys/mbuf.h" 
#include	"sys/socket.h" 
#include	"sys/endian.h"
#include	"net/route.h"
#include	"net/if.h"
#include	"net/if_arp.h"
#include	"netinet/in.h"
#include 	"netinet/in_systm.h"
#include 	"netinet/ip.h"
#include	"netinet/ip_var.h"
#include	"netinet/if_ether.h"
#include	"netinet/tcp.h"
#include 	"netinet/udp.h"

#include	"sys/socketva.h"
#include 	"netinet/ip_igmp.h"
#include	"netinet/if_en.h"

struct iovec
{
	caddr_t	iov_base;
	int 		iov_len;
};

#elif defined( OS9000 ) && 0	//linux

#include	"sys/types.h"
#include	"sys/mbuf.h" 
#include	"sys/socket.h" 
#include	"sys/endian.h"
#include	"net/route.h"
#include	"net/if.h"
#include	"net/if_arp.h"
#include	"linux/in.h"
#include 	"linux/in_systm.h"
#include 	"linux/ip.h"
#include	"linux/ip_var.h"
#include	"linux/if_ether.h"
#include	"linux/tcp.h"
#include 	"linux/udp.h"

#include	"sys/socketvar.h"
#include 	"netinet/igmp.h"
#include	"netinet/if_ether.h"

#elif	1	//linux

#ifdef NB_V1
#include	<sys/socket.h>
// #include  <linux/uio.h>		//	struct iovec
#include	<sys/types.h>
#else
#include  <linux/uio.h>		//	struct iovec
#include	<sys/types.h>
#include	<sys/socket.h>
#endif
/*
struct iovec
{
	caddr_t	iov_base;
	int 		iov_len;
};
*/

#elif defined ( _WIN32 ) 

#include	"sys/types.h"
//#include	"sys/mbuf.h" 
//#include	"sys/socket.h" 
//#include	"sys/endian.h"
//#include	"net/route.h"
//#include	"net/if.h"
//#include	"net/if_arp.h"
//#include	"netinet/in.h"
//#include 	"netinet/in_systm.h"
//#include 	"netinet/ip.h"
//#include	"netinet/ip_var.h"
//#include	"netinet/if_ether.h"
//#include	"netinet/tcp.h"
//#include 	"netinet/udp.h"

//struct iovec
//{
//	caddr_t iov_base;
//	int 	iov_len;
//};

#else

#include 	"trsocket.h"
#include 	"ec_tcp.h"
#include 	"es_socket.h"

#endif



/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*#define TX_MAXFRAMELEN		(1536)*/
#define TX_MAXFRAMELEN			(2100)

/*
* Definitions of bits in internet address integers.
* On subnets, the decomposition of addresses to host and net parts
* is done according to subnet mask, not the masks here.
*/
#define IN_CLASSA(i)			(((long)(i) & 0x80000000) == 0)
#define IN_CLASSA_NET			0xff000000
#define IN_CLASSA_NSHIFT		24
#define IN_CLASSA_HOST			0x00ffffff
#define IN_CLASSA_MAX			128

#define IN_CLASSB(i)			(((long)(i) & 0xc0000000) == 0x80000000)
#define IN_CLASSB_NET			0xffff0000
#define IN_CLASSB_NSHIFT		16
#define IN_CLASSB_HOST			0x0000ffff
#define IN_CLASSB_MAX			65536

#define IN_CLASSC(i)			(((long)(i) & 0xe0000000) == 0xc0000000)
#define IN_CLASSC_NET			0xffffff00
#define IN_CLASSC_NSHIFT		8
#define IN_CLASSC_HOST			0x000000ff

#define IN_CLASSD(i)			(((long)(i) & 0xf0000000) == 0xe0000000)
#define IN_CLASSD_NET			0xf0000000		 /* These ones aren't really */
#define IN_CLASSD_NSHIFT		28				 /* net and host fields, but */
#define IN_CLASSD_HOST			0x0fffffff		 /* routing needn't know.	 */

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC BOOL8	EN_SOC_InetAddr 		( UINT32 *pAddr, INT8 *pStr );
EXTFUNC BOOL8	EN_SOC_GetHostByName	( UINT32 *pAddr, INT8 *pStr );
EXTFUNC BOOL8	EN_SOC_LookupHost		( UINT32 *pAddr, INT8 *pStr );
EXTFUNC INT32	EN_SOC_sendmsg			( INT32 sd, struct msghdr *mp, UINT8 *pBuffer );

#endif

