/** @file
	@brief mutex排他制御クラス・宣言部
*/
#ifndef  __MUTEX_LOCK_H__
#define  __MUTEX_LOCK_H__

#include <pthread.h>
#include "CNSError.h"
//#include "CprocCommonInclude.h"


/** @class
	@brief semaphore取得用サスペンド禁止/開始制御機能クラス
*/
class Thread_Unsuspendable{
public:
	///コンストラクタ
	///スレッドのサスペンド禁止
	Thread_Unsuspendable(){
		_pthread_setunsuspendable();
	}
	///デストラクタ
	///スレッドのサスペンド禁止解除
	~Thread_Unsuspendable(){
		_pthread_setsuspendable();
	}
};

/** @class
	@brief mutex排他制御機能クラス
*/
class MutexFunc{
public:
	MutexFunc(){}
	~MutexFunc(){}
	///mutexの初期化
	///@param id [in] mutex ID
	void init(pthread_mutex_t* id){
		pthread_mutex_init(id, NULL);
	}
	///mutexロック
	///@param id [in] mutex ID
	void lock(pthread_mutex_t* id){
		if (0 != pthread_mutex_lock(id)){
			Thread_Unsuspendable lock;
			CNSError err;
			const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,MRES_COM_ERR,0x32,0x00,0x00,0x00,0x00};
			err.set(0, res, 0);
		}
	}
	///mutexアンロック
	///@param id [in] mutex ID
	void unlock(pthread_mutex_t* id){
		if( 0 != pthread_mutex_unlock(id)){
		}
	}
	///mutex破棄
	void destory(pthread_mutex_t* id){
		pthread_mutex_destroy(id);
	}
};

/** @class
	@brief mutex排他制御クラス
	コンストラクタでpthread_mutex_t型オブジェクトへのポインタを渡す。
	オブジェクトが生存している間、排他制御が有効
*/
class MutexLock{
public:
	///コンストラクタ
	///@param id [in] 制御するmutex変数へのポインタ
	MutexLock(pthread_mutex_t* id){
		discId = id;
		mutex.lock(discId);
	}
	///デストラクタ
	~MutexLock(){
		mutex.unlock(discId);
	}
private:
	pthread_mutex_t*   discId;  ///< 排他制御対象のmutex IDへのポインタ
	MutexFunc mutex;  ///< mutex制御用クラスのインスタンス
};

#endif //__MUTEX_LOCK_H__

