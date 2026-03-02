/** @file
	@brief ネットワークレイヤ・スケジューリング(Half)機能・宣言部
*/
#ifndef  __SBSW_SCHEDULER_H__
#define  __SBSW_SCHEDULER_H__

#include "CNSScheduler.h"
#include "SBSWWriteService.h"
#include "SwConfig.h"

/** @class
	@brief ネットワークレイヤ・スケジューリング機能インターフェイスクラス・宣言部
*/
class SBSWScheduler:public CNSScheduler{
public:
	SBSWScheduler();
	virtual ~SBSWScheduler();
	virtual  void dispatch();
	void getConfig();
private:
	int timerInterval;  ///< $SB/$SW更新サイクル
	int pulseInterval;  ///< 運転中信号間隔
	SwConfig  config;  ///< $SW設定値
	SBSWWriteService  write;  ///< $SB/$SW実行クラス
};

#endif   //__SBSW_SCHEDULER_H__
