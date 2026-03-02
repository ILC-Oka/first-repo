/** @file
	@brief  配列操作用キュークラス・宣言部
*/
#ifndef __CNSBASEQUEUE_H__
#define __CNSBASEQUEUE_H__

#include <time.h>
#include "nsconst.h"
//#include "nsbs.h" //Present in OS9 NOT Required a__

using namespace nsconst;

/** @class
	@brief メッセージオブジェクト受け渡し用キュークラス・宣言部
*/
class CNSBaseQueue{
public:
	/// コンストラクタ
	CNSBaseQueue();
	/// デストラクタ
	virtual ~CNSBaseQueue(){}
	/// エンキュー処理
	bool enqueue(void* cmdBuf){
		return enqueue(cmdBuf, 0);
	}
	/// エンキュー処理(時刻情報付与)
	bool enqueue(void* cmdBuf, time_t _time);
	/// デキュー処理
	void* dequeue(){
		return dequeue(NULL);
	}
	/// デキュー処理(時刻情報取得)
	void* dequeue(time_t *_time);
	/// セットされているオブジェクト総数を取得
	virtual int getNum(){return total_num;}
private:
	int next_set;  ///< 次にセットされるキューの末尾
	int next_get;  ///< 次に取得されるキューの先頭
	int total_num; ///< キューイングされている総数
	/// @todo なぜMAX_HOST_NUM???
	void*  cmdObj[MAX_HOST_NUM];  ///< キューバッファ
	/// @todo なぜMAX_HOST_NUM???
	time_t enqueueTime[MAX_HOST_NUM]; ///< 時間情報(プロセッサ時間)
};

#endif //__CNSBaseQUEUE_H__
