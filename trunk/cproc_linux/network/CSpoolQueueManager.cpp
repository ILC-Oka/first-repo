/** @file
	@brief ネットワークレイヤ・プールキュー処理クラス(スケジューラ)
*/

#include "CprocCommonInclude.h"

#include "CSpoolQueueManager.h"
#include "MutexLock.h"

bool CSpoolQueueManager::execFlag = true;
pthread_mutex_t CSpoolQueueManager::mutex = PTHREAD_MUTEX_INITIALIZER;


CSpoolQueueManager::CSpoolQueueManager()
{
	m_SchedulerCycle = DEFAULT_SCHEDULER_CYCLE;
}

CSpoolQueueManager::CSpoolQueueManager( int scheduler_cycle )
{
	m_SchedulerCycle = scheduler_cycle;
}

/**
	プールキュー処理実行
*/
void CSpoolQueueManager::dispatch()
{
	for(;;)
	{
		scheduling(execFlag);
		_SLEEP(m_SchedulerCycle);
	}
}

