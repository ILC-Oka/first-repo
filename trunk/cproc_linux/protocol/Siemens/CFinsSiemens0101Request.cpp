/** @file
	@brief プロトコルレイヤ・0101送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsSiemens0101Request.h"
#include "CFinsSiemens0101Response.h"
#include "CFinsSiemens0104Response.h"

static const BYTE HEAD[] = {0x01, 0x01};
const int BUF_POS_0101 = 8;
const int RESPONSEDATA_OFFSET = 3;
const int RESPONSE_HEAD_SIZE = 4;

#define SIEMENS_ADDRESS_OFFSET	6

/** 
	@brief コンストラクタ
*/
CFinsSiemens0101Request::CFinsSiemens0101Request()
	: CFinsRequest(SIEMENS_ADDRESS_OFFSET)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFinsSiemens0101Request::CFinsSiemens0101Request(CNSPort *_port)
	: CFinsRequest(SIEMENS_ADDRESS_OFFSET, _port)
{
}

/** 
	@brief コマンドクリア
*/
void CFinsSiemens0101Request::clear()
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
bool CFinsSiemens0101Request::call()
{
	BYTE buf[RECEIVE_BUF_SIZE];  ///< レスポンスバッファ
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	BYTE address[SIEMENS_ADDRESS_OFFSET];
	if (false != call(buf, sizeof(buf), &recSize, address)){
		CFinsSiemens0101Response resObj(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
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
// 2006.03.28	高橋さん指摘不具合
//bool CFinsSiemens0101Request::setNextData(const BYTE *_data, int offset)
bool CFinsSiemens0101Request::setNextData(const BYTE *_data, int offset, int *pFlg)
{
	setNum += offset;

// 2006.03.28	高橋さん指摘不具合
//	if(setNum > getFrameSize()) return setNewData(_data);
	if(setNum > getFrameSize()){
		*pFlg = 1;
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
bool CFinsSiemens0101Request::setNewData(const BYTE *_data)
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


/**	
	@brief コマンドを作成
	@param _buP [in] アドレスデータ
	@param len [in] バッファ長
	@param cntSize [in] 計算サイズ
	@return 成功／失敗
*/
bool CFinsSiemens0101Request::makeCmd(const BYTE* bufP, int len, int cntSize)
{
	const int range = getFrameSize();
	if( bufP == NULL ) return false;
	//開始アドレスをセット
	int l_len = 0;
	setNewData(&bufP[l_len]);
	l_len += SIEMENS_ADDRESS_OFFSET;
	unsigned short gap;

// 2006.03.22	OSK最上どの指摘不具合
//	int setSize = 0;
	int setSize = cntSize;

// 2006.02.01	[NSV660]マルチベンダ対応(シーメンス)
// ブロック番号もチェックする
	unsigned short nSrcBlockNo;
	unsigned short nDstBlockNo;

	while(l_len < len)
	{
		//IO種別が違うときはコマンドを分割
// 2006.02.01	[NSV660]マルチベンダ対応(シーメンス)
// ブロック番号もチェックする
		nSrcBlockNo = (bufP[l_len-SIEMENS_ADDRESS_OFFSET + 1] << 8 | bufP[l_len-SIEMENS_ADDRESS_OFFSET + 2]);
		nDstBlockNo = (bufP[l_len + 1] << 8 | bufP[l_len + 2]);
		if( bufP[l_len-SIEMENS_ADDRESS_OFFSET] == bufP[l_len] && (nSrcBlockNo == nDstBlockNo) && (setSize + cntSize) <= getFrameSize()){

			//アドレス部分の差分を取得
			gap = getGap(&bufP[l_len-SIEMENS_ADDRESS_OFFSET], &bufP[l_len]);
			//許容範囲内だったら、連続読出し。
			if( gap <= range){
				setSize += cntSize;

// 2006.03.28	高橋さん指摘不具合
//				CFinsSiemens0101Request::setNextData(&bufP[l_len], gap);
				int nFlg = 0;
				CFinsSiemens0101Request::setNextData(&bufP[l_len], gap, &nFlg);
				if(nFlg == 1){
					setSize = cntSize;
				}

			}else{
				setSize = 0;
				//範囲外だったら、別コマンド発行
				CFinsSiemens0101Request::setNewData(&bufP[l_len]);
			}
		}else{
// 2006.03.22	OSK最上どの指摘不具合
//			setSize = 0;
			setSize = cntSize;
			setNewData(&bufP[l_len]);
		}
		l_len += SIEMENS_ADDRESS_OFFSET;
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
bool CFinsSiemens0101Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf,CBinBuff* dwordInf)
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
bool CFinsSiemens0101Request::call(BYTE *recBuf, size_t recBufSize, int *recSize,  BYTE* addrInf)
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
		///コマンド文字列の3～8バイトのアドレス情報を取得する
		memcpy(addrInf, &buf[2], SIEMENS_ADDRESS_OFFSET);
	}
	//送信コマンドのデータ部分を取得(ヘッダは除く)for optimize
	nowCmdData.clear();
	int cnt = BIN2SHORT((char *)&buf[2 + SIEMENS_ADDRESS_OFFSET]);
	BYTE readAddress[6] = {0};
	memcpy( readAddress, &buf[sizeof(HEAD)], SIEMENS_ADDRESS_OFFSET );
	nowCmdData.append(readAddress, SIEMENS_ADDRESS_OFFSET);
	for( int i = 1; i < cnt; i++ )
	{
		getNextAddress(readAddress, 1);
		nowCmdData.append(readAddress, SIEMENS_ADDRESS_OFFSET);
	}

	if (size > 0){
		*recSize = sendCommandBuf(buf, size, recBuf, recBufSize);
		return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}
	return false;
}


/**
 @brief 書き込みデータを共有メモリに反映させる(チャネル)
	@param buf [in] 書き込みアドレス値群((IO種別+アドレス)*データ数)
	@param data [in] 書き込みデータ群(アドレス群と対応)
	@param dataNum [in] 書き込みデータ数
	@param channelData [in] モニタ用データ
	@param type [in] Run-Cproc共有メモリ格納情報
	@return true/false
*/
bool CFinsSiemens0101Request::setWriteResponseData(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type)
{
	if( buf == NULL || data == NULL) return false;
	if( dataNum == 0 ) return true;
	int len = SIEMENS_ADDRESS_OFFSET * dataNum;
	CBinBuff binbuf(len);
	binbuf.append(buf, len);
	
	bool ret = false;
	int resBufSize = RESPONSEDATA_OFFSET * dataNum + RESPONSE_HEAD_SIZE;
	BYTE *resBuf = (BYTE *)malloc(resBufSize);
	if (resBuf){
		BYTE *tmpBuf = resBuf;
		memset(tmpBuf, 0, RESPONSE_HEAD_SIZE);
		tmpBuf += RESPONSE_HEAD_SIZE;
		for (int i = 0; i < dataNum; i++){
			*tmpBuf++ = buf[0];  //// I/O Kind
			memcpy(tmpBuf, data++, sizeof(short));  /// response data
			tmpBuf += 2;
			buf += SIEMENS_ADDRESS_OFFSET;
		}
		CFinsSiemens0104Response resObj(type, getProcessID(), getCommandID(), &channelData, &binbuf);
		ret = CFinsRequest::setRespData(&resObj, resBuf, resBufSize);
		free(resBuf);
	}
	return ret;
}

/**
 @brief 書き込みデータを共有メモリに反映させる(ビット)
	@param buf [in]
	@param data [ino]
	@param dataNum [in]
	@param channelData [in]
	@param type [in] Run-Cproc共有メモリ格納情報
	@return true/false
*/
bool CFinsSiemens0101Request::setWriteResponseBit(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData,AddressDataType &type)
{
	if( buf == NULL || data == NULL) return false;
	if( dataNum == 0 ) return true;
	CFinsSiemens0104Response resObj(type, getProcessID(), getCommandID(), &channelData, NULL);
	RunMemory mem;
	bool ret = resObj.set(buf, dataNum, data);
	return ret;
}
