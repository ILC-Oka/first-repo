/*
 * ModbusToFinsTranslator.cpp
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */
#include <stdio.h>
#include <FinsResp.h>
#include "ApEtn.h"
#include "myfins.h"
#include "Modbus.h"
#include "Mdbs2FinsTranslator.h"
#include "FinsRequestTemporaryStorage.h"


/**
 @brief  Finsエラー応答データの作成
 @param APETNBuffer* src			[i]	Modbus応答データ
		FinsMessage* dst			[o] Fins応答データ
 @return int	処理結果
 @note
 */
static int 
translateError ( APETNBuffer* src, FinsMessage* dst )
{
	ModbusPdu* mbPdu	= (ModbusPdu* ) (src->getBuffer() + MB_TCP_HEADER_LEN);

	tFinsPduReadResponse* finsPdu = (tFinsPduReadResponse* ) dst->getDataBuffer(); 
	MBErrorData *errData = (MBErrorData *)(mbPdu->data);
	wordunion finsErrorCode;
	finsErrorCode.us  	= translateErrorResponseCode( errData->errorCode );
	finsPdu->code.MRES 	= finsErrorCode.bigendian.high;
	finsPdu->code.SRES 	= finsErrorCode.bigendian.low;

	dst->setDataLen( 4 );
	return 0; 
}

static int
makeDefaultError ( FinsMessage* dst )
{
	tFinsPduReadResponse* finsPdu = (tFinsPduReadResponse* ) dst->getDataBuffer(); 
	finsPdu->code.MRES 	= MRES_CTRL_ERR;		// 0x03;
	finsPdu->code.SRES 	= SRES_COM_CTRL_ERR;	// 0x01;
	dst->setDataLen( 4 );
	return 0; 
}

/**
 @brief  Fins0101読み出し応答データの作成
 @param APETNBuffer* src			[i]	Modbus応答データ
		FinsMessage* dst			[o] Fins応答データ
 @return int	処理結果
 @note
 */
static int 
translateReadMemory ( APETNBuffer* src, FinsMessage* dst )
{
	MBAPHeader* mbap 			= (MBAPHeader *)src->getBuffer();
	const FinsMessage* reqFinsData	= Rs->getDataByKey(getServiceId(mbap));
	uchar memoryType 			= 0xff;

	if (!reqFinsData)
	{	// Not Found
		DBGTRACE("Fins not found. %s %d\n",__FILE__,__LINE__);
		return ITranslator::FINSMESSAGE_NOT_FOUND;
	}
	memoryType = reqFinsData->getMemoryType();

	bool isBitDevice        = ( isCoil(memoryType) || isDiscreteInput(memoryType) ) ? true : false;
	bool isBitRead          =	isBitAccess( memoryType );

	uchar* finsData         = dst->getDataBuffer();
	uchar* modbusData       = src->getBuffer() + MB_TCP_HEADER_LEN; 
	
	tFinsPduReadResponse* finsPdu = (tFinsPduReadResponse* ) finsData; 
	ModbusPdu*            mbPdu   = (ModbusPdu* ) modbusData;

	// 1.set fins command code as 0x0101	
	finsPdu->code.command.MRC = 0x01;
	finsPdu->code.command.SRC = 0x01;

	// ★check if code stored in fins request = 0x0101 too

	// check is error code or not
	if( isErrorResponse(mbPdu) )
	{
		return translateError(src, dst);
	}
	 
	// 2.set Fins finish code
	finsPdu->code.MRES = 0x00;
	finsPdu->code.SRES = 0x00;

	// 3.transform readen data's form from modbus style to fins style
	MBRead_RespData *mbRespData = (MBRead_RespData *) (mbPdu->data);
	uchar* mbReadData   = mbRespData->readVal ;
	uchar* finsReadData = finsPdu->data;
	int dataLen = 0;
  
	ushort nElementsRequested;
	nElementsRequested = reqFinsData->getNumberOfElements();

	if( isBitDevice )
	{ // if host is bit device
		if( isBitRead )
		{ // if was bit read request
			dataLen = nElementsRequested;
			for(uchar byteIdx=0 ; byteIdx < mbRespData->byteCount && nElementsRequested > 0 ; byteIdx++)
			{
				uchar byteVal   = (*mbReadData++);
				for( int bitIdx = 0 ; bitIdx < 8 && nElementsRequested > 0 ; bitIdx++){
					*finsReadData++ = (byteVal & 0x01) ? 1 : 0;
					byteVal >>= 1;
					nElementsRequested--;
				}// end for(bitIdx)
			}//end for(byteIdx)
		}
		else 
		{ // if word read request
			dataLen       = nElementsRequested*2;
			uchar wordNum = mbRespData->byteCount/2;
			for(uchar wordIdx=0 ; wordIdx < wordNum && nElementsRequested > 0; wordIdx++){
				*finsReadData     = *(mbReadData+1);
				*(finsReadData+1) = *mbReadData;
				finsReadData +=2;
				mbReadData  +=2;
				nElementsRequested --;
			}
		}
	}
	else
	{ // if host is word device 
		if( isBitRead )
		{ // if was bit read request  -> actually not available
			dataLen       = nElementsRequested;
			uchar wordNum = mbRespData->byteCount/2;

			if( wordNum < 1 ){
//			trace.dumpData("Error : Word number less than 1, ",static_cast<int>(wordNum));
			   ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
				return APETN_FATAL_ERROR;
			}
	  
			uchar bitAddress;
			// get Request Bit Address 
			bitAddress = reqFinsData->getBitAddress();

//			trace.dumpData( "is Word device , word number ", static_cast<int>(wordNum));
//			trace.dumpData( "Bit Address ", static_cast<int>(bitAddress));
			// read first  Word
			for(uchar byteIdx= 0 ; byteIdx < 2 ; byteIdx++)
			{
				uchar byteVal = *(mbReadData+ 1 - byteIdx);
//				trace.dumpData(" ",&byteVal ,1);
				for(uchar bitIdx = 0 ; bitIdx < 8 && nElementsRequested > 0 
				    ; bitIdx++)
				{
//					trace.dumpData( "bit No ",static_cast<int>((byteIdx << 3) + bitIdx));
					if( ((byteIdx << 3) + bitIdx) >= bitAddress ){
						*finsReadData++ = (byteVal & 0x01) ? 1 : 0;
//						trace.dumpData(" ", finsReadData-1,1);
					    nElementsRequested--;
					}
					byteVal >>= 1;
				}
			}
			mbReadData+=2;

			// read other byte
			for(uchar wordIdx = 1 ; wordIdx <  wordNum && nElementsRequested > 0 ; wordIdx++)
			{
				for(uchar byteIdx = 0 ; byteIdx < 2 ; byteIdx++)
				{
					uchar byteVal = *(mbReadData+ 1 - byteIdx);
//					trace.dumpData(" ", &byteVal,1); 
					for(uchar bitIdx = 0 ; bitIdx < 8 && nElementsRequested > 0 
					  ; bitIdx++)
					{
						*finsReadData++ = (byteVal & 0x01) ? 1 : 0;
						//trace.dumpData(" ", (finsReadData-1), 1);
						nElementsRequested--;
						byteVal >>= 1;
					}
				}
				mbReadData +=2;	  
			}
		}// end of if ( bit read request )
		else 
		{ // if was word read request
			dataLen = nElementsRequested*2;
			uchar wordNum = mbRespData->byteCount/2;
			for(uchar wordIdx=0 ; wordIdx < wordNum && nElementsRequested>0 ; wordIdx++){
				*finsReadData++ = *mbReadData++;
				*finsReadData++ = *mbReadData++;
				nElementsRequested--;
			}
		}
	}

	// 4 is 4 byte for fins commando code (0101) + fins finish code(0000)
	dataLen += 4;
	dst->setDataLen( dataLen );
	return 0;
}

/**	
 @brief  Fins0102書き込み応答データの作成
 @param APETNBuffer* src			[i]	Modbus応答データ
		FinsMessage* dst			[o] Fins応答データ
 @return int	処理結果
 @note
 */
static int 
translateWriteMemory( APETNBuffer* src, FinsMessage* dst )
{
	tFinsPduReadResponse* finsPdu	= (tFinsPduReadResponse* ) dst->getDataBuffer(); 
	ModbusPdu*            mbPdu   	= (ModbusPdu* ) (src->getBuffer() + MB_TCP_HEADER_LEN);

	// 1.set fins command code as 0x0102	
	finsPdu->code.command.MRC = 0x01;
	finsPdu->code.command.SRC = 0x02;
	 
	// check is error code or not
	if( isErrorResponse(mbPdu) )
	{
		return translateError(src, dst);
	}

	// 2.set Fins finish normal code
	finsPdu->code.MRES = 0x00;
	finsPdu->code.SRES = 0x00;

	dst->setDataLen( 4 );
	return 0;
}

/**
 @brief  Fins0501機種情報読み込み応答データの作成
 @param APETNBuffer* src			[i]	Modbus応答データ
		FinsMessage* dst			[o] Fins応答データ
 @return int	処理結果
 @note
	・0x00 Responseのみ処理
	・more followsの値は無視し、1回目のレスポンスで受信したオブジェクトのみ使用する。

	//translate from modbus  0x2BOE response to fins response( 0x0501)
	//1. set function code
	//2. set ending code
	//3.is 0x00? or 0x01 Response?
	//4.if 0x00 Response:
	//   a.set cpu unit format 20 byte
	//   b.set cpu system version 20 byte
	//   c.set system info 40 byte
	//   d.set area   info 20 byte
	//5.if 0x01 Response
	//   a.set unit composition 64 byte
	//   b.set remoteinfo 1 byte
	//   c.set cpuUnitInfo 1 byte   
	
	//2nd scenario 
	//1. set function code
	//2. set ending code
	//3. initialize 
	//4.  for id 0x01 & 0x02 copy object to
	//5.  if more follows , get another packet from next frame;
	//6.  if info is too long truncate it
 */
static int 
translateDeviceInfo ( APETNBuffer* src, FinsMessage* dst )
{
	tFinsPduReadResponse* finsPdu = (tFinsPduReadResponse* ) dst->getDataBuffer(); 
	ModbusPdu*            mbPdu   = (ModbusPdu* ) (src->getBuffer() + MB_TCP_HEADER_LEN);

	// 1.set fins command code as 0x0501	
	finsPdu->code.command.MRC = 0x05;
	finsPdu->code.command.SRC = 0x01;
	 
	// check is error code or not
	if( isErrorResponse(mbPdu) )
	{
		return translateError(src, dst);
	}

	// 2.set Fins finish code
	finsPdu->code.MRES = 0x00;
	finsPdu->code.SRES = 0x00;

	// 3.set device identification information
	tFinsPduMachineInfo* finsMachineInfo 		= (tFinsPduMachineInfo*)finsPdu->data;
	MBDeviceIdentification_RespData* devInfo 	= (MBDeviceIdentification_RespData*)mbPdu->data;
	memset(finsMachineInfo, 0x0, sizeof(tFinsPduMachineInfo));

	int numberOfObject = devInfo->numberOfObj;
	MBIdentificationObject* idObj = (MBIdentificationObject*) devInfo->dataList;
	while (numberOfObject--) {
		int size;
		switch(idObj->objId) {
			case MB_VENDORNAME_OID:
				size = (idObj->length < sizeof(finsMachineInfo->szMachineType))? idObj->length: sizeof(finsMachineInfo->szMachineType);
				memcpy(finsMachineInfo->szMachineType, idObj->objectValue, size);
				break; 
			case MB_VERSION_OID:
				size = (idObj->length < sizeof(finsMachineInfo->szMachineVersion))? idObj->length: sizeof(finsMachineInfo->szMachineVersion);
				memcpy(finsMachineInfo->szMachineVersion, idObj->objectValue, size);
				break; 
			default:
				break; 
		}
		uchar* ptr = (uchar*)idObj;
		ptr += sizeof(MBIdentificationObject) + idObj->length - 1;
		if ( (ptr - src->getBuffer()) >= (int)src->getBufLen()) {
			break;
		}
		// move to next datalist
		idObj = (MBIdentificationObject*)ptr;
	}

	dst->setDataLen( 4 + sizeof(tFinsPduMachineInfo) );
	return 0;
}

/**
 @brief  Fins応答ヘッダデータの作成
 @param APETNBuffer* src			[i]	Modbus応答データ
		FinsMessage* dst			[o] Fins応答データ
 @return int	処理結果
 @note
 */
static int 
translateHeader( APETNBuffer* src, FinsMessage* dst )
{
	MBAPHeader* mbap = (MBAPHeader *)src->getBuffer();
	const FinsMessage* reqFinsData = Rs->getDataByKey(getServiceId(mbap));
	if (!reqFinsData) {
		DBGTRACE("Fins not found. %s %d\n",__FILE__,__LINE__);
		return ITranslator::FINSMESSAGE_NOT_FOUND;
	}
	FINSHEAD head;
	reqFinsData->copyHeader(&head);
	dst->setHeader(&head);
	return 0;
}

/**
 @brief  Fins応答データの作成
 @param APETNBuffer* src			[i]	Modbus応答データ
		FinsMessage* dst			[o] Fins応答データ
 @return int	処理結果
 @note
 */
int translate(APETNBuffer* src, FinsMessage* dst)
{
	int errorCode = -1;

	// get function code
	ModbusPdu* mbPdu	= (ModbusPdu* ) (src->getBuffer() + MB_TCP_HEADER_LEN);
	uchar code = getFuncCode(mbPdu);
	code = code & ~MB_ERROR_FLAG;
	switch(code){
	    case MB_READ_COIL      :	// 0x01: Read Coil Status
		case MB_READ_INPUT_BIT :	// 0x02: Read Input Status
		case MB_READ_HOLD_REG  :	// 0x03: Read Holding Register
		case MB_READ_INPUT_REG :	// 0x04: Read Input Register
			errorCode = translateReadMemory(src, dst);
			break;
		case MB_WRITE_SINGLE_COIL : // 0x05: Force Single Coil
		case MB_WRITE_SINGLE_REG  : // 0x06: Preset Single Register
		case MB_WRITE_MULTI_COIL  : // 0x0F: Force Multiple Coil
		case MB_WRITE_MULTI_REG   : // 0x10: Preset Multiple Register
			errorCode = translateWriteMemory(src, dst);
			break;
		case MEI_TRANSPORT	:		// 0x2B: Read Device Identification
			errorCode = translateDeviceInfo(src, dst);
			break;
		default :
			errorCode = -1;
			perror("Error : Unknown type . Cannot translate data");
			break;
	}

	// create controler error responce
	if (errorCode) {
		makeDefaultError(dst);
	}

	// translate the Header
	translateHeader(src, dst);

	// transID to FinsMessage
	MBAPHeader* mbap = (MBAPHeader *)src->getBuffer();
	dst->setTransId(getServiceId(mbap) / 0x100);
	
	return errorCode;
}

static int checkBuffer(APETNBuffer* src)
{
	if (!src) return -0xff;;
    ///バッファ長解析
	int len = src->getDataLen();
	if (len < MB_TCP_HEADER_LEN) return -0xff;  ///ヘッダが足りない
	MBAPHeader* mbap = ( MBAPHeader *)( src->getBuffer() );
	int msgLen = getLength(mbap) + MB_TCP_HEADER_LEN - 1;
	if (msgLen > len) return -0xff;  ///データが足りない

	return msgLen;
}

//---------------------------------------------- ModbusToFins_ResponseTranslator Class ------------------------------------
/**
 @brief  Fins応答データの作成
 @param APETNBuffer* src			[i]	Modbus応答データ
		FinsMessageArray fins		[o] Fins応答データ（ｎ個）
 @return int	処理結果
 @note
 */
long
Mdbs2FinsTranslator::translate(APETNBuffer* src, FinsMessageArray &fins)
{
	int msgLen;  ///< src内に存在するデータ長
	while ((msgLen = checkBuffer(src)) > 0) {
		FinsMessage* dst = new FinsMessage;

#ifdef APETNTRACE
		DBGTRACE("F<M:M:");
		for (uint i=0; i<src->getDataLen(); i++) {
			DBGTRACE("%02x", (src->getBuffer())[i]);
		} DBGTRACE("\n");	
#endif

		long err = ::translate(src, dst);	
	
#ifdef APETNTRACE
		DBGTRACE("F<M:F:");
		for (uint i=0; i<dst->getDataLen(); i++) {
			DBGTRACE("%02x", (dst->getDataBuffer())[i]);
		} DBGTRACE("\n");
#endif

		/* translate内でerrが発生した場合には、dst内にFinsエラー応答データを作成してあるので
			FINSMESSAGE_NOT_FOUNDエラー以外ではそのままfinsリストに追加する
		*/
		if (err != ITranslator::FINSMESSAGE_NOT_FOUND) {
			fins.add(dst);
		}

		src->deleteData(0, msgLen);
	}
	return 0;
}

