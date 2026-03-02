/**
	@file Fins2TCPRequest.h
	@brief Modbusコマンド送信
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */

#ifndef FINS2TCPREQUEST_H_
#define FINS2TCPREQUEST_H_

#include "MultiComuTemplate.h"
#include "TCPCommunicator.h"
#include "FinsComu.h"

/**
	@class Fins2TCPRequest
	@brief TCPソケット送信処理クラス
*/
class Fins2TCPRequest: public MultiComunicationTemplate {
public:
	Fins2TCPRequest();
	virtual ~Fins2TCPRequest();

private:
	virtual long doInit();
	virtual long doReceive();
	virtual long doSend();
	virtual long doTranslate();
	virtual void abortAPETN();
private:
	FinsReceiver *receiver;  ///< Fins受信処理
	TCPSender *sender;  ///< TCPソケット送信処理
	TranslatorFactory factory;  ///< Fins=>TCPメッセージ変換
	FinsMessage *finsmsg;  ///< Fins受信バッファへのポインタ
	APETNBuffer buffer;  ///< TCP送信バッファへのポインタ
};

#endif /* FINS2TCPREQUEST_H_ */
