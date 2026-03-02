/** @file
	[NSV821C] 2009.07.31 Modbusビット読出し対応 新規作成 kajikawa
	@brief プロトコルレイヤ・0101送信要求コマンドクラス・実装部
*/

#include "CFins0101BitRequest.h"
#include "CFins0101BitResponse.h"

static const BYTE HEAD[] = {0x01, 0x01};
const int BUF_POS_0101 = 6;

/** 
	@brief コンストラクタ
*/
CFins0101BitRequest::CFins0101BitRequest()
	: CFinsRequest(ADDRESS_OFFSET)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFins0101BitRequest::CFins0101BitRequest(CNSPort *_port)
	: CFinsRequest(ADDRESS_OFFSET, _port)
{
}

/** 
	@brief コマンドクリア
*/
void CFins0101BitRequest::clear()
{
	//コマンドデータをクリアする
	nowCmdData.clear();
	CFinsRequest::clear();
}
/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CFins0101BitRequest::call()
{
	BYTE buf[RECEIVE_BUF_SIZE];  ///< レスポンスバッファ
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	BYTE address[ADDRESS_OFFSET];
	if (false != call(buf, sizeof(buf), &recSize, address)){
		CFins0101BitResponse resObj(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
		return CFinsRequest::setRespData(&resObj, buf, recSize, address);
	}
	return false;
}
/** 
	@brief データセット
	@param _data [in] 読み出しアドレス
	@param offset [in] 要素数
	@return 成功/失敗
	//Optimize後コマンド作成用
*/

bool CFins0101BitRequest::setNextData(const BYTE *_data, int offset )
{
	setNum += offset;

	if(setNum > getFrameSize()){
		return setNewData(_data);
	}

	//読み出し要素数をセット
	return replaceBuf(BUF_POS_0101,(const BYTE*)&setNum, sizeof(WORD));
}

/** 
	@brief データセット
	@param _data [in] 読み出し開始アドレス
	@return 成功/失敗
*/
bool CFins0101BitRequest::setNewData(const BYTE *_data)
{
	if( getCmdCount() > 0 ){
		if( add(HEAD, sizeof(HEAD)) == false ) return false;
	}
	if( CFinsRequest::setRepeatData(_data,HEAD, sizeof(HEAD)) == false ){
		return false;
	}
	setNum = 1;
	//読み出し要素数をセット
	return set((const BYTE*)&setNum, sizeof(WORD));
}

/// 文字列アドレスをlong値に変換する(ビット換算値)
	unsigned long getAddressToBit(const BYTE* address){
		unsigned long parm;
		parm = (unsigned long)(address[1] << 12);
		parm += (unsigned long)(address[2] << 4 );
		parm += (unsigned long)address[3];
		return parm;
	}

/// アドレスの差を取得する(ビット単位)
	unsigned long getGapBit(const BYTE* src, const BYTE* dst){
		unsigned long srcAdd =  getAddressToBit(src);
		unsigned long dstAdd =  getAddressToBit(dst);
		return dstAdd - srcAdd;
	}
	
	void getNextAddressBit(BYTE* address,int offset){
		if( offset == 0 ) return;
		unsigned long parm = getAddressToBit(address);
		parm += offset;
		address[1] = (parm >> 12) & 0xff;
		address[2] = (parm >> 4) & 0xff;
		address[3] = parm & 0x0f;
	}
	
/**	
	@brief コマンドを作成
	@param _buP [in] アドレスデータ
	@param len [in] バッファ長
	@param cntSize [in] 計算サイズ
	@return 成功／失敗
*/
bool CFins0101BitRequest::makeCmd(const BYTE* bufP, int len, int cntSize)
{
	if( bufP == NULL ) return false;
	//開始アドレスをセット
	int l_len = 0;
	setNewData(&bufP[l_len]);
	l_len += ADDRESS_OFFSET;
	unsigned long gap;

	while(l_len < len)
	{
		//IO種別が違うときはコマンドを分割
		if( bufP[l_len-ADDRESS_OFFSET] == bufP[l_len]){
			//アドレス部分の差分を取得
			gap = getGapBit(&bufP[l_len-ADDRESS_OFFSET], &bufP[l_len]);
			//許容範囲内だったら、連続読出し
			CFins0101BitRequest::setNextData(&bufP[l_len], gap);
		}else{
			setNewData(&bufP[l_len]);
		}
		l_len += ADDRESS_OFFSET;
	}
	return true;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in] 
	@return 成功／失敗
*/
bool CFins0101BitRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf,CBinBuff* dwordInf)
{
	//優先処理未対応
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	setNum = 0;
	CFinsRequest::set(HEAD, sizeof(HEAD));
	makeCmd(nomalInf->getBuffer(), nomalInf->getLen(),1);
	if( dwordInf != NULL ){
		makeCmd(dwordInf->getBuffer(), dwordInf->getLen(),2);
	}
	return true;
	
}

/**
	@brief 0101コマンド送受信実行
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@param addrInf   [out] アドレス情報
	@return 成功／失敗
*/
bool CFins0101BitRequest::call(BYTE *recBuf, size_t recBufSize, int *recSize,  BYTE* addrInf)
{
	if (canRun() == false){
		recSize = 0;
		return false;
	}
	int size;
	const BYTE *buf;
	buf = getNext(&size);
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}
	if( addrInf != NULL ){
		///コマンド文字列の3～6バイトのアドレス情報を取得する
		memcpy(addrInf, &buf[2], 4);
	}
	//送信コマンドのデータ部分を取得(ヘッダは除く)for optimize
	nowCmdData.clear();
	int cnt = BIN2SHORT((char *)&buf[6]);
	BYTE readAddress[4] = {NULL};
	memcpy( readAddress, &buf[sizeof(HEAD)], ADDRESS_OFFSET );
	nowCmdData.append(readAddress, ADDRESS_OFFSET);
	for( int i = 1; i < cnt; i++ )
	{
		getNextAddressBit(readAddress, 1);
		nowCmdData.append(readAddress, ADDRESS_OFFSET);
	}

	if (size > 0){
		*recSize = sendCommandBuf(buf, size, recBuf, recBufSize);
		return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}
	return false;
}
