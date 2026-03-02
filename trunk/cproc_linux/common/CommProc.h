/** @file
	@brief プロセス間通信（データ送受信）クラス・インターフェイス
*/

#ifndef ___COMMPROC_H___
#define ___COMMPROC_H___


/**
定数定義
*/

/** @file
	@brief メッセージによるプロセス間通信クラス
*/

class CommProc {
private:
public:
	/// コンストラクタ
	CommProc(void){};
	/// デストラクタ
	virtual ~CommProc(){};
	/// 通信の開始
	virtual error_code startComm( int no, size_t bufsize ) = 0;
	/// データ受信
	virtual error_code recvData(void* msg, size_t size) = 0;
	/// データ受信
	virtual error_code recvData(void* msg, size_t size, MSG_BLOCK_TYPE type) = 0;
	/// データ送信
	virtual error_code sendData(void* msg, size_t size) = 0;
	/// データ送信
	virtual error_code sendData(void* msg, size_t size, MSG_PLACEMENT placement) = 0;
	/// 通信の終了
	virtual error_code endComm() = 0;
#ifdef _LINUX
protected:
	static const char* fifo_root;
#endif

};


#endif  /* ___COMMSG_H___ */
