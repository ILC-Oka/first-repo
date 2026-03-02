/** @file
	@brief SBSW・スケジューリング機能・実装部
*/
#include "CprocCommonInclude.h"

#include "SBSWScheduler.h"
#include "SbConfig.h"
#include "MonitorControl.h"
#include "CNSPortManager.h"

#define  RUN_SBSW_TIMER_INTERVAL   100

/** 
	@brief コンストラクタ
*/
SBSWScheduler::SBSWScheduler() 
{

}

/**
	@brief SBSW初期設定値取得
  	@param なし
*/
void SBSWScheduler::getConfig()
{
	pulseInterval = config.getPulseInterval();
	timerInterval = config.getCycle();
	if( timerInterval < RUN_SBSW_TIMER_INTERVAL ) timerInterval = RUN_SBSW_TIMER_INTERVAL;
	ConfigData cfg;
	if (0 == config.getHostNo() &&  0 != cfg.getMemoryLinkInfo()){
		write.setMemLinkFlg(true);
	} else {
		write.setMemLinkFlg(false);
	}
	
}

/** 
	@brief SBSW監視スレッドメイン処理
  	@param なし
*/
void  SBSWScheduler::dispatch()
{
	MonitorControl  control;
	//初期データセットまち
	for(;;)
	{
		if(false == config.isInit()){
			_SLEEP(5);
			continue;
		}
		break;
	}
	getConfig();
	int i = 0;
	for(;;){
		i++;
		///モニタフラグチェックfalseの時はモニタしない。
		if(control.isAct()){
			if( i > pulseInterval ){
				write.setPulseData();
				i = 0;
			}
			if(!control.isAct()){
				_SLEEP(2);
				continue;
			}
			write.exec(NULL, 0, 0);
			if(!control.isAct()){
				_SLEEP(2);
				continue;
			}
		}
		_SLEEP(timerInterval);
	}
	return;
}

/** 
	@brief デストラクタ
*/
SBSWScheduler::~SBSWScheduler()
{
}


