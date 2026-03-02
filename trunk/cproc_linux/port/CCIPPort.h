/** @file
	@brief CIPポートクラス・宣言部
*/

#ifndef  __CCIP_PORT_H__
#define  __CCIP_PORT_H__

#include "CNSPort.h"
#include "CCIPCmd.h"
#include "MutexLock.h"

#include <nsbs.h>

/** @class
	@brief CIPポートクラス
*/
class CCIPPort : public CNSPort{
public:
	/// コンストラクタ
	CCIPPort();
	/// ポート使用可能チェック
	virtual bool canFraming();

	/// CIPコマンドの送信
	virtual int send(const BYTE *command, size_t size);
	/// 送信したCIPコマンドの受信
	virtual int receive(BYTE *buf, size_t size);
	/// コマンドの送受信と受信データの送信
	virtual int call(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&);
	/// コマンドの送受信と受信データの送信(Once方式)
	virtual int callOnce(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&);
	/// デストラクタ
	virtual ~CCIPPort(){
		pthread_mutex_destroy(&portCtrl);
		pthread_mutex_destroy(&dataMutex);
	};
	///
	virtual void portLock();
	virtual void portUnLock();
	virtual void portLockForPriorReq();
	virtual void portUnLockForPriorReq();
	virtual void incrementPriReqCount();
	void setSID( DWORD _nSID ){ nSID = _nSID; }
	DWORD getSID(){ return nSID; }
	void incrementSID(){ ++nSID; }

protected:
	int catchHandle( int nHostNo );
	int catchExplicitParam( PLCConfig& hostInf );
	bool sendCommand(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&, int& recSize, bool &closeExplicitFlag, bool &retryCountStayFlag );
	bool AnalysisError( PLCConfig& hostInf, 
		                BYTE *recvBuf, int &recSize, 
		                bool &retryFlag, bool &cipcoreLoacalError, bool &retryCountStayFlag );
	bool AnalysisError( PLCConfig& hostInf, 
						const BYTE *sendBuf, BYTE *recvBuf, int &recSize, 
		                bool &retryFlag, bool &cipcoreLoacalError, bool &retryCountStayFlag );

	CCIPCmd cip;    ///< CIPコマンド送受信APIオブジェクト

private:
	pthread_mutex_t portCtrl;			///< ポート使用するときの排他制御用変数
	pthread_mutex_t dataMutex;   		///< 情報を参照するときの排他制御用変数
	bool bPortLock; ///< mutexLock中フラグ
	unsigned short priorReqCount; 	///< ホストあたりの優先コマンド数
	BYTE	m_LocalErrorCode[CIPCORE_LOCALERRORSIZE];	///CIPCOREのエラーコード
	DWORD	nSID;
};

#endif //__CCIP_PORT_H__
