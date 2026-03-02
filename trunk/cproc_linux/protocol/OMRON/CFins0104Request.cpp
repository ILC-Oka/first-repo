/** @file
	@brief プロトコルレイヤ・0104送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFins0104Request.h"
#include "CFins0104Response.h"

const BYTE HEAD[] = {0x01, 0x04};
const int RESPONSEDATA_OFFSET = 3; ///< 応答データのオフセット
const int RESPONSE_HEAD_SIZE = 4; ///< 応答データの共通ヘッダサイズ(コマンドコード+エラー種別)
/** 
	@brief コンストラクタ
*/
CFins0104Request::CFins0104Request()
	: CFinsRequest(ADDRESS_OFFSET), size(RECEIVE_BUF_SIZE)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CFins0104Request::CFins0104Request(CNSPort *_port)
	: CFinsRequest(ADDRESS_OFFSET, _port), size(RECEIVE_BUF_SIZE)
{
}

/** 
	@brief コマンドクリア
*/
void CFins0104Request::clear()
{
	//コマンドデータをクリアする
	nowCmdData.clear();
	CFinsRequest::clear();
}



/**
	@brief 1コマンド作成
	@param bufP [in] データ
	@param len [in] データ長
	@param [in] frameSize 1フレームの最大長
	@return true/false
*/
bool CFins0104Request::makeCmd(const BYTE* bufP, int len, int frameSize)
{
	if( getCmdCount() > 0 ){
		add(HEAD, sizeof(HEAD));
	}
	int l_len = 0;
	int cnt = 0;
	while(l_len < len)
	{
		if( cnt < frameSize ){
			set(&bufP[l_len]);
		}else{
			add(HEAD, sizeof(HEAD));
			set(&bufP[l_len]);
			cnt = 0;
		}
		l_len += ADDRESS_OFFSET;
		cnt++;
	}
	return true;
}

inline int getSetCount(int restCount, int frameSize, int countSize)
{
	int cnt = (restCount >= frameSize /countSize ) ? frameSize /countSize : restCount;
	return cnt;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in] 
	@return 成功／失敗
*/
bool CFins0104Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	//優先処理には対応していない！
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	CFinsRequest::set(HEAD, sizeof(HEAD));
	if( dwordInf == NULL ){
		makeCmd(nomalInf->getBuffer(), nomalInf->getLen(), getFrameSize());
	}else{
		int len = nomalInf->getLen();
		const BYTE* bufP = nomalInf->getBuffer();
		int dLen = dwordInf->getLen();
		const BYTE* dBufP = dwordInf->getBuffer();
		int l_len = 0;
		int l_dLen = 0;
		CBinBuff mixdBuf;
		while(l_len < len || l_dLen < dLen)
		{
			int setCnt = 0;
			int flg = 0;
			//2ワードのを先に詰める
			int cnt = getSetCount((dLen - l_dLen)/ADDRESS_OFFSET, getFrameSize(), 2);
			if( cnt > 0 ){
				mixdBuf.append(&dBufP[l_dLen], ADDRESS_OFFSET * cnt);
				setCnt += (2 * cnt);
				l_dLen += (ADDRESS_OFFSET * cnt);
				flg++;
			}
			//詰めれそうなら1ワードも詰める
			cnt = getSetCount((len -l_len)/ADDRESS_OFFSET, getFrameSize() - setCnt,1);
			if( cnt > 0 )
			{
				mixdBuf.append(&bufP[l_len], ADDRESS_OFFSET * cnt);
				setCnt += cnt;
				l_len += (ADDRESS_OFFSET * cnt);
				flg++;
			}
			if( flg > 1 ) mixdBuf.sort(ADDRESS_OFFSET);
			makeCmd(mixdBuf.getBuffer(), mixdBuf.getLen(), getFrameSize());
			mixdBuf.clear();
		}
	}
	return true;
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CFins0104Request::call()
{
	BYTE buf[RECEIVE_BUF_SIZE]; ///< レスポンスバッファ
	int recSize;

	memset(static_cast<void*>(buf), 0, sizeof(buf));
	if(false != call(buf, size, &recSize)){
		//取得データをセットする
		CFins0104Response resObj(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
		return  CFinsRequest::setRespData(&resObj, buf, recSize);
	}
	return false;
}


/**
	@brief 0104コマンド送受信実行
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@retval true 送受信をした
	@retval false 送受信中断
*/
bool CFins0104Request::call(BYTE *recBuf, size_t recBufSize, int *recSize)
{
	if (canRun() == false){
		recSize = 0;
		return false;
	}
	int size;
	const BYTE* buf = getNext(&size);
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}
	//送信コマンドのデータ部分を取得(ヘッダは除く)
	nowCmdData.clear();
	nowCmdData.append(&buf[sizeof(HEAD)], size - sizeof(HEAD));

	if (size > 0){
		*recSize = sendCommandBuf(buf, size, recBuf, recBufSize);
		return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}
	return false;
}
