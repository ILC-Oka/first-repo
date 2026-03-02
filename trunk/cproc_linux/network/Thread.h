/** @file
	@brief スレッド生成
*/

#ifndef  __THREAD_H__
#define  __THREAD_H__

#include "CNSHalfDuplexScheduler.h"
#include "CSpoolQueueManager.h"
#include "SBSWScheduler.h"

/**
	定数定義
*/
const int POOL_Q_STACK_SIZE = 1028;  ///< プールキューのサイズ
const int DEFAULT_STACK_SIZE = 30;  ///< 各スレッドのスタックサイズ(Kbyte)
const int DEFAULT_THREAD_NUM = 7;  ///< スケジューラのスレッド数


/** @class
	@brief スレッド生成クラス
	@todo V6では必要ないが、終わるときのこと考えないといけないです、このクラスは。
*/
class CreateThread{
public:
	CreateThread():comThr(NULL),writeThr(NULL),queueMgr(NULL){}
	~CreateThread(){
		if (!comThr){
			delete [] comThr;
		}
		if( !writeThr ){
			delete [] writeThr;
		}
		if( !queueMgr ){
			delete [] queueMgr;
		}
	}
	bool threadStart(int hostCount);
	bool SBSWStart();
private:
	CNSHalfDuplexScheduler *comThr;  ///< モニタスレッド
	CNSHalfDuplexScheduler *writeThr;  ///< 優先処理スレッド
	CSpoolQueueManager     *queueMgr;  ///< スケジューラ
	SBSWScheduler          SBSWExec;  ///< $SB/$SW通知スレッド
};

#endif //__THREAD_H__
