// 2008.02.18 [NSV800] 播戸: UserCmdMemory上のメッセージデータ構造をCprocCommTestMsgクラス化
// 2008.01.31 [NSV800] 播戸: CIP通信テスト対応　新規作成
/** @file
	@brief プロトコルレイヤ・CommTestService CIP通信テスト送受信要求 コマンド/レスポンス実装部
*/
#include "CprocCommonInclude.h"

#include "CCipCommTestRequest.h"
#include "CprocCommTestMsg.h"
#include "UserCmdMemory.h"

/**
	@brief プロトコルレイヤ・CommTestService CIP通信テスト送受信要求 レスポンスクラス・宣言部
*/

/**	
	@brief 受信データの通知
	@param _host [in] ホスト番号		(未使用)
	@param buf   [in] 通知データ先頭ポインタ
	@param size  [in] 通知データのバイト数
	@param _cmdType [in] コマンド種別	(未使用)
	@param hostType [in] ホスト種別		(未使用)
	@param finsAddr [in] アドレス情報	(未使用)
	@return 成功／失敗
	隣り合っていCprocCipFinsCapsule.hるデータについては連続書き込み発行
*/
bool CCipCommTestResponse::set(short _host, unsigned char *buf, int size, int _cmdType, int hostType, unsigned char* finsAddr)
{
	// 受信結果をRunに通知する
	UserCmdMemory		userMem;
	CprocCommTestRsp	resp( userMem.getMessagePtr() );

	resp.setRespLen( size );
	resp.setSID( recv_messageID );
	resp.setResponse( (char*)buf, size );

	// データ長をセットし、Runに受信完了を通知する
	userMem.setUpdateLength( resp.getSize() );

	return true;
}


/**
	@brief プロトコルレイヤ・CommTestService CIP通信テスト送受信要求 コマンドクラス・実装部
*/

/**
	@brief コマンドクリア
*/
void CCipCommTestRequest::clear()
{
	CNSRequest::clear();
	cmndPtr = NULL;
	sendLen = 0;
}


/**	
	@brief 送信要求パラメータからホスト情報をデコードして、ポートのホスト情報に設定
	@param pcSend  [in] CIP通信テスト用送受信要求情報の先頭ポインタ
	@param bufSize [in] CIP通信テスト用送受信要求情報のバイト長
	@return 成功／失敗
*/
void CCipCommTestRequest::setPLCConfig( char*pcSend, unsigned long bufSize ){
	//CIP通信テストパラメータ
	CprocCommTestCmd	cmds( pcSend );

	///< ホスト登録情報構造体
	hostRegInfo		tmpHostReg;
	memset( &tmpHostReg, 0, sizeof( hostRegInfo ) );

	strcpy( tmpHostReg.name, "CipTest" );				// ホスト名称tmpHostInfo
	strcpy( tmpHostReg.cip_Path, cmds.getRoutePath() );	// CIPルートパス
	tmpHostReg.timeOut = cmds.getTimeOut();				// タイムアウト監視時間
	tmpHostReg.comCycle = 20;							// メッセージ通信間隔
	tmpHostReg.hostType = configdata::CJ2;				// ホストタイプ(PLC機種)
	tmpHostReg.protocol = configdata::EIP;				// プロトコル番号
	tmpHostReg.frameSize = RECEIVE_BUF_SIZE;			// フレームサイズ(読出用/書込用のどちらかをセット)
	tmpHostReg.max_cip = 512;							// cip通信の最大メッセージ長
	
	#if 0	//memset(0)により設定されている設定内容
	tmpHostReg.hostId = 0;							// ホスト番号: network/port層が持つHostInfoに拠らないホスト
	tmpHostReg.retryTime = 0;						// リトライ回数
	tmpHostReg.autoRevMode = 0;						// 自動復帰設定
	tmpHostReg.protocolType = 0;					// プロトコル種別(複数コマンド同時実行可否:否の場合は排他制御が必要)
	tmpHostReg.cip_messageType = 0;					// cip通信のmessageType	### 0==CIPExplicitType_UCMM
	tmpHostReg.cip_commSettingType = 0;	
	strcpy( tmpHostReg.ipAddress, "0.0.0.0" );			// ホスト名称tmpHostInfo
	#endif

	testPLCConfig.setHostData( tmpHostReg );
	setHostInfo( testPLCConfig );
}


/**	
	@brief 送信要求パラメータからコマンドデータをデコード
	@param pcSend  [in] CIP通信テスト用送受信要求情報の先頭ポインタ
	@param bufSize [in] CIP通信テスト用送受信要求情報のバイト長
	@return 成功／失敗
*/
void CCipCommTestRequest::makeCmd( char*pcSend, unsigned long bufSize ){
	//CIP通信テストパラメータ
	CprocCommTestCmd	cmds( pcSend );

	// コマンドバッファポインタとコマンドバイト長を設定
	cmndPtr = (BYTE*)cmds.getCommand();
	sendLen = cmds.getCmndLen();

	/// 2008.02.22 [NSV800] 播戸: SID設定ミス
	// 送信コマンドのメッセージIDを設定
	commTestPort.setSID( cmds.getSID() );

	// 受信フラグをクリア
	UserCmdMemory	userMem;
	userMem.setUpdateLength(0);
}


/** 
	@brief クラス外部I/F
	@param なし
	@return true/false
*/
bool CCipCommTestRequest::call()
{
	// CIP通信テスト用にCIP通信ポートを獲得する
	BYTE		recvBuf[RECEIVE_BUF_SIZE];
	int			recvLen = RECEIVE_BUF_SIZE;

	recvLen = commTestPort.callOnce( cmndPtr, sendLen, recvBuf, recvLen, testPLCConfig);
	if ( recvLen > 0 ){
		CCipCommTestResponse resObj;
		short hostNo = 0;
		int cmdType = 0;
		int hostType = 0;

		resObj.setRecvMessageID( commTestPort.getSID() );
		resObj.set( hostNo, recvBuf, recvLen, cmdType, hostType );
		return	true;
	}

	return false;
}
