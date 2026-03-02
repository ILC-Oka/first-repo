/**
	@file Modbus.cpp
	@brief Modbus変換に関する共通処理
 *
 *  Created on: 2010/04/02
 *      Author: aimnext
 */
#include <cstring>
#include <FinsResp.h>
#include "myfins.h"
#include "Modbus.h"

// Implementation of request handle is according to ModBus Application Protocol Specification V1.1b

BYTE getFuncCode(ModbusPdu *pdu) { return pdu->funcCode; }

/**
*/
bool isErrorResponse(ModbusPdu *pdu)
{
	BYTE checkErr = pdu->funcCode & 0x80;
	if( checkErr == 0x00)
		return false;
	else
		return true;
}

/**
*/
void setPduErrorResp(ModbusPdu *responsePDU, BYTE funcCode , MB_ERROR errorCode)
{
	memset(responsePDU,0,sizeof(ModbusPdu));
	responsePDU->funcCode = funcCode | 0x80 ;
	responsePDU->data[0] = errorCode;
}

/**
*/
bool getModbusAppHeader(MBAPHeader *header, BYTE* src)
{
	memset(header,0,MB_TCP_HEADER_LEN);
	memcpy(header,src,MB_TCP_HEADER_LEN);
	return true;
}

/**
*/
bool setModbusAppHeader(MBAPHeader *header, ushort transId , ushort protoId , ushort length , BYTE unitId)
{
	header->transId.us = transId;
	header->transId.us = protoId;
	header->length.us  = length;
	header->unitId     = unitId;
	return true;
}

/**
*/
bool getModbusTcpPduFromAdu(ModbusPdu *pdu, BYTE* adu)
{
	MBAPHeader header;
	getModbusAppHeader(&header, adu);
	uint length = static_cast<uint>( (header.length.us) );

	// set pdu value
	memset(pdu,0,(MB_MAX_PDU_LEN + MB_TCP_HEADER_LEN));
	memcpy(pdu,adu+MB_TCP_HEADER_LEN,(length-1)*sizeof(BYTE));
	return true;
}

/**
*/
// count number of byte from number of bit
BYTE countByteFromBitNum(ushort val){
	ushort us = val;
	us += 7;
	us >>= 3;
	return (BYTE)us;
}

/**
*/
BYTE countByteFromWordNum(ushort val){
	ushort us = val;
	us <<= 1;
	return (BYTE)us;
}

//for object identification
bool isBasicId(BYTE objId)
{
	if( objId <= BYTE(MB_BASIC_OID_MAX))
		return true;
	else
		return false;
}

/**
*/
bool isRegularId(BYTE objId)
{
	if( objId <= MB_REGULAR_OID_MAX)
		return true;
	else
		return false;
}

/**
*/
bool isExtendedId(BYTE objId)
{
	return false;
}

/**
*/
bool isObjId(BYTE objId)
{
	if( isBasicId(objId) || isRegularId(objId) || isExtendedId(objId))
		return true;
	else
		return false;
}

/**
*/
ushort getServiceId(MBAPHeader *mbap)	// SIDを1バイトで返す仕様だったため、transIdに変更したことにより2バイトで返すことが必要になった。2015/11/02
{
	return mbap->transId.us;	
}

/**
*/
uchar getLength(MBAPHeader *mbap)
{
	return mbap->length.bigendian.low;	
}

/**
*/
ushort translateErrorResponseCode( uchar errCode)
{
  wordunion finsError;
  switch(errCode)
  {
	case (uchar)ILLEGAL_FUNCTION :	// wrong function code
		finsError.bigendian.high  = MRES_FORM_ERR;	// 0x10
		finsError.bigendian.low   = SRES_FORM_ERR;	// 0x04
		break;
	case (uchar)ILLEGAL_ADDRESS :	// try to access illegal address
		finsError.bigendian.high  = MRES_PARA_ERR;		// 0x11
		finsError.bigendian.low = SRES_START_ADDR_ERR;	// 0x03
		break;
	case (uchar)ILLEGAL_VALUE :		// try to set wrong value , maybe too big or too small
		finsError.bigendian.high  = MRES_PARA_ERR;		// 0x11
		finsError.bigendian.low = SRES_ADDR_RANGE_ERR;	// 0x04
		break;
	default :
		finsError.bigendian.high  = MRES_CTRL_ERR;		// 0x03
		finsError.bigendian.low = SRES_COM_CTRL_ERR;	// 0x01
		break;
  }
  return finsError.us;
}

/**
*/
bool isBitAccess( uchar memoryAccessType )
{
	switch( memoryAccessType ){
		case FinsMemType_CIO_Bit	:
		case FinsMemType_CIO_Bit2	:
		case FinsMemType_WR_Bit		:
		case FinsMemType_HR_Bit		:
		case FinsMemType_DM_Bit		:
			return true;
		default :
			return false;
	}
}

/**
*/
bool isWordAccess( uchar memoryAccessType )
{
	switch( memoryAccessType ){
		case FinsMemType_CIO_Word	:
		case FinsMemType_CIO_Word2	:
		case FinsMemType_WR_Word	:
		case FinsMemType_HR_Word	:
		case FinsMemType_DM_Word	:
			return true;
		default	:
			return false;
	}
}

/**
*/
bool isCoil( uchar memoryAccessType )
{
	switch( memoryAccessType ){
		case FinsMemType_CIO_Bit	:
		case FinsMemType_CIO_Bit2	:
		case FinsMemType_CIO_Word	:
		case FinsMemType_CIO_Word2	:
			return true;
		default :
			return false;
	}
}

/**
*/
bool isDiscreteInput( uchar memoryAccessType )
{
	switch( memoryAccessType ){
		case FinsMemType_WR_Bit	:
		case FinsMemType_WR_Word	:
			return true;			 
		default :
			return false;
	}
	
}

/**
*/
bool isInputRegister( uchar memoryAccessType )
{
	switch( memoryAccessType ){
		case FinsMemType_HR_Bit		:
		case FinsMemType_HR_Word	:
			return true;		 
		default :
			return false;
	}
}

/**
*/
bool isHoldingRegister( uchar memoryAccessType )
{
	switch( memoryAccessType ){
		case FinsMemType_DM_Bit		:
		case FinsMemType_DM_Word	:
			return true;		 
		default :
			return false;
	}	
}
