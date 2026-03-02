/**
	@file Fins2TCPRequest.cpp
	@brief Modbusコマンド送信処理
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */

#include "CommonDef.h"
#include "myglobalvar.h"
#include "ApEtn.h"
#include "myfins.h"
#include "Fins2TCPRequest.h"
#include "FinsRequestTemporaryStorage.h"
#include "SharedData.h"

/**
	@breaf 通信エラーをアプリ側に送信する
	@param h       [in] Finsハンドラ
	@param finsmsg [in] エラーとなったFinsコマンド
	@param errcode [in] エラーコード
*/
static void sendError(FinsMessage &finsmsg, long errcode)
{
	FinsMessage*	f = new FinsMessage(finsmsg);
	if (!f) {
		myglobalvar::ExitFlag = true;
		return;
	}

	f->setErrorResponse(errcode);
	FinsHead_composeResponse( f->getHeader(), finsmsg.getHeader());  
	Fins_sendData(SD->get_hFins() , f->getHeader() , f->getDataBuffer(), f->getDataLen());
	delete f;
}

/* 画面データをダウンロードする際に、転送プログラムFinsAptより(リセットコマンド)0x3225を送ってくる */
static bool isSoftResetCmd(FinsMessage* finsmsg)
{
	if (finsmsg == 0)  { return false; }
	
	ushort	code = be16toh(*((ushort*)finsmsg->getDataBuffer()));
	return	code == FinsCmd_SoftReset;
}

/**
	@brief コンストラクタ
	@param h [in] finsハンドル
*/
Fins2TCPRequest::Fins2TCPRequest()
: MultiComunicationTemplate(), receiver(NULL), sender(NULL), finsmsg(NULL)
{
	receiver = new FinsReceiver;
	sender   = new TCPSender;
	if (!receiver || !sender) {
		receiver = NULL;
		sender = NULL;
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
	}
}

/**
	@brief デストラクタ
*/
Fins2TCPRequest::~Fins2TCPRequest()
{
	delete receiver;
	delete sender;
}

/**
	@brief 送信処理の初期化
	@retval 0: 正常終了
	@retval APETN_FATAL_ERROR: 致命的なエラー
*/
long Fins2TCPRequest::doInit()
{
	if (!receiver || !sender) {
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}
	return 0;
}

/**
	@bief Finsコマンド受信処理
	@retval 0: 正常終了
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 他: エラーコード
**/
long Fins2TCPRequest::doReceive()
{
	finsmsg = new FinsMessage;  ///doTransrateまたはdoSendで開放
	if (!finsmsg) {
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		myglobalvar::ExitFlag = true;
		return APETN_FATAL_ERROR;
	}

	receiver->setMessage(finsmsg);

	long errorCode = receiver->execute();
	if (errorCode) {
		if (errorCode > 0) {
			sendError( *finsmsg, errorCode );
		} else {
			myglobalvar::ExitFlag = true;
		}
		delete finsmsg;
		finsmsg = NULL;
	}
	
	/* ソフトウェアリセットする際に、TCPコネクションをクルーズするための処理 */
	if (isSoftResetCmd(finsmsg))
	{
		delete finsmsg;
		finsmsg = NULL;
		
		myglobalvar::ExitFlag = true;
		
		errorCode = 1; /* doTranslateに行かないように(上位のrun()関数を参照) */
	}
	
	return errorCode;
}

/**
	@brief FinsコマンドをTCPメッセージに変換する
	@retval 0: 正常終了
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 他: エラーコード
*/
long Fins2TCPRequest::doTranslate()
{
	long errorCode = 0;
	ITranslator &translator = factory.createInstance(finsmsg->getHostNo(), APETN_REQUEST);
	FinsMessageArray msg;
	msg.add(finsmsg);
	finsmsg->setTransId(-1);	// Fins → Modbus へのデータ変換時に TransactionID を設定する 2015/11/02
	errorCode = translator.translate(&buffer, msg);
	if (errorCode) {
		if (errorCode > 0) {
			sendError( *finsmsg, errorCode );
		} else {
			myglobalvar::ExitFlag = true;
		}
		delete finsmsg;
		finsmsg = NULL;
	} else {
		///正常終了ならfinsmsgを共有バッファにプッシュ。
		Rs->insert(finsmsg);
	}
	factory.deleteInstance(translator);
	return errorCode;
}

/**
	@brief TCPメッセージ送信処理
	@retval 0: 正常終了
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 他: エラーコード
*/
long Fins2TCPRequest::doSend()
{
	sender->setMessage(&buffer);
	long errorCode = sender->execute();
	if (errorCode > 0) {
		if (errorCode != 0x0204) {
			sendError( *finsmsg, errorCode );
		}
	} else if (errorCode < 0) {
		myglobalvar::ExitFlag = true;
	}
	buffer.deleteBuffer();
	delete finsmsg;
	finsmsg = NULL;
	return errorCode;
}

/**
	@brief 送信処理終了処理
*/
void Fins2TCPRequest::abortAPETN()
{
	sender->close();
}
