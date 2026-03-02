/** @file
	@brief プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・宣言部
*/
#ifndef  __CFINS_BIT0102REQUEST_H__
#define  __CFINS_BIT0102REQUEST_H__


#include <CFinsRequest.h>

/** @class
	@brief プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・宣言部
*/
class CFinsBit0102Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsBit0102Request();
	/// コンストラクタ
	CFinsBit0102Request(CNSPort *_port);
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
	/// デストラクタ
	virtual ~CFinsBit0102Request(){
		if( resObj != NULL ) delete resObj;
	}
private:
	bool setStartAddress(const BYTE* _address);
	/// コマンドを作成する。
	int getCmdBuf( BYTE* _buf );
private:
	CNSResponseSetter*  resObj;  ///< レスポンス解析用オブジェクトのポインタ
};

#endif //__CFINS_BIT0102REQUEST_H__
