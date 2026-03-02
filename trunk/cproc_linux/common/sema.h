/** @file
	@brief セマフォ排他制御クラス・宣言部
*/
#ifndef  ___SEMA_H___
#define  ___SEMA_H___

#ifdef _LINUX
#include <semaphore.h>
#include <errno.h>
#else
#include "CNSError.h"
#endif


/** @class
	@brief セマフォ排他制御クラス
	コンストラクタでsemaphore型オブジェクトを渡す。
	オブジェクトが生存している間、排他制御が有効
*/
class Sema{
#ifdef _LINUX
public:
	Sema(sem_t& _sem) : sem(_sem)
	{
#if 1
		for(;;)
		{
			//sem_wait���V�O�i���Ɋ��荞�܂�Ď��s�����ꍇ�́Asem_wait���Ď��s����
			if( 0 == sem_wait(&sem) || errno != EINTR )
				break;
		}
#endif
	}
	~Sema()
	{
#if 1
		sem_post(&sem);
#endif
	}
	sem_t& sem;
#else //_LINUX
public:
	///コンストラクタ
	///@param _sem [in] 制御するセマフォ変数
	Sema(semaphore& _sem) : sem(_sem){
		error_code err;
		///シグナルを受信した場合はセマフォの取得をやりなおす
		do {
			err =_os_sema_p(&sem);
		} while(EOS_BSIG == err);
		if (0 != err){
			CNSError err;
			const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x35,0x00,0x00,0x00,0x00};
			err.set(0, res, 0);
		}
	}
	///デストラクタ
	~Sema(){
		if (0 != _os_sema_v(&sem)){
		}
	}
private:
	semaphore& sem;
#endif
};

#endif //___SEMA_H___
