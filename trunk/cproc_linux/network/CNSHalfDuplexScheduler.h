/** @file
	@brief ネットワークレイヤ・スケジューリング(Half)機能・宣言部
*/
#ifndef  __CNS_HALF_DUPLEX_SCHEDULER_H__
#define  __CNS_HALF_DUPLEX_SCHEDULER_H__

#include "CFinsScheduler.h"

/** @class
	@brief ネットワークレイヤ・スケジューリング機能インターフェイスクラス・宣言部
*/
class CNSHalfDuplexScheduler:public CFinsScheduler{
public:
	CNSHalfDuplexScheduler();
	/**
	@brief コンストラクタ
	@param 取り出し対象キューID(0:通常キュー/1:優先キュー)
	*/
	CNSHalfDuplexScheduler(int targetQueueType) {
		setTargetQueueType(targetQueueType);
	}
	virtual ~CNSHalfDuplexScheduler(){}
	virtual  void dispatch();
private:
};

#endif   //__CNS_HALF_DUPLEX_SCHEDULER_H__
