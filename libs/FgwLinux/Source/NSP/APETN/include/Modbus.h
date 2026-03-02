/**
	@file Modbus.h
	@brief Modbus処理関連の各種定義
 *
 *  Created on: 2010/04/01
 *      Author: aimnext
 *      A brief about Modbus Protocol
 *      There are two kinds of Modbus(MB) RTU for serial connection  and TCP is for ethernet connection
 *
 *      Data with Modbus Protocol is called also Modbus ADU( Application Data Unit)
 *
 *      an  ADU is consisted from PDU (Protocol Data Unit ) and other information
 *      other information here is depending to connection type ( serial or TCP)
 *
 *      In Modbus there 3 type of PDU : Error , Request and Response.
 *      And the length of PDU is maximal 253.
 *
 *      And also PDU 's structure depending to modbus function code.
 *      Basically only there two access type in MODBUS that BIT access ( coil and discrete input )
 *      and wordunion( 2 byte access) of registers ( holding register and input register)
 */


#ifndef MODBUS_H_
#define MODBUS_H_

#include "CommonDef.h"

#define MODBUS_TCP_PORT 502
// MODBUS MEMORY TYPE
#define COIL           0
#define DISCRETE_INPUT 1
#define INPUT_REG	   3
#define HOLDING_REG	   4

// IEC61131
#define MB_IEC_M  COIL
#define MB_IEC_I  DISCRETE_INPUT
#define MB_IEC_IW INPUT_REG
#define MB_IEC_MW HOLDING_REG

// Modicon
#define MB_MODICON_0 COIL
#define MB_MODICON_1 DISCRETE_INPUT
#define MB_MODICON_3 INPUT_REG
#define MB_MODICON_4 HOLDING_REG

// fixed length in ModBus(MB)
#define MB_MAX_RTU_ADU_LEN 256
#define MB_MAX_TCP_ADU_LEN 260
#define MB_MAX_PDU_LEN 253

// maximum & minimum address to access
#define MB_MAX_ADDR 0xFFFF // max 65535
#define MB_MIN_ADDR 0x0000

// read configuration
#define MB_MAX_BIT_READ 0x07D0  // max 2000
#define MB_MIN_BIT_READ 0x0001
#define MB_MAX_WORD_READ 0x007D  // max 125
#define MB_MIN_WORD_READ 0x0001

// write configuration
#define MB_MAX_BIT_WRITE 0x07B0  // max 1968
#define MB_MIN_BIT_WRITE 0x0001
#define MB_MAX_WORD_WRITE 0x007B  // max 123
#define MB_MIN_WORD_WRITE 0x0001

#define MB_SET_COIL_ON  0xFF00
#define MB_SET_COIL_OFF 0x0000

// definition of function code that used now ,functions that not listed here is not implemented
#define MB_READ_COIL         0x01 // read BITs of coil
#define MB_READ_INPUT_BIT    0x02 // read BITs of discrete input (Read-Only)
#define MB_READ_HOLD_REG     0x03 // read registers(2BYTE = 16 bit) of holding register
#define MB_READ_INPUT_REG    0x04 // read registers(2BYTE = 16 bit) of input registers (Read-Only)
#define MB_WRITE_SINGLE_COIL 0x05 // write 1 BIT of coil
#define MB_WRITE_SINGLE_REG  0x06 // write 1 register (2BYTE) of holding register
#define MB_WRITE_MULTI_COIL  0x0F // write multiple coils ( N*1 bit )
#define MB_WRITE_MULTI_REG   0x10 // write multiple registers ( N*2 byte)
#define MEI_TRANSPORT        0x2B // Modbus Encapsulated Interface (MEI) Transport. now only used for ONLY read Device Identification ( MEIType : 0x0E)

// MEI Type
#define MEI_DEVICE_IDENT     0x0E // Modbus Encapsulated Interface (MEI) type to read device identification

// ------------ Error Handling --------------
// Error's function code = request function code + 0x80
#define MB_ERROR_FLAG 0x80

// Modbus's Error Code
typedef enum{
	REGULAR = 0,         	// normal , no error
	ILLEGAL_FUNCTION = 1,	// wrong function code
	ILLEGAL_ADDRESS,     	// try to access illegal address
	ILLEGAL_VALUE,       	// try to set wrong value , maybe too big or too small
	SLAVE_DEVICE_FAILURE,	// something wrong when access server device
	ACKNOWLEDGE,            // server has accepted but need a long duration of time to process the request
	SLAVE_DEVICE_BUSY,     // now server is busy , try it later when free
	MEM_PARITY_ERROR = 8,
	GATEWAY_PATH_UNAVAILABLE =10,
	BEYOND_GATEWAY_DEVICE_NOT_RESPOND
}MB_ERROR;

// Error's response PDU
typedef struct {
	BYTE errorCode;
}MBErrorData;

typedef struct {
	BYTE funcCode;
	BYTE errorCode;
}MBErrorPdu;



// ------------ Device Identification --------------
// Four access type to read device id code
typedef enum{
	READ_BASIC = 1,  // request to read all BASIC device identification
	READ_REGULAR,    // request to read all REGULAR device identification
	READ_EXTENDED,   // request to read all EXTENDED device identification
	READ_SPECIFIC    // request to read SPESIFIC identification object
}MB_READDEVICE_ID;

// definition of Object ID in Read Device Identification
// BASIC device Identification 0x00 ~ 0x02
#define MB_BASIC_OID_MIN   0x00
#define MB_BASIC_OID_MAX   0x02
#define MB_VENDORNAME_OID  0x00
#define MB_PRODUCTCODE_OID 0x01
#define MB_VERSION_OID     0x02

// REGULAR device Identification 0x03~0x06 + reserved 0x07~ 0x7F
#define MB_REGULAR_OID_MIN 0x03
#define MB_REGULAR_OID_MAX 0x06
#define MB_VENDORURL_OID   0x03
#define MB_PRODUCTNAME_OID 0x04
#define MB_MODELNAME_OID   0x05
#define MB_USERAPPNAME_OID 0x06

// EXTENDED device Identification 0x80~0x0FF

// Device Identification PDU + ADU
typedef struct{
	BYTE MEIType;       // now only 0x0E = read Device Identification is permitted
	BYTE readDevIDCode; // following MB_READDEVICE_ID above only 0x01, 0x02 , 0x03 , 0x04 is permitted
	BYTE objId;         // Object Id from 0x00 ~ 0xFF
}MBDeviceIdentification_ReqData;

typedef struct{
	BYTE MEIType;       // now only 0x0E = read Device Identification is permitted
	BYTE readDevIDCode; // following MB_READDEVICE_ID above only 0x01, 0x02 , 0x03 , 0x04 is permitted
	BYTE conformityLvl; // 0x01 or 0x02 or 0x03 or 0x81 or 0x82 or 0x83
	BYTE moreFollows;   // if followed the  next response 0xFF (because of so many identification to send), if not 0x00
	BYTE nextOID;       // Next Object Identification sent in next response if moreFollows = 0xFF
	BYTE numberOfObj;
	BYTE dataList[1]; // List of  Object Id + Object Length + Object Value = MBIdentificationObject
}MBDeviceIdentification_RespData;

typedef struct{
	BYTE objId;
	BYTE length;
	BYTE objectValue[1];
}MBIdentificationObject;

// ------------------ Modbus PDU ---------------
// Modbus structure function Code + request/response/exception data
typedef struct{
	BYTE funcCode;
	BYTE data[1];
}ModbusPdu;

// data of READ request and WRITE Multi Response
typedef struct{
	wordunion startAddr; // Start Address memory to read/write (0~65535)
	wordunion dataNum;   // data num to read
} MBRead_ReqData, MBWriteMulti_RespData;

// data of Read response
typedef struct{
	BYTE byteCount;
	BYTE readVal[1];
} MBRead_RespData;

// WRITE request's data
typedef struct{
	wordunion startAddr; // Start Address memory to read (0~65535)
	wordunion dataNum;   // data num to read
	BYTE byteCount;
	BYTE writeVal[1];
} MBWriteMulti_ReqData;

typedef struct{
	wordunion writeAddr;
	wordunion writeVal;
} MBWriteSingle_ReqData, MBWriteSingle_RespData;

// --------- PDU ----------- 

// data of READ request and WRITE Multi Response
typedef struct{
	BYTE funcCode;
	wordunion startAddr; // Start Address memory to read/write (0~65535)
	wordunion dataNum;   // data num to read
} MBRead_ReqPdu, MBWriteMulti_RespPdu;

// data of Read response
typedef struct{
	BYTE funcCode;
	BYTE byteCount;
	BYTE readVal[1];
} MBRead_RespPdu;

// WRITE request's data
typedef struct{
	BYTE funcCode;
	wordunion startAddr; // Start Address memory to read (0~65535)
	wordunion dataNum;   // data num to read
	BYTE byteCount;
	BYTE writeVal[1];
} MBWriteMulti_ReqPdu;

typedef struct{
	BYTE funcCode;
	wordunion writeAddr;
	wordunion writeVal;
} MBWriteSingle_RespPdu, MBWriteSingle_RespPdu;



//! ----------ADU for serial connection----------
//! Modbus ADU for serial is ADU = slave's id + PDU + CRC

//! -------ADU for TCP Connection----------
//! Modbus ADU = MBAPHeader + PDU

//! definition of TCP's MBAP (ModBus Application Protocol) Header
// padding is unavoidable , better using #define to know length of MBAPHeader
#define MB_TCP_HEADER_LEN 7
typedef struct{
	wordunion transId; // Transaction identifier (a different number for different transaction)
	wordunion protoId; // Protocol Identifier that must be 0x0000
	wordunion length;  // byte count of the following fields, including the Unit Identifier and PDU
	uchar  unitId;  // Unit Identifier is used for identification of a remote slave connected on a serial line or on other buses through gateway.
}MBAPHeader;

// Utility for serial functions  are not implemented yet

BYTE getFuncCode(ModbusPdu *pdu);
// error response function
bool isErrorResponse(ModbusPdu *pdu);
void setPduErrorResp(ModbusPdu *responsePDU, BYTE funcCode , MB_ERROR errorCode);

//  Modbus TCP's utility function
// get modbus application Header
bool getModbusAppHeader(MBAPHeader *header, BYTE* src);
bool setModbusAppHeader(MBAPHeader *header,wordunion transId , wordunion protoId , wordunion length , BYTE unitId);

// get modbus PDU and analyze function code etc;
bool getModbusTcpPduFromAdu(ModbusPdu *pdu, BYTE* src);

//ushort convertwordunionToUShort(wordunion val);
BYTE countByteFromBitNum(ushort val);
BYTE countByteFromWordNum(ushort val);

//for object identification
bool isBasicId(BYTE objId);
bool isRegularId(BYTE objId);
bool isExtendedId(BYTE objId);
bool isObjId(BYTE objId);


// utility function , using locally commonly
ushort getServiceId(MBAPHeader *mbap);	// SIDからtransIdに変更。2015/11/02
ushort translateErrorResponseCode( uchar errCode);
uchar  getLength(MBAPHeader *mbap);

bool  isBitAccess(  uchar memoryAccessType );
bool  isWordAccess( uchar memoryAccessType );

bool  isHostBitMemType(  uchar memoryAccessType );
bool  isHostWordMemType( uchar memoryAccessType );

bool  isCoil( uchar memoryAccessType );
bool  isDiscreteInput( uchar memoryAccessType );
bool  isInputRegister( uchar memoryAccessType );
bool  isHoldingRegister( uchar memoryAccessType );

#endif /* MODBUS_H_ */
