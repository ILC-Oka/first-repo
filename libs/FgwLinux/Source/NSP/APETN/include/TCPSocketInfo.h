/**
	@file TCPSocketInfo
	@brief TCPソケット共有管理
*/
#ifndef __TCPSOCKETINFO_H__
#define __TCPSOCKETINFO_H__

#include "mytcp.h"
#include "MutexLock.h"

extern u_int32	getTicks(void);

typedef struct sockInfo {
		int				hostNo;  ///< ホスト番号
		int				sock;  ///< ソケットディスクリプタ
		u_int32			opendTime;  ///< ソケットオープン（connect完了）時間
		u_int32			recvTime;
		u_int32			keepAlive;
} SockInfo;

/**
	@class TCPSocketInfo
	@brief ソケット管理クラス
	送信／受信スレッド共有(singleton pattern)
*/
class TCPSocketInfo {
public:
	static const int NOT_FOUND = -0xff;
	static const int NOT_CONNECT = -0xf;
	static const int CLOSE = -1;

	static TCPSocketInfo &getInstance();
	void closeInstance();
	~TCPSocketInfo(){}
	
	void lock(int ix){ mtxFunc.lock( &mtx[ix] ); }		//ソケット操作のロック
	void unlock(int ix){ mtxFunc.unlock( &mtx[ix] ); }	// ソケット操作のアンロック
	int getSockCount() const { return sockCount; }
	int getSocket(int ix) const{ return	sock[ix].sock; }
	int getHostNo(int socket) const;
	int openSocket(int ix);
	void closeSocket(int ix);
	void updateOpendTime(int ix){ sock[ix].opendTime = getTicks(); }
	bool isTimeout(int ix, u_int32 timeOutMsec) const;
	bool isOpen(int ix) const { return sock[ix].sock != CLOSE; }	//ソケットオープン状態確認

private:
	TCPSocketInfo();
	TCPSocketInfo(TCPSocketInfo& rhs);
	TCPSocketInfo& operator=(const TCPSocketInfo& rhs);
	bool loadHostInfo(TCPHostInfo *hostInfo);
	int _open(int i);
	
private:
	SockInfo*					sock;		///< ホスト毎のソケット情報の配列先頭ポインタ
	static pthread_mutex_t *	mtx;  		///< ホスト毎のmutex
	int							sockCount;  ///< ホスト数(Modbus/TCPホスト分のみ)
	MutexFunc					mtxFunc;  	///< mutex制御機能
};

#endif // __TCPSOCKETINFO_H__
