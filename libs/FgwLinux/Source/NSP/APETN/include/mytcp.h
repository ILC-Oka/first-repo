/** @file
	@brief TCP/IP定数
*/
#ifndef __MYTCP__H__
#define __MYTCP__H__

#include <time.h>
#include <string.h>
#include "CommonDef.h"

// TCP connection info of hosts 
typedef struct {
	int     	hostNo;       // -1 if not initialized yet  Hosttable.ini[HOST(%d)]NodeAddr
	uint    	ipAddr;       // const inet_Addr()後の[Host's ip Address]  Hosttable.ini[HOST(%d)]IpAddress
	ushort  	portNo;       // const Host port No  Hosttable.ini[HOST(%d)]TcpPortNumber
	ushort  	sendBufSize;  // Hosttable.ini[HOST(%d)]TCPSendBufferSize or ApEtn.ini[TCP]TCPSendBufferSize
	ushort		recvBufSize;  // Hosttable.ini[HOST(%d)]TCPRecvBufferSize or ApEtn.ini[TCP]TCPRecvBufferSize
	u_int32     keepAliveTime;  /// Hosttable.ini[HOST(%d)]TcpKeepAliveTime
}TCPHostInfo;

/**
	@class APETNBuffer
	@brief TCP送受信データのバッファ
*/
class APETNBuffer{
public:
	APETNBuffer() : buffer(NULL), dataLen(0), hostNo(0), bufLen(0), sid(0){}
	APETNBuffer(int size) : dataLen(0), bufLen(size), sid(0){ createBuffer(size); }
	virtual ~APETNBuffer() {delete[] buffer;}
	void deleteBuffer() {
		hostNo = bufLen = dataLen = 0;
		delete[] buffer;
		buffer = NULL;
	}
	void clear() {
		dataLen = 0;
		sid = 0;
	}
	uchar *getBuffer() {return buffer;}
	int createBuffer(int size) {
		delete[] buffer;
		buffer = new uchar[size];
		if (buffer) {
			memset(buffer, 0, size);
			bufLen = size;
		} else {return APETN_FATAL_ERROR;}
		return 0;	//temporary
	}
	uint getDataLen() const {return dataLen;}
	void setDataLen( uint _byteNum ){dataLen = _byteNum;}
	uint getHostNo() const {return hostNo;}
	void setHostNo(uint no) {hostNo = no;}
	uint getBufLen() const {return bufLen;}
	void setBufLen(uint len) {bufLen = len;}
	uint getRestBufLen() const { return bufLen - dataLen; }
	uchar* getCurrent() {return buffer + dataLen;}
	void addDataLen(uint len) {dataLen += len;}
	void deleteData(int top, int len) {
		dataLen -= len;
		memmove((void *)&(buffer[top]), (void *)&(buffer[len]), dataLen);
		buffer[dataLen] = 0;
	}
	uint getSID() const {return sid;}
	void setSID(uint id) {sid = id;}
private:
	uchar *buffer;  ///< バッファへのポインタ
	uint dataLen;   ///< 格納されたデータ長
	uint hostNo;    ///< ホスト番号
	uint bufLen;    ///< バッファ全体のサイズ
	uchar sid;      ///< FinsのSID
};


#endif //__MYTCP__H__

