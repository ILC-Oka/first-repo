/** @file
	@brief プロトコルレイヤ・$SB、$SW領域処理用クラス・宣言部
*/

#ifndef  __SBSW_NORMAL_WRITE_REQUEST_H__
#define  __SBSW_NORMAL_WRITE_REQUEST_H__

#include "CFinsRequest.h"
#include "SBSWDataSet.h"


/** @class
	@プロトコルレイヤ・$SB、$SW領域への書き込みリクエストクラスのインターフェイス
*/
class SBSWNormalWriteRequest : public CFinsRequest{
public:
/**
	@brief コンストラクタ
	@param _data [in] SB/SW共有データ領域へのアクセスオブジェクト
*/
	/// コンストラクタ
	SBSWNormalWriteRequest():CFinsRequest(4){}
	/// デストラクタ
	virtual ~SBSWNormalWriteRequest(){}
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(DEFAULT_COMMAND_LEN);
		CFinsRequest::setHostInfo(_plc);
	}
	virtual bool call();
	virtual bool canRun(){return true;}
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
private:
};
#endif //__SBSW_NORMAL_WRITE_REQUEST_H__
