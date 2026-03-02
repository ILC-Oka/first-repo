/**
 	@file FinsComu.cpp
	@brief Finsコマンド送受信クラス
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */
#include <stdlib.h>
#include "ApEtn.h"
#include "myprofile.h"
#include "FinsComu.h"

// ---------------------------- Receiver -----------------------
/**
	@brief コンストラクタ
	@param h [in] Finsハンドル
*/
FinsReceiver::FinsReceiver() : msg(NULL)
{
	handler = SD->get_hFins();
	if(handler == 0) {
		ERROR_PRINT(" Error : Cannot connect to Fins gateway \n");
	}
}

/**
	@brief Finsコマンド受信
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 0: 正常終了
	@retval 0x0401: 未定義コマンドエラー
*/
long FinsReceiver::execute()
{
	if (!msg || handler == 0) {
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}
	int dataLen = Fins_receiveData(handler, msg->getHeader(), msg->getDataBuffer(), PduMaxLen, INFINITE);

	if (dataLen < 0) {
		ERROR_PRINT( "fins receive Error : dataLen:%d \n",dataLen);
		return APETN_FATAL_ERROR;
	}
	if ( (msg->getHeader()->gwPci.usProtoType != C_PROTOCOL_FINS)
		|| (!mIsFinsCommand(msg->getHeader())) ) {
		ERROR_PRINT( "fins receive Error : Unknown command. \n");
		FinsSender *errSender = new FinsSender;
		FinsMessage *errMsg = new FinsMessage(*msg);
		if (!errSender || !errMsg) {
			return APETN_FATAL_ERROR;
		}
		delete errMsg;
		delete errSender;
		return 0x0401;  ///未定義コマンド
	}
	msg->setDataLen(dataLen);
	return 0;
}

// ---------------------------- Sender -----------------------
/**
	@brief コンストラクタ
*/
FinsSender::FinsSender() : msg(NULL)
{
	handler =  Fins_duplicateHandleForSender(SD->getUnitId() , (LPCSTR)SD->getUnitName());
	if( handler == 0 ){
		ERROR_PRINT( "Error : Failed duplicate fins connection \n");
	}
}

/**
	@brief Finsコマンド送信
	@retval 0: 正常終了
	@retval 0x0204: busy
*/
long FinsSender::execute()
{
	if (!msg) {
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}

	FINSHEAD responseHeader;
	FinsHead_composeResponse(&responseHeader, msg->getHeader());  
	Fins_sendData(handler , &responseHeader , msg->getDataBuffer(), msg->getDataLen());
	return 0;
}
