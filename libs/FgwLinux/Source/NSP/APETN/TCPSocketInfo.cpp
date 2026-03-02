/**
	@file TCPSocketInfo.cpp
	@brief TCPソケット共有管理
*/
#include <netdb.h>
#include <time.h>
#include <sys/types.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <linux/ioctl.h>

#include "ApEtn.h"
#include "myprofile.h"
#include "TCPSocketInfo.h"
#include "SharedData.h"

#define IO_ASYNC 1

pthread_mutex_t* TCPSocketInfo::mtx;

/**
	@brief ソケットのコネクトとオプション設定
	@param socketNo [in] ソケットディスクリプタ
	@param ix [in] ホスト配列番号
	@retval true:成功
	@retbal false:失敗
*/
static bool connectHost(int socketNo, int ix)
{
	static const int RETRY_COUNT = 5;
	struct sockaddr_in socketAddr;

	memset(&socketAddr, 0, sizeof(socketAddr)); 
	socketAddr.sin_family      = AF_INET;
	socketAddr.sin_port        = htons(SD->getPortNo(ix)); 
	socketAddr.sin_addr.s_addr = SD->getIpAddr(ix);

	int noblock = IO_ASYNC;
	ioctl(socketNo, FIONBIO, &noblock);
	if( connect( socketNo, (struct sockaddr *) &socketAddr, sizeof(sockaddr_in)) >= 0 ) {
		return	true;
	}

	int	errNo = errno;
	DBGTRACE("connect:errno=%d host:%d\n",errNo,ix);
	switch (errNo) {
	case EISCONN:
		return true;

	case EINPROGRESS:
		for (int ii=0; ii < RETRY_COUNT; ii++) {
			//ソケットが書込可能になるか、タイムアウトするまで待つ
			struct timeval tv; 
			fd_set socketSet;
			FD_ZERO(&socketSet);
			FD_SET(socketNo, &socketSet);
			tv.tv_sec  = 0;		// 0s
			tv.tv_usec = SD->getConnWaitTime() * 1000;	// usec
			if ( select(socketNo+1, &socketSet, NULL, NULL , &tv) > 0 ) {
				if(FD_ISSET(socketNo, &socketSet)){
					DBGTRACE("connect: OK after waiting\n");
					return true;
				}
			}

			//ソケットの接続を確認する
			if ( connect( socketNo, (struct sockaddr *) &socketAddr, sizeof(sockaddr_in)) >= 0) {
				DBGTRACE("connect: OK on retry\n");
				return true;
			}

			errNo = errno;
			if (errNo == EISCONN) {
				DBGTRACE("connect: OK on retrying\n");
				return true;
			}
		}

		DBGTRACE("connect:retry over\n");
		break;

	default:
		break;
	}

	return false;
}

/**
	@brief ソケット作成とコネクト
	@param host [in] ホスト配列番号
	@return ソケットディスクリプタ
*/
int TCPSocketInfo::_open(int ix)
{
	const TCPHostInfo&	hostInf = SD->getHostInfo(ix);
		
	int socketNo =  socket(AF_INET , SOCK_STREAM , 0);
	if (socketNo < 0 ) return CLOSE;

	int optval = 1;
	setsockopt( socketNo, SOL_SOCKET , SO_REUSEADDR, &optval, sizeof(optval) );
	setsockopt( socketNo, IPPROTO_TCP , TCP_NODELAY ,&optval, sizeof(optval) );
	ushort bufSize = hostInf.sendBufSize;
	if (bufSize > 0) {
		setsockopt(socketNo, SOL_SOCKET, SO_SNDBUF, &bufSize, sizeof(int));   
	}
	bufSize = hostInf.recvBufSize;
	if (bufSize > 0) {
		setsockopt(socketNo, SOL_SOCKET, SO_RCVBUF, &bufSize, sizeof(int));
	}
	if (connectHost(socketNo, ix)) {
		return socketNo;
	}
	else
	{
		close(socketNo);
	}
	
	return NOT_CONNECT;
}

/**
	@brief ソケットのオープン
	@param ix [in] ホスト配列番号
	@return ソケットディスクリプタ
*/
int TCPSocketInfo::openSocket(int ix)
{
	DWORD ticks = getTicks();
	bool reopenFlag = 0 < (int)( ticks - sock[ix].opendTime - SD->getHostInfo(ix).keepAliveTime );
	if (sock[ix].sock == CLOSE || reopenFlag) {
		if (sock[ix].sock != CLOSE) {
			close(sock[ix].sock);
			sock[ix].sock = CLOSE;
			DBGTRACE("Close sock Line=%d\n",__LINE__);
		}

		int socket = _open(ix);
		if (socket == NOT_CONNECT) return NOT_CONNECT;
		sock[ix].sock = socket;
		if (sock[ix].sock == CLOSE) {
			return CLOSE;
		}
	}

	sock[ix].opendTime = ticks;
	return sock[ix].sock;
}

/**
	@brief ソケットのオープン
	@param ix [in] ホスト配列番号
*/
void TCPSocketInfo::closeSocket(int ix)
{
	if (sock[ix].sock != CLOSE) {
		DBGTRACE("Close sock Line=%d\n",__LINE__);
		close(sock[ix].sock);
		sock[ix].sock = CLOSE;
		sock[ix].opendTime = 0;
	}
}

/**
	@brief コンストラクタ
*/
TCPSocketInfo::TCPSocketInfo()
{
	int	hostCount = SD->getHostCount();

	mtx  = new pthread_mutex_t[hostCount];
	sock = new struct sockInfo[hostCount];

	if (!mtx || !sock) {
		delete mtx;
		delete sock;
		sock = NULL;
		mtx = NULL;
	} else {
		for (int ix=0; ix < hostCount; ix++) {
			pthread_mutex_init( &mtx[ix], NULL );
			sock[ix].sock = CLOSE;
			sock[ix].opendTime = 0;
		}
	}
}

/**
	@brief 唯一のインスタンスの取得
	@return ソケット情報クラスのインスタンス
*/
TCPSocketInfo &TCPSocketInfo::getInstance()
{
	static TCPSocketInfo obj;
	return obj;
}

/**
	@brief 指定ソケットを持つホスト配列番号の検索
	@param socket [in] ソケットディスクリプタ
*/
int TCPSocketInfo::getHostNo(int socket) const
{
	for (int ix = 0; ix < sockCount; ix++) {
		if (sock[ix].sock == socket) {
			return ix;
		}
	}
	return NOT_FOUND;
}

/**
	@brief 全ソケットのクローズ
*/
void TCPSocketInfo::closeInstance()
{
	for (int ix = 0; ix < sockCount; ix++) {
		close(sock[ix].sock);
		sock[ix].sock = CLOSE;
	}
}


/**
	@brief ソケット操作のアンロック
	@param ix [in] ホスト配列番号
	@param timeoutMsec [in] タイムアウト秒
*/
bool TCPSocketInfo::isTimeout(int ix, u_int32 timeoutMSec) const
{
	if (sock[ix].opendTime > 0) {
		u_int32 ticks = getTicks();
		bool ret = 0 < (int)( ticks - sock[ix].opendTime - timeoutMSec );
		if(ret)
			DBGTRACE("socket timeout hostno=%d!\n", ix);
		return ret;
	}

	return false;
}

