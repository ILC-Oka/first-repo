/**
	@file TCPCommunicator.cpp
	@brief TCP通信処理
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */

#include <netdb.h>
#include <time.h>
#include <sys/types.h>
#include <netinet/tcp.h>
#include <stdio.h>

#include "ApEtn.h"
#include "TCPCommunicator.h"
#include "SharedData.h"
#include "FinsRequestTemporaryStorage.h"


/**
	@brief タイムアウトエラーをアプリ側に送信
	@param errSender エラー送信処理のインスタンス
	@return 削除したコマンド数
*/
int TCPReceiver::sendTimeout(FinsSender &errSender)
{
	FinsMessageArray	msgs;
	Rs->getTimeoutMessage(msgs);
	int count = 0;
	for (FinsMessage *finsmsg = msgs.start(); finsmsg; finsmsg = msgs.next()) {
		if (finsmsg) {
			TCPSocketInfo::getInstance().closeSocket(finsmsg->getHostNo());  ///タイムアウトしたホストのソケットをクローズ
			errSender.setMessage(finsmsg);
			errSender.execute();
			delete finsmsg;
			count++;
		}
	}
	return count;
}


///----  TCPReceiver::TCPRecvBufList  ----------------------------------------------------------------------///
/**
	@brief コンストラクタ
*/
TCPReceiver::TCPRecvBufList::TCPRecvBufList()
: buf(NULL), pos(0), startPos(0)
{
	int hostCount = SD->getHostCount();
	buf = new TCPCommInfo[hostCount];
	if (buf) {
		for (int ix = 0; ix < hostCount; ix++) {
			const TCPHostInfo&	host = SD->getHostInfo(ix);
			buf[ix].hostNo = host.hostNo;
			buf[ix].msg.createBuffer(host.recvBufSize);
		}
	}
}

/**
	@brief デストラクタ
*/
TCPReceiver::TCPRecvBufList::~TCPRecvBufList()
{
	int	hostCount = SD->getHostCount();
	for (int i=0; i < hostCount; i++) {
		buf[i].msg.clear();
	}
	delete buf;
}

/**
	@brief シーケンシャルアクセスの開始
	@return 受信バッファオブジェクトのインスタンス
*/
TCPCommInfo *TCPReceiver::TCPRecvBufList::start(int _pos)
{
	if (!buf) return NULL;
	if (_pos == NEXT_POSITION) {
		pos++;
		pos %= SD->getHostCount();
	}
	startPos = pos;
	return &buf[startPos];
}

/**
	@brief シーケンシャルアクセスでの「次」のインスタンス取得
	@return 受信バッファオブジェクトのインスタンス
*/
TCPCommInfo *TCPReceiver::TCPRecvBufList::next()
{
	pos %= SD->getHostCount();
	if (pos == startPos) return NULL;
	return &buf[pos];
}


///---- TCPReceiver------------------------------------------------
/**
	@brief 受信可能なデータを受信する
	@param socketSet [in] 受信可能ソケット判定用のfd_setオブジェクト
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 0: 正常終了
	@retval 0x0204: ビジー
*/
long TCPReceiver::getData(fd_set&	socketSet)
{
	int	hostCount = SD->getHostCount();
	for (int ix = 0; ix < hostCount; ix++ ) {
		TCPCommInfo* it = list.get(ix);
		int timeoutMSec = SD->getTimeoutMSec(ix);
		sockInfo.lock(ix);
		if (sockInfo.isOpen(ix) && !sockInfo.isTimeout(ix, timeoutMSec)) {
			int sock = sockInfo.getSocket(ix);
			if(FD_ISSET(sock, &socketSet)){
				long err = 0;
				long recvByteNum = recv(sock, it->msg.getCurrent(), it->msg.getRestBufLen(), 0);
				if (recvByteNum <= 0) {
					sockInfo.closeSocket(ix);
					it->msg.clear();
					if (recvByteNum < 0) {
						//ソケットがクローズされた
						err = 0x0204;
					}
				} else {
					it->msg.addDataLen(recvByteNum);
					it->msg.setHostNo(ix);
					buffer = &it->msg;
#ifdef APETNTRACE
					DBGTRACE("TCPrecv:");
					for (uint i=0;i<it->msg.getDataLen();i++)
						DBGTRACE("%02x",(it->msg.getBuffer())[i]);
					DBGTRACE("\n");
#endif
				}
				sockInfo.unlock(ix);
				return err;
			}
		} else {
			sockInfo.closeSocket(ix);
			if (sockInfo.isTimeout(ix, timeoutMSec))
				it->msg.clear();
		}
		sockInfo.unlock(ix);
	}

	return 0x0204;
}

/**
	@brief 受信可能なデータを確認し、受信処理を実施
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 0: 正常終了
	@retval 0x0204: ビジー
*/
long TCPReceiver::receive()
{
	int	hostCount = SD->getHostCount();
	fd_set socketSet;
	int maxSocket = -1;
	FD_ZERO(&socketSet);
	for (int ix = 0; ix < hostCount; ix++) {
		sockInfo.lock(ix);
		int sock = sockInfo.getSocket(ix);
		if (sock > sockInfo.CLOSE){
			FD_SET(sock, &socketSet);
			if (maxSocket < sock)
				maxSocket = sock;
		}
		sockInfo.unlock(ix);
	}

	if (maxSocket > -1) {
		// 50000us=50ms	slectに設定するタイムアウト時間は 10ms/25ms/50ms/100ms での性能測定を行ない、
		// 処理速度、CPU使用率の改善率ともに高かった 50ms の設定とした。
		tv.tv_sec  = 0;		// 0s
		tv.tv_usec = 500000;	
		int ret = select(maxSocket+1, &socketSet, NULL, NULL , &tv);
		if (ret < 0) {
			ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
			return APETN_FATAL_ERROR;
		} else if (ret == 0) {
			return 0x0204;
		}
	} else {
		///ヒマなときにタイムアウトエラーを処理する
		sendTimeout(errorSender);
	}
	return getData(socketSet);
}

/**
	@brief TCP受信処理
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 0: 正常終了
*/
long TCPReceiver::execute()
{
	if ( Rs->empty() ){
		tv.tv_sec  = 0;			//  0s
		tv.tv_usec = 500000;	// 50msec
		select(0, NULL, NULL, NULL , &tv);
		return	0;
	}

	if (! list.start() ) {
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}

	long err;
	do {
		err = receive();
		if (err == 0x0204) {
			sendTimeout(errorSender);
		}
	} while(err > 0);
	return err;  ///正常終了 or 致命的なエラー
}


///----  TCPSender  -----------------------------------------------------------------------------------///
/**
	@brief TCP送信処理実施
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 0: 正常終了
	@retval 0x0104: 送信不可能状態
	@retval 0x0201: ホスト不在
	@retval 0x0204: ビジー
*/
long TCPSender::transmit()
{
	int hostNo = buffer->getHostNo();
	int socketNo = sockInfo.openSocket( hostNo );
	if (socketNo == sockInfo.CLOSE) {
		return 0x0104;
	} else if (socketNo ==sockInfo.NOT_CONNECT) {
		return 0x0204;
	} else if (socketNo == sockInfo.NOT_FOUND){
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}

#ifdef APETNTRACE
	uchar *temp =(uchar*)buffer->getBuffer();
	 DBGTRACE("TCPsend:");
	for (uint i=0; i < buffer->getDataLen(); i++) DBGTRACE("%02x",temp[i]);
	DBGTRACE("\n");
#endif

	// 送信開始時時刻をセット
	sockInfo.updateOpendTime( hostNo );

	int sendByteNo = send(socketNo, buffer->getBuffer(), buffer->getDataLen(), 0);
	if (sendByteNo == -1) {
		DBGTRACE("TCPsend errno:%d\n",errno);
		switch (errno) {
		case EMSGSIZE:
			return 0x0104;
		case EHOSTUNREACH:
			return 0x0201;
		case ENOBUFS:
		case EWOULDBLOCK:
		case ENOTCONN:
			return 0x0204;
		case ECONNREFUSED:
			ERROR_PRINT("error ECONNREFUSED : close->re-open\n");
			sockInfo.closeSocket(hostNo);
			return 0x0204;			
		default:
			ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
			return 0x0204;  //リファレンスに記載のない妙なerrnoの場合はBUSYとしておく
		}
	}
	return 0;
}


/**
	@brief TCP送信処理開始
	@retval APETN_FATAL_ERROR: 致命的なエラー
	@retval 0: 正常終了
	@retval 0x0104: 送信不可能状態
	@retval 0x0204: ビジー
*/
long TCPSender::execute()
{
	if (Rs->empty()){
		return	0;
	}

	if (!buffer) {
		ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
		return APETN_FATAL_ERROR;
	}

	sockInfo.lock(buffer->getHostNo());
	long err = transmit();
	sockInfo.unlock(buffer->getHostNo());
	return err;
}

