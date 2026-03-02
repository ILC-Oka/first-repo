/** @file
	@brief プロトコルレイヤ・2301送信要求コマンドクラス・宣言部
*/
#ifndef  __CFINS_2301REQUEST_H__
#define  __CFINS_2301REQUEST_H__


#include <CFinsRequest.h>

/** @class
	@brief プロトコルレイヤ・2301送信要求コマンドクラス・宣言部
*/
class CFins2301Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFins2301Request();
	/// コンストラクタ
	CFins2301Request(CNSPort *_port);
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
	/// デストラクタ
	virtual ~CFins2301Request(){
		if( resObj != NULL ) delete resObj;
	}
private:
	CNSResponseSetter*  resObj;  ///< レスポンス解析用オブジェクトのポインタ
};

#endif //__CFINS_2301REQUEST_H__
