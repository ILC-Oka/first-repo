/** @file
	@brief プロトコルレイヤ・0102送信要求コマンドクラス・宣言部
*/
#ifndef  __CFINS_0102REQUEST_H__
#define  __CFINS_0102REQUEST_H__


#include <CFinsRequest.h>

/** @class
	@brief プロトコルレイヤ・0102送信要求コマンドクラス・宣言部
*/
class CFins0102Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFins0102Request();
	/// コンストラクタ
	CFins0102Request(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0102FrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);

	virtual bool call();
	virtual void clear();
	virtual void setCmdType(int _type){
		CNSRequest::setCmdType(_type);
		CFinsRequest::getWriteRespObj(&resObj, _type);
	}
	/// デストラクタ
	virtual ~CFins0102Request(){
		if( resObj != NULL ) delete resObj;
	}
private:
	bool setStartData(BYTE *address, unsigned short wData);
	BYTE address[4];
	CNSResponseSetter*  resObj;  ///<応答解析用オブジェクトのポインタ
};

#endif //__CFINS_0102REQUEST_H__
