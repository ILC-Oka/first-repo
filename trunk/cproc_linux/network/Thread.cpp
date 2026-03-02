/** @file
	@brief  スレッド生成・実装部
*/

#include "CprocCommonInclude.h"

#include "Thread.h"
#ifdef FGWAPT_INI_FILE
#undef FGWAPT_INI_FILE
#endif

/** 
	@brief スケジューラスレッド作成用関数
	@param arg [in] 任意の引数（未使用）
*/
extern "C" void* thread_main(void* arg)
{
	if( arg == 0 ){
		return 0;
	}
	CNSScheduler*  pthis;
	pthis = (CNSScheduler*)arg;
	pthis->dispatch();
	return 0;
}

/** 
	@brief スレッド作成
	@param ppp [in] 作成するスレッドのメイン関数
	@param stackSize [in] 作成するスレッドのスタックサイズ
	@return true/false
*/
extern "C" bool  thread_create(CNSScheduler* ppp, int stackSize)
{
	pthread_t thread_id = 0;
	pthread_attr_t attr;
	pthread_attr_init(&attr);
	pthread_attr_setstacksize(&attr, stackSize);
	if( pthread_create(&thread_id, &attr, 
		thread_main, static_cast<void*>(ppp)) != 0 ){
		return false;
	}
	pthread_detach(thread_id);
	return true;
}

const char INI_SECTION_THREAD[] ={"THREAD"};
const char INI_ENTRY_STACKSIZE[] = {"STACKSIZE"};
const char INI_ENTRY_THREADNUM[] ={"THREADNUM"};
const char INI_SECTION_COM[] ={"Com"};
const char INI_ENTRY_MESSAGEINTERVAL[] = {"MessageInterval"};

const char CPROC_INI_PATH[] = {"/fr0/etc/cproc.ini"};
const char SYSTEM_INI_PATH[] = {"/fr0/etc/System.ini"};


const int INIFILE_READ_NUM = 5;

/** 
	@brief 通常モニター＆書き込み用スレッドとキュー監視スレッドをまとめて生成。
	@param hostCount [in] ホスト数
	@return true/false
*/

bool CreateThread::threadStart(int hostCount)
{
	if( comThr != NULL ){
		return true;
	}
	int stackSize;
	int threadNum;
	int schedulerCycle;
	char data1[INIFILE_READ_NUM]={0};
	char data2[INIFILE_READ_NUM]={0};
	char data3[INIFILE_READ_NUM]={0};

	if( 0 >= APTProfile_getString(INI_SECTION_THREAD, INI_ENTRY_STACKSIZE, NULL, data1, INIFILE_READ_NUM, CPROC_INI_PATH)){
		stackSize = DEFAULT_STACK_SIZE;
	} else {
		stackSize = atoi(data1);
	}
	//スレッドはホストの数だけ起動するに変更
	if( 0 >= APTProfile_getString(INI_SECTION_THREAD, INI_ENTRY_THREADNUM, NULL, data2, INIFILE_READ_NUM, CPROC_INI_PATH)){
		threadNum = (DEFAULT_THREAD_NUM >= hostCount) ?  hostCount : DEFAULT_THREAD_NUM;
	} else {
		threadNum = atoi(data2);
	}

	if( 0 >= APTProfile_getString(INI_SECTION_COM, INI_ENTRY_MESSAGEINTERVAL, NULL, data3, INIFILE_READ_NUM, SYSTEM_INI_PATH)){
		schedulerCycle = DEFAULT_SCHEDULER_CYCLE;
	} else {
		schedulerCycle = atoi(data3);
		if( schedulerCycle < MINIMUM_SCHEDULER_CYCLE  ){
			schedulerCycle = MINIMUM_SCHEDULER_CYCLE;
		}else if( schedulerCycle > DEFAULT_SCHEDULER_CYCLE ){
			//上限値をDEFAULT_SCHEDULER_CYCLE(20msec)に設定している理由は、
			//NS V8.4未満のバージョンでは、固定値(20msec)で動作していたため。
			schedulerCycle = DEFAULT_SCHEDULER_CYCLE;
		}
	}

	//  スケジューラスレッド生成
	queueMgr = new CSpoolQueueManager(schedulerCycle);
	if (NULL == queueMgr) return false;

	if(false == thread_create(queueMgr, POOL_Q_STACK_SIZE)) return false;
	
	//  
	comThr = new CNSHalfDuplexScheduler[threadNum];
	if (NULL == comThr) return false;
	for(int i=0; i < threadNum; i++)
	{
		if(false == thread_create(&comThr[i], stackSize * 1024)) return false;
		_SLEEP(2);
	}

	//  書き込み専用スレッド生成
	writeThr = new CNSHalfDuplexScheduler(PRIORQUEUE);
	if (NULL == writeThr) return false;
	
	if(false == thread_create(writeThr, stackSize * 1024)) return false;
	
	return true;
}

/**
	@brief SBSW用スレッド生成
	@param なし
	@return true/false
*/
bool CreateThread::SBSWStart(void)
{
	int stackSize;
	char data[5]={0};

	if( 0 >= APTProfile_getString(INI_SECTION_THREAD, INI_ENTRY_STACKSIZE, NULL, data, INIFILE_READ_NUM, CPROC_INI_PATH)){
		stackSize = DEFAULT_STACK_SIZE;
	} else {
		stackSize = atoi(data);
	}
	return thread_create(&SBSWExec, stackSize * 1024);
}
