/** @file
	@brief  メッセージオブジェクト受け渡し用キュークラス・実装部
*/

#include "CprocCommonInclude.h"

#include "CNSBaseQueue.h"

/** 
	@brief  コンストラクタ
*/
CNSBaseQueue::CNSBaseQueue()
{
	next_set = next_get = total_num = 0;
	for( int i = 0; i < MAX_HOST_NUM; i++ )
	{
		cmdObj[i] = NULL;
		enqueueTime[i] = 0;
	}
}

/** 
	@brief  キューにセットする
	@param   cmdBuf [in] キューにセットするポインタ
	@param   _time [in] オブジェクトに付与する時刻情報
*/
bool CNSBaseQueue::enqueue(void* cmdBuf, time_t _time)
{
	if( total_num >= MAX_HOST_NUM ){
		return false;
	}
	if( cmdBuf == NULL ) return false;
	
	if( cmdObj[next_set] == NULL ){
		cmdObj[next_set] = cmdBuf;
		enqueueTime[next_set] = _time;
	}else{
		return false;
	}
	next_set++;
	total_num++;
	if( next_set >= MAX_HOST_NUM ){
		next_set = 0;
	}
	return true;
}

/** 
	@brief  キューから取り出す
	@param  _time[out] 取得した時刻情報
	@return オブジェクトへのポインタ
*/
void* CNSBaseQueue::dequeue(time_t *_time)
{
	if( total_num == 0 ){
		return NULL;
	}
	if( cmdObj[next_get] == NULL ){
		return NULL;
	}
	void *nowCmd = cmdObj[next_get];
	if( _time != NULL ) *_time = enqueueTime[next_get];
	enqueueTime[next_get] = 0;
	cmdObj[next_get] = NULL;
	next_get++;
	if( next_get >= MAX_HOST_NUM ){
		next_get = 0;
	}
	total_num--;
	return nowCmd;
}

