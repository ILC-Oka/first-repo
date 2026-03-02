/** @file
	@brief プロトコルレイヤ・ユーザ指定コマンド文字列送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsUserCmdRequest.h"
#include "CFinsUserCmdResponse.h"
#include "CNSCommon.h"

/** 
	@brief コンストラクタ
*/
CFinsUserCmdRequest::CFinsUserCmdRequest()
	: CFinsRequest(1)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CFinsUserCmdRequest::CFinsUserCmdRequest(CNSPort *_port)
	: CFinsRequest(1, _port)
{
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 登録情報
	@return true/false
*/
bool CFinsUserCmdRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if( getFrameSize() <= 0 ) return false;
	//サイズを指定
	setCmdSize(len);
	if(getCmdCount() > 0){
		if(false == add(NULL, 0)){
			return false;
		}
	}
	return set(_data);
}

/// [NSV800] 20080324 FINSもCPROC経由通信
/**
	@brief コマンド送受信実行
	@param recBuf     [out] コマンド応答受信用バッファ
	@param recBufSize [in ] 最大受信サイズ
	@param recSize    [out] 実データサイズ
	@return 成功／失敗
*/
bool CFinsUserCmdRequest::sendRecv(BYTE *recBuf, size_t recBufSize, int *recSize)
{
	if (canRun() == false){
		*recSize = 0;
		return false;
	}
	int sndSize;
	const BYTE *sndBuf;
	sndBuf = getNext(&sndSize);
	if(( sndSize <= 0 ) && ( getCmdCount() > 0 )){
		sndBuf = getBegin(&sndSize);
	}

	CFINSCMD_DEBUG_PRINT("CFinsUserCmdRequest::sendRecv#send[buf=%X,len=%d]\n", sndBuf, sndSize );
	if (sndSize > 0){
		*recSize = sendCommandBuf( sndBuf, sndSize, recBuf, recBufSize);
		CFINSCMD_DEBUG_PRINT("CFinsUserCmdRequest::recSize=%d\n", *recSize );
		return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}
	return false;
}

/// [NSV800] 20080324 FINSもCPROC経由通信
/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CFinsUserCmdRequest::call()
{
	BYTE rcvBuf[RECEIVE_BUF_SIZE];///< レスポンスバッファ
	memset(static_cast<void*>(rcvBuf), 0, sizeof(rcvBuf));
	int rcvSize;
	CFINSCMD_DEBUG_PRINT("CFinsUserCmdRequest::call()\n");
	if( false == sendRecv(rcvBuf, sizeof(rcvBuf), &rcvSize) ){
		return false;
	}
	CFINSCMD_DEBUG_PRINT("CFinsUserCmdRequest::call(): rcvSize=%d\n", rcvSize );

	CFinsUserCmdResponse  resObj;
	resObj.set( getHostNo(), rcvBuf, rcvSize );
	return true;
}

