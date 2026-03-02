/**
	@file Fins2TCPResponse.h
	@brief TCPメッセージ受信処理
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */

#ifndef FINS2TCPRESPONSE_H_
#define FINS2TCPRESPONSE_H_

#include "MultiComuTemplate.h"
#include "TCPCommunicator.h"
#include "FinsComu.h"

/**
	@class Fins2TCPRequest
	@brief TCPソケット送信処理クラス
*/
class Fins2TCPResponse: public MultiComunicationTemplate {
public:
	Fins2TCPResponse();
	virtual ~Fins2TCPResponse();

protected:
	virtual long doInit();
	virtual long doReceive();
	virtual long doSend();
	virtual long doTranslate();

private:
	TCPReceiver *receiver;  ///< TCPメッセージ受信処理
	FinsSender *sender;  ///< Fins送信処理
	TranslatorFactory factory;  ///< TCPメッセージ=>Fins変換処理
	APETNBuffer *buffer;  ///< TCPメッセージ受信バッファへのポインタ
	FinsMessageArray msgs;  ///< Fins送信コマンド
};

#endif /* FINS2TCPRESPONSE_H_ */
