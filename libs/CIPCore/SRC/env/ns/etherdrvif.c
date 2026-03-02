/**************************************************************************************/
/*					(C) Copyright OMRON Corporation 2007							  */
/*							 All rights reserved.							 		  */
/***************************************************************************************/

/**************************************************************************************/
/*																					  */
/*	 File Name : EtherDrvIF.c 														  */
/*																					  */
/*	 Purpose   : Ethernet Driver I/F												  */
/*																					  */
/*	 Note	   :																	  */
/*																					  */
/**************************************************************************************/

typedef	unsigned long		error_code;

typedef	unsigned long		u_int32;
typedef	unsigned short	u_int16;
typedef	unsigned char		u_int8;

/*----------------------------------*/
/*			Include					*/
/*----------------------------------*/

#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <sys/types.h>

#include "CiComm.h"
#include "eusvc.h"

#include <netdb.h>
#include <FgwGenlib.h>	/*FgwProfile*/

#include <apthwchk.h>
#include <lanc_stat2.h>

/*----------------------------------*/
/*			Define					*/
/*----------------------------------*/

#define PRINT_EXECUTE		0

/*----------------------------------*/
/*			Struct Type				*/
/*----------------------------------*/

typedef struct IniStrType
{
	char	*prevSection;		/* Section		*/
	char	*entry;				/* Entry 		*/
	char	*defaultStr;		/* Default 		*/
	char	*Filename;			/* File Name 	*/
} IniStrType;

/* ----------------------------------------------------------------------------------
**			IP Address Check
** ----------------------------------------------------------------------------------*/
unsigned long ETN_AnlyzIpAddr(unsigned long u32Ip, unsigned long u32Mask, int iFlg)
{
	unsigned long	u32Ret;
	unsigned long	u32Host;
	unsigned long	u32Netmask;

	if((u32Ip & 0xff000000UL) == 0x00000000UL)			/* Class A Network Bit = 0 */
	{
		u32Ret = ETN_UTILIPINVIP;
	}
	else if((u32Ip & 0xff000000UL) == 0x7f000000UL)		/* loop back Address ? */
	{
		u32Ret = ETN_UTILIPINVIP;
	}
	else if((u32Mask == 0xffffffffUL) && iFlg)			/* Network Mask All 1 */
	{
		u32Ret = ETN_UTILIPINVMS;
	}
	else if((u32Ip & 0x80000000UL) == 0x00000000UL)		/* Class A IP Address */
	{
		u32Ret	   = ETN_UTILIPCLSA;
		u32Netmask = 0xff000000UL;
	}
	else if((u32Ip & 0xc0000000UL) == 0x80000000UL)		/* Class B IP Address */
	{
		u32Ret	   = ETN_UTILIPCLSB;
		u32Netmask = 0xffff0000UL;
	}
	else if((u32Ip & 0xe0000000UL) == 0xc0000000UL)		/* Class C IP Address */
	{
		u32Ret	   = ETN_UTILIPCLSC;
		u32Netmask = 0xffffff00UL;
	}
	else												/* Class D or etc */
	{
		u32Ret = ETN_UTILIPINVIP;
	}

	if((u32Ret & 0xffff0000UL) != 0)					/* Subnet Mask Check */
	{
		if(iFlg == 0)									/* Network Mask Notting */
		{
			u32Mask = u32Netmask;
		}
		if((u32Netmask & u32Mask) == u32Netmask)		/* Subnet Mask OK */
		{
			u32Host = (u32Ip & (~u32Mask));
			if((u32Host == 0UL) || (u32Host == (~u32Mask)))	/* Host Bit All 0 or All 1 */
			{
				u32Ret = ETN_UTILIPINVIP;
			}
		}
		else											/* Subnet Mask Error */
		{
			u32Ret = ETN_UTILIPINVMS;
		}
	}
	return(u32Ret);
}

/****************************************************************************************
**
** Function (TCP/IP interface services)
**
*****************************************************************************************

/*-------------------------------------------------------------------------------------
** ETN_TCPGetCofigStatus()
**-------------------------------------------------------------------------------------
*/
ETN_TPSTATUSTYPE	ETN_TCPGetConfigStatus( T_ETN_TPCONFIGSTATUS *pTpConfigStatus )
{

#if PRINT_EXECUTE
	printf( "ETN_TCPGetConfigStatus() Execute\n" );
#endif

   	pTpConfigStatus->lStatus =	   0x00000001L;		/* Configuration Status (1:Attibute Enable )	*/
   	pTpConfigStatus->lCapability = 0x00000010L;		/* Configuration Capability (Bit4=1:Configuration Settable)	*/
	pTpConfigStatus->lControl =    0x00000000L;		/* Configuration Control (0:Startup Configuration, DNS disable)	*/
	pTpConfigStatus->lDefault =    0x00000000L;		/* Default Configuration (Normal Configuration) */

 	return( ETN_TPSUCCESS );
}

/*-----------------------------------------------------------------------------------------
** ETN_TCPGetConfigControl()
**-----------------------------------------------------------------------------------------
*/
ETN_TPSTATUSTYPE	ETN_TCPGetConfigControl(T_ETN_INTERFACECONTROL *pTcpcont )
{
	int returnValue;
	char stringValue[MAX_PATH];

	char read_data[ 3 ][ 10 ] = { 0 };
	int	i;

	IniStrType IniGetStr[ ] =
	{
		{ "TCPIPInterface" ,  "StartupConfiguration" ,	"0" , "CIPCore.ini" },
		{ "TCPIPInterface" ,  "DNSEnable" , 			"0" , "CIPCore.ini" },
		{ "END"  , "" ,   ""   ,  ""  }

	};

#if PRINT_EXECUTE
	printf( "ETN_TCPGetConfigControl() Execute\n" );
#endif

 	for( i = 0; i < 3; i++ )
	{
		if( strcmp( IniGetStr[ i ].prevSection, "END" ) == 0 )
			break;

		/* --------------  Profile Read ----------------------------------- */
		returnValue = FgwProfile_getString(
						IniGetStr[ i ].prevSection,
						IniGetStr[ i ].entry,
						IniGetStr[ i ].defaultStr,
						stringValue,
						sizeof(stringValue),
						IniGetStr[ i ].Filename
						);

		strncpy( read_data[ i ], stringValue, ( sizeof( read_data[ i ] ) - 1 ) );

#if PRINT_EXECUTE
	   printf( "read_data[ %d ] = %s\n", i, stringValue );
#endif
	}

	pTcpcont->control.BIT.startupConf = atoi( read_data[ 0 ] );		/* Startup Configuration	*/
	pTcpcont->control.BIT.dnsEnable =	atoi( read_data[ 1 ] ) ;	/* DNS Enable 				*/

	if( pTcpcont->control.BIT.startupConf > 0 )
		pTcpcont->control.BIT.startupConf = atoi( IniGetStr[ 0 ].defaultStr );		/* Startup Configuration	*/
	if( pTcpcont->control.BIT.dnsEnable > 0 )
		pTcpcont->control.BIT.dnsEnable   = atoi( IniGetStr[ 1 ].defaultStr );		/* DNS Enable 				*/

#if PRINT_EXECUTE
	printf( "startupConf = %d\n", pTcpcont->control.BIT.startupConf );
	printf( "dnsEnable =   %d\n", pTcpcont->control.BIT.dnsEnable );
#endif

	return( ETN_TPSUCCESS );
}

/*-----------------------------------------------------------------------------------------
** ETN_TCPGetInterfaceConfig()
**-----------------------------------------------------------------------------------------
*/
ETN_TPSTATUSTYPE	ETN_TCPGetInterfaceConfig( T_ETN_INTERFACECONFIG *pTpInterfaceConfig )
{

 	int returnValue;
	char stringValue[MAX_PATH];

	char read_data[ 10 ][ 49 ] = { 0 };
	int	 check_flag = 0;
	int	 i;

	unsigned long	u32Ret;
	unsigned long	u32Class;


	IniStrType IniGetStr[ ] =
	{
		{ "Ethernet" ,		  "IPAddress" ,   "0.0.0.0"  ,		 "System.ini"  },
		{ "Ethernet" ,		  "SubnetMask" ,  "0.0.0.0"  ,		 "System.ini"  },
		{ "Ethernet" ,		  "IPRouter" ,	  "0.0.0.0"  ,		 "System.ini"  },

		{ "TCPIPInterface" ,  "NameServer" ,  "0.0.0.0"  ,		 "CIPCore.ini" },
		{ "TCPIPInterface" ,  "NameServer2" , "0.0.0.0"  ,		 "CIPCore.ini" },
		{ "TCPIPInterface" ,  "DomainName" ,  "" ,				 "CIPCore.ini" },

		{ "END"  , "" ,   ""   ,  ""  }
	};

#if PRINT_EXECUTE
	printf( "ETN_TCPGetInterfaceConfig() Execute\n" );
#endif
	/* --------------  Profile Read ----------------------------------- */
 	for( i = 0; i < 10; i++ )
	{
		if( strcmp( IniGetStr[ i ].prevSection, "END" ) == 0 )
			break;

		returnValue = FgwProfile_getString(
						IniGetStr[ i ].prevSection,
						IniGetStr[ i ].entry,
						IniGetStr[ i ].defaultStr,
						stringValue,
						sizeof(stringValue),
						IniGetStr[ i ].Filename
						);

		strncpy( read_data[ i ], stringValue, ( sizeof( read_data[ i ] ) - 1 ) );

#if PRINT_EXECUTE
	   printf( "read_data[ %d ] = %s\n", i, stringValue );
#endif

	}

	/* --------------- Read Data Setting ------------------------------------------ */
 	pTpInterfaceConfig->lIpAddr =		inet_addr( read_data[ 0 ] );	/* IP Address	   	*/
	pTpInterfaceConfig->lSubnetMask  =	inet_addr( read_data[ 1 ] );	/* Network Mask	   	*/
	pTpInterfaceConfig->lGatewayAddr =	inet_addr( read_data[ 2 ] );	/* Gateway Address 	*/
	pTpInterfaceConfig->lNameServer  =	inet_addr( read_data[ 3 ] );	/* Name Server		*/
	pTpInterfaceConfig->lNameServer_2 = inet_addr( read_data[ 4 ] );	/* Name Server 2   	*/
	pTpInterfaceConfig->iDomainNameSize =  strlen( read_data[ 5 ] );	/* Domain Name Size	*/
	strncpy( pTpInterfaceConfig->abDomainName,	   read_data[ 5 ], pTpInterfaceConfig->iDomainNameSize ); 	/* Domain Name		*/

	/* ---------------	Read Data Check ------------------------------- */
	/* IP Address Check */
	u32Ret = ETN_AnlyzIpAddr( pTpInterfaceConfig->lIpAddr, pTpInterfaceConfig->lSubnetMask, 1 );
	if( ( u32Ret & 0xffff0000 ) == 0 )	/* Class A, B, C Address ? */
		check_flag = 1;
	else
		u32Class = u32Ret;			/* IP Address Save */

	/* Gateway Address Check */
	if( pTpInterfaceConfig->lGatewayAddr != 0 )		/*Gateway Address Setting ? */
	{
		u32Ret = ETN_AnlyzIpAddr( pTpInterfaceConfig->lGatewayAddr, pTpInterfaceConfig->lSubnetMask, 1 );
		if( ( u32Ret & 0xffff0000 ) == 0 )	/* Class A, B, C Address ? */
			check_flag = 1;
		else
		{
			if( u32Class != 0 )			/* IP Address Normal ? */
			{
				u32Class = pTpInterfaceConfig->lIpAddr & pTpInterfaceConfig->lSubnetMask;
				u32Ret	 = pTpInterfaceConfig->lGatewayAddr & pTpInterfaceConfig->lSubnetMask;
				if( u32Ret != u32Class )
					check_flag = 1;
			}
		}
	}

	if( check_flag == 1 )
	{
 		pTpInterfaceConfig->lIpAddr =		inet_addr( IniGetStr[ 0 ].defaultStr );	/* IP Address	   	*/
		pTpInterfaceConfig->lSubnetMask  =	inet_addr( IniGetStr[ 1 ].defaultStr );	/* Network Mask	   	*/
		pTpInterfaceConfig->lGatewayAddr =	inet_addr( IniGetStr[ 2 ].defaultStr );	/* Gateway Address 	*/
	}
	/* Name Server Address Check */
	if( pTpInterfaceConfig->lNameServer != 0 )		/* Name Server Address Setting ? */
	{
		u32Ret = ETN_AnlyzIpAddr( pTpInterfaceConfig->lNameServer, 0, 0 );
		if( ( u32Ret & 0xffff0000 ) == 0 )
			pTpInterfaceConfig->lNameServer =	inet_addr( IniGetStr[ 3 ].defaultStr );	/* Name Server 	*/
	}
	/* Name Server2 Address Check */
	if( pTpInterfaceConfig->lNameServer_2 != 0 )		/* Name Server2 Address Setting ? */
	{
		u32Ret = ETN_AnlyzIpAddr( pTpInterfaceConfig->lNameServer_2, 0, 0 );
		if( ( u32Ret & 0xffff0000 ) == 0 )
			pTpInterfaceConfig->lNameServer_2 = inet_addr( IniGetStr[ 4 ].defaultStr );	/* Name Server 2   	*/
	}

#if PRINT_EXECUTE
	printf( "ipAddress     = %lx\n", pTpInterfaceConfig->lIpAddr );
	printf( "subnetMask    = %lx\n", pTpInterfaceConfig->lSubnetMask );
	printf( "defaultGW     = %lx\n", pTpInterfaceConfig->lGatewayAddr );
	printf( "NameServer    = %lx\n", pTpInterfaceConfig->lNameServer );
	printf( "NameServer2   = %lx\n", pTpInterfaceConfig->lNameServer_2 );
	printf( "DomainName Size  = %d\n", pTpInterfaceConfig->iDomainNameSize );
	printf( "DomainName = %s\n", read_data[ 5 ] );
#endif

	return( ETN_TPSUCCESS );
}

/*-----------------------------------------------------------------------------------------
** ETN_TCPGetHostName()
**-----------------------------------------------------------------------------------------
*/
ETN_TPSTATUSTYPE	ETN_TCPGetHostName( T_ETN_HOSTNAME *pTpHostName )
{

	int returnValue;
	char stringValue[MAX_PATH];
	char cHostName[65] = { 0 };

#if PRINT_EXECUTE
	printf( "ETN_TCPGetHostName() Execute\n" );
#endif

   	/*-----read Host Name from profile-----*/
	returnValue = FgwProfile_getString(
						"TCPIPInterface",
						"HostName",
						"",
						stringValue,
						sizeof(stringValue),
						"CIPCore.ini"
						);

	strncpy( cHostName, stringValue, ( sizeof( cHostName ) - 1 ) );

	pTpHostName->iHostNameLength = strlen( cHostName );		/* Host Name Size */
	strncpy( pTpHostName->abHostName, cHostName, pTpHostName->iHostNameLength );		/* Host Name	*/

#if PRINT_EXECUTE
	printf( "HostName = %s\n", cHostName );
	printf( "HostName Size = %d\n", pTpHostName->iHostNameLength );
#endif

 	return( ETN_TPSUCCESS );
}

/*-----------------------------------------------------------------------------------------
** ETN_TCPSetTcpIp()
**-----------------------------------------------------------------------------------------
*/
ETN_TPSTATUSTYPE	ETN_TCPSetTcpIp( T_ETN_SETTCPIP *pTpSetTcpIp )
{
	IniStrType IniSetStr[ ] =
	{
		{ "Ethernet" ,		  "IPAddress" , 			"" ,   "System.ini"  },
		{ "Ethernet" ,		  "SubnetMask" ,			"" ,   "System.ini"  },
		{ "Ethernet" ,		  "IPRouter" ,				"" ,   "System.ini"  },

		{ "TCPIPInterface" ,  "NameServer" ,			"" ,   "CIPCore.ini" },
		{ "TCPIPInterface" ,  "NameServer2" ,			"" ,   "CIPCore.ini" },
		{ "TCPIPInterface" ,  "DomainName" ,			"" ,   "CIPCore.ini" },
		{ "TCPIPInterface" ,  "HostName" ,				"" ,   "CIPCore.ini" },
		{ "TCPIPInterface" ,  "StartupConfiguration" ,	"" ,   "CIPCore.ini" },
		{ "TCPIPInterface" ,  "DNSEnable" , 			"" ,   "CIPCore.ini" }

	};

	char	write_data[ 9 ][ 65 ] = { 0 };
	int		write_flag[ 9 ] = { 0 };
	int 	returnValue;
	int		i;

	struct in_addr ipAddr;
	unsigned long	u32Ret;
	unsigned long	u32Class;

#if PRINT_EXECUTE
	printf( "ETN_TCPSetTcpIp() Execute\n" );
#endif

	/* ---------------	Update Data Check ------------------------------- */

	if( pTpSetTcpIp->pTpInterfaceConfig != NULL )
	{
		/* Domain Name Check */
		if( sizeof( pTpSetTcpIp->pTpInterfaceConfig->abDomainName ) < pTpSetTcpIp->pTpInterfaceConfig->iDomainNameSize )
			return( ETN_TPFAILPARAMETER );


		/* IP Address Check */
		u32Ret = ETN_AnlyzIpAddr( pTpSetTcpIp->pTpInterfaceConfig->lIpAddr, pTpSetTcpIp->pTpInterfaceConfig->lSubnetMask, 1 );
		if( ( u32Ret & 0xffff0000 ) == 0 )	/* Class A, B, C Address ? */
			return( ETN_TPFAILATTR_VALUE );
		else
			u32Class = u32Ret;			/* IP Address Save */

		/* Gateway Address Check */
		if( pTpSetTcpIp->pTpInterfaceConfig->lGatewayAddr != 0 )		/*Gateway Address Setting ? */
		{
			u32Ret = ETN_AnlyzIpAddr( pTpSetTcpIp->pTpInterfaceConfig->lGatewayAddr, pTpSetTcpIp->pTpInterfaceConfig->lSubnetMask, 1 );
			if( ( u32Ret & 0xffff0000 ) == 0 )	/* Class A, B, C Address ? */
				return( ETN_TPFAILATTR_VALUE );
			else
			{
				if( u32Class != 0 )			/* IP Address Normal ? */
				{
					u32Class = pTpSetTcpIp->pTpInterfaceConfig->lIpAddr & pTpSetTcpIp->pTpInterfaceConfig->lSubnetMask;
					u32Ret	 = pTpSetTcpIp->pTpInterfaceConfig->lGatewayAddr & pTpSetTcpIp->pTpInterfaceConfig->lSubnetMask;
					if( u32Ret != u32Class )
						return( ETN_TPFAILATTR_VALUE );
				}
			}
		}

		/* Name Server Address Check */
		if( pTpSetTcpIp->pTpInterfaceConfig->lNameServer != 0 )		/* Name Server Address Setting ? */
		{
			u32Ret = ETN_AnlyzIpAddr( pTpSetTcpIp->pTpInterfaceConfig->lNameServer, 0, 0 );
			if( ( u32Ret & 0xffff0000 ) == 0 )
				return( ETN_TPFAILATTR_VALUE );
		}
		/* Name Server2 Address Check */
		if( pTpSetTcpIp->pTpInterfaceConfig->lNameServer_2 != 0 )		/* Name Server2 Address Setting ? */
		{

			u32Ret = ETN_AnlyzIpAddr( pTpSetTcpIp->pTpInterfaceConfig->lNameServer_2, 0, 0 );
			if( ( u32Ret & 0xffff0000 ) == 0 )
				return( ETN_TPFAILATTR_VALUE );
		}
	}

	/* Host Name Check */
	if( pTpSetTcpIp->pTpHostName != NULL )
	{
		if( sizeof( pTpSetTcpIp->pTpHostName->abHostName ) < pTpSetTcpIp->pTpHostName->iHostNameLength )
			return( ETN_TPFAILPARAMETER );
	}

	if( pTpSetTcpIp->plControl != NULL )
	{
		if( (*pTpSetTcpIp->plControl & 0xffffffe0L) != 0 )			/* ReserveBit ON ? */
			return( ETN_TPFAILPARAMETER );
		if( (*pTpSetTcpIp->plControl & 0x0000000fL) >= 3 )			/* Startup Configuration >= 3 */
			return( ETN_TPFAILPARAMETER );

		if( ((*pTpSetTcpIp->plControl & 0x0000000fL) == 1 )			/* Startup Configuration = 1 or 2 */
		  || ( (*pTpSetTcpIp->plControl & 0x0000000fL) == 2 )
		  || ( ((*pTpSetTcpIp->plControl >> 4) & 0x00000001L) == 1 ))/* DNS Enable = 1 */
			return( ETN_TPFAILATTR_VALUE );

	}

	/* --------------- Update Data Setting ------------------------------ */

	memset( write_data[ 0 ], 0x00, sizeof( write_data ));

	if( pTpSetTcpIp->pTpInterfaceConfig != NULL )
	{
  		ipAddr.s_addr = pTpSetTcpIp->pTpInterfaceConfig->lIpAddr;
 		strcpy( write_data[ 0 ], inet_ntoa( ipAddr ));	/* IP Addess long Type -> char Type */
 		write_flag[ 0 ] = 1;

		ipAddr.s_addr = pTpSetTcpIp->pTpInterfaceConfig->lSubnetMask;
 		strcpy( write_data[ 1 ], inet_ntoa( ipAddr ));	/* Subnet Mask long Type -> char Type */
 		write_flag[ 1 ] = 1;

		ipAddr.s_addr = pTpSetTcpIp->pTpInterfaceConfig->lGatewayAddr;
 		strcpy( write_data[ 2 ], inet_ntoa( ipAddr ));	/* Default GW long Type -> char Type */
 		write_flag[ 2 ] = 1;

		ipAddr.s_addr = pTpSetTcpIp->pTpInterfaceConfig->lNameServer;
 		strcpy( write_data[ 3 ], inet_ntoa( ipAddr ));	/* Name Server long Type -> char Type */
 		write_flag[ 3 ] = 1;

		ipAddr.s_addr = pTpSetTcpIp->pTpInterfaceConfig->lNameServer_2;
 		strcpy( write_data[ 4 ], inet_ntoa( ipAddr ));	/* Name Server2 long Type -> char Type */
 		write_flag[ 4 ] = 1;

 		strncpy( write_data[ 5 ], pTpSetTcpIp->pTpInterfaceConfig->abDomainName,
 								  pTpSetTcpIp->pTpInterfaceConfig->iDomainNameSize );	/* Domain Name */
 		write_flag[ 5 ] = 1;

	 }

	if( pTpSetTcpIp->pTpHostName != NULL )
	{
 		strncpy( write_data[ 6 ], pTpSetTcpIp->pTpHostName->abHostName,
 								  pTpSetTcpIp->pTpHostName->iHostNameLength );			/* Host Name */
 		write_flag[ 6 ] = 1;
 	}

	if( pTpSetTcpIp->plControl != NULL )
	{
 		sprintf( write_data[ 7 ], "%d", (*pTpSetTcpIp->plControl & 0x0000000fL) );					/* Startup Configuration */
 		write_flag[ 7 ] = 1;

 		sprintf( write_data[ 8 ], "%d", ((*pTpSetTcpIp->plControl >> 4) & 0x0000000fL) ); 			/* DNS Enable */
 		write_flag[ 8 ] = 1;

	}

	/* --------------- Profile Update ------------------------------------------- */

 	for( i = 0; i < 9; i++ )
	{
		if( write_flag[ i ] == 0 )			/* Update Data Nothing */
			continue;

#if PRINT_EXECUTE
		printf( "write_data[ %d ] = %s\n", i, write_data[ i ] );
#endif

		/* マスタファイル、コピーファイル両方へ書き込む */
		returnValue = WritePrivateProfileString(
					IniSetStr[ i ].prevSection,
					IniSetStr[ i ].entry,
					write_data[ i ],
					"/fr0/etc/System.ini"
					);
		returnValue = WritePrivateProfileString(
					IniSetStr[ i ].prevSection,
					IniSetStr[ i ].entry,
					write_data[ i ],
					"/r0/etc/System.ini"
					);
		if( returnValue == 0 )
		{
			printf( "File write Error (FileName : %s)\n", IniSetStr[ i ].Filename );
			break;
		}
	}

	if( returnValue == 0 )
		return( ETN_TPFAIL );
	else
		return( ETN_TPSUCCESS );
}

/*-----------------------------------------------------------------------------------------
** ETN_TCPClearTcpIp()
**-----------------------------------------------------------------------------------------
*/
ETN_TPSTATUSTYPE	ETN_TCPClearTcpIp( void )
{
	return( ETN_TPSUCCESS );
}


/******************************************************************************************
**
** Function (Ethernet link services)
**
*******************************************************************************************
*/
/*-----------------------------------------------------------------------------------------
** ETN_ETHGetConfigStatus()
**-----------------------------------------------------------------------------------------
*/
ETN_ELSTATUSTYPE	ETN_ETHGetConfigStatus( T_ETN_ETHERCONFIG *pElConfigStatus )
{
	unsigned char cMacMin[8] = { 0x00, 0x00, 0x0A, 0x31, 0x00, 0x00, 0x00, 0x3B };
	unsigned char cMacMax[8] = { 0x00, 0x00, 0x0A, 0x31, 0xFF, 0xFF, 0x02, 0x39 };
	unsigned char cMacAdr[8];
	UINT16	 rslt;

	error_code				ec;
	struct LancStat2		exs;
	exs.raw = 0;
	/*
	struct exState_SP91C111		exStatus;
	exs.raw = &exStatus;
	*/

#if PRINT_EXECUTE
	printf( "ETN_ETHGetConfigStatus() Execute\n" );
#endif

	ec = lanc_stat2( &exs );
	if ( ec )
	{
		printf( "lanc_exStatus: return error=%d:%d\n", ec >> 16, ec & 0xFFFF );
		return( ETN_ELFAIL );
	}

#if PRINT_EXECUTE
	else
	{

		printf( "Interface_flags[%08X] Interface Speed=%d\n", exs.IF_flags, exs.IF_speed );
		if ( 0 == (exs.IF_flags & 1) ){
			printf( "Now Link Fail happens. Speed/Duplex-mode may be indeterminate\n" );
		}else
		{

			printf( "Now Link is valid.     Duplex=%s\n"
				,	(exs.IF_flags &  2) ? "Full duplex" : "Half duplex"
			);
		}

		printf( "Nego=%d, MSRR=%s, LHF=%d, reserved=%08X\n"
				,	(exs.IF_flags >> 2) & 7
				,	(exs.IF_flags >> 5) & 1 ? "manu" : "auto"
				,	(exs.IF_flags >> 6) & 1
				,	(exs.IF_flags >> 7) & (((unsigned long)-1)>>7)
		);
		if ( exs.raw )
		{
			printf( "raw is modified to !NULL\n" );
		}
	}
#endif

	pElConfigStatus->lInterfaceSpeed = exs.IF_speed;				/* Link Speed (10, 100, 100 ) */

	pElConfigStatus->lInterfaceFlag = exs.IF_flags & 1;											/* Bit0:Link Status(0:off, 1:on)	*/
	pElConfigStatus->lInterfaceFlag = pElConfigStatus->lInterfaceFlag | (exs.IF_flags & 2);		/* BIT1:Duplex(0:half, 1:full)		*/
	pElConfigStatus->lInterfaceFlag = pElConfigStatus->lInterfaceFlag | (exs.IF_flags & 0x1C);	/* BIT2-4:Negotiation*/

	pElConfigStatus->lInterfaceFlag = pElConfigStatus->lInterfaceFlag | 0x00000020L;				/* BIT5:Manual Setting(1)			*/
	pElConfigStatus->lInterfaceFlag = pElConfigStatus->lInterfaceFlag | 0x00000000L;				/* BIT6:Local Hardware(0) 			*/

	hw_ck_mac( ZHW_MAC_READ, (MACAddress *)cMacAdr, &rslt, (MACAddress *)cMacMin, (MACAddress *)cMacMax );
	memcpy( pElConfigStatus->abEnetAddr, cMacAdr, sizeof( pElConfigStatus->abEnetAddr ));		/* MAC Address */

 	return( ETN_ELSUCCESS );
}

/*----------------------------------------------------------------------------------------
** ETN_ETHGetInterfaceCount()
**
**	 Attention:
**	 When using this function, a correct value is necessary setting though
**	 the Counter values are 0 fixation because it doesn't mount it this time.
**	 When Clear Flag is turning on, not the Counter values but former value is cleared.
**
**----------------------------------------------------------------------------------------
*/
ETN_ELSTATUSTYPE	ETN_ETHGetInterfaceCount( T_ETN_IFCOUNTER *pElInterfaceCountr, ETN_BOOLEAN flag )
{
 	struct
	{
		unsigned long  InOctets;
		unsigned long  InUcastPackets;
		unsigned long  InNUcastPackets;
		unsigned long  InDiscards;
		unsigned long  InErrors;
		unsigned long  InUnknownProtos;
		unsigned long  OutOctets;
		unsigned long  OutUcastPackets;
		unsigned long  OutNUcastPackets;
		unsigned long  OutDiscards;
		unsigned long  OutErrors;
	}	InterfaceCountr;

#if PRINT_EXECUTE
	printf( "ETN_ETHGetInterfaceCount() Execute\n" );
#endif

	InterfaceCountr.InOctets		 = 0;
	InterfaceCountr.InUcastPackets	 = 0;
	InterfaceCountr.InNUcastPackets  = 0;
	InterfaceCountr.InDiscards		 = 0;
	InterfaceCountr.InErrors		 = 0;
	InterfaceCountr.InUnknownProtos  = 0;
	InterfaceCountr.OutOctets		 = 0;
	InterfaceCountr.OutUcastPackets  = 0;
	InterfaceCountr.OutNUcastPackets = 0;
	InterfaceCountr.OutDiscards 	 = 0;
	InterfaceCountr.OutErrors		 = 0;

 	pElInterfaceCountr->lInOctets		  = InterfaceCountr.InOctets ;
	pElInterfaceCountr->lInUcastPackets   = InterfaceCountr.InUcastPackets;
	pElInterfaceCountr->lInNUcastPackets  = InterfaceCountr.InNUcastPackets;
	pElInterfaceCountr->lInDiscards 	  = InterfaceCountr.InDiscards;
	pElInterfaceCountr->lInErrors		  = InterfaceCountr.InErrors;
	pElInterfaceCountr->lInUnknownProtos  = InterfaceCountr.InUnknownProtos;
	pElInterfaceCountr->lOutOctets		  = InterfaceCountr.OutOctets;
	pElInterfaceCountr->lOutUcastPackets  = InterfaceCountr.OutUcastPackets;
	pElInterfaceCountr->lOutNUcastPackets = InterfaceCountr.OutNUcastPackets;
	pElInterfaceCountr->lOutDiscards	  = InterfaceCountr.OutDiscards;
	pElInterfaceCountr->lOutErrors		  = InterfaceCountr.OutErrors;


	if( flag == ETN_TRUE )
	{
		/* Counter Clear  */
		memset( &InterfaceCountr.InOctets, 0, sizeof( InterfaceCountr ));
	}

	return( ETN_ELSUCCESS );
}

/*----------------------------------------------------------------------------------------
** ETN_ETHGetMediaCount()
**
**	 Attention:
**	 When using this function, a correct value is necessary setting though
**	 the Counter values are 0 fixation because it doesn't mount it this time.
**	 When Clear Flag is turning on, not the Counter values but former value is cleared.
**
**----------------------------------------------------------------------------------------
*/
ETN_ELSTATUSTYPE	ETN_ETHGetMediaCount( T_ETN_MEDIACOUNTER *pElMediaCountr, ETN_BOOLEAN flag )
{

   	struct
	{
		unsigned long  AlignmentErrors;
		unsigned long  FcsErrors;
		unsigned long  SingleCollisions;
		unsigned long  MultipleCollisions;
		unsigned long  SqeTestErrors;
		unsigned long  DeferredTransmission;
		unsigned long  LateCollisions;
		unsigned long  ExcessiveCollisions;
		unsigned long  MacTransmitErrors;
		unsigned long  CarrierSenseErrors;
		unsigned long  FrameTooLong;
		unsigned long  MacReceiveErrors;
	}	MediaCountr;


#if PRINT_EXECUTE
	printf( "ETN_ETHGetMediaCount() Execute\n" );
#endif

	MediaCountr.AlignmentErrors 	 = 0;
	MediaCountr.FcsErrors			 = 0;
	MediaCountr.SingleCollisions	 = 0;
	MediaCountr.MultipleCollisions	 = 0;
	MediaCountr.SqeTestErrors		 = 0;
	MediaCountr.DeferredTransmission = 0;
	MediaCountr.LateCollisions		 = 0;
	MediaCountr.ExcessiveCollisions  = 0;
	MediaCountr.MacTransmitErrors	 = 0;
	MediaCountr.CarrierSenseErrors	 = 0;
	MediaCountr.FrameTooLong		 = 0;
	MediaCountr.MacReceiveErrors	 = 0;

	pElMediaCountr->lAlignmentErrors	  = MediaCountr.AlignmentErrors;
	pElMediaCountr->lFcsErrors			  = MediaCountr.FcsErrors;
	pElMediaCountr->lSingleCollisions	  = MediaCountr.SingleCollisions;
	pElMediaCountr->lMultipleCollisions   = MediaCountr.MultipleCollisions;
	pElMediaCountr->lSqeTestErrors		  = MediaCountr.SqeTestErrors;
	pElMediaCountr->lDeferredTransmission = MediaCountr.DeferredTransmission;
	pElMediaCountr->lLateCollisions 	  = MediaCountr.LateCollisions;
	pElMediaCountr->lExcessiveCollisions  = MediaCountr.ExcessiveCollisions;
	pElMediaCountr->lMacTransmitErrors	  = MediaCountr.MacTransmitErrors;
	pElMediaCountr->lCarrierSenseErrors   = MediaCountr.CarrierSenseErrors;
	pElMediaCountr->lFrameTooLong		  = MediaCountr.FrameTooLong;
	pElMediaCountr->lMacReceiveErrors	  = MediaCountr.MacReceiveErrors;


 	if( flag == ETN_TRUE )
	{
		/* Counter Clear  */
		memset( &MediaCountr.AlignmentErrors, 0, sizeof( MediaCountr ));

	}

	return( ETN_ELSUCCESS );
}

/*----------------------------------------------------------------------------------------
** ETN_ELGetInterfaceControl()
**----------------------------------------------------------------------------------------
*/
ETN_ELSTATUSTYPE	ETN_ELGetInterfaceControl( T_ETN_ETHIFCONTROL *pElInterfaceControl )
{
	int returnValue;
	char stringValue[MAX_PATH];

#if PRINT_EXECUTE
	printf( "ETN_ELGetInterfaceControl() Execute\n" );
#endif

   	/*-----read Link Speed from profile-----*/
	returnValue = FgwProfile_getString(
						"LinkSpeed",
						"SetID",
						"0",
						stringValue,
						sizeof(stringValue),
						"ETN.ini"
						);
#if 0
	if( stringValue[ 0 ] == '1' )				/* 10 Base-T Setting */
	{
		pElInterfaceControl->control.BIT.negotiation = 0;	/*	Auto Negotiation (0:disable) */
		pElInterfaceControl->control.BIT.duplex = 1;		/* 0:half, 1:full */
		pElInterfaceControl->forcedSpeed = 10;				/* Speed (10Mbps) */
		return( ETN_ELSUCCESS );
	}
	else if( stringValue[ 0 ] == '0' )			/* Auto Speed Setting */
#endif
	if( ( stringValue[ 0 ] == '0' )|| stringValue[ 0 ] == '1' )			/* Auto Speed Setting */
	{
		pElInterfaceControl->control.BIT.negotiation = 1;	/* Auto Negotiation (1:enable) */
		pElInterfaceControl->control.BIT.duplex = 0;
		pElInterfaceControl->forcedSpeed = 0;
		return( ETN_ELSUCCESS );
	}
	else
		return( ETN_INVALID_ATTR_VALUE );

}

/*----------------------------------------------------------------------------------------
** ETN_ETHSetEtherLink()
**----------------------------------------------------------------------------------------
*/
ETN_ELSTATUSTYPE	ETN_ETHSetEtherLink( T_ETN_SETETHLINK *pElSetEthLink )
{
	char	write_data[2] = { 0 };
	int 	returnValue;


#if PRINT_EXECUTE
	printf( "ETN_ETHSetEtherLink() Execute\n" );
#endif
#if 0
	if(( pElSetEthLink->pElInterfaceControl->control.BIT.negotiation == 0 ) &&
	   ( pElSetEthLink->pElInterfaceControl->control.BIT.duplex == 1 ) &&
	   ( pElSetEthLink->pElInterfaceControl->forcedSpeed == 10 ))
	{
		write_data[ 0 ] = '1';
	}
	else if(( pElSetEthLink->pElInterfaceControl->control.BIT.negotiation == 1 ) &&
#endif
	if(( pElSetEthLink->pElInterfaceControl->control.BIT.negotiation == 1 ) &&
			( pElSetEthLink->pElInterfaceControl->control.BIT.duplex == 0 ) &&
			( pElSetEthLink->pElInterfaceControl->forcedSpeed == 0 ))
	{
		write_data[ 0 ] = '0';
	}
	else if(( pElSetEthLink->pElInterfaceControl->control.BIT.negotiation == 1 ) &&
			( pElSetEthLink->pElInterfaceControl->control.BIT.duplex == 1 ))
	{
		return( ETN_OBJECT_STATE_CONFLICT );
	}
	else if(( pElSetEthLink->pElInterfaceControl->control.BIT.negotiation == 1 ) &&
			( pElSetEthLink->pElInterfaceControl->forcedSpeed == 10 ))
	{
		return( ETN_OBJECT_STATE_CONFLICT );
	}
	else if(( pElSetEthLink->pElInterfaceControl->control.BIT.negotiation == 1 ) &&
			( pElSetEthLink->pElInterfaceControl->forcedSpeed == 100 ))
	{
		return( ETN_OBJECT_STATE_CONFLICT );
	}

	if( write_data[ 0 ]  == 0x00 )
			return( ETN_INVALID_ATTR_VALUE );

	/* --------------- Profile Update ------------------------------------------- */
	/* 書き込みのみマスタファイルへ書き込むように変更 */
	returnValue = WritePrivateProfileString(
						"LinkSpeed",
						"SetID",
						write_data,
						"/fr0/etc/ETN.ini"
						);
	returnValue = WritePrivateProfileString(
						"LinkSpeed",
						"SetID",
						write_data,
						"/r0/etc/ETN.ini"
						);
		if( returnValue == 0 )
		{
			printf( "File write Error (FileName : ETN.ini )\n" );
			return( ETN_ELFAIL );
		}

	return( ETN_ELSUCCESS );
}

/*-----------------------------------------------------------------------------------------
** ETN_ETHClearEtherLink()
**----------------------------------------------------------------------------------------
*/
ETN_ELSTATUSTYPE	ETN_ETHClearEtherLink( void )
{
 	return( ETN_ELSUCCESS );
}

#if 0
/*****************************************************************************************
**
** Function (Ethernet realtime driver services)
**
******************************************************************************************
*/
/*----------------------------------------------------------------------------------------
** ETN_ETHGetExtConfig()
**----------------------------------------------------------------------------------------
*/
ETN_ECSTATUSTYPE	ETN_ETHGetExtConfig( T_ETN_ETHEXTCONFIG *pEdConfigSpec )
{
	return( ETN_ECFAIL );
}

/*----------------------------------------------------------------------------------------
** ETN_ETHExtSetConfigSpec()
**----------------------------------------------------------------------------------------
*/
ETN_ECSTATUSTYPE	ETN_ETHExtSetConfigSpec( void )
{
	return( ETN_ECFAIL );
}

/*----------------------------------------------------------------------------------------
** ETN_ETHExtClearConfigSpec()
**----------------------------------------------------------------------------------------
*/
ETN_ECSTATUSTYPE	ETN_ETHExtClearConfigSpec( void )
{
	return( ETN_ECFAIL );
}
#endif
