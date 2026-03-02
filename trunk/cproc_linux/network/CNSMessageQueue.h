/** @file
	@brief  メッセージオブジェクト受け渡し用キュークラス・宣言部
*/
#ifndef __CNSMESSAGEQUEUE_H__
#define __CNSMESSAGEQUEUE_H__

#include "CNSRequest.h"
#include "CNSBaseQueue.h"


/** @class
	@brief メッセージオブジェクト受け渡し用キュークラス・宣言部
*/
class CNSMessageQueue:public CNSBaseQueue{
public:
	CNSMessageQueue(){}
	virtual ~CNSMessageQueue(){}
	/// エンキュー処理
	bool enqueue(CNSRequest* cmdBuf){
		return CNSBaseQueue::enqueue(static_cast<void*>(cmdBuf));
	}
	/// デキュー処理
	CNSRequest* dequeue(){
		return static_cast<CNSRequest*>(CNSBaseQueue::dequeue());
	}
	/// エンキュー処理(時刻情報付与)
	bool enqueue(CNSRequest* cmdBuf, time_t _time){
		return CNSBaseQueue::enqueue(static_cast<void*>(cmdBuf), _time);
	}
	/// デキュー処理(時刻情報取得)
	CNSRequest* dequeue(time_t *_time){
		return static_cast<CNSRequest*>(CNSBaseQueue::dequeue(_time));
	}
private:
};

#endif //__CNSMESSAGEQUEUE_H__
