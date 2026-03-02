/** @file
	@brief ネットワークレイヤ・スケジューリング機能インターフェイス・宣言部
*/
#ifndef  __CNS_SCHEDULER_H__
#define  __CNS_SCHEDULER_H__

/** @class
	@brief ネットワークレイヤ・スケジューリング機能インターフェイスクラス・宣言部
*/
class CNSScheduler{
public:
	CNSScheduler(){}
	virtual ~CNSScheduler(){}
	virtual  void dispatch()=0;
};

#endif   //__CNS_SCHEDULER_H__
