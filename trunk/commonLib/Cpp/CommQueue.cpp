/** @file
	@brief メッセージキュークラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CommQueue.h"
#include "sema.h"
#include "t_buzzer.h"
#include "mutex.h"
//#include "os9000_dummy.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define SERVER_KEY_PATHNAME "/fr0/fgw/fisend"
#define PROJECT_ID 'M'
#define QUEUE_PERMISSIONS 0660
#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
	@brief コンストラクタ
	@param データモジュール名
*/
CommQueue::CommQueue(char* areaName)
 : processID(-1), qSize(QUEUE_SIZE), messageSize(0), eventId(0)
{
	if (NULL == areaName)
	{
		return;
	}
	
	if (strlen(areaName) >= QUEUE_NAME_LEN)
	{
		return;
	}

	u_int32 *mod_exec;
	mh_com  *mod_head;
	u_int16 attrev = mkattrevs(MA_REENT, 0); /* MA_REENT: module share */
	u_int16 tylang = 0;

	strcpy(queueName, areaName);

	if(_os_link(&areaName, &mod_head, (void**)&mod_exec, &tylang, &attrev) == 0)
	{
		qBuf = (CommQueueMemory*)mod_exec;
	}
	else
	{
		exit(-1);
	}
	
	strcpy(eventName, "RUN_CPROC_MSG_Q");
	error_code err = _os_ev_creat(-1, 1, MP_WORLD_ACCESS, &eventId, eventName, 0, MEM_ANY);
	if(err != 0)
	{
		 _os_ev_link(eventName, &eventId);
	}

#ifdef _LINUX
	Mutex mutex( qBuf->var.mutex, qBuf->var.cond );
#else //_LINUX
	Sema sem(qBuf->sem);
#endif //_LINUX
	if( qBuf->useableAreaSize == 0 && qBuf->total_num == 0)
	{
		qBuf->useableAreaSize = sizeof(qBuf->pBuf);
	}
}

/** 
	@brief 通信の開始
	@param no [in] ID (未使用)
	@param bufsize [in] 最大通信データサイズ
	@return エラーコード
*/
error_code CommQueue::startComm(int no, size_t bufsize)
{
	return startComm(no, bufsize, 0);
}

/** 
	@brief 通信の開始
	@param no [in] ID (未使用)
	@param bufsize [in] 最大通信データサイズ
	@param procID [in] プロセス識別ID
	@return エラーコード
*/
error_code CommQueue::startComm(int no, size_t bufsize, int procID)
{
	messageSize = bufsize;
	processID = procID;
	return 0;
}

/** 
	@brief データの受信
	@param msg [out] 受信バッファ
	@param size [out] 通信バッファサイズ
	@return エラーコード
*/
error_code CommQueue::recvData(void* msg, size_t size)
{
	if( msg == NULL || size <= 0)
	{
		return 0;
	}
	
#ifndef NO_USE_ERROR_EVENT
	signal_code signal;
	u_int ev_min = 1;
	u_int ev_max = 0xffff;
	int32 value;
#ifdef _LINUX
	Mutex mutex( qBuf->var.mutex, qBuf->var.cond );
	
	// RUN側で共有メモリが更新されていないならWaitする
	if( false == qBuf->var.bUpdate ){
		mutex.Wait();
	}

	// RUN側でtrueにしているはず
	if( false == qBuf->var.bUpdate ){
		// assertする場合は、RUN側でフラグを立てずに(共有メモリを更新せずに)にBroadcastをしているはず
		printf("qBuf->var.bUpdate == false:ERROR\n");
		assert(0);
		return 0;
	}
#else //_LINUX
	_os_ev_wait(eventId, &value, &signal, ev_min, ev_max);
#endif //_LINUX
#endif //NO_USE_ERROR_EVENT
	
#ifndef _LINUX
	Sema sem(qBuf->sem);
#endif //_LINUX

	if (0 == qBuf->total_num)
	{
		return EOS_EOF;
	}
	
	//何も無い時は先頭
	if(qBuf->next_get == (MESSAGE_INF*)NULL)
	{
		qBuf->next_get = (MESSAGE_INF*)qBuf->pBuf;
	}
	else
	{
		MESSAGE_INF* tmp = qBuf->next_get;
		//その次にある奴をセット
		qBuf->next_get = qBuf->next_get->next_ptr;
		//すでに取ったエリアは初期化する
		qBuf->useableAreaSize += tmp->packetSize;
		memset( tmp->msg_ptr, 0, tmp->size);
		memset(tmp, 0, sizeof(MESSAGE_INF));
		
	}
	
	if( qBuf->next_get == NULL ) 
	{
		return EOS_EOF;
	}
	
	int offset = sizeof(MESSAGE_INF);
	qBuf->next_get->msg_ptr = (unsigned char*)(&qBuf->pBuf[offset]);
	
	if( size >= qBuf->next_get->size )
	{
		memcpy(msg, qBuf->next_get->msg_ptr, qBuf->next_get->size);
	}
#if 0
	MESSAGE_BUF *tmpBuf = (MESSAGE_BUF *)&qBuf->qBuf[qBuf->next_get][0];
	memcpy(msg, tmpBuf, tmpBuf->inf.bufSize + sizeof(CPROC_MSG));
	qBuf->next_get++;
	if( qBuf->next_get >= qSize )
	{
		qBuf->next_get = 0;
	}
#endif

	qBuf->total_num--;
	
	// 共有メモリよりデータを取得したので、更新フラグを下げる
	qBuf->var.bUpdate = false;
	mutex.Broadcast();
	
	return 0;
}

/** 
	@brief データの受信
	@param msg [out] 受信バッファ
	@param size [out] 通信バッファサイズ
	@param type [in] メッセージタイプ (未使用)
	@return エラーコード
*/
error_code CommQueue::recvData(void* msg, size_t size, MSG_BLOCK_TYPE type)
{
	return recvData(msg, size);
}

/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@return エラーコード
*/
error_code CommQueue::sendData(void* msg, size_t size)
{
	
#ifdef _LINUX
	Mutex mutex( qBuf->var.mutex, qBuf->var.cond );
	
	// 共有メモリがCproc側で読まれてないならWaitする
	if( true == qBuf->var.bUpdate )
	{
		mutex.Wait();
	}
	
	// Cproc側でfalseにしているはず
	if( true == qBuf->var.bUpdate )
	{
		// assertする場合は、Cproc側でフラグを下ろさずににBroadcastをしているはず
		assert(0);
		return 0;
	}
	
#else //_LINUX
	Sema sem(qBuf->sem);
#endif //_LINUX

	if (qBuf->total_num == qSize)
	{
		return 0;
	}
	if( size > sizeof( qBuf->pBuf ) || msg == NULL )
	{
		return 0;
	}

	//次のデータをセットするのに必要なサイズの考慮
	int memorySize = 0;
	div_t  d = div( (int)size, (int)sizeof(MESSAGE_INF));
	if( d.rem > 0 )
	{
		memorySize = (d.quot+1)*sizeof(MESSAGE_INF);
	}
	else
	{
		memorySize = size;
	}
	
	if( qBuf->total_num == 0 )
	{
		//キュー内にメッセージが無い場合は先頭にもどす
		qBuf->next_set = (MESSAGE_INF*)qBuf->pBuf;
		qBuf->next_get = (MESSAGE_INF*)NULL;
		qBuf->next_Bufpos = 0;
		qBuf->useableAreaSize = sizeof(qBuf->pBuf);
		memset(qBuf->pBuf, 0, sizeof(qBuf->pBuf));
	}
	else
	{
		//次のエリアを作る。
		unsigned long nexPosTmp = qBuf->next_Bufpos + memorySize;
		if( nexPosTmp >= sizeof(qBuf->pBuf))
		{
			//キューの後ろまできたら次にセットするのは先頭
			MESSAGE_INF* tmp = (MESSAGE_INF*)qBuf->pBuf;
			if( tmp->size > 0 )
			{
				//先頭エリアにはすでにメッセージが詰まっている
				return 0;
			}
			
			int aSize = sizeof(qBuf->pBuf) - qBuf->next_Bufpos;
			qBuf->next_set->packetSize += aSize;
			qBuf->useableAreaSize -= aSize;
			qBuf->next_Bufpos = 0;
		}
	}
	
	if( qBuf->useableAreaSize >= memorySize )
	{
		qBuf->next_set->next_ptr = (MESSAGE_INF*)(&qBuf->pBuf[qBuf->next_Bufpos]);
		qBuf->next_set = qBuf->next_set->next_ptr;
		
		// msgのサイズ
		qBuf->next_set->size = size;
		
		// msgをコピーする位置を決め、コピーする
		qBuf->next_Bufpos += sizeof(MESSAGE_INF);
		qBuf->next_set->msg_ptr = (unsigned char*)(&qBuf->pBuf[qBuf->next_Bufpos]);
		memcpy(qBuf->next_set->msg_ptr, msg, size);
		
		// MESSAGE_INFのサイズ
		qBuf->next_set->packetSize = memorySize;
		
		qBuf->next_Bufpos += memorySize;
		qBuf->useableAreaSize -= memorySize;
		qBuf->next_set->next_ptr = NULL;
		qBuf->total_num++;
	}

	error_code ret = 0;
#ifndef NO_USE_ERROR_EVENT
    int32       value;
	u_int32 _count = size;
#ifdef _LINUX
	// 共有メモリを更新したので、更新フラグを立てる
	qBuf->var.bUpdate = true;
	mutex.Broadcast();
	/*struct msgbuf message;
	key_t msg_queue_key;
	int qid;

    if ((msg_queue_key = ftok (SERVER_KEY_PATHNAME, PROJECT_ID)) == -1) {
        perror ("ftok");
        exit (1);
    }
    if ((qid = msgget (msg_queue_key, IPC_CREAT | 0660)) == -1) {
        perror ("msgget");
       exit (1);
    }
    message.mtype = 1;
    if ((ret=msgsnd (qid, &message, sizeof (message), 0)) == -1) {
        perror ("msgget");
//        exit (1);
    }*/
#else //_LINUX
	ret = _os_ev_signal(eventId, &value, 0);
#endif //_LINUX

#endif //NO_USE_ERROR_EVENT
	return ret;
}

/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@param placement [in] 送信キューにキューイングする位置 (未使用)
	@return エラーコード
*/
error_code CommQueue::sendData(void* msg, size_t size, MSG_PLACEMENT placement)
{
	return sendData(msg, size);
}

/** 
	@brief 通信の終了
*/
error_code CommQueue::endComm()
{
	u_int32 tylang = 0;
	_os_unload(queueName, tylang);
	_os_ev_unlink(eventId);
	return 0;
}

/** 
	@brief データの送信
	@param msg [out] 送信データ
	@param size [out] 送信データサイズ
	@return エラーコード
*/
error_code CommQueue::sendData(MESSAGE_BUF* msg, size_t size)
{
	msg->inf.proc_ID = processID;
	return sendData((void*)msg, size);
}


/**
	@brief デストラクタ
*/
CommQueue::~CommQueue()
{
}
