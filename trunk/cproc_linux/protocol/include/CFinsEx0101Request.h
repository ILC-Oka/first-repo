/** @file
	@brief プロトコルレイヤ・拡張0101送信要求コマンドクラス・宣言部
*/
#ifndef __CFINS_EX0101REQUEST_H__
#define __CFINS_EX0101REQUEST_H__ 

#include "nsconst.h"
#include "CFinsRequest.h"

using namespace configdata;

/** @class
	@brief プロトコルレイヤ・拡張0101送信要求コマンドクラス・宣言部
*/
class CFinsEx0101Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsEx0101Request();
	/// コンストラクタ
	CFinsEx0101Request(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0101FrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// コマンド作成
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	virtual bool call();
	virtual void clear();
	/// 書き込みデータをレスポンスバッファにセット
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum)
	{
//		return CFinsRequest::setWriteResponseData(buf, data, dataNum, channelData,type);
		return setWriteResponseData(buf, data, dataNum, channelData,type);
	}
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum)
	{
//		return CFinsRequest::setWriteResponseBit(buf, data, dataNum, channelData,type);
		return setWriteResponseBit(buf, data, dataNum, channelData,type);
	}

// 2006.04.28	[NSV660]新温調対応
// Gap取得処理をシーメンス用にカスタマイズ
	/// 文字列アドレスとshort値に変換する
	unsigned short getAddressToShort(const BYTE* address){
		unsigned short parm;
		parm = (unsigned short)(address[3] << 8);
		parm += (unsigned short)address[4];
		return parm;
	}
	/// アドレス値にoffset値を加算したアドレスを文字列に変換する
	virtual void getNextAddress(BYTE* address,int offset){
		if( offset == 0 ) return;
		unsigned short parm = getAddressToShort(address);
		parm += offset;
		address[3] = (parm >> 8) & 0xff;
		address[4] = parm & 0xff;
	}
	/// アドレスの差を取得する(チャネル単位)
	virtual unsigned short getGap(const BYTE* src, const BYTE* dst){
		unsigned short srcAdd =  getAddressToShort(src);
		unsigned short dstAdd =  getAddressToShort(dst);
		return dstAdd - srcAdd;
	}

	/// デストラクタ
	virtual ~CFinsEx0101Request(){}

protected:
	/// 書き込みデータをレスポンスバッファにセット
	bool setWriteResponseData(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type);
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type);

private:

//	bool setNextData(const BYTE *_data, int offset);
	bool setNextData(const BYTE *_data, int offset, int *pFlg);

	bool setNewData(const BYTE *_data);
	bool call(BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf);
	bool makeCmd(const BYTE* _buP, int len, int cntSize);
private:
	WORD   setNum;   ///< 読み出し要素数
	CBinBuff  nowCmdData; ///< 送信したチャネルデータ(for Optimize)
};
#endif //__CFINS_EX0101REQUEST_H__
