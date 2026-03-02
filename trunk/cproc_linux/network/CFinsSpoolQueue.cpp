/** @file
	@brief  メッセージオブジェクト受け渡し用キュークラス・実装部
*/

#include "CprocCommonInclude.h"

#include "CFinsSpoolQueue.h"
#include "MutexLock.h"


CNSMessageQueue  CFinsSpoolQueue::spoolObj;
pthread_mutex_t  CFinsSpoolQueue::spoolQueue = PTHREAD_MUTEX_INITIALIZER;

using namespace protocolstate;

/**
	@brief  リクエストオブジェクトをキューに入れる
	@param  cmdBuf [in] キューに入れるコマンドオブジェクトポインタ
	@return true/false
*/
bool CFinsSpoolQueue::enqueue(CNSRequest* cmdBuf, time_t _time)
{
	MutexLock  lock(&spoolQueue);
	return spoolObj.enqueue(cmdBuf, _time);
}
/**
	@brief  リクエストオブジェクトをキューから取り出す
	@return コマンドオブジェクトポインタ
*/
CNSRequest* CFinsSpoolQueue::dequeue(time_t *_time)
{
	MutexLock  lock(&spoolQueue);
	return spoolObj.dequeue(_time);
}
/**
	@breif エンキューしたオブジェクトに時刻情報を付与する
	@param _time [in] 設定する時刻情報
*/
int  CFinsSpoolQueue::getObjNum()
{
	MutexLock  lock(&spoolQueue);
	return spoolObj.getNum();
}


