/** @file
	@brief プロトコルレイヤ・2301送信要求コマンドクラス・宣言部
*/
#ifndef  __CFINS_SIEMENS2301REQUEST_H__
#define  __CFINS_SIEMENS2301REQUEST_H__


#include <CFinsRequest.h>
#include <CFins2301Request.h>

/** @class
	@brief プロトコルレイヤ・2301送信要求コマンドクラス・宣言部
*/
class CFinsSiemens2301Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsSiemens2301Request();
	/// コンストラクタ
	CFinsSiemens2301Request(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get2301FrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
	virtual bool call();
	virtual void clear();
	/// レスポンス用オブジェクトの取得
	virtual void setCmdType(int _type){
		CNSRequest::setCmdType(_type);
		CFinsRequest::getWriteRespObj(&resObj, _type);
	}

// 2006.02.01	[NSV660]マルチベンダ対応(Siemens)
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
	virtual ~CFinsSiemens2301Request(){
		if( resObj != NULL ) delete resObj;
	}

private:
	CNSResponseSetter*  resObj;  ///< レスポンス解析用オブジェクトのポインタ
};

#endif //__CFINS_SIEMENS2301REQUEST_H__
