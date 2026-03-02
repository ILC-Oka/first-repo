/** @file
	@brief リクエストオブジェクト実行待ちキュークラス・宣言部
*/
#ifndef __CNSFINSMESSAGEQUEUE_H__
#define __CNSFINSMESSAGEQUEUE_H__

#include "CNSMessageQueue.h"
enum QueueType{
	ROUTINQUEUE = 0,
	PRIORQUEUE,
};

/** @class
	@brief リクエストオブジェクト実行待ちキュークラス・インターフェイス
*/
class CNSQueueIF{
public:
	CNSQueueIF(){}
	virtual ~CNSQueueIF(){}
	virtual bool enqueue(CNSRequest* cmdBuf, time_t _time) = 0;
	virtual CNSRequest* dequeue(time_t *_time) = 0;
};

/** @class
	@brief Finsリクエストオブジェクト実行待ち用キュークラス・宣言部
*/
class CFinsMessageQueue : public CNSQueueIF{
public:
	CFinsMessageQueue(){}
	virtual ~CFinsMessageQueue(){}
	virtual bool enqueue(CNSRequest* cmdBuf, time_t _time){
		return enqueue(cmdBuf);
	}
	virtual CNSRequest* dequeue(time_t *_time){
		return dequeue(ROUTINQUEUE);
	}
	bool enqueue(CNSRequest* cmdBuf);
	void lock();
	void unLock();
	CNSRequest* dequeue(int targetQueueID);
	///< キューインされたオブジェクトの数を取得
	int getObjCount(){ return stackObj.getNum() + priorObj.getNum(); }
	///< キューインされたオブジェクトの数(ターゲット指定)を取得
	int getObjCount(int targetQueueID);
private:
	static  CNSMessageQueue  stackObj;  ///< 実行待ちキューオブジェクト
	static  CNSMessageQueue  priorObj;  ///< 実行待ち優先キューオブジェクト
	static  pthread_mutex_t  mesQueue;  ///< 排他制御用Mutex
	static  pthread_mutex_t  queueLock; ///< キューロック用
};

#endif //__CNSMESSAGEQUEUE_H__
