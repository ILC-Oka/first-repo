/** @file
	@brief CIPコマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CCIPPort.h"
#include "nsconst.h"
#include "ccipcommon.h"
#include "SBSWDataMemory.h"
#include "RunMemory.h"
using namespace nsconst;

inline bool checkSysMenu()
{
	SWDataMemory mem;
	BYTE data[2];
	mem.get(0, data);
	ConfigData cfg;
	bool ret;
	if (BIN2SHORT((char *)data) >= cfg.getSysMenuNo()){
		ret = true;
	} else {
		ret = false;
	}
	return ret;
}

/**
   @brief コンストラクタ
*/
CCIPPort::CCIPPort()
{
	memset(&portCtrl, 0, sizeof(pthread_mutex_t));
	pthread_mutex_init(&portCtrl, NULL);

	memset(&dataMutex, 0, sizeof(pthread_mutex_t));
	pthread_mutex_init(&dataMutex, NULL);

	bPortLock = false;
	priorReqCount = 0;
	nSID = 0;
}

/**
   @brief ポート使用可/不可チェック
   @retval true : 成功
   @retval false : 失敗(未使用)
*/
bool CCIPPort::canFraming(){
	return true;
}

/**
   @brief CIPCoreのハンドル取得
   @retval完了フラグ(負の値の場合はエラー)
   [2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPPort::catchHandle( int nHostNo )
{
	memset( m_LocalErrorCode, 0, sizeof(BYTE)*CIPCORE_LOCALERRORSIZE );
	return cip.catchHandle( nHostNo );
}

/**
   @brief 送信するためのExplicitParamを取得する
   @param hostInf [in] ホスト登録情報構造体
   @return  完了フラグ(負の値の場合はエラー)
   [2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPPort::catchExplicitParam( PLCConfig& hostInf )
{
	memset( m_LocalErrorCode, 0, sizeof(BYTE)*CIPCORE_LOCALERRORSIZE );
	return cip.catchExplicitParam( hostInf, m_LocalErrorCode );
}

/**
   @brief コマンド送信
   @param command [in] 送信コマンド文字列
   @param size    [in] 文字列サイズ or エラー
   @return  完了フラグ(負の値の場合はエラー)
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPPort::send( const BYTE *command, size_t size )
{
	memset( m_LocalErrorCode, 0, sizeof(BYTE)*CIPCORE_LOCALERRORSIZE );
	if ((size <= 0) || (command == NULL)){
		CIP_DEBUG_PRINT("CCIPPort::send error\n");
		return CIP_UNOFFICIAL_USE;
	}
	return cip.send( command, size, nSID, m_LocalErrorCode );
}

/**
   @brief コマンド受信
   @param buf [out] 受信用バッファ
   @param size[in] 最大受信サイズ
   @return 受信バイト数(負の値の場合はエラー)
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPPort::receive( BYTE *buf, size_t size )
{
	memset( m_LocalErrorCode, 0, sizeof(BYTE)*CIPCORE_LOCALERRORSIZE );
	if ((size <= 0) || (buf == NULL)){
		CIP_DEBUG_PRINT("CCIPPort::recieve error\n");
		return CIP_UNOFFICIAL_USE;
	}
	return cip.receive(buf, size, nSID, m_LocalErrorCode);
}


/**
	@brief コマンド送受信
	@param sendBuf  [in] 送信コマンド文字列
	@param sendSize [in] 文字列サイズ
	@param recvBuf  [out] 受信用バッファ
	@param recvSize [in] 最大受信サイズ
	@param hostInfo [in] ホスト登録情報構造体
	@param recSize [out] 受信サイズ
	@retval true :  リトライを行う。
	@retval false : リトライから抜ける。
	[2008/1/15][CJ2対応EIP対応][植田]
	@todo 1.	2011.02.15 [APT10-043] EIP/Ethernet接続時、通信エラーが発生した状態では書き込みリクエストを破棄する
									   EIPの場合、リクエスト階層で通信エラーがチェックできないため、ここでホストの状態をチェックする
*/
bool CCIPPort::sendCommand(const BYTE *sendBuf,
							size_t sendSize,
							BYTE *recvBuf,
							size_t recvSize,
							PLCConfig& hostInf,
							int &recSize,
							bool &closeExplicitFlag,
							bool &retryCountStayFlag )
{
	bool retryFlag = false;

	// todo 1.
	RunMemory mem;
	Thread_Unsuspendable lock;

	//CIPHandle取得処理
	recSize = catchHandle( hostInf.getHostNo() );
	if( !AnalysisError( hostInf, recvBuf, recSize, retryFlag, closeExplicitFlag, retryCountStayFlag ) ){
		// todo 1.
		mem.setHostStatus( 1, hostInf.getHostNo() );
		return recSize;
	}

	//Catch処理(Open)
	recSize = catchExplicitParam( hostInf );
	if( !AnalysisError( hostInf, recvBuf, recSize, retryFlag, closeExplicitFlag, retryCountStayFlag ) ){
		_SLEEP(100);
		// todo 1.
		mem.setHostStatus( 1, hostInf.getHostNo() );
		return true;
	}

	//送信処理
	recSize = send( sendBuf, sendSize );
	if( !AnalysisError( hostInf, recvBuf, recSize, retryFlag, closeExplicitFlag, retryCountStayFlag ) ){
		// todo 1.
		mem.setHostStatus( 1, hostInf.getHostNo() );
		return retryFlag;
	}

	//受信処理
	//受信のエラー解析はAnalysisError（sendBuf付き）を使用し、コマンドID比較処理を追加実施する
	recSize = receive(recvBuf, recvSize );
	if( !AnalysisError( hostInf, sendBuf, recvBuf, recSize, retryFlag, closeExplicitFlag, retryCountStayFlag ) ){
		// todo 1.
		mem.setHostStatus( 1, hostInf.getHostNo() );
		return retryFlag;
	}
	
	//Release処理
	cip.releaseExplicitParam();

	// todo 1.
	mem.setHostStatus( 0, hostInf.getHostNo() );

	return false;
}

/**
   @brief コマンド送受信
   @param sendBuf  [in] 送信コマンド文字列
   @param sendSize [in] 文字列サイズ
   @param recvBuf  [out] 受信用バッファ
   @param recvSize [in] 最大受信サイズ
   @param hostInfo [in] ホスト登録情報構造体
   @return 受信したサイズ
	[2008/1/15][CJ2対応EIP対応][植田]
   @todo 1. 2009/02/09 [NSV820] ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲしない仕様に変更
*/
int CCIPPort::call(const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize,
					PLCConfig  &hostInf)
{
	if (!sendBuf || !recvBuf) return 0;
	if ((sendSize <= 0 ) || (recvSize < HEADEROFFSET_CIPRESPONSE)) return 0;

	int	recSize = 0;
	bool closeExplicitFlag = false;
	bool retryCountStayFlag = false;
	bool retryFlag = false;
	bool bRef = false;

	incrementSID();
	///todo 1. [NSV820] ﾘﾄﾗｲ無ﾌﾗｸﾞがONならリトライ無とする
	int nRetry=hostInf.getRetryTime();
	if(hostInf.getnoRetryTime()) {nRetry=0;}

	for(int i = 0; i <= (nRetry); i++) {					///送信2回目からリトライ(retryTime=0の時は1回だけ送信する)

		bRef = sendCommand( sendBuf, sendSize, recvBuf, recvSize, hostInf, recSize, closeExplicitFlag, retryCountStayFlag );	//送受信処理
		CIPPORT_DEBUG_PRINT("CCIPPort::call return %d nHostNo(%d)\n", bRef, hostInf.getHostNo() );
		if( !bRef ){
			break;
		}

		if( closeExplicitFlag ){
			CIPPORT_DEBUG_PRINT("closeExplicitFlag\n");
			cip.closeExplicitParam();
		}
		CIPPORT_DEBUG_PRINT("****CCIPPort::cal retry (%d) nHostNo(%d)\n", i+1, hostInf.getHostNo() );
		
		if( retryCountStayFlag == true ){
			i--;							//リトライのカウントに含めない。（エラーの内容によって行う)
		}
	}
	
	return  recSize;
}

/**
   @brief コマンド送受信（openからclose処理で終える)
   @param sendBuf  [in] 送信コマンド文字列
   @param sendSize [in] 文字列サイズ
   @param recvBuf  [out] 受信用バッファ
   @param recvSize [in] 最大受信サイズ
   @param hostInfo [in] ホスト登録情報構造体
   @return 受信したサイズ
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPPort::callOnce(
					const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize,
					PLCConfig  &hostInf)
{
	if (!sendBuf || !recvBuf) return 0;
	if ((sendSize <= 0 ) || (recvSize < HEADEROFFSET_CIPRESPONSE)) return 0;

	int		recSize = 0;
	bool	closeExplicitFlag = false;
	bool	retryCountStayFlag = false;

	recvBuf[0] = sendBuf[0] | 0x80;
	recvBuf[1] = 0;
	sendCommand(sendBuf, sendSize, recvBuf, recvSize, hostInf, recSize, closeExplicitFlag, retryCountStayFlag );

	cip.closeExplicitParam();

	return  recSize;
}


/**
	@brief ポートの排他制御開始
	@param なし
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPPort::portLock(){
	CIP_DEBUG_PRINT("****CCIPPort::portLock\n");
	MutexFunc mutexF;
	mutexF.lock(&portCtrl);
}

/**
	@brief ポートの排他制御終了
	@param なし
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPPort::portUnLock()
{
	MutexFunc mutexF;
	mutexF.unlock(&portCtrl);
}

/**
	@brief ポートの排他制御開始(優先処理スレッド用)
	@param なし
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPPort::portLockForPriorReq()
{
	CIP_DEBUG_PRINT("CCIPPort::portLockForPriorReq\n");	
	MutexLock lock(&dataMutex);
	if(bPortLock == false){
		portLock();
		bPortLock = true;
	}
}

/**
	@brief ポートの排他制御終了(優先処理スレッド用)
	@param なし
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPPort::portUnLockForPriorReq()
{
	MutexLock lock(&dataMutex);
	priorReqCount--;
	if( priorReqCount <= 0 ){
		//それ以外はロック開放
		if( bPortLock == true ){
			portUnLock();
			bPortLock = false;
			priorReqCount = 0;
		}
	}
}

/**
	@brief ポートの排他制御カウンタインクリメント
	@param なし
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPPort::incrementPriReqCount()
{
	CIP_DEBUG_PRINT("****CCIPPort::incrementPriReqCount\n");
	MutexLock lock(&dataMutex);
	priorReqCount++;
}

/**
	@brief エラーコードの解析、レスポンスバッファの埋め込み処理
	@param recvBuf  [in] 受信用バッファ
	@param recvSize [in] 最大受信サイズ
	@param hostInfo [out] リトライフラグ
	@param hostInfo [out] コネクションクローズフラグ
	@retval true : 正常
	@retval false : エラー
	[2008/1/15][CJ2対応EIP対応][植田]
*/
bool CCIPPort::AnalysisError( PLCConfig& hostInf, BYTE *recvBuf, int &recSize, bool &retryFlag, bool &closeExplicitFlag, bool &retryCountStayFlag )
{
	closeExplicitFlag = false;
	retryCountStayFlag = false;
	retryFlag = false;
	
	//CIPCOREの内部エラー解析
	if( recSize < CIP_PORT_OK ){
		int nSection = recSize;
		
		CIPPORT_DEBUG_PRINT("AnalysisError (%d) %02x%02x%02x%02x\n",
		  recSize, m_LocalErrorCode[0], m_LocalErrorCode[1], m_LocalErrorCode[2], m_LocalErrorCode[3] );
		switch(	nSection ){
		case CIP_SEND_ERROR:
			closeExplicitFlag = true;
			break;
		default:	
//		case CIP_PORT_OPEN_ERROR:
// 		case CIP_PORT_CLOSE_ERROR:
//		case CIP_RECEIVE_ERROR:
//		case CIP_UNOFFICIAL_USE:
			closeExplicitFlag = false;
			break;
		}
		memcpy( &recvBuf[ERROROFFSET_CIPRESPONSE], m_LocalErrorCode, CIPCORE_LOCALERRORSIZE );
		if( m_LocalErrorCode[1] > 0x02 ){	//Additional Error の サイズ情報
			recSize = ERROROFFSET_CIPRESPONSE + CIPCORE_LOCALERRORSIZE;
		}else{
			recSize = ERROROFFSET_CIPRESPONSE + 2 + m_LocalErrorCode[1]*2; //GeneralError:2 Byte + Additional:?Byte
		}
		
		if( ( nSection == CIP_SEND_ERROR )
			&& !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE1, sizeof(CIP_LOCALTIMEOUT_RESPCODE1)) ){
			CIPPORT_DEBUG_PRINT("LocalTimeOut (%d)\n", recSize );
			//Class3タイプで相手ホストに自動的にコネクションを切断されたときのエラー処理
			//その際は、再度接続が必要なためリトライ回数のカウントを行わない。(CIP_SEND_ERROR)
			retryFlag = true;
			retryCountStayFlag = true;
		}else if( ( nSection == CIP_RECEIVE_ERROR )
			&& !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE2, sizeof(CIP_LOCALTIMEOUT_RESPCODE2) ) ){
			//Class3タイプで相手ホストに自動的にコネクションを切断されたときのエラー処理
			//その際は、再度接続が必要なためリトライ回数のカウントを行わない。(CIP_RECEIVE_ERROR)
			CIPPORT_DEBUG_PRINT("LocalTimeOut (%d)\n", recSize );
			retryFlag = true;
			if( hostInf.getCIPMessageType() == CIPExplicitType_CLASS3 ){
				retryCountStayFlag = true;
			}
		}else if( !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_DUPLICATE_RESPCODE, sizeof(CIP_DUPLICATE_RESPCODE) ) ){
			//シリアル番号が競合しているときの発生するエラー
			//その際は、再度接続が必要なためリトライ回数のカウントを行わない。(CIP_PORT_OPEN_ERROR)
			//エラーの場合は、リトライすることでCIPCoreが自動的にシリアル番号をインクリメンタルすることでエラーを回避できるため
			CIPPORT_DEBUG_PRINT("duplicate (%d)\n", recSize );
			retryFlag = true;
			retryCountStayFlag = true;
		}else{
			retryFlag = false;
		}
		return false;
	}
	
	//相手ホストエラー解析
	if( recSize >= ( sizeof(CIP_TIMEOUT_RESPCODE) + ERROROFFSET_CIPRESPONSE )
	 && !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_TIMEOUT_RESPCODE, sizeof(CIP_TIMEOUT_RESPCODE)) ){
		CIPPORT_DEBUG_PRINT("AnalysisTimeOut (%d)\n", recSize );
		retryFlag = true;
		return false;
	}

	return true;
}

/**
	@brief エラーコードの解析、レスポンスバッファの埋め込み処理、コマンドIDのチェック追加版
	@param sendBuf  [in] 送信コマンド文字列
	@param recvBuf  [in] 受信用バッファ
	@param recvSize [in] 最大受信サイズ
	@param retryFlag [out] リトライフラグ
	@param closeExplicitFlag [out] コネクションクローズフラグ
	@param retryCountStayFlag [out] リトライカウント保持フラグ
	@retval true : 正常
	@retval false : エラー
*/
bool CCIPPort::AnalysisError( PLCConfig& hostInf, const BYTE *sendBuf, BYTE *recvBuf, int &recSize, bool &retryFlag, bool &closeExplicitFlag, bool &retryCountStayFlag )
{
	closeExplicitFlag = false;
	retryCountStayFlag = false;
	retryFlag = false;
	
	//CIPCOREの内部エラー解析
	if( recSize < CIP_PORT_OK ){
		int nSection = recSize;
		
		CIPPORT_DEBUG_PRINT("AnalysisError (%d) %02x%02x%02x%02x\n",
		  recSize, m_LocalErrorCode[0], m_LocalErrorCode[1], m_LocalErrorCode[2], m_LocalErrorCode[3] );
		switch(	nSection ){
		case CIP_SEND_ERROR:
			closeExplicitFlag = true;
			break;
		default:	
//		case CIP_PORT_OPEN_ERROR:
// 		case CIP_PORT_CLOSE_ERROR:
//		case CIP_RECEIVE_ERROR:
//		case CIP_UNOFFICIAL_USE:
			closeExplicitFlag = false;
			break;
		}
		memcpy( &recvBuf[ERROROFFSET_CIPRESPONSE], m_LocalErrorCode, CIPCORE_LOCALERRORSIZE );
		if( m_LocalErrorCode[1] > 0x02 ){	//Additional Error の サイズ情報
			recSize = ERROROFFSET_CIPRESPONSE + CIPCORE_LOCALERRORSIZE;
		}else{
			recSize = ERROROFFSET_CIPRESPONSE + 2 + m_LocalErrorCode[1]*2; //GeneralError:2 Byte + Additional:?Byte
		}
		
		if( ( nSection == CIP_SEND_ERROR )
			&& !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE1, sizeof(CIP_LOCALTIMEOUT_RESPCODE1)) ){
			CIPPORT_DEBUG_PRINT("LocalTimeOut (%d)\n", recSize );
			//Class3タイプで相手ホストに自動的にコネクションを切断されたときのエラー処理
			//その際は、再度接続が必要なためリトライ回数のカウントを行わない。(CIP_SEND_ERROR)
			retryFlag = true;
			retryCountStayFlag = true;
		}else if( ( nSection == CIP_RECEIVE_ERROR )
			&& !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_LOCALTIMEOUT_RESPCODE2, sizeof(CIP_LOCALTIMEOUT_RESPCODE2) ) ){
			//Class3タイプで相手ホストに自動的にコネクションを切断されたときのエラー処理
			//その際は、再度接続が必要なためリトライ回数のカウントを行わない。(CIP_RECEIVE_ERROR)
			CIPPORT_DEBUG_PRINT("LocalTimeOut (%d)\n", recSize );
			retryFlag = true;
			if( hostInf.getCIPMessageType() == CIPExplicitType_CLASS3 ){
				retryCountStayFlag = true;
			}
		}else if( !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_DUPLICATE_RESPCODE, sizeof(CIP_DUPLICATE_RESPCODE) ) ){
			//シリアル番号が競合しているときの発生するエラー
			//その際は、再度接続が必要なためリトライ回数のカウントを行わない。(CIP_PORT_OPEN_ERROR)
			//エラーの場合は、リトライすることでCIPCoreが自動的にシリアル番号をインクリメンタルすることでエラーを回避できるため
			CIPPORT_DEBUG_PRINT("duplicate (%d)\n", recSize );
			retryFlag = true;
			retryCountStayFlag = true;
		}else{
			retryFlag = false;
		}
		return false;
	}
	
	//相手ホストエラー解析
	if( recSize >= ( sizeof(CIP_TIMEOUT_RESPCODE) + ERROROFFSET_CIPRESPONSE )
	 && !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_TIMEOUT_RESPCODE, sizeof(CIP_TIMEOUT_RESPCODE)) ){
		CIPPORT_DEBUG_PRINT("AnalysisTimeOut (%d)\n", recSize );
		retryFlag = true;
		return false;
	}
	
	//コマンドID解析 リクエストとコマンドIDが異なるレスポンスは読み捨てる
	if( !memcmp(&recvBuf[ERROROFFSET_CIPRESPONSE],CIP_NOMAL_RESPCODE, sizeof(CIP_NOMAL_RESPCODE)) //Successレスポンス
		&& ( recvBuf[0] != (sendBuf[0] | 0x80) ) ){//コマンドIDの相違
		CIPPORT_DEBUG_PRINT("Command ID Error (%d)\n");
		retryFlag = true;
		retryCountStayFlag = true;
		return false;
	}

	return true;
}
