/** @file
	@brief プロトコルレイヤ・CCIPIdentityRequest送信要求コマンドクラス・実装部
*/
#include "ccipcommon.h"
#include "CCIPIdentityRequest.h"
#include "CIPObject.h"

/** 
	@brief コンストラクタ
*/
CCIPIdentityRequest::CCIPIdentityRequest( int _mode )
	: CCIPRequest(CIP_ADDRESS_OFFSET), size(RECEIVE_BUF_SIZE), mode(_mode)

{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCIPIdentityRequest::CCIPIdentityRequest(CNSPort *_port, int _mode )
	: CCIPRequest(CIP_ADDRESS_OFFSET, _port), size(RECEIVE_BUF_SIZE), mode(_mode)
{
}

/** 
	@brief コマンドクリア
*/
void CCIPIdentityRequest::clear()
{
	//コマンドデータをクリアする
	CCIPRequest::clear();
}

/**
	@brief 1コマンド作成
	@param reqBuf [in] データ
	@param reqLen [in] データ長
	@return true/false
*/
bool CCIPIdentityRequest::makeCmd( int nFrameSize )
{
	if( nFrameSize <= (int)sizeof(IDENTITY_HEAD) ){
		return true;
	}

	add( IDENTITY_HEAD, sizeof(IDENTITY_HEAD) );

	return true;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in] 
	@return 成功／失敗
*/
bool CCIPIdentityRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	CIP_DEBUG_PRINT("CCIPIdentityRequest::setOptimizedData\n");
	return makeCmd( getCIPFrameDataAreaSize() );
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CCIPIdentityRequest::call()
{
	BYTE	recvBuf[RECEIVE_BUF_SIZE] = {0}; ///< レスポンスバッファ
	int		recvSize = 0;

	CIP_DEBUG_PRINT("CCIPIdentityRequest::call\n");
	memset(static_cast<void*>(recvBuf), 0, sizeof(recvBuf));
	if(false != call( recvBuf, size, &recvSize )){

		if( !memcmp(&recvBuf[0],IDENTITY_RSP_HEAD, sizeof(IDENTITY_RSP_HEAD) ) ){
			CIP_DEBUG_PRINT("CCIPIdentityResponse::set CIP_TAGREVISION_ERROR_RESPCODE\n");
			//通信が正常に行われた場合、Revisionエラーに変更し、タグ解決を行う。
			//レスポンスコードを変更する
			memcpy( &recvBuf[ERROROFFSET_CIPRESPONSE], CIP_TAGREVISION_ERROR_RESPCODE, sizeof(CIP_TAGREVISION_ERROR_RESPCODE) );
			recvSize = 4;
		}

		if( mode == IDENTITYREQUEST_NORMAL ){
			CIP_DEBUG_PRINT("CCIPIdentityRequest::set CCIPResponse\n");
			CCIPResponse	responseObj( getProcessID(), getCommandID() );
			return	CCIPRequest::setRespData( &responseObj, recvBuf, recvSize );
		}else{
			CIP_DEBUG_PRINT("CCIPIdentityRequest::set CCIPMacroResponse\n");
			CCIPMacroResponse		responseObj;
			return	CCIPRequest::setRespData( &responseObj, recvBuf, recvSize );
		}
	}
	return false;
}

/**
	@brief Complex Block String N Read コマンド送受信実行
	@param recvBuf [out] コマンド応答受信用バッファ
	@param recvBufSize [in] 最大受信サイズ
	@param recvSize   [out] 実データサイズ
	@retval true 送受信をした
	@retval false 送受信中断
*/
bool CCIPIdentityRequest::call(BYTE *recvBuf, size_t recvBufSize, int *recvSize )
{
	if (canRun() == false){
		recvSize = 0;
		return false;
	}

	int				size = 0;
	const BYTE*		buf = getNext(&size);
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}
	
	//送信コマンドのデータ部分を取得(ヘッダは除く)
	if ( size > 0){
		*recvSize = sendCommandBuf(buf, size, recvBuf, recvBufSize);
		return (*recvSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}

	return false;
}
