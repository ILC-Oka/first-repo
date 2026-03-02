/**
  @file MultiComunicationTemplate.h
  @brief 送受信インタフェース
 */

#ifndef MULTICOMUTEMPLATE_H_
#define MULTICOMUTEMPLATE_H_

#include <cstdio>
#include <cstdlib>
#include <signal.h>
#include <sys/types.h>
#include <errno.h>

#include "Communicator.h"
#include "Translator.h"

/**
	@class MultiComunicationTemplate
	@brief 送受信処理テンプレート
*/
class MultiComunicationTemplate {
public:
	MultiComunicationTemplate();
	virtual ~MultiComunicationTemplate();

	void run();
    static void signalHandler(int sigId);

private:    
	virtual long doInit()=0;
	virtual long doReceive()=0;
	virtual long doSend()=0;
	virtual long doTranslate()=0;
	virtual void abortAPETN();
};

#endif /* MULTICOMUTEMPLATE_H_ */
