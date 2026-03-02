/** @file
	@brief エラー情報共有メモリ処理クラス・実装部
	エラー情報の通知を共有メモリを使用して行う
*/
#include "CprocCommonInclude.h"

#include "ErrMemory.h"
#ifndef _LINUX
#include "sema.h"
#else	// _LINUX
#include "SharedMemory.h"
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include "sema.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

namespace
{
	/*class Sema{
	public:
		Sema(sem_t& _sem) : sem(_sem)
		{
			for(;;)
			{
				//sem_waitがシグナルに割り込まれて失敗した場合は、sem_waitを再実行する
				if( 0 == sem_wait(&sem) || errno != EINTR )
					break;
			}
		}
		~Sema()
		{
			sem_post(&sem);
		}
		sem_t& sem;
	};*/
}

#endif //_LINUX

//#define MACRO_ERROR_MEMORY "MACRO_ERROR_MEMORY"

errorCode* ErrMemory::errorInfo = NULL;
/** 
	@brief コンストラクタ
	@param _areaName [in] 共有メモリエリア識別子
*/
ErrMemory::ErrMemory()
{
	if( errorInfo != NULL ) return;
#ifdef _LINUX
	int fd = shm_open( MACRO_ERROR_MEMORY, O_RDWR|O_CREAT, DEFFILEMODE );
	if( fd == -1 )
	{
		perror("shm_open");
//==============================
//[NSV3 Porting] no need to exit
//==============================
#ifndef _LINUX
		exit(-1);
#endif
	}
	if( -1 == ftruncate( fd, sizeof(errorCode) ) )
	{
		perror("ftruncate");
//==============================
//[NSV3 Porting] no need to exit
//==============================
#ifndef _LINUX
		exit(-1);
#endif
	}
	errorInfo =(errorCode*)mmap( NULL, sizeof(errorCode), PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0 );
	if( errorInfo == MAP_FAILED )
	{
		perror("mmap");
//==============================
//[NSV3 Porting] no need to exit
//==============================
#ifndef _LINUX
		exit(-1);
#endif
	}
	if( -1 == sem_init( &errorInfo->sem, 1, 1 ) )
	{
		perror("sem_init");
//==============================
//[NSV3 Porting] no need to exit
//==============================
#ifndef _LINUX
		exit(-1);
#endif
	}
#else
	char* _areaName = MACRO_ERROR_MEMORY;
	u_int32 *mod_exec;
	mh_com  *mod_head;
	u_int16 attrev = mkattrevs(MA_REENT, 0); /* MA_REENT: module share */
	u_int16 tylang = 0;
	
	if( _os_link(&_areaName, &mod_head, (void**)&mod_exec, &tylang, &attrev) == 0 ){
		errorInfo = (errorCode*)mod_exec;
	}else{
		exit(-1);
	}
#endif
//==================================================
//[NSV3 Porting] : to close opened shared memory
//==================================================
#ifdef _LINUX
     close(fd);
#endif
}

/** 
	@brief 通信の開始
	@param no [in] ID
	@param bufsize [in] 通信データサイズ
	@return エラーコード
*/
error_code ErrMemory::startComm(int no, size_t bufsize)
{
	/** 何もしない。 **/
	return 0;
}
/** 
	@brief データの受信
	@param msg [out] 受信バッファ
	@param size [out] 通信バッファサイズ
	@return エラーコード(0/1)
*/
error_code ErrMemory::recvData(void* msg, size_t size)
{
	if(size < sizeof(respCode)) return -1;
	if(msg == NULL) return -1;
	Sema  sem(errorInfo->sem);
	///データが未設定ならばエラーリターン
	if(false == errorInfo->dataSetFlg) return -1;
	memcpy(msg, static_cast<void*>(&errorInfo->errData), sizeof(respCode));
	//受信したらデータをクリアする
	memset(static_cast<void*>(&errorInfo->errData), 0, sizeof(respCode));
	//データセットフラグOFF
	errorInfo->dataSetFlg = false;
	return 0;
}

/** 
	@brief データの受信
	@param msg [out] 受信バッファ
	@param size [out] 通信バッファサイズ
	@param type [in] メッセージタイプ（MAUIメッセージ参照のこと）
	@return エラーコード
*/
error_code ErrMemory::recvData(void* msg, size_t size, MSG_BLOCK_TYPE type)
{
	return this->recvData(msg, size);
}

/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@return エラーコード
*/
error_code ErrMemory::sendData(void* msg, size_t size)
{
	if(NULL == msg) return 0;
	if(size <= 0) return 0;
	Sema  sem(errorInfo->sem);
	memcpy(static_cast<void*>(&errorInfo->errData), msg, sizeof(respCode));
	///データセットフラグON
	errorInfo->dataSetFlg = true;
	return 0;
}

/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@param placement [in] 送信キューにキューイングする位置（MAUIメッセージ参照のこと）
	@return エラーコード
*/
error_code ErrMemory::sendData(void* msg, size_t size, MSG_PLACEMENT placement)
{
	return this->sendData(msg, size);
}

/** 
	@brief 通信の終了
	@return エラーコード
	無処理
*/
error_code ErrMemory::endComm()
{
	/** 何もしない **/
	return 0;
}

/** 
	@brief リソース開放
	@return なし
*/
void ErrMemory::destroy()
{
	char* _areaName = MACRO_ERROR_MEMORY;
	u_int32 tylang = 0;
	_os_unload(_areaName, tylang);
	errorInfo = NULL;
}

/**
	@brief デストラクタ
*/
ErrMemory::~ErrMemory()
{
}
