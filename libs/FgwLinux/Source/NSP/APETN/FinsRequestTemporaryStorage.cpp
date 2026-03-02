/*
 * FinsSharedData.cpp
 *
 *  Created on: 2010/05/18
 *      Author: aimnext
 */
#include "ApEtn.h"
#include "myprofile.h"
#include "FinsRequestTemporaryStorage.h"
#include "SharedData.h"
#include <finshead.h>
#include <finspdu.h>
#include <FgwConfig.h>
#include <sys/time.h>

pthread_mutex_t  FinsRequestTemporaryStorage::mtx = PTHREAD_MUTEX_INITIALIZER;

extern u_int32	getTicks(void);
u_int32 getTicks(void)
{
	DWORD	ticks;
	struct timeval nowtv;
	gettimeofday(&nowtv, NULL);

	nowtv.tv_sec &= 0xFFFF;
	nowtv.tv_usec /= 1000;

	ticks = (nowtv.tv_sec * 1000) + nowtv.tv_usec;

	return	ticks;
}

/**
 @brief  シングルトンクラスのインスタンス取得関数
 @param 	なし
 @return 	FinsRequestTemporaryStorage&
 */
 FinsRequestTemporaryStorage* FinsRequestTemporaryStorage::getInstance()
{
	static FinsRequestTemporaryStorage obj;  //instance
	return &obj;
}

/**
 @brief  データの追加
		copy the fins request to shared  memory
		FinsのMessageをコピーしてリストに追加します。
 @param 	FinsMessage *data	[i]	：	追加するデータ
 @return 	bool	処理結果	true..成功、false..失敗
 */
bool FinsRequestTemporaryStorage::insert(FinsMessage *data)
{
	Thread_Unsuspendable t;
	MutexLock l(&mtx);

	// data must not be NULL , and key must not already exist
	if (!data) { return false; } 
	
	//関数getDataByKey()にmtxが開放されてしまうので、insert()のMutexが
	//意図通りに働けない
	//そもそも以下のチェックは必要ないと見られるので削除する。
	//if (getDataByKey(data->getSID())) { return false; } 
	
	FinsRequestInfos* newNode = new FinsRequestInfos;
	if (!newNode) return false;
	
	newNode->msg = *data;
	newNode->next = NULL;

	if (!_head) _head = newNode;
	FinsRequestInfos* node = _head;
	while(node->next) {node = node->next;}
	if (node != newNode)
		node->next = newNode;

	return true;
}

/**
 @brief  データの削除
 @param 	FinsMessage *data	[i]	：	削除対象transId
 @return 	bool	処理結果	true..成功、false..失敗
	// @paramをSIDからTransIdに変更。2015/11/02
 */
bool FinsRequestTemporaryStorage::remove(ushort transId)
{
	Thread_Unsuspendable t;
	MutexLock l(&mtx);
	
	return _remove(transId);
}

bool FinsRequestTemporaryStorage::_remove(ushort transId)	// SIDからTransIdに変更。2015/11/02
{
	if (!_head) {
		return false;
	}
	if (_head->getTransId() == transId){
		FinsRequestInfos* node = _head->next;
		delete _head;
		_head = node;
		return true;
	} else if (!_head->next) { return false; }

	FinsRequestInfos* node = _head;
	do {
		if(node->next){	// SIDからTransIdに変更。2015/11/02
			if (node->next->getTransId() == transId) {
				FinsRequestInfos* tmp = node->next->next;
				delete node->next;
				node->next = tmp;
				return true;
			}
		}
		node = node->next;
	} while(node);
	return false;
}

/**
 @brief  データの全削除
 @param 	なし
 @return 	bool	処理結果	true..成功、false..失敗
 */
bool FinsRequestTemporaryStorage::clear()
{
	Thread_Unsuspendable t;
	MutexLock l(&mtx);

	FinsRequestInfos* current = _head;
	FinsRequestInfos* next;

	while( current != NULL )
	{
		next = current->next;
		delete current;
		current = next;
	}
	_head = NULL;
	return _head == NULL;
}

/**
 @brief  リストサイズ取得
 @param 	なし
 @return 	リストサイズ
 */
unsigned int FinsRequestTemporaryStorage::size()
{
	Thread_Unsuspendable t;
	MutexLock l(&mtx);

	unsigned int mapSize = 0;
	FinsRequestInfos* current = _head;

	while (current != NULL)
	{
		mapSize++;
		current = current->next;
	}
	return mapSize;
}

/**
 @brief  指定したtransId(元ＳＩＤ)のデータを取得
 @param 	ushort transId	[i]		：	対象transId
 @return 	取得データ
// @paramをSIDからTransIdに変更。2015/11/02
 */
const FinsMessage* FinsRequestTemporaryStorage::getDataByKey(ushort transId)
{
	Thread_Unsuspendable t;
	MutexLock l(&mtx);

	if (!_head) return NULL;
	
	FinsRequestInfos* node = _head;
	do {
		if (node->getTransId() == transId) return &node->msg;	// SIDからTransIdに変更。2015/11/02
		node = node->next;
	} while(node);

	return NULL;
}

/**
@brief FinsRequestTemporaryStorageからタイムアウトのコマンド(コピー)を取得する
	@return 取得したメッセージの数
	必ずmsgsの中身をdeleteすること
*/
int FinsRequestTemporaryStorage::getTimeoutMessage(FinsMessageArray &msgs)
{
	Thread_Unsuspendable t;
	MutexLock l(&mtx);
	
	int count = 0;
	for (const FinsMessage *it = start(); it;) {
		bool timeout = isTimeout(); ///わかりにくい
		const FinsMessage *temp = next();
		if (timeout) {
			FinsMessage *msg = new FinsMessage(*it);
			msg->setErrorResponse(0x0205);
			msg->setDataLen(4);
			msgs.add(msg);
			_remove(it->getTransId());	// SIDからTransIdに変更。2015/11/02
			count++;
		}
		it = temp;
	}
	return count;
}

/**
 @brief  シーケンシャルアクセスを初期化し、先頭のデータを取得
 @param 	なし
 @return 	取得データ
 */
const FinsMessage *FinsRequestTemporaryStorage::start()
{
	now = _head;
	return now ? &now->msg : NULL;
}

/**
 @brief  シーケンシャルアクセスで、次のデータを取得
 @param 	なし
 @return 	取得データ
 */
const FinsMessage *FinsRequestTemporaryStorage::next()
{
	now = now->next;
	if (!now) return NULL;
	return &now->msg;
}

/**
 @brief  シーケンシャルアクセスで、現在のデータがタイムアウトしていないかを確認する
 @param 	なし
 @return 	true/false
 */
bool FinsRequestTemporaryStorage::isTimeout() const
{
	u_int32		ticks = getTicks();
	u_int32		timeoutMSec = SD->getTimeoutMSec(now->msg.getHostNo());
	return	0 < (int)(ticks - now->insertTime - timeoutMSec);
}
