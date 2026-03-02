/** @file
	@brief CIPコマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CCIPCmd.h"
#include "ccipcommon.h"

CCIPHandleManager  CCIPCmd::handleManager;  ///< ハンドルマネージャー

/**
   @brief コンストラクタ
*/
CCIPCmd::CCIPCmd()
{
	cipHandle = -1;
	explicitParam = -1;
	nHostNo = 0;
	nTimeoutMilisec = 3000;
	dwMessageID = 0;
}

/**
	@brief  ハンドルを取得する
	@param	nHostNo 		 [in] ホスト番号
	@return  エラーコード
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPCmd::catchHandle( int nHostNo )
{
	cipHandle = handleManager.GetHandle( nHostNo );
	if( cipHandle < 0 ){
		CIPPORT_DEBUG_PRINT("CCIPCmd::catchHandle Error\n");
		return CIP_INITIAL_ERROR;
	}

	return CIP_PORT_OK;
}


/**
	@brief ExplicitParamを取得する
	@param hostInf 		 [in] ホストの設定値
	@param localErrorCode [out] CIPCoreのエラーコード
	@return  エラーコード
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPCmd::catchExplicitParam( PLCConfig& hostInf, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] )
{
	explicitParam = handleManager.GetExplicitParam( hostInf, localErrorCode );
	if( explicitParam < 0 ){
		CIPPORT_DEBUG_PRINT("CCIPCmd::catchExplicitParam error\n");
		return explicitParam;	//実際のエラーコード
	}

	nHostNo = hostInf.getHostNo();
	nTimeoutMilisec = hostInf.getTimeOut();
	handleManager.SetUsedFlag( nHostNo );

	return CIP_PORT_OK;
}

/**
	@brief ExplicitParamを開放する
	@return none
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPCmd::releaseExplicitParam()
{
	CIPPORT_DEBUG_PRINT("CCIPCmd::releaseHandle Host(%d)\n", nHostNo );
	handleManager.SetUnUsedFlag( nHostNo );
}

/**
	@brief ExplicitParamを閉じる
	@return none
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPCmd::closeExplicitParam()
{
	CIPPORT_DEBUG_PRINT("CCIPCmd::closeHandle Host(%d)\n", nHostNo );
	BYTE localErrorCode[CIPCORE_LOCALERRORSIZE];
	memset( localErrorCode, 0x00, sizeof(localErrorCode) );
	handleManager.CloseExplicitParam( nHostNo, localErrorCode );
}
	 
/**
	@brief データ送信
	@param sendBuf [out] 送信バッファ
	@param size [out] 送信バッファサイズ
	@param localErrorCode [out] CIPCoreのエラーコード
	@return  エラーコード
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPCmd::send( const BYTE* sendBuf, int size, DWORD send_messageID, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] )
{
	if( cipHandle < 0 ){
		return CIP_INITIAL_ERROR;
	}

	CIPPORT_DEBUG_PRINT("CIPApp_sendRequestExplicitMessage1 size(%d) nHostNo(%d)\n", size, nHostNo );
	CIPPORT_DEBUG_DUMP( (char*)sendBuf, size );

	dwMessageID = send_messageID;
	
	int nRef = 0;
	nRef = CIPApp_sendRequestExplicit( cipHandle, explicitParam, send_messageID, size, (BYTE*)sendBuf );
	if( !nRef ){
		DWORD  errorCode = CIPApp_getCIPErrorStatus( cipHandle );
		localErrorCode[0] = CIPCORE_LOCALERROR;
		localErrorCode[1] = 0x01;
		localErrorCode[2] = (BYTE)(errorCode&0x000000FF);		//L:CIPのエラーコードのためH,Lを入れ替える。
		localErrorCode[3] = (BYTE)((errorCode>>8)&0x000000FF);  //H:CIPのエラーコードのためH,Lを入れ替える。
		CIPPORT_DEBUG_PRINT("CIPApp_sendRequestExplicitMessage2 Error explicitParam=%08x, ret=%d, nHostNo=(%d), errorCode(%x)\n", explicitParam, nRef, nHostNo, errorCode );
		return CIP_SEND_ERROR;
	}
	CIPPORT_DEBUG_PRINT("CIPApp_sendRequestExplicitMessage2 nHostNo(%d)\n", nHostNo );

	return CIP_PORT_OK;
}
/**
	@brief データ受信
	@param recBuf [out] 受信バッファ
	@param size [in] 受信するサイズ
	@param localErrorCode [out] CIPCoreのエラーコード
	@return  受信バイト数 or エラーコード
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPCmd::receive(BYTE *recBuf, int size, DWORD& recv_messageID, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE]  )
{
	if( cipHandle < 0 ){
		return CIP_INITIAL_ERROR;
	}

	int 				nWcnt = 0;
	DWORD	 			explicitResponseMaxSize = 0;

	CIPPORT_DEBUG_PRINT("CIPApp_receiveExplicit1 nHostNo(%d)\n", nHostNo );

	do{
		recv_messageID = dwMessageID;
		nWcnt = CIPApp_receiveExplicit( 
		                                cipHandle, 
		                                &recv_messageID, 
		                                (DWORD)size,
		                                recBuf, 
		                                nTimeoutMilisec, 
		                                &explicitResponseMaxSize
		                              );
	}while( !( dwMessageID == recv_messageID ) );
	
	if( nWcnt <= 0 ){
		DWORD  errorCode = CIPApp_getCIPErrorStatus( cipHandle );
		localErrorCode[0] = CIPCORE_LOCALERROR;
		localErrorCode[1] = 0x01;
		localErrorCode[2] = (BYTE)(errorCode&0x000000FF);		//L:CIPのエラーコードのためH,Lを入れ替える。
		localErrorCode[3] = (BYTE)((errorCode>>8)&0x000000FF);	//H:CIPのエラーコードのためH,Lを入れ替える。
		CIPPORT_DEBUG_PRINT("CIPApp_receiveExplicitMessage2 Error nHostNo(%d) ret(%d), ErrorStatus(%x), id(%d)\n", nHostNo, nWcnt, errorCode, recv_messageID );
		return CIP_RECEIVE_ERROR;
	}
	CIPPORT_DEBUG_PRINT("CIPApp_receiveExplicitMessage2 receive nHostNo(%d) (%d)(%d) id(%d)\n", nHostNo, size, nWcnt, recv_messageID );
	CIPPORT_DEBUG_DUMP( (char*)recBuf, nWcnt );
	return nWcnt;
}
/**
   @brief 送信のキャンセル
   @return  エラーコード
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int CCIPCmd::cancel()
{
	return 0;
}

