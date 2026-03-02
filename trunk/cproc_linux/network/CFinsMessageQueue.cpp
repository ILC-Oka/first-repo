/** @file
	@brief  メッセージオブジェクト受け渡し用キュークラス・実装部
*/

#include "CprocCommonInclude.h"

#include "CFinsMessageQueue.h"
#include "MutexLock.h"
#include "RunMemory.h"
#include "CNSPortManager.h"

CNSMessageQueue  CFinsMessageQueue::stackObj;
CNSMessageQueue  CFinsMessageQueue::priorObj;

///排他制御用
pthread_mutex_t  CFinsMessageQueue::mesQueue = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t  CFinsMessageQueue::queueLock = PTHREAD_MUTEX_INITIALIZER;

using namespace protocolstate;

/**
	@brief  リクエストオブジェクトをキューに入れる
	@param  cmdBuf [in] キューに入れるコマンドオブジェクトへのポインタ
	@return true/false
*/
bool CFinsMessageQueue::enqueue(CNSRequest* cmdBuf)
{
	if (!cmdBuf) return false;
	MutexLock  lock(&mesQueue);

	if (protocolstate::PRIOR == cmdBuf->getComMode()){
		//優先キューのコマンド数をカウントアップ
		{
			RunMemory mem;
			Thread_Unsuspendable lock;
			mem.incresePriorReqCnt();
		}
		CNSPortManager portMgr;
		portMgr.incrementPriorReqCount(cmdBuf->getHostInfo().getHostNo());
		return priorObj.enqueue(cmdBuf);
	} else {
		return stackObj.enqueue(cmdBuf);
	}
}

/**
	@brief リクエストオブジェクトをキューから取り出す
	@param int targetQueueID オブジェクト取り出し先キューID(MONITOR=0/PRIOR=1)
	@return コマンドオブジェクトポインタ
*/
CNSRequest* CFinsMessageQueue::dequeue(int targetQueueID)
{
	MutexLock  lock(&mesQueue);
	CNSRequest* ret;
	if( targetQueueID == PRIORQUEUE ){
	ret = priorObj.dequeue();
	}else{
		ret = stackObj.dequeue();
	}
	return ret;
}

/**
	@brief リクエストオブジェクトキューを一時的にロックする
	使用時はqueueUnLockを使用してロックを解除すること
*/
void CFinsMessageQueue::lock()
{
	MutexFunc mutexFunc;
	mutexFunc.lock(&queueLock);
}
/**
	@brief リクエストオブジェクトキューをロックを解除する
	使用時はqueueUnLockを使用してロックを解除すること
*/
void CFinsMessageQueue::unLock()
{
	MutexFunc mutexFunc;
	mutexFunc.unlock(&queueLock);
}

/**
	@brief キューインされたオブジェクトの数(ターゲット指定)を取得
	@param targetQueueID[in] オブジェクト取り出し先キューID(MONITOR=0/PRIOR=1)
	@return キュー内のオブジェクトの数
*/
int CFinsMessageQueue::getObjCount(int targetQueueID)
{
	switch(targetQueueID){
	case ROUTINQUEUE:
		return stackObj.getNum();
	case PRIORQUEUE:
		return priorObj.getNum();
	default:
		return 0;
	}
}
