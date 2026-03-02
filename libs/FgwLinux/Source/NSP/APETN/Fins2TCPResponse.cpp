/**
	@file Fins2TCPResponse.cpp
	@brief 
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */

#include "myglobalvar.h"
#include "ApEtn.h"
#include "Fins2TCPResponse.h"
#include "FinsRequestTemporaryStorage.h"

/**
	@brief コンストラクタ
*/
Fins2TCPResponse::Fins2TCPResponse()
: MultiComunicationTemplate(),	receiver(NULL), sender(NULL), buffer(NULL)
{
}

/**
	@brief デストラクタ
*/
Fins2TCPResponse::~Fins2TCPResponse()
{
	delete receiver;
	delete sender;
}

/**
	@brief 受信処理初期化処理
*/
long Fins2TCPResponse::doInit()
{
	sender = new FinsSender;
	receiver = new TCPReceiver(*sender);  ///依存関係上好ましくないが、リソース保護を優先
	if (!receiver || !sender) {
		receiver = NULL;
		sender = NULL;
		myglobalvar::ExitFlag = true;
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}
	return 0;
}
/**
	@brief TCPメッセージ受信処理
	@retval 0: 正常終了
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 他: エラーコード
*/
long Fins2TCPResponse::doReceive()
{
	long ret = receiver->execute();
	if (ret) {
		if (ret < 0 ) {  ///致命的なエラー以外はエラー処理をしない。現状仕様ではどのFinsコマンドに対するエラーなのか識別できないため
			myglobalvar::ExitFlag = true;
		}
	} else {
		buffer = receiver->getMessage();  //■□注意□■ bufferはreceiverの持ち物を指している
	}
	return ret;
}

/**
	@brief TCPメッセージをFinsコマンドに変換する
	@retval 0: 正常終了
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 他: エラーコード
*/
long Fins2TCPResponse::doTranslate()
{
	int hostNo = buffer->getHostNo();
	int errorCode = 0;
	ITranslator &translator = factory.createInstance(hostNo, APETN_RESPONSE);
	errorCode = translator.translate(buffer, msgs);
	for (FinsMessage *fins = msgs.start(); fins; fins = msgs.next()) {
		Rs->remove(fins->getTransId());	// SIDをtransIdに変更。2015/11/02
	}
	factory.deleteInstance(translator);
	buffer->clear();
	buffer = NULL;  //■□注意□■ bufferはreceiverのメンバ変数へのポインタ
	return errorCode;
}

/**
	@brief Finsコマンド送信処理
	@retval 0: 正常終了
	@retval APETN_FATAL_ERROR: 致命的なエラー
*/
long Fins2TCPResponse::doSend()
{
	Rs->getTimeoutMessage(msgs);  ///タイムアウトメッセージがあれば追加
	long ret = 0;
	bool errroFlag = false;
	for (FinsMessage *finsmsg = msgs.start(); finsmsg; finsmsg = msgs.next()) {
		sender->setMessage(finsmsg);
		ret = sender->execute();
		if (ret < 0) {
			errroFlag = true;
		}
		delete finsmsg;
	}
	msgs.clear();
	return errroFlag ? APETN_FATAL_ERROR : 0;
}

