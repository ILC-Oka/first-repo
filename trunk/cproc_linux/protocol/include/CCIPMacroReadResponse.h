/** @file
@brief CCIPMacroReadResponse応答解析部・宣言部
*/

#ifndef ___CCIP_READMACRO_RESPONSE___
#define ___CCIP_READMACRO_RESPONSE___

#include "CFinsResponse.h"
#include "CCIPMacroResponse.h"
#include "AddressDataType.h"

//CIPでは、エンディアンを反転する必要があるため、ReadMacroResponseからコピペして作成

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CCIPMacroReadResponse : public CCIPMacroResponse {
public:
	CCIPMacroReadResponse(AddressDataType &_type):type(_type){}
	virtual ~CCIPMacroReadResponse(){}
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
private:
	AddressDataType &type;  ///< 共有メモリへのレスポンス位置情報
private:
	bool  setData(BYTE *buf, int size,int cntSize);
	bool  setBitData(BYTE *buf, int size);
};

#endif //___CCIP_READMACRO_RESPONSE___


