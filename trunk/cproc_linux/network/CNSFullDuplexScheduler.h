/** @file
	@brief ネットワークレイヤ・スケジューリング機能インターフェイス・宣言部
*/
#ifndef  __CNS_FULL_DUPLEX_SCHEDULER_H__
#define  __CNS_FULL_DUPLEX_SCHEDULER_H__

#include "CNSScheduler.h"
/** @class
	@brief ネットワークレイヤ・スケジューリング機能インターフェイスクラス・宣言部
*/
class CNSFullDuplexScheduler:public CNSScheduler{
public:
	CNSFullDuplexScheduler(){}
	virtual ~CNSFullDuplexScheduler(){}
	virtual  dispatch();
};
#endif   //__CNS_FULL_DUPLEX_SCHEDULER_H__