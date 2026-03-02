/** @file
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFins0111Request.h"
#include "CFinsResponse.h"
#include "CFins0104Response.h"

static const BYTE HEAD[] = {0x01, 0x11};
static const BYTE COMMAND[] = {0x01, 0x10};


/** 
	@brief コンストラクタ
*/
CFins0111Request::CFins0111Request()
	: CFinsRequest(ADDRESS_OFFSET), sendFlg(false)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CFins0111Request::CFins0111Request(CNSPort *_port)
	: CFinsRequest(ADDRESS_OFFSET, _port), sendFlg(false)
{
}
/** 
	@brief コマンドクリア
	@param なし
*/
void CFins0111Request::clear()
{

	sendFlg = false;
	//コマンドデータをクリアする
	nowCmdData.clear();

	CFinsRequest::clear();
}



/** 
	@brief 0111コマンド送受信と応答の解析
	@param recSize [in] 受信サイズ
	@param recBuf  [out] 受信バッファ
	@return true/false
*/
bool CFins0111Request::sendCommand(int *recSize, BYTE* recBuf)
{
	//0111コマンド送信
	if( 1 == getCmdCount() && true == sendFlg){
		//コマンドは投入せずに始点に戻る(先頭行を空取りして投入したことにする)
		const BYTE*  tmp = getBegin(recSize);
		//最適化用のバッファにはすでにコピー済みのはず・・・
		return true;
	}
	//コマンドを送信
	if(false == call(recBuf, RECEIVE_BUF_SIZE, recSize)) return false;
	sendFlg = true;
	return true;
}
/**
	@brief 1コマンド作成
	@param bufP [in] データ
	@param len [in] データ長
	@return frameSize [in] 1フレーム最大長
*/
bool CFins0111Request::makeCmd(const BYTE* bufP, int len, int frameSize)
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
bool CFins0111Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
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
bool CFins0111Request::call()
{
	if (canRun() == false){
		return false;
	}
	int recSize;
	BYTE buf[RECEIVE_BUF_SIZE];  ///< コマンドバッファ
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	CFinsResponse  resObj(getProcessID(), getCommandID());
	//0111コマンド送信
	{
		if(false == sendCommand(&recSize, buf)) return false;
		//0111コマンド応答解析
		if (false == CFinsRequest::setRespData(&resObj, buf, recSize)){
			printf("0111Request call error\n");
			sendFlg = false;
			return false;
		}
		///0110コマンド発行
		memset(static_cast<void*>(buf), 0, sizeof(buf));
		recSize = CFinsRequest::sendCommandBuf(COMMAND, 2,buf, sizeof(buf));
	}
	//QQ未登録エラーチェック
	if(false == resObj.checkQQEntry(buf, recSize)){
		//再登録要求
		sendFlg = false;
		//共有メモリへのセットは行えない
		return true;
	}
	//応答解析
	CFins0104Response memData(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
	if (false == CFinsRequest::setRespData(&memData, buf, recSize)){
		//再登録要求
		sendFlg = false;
		printf("0110Request call error\n");
		return false;
	}
	return true;
}


/**
	@brief コマンド送信実行
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@return 成功／失敗
*/
bool CFins0111Request::call(BYTE *recBuf, size_t recBufSize, int *recSize)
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

