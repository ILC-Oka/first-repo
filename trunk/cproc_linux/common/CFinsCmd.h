/** @file
	@brief Finsコマンドクラス・宣言部
*/
#ifndef ___CFINSCMD_H___
#define ___CFINSCMD_H___

#include "../port/CFinsHandleManager.h"

/**
	定数定義（エラー値）
*/
const int CFINS_PORT_INITIAL_ERROR = -1;  ///< ポート初期化エラー
const int FINS_COMPOSE_ERROR = -2;  ///< Fins_compose関数のエラー
const int FINS_SEND_ERROR = -3;  ///< Finsコマンド送信エラー
const int FINS_RECEIVE_ERROR = -4;  ///< Finsコマンド受信エラー
const int FINS_INITIAL_ERROR = -5;  ///< Fins_new（初期化）エラー
const int CFINS_PORT_SEMAPHORE_ERROR = -6;  ///< ポート排他制御エラー￥
const int UNOFFICIAL_USE = -2048;  ///< オブジェクトの不正利用

/** @class
	@brief Finsコマンドクラス
*/
class CFinsCmd{
public:
	/// コンストラクタ
	CFinsCmd();
	/// デストラクタ
	~CFinsCmd();
	int send(FINSADR *addr, const BYTE* sendBuf, int size);
	int receive(BYTE *recBuf, int size);
	int cancel();
	void catchHandle(void);
	void releaseHandle(void);
	int receiveNoWite(BYTE *recBuf, int size);
	int getSid(){return sid;}
	/// [NSV800] 20080324 FINSもCPROC経由通信
	void setSid(int parm){sid = parm;}
	FINSPCI getHead(){return finsHead.finsPci;}
	void setHead(FINSPCI parm){finsHead.finsPci = parm;}
private:
	static CFinsHandleManager handleManager;  ///< Finsハンドルマネージャー￥
	FINSHEAD finsHead;  ///< Finsコマンド共通ヘッダ
	HNET h;  ///< Finsハンドル
	int sid;  ///< SID（Finsコマンドの送受信識別子）
};

#endif //___CFINSCMD_H___
