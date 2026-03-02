/** @file
	@brief iniファイル読出し用定数
*/
#ifndef __MYPROFILE_H__
#define __MYPROFILE_H__

#include <FgwConfig.h>

#define		cFGWPROFILE_MESSAGELOGENTRY	"FgwMsgLog"		//TODO:linux

char  const ComuProfileFile[] 	= "FinsGateway.ini";				// FgwApt.ini
char const EtnSection[] 	= "Ethernet";
char const ComuSection[] 	= "Com";
char const TimeOutEntry[]	= "TimeOut";

char  const PrioritySection[]	= cFGWPROFILE_PRIORITYSECTION;		// Priority
char  const ScheduleSection[]	= cFGWPROFILE_SCHEDULESECTION;		// Schedule 		
char  const SubProfileEntry[]	= cFGWPROFILE_SUBPROFILEENTRY;		// "SubProfile" ex: SubProfile=ETN.ini
char  const EnableLogEntry[]	= cFGWPROFILE_MESSAGELOGENTRY;      // "MessageLog"	ex: MessageLog=True
char  const UnitIdSection[]			= cPROFILE_UNITID;					// UnitID
char  const NetAddrTableSection[]   = cFGWMSGPROFILE_ROUTETABLESECTION; // RouteTable
char  const NetAddrTableEntry[]    	= cFGWMSGPROFILE_LOCALNETWORKS;		// "LocalNetworks" , key is ComuUnitId

char  const ProfileFile[]	= "Hosttable.ini";					// No definition for hosttable found
char  const HostSection[]	= "HOST%d";							// Host%d
char  const NameEntry[]		= "HostName";
char  const NumberEntry[]	= "HostNumber";
char  const TypeEntry[]		= "HostType";
char  const ProtocolTypeEntry[]	= "Protocol";
char  const HostCountSection[]= "Hosts";
char  const HostCountEntry[]  = "Hosts";

char  const NetAddrEntry[]	= "NetAddr";
char  const NodeAddrEntry[]	= "NodeAddr";
char  const UnitAddrEntry[]	= "UnitAddr"; 
char  const IpAddrEntry[]	= "IpAddress";
char  const TCPPortEntry[]	= "TcpPortNumber";
char  const TCPKeepAliveEntry[]	= "TcpKeepAliveTime";
char  const TcpConnWaitTimeEntry[] = "TcpConnectionWaitTime";

char  const FinsSection[]	= "FINS";
char  const NodeIDEntry[]	= "NodeID"; 	

char  const TCPSection[]	= "TCP";
char  const TCPSendBufferSizeEntry[]= "TCPSendBufferSize";
char  const TCPRecvBufferSizeEntry[]= "TCPRecvBufferSize";

// Temporary ... for test only	[IpTable] IpTable=(6, 192.168.100.23)(7, 192.168.100.24)
char  const IpTableSection[] 	= "IpTable";
char  const IpTableEntry[]   	= "IpTable";

#endif //__MYPROFILE_H__
