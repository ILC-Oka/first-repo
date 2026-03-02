/**
	@file FinsComu.h
	@brief Finsコマンド送受信クラス
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */
#ifndef FINSCOMU_H_
#define FINSCOMU_H_

#include "CommonDef.h"
#include "Communicator.h"
#include <sys/types.h>
#include <finshead.h>
#include <finspdu.h>
#include <stdio.h>
#include <finsgw.h>
#include <FgwGenlib.h>
#include <FgwError.h>

#include "SharedData.h"
#include "myfins.h"

/**
	@class FinsReceiver
	@brief Fins受信
*/
class FinsReceiver : public Communicator {
public:
	FinsReceiver();
	virtual ~FinsReceiver(){}

	virtual long execute();
	void setMessage(FinsMessage *_msg){msg = _msg;}

private :
	HNET handler;  ///< Finsハンドル
	FinsMessage *msg; ///< Finsコマンド受信バッファ
};

/**
	@class FinsSender
	@brief Fins送信
*/
class FinsSender: public Communicator {
public:
	FinsSender();
	virtual ~FinsSender(){}

	virtual long execute();
	void setMessage(FinsMessage *_msg){msg = _msg;}

private :
	HNET handler;  ///< Finsハンドル
	FinsMessage* msg;  ///< Fins送信メッセージ
};

#endif /* FINSCOMU_H_ */
