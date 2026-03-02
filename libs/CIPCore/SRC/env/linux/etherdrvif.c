/************************************************************************************/
/*					(C) Copyright OMRON Corporation 2007					*/
/*							 All rights reserved.							 	*/
/************************************************************************************/

/************************************************************************************/
/*																					*/
/*	 File Name : EtherDrvIF.c 													*/
/*																					*/
/*	 Purpose   : Ethernet Driver I/F											*/
/*																					*/
/*	 Note	   :																	*/
/*																					*/
/************************************************************************************/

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
#include <string.h>

#include "CiComm.h"
#include "eusvc.h"

#include <netdb.h>
#include <FgwGenlib.h>		/*FgwProfile*/
#include <FgwProfile.h>	/*FgwProfile_getString*/

#include <apthwchk.h>
#include <lanc_stat2.h>

/*----------------------------------*/
/*			Define					*/
/*----------------------------------*/

/* for debug */
#define PRINT_EXECUTE		444

#define	SYS_INI	"System.ini"
#define	CIP_INI	"CIPCore.ini"

//		<arpa/inet.h>
extern char *inet_ntoa (struct in_addr __in);
extern in_addr_t inet_addr (const char *__cp);

/*----------------------------------*/
/*			Struct Type			*/
/*----------------------------------*/

typedef struct IniStrType
{
	char	*prevSection;		/* Section		*/
	char	*entry;			/* Entry 		*/
	char	*defaultStr;		/* Default 		*/
	char	*Filename;		/* File Name 	*/
} IniStrType;

//====================================================
// [NSV3 Porting] <required declarations for porting>
//====================================================

typedef struct {
	uint8_t  macAddress[6];
	uint16_t macSum;		// MAC check sum
} NSV3MacInfo;

extern void readNSV3MacInfo( NSV3MacInfo *info );

error_code	lanc_stat2( struct LancStat2*	exs )
{
//====================================================
// [NSV3 Porting] <Porting done to get speed, duplex, link status and setting negotiation status bits of interface flag>
//====================================================
#ifdef NB_V1//暫定対応:要素数不足のため
	char str[16]={0};
#else
	char str[10]={0};
#endif

	FILE *fp = NULL;
	exs->IF_flags=0;
//[NSV3 Porting]: Getting link status from dmesg utility
		system("dmesg | grep eth0 | grep Up | awk '{print $8}' > /tmp/.lanc_stat");
		fp=fopen("/tmp/.lanc_stat","r");
		if(fp == NULL)
		{
			return 1;
		}
		fread(str,1,5,fp);
		fclose(fp);
		if(strstr(str,"Up"))
			exs->IF_flags=0x01;				//[NSV3 Porting]:set 1st bit to 1 if link is up

//[NSV3 Porting]: Getting speed and duplex mode from dmesg utility
		fp = NULL;
		system("dmesg | grep eth0 | grep Up | awk '{print $10}' > /tmp/.tmp_stat");
		system("tail -1 /tmp/.tmp_stat > /tmp/.lanc_stat");
		fp=fopen("/tmp/.lanc_stat","r");
		if(fp == NULL)
		{
			return 1;
		}
		fread(str,1,15,fp);
		fclose(fp);
		if(strstr(str,"Full"))
			exs->IF_flags |= 0x02;			//[NSV3 Porting]: set 2nd bit to 1 if full duplex mode
		else if(strstr(str,"Half"))
			exs->IF_flags &= ~(0x2);
		char *substr=strstr(str,"Mbps");
		if(substr)
			substr[0]='\0';
		exs->IF_speed=atoi(str);

		exs->IF_flags |= 0x0C;		//[NSV3 Porting]: Hardcoded value for negotiation status: 3
	return		0;
}

error_code hw_ck_mac( u_int16 md, MACAddress * adr, u_int16 * rslt ,
						MACAddress *min, MACAddress *max)
{

	//====================================================
	// [NSV3 Porting] <assigning the MAC Address obtained from API call to the concerned variables>
	//====================================================
	NSV3MacInfo info;
	readNSV3MacInfo( &info );
	adr->byte0 = info.macAddress[5];
	adr->byte1 = info.macAddress[4];
	adr->byte2 = info.macAddress[3];
	adr->byte3 = info.macAddress[2];
	adr->byte4 = info.macAddress[1];
	adr->byte5 = info.macAddress[0];
	return		0;
}

/* ----------------------------------------------------------------------------------
**			IP Address Check
** ----------------------------------------------------------------------------------*/
unsigned long ETN_AnlyzIpAddr(unsigned long u32Ip, unsigned long u32Mask, int iFlg)
{
	unsigned long	u32Ret;
	unsigned long	u32Host;
	unsigned long	u32Netmask;
//========================================================================
// [NSV3 Porting] Required for Ip address to be available
//========================================================================
//	if((u32Ip & 0xff000000UL) == 0x00000000UL)			/* Class A Network Bit = 0 */	/*OS9000 code*/
	if((u32Ip & 0x000000ffUL) == 0x00000000UL)			/* Class A Network Bit = 0 */	/*NSV3 Porting*/
	{
		u32Ret = ETN_UTILIPINVIP;
	}
//	else if((u32Ip & 0xff000000UL) == 0x7f000000UL)		/* loop back Address ? */	/*OS9000 code*/
	else if((u32Ip & 0x000000ffUL) == 0x0000007fUL)		/* loop back Address ? */	/*NSV3 Porting*/
	{
		u32Ret = ETN_UTILIPINVIP;
	}
	else if((u32Mask == 0xffffffffUL) && iFlg)			/* Network Mask All 1 */
	{
		u32Ret = ETN_UTILIPINVMS;
	}
//	else if((u32Ip & 0x80000000UL) == 0x00000000UL)		/* Class A IP Address */	/*OS9000 code*/
	else if((u32Ip & 0x00000080UL) == 0x00000000UL)		/* Class A IP Address */	/*NSV3 Porting*/
	{
		u32Ret	   = ETN_UTILIPCLSA;
//		u32Netmask = 0xff000000UL;	/*OS9000 code*/
		u32Netmask = 0x000000ffUL;	/*NSV3 Porting*/
	}
//	else if((u32Ip & 0xc0000000UL) == 0x80000000UL)		/* Class B IP Address */	/*OS9000 code*/
	else if((u32Ip & 0x000000c0UL) == 0x00000080UL)		/* Class B IP Address */	/*NSV3 Porting*/
	{
		u32Ret	   = ETN_UTILIPCLSB;
//		u32Netmask = 0xffff0000UL;	/*OS9000 code*/
		u32Netmask = 0x0000ffffUL;	/*NSV3 Porting*/
	}
//	else if((u32Ip & 0xe0000000UL) == 0xc0000000UL)		/* Class C IP Address */	/*OS9000 code*/
	else if((u32Ip & 0x000000e0UL) == 0x000000c0UL)		/* Class C IP Address */	/*NSV3 Porting*/
	{
		u32Ret	   = ETN_UTILIPCLSC;
//		u32Netmask = 0xffffff00UL;	/*OS9000 code*/
		u32Netmask = 0x00ffffffUL;	/*NSV3 Porting*/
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
****************************************************************************************/

/*-------------------------------------------------------------------------------------
** ETN_TCPGetCofigStatus()
**-------------------------------------------------------------------------------------
*/

//=============================================================================
// [NSV3 Porting] <Support to detect Interface change>
//Configuration Capability ,added BIT6=1: configration change  requires reset
//Configuration Status ,added BIT5=1:Interface Configuration pending
//=============================================================================
ETN_TPSTATUSTYPE	ETN_TCPGetConfigStatus( T_ETN_TPCONFIGSTATUS *pTpConfigStatus,BOOL interface_change )
{

#if PRINT_EXECUTE
	printf( "ETN_TCPGetConfigStatus() Execute\n" );
#endif
	if(interface_change == 1)
	{
		pTpConfigStatus->lStatus =	   0x00000021L;/* Configuration Status (1:Attibute Enable ),BIT5=1:Interface Configuration Pendinding*/

	}
	else{
   	pTpConfigStatus->lStatus =	   0x00000001L;		/* Configuration Status (1:Attibute Enable )	*/
	}

	pTpConfigStatus->lCapability = 0x00000050L;	/* Configuration Capability (Bit4=1:Configuration Settable,Bit6=1:configration change  requires reset)	*/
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
	char stringValue[MAX_PATH];

	char read_data[ 3 ][ 10 ] = { 0 };
	int	i;

	IniStrType IniGetStr[ 3 ] =
	{
		{ "TCPIPInterface" ,  "StartupConfiguration" ,	"0" , CIP_INI },
		{ "TCPIPInterface" ,  "DNSEnable" , 				"0" , CIP_INI },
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
		FgwProfile_getString(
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

//======================================================================
// [NSV3 Porting] : Function to get the timeout value
//======================================================================
ETN_TPSTATUSTYPE	ETN_TCPGetEncapTimeout( UINT16 *pTpEncapTimeout )
{
	char stringValue[MAX_PATH];
	

	char read_data[ 2 ][ 10 ] = { 0 };
	int	i;

	IniStrType IniGetStr[ 2 ] =
	{
		{ "TCPIPInterface" ,  "EncapTimeout" ,	"" , CIP_INI },
		{ "END"  , "" ,   ""   ,  ""  }
	};

#if PRINT_EXECUTE
	printf( "ETN_TCPGetEncapTimeout() Execute\n" );
#endif

 	for( i = 0; i < 2; i++ )
	{
		if( strcmp( IniGetStr[ i ].prevSection, "END" ) == 0 )
			break;

		/* --------------  Profile Read ----------------------------------- */
		FgwProfile_getString(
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

 	(*pTpEncapTimeout) = atoi( read_data[ 0 ] );

	return( ETN_TPSUCCESS );
}
/*-----------------------------------------------------------------------------------------
** ETN_TCPGetInterfaceConfig()
**-----------------------------------------------------------------------------------------
*/
ETN_TPSTATUSTYPE	ETN_TCPGetInterfaceConfig( T_ETN_INTERFACECONFIG *pTpInterfaceConfig )
{
	char stringValue[MAX_PATH];
	char read_data[ 10 ][ 49 ] = { 0 };
	int	 check_flag = 0;
	int	 i;
	unsigned long	u32Ret;
	unsigned long	u32Class;



	IniStrType IniGetStr[ 7 ] =
	{
		{ "Ethernet" ,		  "IPAddress" ,   "0.0.0.0"  ,	SYS_INI  },
		{ "Ethernet" ,		  "SubnetMask" ,  "0.0.0.0"  ,	SYS_INI  },
		{ "Ethernet" ,		  "IPRouter" ,	  "0.0.0.0"  ,	SYS_INI  },

		{ "TCPIPInterface" ,  "NameServer" ,  "0.0.0.0"  ,	CIP_INI },
		{ "TCPIPInterface" ,  "NameServer2" , "0.0.0.0"  ,	CIP_INI },
		{ "TCPIPInterface" ,  "DomainName" ,  "" ,				CIP_INI },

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

		FgwProfile_getString(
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
 
	pTpInterfaceConfig->lIpAddr =		inet_addr( read_data[ 0 ] );							 
	pTpInterfaceConfig->lSubnetMask  =	inet_addr( read_data[ 1 ] );							
	pTpInterfaceConfig->lGatewayAddr =	inet_addr( read_data[ 2 ] );	/* Gateway Address 	*/
	pTpInterfaceConfig->lNameServer  =	inet_addr( read_data[ 3 ] );	/* Name Server		*/
	pTpInterfaceConfig->lNameServer_2 = inet_addr( read_data[ 4 ] );	/* Name Server 2   	*/
	pTpInterfaceConfig->iDomainNameSize =  strlen( read_data[ 5 ] );	/* Domain Name Size	*/
	strncpy( (char*)pTpInterfaceConfig->abDomainName,	   read_data[ 5 ], pTpInterfaceConfig->iDomainNameSize ); 	/* Domain Name		*/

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
	char stringValue[MAX_PATH];
	char cHostName[65] = { 0 };

#if PRINT_EXECUTE
	printf( "ETN_TCPGetHostName() Execute\n" );
#endif

   	/*-----read Host Name from profile-----*/
	FgwProfile_getString(
						"TCPIPInterface",
						"HostName",
						"",
						stringValue,
						sizeof(stringValue),
						CIP_INI
						);

	strncpy( cHostName, stringValue, ( sizeof( cHostName ) - 1 ) );

	pTpHostName->iHostNameLength = strlen( cHostName );		/* Host Name Size */
	strncpy( (char*)(pTpHostName->abHostName), cHostName, pTpHostName->iHostNameLength );		/* Host Name	*/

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
	IniStrType IniSetStr[ 9 ] =
	{
		{ "Ethernet" ,		  "IPAddress" , 			"" ,   "/fr0/etc/System.ini"  },
		{ "Ethernet" ,		  "SubnetMask" ,			"" ,   "/fr0/etc/System.ini"  },
		{ "Ethernet" ,		  "IPRouter" ,				"" ,   "/fr0/etc/System.ini"  },

		{ "TCPIPInterface" ,  "NameServer" ,				"" ,   CIP_INI },
		{ "TCPIPInterface" ,  "NameServer2" ,				"" ,   CIP_INI },
		{ "TCPIPInterface" ,  "DomainName" ,				"" ,   CIP_INI },
		{ "TCPIPInterface" ,  "HostName" ,					"" ,   CIP_INI },
		{ "TCPIPInterface" ,  "StartupConfiguration" ,	"" ,   CIP_INI },
		{ "TCPIPInterface" ,  "DNSEnable" , 				"" ,   CIP_INI }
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

 		strncpy( write_data[ 5 ], (char*)( pTpSetTcpIp->pTpInterfaceConfig->abDomainName ),
 								  pTpSetTcpIp->pTpInterfaceConfig->iDomainNameSize );	/* Domain Name */
 		write_flag[ 5 ] = 1;

	 }

	if( pTpSetTcpIp->pTpHostName != NULL )
	{
 		strncpy( write_data[ 6 ], (char*)( pTpSetTcpIp->pTpHostName->abHostName ),
 								  pTpSetTcpIp->pTpHostName->iHostNameLength );			/* Host Name */
 		write_flag[ 6 ] = 1;
 	}

	if( pTpSetTcpIp->plControl != NULL )
	{
 		sprintf( write_data[ 7 ], "%ld", (*pTpSetTcpIp->plControl & 0x0000000fL) );					/* Startup Configuration */
 		write_flag[ 7 ] = 1;

 		sprintf( write_data[ 8 ], "%ld", ((*pTpSetTcpIp->plControl >> 4) & 0x0000000fL) ); 			/* DNS Enable */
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

		/* マスタファイル、コピーファイル両方へ書き込む *///NSV3 Porting :: dummy code to prevent Ip Address change
		
		returnValue = WritePrivateProfileString(
					IniSetStr[ i ].prevSection,
					IniSetStr[ i ].entry,
					write_data[ i ],
					IniSetStr[ i ].Filename  
					);
			

		if( returnValue == 0 )
		{
			printf( "File write Error (FileName : %s)\n", IniSetStr[ i ].Filename );
			break;
		}
	}
//======================================================================
// [NSV3 Porting] : Synchronize cached writes to persistent storage
//======================================================================
	sync();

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

//======================================================================
// [NSV3 Porting] : Function to set the timeout value in non-volatile memory
//======================================================================
ETN_TPSTATUSTYPE	ETN_TCPSetEncapTimeout( UINT16 *pTpEncapTimeout )
{
	IniStrType IniSetStr[ 1 ] =
	{
		{ "TCPIPInterface" ,  "EncapTimeout" ,				"" ,   CIP_INI },
	};

	char	write_data[ 1 ][ 65 ] = { 0 };
	int		write_flag[ 1 ] = { 0 };
	int 	returnValue;
	int		i;

	unsigned long	u32Ret;
	unsigned long	u32Class;
	FILE *fp;

#if PRINT_EXECUTE
	printf( "ETN_TCPSetEncapTimeout() Execute\n" );
#endif

	if(pTpEncapTimeout != NULL )
	{
		/* Encapsulation Inactivity Timeout Check */
		if(*pTpEncapTimeout < 0)
			return( ETN_TPFAILATTR_VALUE );
		else if(*pTpEncapTimeout > 3600)	// range check
		{
			return( ETN_TPFAILATTR_VALUE );
		}

	}

	/* --------------- Update Data Setting ------------------------------ */

	memset( write_data[ 0 ], 0x00, sizeof( write_data ));

	if( pTpEncapTimeout != NULL )
	{
 		sprintf( write_data[ 0 ], "%d", (*pTpEncapTimeout) );
 		write_flag[ 0 ] = 1;
	}

	/* --------------- Profile Update ------------------------------------------- */

 	for( i = 0; i < 1; i++ )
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
					"/fr0/etc/CIPCore.ini"
					);
		WritePrivateProfileString(
				IniSetStr[ i ].prevSection,
				IniSetStr[ i ].entry,
				write_data[ i ],
				"/r0/etc/CIPCore.ini"
		);
		sync();
		system("/fr0/fgw/tcp_keepalive_time.sh");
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
		printf( "lanc_exStatus: return error=%lu:%lu\n", ec >> 16, ec & 0xFFFF );
		return( ETN_ELFAIL );
	}

#if PRINT_EXECUTE
	else
	{
		printf( "Interface_flags[%08lX] Interface Speed=%lu\n", exs.IF_flags, exs.IF_speed );
		if ( 0 == (exs.IF_flags & 1) ){
			printf( "Now Link Fail happens. Speed/Duplex-mode may be indeterminate\n" );
		}else
		{
			printf( "Now Link is valid.     Duplex=%s\n"
				,	(exs.IF_flags &  2) ? "Full duplex" : "Half duplex"
			);
		}

		printf( "Nego=%ld, MSRR=%s, LHF=%ld, reserved=%08lX\n"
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
	char stringValue[MAX_PATH];

#if PRINT_EXECUTE
	printf( "ETN_ELGetInterfaceControl() Execute\n" );
#endif

   	/*-----read Link Speed from profile-----*/
	FgwProfile_getString(
						"LinkSpeed",
						"SetID",
						"0",
						stringValue,
						sizeof(stringValue),
						"/fr0/etc/ETN.ini"		//NSV3 Porting: Correct path of file in NSV3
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

