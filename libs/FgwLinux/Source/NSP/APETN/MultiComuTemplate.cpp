/**
	@file MultiComunicationTemplate.cpp
	@brief 送受信処理テンプレート
 *
 *  Created on: 2010/04/20
 *      Author: aimnext
 */
#include "myglobalvar.h"
#include "MultiComuTemplate.h"

// using for casting c++ function to c function
extern "C"{
	typedef  unsigned long error_code;
	typedef  error_code (*osExecArg1)();
	typedef  void (*signalHandlerFunc)(int); 
}


/**
  @brief 異常終了処理のインタフェース
*/
void MultiComunicationTemplate::abortAPETN(){}

/**
	@brief コンストラクタ
*/
MultiComunicationTemplate::MultiComunicationTemplate()
{
	signal(SIGINT , (signalHandlerFunc) MultiComunicationTemplate::signalHandler);
	signal(SIGTERM, (signalHandlerFunc) MultiComunicationTemplate::signalHandler);
}

MultiComunicationTemplate::~MultiComunicationTemplate(){}

/**
	@brief 送受信処理テンプレート関数
*/
void MultiComunicationTemplate::run()
{
	if (0 > doInit()) abortAPETN();
	
	do {
		if (0 != doReceive()) {
			continue;
		}
		if (0 != doTranslate()) {
			continue;
		}
		if (0 != doSend()) {
			continue;
		}
	} while (myglobalvar::ExitFlag == false);

	abortAPETN();
}

/**
	@brief シグナルハンドラ
	ターミネートシグナルを受信した場合の処理
*/
void MultiComunicationTemplate::signalHandler(int sigId)
{ // default signal handler for multi comunication unit
    switch(sigId)
    {
    case SIGINT  :
    case SIGTERM :
		    myglobalvar::ExitFlag = true;
		break;
        default : break;
	}
}
