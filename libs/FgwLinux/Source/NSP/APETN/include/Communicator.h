/**
	@file Communicator.h
	@brief 通信処理共通インタフェース定義
 *
 *  Created on: 2011/02/18
 *      Author: aimnext
 */

#ifndef COMMUNICATOR_H_
#define COMMUNICATOR_H_

#include "SharedData.h"

/**
	@class Communicator
	@brief 通信処理の共通インタフェース
*/
class Communicator {
public:
	virtual long execute()=0;
protected :
};

#endif /* COMMUNICATOR_H_ */
