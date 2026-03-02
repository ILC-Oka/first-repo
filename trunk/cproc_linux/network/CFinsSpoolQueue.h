/** @file
	@brief リクエストオブジェクト実行待ちキュークラス・宣言部
*/
#ifndef __CNSFINSSPOOLQUEUE_H__
#define __CNSFINSSPOOLQUEUE_H__

#include "CNSMessageQueue.h"
#include "CFinsMessageQueue.h"
/** @class
	@brief 処理済リクエスト（モニター）オブジェクト退避用キュークラス・宣言部
*/
class CFinsSpoolQueue : public CNSQueueIF{
public:
	CFinsSpoolQueue(){}
	virtual ~CFinsSpoolQueue(){}
	virtual bool enqueue(CNSRequest* cmdBuf, time_t _time);
	virtual CNSRequest* dequeue(time_t *_time);
	int   getObjNum();
private:
	static  CNSMessageQueue  spoolObj;   ///< 退避用キューオブジェクト
	static  pthread_mutex_t  spoolQueue; ///< 排他制御用Mutex変数
};

#endif //__CNSFINSSPOOLQUEUE_H__
