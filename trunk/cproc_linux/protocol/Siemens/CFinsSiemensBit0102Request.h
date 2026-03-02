/** @file
	@brief プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・宣言部
*/
#ifndef  __CFINS_SIEMENSBIT0102REQUEST_H__
#define  __CFINS_SIEMENSBIT0102REQUEST_H__


#include <CFinsRequest.h>

/** @class
	@brief プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・宣言部
*/
class CFinsSiemensBit0102Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsSiemensBit0102Request();
	/// コンストラクタ
	CFinsSiemensBit0102Request(CNSPort *_port);
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
	/// コマンド送受信
	virtual bool call();
	/// コマンド情報のクリア
	virtual void clear();
	/// レスポンス用オブジェクトを取得する
	virtual void setCmdType(int _type){
		CNSRequest::setCmdType(_type);
		CFinsRequest::getWriteRespObj(&resObj, _type);
	}
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0102FrameSize());
		CFinsRequest::setHostInfo(_plc);
	}

// 2006.07.03	[NSV660]計算機リンク対応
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
	virtual ~CFinsSiemensBit0102Request(){
		if( resObj != NULL ) delete resObj;
	}

private:
	bool setStartAddress(const BYTE* _address);
	/// コマンドを作成する。
	int getCmdBuf( BYTE* _buf );
private:
	CNSResponseSetter*  resObj;  ///< レスポンス解析用オブジェクトのポインタ
};

#endif //__CFINS_SIEMENSBIT0102REQUEST_H__
