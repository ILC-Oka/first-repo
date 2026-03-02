/** @file
	@brief OS-9パイプ処理クラス・実装部
	ID毎にプロセス間通信を行う
*/
#include "CprocCommonInclude.h"

#include "pipe.h"

#ifdef _LINUX
#include <sys/stat.h>
#include <limits.h>
#include <fcntl.h>
#include <assert.h>
#include <errno.h>
#include <sys/mman.h>
#endif
void *addr = NULL;
size_t length = 0;
#ifdef DMALLOC
#include "dmalloc.h"
#endif


/** 
定数定義
*/


Pipe::Pipe()
#ifdef _LINUX
 : fd(-1), processID(-1)
#else
 : pathId(-1), eventId(-1), processID(-1)
#endif
{
}

/** 
	@brief 通信の開始
	@param no [in] ID
	@param bufsize [in] 通信データサイズ
	@return エラーコード
*/
error_code Pipe::startComm(int no, size_t bufsize)
{
#ifdef _LINUX
	char 	memname[255];
	char	memPath[255];
	uid_t 	id;
	int 	error;
	struct stat stat;
	id = getuid();
	snprintf(memname, sizeof(memname), "%s-%d-%d", "FINS_ERR",id,no );
	sprintf(memPath,"/dev/shm/%s",memname);
	if(access(memPath,F_OK))
	{
		fd = shm_open(memname, O_RDWR | O_CREAT, 0666);
		error = ftruncate(fd, 20);
		if (-1 == error) {
			perror("ftruncate failed");
		}
	}
	else
	{
	fd = shm_open(memname, O_RDWR, 0666);
	}

	if (-1 == fd) {
		perror("shm open failed");
		//exit(EXIT_FAILURE);
		return -1;
	}

	error = fstat(fd, &stat);
	length = stat.st_size;
	addr = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (MAP_FAILED == addr) {
		perror("mmap failed");
		//exit(EXIT_FAILURE);
		return -1;
	}
	else
		return 0;

#else
	if (_os_create(pipeName, FAM_READ | FAM_WRITE,
				   &pathId, FAP_READ | FAP_WRITE) == EOS_CEF){
		if (_os_open(pipeName, S_IREAD | S_IWRITE, &pathId) != 0){
			return ERROR;
		}
	}
	sprintf(evettName,"%s%d", EVENT_NAME_HEAD, no);
	error_code err = _os_ev_creat(-1, 1, MP_WORLD_ACCESS, 
									&eventId, evettName, 0, MEM_ANY);
	if(err != 0) {
		 err = _os_ev_link(evettName, &eventId);
	}
	return err;
#endif
}
/** 
	@brief 通信の開始
	@param no [in] ID
	@param bufsize [in] 通信データサイズ
	@param procID [in] プロセス識別ID
	@return エラーコード
*/
error_code Pipe::startComm(int no, size_t bufsize, int procID)
{
	processID = procID;
	return startComm(no, bufsize);
}

/** 
	@brief データの受信
	@param msg [out] 受信バッファ
	@param size [out] 通信バッファサイズ
	@return エラーコード
*/
error_code Pipe::recvData(void* msg, size_t size)
{
#ifdef _LINUX
	ssize_t ret;
	int i;
	char dummy[20] = {0};
	memcpy(msg,addr,size);

	ret = memcmp(msg,(void *)dummy,size);
	if (ret == 0)
	{
		return -1;
	}
	else
	{
		memset(addr,0,length);
		return 0;
	}
#else
	u_int32 _count = size;
	int err = _os_read(pathId, msg, &_count);
	return err;
#endif
}

/** 
	@brief データの受信
	@param msg [out] 受信バッファ
	@param size [out] 通信バッファサイズ
	@param type [in] メッセージタイプ（MAUIメッセージ参照のこと）
	@return エラーコード
*/
error_code Pipe::recvData(void* msg, size_t size, MSG_BLOCK_TYPE type)
{
#ifdef _LINUX

	return recvData(msg, size);

#else
	int32 value;
	error_code err;

	if (MSG_NOBLOCK == type){
		err = _os_ev_read(eventId, &value);
		if (0 != err || value < 1) return EOS_EOF;
	}
	signal_code signal;
	u_int ev_min = 1;
	u_int ev_max = 0xffff;
	do {
		err = _os_ev_wait(eventId, &value, &signal, ev_min, ev_max);
	} while (err != 0);
	return recvData(msg, size);
#endif
}

/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@return エラーコード
*/
error_code Pipe::sendData(void* msg, size_t size)
{
#ifdef _LINUX
	memcpy(addr,msg,size);
	return 0;
#else
    int32       value;
	u_int32 _count = size;
	error_code ret = _os_ev_signal(eventId, &value, 0);
	if (ret != 0) return ret;
	int err = _os_write(pathId, msg, &_count);
	return err;
#endif
}

/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@param placement [in] 送信キューにキューイングする位置（MAUIメッセージ参照のこと）
	@return エラーコード
*/
error_code Pipe::sendData(void* msg, size_t size, MSG_PLACEMENT placement)
{
	return sendData(msg, size);
}

/** 
	@brief 通信の終了
	@return エラーコード
*/
error_code Pipe::endComm()
{
#ifdef _LINUX
	int ret = close(fd);
	int ret2 = munmap(addr,length);
	if(ret == 0 && ret2 == 0)
	{
		return 0;
	}
	else
	{
		return -1;
	}
#else
	_os_ev_unlink(eventId);
	return _os_close(pathId);
#endif
}


/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@return エラーコード
*/
error_code Pipe::sendData(MESSAGE_BUF* msg, size_t size)
{
	//プロセスIDをセットしておく
	msg->inf.proc_ID = processID;
	return sendData((void*)msg, size);
}


