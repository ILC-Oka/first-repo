/*
 * Fins2MdbsTranslator.cpp
 *
 *  Created on: 2010/01/26
 *      Author: aimnext
 */
#include <stdio.h>
#include "ApEtn.h"
#include "myfins.h"
#include "mytcp.h"
#include "Modbus.h"
#include "Fins2MdbsTranslator.h"
#include "SharedData.h"
#include <finspdu.h>
#include <FinsResp.h>

//---------------------------------------------- FinsToModbus_RequestTranslator Class ------------------------------------
/**	
 @brief  Modbus読み込みFunctionCodeの作成
 @param uchar finsMemoryAccessType	[I]	Fins要求のメモリ種別
 @return uchar	Function Code
 */
static uchar translateFinsReadCommandCode(uchar finsMemoryAccessType)
{
	if( isCoil( finsMemoryAccessType ))
		return MB_READ_COIL;
	if( isDiscreteInput( finsMemoryAccessType ))
		return MB_READ_INPUT_BIT;
	if( isInputRegister( finsMemoryAccessType ))
		return MB_READ_INPUT_REG;
	if( isHoldingRegister( finsMemoryAccessType ))
		return MB_READ_HOLD_REG;		 
	return 0xFF;
}

/**	
 @brief  Modbus書き込みFunctionCodeの作成
 @param uchar memoryAccessType 		[I]	Fins要求のメモリ種別
 		ushort dataNum				[I] 書き込み要素数
 @return uchar	Function Code
 */
static uchar translateFinsWriteCommandCode(uchar memoryAccessType , ushort dataNum)
{
	if( isCoil( memoryAccessType )){
		if( dataNum == 1 &&  isBitAccess(memoryAccessType))
			return MB_WRITE_SINGLE_COIL;
		else
			return MB_WRITE_MULTI_COIL;
	}
	if( isHoldingRegister( memoryAccessType )){
		int wordNum = dataNum;
		if( isBitAccess(memoryAccessType) ){
			// ceiling the value;
			wordNum += 15;
			wordNum >>= 4;
		}
		if( wordNum == 1 )
			return MB_WRITE_SINGLE_REG;
		else
			return MB_WRITE_MULTI_REG;
	}
	return 0xFF;
}

/**	
 @brief  Modbus読み込み要求データの作成
 @param APETNBuffer* dst			[o]	Modbus要求データ
		FinsMessage* src			[i] Fins応答データ
 @return int	処理結果
 @note
  // Translate from fins  0101 request to modbus request( 0x01, 0x02, 0x03 , 0x04)
  // 1. check fins commando length
  // 2. convert function code
  //     //check host memory type , 
  //    if 0x30/0x00/0xB0/0x80/0x9B/0x1B -> function code 0x01
  //    if 0x31/0xB1/0x01/0x9A           -> function code 0x01
  //    if 0x02/0x82/0x9D                -> function code 0x03
  //	  if 0xB2/ 0x9C                    -> function Code 0x04  
  // 3. convert start Address
  //    if bit device?
  //       is bit_read?
  //     	    startAddress *=16 + relay
  //        else 
  //          startAddress *= 16 ; dataNum *= 16
  //     else
  //       .....
  // 4. convert elementsNum
 */
static long 
translateReadMemory ( APETNBuffer* dst, FinsMessage* src )
{
	if( src->getDataLen() < sizeof(tFinsPduReadCommand) ){
		perror( " Length of fins-read-memory request's data is not properly" );
		return (long)(C_FINS_RES_COMMAND_TOO_SHORT);
	}

	pFinsPduReadCommand 	finsReadPdu	= (pFinsPduReadCommand) src->getDataBuffer();
	uchar funcCode = translateFinsReadCommandCode( finsReadPdu->var.type);
	if( funcCode == 0xFF )
	{
		ERROR_PRINT(" This memory type is not available to access line=%d\n",__LINE__);
		return (long)(C_FINS_RES_PARAMETER_ERROR);
	}

	ModbusPdu*	mbPdu	 				= (ModbusPdu* )(dst->getBuffer() + MB_TCP_HEADER_LEN);
	MBRead_ReqData* mbReadRequestData	= (MBRead_ReqData* ) (mbPdu->data);
	mbPdu->funcCode = funcCode;

	bool isBitDevice = isCoil( finsReadPdu->var.type )          || isDiscreteInput( finsReadPdu->var.type );
	bool isWordDevice= isInputRegister( finsReadPdu->var.type ) || isHoldingRegister( finsReadPdu->var.type );

	bool isBitRead   = isBitAccess(  finsReadPdu->var.type );
	bool isWordRead  = isWordAccess( finsReadPdu->var.type );

	// startAddr fins->modbus
	wordunion startAddr;

	startAddr.bigendian.high   =  finsReadPdu->var.offset.high;
	startAddr.bigendian.low    =  finsReadPdu->var.offset.low;
	if( isBitDevice ){
		startAddr.us = htobe16(be16toh(startAddr.us) * 16);
	if( isBitRead )
		startAddr.us = htobe16(be16toh(startAddr.us) + static_cast<ushort>(finsReadPdu->var.relay));
	}
	mbReadRequestData->startAddr = startAddr;

	// data Number fins->modbus
	wordunion dataNum;
	dataNum.bigendian.high = finsReadPdu->factor.high;
	dataNum.bigendian.low  = finsReadPdu->factor.low;
	if( isBitDevice ){
		if( isWordRead ){
			dataNum.us = htobe16(be16toh(dataNum.us) * 16);
		}
	}
	else if( isWordDevice ){
		// ceil the value ...
		if( isBitRead ){
			dataNum.us = htobe16(be16toh(dataNum.us) + static_cast<ushort>(finsReadPdu->var.relay) + 15);
			dataNum.us = htobe16(be16toh(dataNum.us) / 16);
		}	
	} 
	mbReadRequestData->dataNum = dataNum;

	// check memory address to read
	bool isOutOfBitMemory  = ( isBitRead  && ( int(be16toh(startAddr.us)) + int(be16toh(dataNum.us) - 1) > int(MB_MAX_ADDR) )) ? true : false;
	bool isOutOfWordMemory = ( isWordRead && ( int(be16toh(startAddr.us)) + int(be16toh(dataNum.us) - 1) > int(MB_MAX_ADDR) )) ? true : false;
	if( isOutOfBitMemory || isOutOfWordMemory ){
		perror( "Out of memory address, check again the starting address and the number of elements ");
		return (long)(C_FINS_RES_PARAMETER_ERROR);
	}
/***	2011.07.28 adachi
	// check data number to read
	if( ( isBitRead  && ( dataNum.us > MB_MAX_BIT_READ  ) ) ||
		( isWordRead && ( dataNum.us > MB_MAX_WORD_READ ) ) ){
		perror( " Too many elements to read, check again the number of elements");
		ERROR_PRINT("dataNum.us = %d\n", dataNum.us);
		return (long)(C_FINS_RES_PARAMETER_ERROR);
	}
2011.07.28 adachi***/
	dst->setDataLen(MB_TCP_HEADER_LEN + sizeof(MBRead_ReqData) + sizeof(funcCode));
	return 0;
}

/**	
 @brief  Modbus書き込み要求データの作成
 @param APETNBuffer* dst			[o]	Modbus要求データ
		FinsMessage* src			[i] Fins応答データ
 @return int	処理結果
 @note
  // translate from fins  0102 request to modbus request( 0x05, 0x06, 0x10, 0x0F)
  // 1. check fins commando length ?
  // 2. check io memory type  is writable or not ?
  // 3. if (bit device)
  //        if (bit write) 
  //             if( datanum == 1)  -> function code 0x05 , do necessary thing
  //             else -> function code = 0x0F; startAddreas*=16;...
  //        else
  //             function code = 0x0F, startAddress *= 16, dataNum *=16;
  //    if (word device)
  //       if(bit write)
  //			 if(datanum< 16) -> function code 0x06
  //           else            -> function code 0x10
  //       else
  //           if(datanum == 1) -> function code = 0x0F;
  //            else            -> function code = 0x10;
 */
static long 
translateWriteMemory( APETNBuffer* dst, FinsMessage* src )
{
	if( src->getDataLen() < sizeof( tFinsPduWriteCommand ) ){
		perror( " Length of fins-write-memory request's data is not properly" );
		return (long)(C_FINS_RES_COMMAND_TOO_SHORT);
	}

	pFinsPduWriteCommand  finsWritePdu = (pFinsPduWriteCommand) src->getDataBuffer();
	ModbusPdu*            mbPdu        = (ModbusPdu* ) (dst->getBuffer() + MB_TCP_HEADER_LEN);

	MBWriteSingle_ReqData* mbSingleWriteRequestData = reinterpret_cast<MBWriteSingle_ReqData* >(mbPdu->data);
	MBWriteMulti_ReqData*  mbMultiWriteRequestData  = reinterpret_cast<MBWriteMulti_ReqData* >(mbPdu->data);	

	wordunion dataNum;
	dataNum.bigendian.high = finsWritePdu->factor.high;
	dataNum.bigendian.low  = finsWritePdu->factor.low;

	// 1.set function code
	uchar funcCode = translateFinsWriteCommandCode( finsWritePdu->var.type , be16toh(dataNum.us) );
	if( funcCode == 0xFF ){
		perror(" This memory type is not available to access ");
		return (long)(C_FINS_RES_PARAMETER_ERROR);
	}	
	mbPdu->funcCode = funcCode;

	bool isSingleWrite      = (funcCode == MB_WRITE_SINGLE_REG || funcCode == MB_WRITE_SINGLE_COIL ) ? true : false;

	bool isBitDevice = isCoil         ( finsWritePdu->var.type ) || isDiscreteInput  ( finsWritePdu->var.type );
	bool isWordDevice= isInputRegister( finsWritePdu->var.type ) || isHoldingRegister( finsWritePdu->var.type );

	bool isBitWrite  = isBitAccess(  finsWritePdu->var.type );
	bool isWordWrite = isWordAccess( finsWritePdu->var.type );	

	// Not supporting bit write on word device
	if( isWordDevice ){
		if( isBitWrite ){
			perror(" Bit writing on the Holding Register is not supported ");
			return (long)(C_FINS_RES_PARAMETER_ERROR);
		}
	}
  
	// 2.set writing Address
	wordunion startAddr;
	startAddr.bigendian.high = finsWritePdu->var.offset.high;
	startAddr.bigendian.low  = finsWritePdu->var.offset.low;
	if( isBitDevice ){
		startAddr.us = htobe16(be16toh(startAddr.us) * 16);
		if( isBitWrite )
			startAddr.us = htobe16(be16toh(startAddr.us) + (ushort) finsWritePdu->var.relay);
	}
  
	if( isSingleWrite ){
		mbSingleWriteRequestData->writeAddr = startAddr;
	}else{
		mbMultiWriteRequestData->startAddr  = startAddr;
	}  
  
	// 3.(a & b) set other parameter for multi writing
	if( !isSingleWrite ){

		// 3.a set number of elements
		wordunion nElements;
		nElements.bigendian.high = finsWritePdu->factor.high;
		nElements.bigendian.low  = finsWritePdu->factor.low;
		if( isBitDevice ){
			if( isWordWrite )
				nElements.us = htobe16(be16toh(nElements.us) * 16);
		}
	
		// check memory address to write
	    bool isOutOfBitMemory  = ( isBitWrite  && ( int(be16toh(startAddr.us)) + int(be16toh(dataNum.us) - 1) > int(MB_MAX_ADDR) )) ? true : false;
	    bool isOutOfWordMemory = ( isWordWrite && ( int(be16toh(startAddr.us)) + int(be16toh(dataNum.us) - 1) > int(MB_MAX_ADDR) )) ? true : false;
	    if( isOutOfBitMemory || isOutOfWordMemory ){
			perror( "Out of memory address, check again the starting address and the number of elements ");
			return (long)(C_FINS_RES_PARAMETER_ERROR);
	    }
/***2011.07.28 adachi
		// check number of elements 
		if( (isBitDevice && nElements.us > MB_MAX_BIT_WRITE) ||
		    (isWordDevice&& nElements.us > MB_MAX_WORD_WRITE) ){
			perror( " Too many elements to write, check again the number of elements");
			return (long)(C_FINS_RES_PARAMETER_ERROR);
		}
	2011.07.28 adachi	***/
		mbMultiWriteRequestData->dataNum = nElements;

		// 3.b set number of bytes;
		wordunion nBytes = nElements;
		if( isBitDevice ){
			nBytes.us = htobe16(be16toh(nBytes.us) + 7);
			nBytes.us = htobe16(be16toh(nBytes.us) / 8);
		}else{
			nBytes.us = htobe16(be16toh(nBytes.us) * 2);
		}
		mbMultiWriteRequestData->byteCount = static_cast<uchar>( be16toh(nBytes.us) );
	}  

	int pduByteCount = 0;
	// 4.set value;
	if( isSingleWrite ){ 
		if( isBitDevice ){ 
			//write single coil
			mbSingleWriteRequestData->writeVal.us = (finsWritePdu->data[0] == 0x00) ? MB_SET_COIL_OFF : MB_SET_COIL_ON;
		}else{ 
			//write single register
			mbSingleWriteRequestData->writeVal.us = *( reinterpret_cast< ushort* >(finsWritePdu->data) );
		}
		// single write pdu's length = sizeof(function code + startAddr + Value)
		pduByteCount = 1+2+2;
//		trace.dumpData("single write pdu's actually length = 5, but using sizeof =", 1 + sizeof(mbSingleWriteRequestData)); 
	}
	else
	{ // multi write
//		trace.dumpData("startAddr  ",  static_cast<int>(mbMultiWriteRequestData->startAddr.us));
//		trace.dumpData("byteCount  ",  static_cast<int>(mbMultiWriteRequestData->byteCount));
//		trace.dumpData("numElement ",  static_cast<int>(mbMultiWriteRequestData->dataNum.us));

		ushort nElements = be16toh(mbMultiWriteRequestData->dataNum.us);
		ushort nBytes    = static_cast<ushort> (mbMultiWriteRequestData->byteCount);

		uchar* mbWriteValue    = mbMultiWriteRequestData->writeVal;
		uchar* finsWriteValue = finsWritePdu->data;
		if( isBitDevice )
		{ // write multi coil 
			if( isBitWrite )
			{ // bit write request
				uchar   setCoilFlag = 0x01;
				for( ushort byteIdx = 0 ; 
				     (byteIdx < nBytes) && (nElements > 0) ; 
				     byteIdx++, mbWriteValue++ )
				{
					*mbWriteValue = 0x00;
					setCoilFlag   = 0x01;
					for( ushort bitIdx = 0 ; (bitIdx < 8) && (nElements > 0) ; bitIdx++){
						// set flag 
						if( *finsWriteValue++ == 0x01)
							*mbWriteValue |= setCoilFlag;
						setCoilFlag <<= 1;
						nElements--; 
					}// end for( bitIdx )
				}// end for( byteIdx ) 
			}else
			{ // word write request
				for( ushort byteIdx = 0 ; 
				     (byteIdx < nBytes) && (nElements > 0) ; 
				     byteIdx+=2, mbWriteValue+=2, finsWriteValue+=2 )
				{ // endian ?
					*(mbWriteValue)   = *(finsWriteValue+1);
					*(mbWriteValue+1) = *(finsWriteValue);
					nElements--;
				}//end for(byteIdx)	
			}// end if !isBitWrite
		}
		else
		{ // multi write register
			// warning ! currently cannot bit writing on word device host
			if( isWordWrite ){
				for( ushort byteIdx = 0 ; 
				     (byteIdx < nBytes) && (nElements > 0) ; 
				     byteIdx+=2, mbWriteValue+=2, finsWriteValue+=2 )
				{ 
#if 0	//★要動作確認
					*(mbWriteValue)   = *(finsWriteValue+1);
					*(mbWriteValue+1) = *(finsWriteValue);
#else
					*(mbWriteValue)   = *(finsWriteValue);
					*(mbWriteValue+1) = *(finsWriteValue+1);
#endif
					nElements--;
				}//end for(byteIdx)	    
			}
		}
		// multi write pdu's len is = sizeof ( code + start Address + elements number + nBytes) + number of bytes;
		pduByteCount = 1+2 +2 +1 + static_cast<int>( nBytes);
//		trace.dumpData("multi write pdu's actually length = ", pduByteCount);
//		trace.dumpData("BUT, if using sizeof = ", 1 + sizeof( mbMultiWriteRequestData ) - 1 + static_cast<int>( nBytes));  
	}// end of else(isWriteSingle)

	dst->setDataLen( MB_TCP_HEADER_LEN + pduByteCount );
	return 0;
}

/**	
 @brief  Modbus機種情報読み込み要求データの作成
 @param APETNBuffer* dst			[o]	Modbus要求データ
		FinsMessage* src			[i] Fins応答データ
 @return int	処理結果
 @note
	//translate from fins  0501 request to modbus request( 0x02B0E)
	// 1. set function code 0x2B
	// 2. set MEI type 0E
	// 3. set ID_CODE = 0x01 -> basic device identification
	// 4. set object id  = 0x00 ( what we need is 0x01 & 0x02 only )
 */
static long 
translateDeviceInfo ( APETNBuffer* dst, FinsMessage* src )
{
	if( src->getDataLen() < sizeof(tFinsPduControllerInfoCommand) ){
		perror( " Length of fins-read-memory request's data is not properly" );
		return (long)(C_FINS_RES_COMMAND_TOO_SHORT);
	}

	ModbusPdu*            mbPdu        = (ModbusPdu* ) (dst->getBuffer() + MB_TCP_HEADER_LEN);
	MBDeviceIdentification_ReqData* mbDeviceInfoRequestData = ( MBDeviceIdentification_ReqData* )mbPdu->data;

	mbPdu->funcCode 						= MEI_TRANSPORT;	// 0x2B
	mbDeviceInfoRequestData->MEIType 		= 0x0E;		// 0x0E(Device Identification Interface)
	mbDeviceInfoRequestData->readDevIDCode 	= 0x01;		// 0x01(basic device identification)
	mbDeviceInfoRequestData->objId 			= 0x00;		// 0x00(VendorName)

	dst->setDataLen( MB_TCP_HEADER_LEN + sizeof(MBDeviceIdentification_ReqData) + sizeof(mbPdu->funcCode) );
	return 0;
}

/**	
 @brief  Modbus要求ヘッダデータの作成
 @param APETNBuffer* dst			[o]	Modbus要求データ
		FinsMessage* src			[i] Fins応答データ
 @return int	処理結果
 @note
 */
static long 
translateHeader     ( APETNBuffer* dst, FinsMessage* src )
{
	MBAPHeader* mbap = ( MBAPHeader *) (dst->getBuffer());
	memset(mbap, 0, MB_TCP_HEADER_LEN * sizeof(uchar));
	//mbap->transId.bigendian.low   = src->getSID();	// SIDをtransIdに変更。2015/11/02
	mbap->transId.us = src->getTransId();
	mbap->length.us = htobe16(static_cast<ushort>( dst->getDataLen() - (MB_TCP_HEADER_LEN - 1) ));	// -1 はunitId分です。
	dst->setHostNo(src->getHostNo());
	dst->setSID(src->getSID());
	return 0;
}

//---------------------------------------------- Fins2MdbsTranslator Class ------------------------------------
/**	
 @brief  Modbus要求データの作成
 @param APETNBuffer* dst			[o]	Modbus要求データ
		FinsMessage* src			[i] Fins応答データ
 @return int	処理結果
 @note
 */
long 
Fins2MdbsTranslator::translate(APETNBuffer* dst, FinsMessageArray &fins)
{
	long errorCode = -1;
	FinsMessage *src = fins.start();
	
#ifdef APETNTRACE
	DBGTRACE("F>M:F:");
	for (uint i=0; i<src->getDataLen(); i++) {
		DBGTRACE("%02x", (src->getDataBuffer())[i]);
	} DBGTRACE("\n");
#endif

	// create destination buffer.
	if (SD->getSendBufferSize(src->getHostNo()) <= 0) { 
		// ホスト情報の読み込み失敗
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}
	dst->createBuffer(SD->getHostInfo(src->getHostNo()).sendBufSize);

	// translate the Data
	ushort code = be16toh(*((ushort*)src->getDataBuffer()));
	switch(code){
	    case FinsCmd_ReadMem :		// 0x0101
			errorCode = translateReadMemory(dst, src);
			break;
	    case FinsCmd_WriteMem :		// 0x0102
			errorCode = translateWriteMemory(dst, src);
			break;
	    case FinsCmd_GetDeviceInfo :	// 0x0501
			errorCode = translateDeviceInfo(dst, src);
			break;
		default:
			perror("Error : Unknown type . Cannot translate data");
			errorCode = (long)(C_FINS_RES_NOT_SUPPORT_COMMAND);
			break;
	}

	// translate the Header
	translateHeader(dst, src);
	
#ifdef APETNTRACE
	DBGTRACE("F>M:M:");
	for (uint i=0; i<dst->getDataLen(); i++) {
		DBGTRACE("%02x", (dst->getBuffer())[i]);
	} DBGTRACE("\n");	
#endif

	return errorCode;
}
