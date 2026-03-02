/** @file
	@brief プロトコルレイヤ・GetVariablesMultiple送信要求コマンドクラス・実装部
*/

#include "CprocCommonInclude.h"

#include "ccipcommon.h"
#include "CCIPGetMemoryMultipleRequest.h"
#include "CCIPGetMemoryMultipleResponse.h"
#include "CIPObject.h"

/** 
	@brief コンストラクタ
*/
CCIPGetMemoryMultipleRequest::CCIPGetMemoryMultipleRequest()
	: CCIPRequest(CIP_ADDRESS_OFFSET), size(RECEIVE_BUF_SIZE)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCIPGetMemoryMultipleRequest::CCIPGetMemoryMultipleRequest(CNSPort *_port)
	: CCIPRequest(CIP_ADDRESS_OFFSET, _port), size(RECEIVE_BUF_SIZE)
{
}

/** 
	@brief コマンドクリア
*/
void CCIPGetMemoryMultipleRequest::clear()
{
	CIP_DEBUG_PRINT( "CCIPGetMemoryMultipleRequest::clear\n" );
	//コマンドデータをクリアする
	nowFinsCmdData.clear();
	reserveFinsCmdData.clear();
	nowCIPCmdData.clear();
	reserveCmdDataPos.clear();
	CCIPRequest::clear();
}

/**
	@brief 1コマンド作成
	@param reqBuf [in] データ
	@param reqLen [in] データ長
	@return true/false
*/
bool CCIPGetMemoryMultipleRequest::makeCmd( int nFrameSize, const BYTE* reqBuf, int reqLen )
{
	if( reqBuf == NULL || reqLen <= 0 || nFrameSize <=0 ){
		return true;
	}

	int		reqCnt = 0;
	BYTE	cipBlk[CIP_ADDRESS_SIZE] = {0};
	BYTE	tagDataRevision[TAGREVISION_SIZE] = {0};
	BYTE*	reqPtr = (BYTE*)reqBuf;
	DWORD 	TagRevL = 0;
	DWORD 	TagRevH = 0;	
	
	int frameNum = nFrameSize / CIP_ADDRESS_SIZE;
	CIP_DEBUG_PRINT("frameNum %d\n", frameNum );

	//初期化
	reserveFinsCmdData.clear();
	reserveCmdDataPos.clear();
	
	//コマンド単位に分割する前のアドレス要求を保存する
	reserveFinsCmdData.append( reqBuf, reqLen );

	//要求されたアドレス分のGetMemoryMultipleコマンドを生成する(1個で足らなければ複数個)
	reserveCmdDataPos.append( (WORD)0 );

	//TagRevisionIDの取得
	GetTagRevisionID( getHostInfo().getHostNo(), tagDataRevision );

	add( GETMEMORYMULTIPLE_HEAD, sizeof(GETMEMORYMULTIPLE_HEAD) );
	set( tagDataRevision, sizeof(tagDataRevision) );

	int		cnt = 0;
	while( reqCnt < reqLen ){
		if( cnt >= frameNum ){
			//コマンド単位に分割する時の元のアドレス要求の先頭位置を記録する
			reserveCmdDataPos.append( (WORD)reqCnt );
			add( GETMEMORYMULTIPLE_HEAD, sizeof(GETMEMORYMULTIPLE_HEAD));
			set( tagDataRevision, sizeof(tagDataRevision));
			cnt = 0;
		}
		ConvFINStoCIP( reqPtr, cipBlk );
		set( cipBlk, CIP_ADDRESS_SIZE );
		reqPtr += FINS_ADDRESS_SIZE;
		reqCnt += FINS_ADDRESS_SIZE;
		cnt++;
	}
	
	reserveCmdDataPos.append( (WORD)reqLen );

	return true;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in] 
	@return 成功／失敗
*/
bool CCIPGetMemoryMultipleRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	//優先処理には対応していない！
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;

	int frameSize = getCIPFrameDataAreaSize() - sizeof(GETMEMORYMULTIPLE_HEAD) - TAGREVISION_SIZE;
	return makeCmd( frameSize, nomalInf->getBuffer(), nomalInf->getLen() );
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CCIPGetMemoryMultipleRequest::call()
{
	BYTE	recvBuf[RECEIVE_BUF_SIZE]; ///< レスポンスバッファ
	int		recvSize;

	CIP_DEBUG_PRINT("CCIPGetMemoryMultipleRequest::call\n");
	memset(static_cast<void*>(recvBuf), 0, sizeof(recvBuf));
	BYTE address[CIP_ADDRESS_OFFSET] = {0};
	if(false != call(recvBuf, size, &recvSize, address )){
		CCIPGetMemoryMultipleResponse	responseObj(type, getProcessID(), getCommandID(), &channelData, &nowFinsCmdData, &nowCIPCmdData );
		return	CCIPRequest::setRespData(&responseObj, recvBuf, recvSize );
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
bool CCIPGetMemoryMultipleRequest::call(BYTE *recvBuf, size_t recvBufSize, int *recvSize,  BYTE* addrInf )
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

	if( addrInf != NULL ){
		///コマンド文字列のアドレス情報を取得する
		BYTE pFinsDev[CIP_ADDRESS_OFFSET];
		ConvCIPtoFINS( &buf[GETMEMORYMUL_ADDRESS_OFFSET], pFinsDev );
		memcpy(addrInf, pFinsDev, CIP_ADDRESS_OFFSET);
	}
	
	//送信コマンドのデータ部分を取得(ヘッダは除く)
	WORD	start_pos = 0;
	WORD	end_pos = 0;
	int		nCmdNo = getCmdNo();

	const BYTE*		baseCmdData = reserveFinsCmdData.getBuffer();
	const BYTE*		lenBuf = reserveCmdDataPos.getBuffer() + (nCmdNo * sizeof(WORD));
	if( baseCmdData == NULL || lenBuf == NULL ){
		recvSize = 0;
		return false;
	}

	memcpy( &start_pos, lenBuf, sizeof(WORD) );
	memcpy( &end_pos, lenBuf+sizeof(WORD), sizeof(WORD) );
	WORD nsize = end_pos - start_pos;

	CIP_DEBUG_PRINT("CCIPGetMemoryMultipleRequest:call start(%d), end(%d), nsize(%d) getCmdNo(%d)\n", start_pos, end_pos, nsize, nCmdNo );

	nowFinsCmdData.clear();
	nowFinsCmdData.append( baseCmdData + start_pos, nsize );	//FINSアドレスのフォーマット（CIPアドレスフォーマット変換前)

	nowCIPCmdData.clear();
	nowCIPCmdData.append( &buf[GETMEMORYMUL_ADDRESS_OFFSET], size - GETMEMORYMUL_ADDRESS_OFFSET );	//CIPアドレスのフォーマット（CIPアドレスフォーマット変換後)

	if ( size > 0){
		*recvSize = sendCommandBuf(buf, size, recvBuf, recvBufSize);
		return (*recvSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}

	return false;
}
