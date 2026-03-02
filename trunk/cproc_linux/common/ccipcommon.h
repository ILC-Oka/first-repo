#ifndef  __CICOMMON_H__
#define  __CICOMMON_H__


#include "CprocCommonInclude.h"

#define	CCIP_DEBUG 0
#define CCIPPORT_DEBUG 0

inline void noPrintf(...){}
inline void cipDebugDump( char* msg, int size )
{
	if( size <= 0 ){
		return;
	}
	printf("-Dump size = [%d]-----------------", size);
	for( int i=0; i < size ; i++ )
	{
		if( i%10 == 0 )printf("\n");
		printf("%02x ", (unsigned char)msg[i] );
	}
	printf("\n");
	printf("-----------------------------------\n");
	return;
}

inline void cipDebugDumpWORD( unsigned short* msg, int size )
{
	if( size <= 0 ){
		return;
	}
	printf("-Dump size = [%d]-----------------", size);
	for( int i=0; i < size ; i++ )
	{
		if( i%5 == 0 )printf("\n");
		printf("%04x ", msg[i] );
	}
	printf("\n");
	printf("-----------------------------------\n");
	return;
}
#if CCIP_DEBUG
	#define CIP_DEBUG_PRINT		printf("%04d:", _procid), printf
	#define CIP_DEBUG_DUMP		cipDebugDump
#else
	#define CIP_DEBUG_PRINT		noPrintf
	#define CIP_DEBUG_DUMP		noPrintf
#endif

#if CCIPPORT_DEBUG
	#define CIPPORT_DEBUG_PRINT		printf
	#define CIPPORT_DEBUG_DUMP		cipDebugDump
	#define CIPPORT_DEBUG_DUMPWORD	cipDebugDumpWORD
#else
	#define CIPPORT_DEBUG_PRINT		noPrintf
	#define CIPPORT_DEBUG_DUMP		noPrintf
	#define CIPPORT_DEBUG_DUMPWORD	noPrintf
#endif

//-------------------------------------------------------
// ???N?G?X?g?w?Og?p
//-------------------------------------------------------
#define CIP_ADDRESS_OFFSET	4
#define CIP_ADDRESS_SIZE	6	//CIP????A?h???X??6?o?C?g	(bit ID LL LH HL HH)
#define FINS_ADDRESS_SIZE	4	//FINS????A?h???X??4?o?C?g	(ID bit oH oL)

//-------------------------------------------------------
// NEX—pƒAƒNƒZƒXƒL[
//-------------------------------------------------------
#define CIP_ACCESSKEY_SIZE	10	//CIPƒAƒNƒZƒXƒL[‚Í10ƒoƒCƒg	(Žw’è•û–@,ƒAƒhƒŒƒX(LL LH HL HH), BitOffset(LL LH HL HH), Reserved)
#define CIP_ACCESSKEY_DATATYPE_SIZE		(CIP_ACCESSKEY_SIZE + 2)	//CIPƒAƒNƒZƒXƒL[‚Æ•Ï”‚ÌŒ^î•ñ‚ð•t‰Á‚µ‚½ƒTƒCƒY
#define CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE		(CIP_ACCESSKEY_DATATYPE_SIZE + 4)	//CIPƒAƒNƒZƒXƒL[‚Æ•Ï”‚ÌŒ^î•ñ‚Æ•Ï”‚Ì—v‘f”‚ð•t‰Á‚µ‚½ƒTƒCƒY

#define CIP_ACCESSKEY_BIT_OFFSET_PLACE	(CIP_ACCESSKEY_SIZE - 5)
#define NJ_BIT_PLACE (CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE - 1)
//-------------------------------------------------------
// ?|?[?g?w?Og?p
//-------------------------------------------------------
// CIPCORE?~??[?J???G???[???X?|???X
#define CIPCORE_LOCALERRORSIZE		6


//-------------------------------------------------------
// ???M???b?Z?[?W??
//-------------------------------------------------------
#define CIP_LARGEFORWORD_MAXSIZE		1994
#define CIP_UCMM_MAXSIZE				500


//?G???[?R?[?h
const int CIP_PORT_OK = 0;			 	 	///< ????
const int CIP_MESSAGEPARAM_ERROR = -1; 	 	///< MessageParam?n???h???"??l????(??M?????)
const int CIP_INITIAL_ERROR 	= -2; 	 	///< CIP???????G???[
const int CIP_OPEN_ERROR 		= -3;		///< CIP?I?[?v???G???[
const int CIP_CLOSE_ERROR 		= -4; 		///< CIP?I?[?v???G???[
const int CIP_SEND_ERROR 		= -5;		///< CIP?R?}???h???M?G???[
const int CIP_RECEIVE_ERROR 	= -6;  		///< CIP?R?}???h??M?G???[
const int CIP_ROUTEPATH_ERROR 	= -7;  		///< ???[?g?p?X?G???[
const int CIP_UNOFFICIAL_USE = -2048;		///< ?I?u?W?F?N?g??s?????p

//-------------------------------------------------------
// CIP?G???[?R?[?h
//-------------------------------------------------------
#define CIPCORE_LOCALERROR				0xFF
#define DATA_BYTE_SIZE_ERRID			0x80

const unsigned char PARAMETER_ERROR_ACCESSKEY[]			= {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};//ƒAƒNƒZƒXƒGƒ‰?[‚É‚·‚éƒAƒhƒŒƒX

const unsigned char CIP_NOMAL_RESPCODE[] 				= { 0x00, 0x00 };					//?³?í?I—¹
const unsigned char CIP_TIMEOUT_ERROR_RESPCODE[]		= { 0x01, 0x01 };					//ƒ^ƒCƒ€ƒAƒEƒgƒGƒ‰?[
const unsigned char CIP_INVALID_ERROR_RESPCODE1[]		= { 0x1F, 0x02, 0x01, 0x01 };		//”ÍˆÍŠOƒGƒ‰?[ƒR?[ƒh/?‘?ž‚Ý•s‰Â(GetMemory) Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.
const unsigned char CIP_INVALID_ERROR_RESPCODE2[]		= { 0x1F, 0x02, 0x02, 0x01 };		//”ÍˆÍŠOƒGƒ‰?[ƒR?[ƒh/?‘?ž‚Ý•s‰Â(SetMemory) Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.
const unsigned char CIP_INVALID_ERROR_RESPCODE4[]		= { 0x1F, 0x02, 0x04, 0x01 };		//”ÍˆÍŠOƒGƒ‰?[ƒR?[ƒh/?‘?ž‚Ý•s‰Â(GetMemoryMultiple) Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.
const unsigned char CIP_TAGREVISION_ERROR_RESPCODE[]	= { 0x0C, 0x00 };					//TAGDB•sˆê’vƒGƒ‰?[
const unsigned char CIP_TAGDOWNLOAD_ERROR_RESPCODE[]	= { 0x0C, 0x01, 0x10, 0x80 };		//ƒzƒXƒg?Ý’è•Ï?X’†ƒGƒ‰?[
const unsigned char CIP_COREDIRECT_ERROR_RESPCODE[]		= { CIPCORE_LOCALERROR };			//CIPCORE DirectƒGƒ‰?[ƒR?[ƒh
const unsigned char CIP_PARAMETER_ERROR_RESPCODE[]		= { 0x20, 0x01 };					//ƒpƒ‰ƒ??[ƒ^ƒGƒ‰?[
const unsigned char CIP_SUBRANGE_ERROR_RESPCODE[]		= { 0x20, 0x01, 0x28, 0x80 };		//ƒTƒuƒŒƒ“ƒW”ÍˆÍŠOƒGƒ‰?[

const unsigned char CIP_TIMEOUT_RESPCODE[]				= { 0x01, 0x01, 0x02, 0x03 };
const unsigned char CIP_DUPLICATE_RESPCODE[]			= { 0x01, 0x01, 0x00, 0x01 };			   //Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.(CIP_PORT_OPEN_ERROR)
const unsigned char CIP_LOCALTIMEOUT_RESPCODE1[]		= { CIPCORE_LOCALERROR, 0x01, 0x05, 0x21 };//Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.(CIP_SEND_ERROR)
const unsigned char CIP_LOCALTIMEOUT_RESPCODE2[]		= { CIPCORE_LOCALERROR, 0x01, 0x05, 0x60 };//Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.(CIP_RECEIVE_ERROR)
const unsigned char CIP_LOCALTIMEOUT_RESPCODE3[]		= { CIPCORE_LOCALERROR, 0x01, 0x04, 0x0D };//Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.(CIP_PORT_OPEN_ERROR)

const unsigned char CIP_NETCONFIG_RESET_RESPCODE[]		= { 0x0C, 0x01, 0x11, 0x80 };		//NetworkConfigurator‚©‚ç‚Ìƒ_ƒEƒ“ƒ??[ƒh?^ƒŠƒZƒbƒg’†
const unsigned char CIP_POWERDOWN_PROCESS_RESPCODE[]	= { 0x0C, 0x01, 0x20, 0x80 };		//“dŒ¹OFF?ˆ—?’†

//[NSV840] NEX-NJ‘Î‰ž ‘—?M?EŽó?Mƒoƒbƒtƒ@ŠÔ‚Ì“Ç?o‚µƒoƒCƒgƒTƒCƒYƒGƒ‰?[
const unsigned char CIP_DATABYTESIZE_ERROR_RESPCODE[]	= { CIPCORE_LOCALERROR, 0x01, DATA_BYTE_SIZE_ERRID, DATA_BYTE_SIZE_ERRID };//Additional Error [2]: L [3]: H ‚Æ‚µ‚Ä•À‚×‚Ä‚¢‚é.

// Response HeaderOffset
#define HEADEROFFSET_CIPRESPONSE		4

//[NSV840] NEX-NJ‘Î‰ž
#define VALUEOFFSET_CIPRESPONSE		(HEADEROFFSET_CIPRESPONSE + 2 + 2)
#define CIPRESPONSE_DATABYTESIZE	2
#define CIPRESPONSE_DATASIZE		2

// CIP Error OffsetPosition  
#define ERROROFFSET_CIPRESPONSE			2


//DataType
#define CIP_DATATYPECODE_TIMER			0x01
#define CIP_DATATYPECODE_COUNTER		0x02
#define CIP_DATATYPECODE_CHANNEL		0x03
#define CIP_DATATYPECODE_UINTBCD		0x04
#define CIP_DATATYPECODE_UDINTBCD		0x05
#define CIP_DATATYPECODE_ULINTBCD		0x06
#define CIP_DATATYPECODE_CJSTRING		0x07
#define CIP_DATATYPECODE_BOOL			0xC1
#define CIP_DATATYPECODE_SINT			0xC2
#define CIP_DATATYPECODE_INT			0xC3
#define CIP_DATATYPECODE_DINT			0xC4
#define CIP_DATATYPECODE_LINT			0xC5
#define CIP_DATATYPECODE_USINT			0xC6
#define CIP_DATATYPECODE_UINT			0xC7
#define CIP_DATATYPECODE_UDINT			0xC8
#define CIP_DATATYPECODE_ULINT			0xC9
#define CIP_DATATYPECODE_REAL			0xCA
#define CIP_DATATYPECODE_LREAL			0xCB
#define CIP_DATATYPECODE_STIME			0xCC
#define CIP_DATATYPECODE_DATE			0xCD
#define CIP_DATATYPECODE_TIME_OF_DAY	0xCE
#define CIP_DATATYPECODE_DATE_AND_TIME	0xCF
#define CIP_DATATYPECODE_STRING			0xD0
#define CIP_DATATYPECODE_BYTE			0xD1
#define CIP_DATATYPECODE_WORD			0xD2
#define CIP_DATATYPECODE_DWORD			0xD3
#define CIP_DATATYPECODE_LWORD			0xD4
#define CIP_DATATYPECODE_STRING2		0xD5
#define CIP_DATATYPECODE_FTIME			0xD6
#define CIP_DATATYPECODE_LTIME			0xD7
#define CIP_DATATYPECODE_ITIME			0xD8
#define CIP_DATATYPECODE_STRINGN		0xD9
#define CIP_DATATYPECODE_SHORT_STRING	0xDA
#define CIP_DATATYPECODE_TIME			0xDB
#define CIP_DATATYPECODE_EPATH			0xDC
#define CIP_DATATYPECODE_ENGUNIT		0xDD
#define CIP_DATATYPECODE_STRUCT_SHORT	0xA0
#define CIP_DATATYPECODE_STRUCT			0xA2
#define CIP_DATATYPECODE_ARRAY			0xA3

//1stNEX‚Å‚Í“úŽžŒ^‚ðOC Specific‚ÌŒ^‚É•Ï?X
#define CIP_DATATYPECODE_NJDATE			0x08
#define CIP_DATATYPECODE_NJTIME			0x09
#define CIP_DATATYPECODE_NJDATE_AND_TIME	0x0A
#define CIP_DATATYPECODE_NJTIME_OF_DAY	0x0B
#define CIP_DATATYPECODE_ILLEGAL		0xFF

//?G???[?R?[?h(General Status Codes)			//????ACIP?d?l????B-1 General Status Codes???m?F????B
#define CIP_RET_SUCCESS								0x00	
#define CIP_ERR_CONNECTION_FAILURE					0x01	
#define CIP_ERR_RESOURCE_UNVALIABLE					0x02	
#define CIP_ERR_INVALID_PARAMETER_VALUE				0x03	
#define CIP_ERR_PATH_SEGMENT_ERROR					0x04	
#define CIP_ERR_PATH_DESTIONATION_UNKNOWN			0x05
#define CIP_ERR_PARTIAL_TRANSFER					0x06	
#define CIP_ERR_CONNECTION_LOST						0x07	
#define CIP_ERR_SERVICE_NOT_SUPPORTED				0x08	
#define CIP_ERR_INVALID_ATTRIBUTE_VALUE				0x09	
#define CIP_ERR_ATTRIBUTE_LIST_ERROR				0x0A	
#define CIP_ERR_ALREADY_IN_REQUESTED_MODE			0x0B
#define CIP_ERR_OBJECT_STATE_CNFLICT				0x0C	
#define CIP_ERR_OBJECT_ALREADY_EXISTS				0x0D	
#define CIP_ERR_ATTRIBUTE_NOT_SETTABLE				0x0E	
#define CIP_ERR_PRIVILEGE_VIOLATION					0x0F	
#define CIP_ERR_DEVICE_STATE_CONFILICT				0x10	
#define CIP_ERR_REPLY_DATA_TOO_LARGE				0x11	
#define CIP_ERR_FRAGMENTATION_OF_A_PRIMITIVE_VALUE	0x12
#define CIP_ERR_NOT_ENOUGH_DATA						0x13
#define CIP_ERR_ATTRIBUTE_NOT_SUPPORTED				0x14
#define CIP_ERR_TOO_MUCH_DATA						0x15
#define CIP_ERR_OBJECT_DOES_NOT_EXIST				0x16
#define CIP_ERR_SERVICE_FRAGMENTATION_SEQUENCE_NOT_IN_PROGRESS	0x17
#define CIP_ERR_NO_STORED_ATTRIBUTE_DATA			0x18
#define CIP_ERR_STORE_OPERATION_FAILURE				0x19
#define CIP_ERR_ROUTING_FAILURE_REQUEST_PACKET_TOO_LARGE	0x1A
#define CIP_ERR_ROUTING_FAILURE_RESPONSE_PACKET_TOO_LARGE	0x1B
#define CIP_ERR_MISSING_ATTRIBUTE_LIST_ENTRY_DATA	0x1C
#define CIP_ERR_INVALID_ATTRIBUTE_VALUE_LIST		0x1D
#define CIP_ERR_EMBEDDED_SERVICE_ERROR				0x1E
#define CIP_ERR_VENDOR_SPECIFIC_ERROR				0x1F
#define CIP_ERR_INVALID_PARAMETER					0x20
#define CIP_ERR_WRITE-ONCE_VALUE_OR_MEDIUM_ALREADY_WRITTEN	0x21
#define CIP_ERR_INVALID_REPLY_RECEIVED				0x22
#define CIP_ERR_RESERVED23							0x23
#define CIP_ERR_RESERVED24							0x24
#define CIP_ERR_KEY_FAILURE_IN_PATH					0x25
#define CIP_ERR_PATH_SIZE_INVALID					0x26
#define CIP_ERR_UNEXPECTED_ATTRIBUTE_IN_LIST		0x27
#define CIP_ERR_INVALID_MEMBER_ID					0x28
#define CIP_ERR_MEMBER_NOT_SETTABLE					0x29
#define CIP_ERR_GROUP_2_ONLY_SERVER_GENERAL_FAILURE	0x2A
//0x2B - 0xCF : Reserved  by CIP for future extensions
//0xD0 - 0xFF : Reserved 

//????A3.5.6.1Error Code Listing???m?F
//General Status(0x01)
//Extended Status
#define CIP_EXT_CONNECTION_IN_USE_OR_DUPLICATE_FORWARD_OPEN				0x0100
//0x0101 - 0x0102	Reserved
#define CIP_EXT_TRANSPORT_CLASS_AND_TRIGGER_COMBINATION_NOT_SUPPORTED	0x0103
//0x0104 - 0x0105	Reserved
#define CIP_EXT_OWNERSHIP_CONFLICT										0x0106
#define CIP_EXT_TARGET_CONNECTION_NOT_FOUND								0x0107
#define CIP_EXT_INVALID_NETWORK_CONNECTION_PARAMETER					0x0108
#define CIP_EXT_INVALID_CONNECTION_SIZE									0x0109
//0x010A - 0x010F	Reserved
#define CIP_EXT_TARGET_FOR_CONNECTION_NOT_CONFIGURED					0x0110
#define CIP_EXT_RPI_NOT_SUPPORTED										0x0111
//0x0112			Reserved
#define CIP_EXT_OUT_OF_CONNECTIONS										0x0113
#define CIP_EXT_VENDOR_ID_OR_PRODUCT_CODE_MISMATCH						0x0114
#define CIP_EXT_PRODUCT_TYPE_MISMATCH									0x0115
#define CIP_EXT_REVISION_MISMATCH										0x0116
#define CIP_EXT_INVALID_PRODUCED_OR_CONSUMED_APPLICATION_PATH			0x0117
#define CIP_EXT_INVALID_OR_INCONSISTENT_CONFIGURATION_APPLICATION_PATH	0x0118
#define CIP_EXT_NON-LISTEN_ONLY_CONNECTION_NOT_OPENED					0x0119
#define CIP_EXT_TARGET_OBJECT_OUT_OF_CONNECTIONS						0x011A
#define CIP_EXT_RPI_IS_SMALLER_THAN_THE_PRODUCTION_INHIBIT_TIME			0x011B
//0x011C - 0x0202	Reserved
#define CIP_EXT_CONNECTION_TIMED_OUT									0x0203
#define CIP_EXT_UNCONNECTED_REQUEST_TIMED_OUT							0x0204
#define CIP_EXT_PARAMETER_ERROR_IN_UNCONNECTED_REQUEST_SEND_SERVICE		0x0205
#define CIP_EXT_MESSAGE_TOO_LARGE_FOR_UNCONNECTED_SEND_SERVICE			0x0206
#define CIP_EXT_UNCONNECTED_ACKNOWLEDGE_WITHOUT_REPLY 					0x0207
//0x0208 - 0x0300	Reserved
#define CIP_EXT_NO_BUFFER_MEMORY_AVAILABLE								0x0301
#define CIP_EXT_NETWORK_BANDWIDTH_NOT_AVAILABLE_FOR_DATA				0x0302
#define CIP_EXT_NO CONSUMED_CONNECTION_ID_FILTER_AVAILABLE				0x0303
#define CIP_EXT_NOT_CONFIGURED_TO_SEND_SCHEDULED_PRIORITY_DATA			0x0304
#define CIP_EXT_SCHEDULE_SIGNATURE_MISMATCH								0x0305
#define CIP_EXT_SCHEDULE_SIGNATURE_VALIDATION_NOT_POSSIBLE				0x0306
// 0x0307 - 0x0310	Reserved
#define CIP_EXT_PORT_NOT_AVAILABLE										0x0311
#define CIP_EXT_LINK_ADDRESS_NOT_VALID									0x0312
// 0x0313 - 0x0314	Reserved
#define CIP_EXT_INVALID_SEGMENT_IN_CONNECTION_PATH						0x0315
#define CIP_EXT_ERROR_IN_FORWARD_CLOSE_SERVICE_CONNECTION_PATH			0x0316
#define CIP_EXT_SCHEDULING_NOT_SPECIFIED								0x0317
#define CIP_EXT_LINK_ADDRESS_TO_SELF_INVALID							0x0318
#define CIP_EXT_SECONDARY_RESOURCES_UNAVAILABLE							0x0319
#define CIP_EXT_RACK_CONNECTION_ALREADY_ESTABLISHED						0x031A
#define CIP_EXT_MODULE_CONNECTION_ALREADY_ESTABLISHED					0x031B
#define CIP_EXT_MISCELLANEOUS											0x031C
#define CIP_EXT_REDUNDANT_CONNECTION_MISMATCH							0x031D


#endif //__CICOMMON_H__
