/** @file
	@brief メッセージキュークラス・宣言部
*/
#ifndef  __COMM_QUEUE_H__
#define  __COMM_QUEUE_H__

#include <errno.h>
#include <memory.h>
#include "CommProc.h"
#include "mes_common.h"
#include "CNSBaseQueue.h"


using namespace CprocMessage;

const int QUEUE_SIZE = 20;
const int QUEUE_NAME_LEN = 17;
const int SIZE_OF_MESSAGE_BUF = 156704;
#define MAX_MSG_COUNT  6 //許容最大メッセージ数

struct MESSAGE_INF{
	int size; ///< メッセージサイズ
	int packetSize; ///< メッセージを格納するために確保したエリアサイズ
	unsigned char* msg_ptr; ///< バッファサイズ
	MESSAGE_INF* next_ptr; ///< 次のメッセージへのポインタ
} ;


#ifdef _LINUX

struct _mutex{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	bool bUpdate;
};

typedef struct {
	struct _mutex var;
	int total_num; ///< キューイングされている総数
	unsigned long useableAreaSize; ///< 利用可能なエリアサイズ
	MESSAGE_INF* next_set;  ///< 次にセットされるキューの末尾
	MESSAGE_INF* next_get;  ///< 次に取得されるキューの先頭
	unsigned long next_Bufpos; ///< 次にセットされるバッファの位置
	unsigned char pBuf[MAX_MSG_COUNT * sizeof(MESSAGE_BUF)];
} CommQueueMemory;

#else //_LINUX

typedef struct {
	semaphore sem;
	int total_num; ///< キューイングされている総数
	unsigned long useableAreaSize; ///< 利用可能なエリアサイズ
	MESSAGE_INF* next_set;  ///< 次にセットされるキューの末尾
	MESSAGE_INF* next_get;  ///< 次に取得されるキューの先頭
	unsigned long next_Bufpos; ///< 次にセットされるバッファの位置
	unsigned char pBuf[MAX_MSG_COUNT * sizeof(MESSAGE_BUF)];
} CommQueueMemory;

#endif //_LINUX

/** @class
	@brief メッセージキュークラス
*/
class CommQueue : public CommProc{
public:
	/// コンストラクタ
	CommQueue(char* areaName);
	virtual error_code startComm(int no, size_t bufsize, int procID);
	virtual error_code recvData(void* msg, size_t size);
	virtual error_code recvData(void* msg, size_t size, MSG_BLOCK_TYPE type);
	virtual error_code sendData(void* msg, size_t size);
	virtual error_code sendData(void* msg, size_t size, MSG_PLACEMENT placement);
	virtual error_code endComm();
	error_code startComm(int no, size_t bufsize);
	error_code sendData(MESSAGE_BUF* msg, size_t size);
	int getTotalMsgNum(){return qBuf->total_num;};
	/// デストラクタ
	~CommQueue();
private:
	char queueName[QUEUE_NAME_LEN];  ///< キュー名
	int processID;    ///< プロセス識別用ID
	int messageSize;  ///< メッセージのサイズ
	const size_t qSize;  ///< キューのサイズ
	CommQueueMemory *qBuf;  ///< キュー本体へのポインタ
	event_id eventId;  ///< イベントID
	char eventName[QUEUE_NAME_LEN];  ///< イベント名
};

#endif //__COMM_QUEUE_H__
