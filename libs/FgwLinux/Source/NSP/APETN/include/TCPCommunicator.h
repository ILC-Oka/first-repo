/**
	@file TCPReceiver.h
	@brief TCPコマンド送受信
 *
 *  Created on: 2010/04/21
 *      Author: aimnext
 */

#ifndef TCPCOMMUNICATOR_H_
#define TCPCOMMUNICATOR_H_

#include "mytcp.h"
#include "Communicator.h"
#include "TCPSocketInfo.h"
#include "FinsComu.h"  ///依存関係上好ましくないが、リソース保護を優先

typedef struct _TCPCommInfo {
	int					hostNo;
	APETNBuffer 		msg;
}TCPCommInfo;

typedef struct _TCPRequestInfos {
	APETNBuffer*		msg;
	_TCPRequestInfos*	next;
}TCPRequestInfos;

/**
	@class TCPReceiver
	@brief TCP受信クラス
*/
class TCPReceiver : public Communicator {
	/**
		@class TCPRecvBufList
		@brief ホスト毎の受信バッファを管理するクラス
	*/
	class TCPRecvBufList {
	public :
		static const int NEXT_POSITION = 1;
		TCPRecvBufList();
		~TCPRecvBufList();
		TCPCommInfo *start(int _pos = 0);
		TCPCommInfo *next();
		TCPCommInfo *get(int ix){ return &buf[ix]; }

	protected :
		TCPCommInfo*	buf;  			///< ホスト毎のバッファ構造体

		///foreach
		int				pos;           ///< 走査中の現在位置
		int				startPos;      ///< 走査開始位置
	};

public:
	TCPReceiver(FinsSender &sender)
	 :	buffer(NULL), 
		errorSender(sender),
		sockInfo( TCPSocketInfo::getInstance() )
	{
		tv.tv_sec  = 0;
		tv.tv_usec = 0;
	}
	virtual ~TCPReceiver(){}

	virtual long execute();
	APETNBuffer* getMessage(){ return buffer; }

private:
	long receive();
	long getData(fd_set &socketSet);
	int sendTimeout(FinsSender &errSender);

private:	
	APETNBuffer*		buffer;      	///< Translatorに渡すためのTCPメッセージバッファへのポインタ
	struct timeval		tv;        		///< selectのタイムアウト
	TCPRecvBufList		list;      		///< ホスト毎のバッファリスト
	FinsSender&			errorSender;  	///< Finsエラー送信用のインスタンス（依存関係上好ましくないが、リソース保護を優先）
	TCPSocketInfo&		sockInfo;
};

/**
	@class TCPSender
	@brief TCP送信クラス
*/
class TCPSender : public Communicator {
public :
	TCPSender() : buffer(NULL), sockInfo( TCPSocketInfo::getInstance() ) {}
	virtual ~TCPSender(){}

	virtual long execute();
	void setMessage(APETNBuffer* _msg){buffer=_msg;}
	virtual void close() { TCPSocketInfo::getInstance().closeInstance(); }

protected:
	long transmit();

private:
	APETNBuffer*		buffer;  ///< 送信バッファへのポインタ
	TCPSocketInfo&		sockInfo;
};

#endif /* TCPCOMMUNICATOR_H_ */
