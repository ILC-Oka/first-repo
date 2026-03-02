/** @file
	@brief ネットワークレイヤ・プールキュー処理クラス
*/
#ifndef  __CSPOOL_QUEUE_MANAGER_H__
#define  __CSPOOL_QUEUE_MANAGER_H__


#include "CFinsScheduler.h"
#include "ConfigData.h"
#include "EventCtrl.h"

#define DEFAULT_SCHEDULER_CYCLE 20
#define MINIMUM_SCHEDULER_CYCLE 2

/** @class
	@brief ネットワークレイヤ・プールキュー処理クラス
	モニター要求処理終了後のCNSRequestオブジェクトを
*/
class CSpoolQueueManager:public CFinsScheduler{
public:
	CSpoolQueueManager();
	CSpoolQueueManager(int scheduler_cycle);
	virtual ~CSpoolQueueManager(){}
	///プールキュー処理実行
	virtual  void dispatch();
	/// スケジューラ停止
	void stop(){execFlag = false;}
	/// スケジューラ開始
	void start(){execFlag = true;}
private:
	static bool execFlag;  ///< スケジューラ開始/停止フラグ
	static pthread_mutex_t mutex;
	int 	m_SchedulerCycle;
};

#endif   //__CSPOOL_QUEUE_MANAGER_H__
